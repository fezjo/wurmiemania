//! Bitmap "font" loader for the original `items/*_sa.bmp` textures.
//!
//! Findings (see `ASSETS.md` for the full write-up):
//!
//! * There is no single packed atlas in the distribution.
//! * Each `*_sa.bmp` file is one pre-rendered text image with a real alpha
//!   channel (32-bpp items) or an opaque RGB image (pictures/swatches).
//! * Single-character files (`a_sa`, `b_sa`, ..., `0_sa`, `9_sa`) contain the
//!   **uppercase** glyph for that letter. The file name is lowercase, the pixel
//!   content is `A`..`Z`. This loader maps `a` -> `'A'` accordingly and
//!   uppercases composed text.
//! * Multi-character files (`press_a_key_sa`, `main_menu_sa`, ...) are
//!   pre-rendered labels, not atlases. They are indexed by their stem without
//!   the `_sa` suffix (`press_a_key_sa.bmp` -> `press_a_key`).
//! * The single-character glyph textures are padded: the visible ink is
//!   top-aligned around y=1 in a 32-pixel-high canvas, and the canvas width is
//!   rounded up to a multiple of 16. The manifest stores the tight alpha
//!   bounding box; advances are estimated from that box because the original
//!   per-glyph advance table was not shipped.

use std::cell::RefCell;
use std::collections::HashMap;

use anyhow::{bail, Context, Result};
use macroquad::prelude::Color;
use macroquad::prelude::{
    draw_text_ex, measure_text, DrawTextureParams, FilterMode, Rect, TextParams, Texture2D, Vec2,
};

use crate::assets::{
    texture_from_entry, texture_from_png_bytes, white_texture_from_entry, AssetManifest, Sprite,
};
use crate::config;
use crate::cooper::{CooperRenderer, LABEL_SIZE_PX};
use crate::label_text::LABELS;

const SPACE_ADVANCE: f32 = 9.0;
const LINE_HEIGHT: f32 = 32.0;
/// Extra negative tracking for composed fallback labels. The glyph advances
/// include side bearings that the pre-rendered `*_sa` words do not; at 1.0
/// scale a `-4` px pull per pair matches their tight, connected look.
const COMPOSED_TRACKING: f32 = -4.0;

struct Glyph {
    sprite: Sprite,
    /// Same alpha mask with all visible pixels forced to white.
    white: Texture2D,
    meta: crate::assets::GlyphMeta,
}

/// Loaded glyph set plus the pre-rendered UI labels.
pub struct Font {
    glyphs: HashMap<char, Glyph>,
    labels: HashMap<String, Sprite>,
    /// Runtime Cooper Black rasteriser; `None` when `assets/fonts/COOPBL.ttf`
    /// is not installed (see [`crate::cooper`]).
    dynamic: Option<CooperRenderer>,
    /// When true (and the font file is present) *all* text, including the
    /// shipped pre-rendered labels, is drawn with the dynamic rasteriser.
    /// See [`dynamic_font_enabled`].
    dynamic_all: bool,
    /// Label stem -> (text, ink colour) for re-rendering shipped labels.
    label_text: HashMap<&'static str, (&'static str, [f32; 3])>,
    /// Rendered dynamic strings: text -> (white ink + shadow texture, advance).
    dynamic_cache: RefCell<HashMap<(String, bool), (Texture2D, f32)>>,
}

/// Default for routing **all** text through the dynamic Cooper Black
/// rasteriser. Override at runtime with `WURMIEMANIA_DYNAMIC_FONT=0|1`
/// (also `false|true|off|on`). Has no effect without `assets/fonts/COOPBL.ttf`.
pub const DYNAMIC_FONT_DEFAULT: bool = true;

/// Resolve the dynamic-font toggle from [`DYNAMIC_FONT_DEFAULT`] and the
/// `WURMIEMANIA_DYNAMIC_FONT` environment variable.
pub fn dynamic_font_enabled() -> bool {
    match std::env::var("WURMIEMANIA_DYNAMIC_FONT") {
        Ok(v) => match v.trim().to_ascii_lowercase().as_str() {
            "0" | "false" | "off" | "no" => false,
            "1" | "true" | "on" | "yes" => true,
            _ => DYNAMIC_FONT_DEFAULT,
        },
        Err(_) => DYNAMIC_FONT_DEFAULT,
    }
}

