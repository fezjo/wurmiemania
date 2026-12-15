//! Dynamic text in the style of the original pre-rendered `items/*_sa` labels.
//!
//! The original labels were rasterised from **Cooper Black at 18 px**, with
//! no hinting, fractional glyph advances and sub-pixel pen positions, then
//! given a soft drop shadow. Matching 184 of the shipped labels this way gave
//! a mean coverage error of 0.11 (see `analysis/tools/font_match/`). This
//! module reproduces that pipeline so arbitrary strings (player names, scores,
//! key names) look like the shipped labels.
//!
//! The rasteriser is pure (`&str -> RGBA bytes`) and does not touch the GPU,
//! so it is unit-testable. [`crate::font::Font`] wraps it with a texture cache.
//!
//! The font file is **not** distributed with the repository (Cooper Black is a
//! commercial font). Place it at `assets/fonts/COOPBL.ttf`; without it
//! [`CooperRenderer::load`] returns `None` and callers fall back to composed
//! glyph sprites.

use std::path::Path;

use ab_glyph::{point, Font, FontVec, PxScale, ScaleFont};
use anyhow::{Context, Result};

/// Pixel size used by almost all original labels (162 of 184 fit 18 px best).
pub const LABEL_SIZE_PX: f32 = 18.0;
/// Row of the baseline inside a label image (capitals occupy rows 2..=13).
/// Measured over the shipped labels: 142 of 184 fit this baseline best; a
/// minority (short capitalised words) sit one row higher and the old-style
/// digits two rows higher, so +-1 px vertical drift vs. a given label is normal.
pub const BASELINE_Y: u32 = 14;
/// Rows that digit-only strings are raised relative to [`BASELINE_Y`].
pub const DIGIT_RAISE: u32 = 3;
/// Column of the pen origin. Shipped labels start their pen at x = 1, so the
/// first glyph's own left bearing decides where its ink begins.
pub const ORIGIN_X: i32 = 1;

/// Drop shadow fitted against the shipped labels: a copy of the ink shifted
/// 3 px right/down, blurred with a Gaussian, drawn *under* the ink.
pub const SHADOW_DX: i32 = 3;
pub const SHADOW_DY: i32 = 3;
pub const SHADOW_SIGMA: f32 = 1.8;
/// Finite kernel radius: the shipped shadows end abruptly 3 px past the blur.
pub const SHADOW_RADIUS: i32 = 3;
pub const SHADOW_STRENGTH: f32 = 1.0;

/// Ink below the baseline (descenders) plus shadow reach.
const BOTTOM_ROWS: u32 = 14;
const COVERAGE_EPS: f32 = 0.02;

/// A rendered label: straight (non-premultiplied) RGBA8, row-major.
#[derive(Debug, Clone)]
pub struct RenderedLabel {
    pub width: u32,
    pub height: u32,
    pub rgba: Vec<u8>,
    /// Pen advance of the whole string in pixels (without shadow).
    pub advance: f32,
}

pub struct CooperRenderer {
    font: FontVec,
}

impl CooperRenderer {
    pub const DEFAULT_PATH: &'static str = "fonts/COOPBL.ttf";

    pub fn from_bytes(bytes: Vec<u8>) -> Result<Self> {
        let font = FontVec::try_from_vec(bytes).context("parsing Cooper Black font data")?;
        Ok(Self { font })
    }

    /// Load `<assets_root>/fonts/COOPBL.ttf` if it exists and parses.
    pub fn load(assets_root: &Path) -> Option<Self> {
        let bytes = crate::source::read(&assets_root.join(Self::DEFAULT_PATH)).ok()?;
        Self::from_bytes(bytes).ok()
    }

    fn scale(&self, size_px: f32) -> PxScale {
        // `PxScale` is the pixel height of ascent+descent, not the em size.
        let upm = self.font.units_per_em().unwrap_or(1000.0);
        PxScale::from(size_px * self.font.height_unscaled() / upm)
    }

    /// Unhinted, fractional advance of `text` at `size_px`, no kerning.
    pub fn measure(&self, text: &str, size_px: f32) -> f32 {
        let scaled = self.font.as_scaled(self.scale(size_px));
        text.chars()
            .map(|ch| scaled.h_advance(scaled.glyph_id(ch)))
            .sum()
    }

    /// Render `text` as white ink plus black shadow. Tint at draw time to
    /// colour the ink (the shadow stays black), like the shipped labels.
    pub fn render(&self, text: &str, size_px: f32) -> RenderedLabel {
        self.render_colored(text, size_px, [255, 255, 255])
    }

    pub fn render_colored(&self, text: &str, size_px: f32, color: [u8; 3]) -> RenderedLabel {
        let raise = !text.is_empty() && text.chars().all(|c| c.is_ascii_digit());
        self.render_opts(text, size_px, color, raise)
    }

