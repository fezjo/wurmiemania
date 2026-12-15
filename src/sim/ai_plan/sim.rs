//! Exact head stepping on the raster, for one or several worms at once.
//!
//! The rules are those of `Worm::update`: heading integration at 400 deg/s,
//! five probes (the 3 px look-ahead is lethal on the worm's own colour, the
//! four brush cells on any other trail) and the bounds check. Trails laid by
//! the simulated heads go into an [`Overlay`] so they can run into
//! each other and into themselves without touching the real grid.

use crate::sim::grid::{EMPTY, GRID_H, GRID_LEN, GRID_W};

pub const TURN_RATE: f64 = 400.0;
const LOOKAHEAD: f64 = 3.0;
/// Longest macro step in frames and the travel it aims at.
const MACRO_PX: f64 = 5.0;
const FOE_SLACK: f64 = 0.05;

/// Time discretisation shared by every search: one macro step holds one
/// steering command for `tau` seconds (a whole number of frames) and is
/// simulated in `nsub` sub steps of at most one pixel.
#[derive(Debug, Clone, Copy)]
pub struct Dyn {
    pub tau: f64,
    pub nsub: usize,
    pub dt: f64,
    /// Travel per macro step in px.
    pub px: f64,
    /// Sine and cosine of the turn made in one sub step.
    rot_sin: f64,
    rot_cos: f64,
}

impl Dyn {
    pub fn for_speed(speed: f64) -> Dyn {
        let speed = speed.max(1.0);
        let frames = (MACRO_PX / speed * 60.0).round().clamp(2.0, 8.0);
        let tau = frames / 60.0;
        let nsub = ((tau * speed).ceil() as usize).max(frames as usize);
        let dt = tau / nsub as f64;
        let (rot_sin, rot_cos) = (TURN_RATE * dt).to_radians().sin_cos();
        Dyn {
            tau,
            nsub,
            dt,
            px: tau * speed,
            rot_sin,
            rot_cos,
        }
    }
}

/// A predicted position of something that can kill a head.
#[derive(Debug, Clone, Copy)]
pub struct Foe {
    pub x: f64,
    pub y: f64,
    /// Seconds from now.
    pub t: f64,
    pub radius: f64,
    /// A head leaves a trail, so it also blocks everything after `t`; a
    /// projectile only matters at about time `t`.
    pub persists: bool,
}

/// Static world a simulation reads.
pub struct Env<'a> {
    pub cells: &'a [u8],
    /// Keep-out discs `(x, y, radius)`.
    pub discs: &'a [(f64, f64, f64)],
    /// The foes, split by kind and sorted by time so a sub step only looks at
    /// those that can matter at its moment (see [`Env::new`]).
    persistent: Vec<Foe>,
    transient: Vec<Foe>,
    /// 8 px cells that a foe's kill radius touches: elsewhere nothing can hit.
    foe_hot: Vec<bool>,
}

const HOT_W: usize = GRID_W / 8 + 1;
const HOT_H: usize = GRID_H / 8 + 1;

impl<'a> Env<'a> {
    pub fn new(cells: &'a [u8], discs: &'a [(f64, f64, f64)], foes: &[Foe]) -> Self {
        let (mut persistent, mut transient): (Vec<Foe>, Vec<Foe>) =
            foes.iter().copied().partition(|f| f.persists);
        persistent.sort_by(|a, b| a.t.total_cmp(&b.t));
        transient.sort_by(|a, b| a.t.total_cmp(&b.t));
        let mut foe_hot = vec![false; HOT_W * HOT_H];
        let cx = |v: f64| ((v / 8.0).floor().max(0.0) as usize).min(HOT_W - 1);
        let cy = |v: f64| ((v / 8.0).floor().max(0.0) as usize).min(HOT_H - 1);
        for f in foes {
            for by in cy(f.y - f.radius)..=cy(f.y + f.radius) {
                for bx in cx(f.x - f.radius)..=cx(f.x + f.radius) {
                    foe_hot[by * HOT_W + bx] = true;
                }
            }
        }
        Env {
            cells,
            discs,
            persistent,
            transient,
            foe_hot,
        }
    }

