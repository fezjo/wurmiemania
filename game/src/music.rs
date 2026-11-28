//! Tracker music playback through libopenmpt and rodio.
//!
//! The original soundtrack is `.xm`/`.mod`; rodio has no tracker decoder, so
//! the optional `music` feature renders a module with libopenmpt and queues
//! the PCM in a rodio sink. Build with `--features music`.
//!
//! Without the feature this module is a silent no-op, keeping the default
//! build dependency-free.

use std::path::Path;

/// Original music volume (BASS 0..100) relative to sound effects at 100
/// (`FUN_008c1010`): music sits under the effects so cues stay readable.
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

/// The original music state machine (`FUN_008c1010`): fade-in on load, cut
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

#[cfg(feature = "music")]
mod backend {
    use std::fs;
    use std::path::Path;

    use anyhow::{Context, Result};
    use rodio::buffer::SamplesBuffer;
    use rodio::{OutputStream, OutputStreamHandle, Sink, Source};

    pub struct Backend {
        _stream: OutputStream,
        handle: OutputStreamHandle,
        sink: Option<Sink>,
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
                volume: 0.45,
                level: 1.0,
                status: "ready (tracker music)".to_string(),
            })
        }

        pub fn play(&mut self, path: &Path, loop_play: bool) -> Result<()> {
            let mut data = fs::read(path).with_context(|| format!("reading {}", path.display()))?;
            let mut module = openmpt::module::Module::create_from_memory(
                &mut data,
                openmpt::module::Logger::None,
                &[],
            )
            .map_err(|_| anyhow::anyhow!("libopenmpt rejected {}", path.display()))?;

            const RATE: i32 = 44_100;
            let mut pcm: Vec<f32> = Vec::new();
            let mut chunk = vec![0.0f32; RATE as usize * 2];
            loop {
                let frames =
                    module.read_interleaved_float_stereo(RATE, &mut chunk);
                if frames == 0 {
                    break;
                }
                pcm.extend_from_slice(&chunk[..frames * 2]);
                // Safety cap: never render more than five minutes per track.
                if pcm.len() > RATE as usize * 2 * 300 {
                    break;
                }
            }
            if pcm.is_empty() {
                anyhow::bail!("{} decoded to no samples", path.display());
            }

            if let Some(old) = self.sink.take() {
                old.stop();
            }
            let sink = Sink::try_new(&self.handle).context("creating music sink")?;
            sink.set_volume(self.volume * self.level);
            let buffer = SamplesBuffer::new(2, RATE as u32, pcm);
            if loop_play {
                sink.append(buffer.repeat_infinite());
            } else {
                sink.append(buffer);
            }
            self.sink = Some(sink);
            self.status = format!("playing {}", path.display());
            Ok(())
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

        /// True while the current module still has samples queued.
        pub fn is_playing(&self) -> bool {
            self.sink.as_ref().is_some_and(|s| !s.empty())
        }

        pub fn stop(&mut self) {
            if let Some(sink) = self.sink.take() {
                sink.stop();
            }
            self.status = "stopped".to_string();
        }

        pub fn status(&self) -> &str {
            &self.status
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

    pub fn play(&mut self, path: &Path, loop_play: bool) -> bool {
        #[cfg(feature = "music")]
        {
            let Some(backend) = &mut self.backend else {
                return false;
            };
            match backend.play(path, loop_play) {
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
            let _ = (path, loop_play);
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

    /// Whether a module is still producing samples.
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
