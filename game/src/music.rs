//! Tracker music playback through libopenmpt and rodio.
//!
//! The original soundtrack is `.xm`/`.mod`; rodio has no tracker decoder, so
//! the optional `music` feature renders a module with libopenmpt and queues
//! the PCM in a rodio sink. Build with `--features music`.
//!
//! Without the feature this module is a silent no-op, keeping the default
//! build dependency-free.

use std::path::Path;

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
            sink.set_volume(self.volume);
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
            if let Some(sink) = &self.sink {
                sink.set_volume(self.volume);
            }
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
