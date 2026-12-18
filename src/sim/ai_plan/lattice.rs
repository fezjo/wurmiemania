//! Coarse lattice view of the playfield: free space, clearance, regions and
//! Voronoi territory.
//!
//! The 608x408 raster is reduced to `bs x bs` pixel cells (4 for the fine
//! lattice, 8 for the quick one used inside the duel search). A cell is solid
//! when any of its even/even raster samples is occupied: a 2x2 brush always
//! covers exactly one even/even pixel, so no trail slips between samples. The
//! outermost ring is always solid, so a flood fill never leaves the array
//! and needs no bounds checks.

use crate::sim::grid::{EMPTY, GRID_H, GRID_W};

pub struct Lattice {
    pub w: usize,
    pub h: usize,
    pub bs: usize,
    pub solid: Vec<u8>,
    /// Distance in cells to the nearest solid cell (4-neighbour), capped.
    pub clear: Vec<u8>,
    owner: Vec<u8>,
    flipped: Vec<u32>,
    fa: Vec<u32>,
    na: Vec<u32>,
    /// Frontier buffers of the Voronoi fill, as long as the lattice: every
    /// cell joins one frontier once, so they never overflow.
    vf: [Vec<u32>; 4],
    pub built_at: f64,
}

/// Result of a Voronoi fill.
#[derive(Debug, Clone, Copy, Default, PartialEq, Eq)]
pub struct Share {
    pub mine: u32,
    pub theirs: u32,
}

impl Lattice {
    /// Copy the map of `other` (same cell size), keeping this lattice's own
    /// scratch: the workers of a parallel batch share one rebuild.
    #[cfg_attr(target_arch = "wasm32", allow(dead_code))]
    pub fn copy_map_from(&mut self, other: &Lattice) {
        self.solid.clone_from(&other.solid);
        self.clear.clone_from(&other.clear);
        self.built_at = other.built_at;
    }

    pub fn new(bs: usize) -> Lattice {
        let (w, h) = (GRID_W / bs, GRID_H / bs);
        Lattice {
            w,
            h,
            bs,
            solid: vec![1; w * h],
            clear: vec![0; w * h],
            owner: vec![0; w * h],
            flipped: Vec::new(),
            fa: Vec::new(),
            na: Vec::new(),
            vf: std::array::from_fn(|_| vec![0; w * h]),
            built_at: f64::NEG_INFINITY,
        }
    }

    #[inline]
    pub fn cell_of(&self, x: f64, y: f64) -> u32 {
        let bx = ((x / self.bs as f64) as i32).clamp(1, self.w as i32 - 2) as usize;
        let by = ((y / self.bs as f64) as i32).clamp(1, self.h as i32 - 2) as usize;
        (by * self.w + bx) as u32
    }

    /// Lattice cell of a raster index.
    #[inline]
    pub fn cell_of_raster(&self, i: u32) -> u32 {
        let (x, y) = (i as usize % GRID_W, i as usize / GRID_W);
        ((y / self.bs).clamp(1, self.h - 2) * self.w + (x / self.bs).clamp(1, self.w - 2)) as u32
    }

