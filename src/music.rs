//! Music playback through rodio.
//!
//! The original soundtrack is `.xm`/`.mod`. Those are pre-rendered once with
//! libopenmpt (`src/bin/render_music.rs`, dev only) into `.mp3` files that sit
//! next to the originals; the game decodes the `.mp3`. `music.dat` still names
//! the tracker files, so [`mp3_path`] maps the extension.
//!
//! Without the `music` feature this module is a silent no-op.

use std::path::Path;

/// `music.dat` names tracker files; the shipped renders are `.mp3`.
pub fn mp3_path(path: &Path) -> std::path::PathBuf {
    path.with_extension("mp3")
}

/// Original music volume (BASS 0..100) relative to sound effects at 100
/// (`musicmanager`): music sits under the effects so cues stay readable.
pub const MUSIC_LEVEL: f32 = 0.75;
/// Fade used when a new track is requested over a playing one.
pub const SWITCH_FADE: f64 = 1.0;

/// One `music.dat` record as the sequencer needs it.
#[derive(Debug, Clone, PartialEq)]
pub struct Track {
    pub file: String,
    pub fade_in: f64,
    pub fade_out: f64,
    /// The original cuts every track after this many seconds, regardless of
    /// the module's real length.
    pub duration: f64,
}

/// What the sequencer asks the audio engine to do.
#[derive(Debug, Clone, PartialEq)]
pub enum MusicCmd {
    /// Start this file (at gain 0; a `Gain` ramp follows).
    Load(String),
    /// Set the music gain relative to master (`0.0..=MUSIC_LEVEL`).
    Gain(f32),
    Stop,
}

#[derive(Debug, Clone, PartialEq)]
enum SeqState {
    Idle,
    Playing { track: Track, age: f64 },
    FadingOut { left: f64 },
}

#[derive(Debug, Clone)]
struct Ramp {
    from: f32,
    to: f32,
    elapsed: f64,
    dur: f64,
}

/// The original music state machine (`musicmanager`): fade-in on load, cut
/// by timer, fade-out, and a 1 s fade when a new track is requested.
/// Pure logic; time is supplied by [`MusicSequencer::tick`].
#[derive(Debug, Clone)]
pub struct MusicSequencer {
    state: SeqState,
    pending: Option<Track>,
    level: f32,
    ramp: Option<Ramp>,
}

impl Default for MusicSequencer {
    fn default() -> Self {
        Self::new()
    }
}

impl MusicSequencer {
    pub fn new() -> Self {
        Self {
            state: SeqState::Idle,
            pending: None,
            level: 0.0,
            ramp: None,
        }
    }

    /// True while a track is loaded or fading (the original's channel-active).
    pub fn is_active(&self) -> bool {
        self.state != SeqState::Idle
    }

    /// True when nothing is playing and nothing is queued.
    pub fn is_idle(&self) -> bool {
        self.state == SeqState::Idle && self.pending.is_none()
    }

    /// Post a track request; a later request replaces an earlier pending one.
    pub fn request(&mut self, track: Track) {
        self.pending = Some(track);
    }

    /// Drop everything and stop immediately (music switched off).
    pub fn stop_now(&mut self) -> Vec<MusicCmd> {
        self.pending = None;
        self.ramp = None;
        let was_active = self.is_active();
        self.state = SeqState::Idle;
        if was_active {
            vec![MusicCmd::Stop]
        } else {
            Vec::new()
        }
    }

    /// Fade the current track out over `secs` and stop; clears any request.
    pub fn fade_out(&mut self, secs: f64) {
        self.pending = None;
        if matches!(self.state, SeqState::Playing { .. }) {
            self.start_ramp(0.0, secs);
            self.state = SeqState::FadingOut { left: secs };
        }
    }

    fn start_ramp(&mut self, to: f32, dur: f64) {
        if dur <= 0.0 {
            self.level = to;
            self.ramp = None;
        } else {
            self.ramp = Some(Ramp {
                from: self.level,
                to,
                elapsed: 0.0,
                dur,
            });
        }
    }

