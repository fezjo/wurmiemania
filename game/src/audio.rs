//! Optional audio playback.
//!
//! The original sound effects are MP3 files; the music is tracker modules
//! (`.mod`/`.xm`), which rodio cannot decode. This module therefore supports
//! MP3 sound effects only, and only when the crate is built with the `audio`
//! feature. Initialization failures (no device, no ALSA at runtime, etc.) are
//! reported as a status string and never panic.

use std::path::Path;

#[cfg(feature = "audio")]
mod backend {
    use std::fs::File;
    use std::io::BufReader;
    use std::path::Path;

    use anyhow::{Context, Result};
    use rodio::{Decoder, OutputStream, OutputStreamHandle, Source};

    pub struct Backend {
        _stream: OutputStream,
        handle: OutputStreamHandle,
    }

    impl Backend {
        pub fn try_new() -> Result<Self> {
            let (stream, handle) = OutputStream::try_default()
                .context("no default audio output device (continuing silently)")?;
            Ok(Self {
                _stream: stream,
                handle,
            })
        }

        pub fn play_file(&self, path: &Path, volume: f32) -> Result<()> {
            let file =
                File::open(path).with_context(|| format!("opening sound {}", path.display()))?;
            let reader = BufReader::new(file);
            let decoder = Decoder::new(reader)
                .with_context(|| format!("decoding sound {}", path.display()))?;
            self.handle
                .play_raw(
                    decoder
                        .convert_samples::<f32>()
                        .amplify(volume.clamp(0.0, 1.0)),
                )
                .with_context(|| format!("queueing sound {}", path.display()))?;
            Ok(())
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
                    status: "ready (MP3 sound effects; tracker music unsupported)".to_string(),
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

    /// Set the linear output gain for sound effects (`0.0..=1.0`).
    pub fn set_volume(&mut self, volume: f32) {
        self.volume = volume.clamp(0.0, 1.0);
    }

    /// Play an MP3 by path. Returns false and keeps running on any failure.
    pub fn play_file(&mut self, path: &Path) -> bool {
        #[cfg(feature = "audio")]
        {
            let Some(backend) = &self.backend else {
                return false;
            };
            match backend.play_file(path, self.volume) {
                Ok(()) => true,
                Err(err) => {
                    eprintln!("audio: {err:#}");
                    false
                }
            }
        }
        #[cfg(not(feature = "audio"))]
        {
            let _ = path;
            false
        }
    }

    /// Play a sound by its file name from `assets/original/snd`.
    pub fn play_sound(&mut self, sounds_root: &Path, file: &str) -> bool {
        if !file.to_ascii_lowercase().ends_with(".mp3") {
            // Tracker modules are listed in music.dat, not sounds.dat; this
            // guard mainly protects callers from mixing the two.
            return false;
        }
        self.play_file(&sounds_root.join(file))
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
        assert!(!audio.play_sound(Path::new("."), "track.xm"));
    }
}
