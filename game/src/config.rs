//! Static configuration for the WurmieMania Rust port.
//!
//! The original game renders at a fixed 640x480 and uses a 608x408 playfield
//! inset by (16, 40). These values are kept in one place so the renderer,
//! input layer, and asset browser all agree.

use std::path::{Path, PathBuf};

/// Logical frame width, matching the original GLScene viewport.
pub const FRAME_WIDTH: u32 = 640;
/// Logical frame height.
pub const FRAME_HEIGHT: u32 = 480;

/// Playfield left edge inside the 640x480 frame.
pub const PLAYFIELD_X: f32 = 16.0;
/// Playfield top edge inside the 640x480 frame. The original draws the map
/// slightly compressed vertically through its GLScene camera: the visible
/// border is at y=56, with the interior starting at y=57.
pub const PLAYFIELD_Y: f32 = 57.0;
/// Simulation grid width in world pixels.
pub const PLAYFIELD_WIDTH: u32 = 608;
/// Simulation grid height in world pixels.
pub const PLAYFIELD_HEIGHT: u32 = 408;
/// Width of the visible map on screen (inside the white border).
pub const PLAYFIELD_DRAW_WIDTH: f32 = 607.0;
/// Height of the visible map on screen. The original camera projects the
/// 408-row world onto 381 visible screen rows.
pub const PLAYFIELD_DRAW_HEIGHT: f32 = 407.0;

#[inline]
pub fn screen_x(world_x: f64) -> f32 {
    PLAYFIELD_X + world_x as f32 * (PLAYFIELD_DRAW_WIDTH / PLAYFIELD_WIDTH as f32)
}

#[inline]
pub fn screen_y(world_y: f64) -> f32 {
    PLAYFIELD_Y + world_y as f32 * (PLAYFIELD_DRAW_HEIGHT / PLAYFIELD_HEIGHT as f32)
}

/// Border thickness around the playfield.
pub const PLAYFIELD_BORDER: f32 = 1.0;

/// Preferred initial window size. The logical 640x480 frame is letterboxed
/// into whatever size the window ends up being.
pub const DEFAULT_WINDOW_SCALE: i32 = 2;
pub const DEFAULT_WINDOW_WIDTH: i32 = FRAME_WIDTH as i32 * DEFAULT_WINDOW_SCALE;
pub const DEFAULT_WINDOW_HEIGHT: i32 = FRAME_HEIGHT as i32 * DEFAULT_WINDOW_SCALE;

pub const WINDOW_TITLE: &str = "WurmieMania — Rust Port";

/// Seconds per fixed-ish demo update. The demo renderer uses frame time, so
/// this is only a clamp for very long stalls.
pub const MAX_FRAME_DT: f32 = 0.05;

/// Path to `game/assets`, overridable with `WURMIEMANIA_ASSETS`.
pub fn assets_root() -> PathBuf {
    if let Ok(value) = std::env::var("WURMIEMANIA_ASSETS") {
        return PathBuf::from(value);
    }

    let cwd_candidate = PathBuf::from("assets");
    if cwd_candidate.join("manifest.ron").is_file() {
        return cwd_candidate;
    }

    PathBuf::from(env!("CARGO_MANIFEST_DIR")).join("assets")
}

/// Path to the extracted original distribution (`assets/original`), which
/// contains the DAT files, MP3s, and tracker music.
///
/// Defaults to `<project>/assets/original`, overridable with
/// `WURMIEMANIA_ORIGINAL`.
pub fn original_root() -> PathBuf {
    if let Ok(value) = std::env::var("WURMIEMANIA_ORIGINAL") {
        return PathBuf::from(value);
    }

    // game/assets -> game -> wurmiemania-rust -> assets/original
    let from_assets = assets_root()
        .parent()
        .and_then(Path::parent)
        .map(|p| p.join("assets").join("original"));
    if let Some(candidate) = from_assets {
        if candidate.is_dir() {
            return candidate;
        }
    }

    PathBuf::from(env!("CARGO_MANIFEST_DIR"))
        .join("..")
        .join("assets")
        .join("original")
}

/// Directory containing the original extracted BMPs, for the preparation tool.
pub fn original_bmp_root() -> PathBuf {
    original_root()
}

/// Returns `true` when the asset manifest exists at the expected location.
pub fn assets_prepared() -> bool {
    assets_root().join("manifest.ron").is_file()
}