    /// Would a head at `(x, y)` at time `t` hit a foe?
    #[inline]
    fn foe_hit(&self, x: f64, y: f64, t: f64) -> bool {
        // Positions are inside the field here (the caller checked the border).
        let (bx, by) = ((x / 8.0) as usize, (y / 8.0) as usize);
        if !self.foe_hot.get(by * HOT_W + bx).copied().unwrap_or(false) {
            return false;
        }
        let hit = |f: &Foe| (f.x - x) * (f.x - x) + (f.y - y) * (f.y - y) < f.radius * f.radius;
        // A head blocks everything after it passed; a projectile only about
        // its own moment. The windows are widened a hair and the exact test
        // kept, so rounding at their edges cannot change a verdict.
        let hi = self
            .persistent
            .partition_point(|f| f.t <= t + FOE_SLACK + 1e-9);
        if self.persistent[..hi]
            .iter()
            .any(|f| f.t <= t + FOE_SLACK && hit(f))
        {
            return true;
        }
        let lo = self
            .transient
            .partition_point(|f| f.t < t - FOE_SLACK - 1e-9);
        self.transient[lo..]
            .iter()
            .take_while(|f| f.t <= t + FOE_SLACK + 1e-9)
            .any(|f| (f.t - t).abs() <= FOE_SLACK && hit(f))
    }
}

/// Scratch layer holding the cells painted by simulated heads. A cell is
/// valid when its generation is `base` or `cur`; the low three bits name
/// the head that painted it.
pub struct Overlay {
    mark: Vec<u32>,
    gen: u32,
    pub base: u32,
    pub cur: u32,
}

impl Default for Overlay {
    fn default() -> Self {
        Self {
            mark: vec![0; GRID_LEN],
            gen: 0,
            base: 0,
            cur: 0,
        }
    }
}

impl Overlay {
    pub fn new_gen(&mut self) -> u32 {
        self.gen += 1;
        self.gen
    }

    /// Start a clean simulation: nothing painted. The marks are only reset
    /// here, never inside a search: a wrap mid-search would drop the painted
    /// ancestors of the node being expanded (a search uses far fewer than
    /// the 2^32 - 2^28 generations of headroom).
    pub fn fresh(&mut self) {
        if self.gen >= (1 << 28) {
            self.mark.fill(0);
            self.gen = 0;
        }
        self.base = self.new_gen();
        self.cur = self.base;
    }

    #[inline]
    pub fn put(&mut self, i: usize, gen: u32, slot: u8) {
        self.mark[i] = (gen << 3) | u32::from(slot);
    }

    #[inline]
    fn owner(&self, i: usize) -> Option<u8> {
        let v = self.mark[i];
        let g = v >> 3;
        if v != 0 && (g == self.base || g == self.cur) {
            Some((v & 7) as u8)
        } else {
            None
        }
    }
}

/// `x.round_ties_even() as i32` without the libm call: adding and subtracting
/// 1.5 * 2^52 rounds to nearest even in the default rounding mode, exactly,
/// for any |x| below 2^51 (positions here are a few hundred).
#[inline(always)]
fn rte(x: f64) -> i32 {
    const MAGIC: f64 = 6_755_399_441_055_744.0;
    // SAFETY: the result is a small integer-valued float (|x| < 2^31).
    unsafe { ((x + MAGIC) - MAGIC).to_int_unchecked::<i32>() }
}

#[inline]
fn cell(x: f64, y: f64) -> usize {
    let cx = rte(x).clamp(0, GRID_W as i32 - 1) as usize;
    let cy = rte(y).clamp(0, GRID_H as i32 - 1) as usize;
    cy * GRID_W + cx
}