    /// Advance by `dt` seconds. `engine_active` reports whether the audio
    /// engine is still producing sound (a short module may end early).
    pub fn tick(&mut self, dt: f64, engine_active: bool) -> Vec<MusicCmd> {
        let mut cmds = Vec::new();

        if let Some(ramp) = &mut self.ramp {
            ramp.elapsed += dt;
            let t = (ramp.elapsed / ramp.dur).clamp(0.0, 1.0) as f32;
            self.level = ramp.from + (ramp.to - ramp.from) * t;
            if ramp.elapsed >= ramp.dur {
                self.ramp = None;
            }
            cmds.push(MusicCmd::Gain(self.level));
        }

        match std::mem::replace(&mut self.state, SeqState::Idle) {
            SeqState::Idle => {}
            SeqState::Playing { track, age } => {
                let age = age + dt;
                if !engine_active {
                    // Module ended before its timer: channel inactive.
                } else if self.pending.is_some() {
                    self.start_ramp(0.0, SWITCH_FADE);
                    self.state = SeqState::FadingOut { left: SWITCH_FADE };
                    return cmds;
                } else if age > track.duration {
                    self.start_ramp(0.0, track.fade_out);
                    self.state = SeqState::FadingOut {
                        left: track.fade_out,
                    };
                    return cmds;
                } else {
                    self.state = SeqState::Playing { track, age };
                    return cmds;
                }
            }
            SeqState::FadingOut { left } => {
                let left = left - dt;
                if left > 0.0 && engine_active {
                    self.state = SeqState::FadingOut { left };
                    return cmds;
                }
                self.ramp = None;
                cmds.push(MusicCmd::Stop);
            }
        }

        // Idle here: load a pending request.
        if let Some(track) = self.pending.take() {
            self.level = 0.0;
            cmds.push(MusicCmd::Load(track.file.clone()));
            cmds.push(MusicCmd::Gain(0.0));
            self.start_ramp(MUSIC_LEVEL, track.fade_in);
            if self.ramp.is_none() {
                cmds.push(MusicCmd::Gain(self.level));
            }
            self.state = SeqState::Playing { track, age: 0.0 };
        }
        cmds
    }
}

/// Browser backend: an `<audio>` element driven by the JS plugin (`src/web.rs`).
/// The browser streams and decodes the MP3 itself.
#[cfg(all(feature = "music", target_arch = "wasm32"))]
mod backend {
    use std::path::Path;

    use anyhow::Result;

    use crate::web;

    pub struct Backend {
        volume: f32,
        level: f32,
        status: String,
    }

    impl Backend {
        pub fn try_new() -> Result<Self> {
            Ok(Self {
                volume: 0.45,
                level: 1.0,
                status: "ready (browser)".to_string(),
            })
        }

        pub fn play(&mut self, path: &Path) -> Result<()> {
            web::music_play(path, self.volume * self.level);
            self.status = format!("playing {}", path.display());
            Ok(())
        }

        /// Nothing to poll: the browser loads the track in the background.
        pub fn poll(&mut self) {}

        pub fn is_playing(&self) -> bool {
            web::music_playing()
        }

        pub fn set_volume(&mut self, volume: f32) {
            self.volume = volume.clamp(0.0, 1.0);
            web::music_volume(self.volume * self.level);
        }

        pub fn set_level(&mut self, level: f32) {
            self.level = level.clamp(0.0, 1.0);
            web::music_volume(self.volume * self.level);
        }

        pub fn stop(&mut self) {
            web::music_stop();
            self.status = "stopped".to_string();
        }

        pub fn status(&self) -> &str {
            &self.status
        }
    }
}

#[cfg(all(feature = "music", not(target_arch = "wasm32")))]
mod backend {
    use std::fs;
    use std::path::Path;
    use std::sync::mpsc::{self, Receiver, TryRecvError};
    use std::thread;

    use anyhow::{Context, Result};
    use rodio::buffer::SamplesBuffer;
    use rodio::{OutputStream, OutputStreamHandle, Sink};

    const RATE: i32 = 44_100;

    struct Pending {
        rx: Receiver<Result<Vec<f32>, String>>,
        path: std::path::PathBuf,
    }

