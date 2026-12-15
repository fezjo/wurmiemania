//! Optional audio playback.
//!
//! The original sound effects are MP3 files; the music is tracker modules
//! (`.mod`/`.xm`), which rodio cannot decode. This module therefore supports
//! MP3 sound effects only, and only when the crate is built with the `audio`
//! feature. Initialization failures (no device, no ALSA at runtime, etc.) are
//! reported as a status string and never panic.
//!
//! Positional sound mirrors the original BASS usage (`analysis/behaviour/
//! 13_audio_and_speech.md`): no distance attenuation, only a stereo pan
//! derived from the source's world X, and at most 20 simultaneous streams
//! (the oldest is stolen when full, unlike the original which dropped the new
//! sound).

use std::path::Path;

/// Concurrent sound streams in the original (BASS stream slots).
pub const MAX_VOICES: usize = 20;
/// Playfield width in original pixels (pan reference).
const PAN_WIDTH: f64 = 608.0;

/// Original pan formula (`playsoundpos`): `Round(x * 200 / 608) - 100`,
/// clamped to `-100..=100`; `stereo_swap` negates it.
pub fn pan_from_x(x: f64, stereo_swap: bool) -> i32 {
    // Delphi `Round` is banker's rounding.
    let pan = (x * 200.0 / PAN_WIDTH).round_ties_even() as i32 - 100;
    let pan = pan.clamp(-100, 100);
    if stereo_swap {
        -pan
    } else {
        pan
    }
}

/// Per-channel linear gains for a BASS pan value: the far side is attenuated.
pub fn pan_gains(pan: i32) -> (f32, f32) {
    let p = pan.clamp(-100, 100) as f32;
    (
        ((100.0 - p) / 100.0).min(1.0),
        ((100.0 + p) / 100.0).min(1.0),
    )
}

/// Browser backend: Web Audio through the JS plugin (`src/web.rs`).
#[cfg(all(feature = "audio", target_arch = "wasm32"))]
mod backend {
    use std::path::Path;

    use anyhow::Result;

    use crate::web;

    pub struct Backend;

    impl Backend {
        pub fn try_new() -> Result<Self> {
            Ok(Self)
        }

        /// Ask the browser to fetch and decode every effect named in
        /// `sounds.dat`. Returns how many were requested.
        pub fn preload(&mut self, dir: &Path) -> usize {
            let dat = crate::config::assets_root().join("dat");
            let Ok(bundle) = crate::dat::DatBundle::load(&dat) else {
                return 0;
            };
            for sound in &bundle.sounds {
                web::sfx_load(&dir.join(&sound.file));
            }
            bundle.sounds.len()
        }

        pub fn play_file(&mut self, path: &Path, volume: f32, pan: i32) -> Result<bool> {
            Ok(web::sfx_play(
                path,
                volume,
                pan.clamp(-100, 100) as f32 / 100.0,
            ))
        }
    }
}

#[cfg(all(feature = "audio", not(target_arch = "wasm32")))]
mod backend {
    use std::collections::HashMap;
    use std::fs::File;
    use std::io::BufReader;
    use std::path::{Path, PathBuf};
    use std::sync::Arc;

    use anyhow::{Context, Result};
    use rodio::buffer::SamplesBuffer;
    use rodio::{Decoder, OutputStream, OutputStreamHandle, Sink, Source};

    use super::{pan_gains, MAX_VOICES};

    /// Wraps a source and outputs stereo with per-channel gains. Mono input is
    /// duplicated to both channels; stereo input keeps its two channels.
    struct Panned<S: Source<Item = f32>> {
        inner: S,
        in_channels: u16,
        gains: (f32, f32),
        /// Right sample waiting to be emitted after the left one.
        pending_right: Option<f32>,
    }

    impl<S: Source<Item = f32>> Iterator for Panned<S> {
        type Item = f32;

        fn next(&mut self) -> Option<f32> {
            if let Some(r) = self.pending_right.take() {
                return Some(r);
            }
            let left = self.inner.next()?;
            let right = if self.in_channels == 1 {
                left
            } else {
                let right = self.inner.next()?;
                // Discard any extra channels of the frame.
                for _ in 2..self.in_channels {
                    self.inner.next()?;
                }
                right
            };
            self.pending_right = Some(right * self.gains.1);
            Some(left * self.gains.0)
        }
    }

    impl<S: Source<Item = f32>> Source for Panned<S> {
        fn current_frame_len(&self) -> Option<usize> {
            None
        }
        fn channels(&self) -> u16 {
            2
        }
        fn sample_rate(&self) -> u32 {
            self.inner.sample_rate()
        }
        fn total_duration(&self) -> Option<std::time::Duration> {
            self.inner.total_duration()
        }
    }

    pub struct Backend {
        _stream: OutputStream,
        handle: OutputStreamHandle,
        voices: Vec<Sink>,
        /// Decoded effects, so rapid-fire sounds never re-read or re-decode
        /// their MP3 on the game thread.
        cache: HashMap<PathBuf, Arc<Decoded>>,
    }

