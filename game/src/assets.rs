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

/// Decode a converted PNG and create a macroquad texture, applying a colour
/// key for opaque RGB sources.
pub fn texture_from_entry(root: &Path, entry: &AssetEntry) -> Result<Sprite> {
    let path = entry.png_path(root);
    let bytes = fs::read(&path).with_context(|| format!("reading {}", path.display()))?;
    let decoded =
        image::load_from_memory(&bytes).with_context(|| format!("decoding {}", path.display()))?;

    let rgba = if entry.has_alpha {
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

    let (width, height) = rgba.dimensions();
    let image = macroquad::texture::Image {
        bytes: rgba.into_raw(),
        width: width as u16,
        height: height as u16,
    };
    let texture = Texture2D::from_image(&image);
    texture.set_filter(FilterMode::Nearest);

    Ok(Sprite {
        texture,
        width,
        height,
    })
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
        assert_eq!(frame.playfield_y, 57.0);
        assert_eq!(crate::config::PLAYFIELD_DRAW_WIDTH, 607.0);
        assert_eq!(crate::config::PLAYFIELD_DRAW_HEIGHT, 407.0);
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
