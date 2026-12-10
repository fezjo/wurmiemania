//! Gameplay rendering: the raster trail texture, heads and HUD.
//!
//! The original draws the 608x408 occupancy grid as coloured GL points and
//! overlays 3D worm heads. The port keeps the same grid-to-screen mapping
//! (playfield at 16,40) and uses a procedural 2D head so no missing 3D mesh is
//! required.

use macroquad::prelude::{draw_texture_ex, DrawTextureParams, FilterMode, Texture2D, Vec2, WHITE};

use crate::config;
use crate::sim::grid::{tcolor_rgb, EMPTY, GRID_H, GRID_W};
use crate::sim::{Game, Phase};

const BACKGROUND: [u8; 4] = [0, 0, 0, 255];

pub struct GameView {
    texture: Texture2D,
    /// RGBA pixels packed as native-endian words (byte order R,G,B,A).
    pixels: Vec<u32>,
    pub elapsed: f64,
}

/// Cell value -> RGBA for the trail texture.
fn trail_lut(game: &Game) -> [[u8; 4]; 256] {
    // One lookup table instead of a per-pixel branch + colour decode:
    // cell value -> RGBA. Player cells are 0..MAX_PLAYERS-1; the port's
    // xonix wall cell (15) is rendered white, like the original's slot 12.
    let mut lut = [[255u8, 255, 255, 255]; 256];
    lut[EMPTY as usize] = BACKGROUND;
    if game.trails_hidden() {
        lut.fill(BACKGROUND);
    } else {
        // States 7 and 8 (match over, round over) draw every trail in
        // `tmavafarba`, the colour with each channel halved
        // (`Unit1.pas` 7869-7880, `darkencolor` 9471).
        let dark = matches!(game.phase, Phase::RoundOver | Phase::MatchOver);
        if dark {
            // Non-player cells (the white xonix wall) are halved too.
            for (cell, entry) in lut.iter_mut().enumerate() {
                if cell != EMPTY as usize {
                    *entry = [127, 127, 127, 255];
                }
            }
        }
        for (cell, entry) in lut.iter_mut().enumerate().take(crate::sim::MAX_PLAYERS) {
            let [r, g, b] = tcolor_rgb(game.worms[cell].color_t);
            *entry = if dark {
                [r / 2, g / 2, b / 2, 255]
            } else {
                [r, g, b, 255]
            };
        }
    }
    lut
}

impl GameView {
    pub fn new() -> Self {
        let pixels = vec![0u32; GRID_W * GRID_H];
        let image = macroquad::texture::Image {
            bytes: vec![0u8; GRID_W * GRID_H * 4],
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

        let lut = trail_lut(game);
        // Convert through u32 words: one load/store per pixel, which also
        // keeps the unoptimised (opt-level 0) build cheap.
        let lut32: [u32; 256] = std::array::from_fn(|i| u32::from_ne_bytes(lut[i]));
        let words = &mut self.pixels[..];
        let cells = game.grid.cells();
        let n = words.len().min(cells.len());
        let (words, cells) = (&mut words[..n], &cells[..n]);
        // Plain indexed loop: no iterator adaptor calls at opt-level 0.
        let mut i = 0;
        while i < n {
            words[i] = lut32[cells[i] as usize];
            i += 1;
        }
        // Background lines only show through empty cells, so they are drawn
        // after the trails (touching a few thousand pixels, not all of them).
        self.draw_background(game);
        // SAFETY: any initialised `[u32]` is valid as `[u8]` of 4x the length
        // (alignment only relaxes), and the borrow lasts for this call.
        let bytes = unsafe {
            std::slice::from_raw_parts(self.pixels.as_ptr().cast::<u8>(), self.pixels.len() * 4)
        };
        self.texture
            .update_from_bytes(GRID_W as u32, GRID_H as u32, bytes);
    }

    fn draw_background(&mut self, game: &Game) {
        // `setup_background_effect` randomises spacing, colour and speed per round;
        // `TForm1.GLSceneViewer1BeforeRender` draws full-screen 1-px lines that scroll.
        if !game.settings.background_effect {
            return;
        }
        let color = u32::from_ne_bytes([
            game.grid_color[0],
            game.grid_color[1],
            game.grid_color[2],
            255,
        ]);
        let t = self.elapsed;
        let cells = game.grid.cells();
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
                let i = y * GRID_W + xi;
                if cells[i] == EMPTY {
                    self.pixels[i] = color;
                }
            }
            x += sx;
        }
        let mut y = phase_y;
        while y < GRID_H as f64 {
            let yi = y as usize;
            let row = yi * GRID_W;
            for x in 0..GRID_W {
                if cells[row + x] == EMPTY {
                    self.pixels[row + x] = color;
                }
            }
            y += sy;
        }
    }

    pub fn draw(&self, _game: &Game) {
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

        // `TForm1.GLSceneViewer1BeforeRender`: white rectangle (16,56)-(624,464).
        crate::ui::draw_frame(
            config::PLAYFIELD_X,
            config::PLAYFIELD_Y,
            config::PLAYFIELD_DRAW_WIDTH,
            config::PLAYFIELD_DRAW_HEIGHT,
            1.0,
            WHITE,
        );

        // The user asked to remove the port-only head graphic entirely. The
        // original head is a runtime GLScene light/glow object; the port now
        // shows only the raster trail.
    }
}

impl Default for GameView {
    fn default() -> Self {
        Self::new()
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::settings::Settings;

    #[test]
    fn result_screens_halve_trail_colours() {
        let mut game = Game::new(Settings::default());
        game.phase = Phase::Playing;
        let full = trail_lut(&game);
        game.phase = Phase::RoundOver;
        let dark = trail_lut(&game);
        for c in 0..3 {
            for ch in 0..3 {
                assert_eq!(dark[c][ch], full[c][ch] / 2);
            }
        }
        assert_eq!(dark[EMPTY as usize], BACKGROUND);
        game.phase = Phase::MatchOver;
        assert_eq!(trail_lut(&game)[0], dark[0]);
    }
}