/// Upper bound on cached dynamic strings before the cache is flushed.
const DYNAMIC_CACHE_LIMIT: usize = 512;

impl Font {
    /// Load all glyphs and labels from the prepared item PNGs.
    pub fn load(manifest: &AssetManifest) -> Result<Self> {
        if !config::assets_prepared() {
            bail!("assets are not prepared; run `cargo run --bin prepare_assets` from game/");
        }
        let root = config::assets_root();
        let mut glyphs = HashMap::new();
        let mut labels = HashMap::new();

        for entry in &manifest.entries {
            if entry.category != "items" {
                continue;
            }
            if let Some(meta) = &entry.glyph {
                let sprite = texture_from_entry(&root, entry)?;
                sprite.set_filter(FilterMode::Linear);
                let white = white_texture_from_entry(&root, entry)?;
                white.set_filter(FilterMode::Linear);
                // Also expose single-character glyphs as labels, so UI code
                // can address them by stem (`1`, `a`, ...) just like the
                // original `menu_items.dat` does.
                let stem = entry
                    .name
                    .strip_suffix("_sa")
                    .unwrap_or(&entry.name)
                    .to_string();
                labels.insert(stem, sprite.clone());
                glyphs.insert(
                    meta.ch,
                    Glyph {
                        sprite,
                        white,
                        meta: meta.clone(),
                    },
                );
            } else if entry.label || entry.name.ends_with("_sa") {
                let sprite = texture_from_entry(&root, entry)?;
                sprite.set_filter(FilterMode::Linear);
                // Index labels without the `_sa` suffix: `press_a_key_sa`
                // becomes `press_a_key`.
                let label_name = entry
                    .name
                    .strip_suffix("_sa")
                    .unwrap_or(&entry.name)
                    .to_string();
                labels.insert(label_name, sprite);
            }
        }

        // Port-only title-case label, embedded so it survives asset
        // regeneration. `VOLUME` had no original texture; the rendered PNG
        // matches the pre-rendered serif labels better than composed capitals.
        let volume = texture_from_png_bytes(include_bytes!("../assets/labels/menu/volume_sa.png"))
            .context("loading embedded volume label")?;
        volume.set_filter(FilterMode::Linear);
        labels.insert("volume".to_string(), volume);

        if glyphs.is_empty() {
            bail!("no glyph textures found in the asset manifest");
        }

        let dynamic = CooperRenderer::load(&root);
        let dynamic_all = dynamic.is_some() && dynamic_font_enabled();
        let label_text = LABELS
            .iter()
            .map(|(stem, text, c)| {
                (
                    *stem,
                    (
                        *text,
                        [
                            c[0] as f32 / 255.0,
                            c[1] as f32 / 255.0,
                            c[2] as f32 / 255.0,
                        ],
                    ),
                )
            })
            .collect();
        Ok(Self {
            glyphs,
            labels,
            dynamic,
            dynamic_all,
            label_text,
            dynamic_cache: RefCell::new(HashMap::new()),
        })
    }

    /// True when every piece of text is drawn dynamically (toggle + font).
    pub fn dynamic_all(&self) -> bool {
        self.dynamic_all
    }

    /// Draw a shipped label *by stem* (`"bonus"`, `"5c"`, ...) with the
    /// dynamic rasteriser, using the label's own text and ink colour times
    /// `color`, like the original sprite tint. Returns false when the toggle
    /// is off or the stem has no text (pictures, swatches).
    pub fn draw_named_dynamic(&self, name: &str, x: f32, y: f32, scale: f32, color: Color) -> bool {
        if !self.dynamic_all {
            return false;
        }
        self.draw_named_dynamic_any(name, x, y, scale, color)
    }

    /// Like [`Font::draw_named_dynamic`] but ignores the dynamic-font toggle:
    /// the last resort for a label whose image is missing. Still needs the
    /// font file and a text entry for the label.
    pub fn draw_named_dynamic_any(
        &self,
        name: &str,
        x: f32,
        y: f32,
        scale: f32,
        color: Color,
    ) -> bool {
        let Some((text, ink)) = self.label_text.get(name) else {
            return false;
        };
        let tint = Color::new(
            color.r * ink[0],
            color.g * ink[1],
            color.b * ink[2],
            color.a,
        );
        // `Nc` (cyan team digits) sit on the normal baseline; other digit
        // labels (white `1`..`12`, `50b`...) are raised.
        let raise = text.chars().all(|c| c.is_ascii_digit()) && !name.ends_with('c');
        self.draw_dynamic_forced(text, x, y, scale, tint, raise)
            .is_some()
    }

