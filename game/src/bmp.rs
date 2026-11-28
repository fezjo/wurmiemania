//! Minimal, tolerant BMP reader.
//!
//! The original WurmieMania assets are uncompressed BI_RGB BMPs with a
//! 40-byte `BITMAPINFOHEADER`. Most decoders (including ImageMagick and the
//! `image` crate) treat 32-bpp BI_RGB files as opaque RGB, because BMP does
//! not officially define an alpha channel for that format. The item textures
//! in this distribution *do* store meaningful alpha in the fourth byte, and
//! some of their `bfSize` header fields are stale. This reader therefore
//! ignores the header size field, reads only what the dimensions require, and
//! always returns RGBA so that the item alpha is preserved.

use anyhow::{bail, Context, Result};

/// Decoded bitmap, always expanded to 8-bit RGBA in top-down row order.
#[derive(Debug, Clone)]
pub struct Bitmap {
    pub width: u32,
    pub height: u32,
    pub source_bpp: u16,
    pub top_down: bool,
    /// RGBA8, row-major, top row first.
    pub rgba: Vec<u8>,
    /// True when a 32-bpp source contained at least one non-opaque alpha byte.
    pub alpha_used: bool,
}

impl Bitmap {
    /// Returns the RGB triplet at `(x, y)`, ignoring alpha.
    pub fn rgb_at(&self, x: u32, y: u32) -> [u8; 3] {
        let index = ((y as usize * self.width as usize) + x as usize) * 4;
        [self.rgba[index], self.rgba[index + 1], self.rgba[index + 2]]
    }

    /// The top-left pixel. The original 24-bit sprites use this colour as
    /// their transparency colour key.
    pub fn top_left_rgb(&self) -> [u8; 3] {
        if self.width == 0 || self.height == 0 {
            [0, 0, 0]
        } else {
            self.rgb_at(0, 0)
        }
    }

    /// True when every pixel has the same RGB value (for example the solid
    /// `cRRGGBB_sa` colour swatches). Such images must not be colour-keyed:
    /// keying the top-left colour would make the entire swatch transparent.
    pub fn is_solid(&self) -> bool {
        let Some(first) = self.rgba.get(0..3) else {
            return false;
        };
        self.rgba.chunks_exact(4).all(|pixel| pixel[0..3] == *first)
    }

    /// Bounding box of pixels whose alpha is greater than `threshold`.
    /// Returns `(x, y, width, height)` or `None` for a fully transparent image.
    pub fn alpha_bbox(&self, threshold: u8) -> Option<(u32, u32, u32, u32)> {
        let w = self.width as usize;
        let h = self.height as usize;
        let mut min_x = w;
        let mut min_y = h;
        let mut max_x = 0usize;
        let mut max_y = 0usize;
        let mut found = false;

        for y in 0..h {
            for x in 0..w {
                let a = self.rgba[(y * w + x) * 4 + 3];
                if a > threshold {
                    found = true;
                    min_x = min_x.min(x);
                    min_y = min_y.min(y);
                    max_x = max_x.max(x);
                    max_y = max_y.max(y);
                }
            }
        }

        if found {
            Some((
                min_x as u32,
                min_y as u32,
                (max_x - min_x + 1) as u32,
                (max_y - min_y + 1) as u32,
            ))
        } else {
            None
        }
    }
}