    /// Like [`render_colored`](Self::render_colored) with explicit control of
    /// the digit raise: the white and `b` number labels sit 3 rows higher than
    /// letters, but the cyan `Nc` digits sit on the normal baseline.
    pub fn render_opts(
        &self,
        text: &str,
        size_px: f32,
        color: [u8; 3],
        raise_digits: bool,
    ) -> RenderedLabel {
        let scale = self.scale(size_px);
        let scaled = self.font.as_scaled(scale);
        let advance: f32 = text
            .chars()
            .map(|ch| scaled.h_advance(scaled.glyph_id(ch)))
            .sum();

        // Digit-only strings sit three rows higher than letters in the shipped
        // number labels (measured: they fit baseline 11, letters 14).
        let baseline = if raise_digits {
            BASELINE_Y - DIGIT_RAISE
        } else {
            BASELINE_Y
        };
        // Ink pass: unhinted outlines at fractional pen positions.
        let w = (advance.ceil() as i32 + ORIGIN_X + 8).max(1) as usize;
        let h = (BASELINE_Y + BOTTOM_ROWS) as usize;
        let mut ink = vec![0.0_f32; w * h];
        let mut pen = ORIGIN_X as f32;
        for ch in text.chars() {
            let id = scaled.glyph_id(ch);
            let glyph = id.with_scale_and_position(scale, point(pen, baseline as f32));
            if let Some(outline) = self.font.outline_glyph(glyph) {
                let b = outline.px_bounds();
                let (bx, by) = (b.min.x.floor() as i32, b.min.y.floor() as i32);
                outline.draw(|x, y, c| {
                    let (px, py) = (bx + x as i32, by + y as i32);
                    if px >= 0 && py >= 0 && (px as usize) < w && (py as usize) < h {
                        let cell = &mut ink[py as usize * w + px as usize];
                        *cell = cell.max(c);
                    }
                });
            }
            pen += scaled.h_advance(id);
        }

        // Last ink column decides the image width; there is no left shift:
        // the pen starts at ORIGIN_X exactly like the shipped labels.
        let mut max_x = None;
        for y in 0..h {
            for x in 0..w {
                if ink[y * w + x] > COVERAGE_EPS {
                    max_x = Some(max_x.map_or(x, |m: usize| m.max(x)));
                }
            }
        }
        let Some(max_x) = max_x else {
            return RenderedLabel {
                width: 1,
                height: 1,
                rgba: vec![0; 4],
                advance,
            };
        };
        let reach = SHADOW_DX + SHADOW_RADIUS;
        let out_w = max_x + 1 + reach as usize + 1;
        let out_h = h;
        let mut i = vec![0.0_f32; out_w * out_h];
        for y in 0..h {
            for x in 0..w.min(out_w) {
                i[y * out_w + x] = ink[y * w + x];
            }
        }

        let shadow = shadow_plane(&i, out_w, out_h);
        let mut rgba = vec![0u8; out_w * out_h * 4];
        let mut last_row = 0usize;
        for p in 0..out_w * out_h {
            // The original compositing: any pixel with ink is plain ink
            // colour at ink coverage (the shadow is NOT mixed into antialiased
            // edges); only ink-free pixels carry the black shadow.
            let ink_a = i[p];
            if ink_a > COVERAGE_EPS {
                rgba[p * 4] = color[0];
                rgba[p * 4 + 1] = color[1];
                rgba[p * 4 + 2] = color[2];
                rgba[p * 4 + 3] = (ink_a.min(1.0) * 255.0 + 0.5) as u8;
            } else {
                rgba[p * 4 + 3] = (shadow[p].min(1.0) * 255.0 + 0.5) as u8;
            }
            if rgba[p * 4 + 3] > 0 {
                last_row = last_row.max(p / out_w);
            }
        }
        let out_h = last_row + 1;
        rgba.truncate(out_w * out_h * 4);
        RenderedLabel {
            width: out_w as u32,
            height: out_h as u32,
            rgba,
            advance,
        }
    }
}