    /// Composed-text replacement used by the `draw_text*` family when the
    /// dynamic font is on: uppercase, one line per `\n`. `cyan` tints like
    /// the original cyan glyph sprites (non-white variants).
    fn draw_composed_dynamic(
        &self,
        text: &str,
        x: f32,
        y: f32,
        scale: f32,
        color: Color,
        cyan: bool,
    ) -> f32 {
        let tint = if cyan {
            Color::new(color.r * 0.0, color.g, color.b, color.a)
        } else {
            color
        };
        let mut widest = 0.0_f32;
        for (i, line) in text.split('\n').enumerate() {
            let w = self
                .draw_dynamic(
                    &line.to_uppercase(),
                    x,
                    y + LINE_HEIGHT * scale * i as f32,
                    scale,
                    tint,
                )
                .unwrap_or(0.0);
            widest = widest.max(w);
        }
        widest
    }

    /// True when arbitrary text can be rendered in the shipped-label style.
    pub fn has_dynamic(&self) -> bool {
        self.dynamic_all
    }

    /// Advance width of `text` in the dynamic Cooper Black style (logical
    /// pixels at `scale`); `None` without the font file.
    pub fn measure_dynamic(&self, text: &str, scale: f32) -> Option<f32> {
        let r = self.dynamic.as_ref().filter(|_| self.dynamic_all)?;
        Some(r.measure(text, LABEL_SIZE_PX) * scale)
    }

    /// Draw arbitrary text like a shipped `*_sa` label (Cooper Black, soft
    /// shadow). `x`/`y` are the top-left of the label box, the same
    /// convention as [`Font::draw_label`]; `color` tints the ink and the
    /// shadow stays black. Always rasterised at the shipped 18 px and then
    /// scaled with linear filtering, exactly like the pre-rendered labels
    /// (which the setup screen draws at 1.1x), so both look equally soft.
    /// Returns the advance width, or `None` when the font file is missing
    /// (caller should fall back to composed glyphs).
    pub fn draw_dynamic(
        &self,
        text: &str,
        x: f32,
        y: f32,
        scale: f32,
        color: Color,
    ) -> Option<f32> {
        let raise = !text.is_empty() && text.chars().all(|c| c.is_ascii_digit());
        self.draw_dynamic_opts(text, x, y, scale, color, raise)
    }

    /// [`Font::draw_dynamic`] with explicit digit raise (see
    /// [`CooperRenderer::render_opts`]).
    pub fn draw_dynamic_opts(
        &self,
        text: &str,
        x: f32,
        y: f32,
        scale: f32,
        color: Color,
        raise_digits: bool,
    ) -> Option<f32> {
        if !self.dynamic_all {
            return None;
        }
        self.draw_dynamic_forced(text, x, y, scale, color, raise_digits)
    }

    /// [`Font::draw_dynamic_opts`] without the toggle check.
    fn draw_dynamic_forced(
        &self,
        text: &str,
        x: f32,
        y: f32,
        scale: f32,
        color: Color,
        raise_digits: bool,
    ) -> Option<f32> {
        self.draw_dynamic_xy(text, x, y, scale, scale, color, raise_digits)
    }

    /// Dynamic text with separate horizontal and vertical scale (the welcome
    /// marquee stretches its letters like the original sprites).
    pub fn draw_text_xy(&self, text: &str, x: f32, y: f32, sx: f32, sy: f32, color: Color) -> f32 {
        let raise = !text.is_empty() && text.chars().all(|c| c.is_ascii_digit());
        if self.dynamic_all {
            if let Some(w) = self.draw_dynamic_xy(text, x, y, sx, sy, color, raise) {
                return w;
            }
        }
        self.draw_text(text, x, y, sx, color)
    }