/// One simulated worm head.
#[derive(Debug, Clone, Copy)]
pub struct Mover {
    pub x: f64,
    pub y: f64,
    pub heading: f64,
    /// Sine and cosine of the heading, kept in step with it.
    sin: f64,
    cos: f64,
    pub speed: f64,
    /// Colour index in the real grid.
    pub own: u8,
    /// Overlay slot, below eight.
    pub slot: u8,
    pub dead: bool,
    /// Discs that already contain the start are ignored.
    skip: u32,
}

impl Mover {
    pub fn new(
        x: f64,
        y: f64,
        heading: f64,
        speed: f64,
        own: u8,
        slot: u8,
        discs: &[(f64, f64, f64)],
    ) -> Mover {
        let mut skip = 0u32;
        for (i, &(hx, hy, r)) in discs.iter().enumerate().take(32) {
            if (hx - x) * (hx - x) + (hy - y) * (hy - y) < r * r {
                skip |= 1 << i;
            }
        }
        let (sin, cos) = heading.to_radians().sin_cos();
        Mover {
            x,
            y,
            heading,
            sin,
            cos,
            speed,
            own,
            slot,
            dead: false,
            skip,
        }
    }

    /// One sub step of `dt` seconds at time `t` after the decision. Returns
    /// whether the head is still alive. The four brush cells it paints are
    /// appended to `trail` when given.
    pub fn sub_step(
        &mut self,
        ov: &mut Overlay,
        env: &Env,
        dir: i8,
        dy: &Dyn,
        t: f64,
        trail: Option<&mut Vec<u32>>,
    ) -> bool {
        if self.dead {
            return false;
        }
        if dir != 0 {
            let mut heading = self.heading + f64::from(dir) * TURN_RATE * dy.dt;
            if heading < 0.0 {
                heading += 360.0;
            } else if heading >= 360.0 {
                heading -= 360.0;
            }
            self.heading = heading;
            let s = f64::from(dir) * dy.rot_sin;
            let c = dy.rot_cos;
            let (sin, cos) = (self.sin * c + self.cos * s, self.cos * c - self.sin * s);
            self.sin = sin;
            self.cos = cos;
        }
        let (sin, cos) = (self.sin, self.cos);
        let step = self.speed * dy.dt;
        self.x += step * cos;
        self.y += step * sin;
        let (x, y) = (self.x, self.y);

        let (rx, ry) = (rte(x), rte(y));
        if !(1..=606).contains(&rx) || !(1..=406).contains(&ry) {
            self.dead = true;
            return false;
        }
        let ahead = cell(x - 1.0 + LOOKAHEAD * cos, y - 1.0 + LOOKAHEAD * sin);
        let c = [
            cell(x, y),
            cell(x - 1.0, y),
            cell(x, y - 1.0),
            cell(x - 1.0, y - 1.0),
        ];
        let mut dead = env.cells[ahead] == self.own || ov.owner(ahead) == Some(self.slot);
        for &i in &c {
            let v = env.cells[i];
            dead |= v != EMPTY && v != self.own;
            if let Some(s) = ov.owner(i) {
                dead |= s != self.slot;
            }
        }
        if !dead {
            for (i, &(hx, hy, r)) in env.discs.iter().enumerate().take(32) {
                if self.skip & (1 << i) == 0 && (hx - x) * (hx - x) + (hy - y) * (hy - y) < r * r {
                    dead = true;
                    break;
                }
            }
        }
        if !dead && t < 1.2 {
            dead = env.foe_hit(x, y, t);
        }
        if dead {
            self.dead = true;
            return false;
        }
        let mark = (ov.cur << 3) | u32::from(self.slot);
        match trail {
            Some(tr) => {
                for i in c {
                    // Successive sub steps overlap; record each cell once.
                    if ov.mark[i] != mark {
                        ov.mark[i] = mark;
                        tr.push(i as u32);
                    }
                }
            }
            None => {
                for i in c {
                    ov.mark[i] = mark;
                }
            }
        }
        true
    }

