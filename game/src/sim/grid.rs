//! The 608x408 pixel occupancy grid.
//!
//! The original stores one byte per pixel at `0x8c8a54`:
//! `0xff` = empty, `0..=12` = the worm that owns that pixel. Drawing and
//! collision are both done on this grid. Entities such as bombs, rockets and
//! viruses live in separate arrays; only worm trails are encoded here.

use crate::config;

pub const EMPTY: u8 = 0xff;
pub const GRID_W: usize = config::PLAYFIELD_WIDTH as usize;
pub const GRID_H: usize = config::PLAYFIELD_HEIGHT as usize;
pub const GRID_LEN: usize = GRID_W * GRID_H;

/// Fixed worm colour palette, TColor (BGR) order from the original.
pub const WORM_COLORS: [u32; 15] = [
    0x00ff00, // 0 green
    0x0000ff, // 1 blue
    0xff0000, // 2 red
    0xffff00, // 3 yellow
    0x00ffff, // 4 cyan
    0xff00ff, // 5 magenta
    0x80ff00, // 6 chartreuse
    0xff8000, // 7 orange
    0x808080, // 8 grey
    0x0080ff, // 9 azure
    0x8000ff, // 10 violet
    0xff0080, // 11 pink
    0xffffff, // 12 white
    0xc0c0c0, // 13 silver (port extension)
    0x804000, // 14 brown (port extension)
];

pub fn tcolor_rgb(value: u32) -> [u8; 3] {
    [value as u8, (value >> 8) as u8, (value >> 16) as u8]
}

#[derive(Clone)]
pub struct Grid {
    cells: Vec<u8>,
}

impl Grid {
    pub fn new() -> Self {
        Self {
            cells: vec![EMPTY; GRID_LEN],
        }
    }

    pub fn clear(&mut self) {
        self.cells.fill(EMPTY);
    }

    #[inline]
    pub fn index(x: i32, y: i32) -> Option<usize> {
        if x < 0 || y < 0 || x >= GRID_W as i32 || y >= GRID_H as i32 {
            None
        } else {
            Some(y as usize * GRID_W + x as usize)
        }
    }

    #[inline]
    pub fn get(&self, x: i32, y: i32) -> u8 {
        Self::index(x, y)
            .map(|i| self.cells[i])
            .unwrap_or(EMPTY)
    }

    #[inline]
    pub fn set(&mut self, x: i32, y: i32, value: u8) {
        if let Some(i) = Self::index(x, y) {
            self.cells[i] = value;
        }
    }

    #[inline]
    pub fn is_empty(&self, x: i32, y: i32) -> bool {
        self.get(x, y) == EMPTY
    }

    pub fn cells(&self) -> &[u8] {
        &self.cells
    }

    pub fn cells_mut(&mut self) -> &mut [u8] {
        &mut self.cells
    }

    /// Paint a filled disc into the grid. Used by explosions, atomic bombs and
    /// thick worms. `value` = EMPTY clears.
    pub fn disc(&mut self, cx: i32, cy: i32, radius: i32, value: u8) {
        let r2 = radius * radius;
        for y in (cy - radius)..=(cy + radius) {
            for x in (cx - radius)..=(cx + radius) {
                let dx = x - cx;
                let dy = y - cy;
                if dx * dx + dy * dy <= r2 {
                    self.set(x, y, value);
                }
            }
        }
    }

    pub fn rect(&mut self, x0: i32, y0: i32, x1: i32, y1: i32, value: u8) {
        for y in y0..=y1 {
            for x in x0..=x1 {
                self.set(x, y, value);
            }
        }
    }
}

impl Default for Grid {
    fn default() -> Self {
        Self::new()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn grid_dimensions_match_original() {
        assert_eq!(GRID_W, 608);
        assert_eq!(GRID_H, 408);
        assert_eq!(GRID_LEN, 0x3c900);
    }

    #[test]
    fn out_of_bounds_is_empty_and_ignored() {
        let mut grid = Grid::new();
        assert_eq!(grid.get(-1, 0), EMPTY);
        grid.set(-1, 0, 3);
        assert_eq!(grid.get(-1, 0), EMPTY);
        assert_eq!(grid.get(0, 0), EMPTY);
        grid.set(0, 0, 3);
        assert_eq!(grid.get(0, 0), 3);
    }
}