    #[allow(clippy::too_many_arguments)]
    fn draw_dynamic_xy(
        &self,
        text: &str,
        x: f32,
        y: f32,
        sx: f32,
        sy: f32,
        color: Color,
        raise_digits: bool,
    ) -> Option<f32> {
        let renderer = self.dynamic.as_ref()?;
        if text.is_empty() {
            return Some(0.0);
        }
        let mut cache = self.dynamic_cache.borrow_mut();
        if cache.len() >= DYNAMIC_CACHE_LIMIT {
            cache.clear();
        }
        let key = (text.to_string(), raise_digits);
        let (texture, advance) = cache.entry(key).or_insert_with(|| {
            let lab = renderer.render_opts(text, LABEL_SIZE_PX, [255, 255, 255], raise_digits);
            let texture = Texture2D::from_rgba8(lab.width as u16, lab.height as u16, &lab.rgba);
            texture.set_filter(FilterMode::Linear);
            (texture, lab.advance)
        });
        let size = texture.size();
        macroquad::prelude::draw_texture_ex(
            texture,
            x,
            y,
            color,
            DrawTextureParams {
                dest_size: Some(Vec2::new(size.x * sx, size.y * sy)),
                ..Default::default()
            },
        );
        Some(*advance * sx)
    }

    /// Dynamic Cooper text when available, else the composed-glyph
    /// [`Font::draw_text`]. Single-line only (`\n` uses the fallback).
    pub fn draw_text_dyn(&self, text: &str, x: f32, y: f32, scale: f32, color: Color) -> f32 {
        if !text.contains('\n') {
            if let Some(w) = self.draw_dynamic(text, x, y, scale, color) {
                return w;
            }
        }
        self.draw_text(text, x, y, scale, color)
    }

    /// Matching measure for [`Font::draw_text_dyn`].
    pub fn measure_text_dyn(&self, text: &str, scale: f32) -> f32 {
        self.measure_dynamic(text, scale)
            .unwrap_or_else(|| self.measure_text(text, scale))
    }

    /// Draw a glyph's whole texture stretched to `w` x `h` around the centre
    /// `(cx, cy)`, like a `TGLHUDSprite` (the marquee sprites).
    pub fn draw_glyph_stretched(&self, ch: char, cx: f32, cy: f32, w: f32, h: f32, color: Color) {
        if let Some(glyph) = self.glyphs.get(&ch.to_ascii_uppercase()) {
            macroquad::prelude::draw_texture_ex(
                &glyph.sprite.texture,
                cx - w * 0.5,
                cy - h * 0.5,
                color,
                DrawTextureParams {
                    dest_size: Some(Vec2::new(w, h)),
                    ..Default::default()
                },
            );
        }
    }

    pub fn glyph_count(&self) -> usize {
        self.glyphs.len()
    }

    pub fn label_count(&self) -> usize {
        self.labels.len()
    }

    pub fn has_glyph(&self, ch: char) -> bool {
        self.glyphs.contains_key(&ch.to_ascii_uppercase())
    }

    /// Tight ink height of a single glyph, in source pixels. Used to make
    /// composed fallback numbers (13, 14) match the 15-px pre-rendered
    /// two-digit labels instead of inheriting each digit's natural height.
    pub fn glyph_ink_height(&self, ch: char) -> Option<u32> {
        self.glyphs
            .get(&ch.to_ascii_uppercase())
            .map(|glyph| glyph.meta.h)
    }

    /// Draw uppercase-composed text. `y` is the top of the 32-pixel line box.
    /// Returns the advance width in logical pixels.
    pub fn draw_text(&self, text: &str, x: f32, y: f32, scale: f32, color: Color) -> f32 {
        self.draw_text_impl(text, x, y, scale, 1.0, 0.0, false, color)
    }

    /// Same as [`Font::draw_text`], but uses the white glyph masks. The
    /// original `items/*_sa` letter glyphs are cyan, so this is required when
    /// a composed label must match the white pre-rendered setup labels.
    pub fn draw_text_white(&self, text: &str, x: f32, y: f32, scale: f32) -> f32 {
        self.draw_text_impl(
            text,
            x,
            y,
            scale,
            1.0,
            0.0,
            true,
            Color::new(1.0, 1.0, 1.0, 1.0),
        )
    }

