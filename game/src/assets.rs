//! Asset manifest and runtime texture loading.
//!
//! `prepare_assets` converts the original BMPs to PNG and writes
//! `assets/manifest.ron`. The manifest records the original bit depth, whether
//! a 32-bpp item really used its alpha byte, and the transparency colour key
//! recovered from 24-bit sprites.
//!
//! Runtime loading deliberately applies the colour key to an RGBA copy while
//! leaving the RGB values untouched, so the source PNGs stay an exact
//! 24-bit RGB representation of the original art.

use std::collections::HashMap;
use std::fs;
use std::path::{Path, PathBuf};

use anyhow::{bail, Context, Result};
use macroquad::prelude::{FilterMode, Texture2D};
use serde::{Deserialize, Serialize};

use crate::config;

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct FrameInfo {
    pub width: u32,
    pub height: u32,
    pub playfield_x: f32,
    pub playfield_y: f32,
    pub playfield_width: u32,
    pub playfield_height: u32,
}

impl FrameInfo {
    pub fn original() -> Self {
        Self {
            width: config::FRAME_WIDTH,
            height: config::FRAME_HEIGHT,
            playfield_x: config::PLAYFIELD_X,
            playfield_y: config::PLAYFIELD_Y,
            playfield_width: config::PLAYFIELD_WIDTH,
            playfield_height: config::PLAYFIELD_HEIGHT,
        }
    }
}