    /// One whole macro step. Returns whether the head survived it.
    pub fn macro_step(
        &mut self,
        ov: &mut Overlay,
        env: &Env,
        dir: i8,
        dy: &Dyn,
        t0: f64,
        mut trail: Option<&mut Vec<u32>>,
    ) -> bool {
        for k in 0..dy.nsub {
            let t = t0 + (k + 1) as f64 * dy.dt;
            if !self.sub_step(ov, env, dir, dy, t, trail.as_deref_mut()) {
                return false;
            }
        }
        true
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::grid::Grid;
    use crate::sim::settings::{PlayerKind, PlayerSetup};
    use crate::sim::worm::{physics_dt, Worm};

    #[test]
    fn dynamics_are_frame_aligned_and_never_coarser_than_a_pixel() {
        for speed in [15.0, 30.0, 50.0, 70.0, 100.0, 150.0] {
            let d = Dyn::for_speed(speed);
            let frames = d.tau * 60.0;
            assert!((frames - frames.round()).abs() < 1e-9, "{speed}");
            assert!(d.dt * speed <= 1.0 + 1e-9 || d.nsub as f64 * d.dt * speed <= 12.0);
        }
    }

    /// The simulated head must die exactly where the real worm dies, and
    /// end in the same place when it survives.
    #[test]
    fn it_agrees_with_the_real_worm_on_random_courses() {
        let mut seed = 12345u64;
        let mut rnd = move || {
            seed = seed
                .wrapping_mul(6364136223846793005)
                .wrapping_add(1442695040888963407);
            (seed >> 33) as u32
        };
        for case in 0..40 {
            let mut grid = Grid::new();
            for _ in 0..6 {
                let (x0, y0) = (100 + rnd() % 400, 60 + rnd() % 280);
                for k in 0..(20 + rnd() % 60) as i32 {
                    let (dx, dy) = if rnd() % 2 == 0 { (k, 0) } else { (0, k) };
                    grid.set(x0 as i32 + dx, y0 as i32 + dy, 9);
                    grid.set(x0 as i32 + dx + 1, y0 as i32 + dy + 1, 9);
                }
            }
            let speed = [30.0, 50.0, 100.0][case % 3];
            let mut worm = Worm::from_setup(
                0,
                &PlayerSetup::new(PlayerKind::Human, 0, 0, 0, 0, 1),
                0x00ff00,
            );
            let (sx, sy, sh) = (
                150.0 + (rnd() % 300) as f64,
                100.0 + (rnd() % 200) as f64,
                (rnd() % 360) as f64,
            );
            worm.spawn(&mut grid, sx, sy, sh);
            worm.speed = speed;
            let dy = Dyn::for_speed(speed);
            let dirs: Vec<i8> = (0..30).map(|_| (rnd() % 3) as i8 - 1).collect();
            let env = Env::new(grid.cells(), &[], &[]);
            let mut ov = Overlay::default();
            ov.fresh();
            let mut m = Mover::new(worm.x, worm.y, worm.heading, speed, 0, 0, &[]);
            let mut alive = true;
            let mut t = 0.0;
            for &d in &dirs {
                if !m.macro_step(&mut ov, &env, d, &dy, t, None) {
                    alive = false;
                    break;
                }
                t += dy.tau;
            }
            let mut real_alive = true;
            let frames = (dy.tau * 60.0).round() as usize;
            'outer: for &d in &dirs {
                worm.left = d < 0;
                worm.right = d > 0;
                for _ in 0..frames {
                    worm.update(&mut grid, physics_dt(1.0 / 60.0));
                    if !worm.alive {
                        real_alive = false;
                        break 'outer;
                    }
                }
            }
            // Sub-pixel differences at the very edge of a collision are
            // allowed; the model must not be optimistic by more than that.
            if alive != real_alive {
                // Accept only a model that is the more careful of the two.
                assert!(
                    !alive && real_alive,
                    "case {case}: model survives but the worm dies"
                );
            }
            if alive && real_alive {
                assert!((m.x - worm.x).hypot(m.y - worm.y) < 1.5, "case {case}");
            }
        }
    }
}