    /// Decode an MP3 file to interleaved stereo float PCM.
    fn render_module(path: &Path) -> Result<Vec<f32>, String> {
        use rodio::{Decoder, Source};
        let bytes = fs::read(path).map_err(|e| format!("reading {}: {e}", path.display()))?;
        let decoder = Decoder::new(std::io::Cursor::new(bytes))
            .map_err(|e| format!("decoding {}: {e}", path.display()))?;
        let channels = decoder.channels();
        let rate = decoder.sample_rate();
        if channels != 2 || rate != RATE as u32 {
            return Err(format!(
                "{} is {channels} ch / {rate} Hz, expected stereo 44100",
                path.display()
            ));
        }
        let pcm: Vec<f32> = decoder.convert_samples::<f32>().collect();
        if pcm.is_empty() {
            return Err(format!("{} decoded to no samples", path.display()));
        }
        Ok(pcm)
    }

    pub struct Backend {
        _stream: OutputStream,
        handle: OutputStreamHandle,
        sink: Option<Sink>,
        /// A track being rendered on a worker thread.
        pending: Option<Pending>,
        volume: f32,
        /// Sequencer gain (fade envelope), multiplied with the master volume.
        level: f32,
        status: String,
    }

    impl Backend {
        pub fn try_new() -> Result<Self> {
            let (stream, handle) = OutputStream::try_default()
                .context("no default audio output device (music disabled)")?;
            Ok(Self {
                _stream: stream,
                handle,
                sink: None,
                pending: None,
                volume: 0.45,
                level: 1.0,
                status: "ready".to_string(),
            })
        }

        /// Begin loading a track. The (slow) module render runs on a worker
        /// thread so the game never stalls; [`Backend::poll`] starts playback
        /// once it is ready.
        pub fn play(&mut self, path: &Path) -> Result<()> {
            if let Some(old) = self.sink.take() {
                old.stop();
            }
            let (tx, rx) = mpsc::channel();
            let owned = path.to_path_buf();
            thread::Builder::new()
                .name("music-render".into())
                .spawn(move || {
                    // The receiver may be gone if the track was superseded.
                    let _ = tx.send(render_module(&owned));
                })
                .context("spawning music render thread")?;
            // Replacing `pending` drops any older receiver; its thread ends
            // harmlessly when its send fails.
            self.pending = Some(Pending {
                rx,
                path: path.to_path_buf(),
            });
            self.status = format!("loading {}", path.display());
            Ok(())
        }

        /// Start the pending track once its render has finished. Call every
        /// frame; cheap when nothing is loading.
        pub fn poll(&mut self) {
            let Some(pending) = &self.pending else { return };
            let result = match pending.rx.try_recv() {
                Ok(result) => result,
                Err(TryRecvError::Empty) => return,
                Err(TryRecvError::Disconnected) => Err("render thread died".to_string()),
            };
            let pending = self.pending.take().expect("pending checked above");
            match result {
                Ok(pcm) => match Sink::try_new(&self.handle) {
                    Ok(sink) => {
                        sink.set_volume(self.volume * self.level);
                        let buffer = SamplesBuffer::new(2, RATE as u32, pcm);
                        sink.append(buffer);
                        self.sink = Some(sink);
                        self.status = format!("playing {}", pending.path.display());
                    }
                    Err(err) => self.status = format!("error: creating music sink: {err}"),
                },
                Err(err) => self.status = format!("error: {err}"),
            }
        }

        /// True while a track is loading or its module still has samples.
        pub fn is_playing(&self) -> bool {
            self.pending.is_some() || self.sink.as_ref().is_some_and(|s| !s.empty())
        }

        pub fn set_volume(&mut self, volume: f32) {
            self.volume = volume.clamp(0.0, 1.0);
            self.apply();
        }

        pub fn set_level(&mut self, level: f32) {
            self.level = level.clamp(0.0, 1.0);
            self.apply();
        }

        fn apply(&self) {
            if let Some(sink) = &self.sink {
                sink.set_volume(self.volume * self.level);
            }
        }

        pub fn stop(&mut self) {
            self.pending = None;
            if let Some(sink) = self.sink.take() {
                sink.stop();
            }
            self.status = "stopped".to_string();
        }

        pub fn status(&self) -> &str {
            &self.status
        }
    }

    #[cfg(test)]
    mod tests {
        use super::*;