#[derive(Debug, Clone, Default, Serialize, Deserialize)]
pub struct ManifestStats {
    pub gfx_count: u32,
    pub item_count: u32,
    pub items_with_alpha: u32,
    pub items_without_alpha: u32,
    /// How many 24-bit sprites use each top-left colour key.
    pub color_key_histogram: Vec<(String, u32)>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct GlyphMeta {
    /// Character represented by this glyph texture.
    pub ch: char,
    /// Tight alpha bounding box inside the source texture.
    pub x: u32,
    pub y: u32,
    pub w: u32,
    pub h: u32,
    /// Height of the source texture (16 or 32 for the item labels).
    pub source_height: u32,
    /// Approximate horizontal advance. The original per-glyph advance was not
    /// stored in the distribution; this is derived from the tight bbox.
    pub advance: f32,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct AssetEntry {
    pub name: String,
    /// `"gfx"` or `"items"`.
    pub category: String,
    /// Path relative to the assets root, always a PNG.
    pub png: String,
    pub width: u32,
    pub height: u32,
    pub source_bpp: u16,
    /// True when the source BMP carried a real alpha channel (32-bpp items).
    pub has_alpha: bool,
    /// Top-left colour used as the transparency key for opaque 24-bit BMPs.
    pub color_key: Option<[u8; 3]>,
    /// Set for single-character UI glyph textures.
    pub glyph: Option<GlyphMeta>,
    /// Set for pre-rendered `*_sa` text textures such as `press_a_key`.
    pub label: bool,
}

impl AssetEntry {
    pub fn key(&self) -> String {
        format!("{}/{}", self.category, self.name)
    }

    pub fn png_path(&self, root: &Path) -> PathBuf {
        root.join(&self.png)
    }
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct AssetManifest {
    pub format_version: u32,
    pub generated_by: String,
    pub source: String,
    pub frame: FrameInfo,
    pub notes: Vec<String>,
    pub stats: ManifestStats,
    pub entries: Vec<AssetEntry>,
}

impl AssetManifest {
    pub fn load_from(root: &Path) -> Result<Self> {
        let path = root.join("manifest.ron");
        let text =
            fs::read_to_string(&path).with_context(|| format!("reading {}", path.display()))?;
        let manifest: Self =
            ron::from_str(&text).with_context(|| format!("parsing {}", path.display()))?;
        if manifest.format_version != 1 {
            bail!(
                "unsupported asset manifest version {} (expected 1)",
                manifest.format_version
            );
        }
        Ok(manifest)
    }

    pub fn find(&self, category: &str, name: &str) -> Option<&AssetEntry> {
        self.entries
            .iter()
            .find(|entry| entry.category == category && entry.name == name)
    }

    pub fn gfx_entries(&self) -> impl Iterator<Item = &AssetEntry> {
        self.entries.iter().filter(|entry| entry.category == "gfx")
    }

    pub fn item_entries(&self) -> impl Iterator<Item = &AssetEntry> {
        self.entries
            .iter()
            .filter(|entry| entry.category == "items")
    }

    pub fn labels(&self) -> impl Iterator<Item = &AssetEntry> {
        self.entries.iter().filter(|entry| entry.label)
    }

    pub fn glyph(&self, ch: char) -> Option<&AssetEntry> {
        self.entries
            .iter()
            .find(|entry| entry.glyph.as_ref().is_some_and(|glyph| glyph.ch == ch))
    }
}

/// A GPU texture plus its logical dimensions.
#[derive(Debug, Clone)]
pub struct Sprite {
    pub texture: Texture2D,
    pub width: u32,
    pub height: u32,
    /// Tight visible bounds `(x, y, width, height)` inside the padded canvas.
    /// The original `items/*_sa.bmp` labels put their ink in the top-left of a
    /// 32-pixel-high canvas while `menu_items.dat` stores a smaller box; using
    /// the full canvas or cropping blindly clips the bottom/right of glyphs.
    pub ink: (u32, u32, u32, u32),
}

impl Sprite {
    pub fn set_filter(&self, filter: FilterMode) {
        self.texture.set_filter(filter);
    }
}

/// Runtime asset registry. Textures are loaded lazily and cached by
/// `category/name`.
pub struct Assets {
    root: PathBuf,
    manifest: AssetManifest,
    cache: HashMap<String, Sprite>,
}

impl Assets {
    pub fn load() -> Result<Self> {
        let root = config::assets_root();
        let manifest = AssetManifest::load_from(&root)?;
        Ok(Self {
            root,
            manifest,
            cache: HashMap::new(),
        })
    }

    pub fn root(&self) -> &Path {
        &self.root
    }

    pub fn manifest(&self) -> &AssetManifest {
        &self.manifest
    }

    pub fn find(&self, category: &str, name: &str) -> Option<&AssetEntry> {
        self.manifest.find(category, name)
    }

    pub fn is_cached(&self, entry: &AssetEntry) -> bool {
        self.cache.contains_key(&entry.key())
    }

    /// Load an entry if it is not cached yet.
    pub fn ensure_loaded(&mut self, entry: &AssetEntry) -> Result<()> {
        let key = entry.key();
        if self.cache.contains_key(&key) {
            return Ok(());
        }
        let sprite = texture_from_entry(&self.root, entry)
            .with_context(|| format!("loading texture {key}"))?;
        self.cache.insert(key, sprite);
        Ok(())
    }

    pub fn get(&self, entry: &AssetEntry) -> Option<&Sprite> {
        self.cache.get(&entry.key())
    }

    pub fn ensure_loaded_by_name(&mut self, category: &str, name: &str) -> Result<()> {
        let entry = self
            .manifest
            .find(category, name)
            .with_context(|| format!("asset {category}/{name} not in manifest"))?
            .clone();
        self.ensure_loaded(&entry)
    }
}

/// Light effects that are additive glows on a near-black background rather
/// than masked sprites. Their RGB is kept; alpha is derived from brightness in
/// `texture_from_entry`.
///
/// `shot`/`fire_ball` are the killer and bonus fireballs. Their source BMPs
/// have a black-to-dark-red gradient around the flame, so the exact colour key
/// leaves a visible dark square. `mystNN` (bonus beam) and `atomicNNN` (cloud)
/// have the same problem.
fn uses_brightness_alpha(name: &str) -> bool {
    fn numbered(name: &str, prefix: &str) -> bool {
        name.strip_prefix(prefix)
            .is_some_and(|suffix| !suffix.is_empty() && suffix.bytes().all(|b| b.is_ascii_digit()))
    }
    name == "shot"
        || name == "fire_ball"
        || numbered(name, "myst")
        || numbered(name, "atomic")
}

/// Replace alpha with the pixel's brightest colour channel. Near-black pixels
/// become transparent; the bright glow core stays opaque.
fn apply_brightness_alpha(rgba: &mut image::RgbaImage) {
    for pixel in rgba.pixels_mut() {
        let [r, g, b, _] = pixel.0;
        pixel.0[3] = r.max(g).max(b);
    }
}

/// Bonus icon tiles are opaque; see `texture_from_entry`.
fn is_bonus_icon(name: &str) -> bool {
    matches!(
        name,
        "cherry1" | "cherry2"
            | "fire1" | "fire2" | "fire3"
            | "bomb1" | "bomb2" | "bomb3"
            | "heart1" | "heart2"
            | "poison1" | "poison2"
    ) || name.starts_with("b_up_")
        || name.starts_with("b_down_")
        || name.starts_with("b_digger_")
        || name.starts_with("b_xonix_")
        || name.starts_with("b_no_rocket_")
        || name.starts_with("b_no_virus_")
}

/// Decode a converted PNG and create a macroquad texture, applying a colour
/// key for opaque RGB sources.
pub fn texture_from_entry(root: &Path, entry: &AssetEntry) -> Result<Sprite> {
    let path = entry.png_path(root);
    let bytes = fs::read(&path).with_context(|| format!("reading {}", path.display()))?;
    let decoded =
        image::load_from_memory(&bytes).with_context(|| format!("decoding {}", path.display()))?;

    // Bonus icon textures (`b_digger_1`, `cherry1`, …) are deliberately
    // opaque 16x16 tiles with a coloured border. Their top-left pixel is part
    // of the border, not a transparency key. Keying it (the generic gfx rule)
    // erases the frame and leaves the black interior visible.
    let opaque_icon = is_bonus_icon(&entry.name);
    let mut rgba = if entry.has_alpha || opaque_icon {
        decoded.to_rgba8()
    } else {
        let rgb = decoded.to_rgb8();
        let key = entry.color_key.unwrap_or([0, 0, 0]);
        let mut out = image::RgbaImage::new(rgb.width(), rgb.height());
        for (src, dst) in rgb.pixels().zip(out.pixels_mut()) {
            let transparent = src.0 == key;
            *dst = image::Rgba([
                src.0[0],
                src.0[1],
                src.0[2],
                if transparent { 0 } else { 255 },
            ]);
        }
        out
    };

    // Additive light effects (`shot`, `fire_ball`, `mystNN`, `atomicNNN`) have
    // a near-black gradient background rather than one exact key colour.
    // Keying only the exact colour leaves a dark rectangle around the glow
    // (this is what made the atomic cloud look oversized and the fireballs draw
    // on a black square). Derive alpha from brightness instead: black becomes
    // transparent and the glow stays.
    if uses_brightness_alpha(&entry.name) {
        apply_brightness_alpha(&mut rgba);
    }

    Ok(sprite_from_rgba(rgba))
}

/// Decode an embedded PNG (port-only UI labels) into a sprite.
pub fn texture_from_png_bytes(bytes: &[u8]) -> Result<Sprite> {
    let decoded = image::load_from_memory(bytes).context("decoding embedded PNG")?;
    Ok(sprite_from_rgba(decoded.to_rgba8()))
}

fn sprite_from_rgba(rgba: image::RgbaImage) -> Sprite {
    let (width, height) = rgba.dimensions();
    // Tight alpha bounds. Pre-rendered item labels are padded to a 32-px-high
    // canvas, but `menu_items.dat` boxes are smaller; cropping to the ink lets
    // the UI draw the whole glyph without the blank padding.
    let ink = {
        let mut min_x = width;
        let mut min_y = height;
        let mut max_x = 0;
        let mut max_y = 0;
        let mut any = false;
        for (x, y, pixel) in rgba.enumerate_pixels() {
            if pixel.0[3] != 0 {
                any = true;
                min_x = min_x.min(x);
                min_y = min_y.min(y);
                max_x = max_x.max(x);
                max_y = max_y.max(y);
            }
        }
        if any {
            (min_x, min_y, max_x - min_x + 1, max_y - min_y + 1)
        } else {
            (0, 0, width, height)
        }
    };
    let image = macroquad::texture::Image {
        bytes: rgba.into_raw(),
        width: width as u16,
        height: height as u16,
    };
    let texture = Texture2D::from_image(&image);
    texture.set_filter(FilterMode::Nearest);
    Sprite {
        texture,
        width,
        height,
        ink,
    }
}

/// White-tinted copy of an item texture, preserving its alpha mask. Used to
/// draw composed labels in the same white as the pre-rendered setup labels;
/// the single-letter glyphs in `items/*_sa` are cyan, so a white tint cannot
/// produce white text from the normal texture.
pub fn white_texture_from_entry(root: &Path, entry: &AssetEntry) -> Result<Texture2D> {
    let path = entry.png_path(root);
    let bytes = fs::read(&path).with_context(|| format!("reading {}", path.display()))?;
    let decoded =
        image::load_from_memory(&bytes).with_context(|| format!("decoding {}", path.display()))?;
    let mut rgba = decoded.to_rgba8();
    for pixel in rgba.pixels_mut() {
        // Only recolour the bright cyan glyph core. The source glyphs also
        // contain dark, partially transparent shadow pixels; forcing those
        // white produced a visible white halo.
        let [r, g, b, a] = pixel.0;
        if g > 128 && b > 128 && r < 128 {
            pixel.0 = [255, 255, 255, a];
        }
    }
    let (width, height) = rgba.dimensions();
    let image = macroquad::texture::Image {
        bytes: rgba.into_raw(),
        width: width as u16,
        height: height as u16,
    };
    let texture = Texture2D::from_image(&image);
    texture.set_filter(FilterMode::Linear);
    Ok(texture)
}

/// A compact human-readable description of a colour key for the asset browser.
pub fn color_key_string(key: Option<[u8; 3]>) -> String {
    match key {
        Some([r, g, b]) => format!("#{r:02X}{g:02X}{b:02X}"),
        None => "-".to_string(),
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn frame_matches_original() {
        let frame = FrameInfo::original();
        assert_eq!(frame.width, 640);
        assert_eq!(frame.height, 480);
        assert_eq!(frame.playfield_width, 608);
        assert_eq!(frame.playfield_height, 408);
        assert_eq!(frame.playfield_x, 16.0);
        assert_eq!(frame.playfield_y, 56.0);
        assert_eq!(crate::config::PLAYFIELD_DRAW_WIDTH, 608.0);
        assert_eq!(crate::config::PLAYFIELD_DRAW_HEIGHT, 408.0);
    }

    #[test]
    fn light_effect_textures_use_brightness_alpha() {
        // Fireballs and the existing beam/cloud effects.
        for name in ["shot", "fire_ball", "myst00", "myst47", "atomic001"] {
            assert!(uses_brightness_alpha(name), "{name} must be an additive glow");
        }
        // Masked or opaque sprites must keep the normal key path. In
        // particular the `atomic_bomber_sa` label starts with "atomic" but is
        // not an atomic-cloud frame; overriding its real alpha made the glyph
        // edges disappear and the label look heavier than the others.
        for name in [
            "rocket",
            "digger1",
            "bomb1",
            "cherry1",
            "b_xonix_1",
            "atomic_bomber_sa",
            "atomic",
            "mystery",
        ] {
            assert!(!uses_brightness_alpha(name), "{name} is not a light effect");
        }
    }

    #[test]
    fn fireball_pixels_get_transparent_corners() {
        if !crate::config::assets_prepared() {
            eprintln!("assets not prepared; skipping fireball alpha test");
            return;
        }
        for name in ["shot", "fire_ball"] {
            let path = crate::config::assets_root()
                .join("gfx")
                .join(format!("{name}.png"));
            let mut rgba = image::open(&path)
                .unwrap_or_else(|e| panic!("open {}: {e}", path.display()))
                .to_rgba8();
            apply_brightness_alpha(&mut rgba);
            let (w, h) = rgba.dimensions();
            for (x, y) in [(0, 0), (w - 1, 0), (0, h - 1), (w - 1, h - 1)] {
                assert!(
                    rgba.get_pixel(x, y).0[3] <= 2,
                    "{name} corner ({x},{y}) still opaque"
                );
            }
            assert!(
                rgba.get_pixel(w / 2, h / 2).0[3] > 200,
                "{name} core became transparent"
            );
        }
    }

    #[test]
    fn color_key_formatting() {
        assert_eq!(color_key_string(Some([255, 0, 128])), "#FF0080");
        assert_eq!(color_key_string(None), "-");
    }

    #[test]
    fn prepared_manifest_round_trips() {
        if !crate::config::assets_prepared() {
            eprintln!("assets not prepared; skipping manifest round-trip test");
            return;
        }
        let manifest = AssetManifest::load_from(&crate::config::assets_root()).unwrap();
        assert_eq!(manifest.stats.gfx_count, 307);
        assert_eq!(manifest.stats.item_count, 234);
        assert_eq!(manifest.gfx_entries().count(), 307);
        assert!(manifest.glyph('A').is_some());
        assert!(manifest
            .find("items", "press_a_key_sa")
            .is_some_and(|e| e.label));
    }
}