    /// Draw composed text with a horizontal condense factor. The pre-rendered
    /// `*_sa` words are narrower than the raw glyph advances; using this for
    /// fallback labels removes the wide inter-letter gaps that made `MINUS`
    /// overflow its column and `13`/`14` look detached.
    pub fn draw_text_condensed(
        &self,
        text: &str,
        x: f32,
        y: f32,
        scale: f32,
        x_scale: f32,
        color: Color,
    ) -> f32 {
        self.draw_text_impl(text, x, y, scale, x_scale, COMPOSED_TRACKING, false, color)
    }

    /// White-mask version of [`Font::draw_text_condensed`].
    pub fn draw_text_white_condensed(
        &self,
        text: &str,
        x: f32,
        y: f32,
        scale: f32,
        x_scale: f32,
    ) -> f32 {
        self.draw_text_impl(
            text,
            x,
            y,
            scale,
            x_scale,
            COMPOSED_TRACKING,
            true,
            Color::new(1.0, 1.0, 1.0, 1.0),
        )
    }

    #[allow(clippy::too_many_arguments)]
    fn draw_text_impl(
        &self,
        text: &str,
        x: f32,
        y: f32,
        scale: f32,
        x_scale: f32,
        tracking: f32,
        white: bool,
        color: Color,
    ) -> f32 {
        if self.dynamic_all {
            return self.draw_composed_dynamic(text, x, y, scale, color, !white);
        }
        let start_x = x;
        let mut pen = x;
        let mut line_y = y;

        for raw in text.chars() {
            if raw == '\n' {
                pen = start_x;
                line_y += LINE_HEIGHT * scale;
                continue;
            }
            if raw == ' ' {
                pen += SPACE_ADVANCE * scale * x_scale + tracking * scale;
                continue;
            }

            let ch = raw.to_ascii_uppercase();
            if let Some(glyph) = self.glyphs.get(&ch) {
                let meta = &glyph.meta;
                // All original text textures are top-aligned: the visible ink
                // starts near y=1 in a 32-high canvas. Keep that offset so
                // 16-high punctuation lines up with the letters.
                let y_offset = meta.y as f32;
                let dest = Vec2::new(pen, line_y + y_offset * scale);
                let dest_size = Vec2::new(meta.w as f32 * scale * x_scale, meta.h as f32 * scale);
                let texture = if white {
                    &glyph.white
                } else {
                    &glyph.sprite.texture
                };
                macroquad::prelude::draw_texture_ex(
                    texture,
                    dest.x,
                    dest.y,
                    color,
                    DrawTextureParams {
                        dest_size: Some(dest_size),
                        source: Some(Rect::new(
                            meta.x as f32,
                            meta.y as f32,
                            meta.w as f32,
                            meta.h as f32,
                        )),
                        ..Default::default()
                    },
                );
                pen += meta.advance * scale * x_scale + tracking * scale;
            } else {
                // Missing glyphs (punctuation outside the bitmap set, ...)
                // fall back to macroquad's default font.
                let size = 18.0 * scale * x_scale;
                let dims = draw_text_ex(
                    raw.to_string(),
                    pen,
                    line_y + 26.0 * scale,
                    TextParams {
                        font_size: size as u16,
                        color,
                        ..Default::default()
                    },
                );
                pen += dims.width + tracking * scale;
            }
        }

        pen - x
    }

    /// Advance width of composed text with the same horizontal condense.
    pub fn measure_text_condensed(&self, text: &str, scale: f32, x_scale: f32) -> f32 {
        if self.dynamic_all {
            return self
                .measure_dynamic(&text.to_uppercase(), scale)
                .unwrap_or(0.0);
        }
        let mut width = 0.0_f32;
        for raw in text.chars() {
            if raw == ' ' {
                width += SPACE_ADVANCE * scale * x_scale + COMPOSED_TRACKING * scale;
            } else if let Some(glyph) = self.glyphs.get(&raw.to_ascii_uppercase()) {
                width += glyph.meta.advance * scale * x_scale + COMPOSED_TRACKING * scale;
            } else {
                let dims = measure_text(raw.to_string(), None, 18, 1.0);
                width += dims.width * scale * x_scale + COMPOSED_TRACKING * scale;
            }
        }
        width
    }

