//! Browser audio bridge (wasm only).
//!
//! The functions are provided by `web/wurmiemania.js` (a miniquad plugin) and
//! drive the Web Audio API and an `<audio>` element. The browser fetches and
//! decodes the files itself, so neither threads nor an in-wasm decoder are
//! needed, and effects keep their stereo pan.

use std::path::Path;

extern "C" {
    fn wm_sfx_load(path: *const u8, len: usize);
    fn wm_sfx_play(path: *const u8, len: usize, volume: f32, pan: f32) -> i32;
    fn wm_music_play(path: *const u8, len: usize, volume: f32);
    fn wm_music_volume(volume: f32);
    fn wm_music_stop();
    fn wm_music_playing() -> i32;
    fn wm_local_minutes() -> i32;
}

fn url(path: &Path) -> String {
    path.to_string_lossy().replace('\\', "/")
}

/// Start fetching and decoding an effect so the first play is instant.
pub fn sfx_load(path: &Path) {
    let u = url(path);
    unsafe { wm_sfx_load(u.as_ptr(), u.len()) }
}

/// `pan` is `-1.0..=1.0`. False when the effect is not decoded yet (it is
/// queued for loading) or the browser has not allowed audio yet.
pub fn sfx_play(path: &Path, volume: f32, pan: f32) -> bool {
    let u = url(path);
    unsafe { wm_sfx_play(u.as_ptr(), u.len(), volume, pan) != 0 }
}

pub fn music_play(path: &Path, volume: f32) {
    let u = url(path);
    unsafe { wm_music_play(u.as_ptr(), u.len(), volume) }
}

pub fn music_volume(volume: f32) {
    unsafe { wm_music_volume(volume) }
}

pub fn music_stop() {
    unsafe { wm_music_stop() }
}

/// True while a track is loading, waiting for the first user gesture, or playing.
pub fn music_playing() -> bool {
    unsafe { wm_music_playing() != 0 }
}

/// Minutes since local midnight (the browser knows the user's time zone).
pub fn local_minutes() -> i32 {
    unsafe { wm_local_minutes() }
}
