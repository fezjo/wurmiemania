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
    /// Round-over tombstone, `GRAVE_SIZE` square, true where it is white.
    grave_icon: Vec<bool>,
    /// Background lines of this computer, used when the simulation did not
    /// roll any (its rules have the effect off but the player turned it on
    /// here, which is a purely local choice).
    local_bg: Bg,
}

/// One set of scrolling background-line parameters.
#[derive(Clone, Copy)]
struct Bg {
    color: [u8; 3],
    spacing_x: i32,
    spacing_y: i32,
    speed_x: f64,
    speed_y: f64,
    dir_x: f64,
    dir_y: f64,
}

impl Bg {
    fn random() -> Self {
        let mut state = (macroquad::prelude::get_time().to_bits() | 1).wrapping_mul(0x9E37_79B9_7F4A_7C15);
        let mut next = |n: u64| {
            state ^= state << 13;
            state ^= state >> 7;
            state ^= state << 17;
            (state >> 11) % n
        };
        Self {
            color: [next(0x40) as u8, next(0x40) as u8, next(0x40) as u8],
            speed_y: (next(0xA0) + 5) as f64,
            speed_x: (next(0x78) + 5) as f64,
            spacing_x: (next(100) + 20) as i32,
            spacing_y: (next(0x50) + 20) as i32,
            dir_y: if next(2) == 0 { -1.0 } else { 1.0 },
            dir_x: if next(2) == 0 { -1.0 } else { 1.0 },
        }
    }
}

const GRAVE_SIZE: usize = 20;
/// Half the 16 px size a death sprite starts at.
const RIP_HALF_SIZE: f64 = 8.0;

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
            grave_icon: Vec::new(),
            local_bg: Bg::random(),
        }
    }

    /// A new round: roll this computer's own background lines again.
    pub fn reroll_background(&mut self) {
        self.local_bg = Bg::random();
    }

    /// Set the tombstone from the `rip2` sprite (RGBA, any square size):
    /// shrunk to 12x12, every cell that is mostly opaque and bright is white.
    pub fn set_grave_icon(&mut self, image: &macroquad::texture::Image) {
        let (w, h) = (image.width as usize, image.height as usize);
        let mut icon = vec![false; GRAVE_SIZE * GRAVE_SIZE];
        for gy in 0..GRAVE_SIZE {
            for gx in 0..GRAVE_SIZE {
                let (mut sum, mut n) = (0.0_f32, 0.0_f32);
                for y in
                    (gy * h / GRAVE_SIZE)..((gy + 1) * h / GRAVE_SIZE).max(gy * h / GRAVE_SIZE + 1)
                {
                    for x in (gx * w / GRAVE_SIZE)
                        ..((gx + 1) * w / GRAVE_SIZE).max(gx * w / GRAVE_SIZE + 1)
                    {
                        let p = &image.bytes[(y * w + x) * 4..(y * w + x) * 4 + 4];
                        let lum = p[0].max(p[1]).max(p[2]) as f32 / 255.0;
                        sum += lum * p[3] as f32 / 255.0;
                        n += 1.0;
                    }
                }
                icon[gy * GRAVE_SIZE + gx] = n > 0.0 && sum / n > 0.35;
            }
        }
        self.grave_icon = icon;
    }

    /// White tombstones where worms died. Stamped into empty cells only and
    /// after the background lines, so player trails are drawn over them and
    /// they cover the background effect.
    fn stamp_graves(&mut self, game: &Game) {
        if !matches!(game.phase, Phase::RoundOver | Phase::MatchOver) || self.grave_icon.is_empty()
        {
            return;
        }
        let cells = game.grid.cells();
        let white = u32::from_ne_bytes([255, 255, 255, 255]);
        for (owner, grave) in game.graves.iter().enumerate() {
            let Some((gx, gy)) = *grave else { continue };
            // A death sprite that is still more than half its starting size
            // is on screen (frozen when the round ended): it marks the death
            // by itself, so the tombstone would only confuse.
            if game
                .entities
                .rips
                .iter()
                .any(|r| r.owner == owner && r.visible && r.width > RIP_HALF_SIZE)
            {
                continue;
            }
            let (x0, y0) = (
                gx.round() as i32 - GRAVE_SIZE as i32 / 2,
                gy.round() as i32 - GRAVE_SIZE as i32 / 2,
            );
            for iy in 0..GRAVE_SIZE as i32 {
                for ix in 0..GRAVE_SIZE as i32 {
                    let (x, y) = (x0 + ix, y0 + iy);
                    if x < 0 || y < 0 || x >= GRID_W as i32 || y >= GRID_H as i32 {
                        continue;
                    }
                    let i = y as usize * GRID_W + x as usize;
                    if self.grave_icon[iy as usize * GRAVE_SIZE + ix as usize] && cells[i] == EMPTY
                    {
                        self.pixels[i] = white;
                    }
                }
            }
        }
    }

    /// `background` is this computer's own choice of the scrolling lines.
    /// `predicted` is the host-confirmed state and a bit mask of this
    /// computer's players: trail that `game` has beyond it and that belongs
    /// to somebody else is only a guess and is drawn dimmed.
    pub fn update(
        &mut self,
        game: &Game,
        dt: f64,
        background: bool,
        predicted: Option<(&Game, u16)>,
    ) {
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
        if let Some((confirmed, local)) = predicted {
            let sure = confirmed.grid.cells();
            let dim: [u32; crate::sim::MAX_PLAYERS] = std::array::from_fn(|p| {
                let [r, g, b, _] = lut[p];
                u32::from_ne_bytes([
                    (r as f32 * 0.4) as u8,
                    (g as f32 * 0.4) as u8,
                    (b as f32 * 0.4) as u8,
                    255,
                ])
            });
            for i in 0..n.min(sure.len()) {
                let owner = cells[i] as usize;
                if owner < crate::sim::MAX_PLAYERS && sure[i] != cells[i] && local & (1 << owner) == 0
                {
                    words[i] = dim[owner];
                }
            }
        }
        // Background lines only show through empty cells, so they are drawn
        // after the trails (touching a few thousand pixels, not all of them).
        if background {
            self.draw_background(game);
        }
        self.stamp_graves(game);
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
        let bg = if game.settings.background_effect {
            Bg {
                color: game.grid_color,
                spacing_x: game.grid_spacing_x,
                spacing_y: game.grid_spacing_y,
                speed_x: game.grid_speed_x,
                speed_y: game.grid_speed_y,
                dir_x: game.grid_dir_x,
                dir_y: game.grid_dir_y,
            }
        } else {
            self.local_bg
        };
        let color = u32::from_ne_bytes([bg.color[0], bg.color[1], bg.color[2], 255]);
        let t = self.elapsed;
        let cells = game.grid.cells();
        let sx = bg.spacing_x.max(1) as f64;
        let sy = bg.spacing_y.max(1) as f64;
        let phase_x = (bg.dir_x * bg.speed_x * t).rem_euclid(sx);
        let phase_y = (bg.dir_y * bg.speed_y * t).rem_euclid(sy);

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
        // No head graphic: in the original the head is only the 2x2 brush stamped
        // into the trail (`Unit1.pas` has no head sprite or light object).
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