    pub fn rebuild(&mut self, cells: &[u8], now: f64) {
        let bs = self.bs;
        for by in 0..self.h {
            for bx in 0..self.w {
                let edge = bx == 0 || by == 0 || bx == self.w - 1 || by == self.h - 1;
                let mut hit = edge;
                if !hit {
                    let base = by * bs * GRID_W + bx * bs;
                    'scan: for dy in (0..bs).step_by(2) {
                        for dx in (0..bs).step_by(2) {
                            if cells[base + dy * GRID_W + dx] != EMPTY {
                                hit = true;
                                break 'scan;
                            }
                        }
                    }
                }
                self.solid[by * self.w + bx] = u8::from(hit);
            }
        }
        self.built_at = now;
    }

    /// Coarser copy: a cell is solid when any of its 2x2 fine cells is.
    pub fn rebuild_from(&mut self, fine: &Lattice) {
        debug_assert_eq!(fine.bs * 2, self.bs);
        for by in 0..self.h {
            for bx in 0..self.w {
                let i = (2 * by) * fine.w + 2 * bx;
                let s = fine.solid[i]
                    | fine.solid[i + 1]
                    | fine.solid[i + fine.w]
                    | fine.solid[i + fine.w + 1];
                let edge = bx == 0 || by == 0 || bx == self.w - 1 || by == self.h - 1;
                self.solid[by * self.w + bx] = u8::from(s != 0 || edge);
            }
        }
        self.built_at = fine.built_at;
    }

    /// Fill `clear` with the 4-neighbour distance to the nearest solid cell.
    pub fn compute_clearance(&mut self) {
        let n = self.w * self.h;
        self.fa.clear();
        for i in 0..n {
            if self.solid[i] != 0 {
                self.clear[i] = 0;
                self.fa.push(i as u32);
            } else {
                self.clear[i] = u8::MAX;
            }
        }
        let w = self.w as u32;
        let mut d = 0u8;
        while !self.fa.is_empty() && d < 60 {
            d += 1;
            self.na.clear();
            for k in 0..self.fa.len() {
                let c = self.fa[k];
                for nb in [c.wrapping_sub(1), c + 1, c.wrapping_sub(w), c + w] {
                    if (nb as usize) < n && self.clear[nb as usize] == u8::MAX {
                        self.clear[nb as usize] = d;
                        self.na.push(nb);
                    }
                }
            }
            std::mem::swap(&mut self.fa, &mut self.na);
        }
    }

    /// Start a temporary overlay of extra solid cells (trails of simulated
    /// heads). Always pair with [`Lattice::end`].
    pub fn begin(&mut self) {
        self.flipped.clear();
    }

    pub fn mark_cells(&mut self, cells: &[u32]) {
        for &c in cells {
            if self.solid[c as usize] == 0 {
                self.solid[c as usize] = 1;
                self.flipped.push(c);
            }
        }
    }

    /// Mark the cells covering raster indices.
    pub fn mark_raster(&mut self, raster: &[u32]) {
        for &r in raster {
            let c = self.cell_of_raster(r);
            if self.solid[c as usize] == 0 {
                self.solid[c as usize] = 1;
                self.flipped.push(c);
            }
        }
    }

    pub fn end(&mut self) {
        for &c in &self.flipped {
            self.solid[c as usize] = 0;
        }
        self.flipped.clear();
    }

    fn mark_extra(&mut self, extra: &[u32]) {
        self.begin();
        self.mark_cells(extra);
    }

    fn unmark_extra(&mut self) {
        self.end();
    }

    /// Free cells reachable from `from` when the cells in `extra` also count
    /// as solid. `from` itself is the seed even when solid.
    pub fn area(&mut self, from: u32, extra: &[u32]) -> u32 {
        self.mark_extra(extra);
        let count = self.area_core(from);
        self.unmark_extra();
        count
    }

    pub fn area_core(&mut self, from: u32) -> u32 {
        self.owner.fill(0);
        self.fa.clear();
        self.owner[from as usize] = 1;
        self.fa.push(from);
        let w = self.w as u32;
        let mut count = 0u32;
        let mut head = 0;
        while head < self.fa.len() {
            let c = self.fa[head];
            head += 1;
            for nb in [c - 1, c + 1, c - w, c + w] {
                let n = nb as usize;
                if self.solid[n] == 0 && self.owner[n] == 0 {
                    self.owner[n] = 1;
                    self.fa.push(nb);
                    count += 1;
                }
            }
        }
        count
    }

    /// Does the fill from `from` reach a cell within one step of any of the
    /// `targets` (enemy heads, which sit inside solid cells)?
    pub fn reaches_any(&mut self, from: u32, targets: &[u32]) -> bool {
        if targets.is_empty() {
            return false;
        }
        self.owner.fill(0);
        self.fa.clear();
        // Targets are marked 3, so the hit test is one load per neighbour.
        for &t in targets {
            self.owner[t as usize] = 3;
        }
        self.owner[from as usize] = 1;
        self.fa.push(from);
        let w = self.w as u32;
        let mut head = 0;
        while head < self.fa.len() {
            let c = self.fa[head];
            head += 1;
            for nb in [c - 1, c + 1, c - w, c + w] {
                let n = nb as usize;
                if self.owner[n] == 3 {
                    return true;
                }
                if self.solid[n] == 0 && self.owner[n] == 0 {
                    self.owner[n] = 1;
                    self.fa.push(nb);
                }
            }
        }
        false
    }

    /// Voronoi territory. `me` starts `lag` layers late (the time its plan
    /// takes); every foe `(cell, lag)` starts at its own layer and wins ties.
    /// Cells in `extra` count as solid. Seeds are claimed even when solid
    /// (heads sit on their own trail).
    #[cfg(test)]
    pub fn voronoi(&mut self, me: u32, lag: usize, foes: &[(u32, usize)], extra: &[u32]) -> Share {
        self.mark_extra(extra);
        let share = self.voronoi_core(me, lag, foes);
        self.unmark_extra();
        share
    }

    /// [`Lattice::voronoi`] on the cells marked since [`Lattice::begin`].
    pub fn voronoi_core(&mut self, me: u32, lag: usize, foes: &[(u32, usize)]) -> Share {
        let Lattice {
            w,
            solid,
            owner,
            vf,
            ..
        } = self;
        let cells = solid.len();
        let w = *w;
        owner.fill(0);
        let [fa, fb, na, nb] = vf;
        let (mut fa, mut fb, mut na, mut nb) = (&mut fa[..], &mut fb[..], &mut na[..], &mut nb[..]);
        let (mut la, mut lb) = (0usize, 0usize);
        let (mut mine, mut theirs) = (0u32, 0u32);
        let mut layer = 0usize;
        let last_seed = foes.iter().map(|f| f.1).max().unwrap_or(0).max(lag);
        // A frontier cell always has all four neighbours inside the lattice:
        // free cells are interior (the border is solid). A seed on the border
        // is claimed but not expanded.
        let interior = |c: u32| {
            (c as usize) >= w
                && (c as usize) + w < cells
                && (c as usize % w) != 0
                && (c as usize % w) != w - 1
        };
        let w32 = w as u32;
        loop {
            for &(c, l) in foes {
                if l == layer && owner[c as usize] == 0 {
                    owner[c as usize] = 2;
                    if interior(c) {
                        fa[la] = c;
                        la += 1;
                    }
                    theirs += 1;
                }
            }
            if layer == lag && owner[me as usize] == 0 {
                owner[me as usize] = 1;
                if interior(me) {
                    fb[lb] = me;
                    lb += 1;
                }
                mine += 1;
            }
            if la == 0 && lb == 0 && layer >= last_seed {
                break;
            }
            let mut nla = 0usize;
            for &c in &fa[..la] {
                for nbr in [c - 1, c + 1, c - w32, c + w32] {
                    let n = nbr as usize;
                    // SAFETY: `c` is interior (see above), so `n < cells`; a
                    // claimed free cell is interior too, so `nla < cells`.
                    unsafe {
                        if *solid.get_unchecked(n) == 0 && *owner.get_unchecked(n) == 0 {
                            *owner.get_unchecked_mut(n) = 2;
                            *na.get_unchecked_mut(nla) = nbr;
                            nla += 1;
                        }
                    }
                }
            }
            theirs += nla as u32;
            let mut nlb = 0usize;
            for &c in &fb[..lb] {
                for nbr in [c - 1, c + 1, c - w32, c + w32] {
                    let n = nbr as usize;
                    // SAFETY: as above.
                    unsafe {
                        if *solid.get_unchecked(n) == 0 && *owner.get_unchecked(n) == 0 {
                            *owner.get_unchecked_mut(n) = 1;
                            *nb.get_unchecked_mut(nlb) = nbr;
                            nlb += 1;
                        }
                    }
                }
            }
            mine += nlb as u32;
            std::mem::swap(&mut fa, &mut na);
            std::mem::swap(&mut fb, &mut nb);
            la = nla;
            lb = nlb;
            layer += 1;
        }
        Share { mine, theirs }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::grid::Grid;

    fn wall(grid: &mut Grid, x: i32) {
        for y in 0..408 {
            grid.set(x, y, 1);
            grid.set(x + 1, y, 1);
        }
    }

    fn fine(grid: &Grid) -> Lattice {
        let mut l = Lattice::new(4);
        l.rebuild(grid.cells(), 0.0);
        l
    }

    #[test]
    fn the_border_is_solid_and_an_empty_field_is_one_region() {
        let l = fine(&Grid::new());
        let mut l = l;
        let all = (l.w - 2) * (l.h - 2);
        let c = l.cell_of(300.0, 200.0);
        assert_eq!(l.area(c, &[]) as usize, all - 1);
    }

    #[test]
    fn a_wall_splits_regions_and_territory_follows() {
        let mut grid = Grid::new();
        wall(&mut grid, 300);
        let mut l = fine(&grid);
        let me = l.cell_of(100.0, 200.0);
        let other = l.cell_of(500.0, 200.0);
        assert!(!l.reaches_any(me, &[other]));
        let a = l.area(me, &[]);
        assert!(a > 7000 && a < 7600, "{a}");
        let s = l.voronoi(me, 0, &[(other, 0)], &[]);
        assert_eq!(s.mine, a + 1);
        assert!(s.theirs > 6500);
    }

    #[test]
    fn extra_cells_are_temporary() {
        let mut l = fine(&Grid::new());
        let me = l.cell_of(100.0, 200.0);
        let before = l.area(me, &[]);
        let ring: Vec<u32> = (0..l.w as u32).map(|x| 50 * l.w as u32 + x).collect();
        let cut = l.area(me, &ring);
        assert!(cut < before);
        assert_eq!(l.area(me, &[]), before);
    }

    #[test]
    fn a_later_start_gives_ground_away() {
        let mut l = fine(&Grid::new());
        let me = l.cell_of(100.0, 200.0);
        let foe = [(l.cell_of(300.0, 200.0), 0)];
        let a = l.voronoi(me, 0, &foe, &[]);
        let b = l.voronoi(me, 25, &foe, &[]);
        assert!(b.mine < a.mine && b.theirs > a.theirs);
    }

    #[test]
    fn clearance_is_the_distance_to_the_nearest_wall() {
        let mut l = fine(&Grid::new());
        l.compute_clearance();
        let row = 50 * l.w;
        assert_eq!(l.clear[row], 0);
        assert_eq!(l.clear[row + 1], 1);
        assert_eq!(l.clear[row + 3], 3);
    }

    #[test]
    fn the_quick_lattice_is_a_conservative_copy() {
        let mut grid = Grid::new();
        wall(&mut grid, 300);
        let f = fine(&grid);
        let mut q = Lattice::new(8);
        q.rebuild_from(&f);
        assert!(q.solid[q.cell_of(301.0, 100.0) as usize] != 0);
        assert!(q.solid[q.cell_of(100.0, 100.0) as usize] == 0);
    }
}