        /// The worker-thread render must produce audible PCM for a shipped
        /// module and report a clean error for a missing one.
        #[test]
        fn render_module_works_off_thread() {
            let dir = crate::config::assets_root().join("music");
            let path = dir.join("antipa38.mp3");
            if !path.exists() {
                eprintln!("no music at {}; skipping", path.display());
                return;
            }
            let (tx, rx) = mpsc::channel();
            let p = path.clone();
            thread::spawn(move || tx.send(render_module(&p)).unwrap());
            let pcm = rx.recv().unwrap().expect("render failed");
            assert!(pcm.len() > RATE as usize * 2 * 5, "suspiciously short");
            assert!(pcm.iter().any(|s| s.abs() > 0.01), "rendered silence");

            let err = render_module(&dir.join("nope.mp3")).unwrap_err();
            assert!(err.contains("nope.mp3"));
        }
    }
}

pub struct MusicEngine {
    status: String,
    volume: f32,
    #[cfg(feature = "music")]
    backend: Option<backend::Backend>,
}

impl MusicEngine {
    pub fn try_new(requested: bool) -> Self {
        if !requested {
            return Self {
                status: "music disabled".to_string(),
                volume: 0.45,
                #[cfg(feature = "music")]
                backend: None,
            };
        }

        #[cfg(feature = "music")]
        {
            match backend::Backend::try_new() {
                Ok(backend) => Self {
                    status: backend.status().to_string(),
                    volume: 0.45,
                    backend: Some(backend),
                },
                Err(err) => Self {
                    status: format!("unavailable: {err:#}"),
                    volume: 0.45,
                    backend: None,
                },
            }
        }
        #[cfg(not(feature = "music"))]
        {
            let _ = requested;
            Self {
                status: "compiled without the `music` feature".to_string(),
                volume: 0.45,
            }
        }
    }

    /// Set the linear music gain (`0.0..=1.0`). Applies to the current sink.
    pub fn set_volume(&mut self, volume: f32) {
        self.volume = volume.clamp(0.0, 1.0);
        #[cfg(feature = "music")]
        {
            if let Some(backend) = &mut self.backend {
                backend.set_volume(self.volume);
            }
        }
    }

    pub fn status(&self) -> &str {
        &self.status
    }

    pub fn available(&self) -> bool {
        #[cfg(feature = "music")]
        {
            self.backend.is_some()
        }
        #[cfg(not(feature = "music"))]
        {
            false
        }
    }

    pub fn play(&mut self, path: &Path) -> bool {
        #[cfg(feature = "music")]
        {
            let path = mp3_path(path);
            let path = path.as_path();
            let Some(backend) = &mut self.backend else {
                return false;
            };
            match backend.play(path) {
                Ok(()) => {
                    self.status = backend.status().to_string();
                    true
                }
                Err(err) => {
                    self.status = format!("error: {err:#}");
                    false
                }
            }
        }
        #[cfg(not(feature = "music"))]
        {
            let _ = path;
            false
        }
    }

    /// Set the sequencer fade gain (`0.0..=1.0`), relative to the master.
    pub fn set_level(&mut self, level: f32) {
        #[cfg(feature = "music")]
        {
            if let Some(backend) = &mut self.backend {
                backend.set_level(level);
            }
        }
        #[cfg(not(feature = "music"))]
        {
            let _ = level;
        }
    }

    /// Start a finished background render. Call every frame.
    pub fn poll(&mut self) {
        #[cfg(feature = "music")]
        {
            if let Some(backend) = &mut self.backend {
                backend.poll();
                self.status = backend.status().to_string();
            }
        }
    }

    /// Whether a track is loading or a module is still producing samples.
    pub fn is_playing(&self) -> bool {
        #[cfg(feature = "music")]
        {
            self.backend.as_ref().is_some_and(|b| b.is_playing())
        }
        #[cfg(not(feature = "music"))]
        {
            false
        }
    }