    /// A fully decoded effect.
    struct Decoded {
        channels: u16,
        rate: u32,
        samples: Vec<f32>,
    }

    impl Backend {
        fn decode(path: &Path) -> Result<Decoded> {
            let file =
                File::open(path).with_context(|| format!("opening sound {}", path.display()))?;
            let decoder = Decoder::new(BufReader::new(file))
                .with_context(|| format!("decoding sound {}", path.display()))?;
            let channels = decoder.channels();
            let rate = decoder.sample_rate();
            Ok(Decoded {
                channels,
                rate,
                samples: decoder.convert_samples::<f32>().collect(),
            })
        }

        pub fn try_new() -> Result<Self> {
            let (stream, handle) = OutputStream::try_default()
                .context("no default audio output device (continuing silently)")?;
            Ok(Self {
                _stream: stream,
                handle,
                voices: Vec::new(),
                cache: HashMap::new(),
            })
        }

        /// Decode every `.mp3` in `dir` into the cache. Returns the count.
        pub fn preload(&mut self, dir: &Path) -> usize {
            let Ok(entries) = std::fs::read_dir(dir) else {
                return 0;
            };
            let mut n = 0;
            for path in entries.flatten().map(|e| e.path()) {
                if path.extension().and_then(|e| e.to_str()) != Some("mp3") {
                    continue;
                }
                if let Ok(d) = Self::decode(&path) {
                    self.cache.insert(path, Arc::new(d));
                    n += 1;
                }
            }
            n
        }

        /// Play with a BASS-style pan (`-100..=100`). When all voices are busy
        /// the oldest one is cut so the newest cue is always heard.
        pub fn play_file(&mut self, path: &Path, volume: f32, pan: i32) -> Result<bool> {
            self.voices.retain(|v| !v.empty());
            // Deliberate deviation: the original drops the *new* sound when all
            // 20 slots are busy, which loses death/pickup cues in a chaotic
            // fight. Steal the oldest voice instead.
            while self.voices.len() >= MAX_VOICES {
                self.voices.remove(0).stop();
            }
            let decoded = match self.cache.get(path) {
                Some(d) => Arc::clone(d),
                None => {
                    let d = Arc::new(Self::decode(path)?);
                    self.cache.insert(path.to_path_buf(), Arc::clone(&d));
                    d
                }
            };
            let src = SamplesBuffer::new(decoded.channels, decoded.rate, decoded.samples.clone())
                .amplify(volume.clamp(0.0, 1.0));
            let panned = Panned {
                in_channels: src.channels().max(1),
                inner: src,
                gains: pan_gains(pan),
                pending_right: None,
            };
            let sink = Sink::try_new(&self.handle)
                .with_context(|| format!("opening voice for {}", path.display()))?;
            sink.append(panned);
            self.voices.push(sink);
            Ok(true)
        }
    }

    #[cfg(test)]
    mod tests {
        use super::*;
        use rodio::buffer::SamplesBuffer;

        fn panned(channels: u16, samples: Vec<f32>, pan: i32) -> Vec<f32> {
            let inner = SamplesBuffer::new(channels, 44_100, samples);
            Panned {
                in_channels: channels,
                inner,
                gains: pan_gains(pan),
                pending_right: None,
            }
            .collect()
        }

        /// Every shipped effect must decode and come out as non-silent,
        /// panned stereo. Skipped when the original assets are absent.
        #[test]
        fn shipped_sounds_decode_and_pan() {
            let dir = crate::config::assets_root().join("snd");
            let Ok(entries) = std::fs::read_dir(&dir) else {
                eprintln!("no snd dir at {}; skipping", dir.display());
                return;
            };
            let mut checked = 0;
            for entry in entries.flatten() {
                let path = entry.path();
                if path.extension().and_then(|e| e.to_str()) != Some("mp3") {
                    continue;
                }
                let file = File::open(&path).unwrap();
                let dec = Decoder::new(BufReader::new(file))
                    .unwrap_or_else(|e| panic!("{}: {e}", path.display()));
                let src = dec.convert_samples::<f32>();
                let in_channels = src.channels();
                let left_only: Vec<f32> = Panned {
                    in_channels,
                    inner: src,
                    gains: pan_gains(-100),
                    pending_right: None,
                }
                .collect();
                assert_eq!(left_only.len() % 2, 0, "{}", path.display());
                let (mut l, mut r) = (0.0f32, 0.0f32);
                for f in left_only.chunks(2) {
                    l = l.max(f[0].abs());
                    r = r.max(f[1].abs());
                }
                assert!(l > 0.01, "{} is silent", path.display());
                assert_eq!(r, 0.0, "{} leaked into the far channel", path.display());
                checked += 1;
            }
            eprintln!("decoded and panned {checked} sounds");
            assert!(checked > 0);
        }

