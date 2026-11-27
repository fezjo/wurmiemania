//! Gameplay rendering: the raster trail texture, heads and HUD.
//!
//! The original draws the 608x408 occupancy grid as coloured GL points and
//! overlays 3D worm heads. The port keeps the same grid-to-screen mapping
//! (playfield at 16,40) and uses a procedural 2D head so no missing 3D mesh is
//! required.

use macroquad::prelude::{
    draw_circle, draw_circle_lines, draw_rectangle_lines, draw_texture_ex, DrawTextureParams,
    FilterMode, Texture2D, Vec2, WHITE,
};

use crate::config;
use crate::sim::grid::{tcolor_rgb, EMPTY, GRID_H, GRID_W};
use crate::sim::{Game, Phase};

const BACKGROUND: [u8; 4] = [4, 6, 10, 255];
const GRID: [u8; 4] = [9, 12, 21, 255];
const GRID_MAJOR: [u8; 4] = [14, 18, 30, 255];

pub struct GameView {
    texture: Texture2D,
    pixels: Vec<u8>,
    pub elapsed: f64,
}

impl GameView {
    pub fn new() -> Self {
        let pixels = vec![0u8; GRID_W * GRID_H * 4];
        let image = macroquad::texture::Image {
            bytes: pixels.clone(),
            width: GRID_W as u16,
            height: GRID_H as u16,
        };
        let texture = Texture2D::from_image(&image);
        texture.set_filter(FilterMode::Nearest);
        Self {
            texture,
            pixels,
            elapsed: 0.0,
        }
    }

    pub fn update(&mut self, game: &Game, dt: f64) {
        self.elapsed += dt;
        self.pixels.fill(0);
        for px in self.pixels.chunks_exact_mut(4) {
            px.copy_from_slice(&BACKGROUND);
        }
        self.draw_background(game);

        // Trails: one byte per pixel.
        for y in 0..GRID_H {
            for x in 0..GRID_W {
                let cell = game.grid.cells()[y * GRID_W + x];
                if cell == EMPTY {
                    continue;
                }
                let color = if (cell as usize) < 12 {
                    tcolor_rgb(game.worms[cell as usize].color_t)
                } else {
                    [220, 220, 220]
                };
                let index = (y * GRID_W + x) * 4;
                self.pixels[index] = color[0];
                self.pixels[index + 1] = color[1];
                self.pixels[index + 2] = color[2];
                self.pixels[index + 3] = 255;
            }
        }

        self.texture
            .update_from_bytes(GRID_W as u32, GRID_H as u32, &self.pixels);
    }

    fn draw_background(&mut self, game: &Game) {
        // Static 32-pixel grid. The original's moving background effect is
        // approximated with slow diagonal pulses when enabled.
        for x in (0..GRID_W).step_by(32) {
            let color = if x % 128 == 0 { GRID_MAJOR } else { GRID };
            for y in 0..GRID_H {
                let i = (y * GRID_W + x) * 4;
                self.pixels[i..i + 4].copy_from_slice(&color);
            }
        }
        for y in (0..GRID_H).step_by(32) {
            let color = if y % 128 == 0 { GRID_MAJOR } else { GRID };
            for x in 0..GRID_W {
                let i = (y * GRID_W + x) * 4;
                self.pixels[i..i + 4].copy_from_slice(&color);
            }
        }
        if game.settings.background_effect {
            let phase = (self.elapsed * 0.35).fract() as f32;
            let base = (phase * (GRID_W + GRID_H) as f32) as i32;
            for k in 0..GRID_W as i32 {
                let y = (k + base).rem_euclid(GRID_H as i32);
                for d in 0..2 {
                    let yy = (y + d).clamp(0, GRID_H as i32 - 1) as usize;
                    let i = (yy * GRID_W + k as usize) * 4;
                    self.pixels[i] = 8;
                    self.pixels[i + 1] = 10;
                    self.pixels[i + 2] = 18;
                }
            }
        }
    }

    pub fn draw(&self, game: &Game) {
        draw_texture_ex(
            &self.texture,
            config::PLAYFIELD_X,
            config::PLAYFIELD_Y,
            WHITE,
            DrawTextureParams {
                dest_size: Some(Vec2::new(GRID_W as f32, GRID_H as f32)),
                ..Default::default()
            },
        );

        // Playfield border.
        draw_rectangle_lines(
            config::PLAYFIELD_X - 1.0,
            config::PLAYFIELD_Y - 1.0,
            GRID_W as f32 + 2.0,
            GRID_H as f32 + 2.0,
            1.0,
            macroquad::prelude::Color::new(0.30, 0.34, 0.42, 1.0),
        );

        if game.phase.is_countdown() && !game.worms_visible {
            return;
        }

        for worm in &game.worms {
            if !worm.active || !worm.alive {
                continue;
            }
            let x = config::PLAYFIELD_X + worm.x as f32;
            let y = config::PLAYFIELD_Y + worm.y as f32;
            let color = macroquad::prelude::Color::new(
                worm.color[0] as f32 / 255.0,
                worm.color[1] as f32 / 255.0,
                worm.color[2] as f32 / 255.0,
                1.0,
            );
            let radius = if worm.thick_active { 6.0 } else { 4.5 };
            draw_circle(x, y, radius, color);
            draw_circle_lines(x, y, radius + 0.5, 1.0, macroquad::prelude::BLACK);
            // Two eyes, like the original worm head.
            draw_circle(x - 1.5, y - 1.5, 1.0, WHITE);
            draw_circle(x + 1.5, y - 1.5, 1.0, WHITE);
            draw_circle(x - 1.5, y - 1.5, 0.45, macroquad::prelude::BLACK);
            draw_circle(x + 1.5, y - 1.5, 0.45, macroquad::prelude::BLACK);
        }

        // Simple countdown / round messages are drawn by the app HUD layer.
        let _ = Phase::Playing;
    }
}

impl Default for GameView {
    fn default() -> Self {
        Self::new()
    }
}
