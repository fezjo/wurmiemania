//! Gameplay rendering: the raster trail texture, heads and HUD.
//!
//! The original draws the 608x408 occupancy grid as coloured GL points and
//! overlays 3D worm heads. The port keeps the same grid-to-screen mapping
//! (playfield at 16,40) and uses a procedural 2D head so no missing 3D mesh is
//! required.

use macroquad::prelude::{
    draw_rectangle_lines, draw_texture_ex, DrawTextureParams, FilterMode, Texture2D, Vec2, WHITE,
};

use crate::config;
use crate::sim::grid::{tcolor_rgb, EMPTY, GRID_H, GRID_W};
use crate::sim::Game;

const BACKGROUND: [u8; 4] = [0, 0, 0, 255];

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
        // The original “Background Effect” is a slowly moving perspective
        // grid, not a static grid: vertical lines are 83 px apart and move
        // right at 1.1 px/s; horizontal lines are 53 px apart and move up at
        // 2.4 px/s. The line colour is the dark olive #37381A.
        const GRID_COLOR: [u8; 4] = [55, 56, 26, 255];
        if !game.settings.background_effect {
            return;
        }
        let t = self.elapsed;
        let vx = (18.4 + 1.1 * t).rem_euclid(83.0);
        let vy = (4.4 - 2.4 * t).rem_euclid(53.0);
        let mut x = vx;
        while x < GRID_W as f64 {
            let xi = x as usize;
            for y in 0..GRID_H {
                let i = (y * GRID_W + xi) * 4;
                self.pixels[i..i + 4].copy_from_slice(&GRID_COLOR);
            }
            x += 83.0;
        }
        let mut y = vy;
        while y < GRID_H as f64 {
            let yi = y as usize;
            for x in 0..GRID_W {
                let i = (yi * GRID_W + x) * 4;
                self.pixels[i..i + 4].copy_from_slice(&GRID_COLOR);
            }
            y += 53.0;
        }
    }

    pub fn draw(&self, game: &Game) {
        draw_texture_ex(
            &self.texture,
            config::PLAYFIELD_X,
            config::PLAYFIELD_Y,
            WHITE,
            DrawTextureParams {
                dest_size: Some(Vec2::new(
                    config::PLAYFIELD_DRAW_WIDTH,
                    config::PLAYFIELD_DRAW_HEIGHT,
                )),
                ..Default::default()
            },
        );

        // Playfield border (original: white 1-px rectangle at x=15/623,
        // y=56/438 in the 640x480 frame).
        draw_rectangle_lines(
            config::PLAYFIELD_X - 1.0,
            config::PLAYFIELD_Y - 1.0,
            config::PLAYFIELD_DRAW_WIDTH + 2.0,
            config::PLAYFIELD_DRAW_HEIGHT + 2.0,
            1.0,
            WHITE,
        );

        if game.phase.is_countdown() && !game.worms_visible {
            return;
        }

        // The original worm is a raster trail; there is no separate head
        // sprite with eyes. The 2x2 trail brush ends at the current head.

    }
}

impl Default for GameView {
    fn default() -> Self {
        Self::new()
    }
}
