//! Gameplay rendering: the raster trail texture, heads and HUD.
//!
//! The original draws the 608x408 occupancy grid as coloured GL points and
//! overlays 3D worm heads. The port keeps the same grid-to-screen mapping
//! (playfield at 16,40) and uses a procedural 2D head so no missing 3D mesh is
//! required.

use macroquad::prelude::{
    draw_circle, draw_rectangle_lines, draw_texture_ex, Color, DrawTextureParams, FilterMode,
    Texture2D, Vec2, WHITE,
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
                // Player cells are 0..MAX_PLAYERS-1; the port's xonix wall
                // cell (15) is rendered white, like the original's slot 12.
                let color = if (cell as usize) < crate::sim::MAX_PLAYERS {
                    tcolor_rgb(game.worms[cell as usize].color_t)
                } else {
                    [255, 255, 255]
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
        // `FUN_008bf610` randomises spacing, colour and speed per round;
        // `008b240c:249-368` draws full-screen 1-px lines that scroll.
        if !game.settings.background_effect {
            return;
        }
        let color = [game.grid_color[0], game.grid_color[1], game.grid_color[2], 255];
        let t = self.elapsed;
        let sx = game.grid_spacing_x.max(1) as f64;
        let sy = game.grid_spacing_y.max(1) as f64;
        let phase_x = (game.grid_dir_x * game.grid_speed_x * t).rem_euclid(sx);
        let phase_y = (game.grid_dir_y * game.grid_speed_y * t).rem_euclid(sy);

        // The port's grid buffer is the playfield texture; the original also
        // extends the lines into the HUD strip (documented cosmetic gap).
        let mut x = phase_x;
        while x < GRID_W as f64 {
            let xi = x as usize;
            for y in 0..GRID_H {
                let i = (y * GRID_W + xi) * 4;
                self.pixels[i..i + 4].copy_from_slice(&color);
            }
            x += sx;
        }
        let mut y = phase_y;
        while y < GRID_H as f64 {
            let yi = y as usize;
            for x in 0..GRID_W {
                let i = (yi * GRID_W + x) * 4;
                self.pixels[i..i + 4].copy_from_slice(&color);
            }
            y += sy;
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

        // `008b240c:369-377`: white rectangle (16,56)-(624,464).
        draw_rectangle_lines(
            config::PLAYFIELD_X,
            config::PLAYFIELD_Y,
            config::PLAYFIELD_DRAW_WIDTH,
            config::PLAYFIELD_DRAW_HEIGHT,
            1.0,
            WHITE,
        );

        if game.phase.is_countdown() && !game.worms_visible {
            return;
        }

        // The original worm is a raster trail plus a bright GLScene head/glow.
        // It is not a BMP, so approximate the observed grey-white blob with
        // concentric circles: about 26 px across at the 640x480 camera scale,
        // with the player colour showing at the fringe.
        let time = macroquad::prelude::get_time();
        for worm in &game.worms {
            if !worm.active || !worm.alive {
                continue;
            }
            let cx = config::screen_x(worm.x);
            let cy = config::screen_y(worm.y);
            let surge = 1.0 + 0.08 * ((time * 9.0 + worm.index as f64).sin()) as f32;
            let color = Color::new(
                worm.color[0] as f32 / 255.0,
                worm.color[1] as f32 / 255.0,
                worm.color[2] as f32 / 255.0,
                0.45,
            );
            draw_circle(cx, cy, 13.0 * surge, Color::new(1.0, 1.0, 1.0, 0.16));
            draw_circle(cx, cy, 9.0 * surge, color);
            draw_circle(cx, cy, 5.0 * surge, Color::new(1.0, 1.0, 1.0, 0.8));
        }
    }
}

impl Default for GameView {
    fn default() -> Self {
        Self::new()
    }
}