    pub fn stop(&mut self) {
        #[cfg(feature = "music")]
        {
            if let Some(backend) = &mut self.backend {
                backend.stop();
            }
            self.status = "stopped".to_string();
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn track(name: &str, fade_in: f64, fade_out: f64, duration: f64) -> Track {
        Track {
            file: name.into(),
            fade_in,
            fade_out,
            duration,
        }
    }

    fn run(seq: &mut MusicSequencer, secs: f64, active: bool) -> Vec<MusicCmd> {
        let mut out = Vec::new();
        let steps = (secs / 0.1).round() as usize;
        for _ in 0..steps {
            out.extend(seq.tick(0.1, active));
        }
        out
    }

    fn last_gain(cmds: &[MusicCmd]) -> Option<f32> {
        cmds.iter().rev().find_map(|c| match c {
            MusicCmd::Gain(g) => Some(*g),
            _ => None,
        })
    }

    #[test]
    fn request_while_idle_loads_immediately_and_fades_in_to_level() {
        let mut seq = MusicSequencer::new();
        seq.request(track("a.xm", 1.0, 2.0, 42.0));
        let cmds = seq.tick(0.0, false);
        assert_eq!(cmds[0], MusicCmd::Load("a.xm".into()));
        assert_eq!(cmds[1], MusicCmd::Gain(0.0));
        let cmds = run(&mut seq, 1.0, true);
        assert!((last_gain(&cmds).unwrap() - MUSIC_LEVEL).abs() < 1e-4);
        assert!(seq.is_active());
    }

    #[test]
    fn track_is_cut_by_duration_then_fades_out_and_stops() {
        let mut seq = MusicSequencer::new();
        seq.request(track("a.xm", 1.0, 2.0, 5.0));
        seq.tick(0.0, false);
        let cmds = run(&mut seq, 5.5, true);
        assert!(!cmds.contains(&MusicCmd::Stop), "still fading");
        let cmds = run(&mut seq, 2.5, true);
        assert!(cmds.contains(&MusicCmd::Stop));
        assert_eq!(last_gain(&cmds).map(|g| g.round()), Some(0.0));
        assert!(!seq.is_active());
        assert!(seq.is_idle());
    }

    #[test]
    fn new_request_crossfades_over_one_second_then_loads() {
        let mut seq = MusicSequencer::new();
        seq.request(track("a.xm", 1.0, 2.0, 100.0));
        seq.tick(0.0, false);
        run(&mut seq, 2.0, true);
        seq.request(track("b.xm", 1.0, 2.0, 100.0));
        let cmds = run(&mut seq, 0.5, true);
        assert!(!cmds.iter().any(|c| matches!(c, MusicCmd::Load(_))));
        let cmds = run(&mut seq, 0.7, true);
        let stop = cmds.iter().position(|c| *c == MusicCmd::Stop).unwrap();
        let load = cmds
            .iter()
            .position(|c| *c == MusicCmd::Load("b.xm".into()))
            .unwrap();
        assert!(stop < load);
    }

    #[test]
    fn request_during_duration_fade_out_waits_for_the_stop() {
        let mut seq = MusicSequencer::new();
        seq.request(track("a.xm", 1.0, 2.0, 5.0));
        seq.tick(0.0, false);
        run(&mut seq, 5.5, true);
        seq.request(track("b.xm", 1.0, 2.0, 5.0));
        let cmds = run(&mut seq, 1.0, true);
        assert!(!cmds
            .iter()
            .any(|c| matches!(c, MusicCmd::Load(_) | MusicCmd::Stop)));
        let cmds = run(&mut seq, 1.5, true);
        let stop = cmds.iter().position(|c| *c == MusicCmd::Stop).unwrap();
        let load = cmds
            .iter()
            .position(|c| matches!(c, MusicCmd::Load(_)))
            .unwrap();
        assert!(stop < load);
    }

    #[test]
    fn module_ending_early_makes_channel_inactive() {
        let mut seq = MusicSequencer::new();
        seq.request(track("a.xm", 1.0, 2.0, 100.0));
        seq.tick(0.0, false);
        run(&mut seq, 1.0, true);
        seq.tick(0.1, false);
        assert!(seq.is_idle());
    }

    #[test]
    fn fade_out_clears_pending_and_stops() {
        let mut seq = MusicSequencer::new();
        seq.request(track("a.xm", 1.0, 2.0, 100.0));
        seq.tick(0.0, false);
        run(&mut seq, 2.0, true);
        seq.request(track("b.xm", 1.0, 2.0, 100.0));
        seq.fade_out(1.0);
        let cmds = run(&mut seq, 1.3, true);
        assert!(cmds.contains(&MusicCmd::Stop));
        assert!(!cmds.iter().any(|c| matches!(c, MusicCmd::Load(_))));
    }

    #[test]
    fn stop_now_is_immediate() {
        let mut seq = MusicSequencer::new();
        seq.request(track("a.xm", 1.0, 2.0, 100.0));
        seq.tick(0.0, false);
        assert_eq!(seq.stop_now(), vec![MusicCmd::Stop]);
        assert!(seq.is_idle());
    }
}