/// Decode an uncompressed 24-bpp or 32-bpp BMP.
pub fn decode(bytes: &[u8]) -> Result<Bitmap> {
    if bytes.len() < 54 {
        bail!("BMP too short: {} bytes", bytes.len());
    }
    if &bytes[0..2] != b"BM" {
        bail!("not a BMP file (missing BM signature)");
    }

    let pixel_offset = u32::from_le_bytes(bytes[10..14].try_into().unwrap()) as usize;
    let dib_header_size = u32::from_le_bytes(bytes[14..18].try_into().unwrap());
    if dib_header_size < 40 {
        bail!("unsupported DIB header size {dib_header_size} (expected >= 40)");
    }

    let width = i32::from_le_bytes(bytes[18..22].try_into().unwrap());
    let height = i32::from_le_bytes(bytes[22..26].try_into().unwrap());
    let planes = u16::from_le_bytes(bytes[26..28].try_into().unwrap());
    let bpp = u16::from_le_bytes(bytes[28..30].try_into().unwrap());
    let compression = u32::from_le_bytes(bytes[30..34].try_into().unwrap());

    if planes != 1 {
        bail!("unsupported BMP plane count {planes}");
    }
    if compression != 0 {
        bail!("unsupported BMP compression {compression} (only BI_RGB supported)");
    }
    if width <= 0 || height == 0 {
        bail!("invalid BMP dimensions {width}x{height}");
    }
    if bpp != 24 && bpp != 32 {
        bail!("unsupported BMP bit depth {bpp} (only 24 and 32 supported)");
    }

    let w = width as u32;
    let h = height.unsigned_abs();
    let top_down = height < 0;
    let bytes_per_pixel = (bpp / 8) as usize;
    let row_stride = (w as usize * bytes_per_pixel).div_ceil(4) * 4;
    let needed = row_stride
        .checked_mul(h as usize)
        .context("BMP dimensions overflow address space")?;

    if pixel_offset
        .checked_add(needed)
        .map(|end| end > bytes.len())
        .unwrap_or(true)
    {
        bail!(
            "BMP pixel data out of bounds: offset {pixel_offset} + {needed} > file size {}",
            bytes.len()
        );
    }

    let mut rgba = vec![0u8; w as usize * h as usize * 4];
    let mut alpha_used = false;

    for row in 0..h as usize {
        // Positive height means bottom-up rows, the BMP default.
        let source_row = if top_down { row } else { h as usize - 1 - row };
        let source_start = pixel_offset + source_row * row_stride;
        for x in 0..w as usize {
            let src = source_start + x * bytes_per_pixel;
            let dst = (row * w as usize + x) * 4;
            rgba[dst] = bytes[src + 2]; // R
            rgba[dst + 1] = bytes[src + 1]; // G
            rgba[dst + 2] = bytes[src]; // B
            if bpp == 32 {
                let a = bytes[src + 3];
                rgba[dst + 3] = a;
                if a != 255 {
                    alpha_used = true;
                }
            } else {
                rgba[dst + 3] = 255;
            }
        }
    }

    Ok(Bitmap {
        width: w,
        height: h,
        source_bpp: bpp,
        top_down,
        rgba,
        alpha_used,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    fn make_bmp(width: u32, height: u32, bpp: u16, pixels: &[[u8; 4]]) -> Vec<u8> {
        let bytes_per_pixel = (bpp / 8) as usize;
        let row_stride = (width as usize * bytes_per_pixel).div_ceil(4) * 4;
        let pixel_size = row_stride * height as usize;
        let mut out = vec![0u8; 54 + pixel_size];

        out[0..2].copy_from_slice(b"BM");
        out[2..6].copy_from_slice(&((54 + pixel_size) as u32).to_le_bytes());
        out[10..14].copy_from_slice(&54u32.to_le_bytes());
        out[14..18].copy_from_slice(&40u32.to_le_bytes());
        out[18..22].copy_from_slice(&(width as i32).to_le_bytes());
        out[22..26].copy_from_slice(&(height as i32).to_le_bytes());
        out[26..28].copy_from_slice(&1u16.to_le_bytes());
        out[28..30].copy_from_slice(&bpp.to_le_bytes());

        for row in 0..height as usize {
            let source_row = height as usize - 1 - row; // bottom-up
            let start = 54 + source_row * row_stride;
            for x in 0..width as usize {
                let p = pixels[row * width as usize + x];
                let dst = start + x * bytes_per_pixel;
                out[dst] = p[2]; // B
                out[dst + 1] = p[1]; // G
                out[dst + 2] = p[0]; // R
                if bpp == 32 {
                    out[dst + 3] = p[3];
                }
            }
        }
        out
    }

    #[test]
    fn decodes_24_bit_bottom_up() {
        let pixels = [
            [255, 0, 0, 255],
            [0, 255, 0, 255],
            [0, 0, 255, 255],
            [255, 255, 255, 255],
        ];
        let bytes = make_bmp(2, 2, 24, &pixels);
        let bmp = decode(&bytes).unwrap();
        assert_eq!(bmp.width, 2);
        assert_eq!(bmp.height, 2);
        assert_eq!(bmp.source_bpp, 24);
        assert!(!bmp.alpha_used);
        assert_eq!(bmp.rgb_at(0, 0), [255, 0, 0]);
        assert_eq!(bmp.rgb_at(1, 1), [255, 255, 255]);
        assert_eq!(bmp.top_left_rgb(), [255, 0, 0]);
    }

    #[test]
    fn decodes_32_bit_alpha() {
        let pixels = [
            [1, 2, 3, 0],
            [4, 5, 6, 255],
            [7, 8, 9, 128],
            [10, 11, 12, 255],
        ];
        let bytes = make_bmp(2, 2, 32, &pixels);
        let bmp = decode(&bytes).unwrap();
        assert!(bmp.alpha_used);
        assert_eq!(&bmp.rgba[0..4], &[1, 2, 3, 0]);
        assert_eq!(&bmp.rgba[4..8], &[4, 5, 6, 255]);
        assert_eq!(bmp.alpha_bbox(0), Some((0, 0, 2, 2)));
        assert_eq!(bmp.alpha_bbox(200), Some((1, 0, 1, 2)));
        assert_eq!(bmp.alpha_bbox(255), None);
    }

    #[test]
    fn detects_solid_images() {
        let solid = make_bmp(2, 1, 24, &[[1, 2, 3, 255], [1, 2, 3, 255]]);
        let mixed = make_bmp(2, 1, 24, &[[1, 2, 3, 255], [4, 5, 6, 255]]);
        assert!(decode(&solid).unwrap().is_solid());
        assert!(!decode(&mixed).unwrap().is_solid());
    }

    #[test]
    fn rejects_non_bmp() {
        assert!(decode(b"not a bitmap").is_err());
    }
}