        #[test]
        fn mono_is_duplicated_and_panned() {
            assert_eq!(panned(1, vec![1.0, 0.5], -100), vec![1.0, 0.0, 0.5, 0.0]);
            assert_eq!(panned(1, vec![1.0], 100), vec![0.0, 1.0]);
            assert_eq!(panned(1, vec![1.0], 0), vec![1.0, 1.0]);
        }

        #[test]
        fn stereo_keeps_channels_and_scales_far_side() {
            assert_eq!(
                panned(2, vec![0.2, 0.8, 0.4, 0.6], 50),
                vec![0.1, 0.8, 0.2, 0.6]
            );
        }
    }
}

pub struct AudioEngine {
    status: String,
    /// Linear output gain applied to every queued MP3 effect.
    volume: f32,
    #[cfg(feature = "audio")]
    backend: Option<backend::Backend>,
}

impl AudioEngine {
    /// Try to open the default output device. Never fails; inspect `status()`.
    pub fn try_new(requested: bool) -> Self {
        if !requested {
            return Self {
                status: "disabled by configuration".to_string(),
                volume: 1.0,
                #[cfg(feature = "audio")]
                backend: None,
            };
        }

        #[cfg(feature = "audio")]
        {
            match backend::Backend::try_new() {
                Ok(backend) => Self {
                    status: "ready (MP3 sound effects, stereo pan)".to_string(),
                    volume: 1.0,
                    backend: Some(backend),
                },
                Err(err) => Self {
                    status: format!("unavailable: {err:#}"),
                    volume: 1.0,
                    backend: None,
                },
            }
        }

        #[cfg(not(feature = "audio"))]
        {
            let _ = requested;
            Self {
                status: "compiled without the `audio` feature".to_string(),
                volume: 1.0,
            }
        }
    }

    pub fn status(&self) -> &str {
        &self.status
    }

    pub fn available(&self) -> bool {
        #[cfg(feature = "audio")]
        {
            self.backend.is_some()
        }
        #[cfg(not(feature = "audio"))]
        {
            false
        }
    }

    /// Decode all effects in `dir` up front so the first play never stalls.
    pub fn preload(&mut self, dir: &Path) -> usize {
        #[cfg(feature = "audio")]
        {
            self.backend.as_mut().map_or(0, |b| b.preload(dir))
        }
        #[cfg(not(feature = "audio"))]
        {
            let _ = dir;
            0
        }
    }

    /// Set the linear output gain for sound effects (`0.0..=1.0`).
    pub fn set_volume(&mut self, volume: f32) {
        self.volume = volume.clamp(0.0, 1.0);
    }

    /// Play an MP3 by path with a BASS pan (`-100..=100`, 0 = centre).
    /// Returns false and keeps running on any failure.
    pub fn play_file(&mut self, path: &Path, pan: i32) -> bool {
        #[cfg(feature = "audio")]
        {
            let volume = self.volume;
            let Some(backend) = &mut self.backend else {
                return false;
            };
            match backend.play_file(path, volume, pan) {
                Ok(played) => played,
                Err(err) => {
                    eprintln!("audio: {err:#}");
                    false
                }
            }
        }
        #[cfg(not(feature = "audio"))]
        {
            let _ = (path, pan);
            false
        }
    }

    /// Play a sound by its file name from `assets/snd`.
    pub fn play_sound(&mut self, sounds_root: &Path, file: &str, pan: i32) -> bool {
        if !file.to_ascii_lowercase().ends_with(".mp3") {
            // Tracker modules are listed in music.dat, not sounds.dat; this
            // guard mainly protects callers from mixing the two.
            return false;
        }
        self.play_file(&sounds_root.join(file), pan)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn disabled_engine_is_not_available() {
        let audio = AudioEngine::try_new(false);
        assert!(!audio.available());
        assert!(audio.status().contains("disabled"));
    }

    #[test]
    fn non_mp3_names_are_rejected() {
        let mut audio = AudioEngine::try_new(false);
        assert!(!audio.play_sound(Path::new("."), "track.xm", 0));
    }

    #[test]
    fn pan_matches_original_formula() {
        assert_eq!(pan_from_x(0.0, false), -100);
        assert_eq!(pan_from_x(304.0, false), 0);
        assert_eq!(pan_from_x(608.0, false), 100);
        assert_eq!(pan_from_x(-50.0, false), -100);
        assert_eq!(pan_from_x(900.0, false), 100);
        assert_eq!(pan_from_x(0.0, true), 100);
    }

    #[test]
    fn pan_rounds_to_nearest_even_and_negates_when_swapped() {
        assert_eq!(pan_from_x(152.0, false), -50);
        assert_eq!(pan_from_x(456.0, false), 50);
        assert_eq!(pan_from_x(456.0, true), -50);
    }

    #[test]
    fn pan_gains_attenuate_far_side() {
        assert_eq!(pan_gains(0), (1.0, 1.0));
        assert_eq!(pan_gains(-100), (1.0, 0.0));
        assert_eq!(pan_gains(100), (0.0, 1.0));
        assert_eq!(pan_gains(50), (0.5, 1.0));
    }
}