/// Shifted, Gaussian-blurred copy of `ink` scaled by [`SHADOW_STRENGTH`].
fn shadow_plane(ink: &[f32], w: usize, h: usize) -> Vec<f32> {
    let radius = SHADOW_RADIUS;
    let mut kernel: Vec<f32> = (-radius..=radius)
        .map(|d| (-(d * d) as f32 / (2.0 * SHADOW_SIGMA * SHADOW_SIGMA)).exp())
        .collect();
    let sum: f32 = kernel.iter().sum();
    kernel.iter_mut().for_each(|k| *k /= sum);

    let mut shifted = vec![0.0_f32; w * h];
    for y in 0..h as i32 {
        for x in 0..w as i32 {
            let (sx, sy) = (x - SHADOW_DX, y - SHADOW_DY);
            if sx >= 0 && sy >= 0 && (sx as usize) < w && (sy as usize) < h {
                shifted[y as usize * w + x as usize] = ink[sy as usize * w + sx as usize];
            }
        }
    }
    let mut tmp = vec![0.0_f32; w * h];
    for y in 0..h {
        for x in 0..w as i32 {
            let mut acc = 0.0;
            for (k, wgt) in kernel.iter().enumerate() {
                let sx = x + k as i32 - radius;
                if sx >= 0 && (sx as usize) < w {
                    acc += shifted[y * w + sx as usize] * wgt;
                }
            }
            tmp[y * w + x as usize] = acc;
        }
    }
    let mut out = vec![0.0_f32; w * h];
    for y in 0..h as i32 {
        for x in 0..w {
            let mut acc = 0.0;
            for (k, wgt) in kernel.iter().enumerate() {
                let sy = y + k as i32 - radius;
                if sy >= 0 && (sy as usize) < h {
                    acc += tmp[sy as usize * w + x] * wgt;
                }
            }
            out[y as usize * w + x] = acc * SHADOW_STRENGTH;
        }
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::config;

    fn renderer() -> Option<CooperRenderer> {
        let r = CooperRenderer::load(&config::assets_root());
        if r.is_none() {
            eprintln!("skipping: assets/fonts/COOPBL.ttf not present");
        }
        r
    }

    /// Reference alpha channel of a shipped label, plus its ink bbox.
    fn reference(stem: &str) -> (Vec<f32>, usize, usize) {
        let manifest = crate::assets::AssetManifest::load_from(&config::assets_root()).unwrap();
        let entry = manifest.find("items", &format!("{stem}_sa")).unwrap();
        let path = entry.png_path(&config::assets_root());
        let img = image::open(path).unwrap().to_rgba8();
        let (w, h) = (img.width() as usize, img.height() as usize);
        let a = img.pixels().map(|p| p.0[3] as f32 / 255.0).collect();
        (a, w, h)
    }

    /// Mean |alpha difference| over the union bbox, best of +-1 px shifts,
    /// normalised by reference alpha mass.
    fn error(r: &CooperRenderer, stem: &str, text: &str) -> f32 {
        let (ra, rw, rh) = reference(stem);
        let lab = r.render(text, LABEL_SIZE_PX);
        let (lw, lh) = (lab.width as i32, lab.height as i32);
        let mass: f32 = ra.iter().sum();
        let mut best = f32::MAX;
        let mut best_shift = (9, 9);
        for dy in -1..=1 {
            for dx in -1..=1 {
                let mut d = 0.0;
                for y in 0..rh.max(lh as usize) as i32 {
                    for x in 0..rw.max(lw as usize) as i32 {
                        let a = if x < rw as i32 && y < rh as i32 {
                            ra[y as usize * rw + x as usize]
                        } else {
                            0.0
                        };
                        let (cx, cy) = (x - dx, y - dy);
                        let b = if cx >= 0 && cy >= 0 && cx < lw && cy < lh {
                            lab.rgba[(cy as usize * lw as usize + cx as usize) * 4 + 3] as f32
                                / 255.0
                        } else {
                            0.0
                        };
                        d += (a - b).abs();
                    }
                }
                if d / mass < best {
                    best = d / mass;
                    best_shift = (dx, dy);
                }
            }
        }
        eprintln!("{stem}: best shift {best_shift:?}");
        assert!(
            best_shift.0 == 0 && best_shift.1.abs() <= 1,
            "{stem}: misaligned {best_shift:?}"
        );
        best
    }

    #[test]
    fn matches_shipped_setup_labels() {
        let Some(r) = renderer() else { return };
        for (stem, text) in [
            ("bonus", "Bonus:"),
            ("sounds", "Sounds:"),
            ("music", "Music:"),
            ("speech", "Speech:"),
            ("background_effect", "Background Effect:"),
            ("starting_position", "Starting Position:"),
            ("game_time", "Game Time:"),
        ] {
            let e = error(&r, stem, text);
            eprintln!("{stem}: alpha error {e:.3}");
            assert!(e < 0.25, "{stem} alpha error {e}");
        }
    }

    #[test]
    fn measure_matches_render_advance_and_is_fractional() {
        let Some(r) = renderer() else { return };
        let a = r.measure("Volume:", LABEL_SIZE_PX);
        assert!((a - r.render("Volume:", LABEL_SIZE_PX).advance).abs() < 1e-3);
        assert!(r.measure("ii", LABEL_SIZE_PX) > 0.0);
        assert!(r.measure("", LABEL_SIZE_PX) == 0.0);
    }

    #[test]
    fn empty_and_space_only_text_do_not_panic() {
        let Some(r) = renderer() else { return };
        assert_eq!(r.render("", LABEL_SIZE_PX).width, 1);
        assert_eq!(r.render("   ", LABEL_SIZE_PX).width, 1);
    }

    #[test]
    fn pen_starts_at_column_one_and_caps_hit_row_two() {
        let Some(r) = renderer() else { return };
        let lab = r.render("B", LABEL_SIZE_PX);
        let w = lab.width as usize;
        let alpha = |x: usize, y: usize| lab.rgba[(y * w + x) * 4 + 3];
        assert!(alpha(0, 5) < 8, "column 0 is (almost) empty");
        assert!(
            (1..8).any(|x| alpha(x, 6) == 255),
            "stem should be solid ink"
        );
        assert!((0..w).any(|x| alpha(x, 2) > 100), "cap top on row 2");
        assert!((0..w).all(|x| alpha(x, 0) < 8), "row 0 is empty");
    }
}
