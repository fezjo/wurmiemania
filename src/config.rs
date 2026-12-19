//! Static configuration for the WurmieMania Rust port.
//!
//! The original game renders at a fixed 640x480 and uses a 608x408 playfield
//! inset by (16, 40). These values are kept in one place so the renderer,
//! input layer, and asset browser all agree.

#[cfg(not(target_arch = "wasm32"))]
use std::path::Path;
use std::path::PathBuf;

/// Logical frame width, matching the original GLScene viewport.
pub const FRAME_WIDTH: u32 = 640;
/// Logical frame height.
pub const FRAME_HEIGHT: u32 = 480;

/// Playfield left edge inside the 640x480 frame.
pub const PLAYFIELD_X: f32 = 16.0;
/// Playfield top edge inside the 640x480 frame. `TForm1.GLSceneViewer1BeforeRender` draws map point
/// `(x, y)` at `(x + 16, y + 56)`; the border runs from `(16,56)` to
/// `(624,464)`, so the mapping is one screen pixel per grid cell.
pub const PLAYFIELD_Y: f32 = 56.0;
/// Simulation grid width in world pixels.
pub const PLAYFIELD_WIDTH: u32 = 608;
/// Simulation grid height in world pixels.
pub const PLAYFIELD_HEIGHT: u32 = 408;
/// Width of the visible map on screen (inside the white border).
pub const PLAYFIELD_DRAW_WIDTH: f32 = 608.0;
/// Height of the visible map on screen: one screen pixel per grid row.
pub const PLAYFIELD_DRAW_HEIGHT: f32 = 408.0;

#[inline]
pub fn screen_x(world_x: f64) -> f32 {
    PLAYFIELD_X + world_x as f32 * (PLAYFIELD_DRAW_WIDTH / PLAYFIELD_WIDTH as f32)
}

#[inline]
pub fn screen_y(world_y: f64) -> f32 {
    PLAYFIELD_Y + world_y as f32 * (PLAYFIELD_DRAW_HEIGHT / PLAYFIELD_HEIGHT as f32)
}

/// Preferred initial window size. The logical 640x480 frame is letterboxed
/// into whatever size the window ends up being.
pub const DEFAULT_WINDOW_SCALE: i32 = 2;
pub const DEFAULT_WINDOW_WIDTH: i32 = FRAME_WIDTH as i32 * DEFAULT_WINDOW_SCALE;
pub const DEFAULT_WINDOW_HEIGHT: i32 = FRAME_HEIGHT as i32 * DEFAULT_WINDOW_SCALE;

pub const WINDOW_TITLE: &str = "WurmieMania";

/// Directory of the running executable, if it can be determined.
#[cfg(not(target_arch = "wasm32"))]
fn exe_dir() -> Option<PathBuf> {
    std::env::current_exe()
        .ok()?
        .parent()
        .map(Path::to_path_buf)
}

/// First candidate that contains `manifest.ron`, else the dev-checkout path.
#[cfg(any(test, not(target_arch = "wasm32")))]
fn pick_assets_root(
    env: Option<PathBuf>,
    exe: Option<PathBuf>,
    cwd: PathBuf,
    dev: PathBuf,
) -> PathBuf {
    if let Some(value) = env {
        return value;
    }
    let candidates = [exe.map(|d| d.join("assets")), Some(cwd)];
    for candidate in candidates.into_iter().flatten() {
        if candidate.join("manifest.ron").is_file() {
            return candidate;
        }
    }
    dev
}

/// Path to the runtime data: prepared PNGs, `manifest.ron`, DAT files, sound
/// effects, music and the default cfg. Order:
/// `WURMIEMANIA_ASSETS`, `<exe dir>/assets`, `./assets`, then the dev
/// checkout's `game/assets`.
#[cfg(target_arch = "wasm32")]
pub fn assets_root() -> PathBuf {
    // The browser serves assets next to index.html; `source` maps this prefix
    // to the downloaded bundle.
    PathBuf::from("assets")
}

#[cfg(not(target_arch = "wasm32"))]
pub fn assets_root() -> PathBuf {
    pick_assets_root(
        std::env::var_os("WURMIEMANIA_ASSETS").map(PathBuf::from),
        exe_dir(),
        PathBuf::from("assets"),
        PathBuf::from(env!("CARGO_MANIFEST_DIR")).join("assets"),
    )
}

/// Returns `true` when the asset manifest exists at the expected location.
pub fn assets_prepared() -> bool {
    crate::source::is_file(&assets_root().join("manifest.ron"))
}

#[cfg(test)]
mod root_tests {
    use super::*;

    #[test]
    fn env_wins_then_exe_then_cwd_then_dev() {
        let t = std::env::temp_dir().join(format!("wm_root_{}", std::process::id()));
        let exe = t.join("exe");
        let cwd = t.join("cwd");
        for d in [&exe, &cwd] {
            std::fs::create_dir_all(d.join("assets")).ok();
        }
        std::fs::create_dir_all(&cwd).ok();
        let dev = PathBuf::from("dev");
        assert_eq!(
            pick_assets_root(
                Some("E".into()),
                Some(exe.clone()),
                cwd.clone(),
                dev.clone()
            ),
            PathBuf::from("E")
        );
        // nothing prepared anywhere -> dev
        assert_eq!(
            pick_assets_root(None, Some(exe.clone()), cwd.clone(), dev.clone()),
            dev
        );
        std::fs::write(cwd.join("manifest.ron"), "").unwrap();
        assert_eq!(
            pick_assets_root(None, Some(exe.clone()), cwd.clone(), dev.clone()),
            cwd
        );
        std::fs::write(exe.join("assets").join("manifest.ron"), "").unwrap();
        assert_eq!(
            pick_assets_root(None, Some(exe.clone()), cwd.clone(), dev),
            exe.join("assets")
        );
        std::fs::remove_dir_all(&t).ok();
    }
}

/// The commit and date this build was made from (see `build.rs`); a `+` after
/// the hash means uncommitted changes.
pub const BUILD_COMMIT: &str = env!("WM_BUILD_HASH");
pub const BUILD_DATE: &str = env!("WM_BUILD_DATE");
