//! CPU pixel playfield and the non-gameplay demo renderer.
//!
//! The playfield is a 608x408 RGBA8 buffer. The demo traces a handful of
//! coloured "worms" through it and uploads the whole buffer as one texture
//! every frame. No game rules live here on purpose: this is the rendering
//! harness that future logic will draw through.

use std::collections::VecDeque;

use macroquad::prelude::{draw_texture_ex, DrawTextureParams, FilterMode, Texture2D, Vec2, WHITE};
use rand::Rng;

use crate::config;

const TRAIL_LENGTH: usize = 190;
const BACKGROUND: [u8; 4] = [6, 8, 14, 255];
const GRID: [u8; 4] = [10, 13, 22, 255];

struct DemoWorm {
    color: [u8; 4],
    base: Vec2,
    amplitude: Vec2,
    speed: f32,
    phase: f32,
    wobble: f32,
    trail: VecDeque<(i32, i32)>,
    head: (i32, i32),
}

pub struct Playfield {
    width: u32,
    height: u32,
    pixels: Vec<u8>,
    texture: Texture2D,
    worms: Vec<DemoWorm>,
    elapsed: f32,
}

impl Playfield {
    pub fn new() -> Self {
        let width = config::PLAYFIELD_WIDTH;
        let height = config::PLAYFIELD_HEIGHT;
        let pixels = vec![0u8; width as usize * height as usize * 4];
        let image = macroquad::texture::Image {
            bytes: pixels.clone(),
            width: width as u16,
            height: height as u16,
        };
        let texture = Texture2D::from_image(&image);
        texture.set_filter(FilterMode::Nearest);

        let mut rng = rand::thread_rng();
        let specs = [
            ([0xF0, 0x40, 0x40, 255], (0.20, 0.30), 1.15),
            ([0x40, 0xE0, 0x60, 255], (0.65, 0.24), 0.85),
            ([0x50, 0xB0, 0xFF, 255], (0.50, 0.72), 1.35),
            ([0xFF, 0xD0, 0x40, 255], (0.28, 0.62), 0.70),
            ([0xD0, 0x70, 0xFF, 255], (0.78, 0.50), 1.05),
        ];

        let worms = specs
            .into_iter()
            .map(|(color, (bx, by), speed)| {
                let phase = rng.gen_range(0.0..std::f32::consts::TAU);
                DemoWorm {
                    color,
                    base: Vec2::new(width as f32 * bx, height as f32 * by),
                    amplitude: Vec2::new(rng.gen_range(40.0..120.0), rng.gen_range(35.0..100.0)),
                    speed,
                    phase,
                    wobble: rng.gen_range(0.0..std::f32::consts::TAU),
                    trail: VecDeque::with_capacity(TRAIL_LENGTH),
                    head: (width as i32 / 2, height as i32 / 2),
                }
            })
            .collect();

        let mut playfield = Self {
            width,
            height,
            pixels,
            texture,
            worms,
            elapsed: 0.0,
        };
        playfield.render();
        playfield
    }

    pub fn width(&self) -> u32 {
        self.width
    }

    pub fn height(&self) -> u32 {
        self.height
    }

    pub fn texture(&self) -> &Texture2D {
        &self.texture
    }

    /// Head positions in playfield-local coordinates, for overlaying a real
    /// gfx sprite on top of the CPU buffer.
    pub fn head_positions(&self) -> Vec<Vec2> {
        self.worms
            .iter()
            .map(|worm| Vec2::new(worm.head.0 as f32, worm.head.1 as f32))
            .collect()
    }

    pub fn update(&mut self, dt: f32) {
        let dt = dt.clamp(0.0, config::MAX_FRAME_DT);
        self.elapsed += dt;

        for worm in &mut self.worms {
            worm.phase += worm.speed * dt;
            let t = worm.phase;
            let x = worm.base.x
                + (t * 1.7 + worm.wobble).sin() * worm.amplitude.x
                + (t * 0.43).cos() * 22.0;
            let y = worm.base.y
                + (t * 1.13 + worm.wobble * 0.7).cos() * worm.amplitude.y
                + (t * 0.61).sin() * 18.0;

            let head = (
                x.clamp(4.0, self.width as f32 - 5.0) as i32,
                y.clamp(4.0, self.height as f32 - 5.0) as i32,
            );
            worm.head = head;

            if worm.trail.front().copied() != Some(head) {
                worm.trail.push_front(head);
                while worm.trail.len() > TRAIL_LENGTH {
                    worm.trail.pop_back();
                }
            }
        }

        self.render();
        self.texture
            .update_from_bytes(self.width, self.height, &self.pixels);
    }