    pub fn measure_text(&self, text: &str, scale: f32) -> f32 {
        if self.dynamic_all {
            return self
                .measure_dynamic(&text.to_uppercase(), scale)
                .unwrap_or(0.0);
        }
        let mut width = 0.0_f32;
        for raw in text.chars() {
            if raw == ' ' {
                width += SPACE_ADVANCE * scale;
            } else if let Some(glyph) = self.glyphs.get(&raw.to_ascii_uppercase()) {
                width += glyph.meta.advance * scale;
            } else {
                let dims = measure_text(raw.to_string(), None, 18, 1.0);
                width += dims.width * scale;
            }
        }
        width
    }

    pub fn label(&self, name: &str) -> Option<&Texture2D> {
        self.labels.get(name).map(|sprite| &sprite.texture)
    }

    /// Full sprite for a pre-rendered label, including its tight ink bounds.
    pub fn label_sprite(&self, name: &str) -> Option<&Sprite> {
        self.labels.get(name)
    }

    /// Draw a pre-rendered label by its stem without `_sa`, for example
    /// `press_a_key` for `press_a_key_sa.bmp`.
    pub fn draw_label(&self, name: &str, x: f32, y: f32, scale: f32, color: Color) -> bool {
        if let Some(sprite) = self.labels.get(name) {
            macroquad::prelude::draw_texture_ex(
                &sprite.texture,
                x,
                y,
                color,
                DrawTextureParams {
                    dest_size: Some(Vec2::new(
                        sprite.width as f32 * scale,
                        sprite.height as f32 * scale,
                    )),
                    ..Default::default()
                },
            );
            true
        } else {
            false
        }
    }

    /// Draw a label at an explicit logical size. The original menu system
    /// stores these natural sizes in `menu_items.dat`, so callers should use
    /// that table rather than the padded BMP canvas dimensions.
    pub fn draw_label_sized(
        &self,
        name: &str,
        x: f32,
        y: f32,
        width: f32,
        height: f32,
        color: Color,
    ) -> bool {
        if let Some(sprite) = self.labels.get(name) {
            macroquad::prelude::draw_texture_ex(
                &sprite.texture,
                x,
                y,
                color,
                DrawTextureParams {
                    dest_size: Some(Vec2::new(width, height)),
                    ..Default::default()
                },
            );
            true
        } else {
            false
        }
    }

    pub fn label_present(&self, name: &str) -> bool {
        self.labels.contains_key(name)
    }
}

/// Map an item file stem to the character it represents.
///
/// Single lowercase letters represent uppercase glyphs (`a_sa` is `A`).
/// A handful of punctuation glyphs use Slovak names taken from `keys.dat`.
pub fn glyph_char_for_stem(stem: &str) -> Option<char> {
    let base = stem.strip_suffix("_sa").unwrap_or(stem);
    let mut chars = base.chars();
    if let (Some(first), None) = (chars.next(), chars.next()) {
        if first.is_ascii_lowercase() {
            return Some(first.to_ascii_uppercase());
        }
        if first.is_ascii_digit() {
            return Some(first);
        }
    }

    match base {
        "bodka" => Some('.'),
        "ciarka" => Some(','),
        "bodkociarka" => Some(';'),
        "dvojbodka" => Some(':'),
        "apostrof" => Some('\''),
        "rovnasa" => Some('='),
        "zatvorkaleft" => Some('['),
        "zatvorkaright" => Some(']'),
        "lomnitko" => Some('/'),
        "lomnitkoopacne" => Some('\\'),
        _ => None,
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn maps_letters_to_uppercase_glyphs() {
        assert_eq!(glyph_char_for_stem("a_sa"), Some('A'));
        assert_eq!(glyph_char_for_stem("z_sa"), Some('Z'));
        assert_eq!(glyph_char_for_stem("0_sa"), Some('0'));
    }

    #[test]
    fn maps_named_punctuation() {
        assert_eq!(glyph_char_for_stem("bodka_sa"), Some('.'));
        assert_eq!(glyph_char_for_stem("bodkociarka_sa"), Some(';'));
        assert_eq!(glyph_char_for_stem("lomnitko_sa"), Some('/'));
        assert_eq!(glyph_char_for_stem("press_a_key_sa"), None);
        assert_eq!(glyph_char_for_stem("0c_sa"), None);
    }
}