    /// Draw the already-uploaded texture at a logical frame position.
    pub fn draw(&self, x: f32, y: f32) {
        draw_texture_ex(
            &self.texture,
            x,
            y,
            WHITE,
            DrawTextureParams {
                dest_size: Some(Vec2::new(self.width as f32, self.height as f32)),
                ..Default::default()
            },
        );
    }

    fn render(&mut self) {
        self.pixels.fill(0);
        for pixel in self.pixels.chunks_exact_mut(4) {
            pixel.copy_from_slice(&BACKGROUND);
        }

        // A very subtle grid makes the playfield offset/border obvious
        // without competing with the worm trails.
        let width = self.width;
        let height = self.height;
        let pixels = &mut self.pixels;

        let mut x = 0;
        while x < width {
            fill_rect(pixels, width, height, x as i32, 0, 1, height as i32, GRID);
            x += 32;
        }
        let mut y = 0;
        while y < height {
            fill_rect(pixels, width, height, 0, y as i32, width as i32, 1, GRID);
            y += 32;
        }

        for worm in &self.worms {
            let len = worm.trail.len().max(1) as f32;
            for (index, &(px, py)) in worm.trail.iter().enumerate() {
                let fade = 1.0 - (index as f32 / len);
                let shade = 0.18 + fade * 0.82;
                let color = [
                    (worm.color[0] as f32 * shade) as u8,
                    (worm.color[1] as f32 * shade) as u8,
                    (worm.color[2] as f32 * shade) as u8,
                    255,
                ];
                fill_rect(pixels, width, height, px - 1, py - 1, 3, 3, color);
                if index % 3 == 0 {
                    set_pixel(pixels, width, height, px - 2, py, color);
                    set_pixel(pixels, width, height, px + 2, py, color);
                }
            }

            // Head "sprite": a slightly larger block with two dark eyes.
            let (hx, hy) = worm.head;
            fill_rect(pixels, width, height, hx - 3, hy - 3, 7, 7, worm.color);
            fill_rect(
                pixels,
                width,
                height,
                hx - 2,
                hy - 2,
                2,
                2,
                [16, 16, 20, 255],
            );
            fill_rect(
                pixels,
                width,
                height,
                hx + 1,
                hy - 2,
                2,
                2,
                [16, 16, 20, 255],
            );
            set_pixel(pixels, width, height, hx - 4, hy, worm.color);
            set_pixel(pixels, width, height, hx + 4, hy, worm.color);
        }
    }
}

fn set_pixel(pixels: &mut [u8], width: u32, height: u32, x: i32, y: i32, color: [u8; 4]) {
    if x < 0 || y < 0 || x >= width as i32 || y >= height as i32 {
        return;
    }
    let index = ((y as usize * width as usize) + x as usize) * 4;
    pixels[index..index + 4].copy_from_slice(&color);
}

#[allow(clippy::too_many_arguments)]
fn fill_rect(
    pixels: &mut [u8],
    width: u32,
    height: u32,
    x: i32,
    y: i32,
    w: i32,
    h: i32,
    color: [u8; 4],
) {
    let x0 = x.max(0);
    let y0 = y.max(0);
    let x1 = (x + w).min(width as i32);
    let y1 = (y + h).min(height as i32);
    if x1 <= x0 || y1 <= y0 {
        return;
    }
    for py in y0..y1 {
        for px in x0..x1 {
            let index = ((py as usize * width as usize) + px as usize) * 4;
            pixels[index..index + 4].copy_from_slice(&color);
        }
    }
}

impl Default for Playfield {
    fn default() -> Self {
        Self::new()
    }
}

#[cfg(test)]
mod tests {
    #[test]
    fn playfield_size_matches_original_layout() {
        assert_eq!(crate::config::PLAYFIELD_WIDTH, 608);
        assert_eq!(crate::config::PLAYFIELD_HEIGHT, 408);
    }
}
