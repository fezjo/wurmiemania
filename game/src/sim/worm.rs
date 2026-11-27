//! Worm state and exact raster physics.
//!
//! Reconstructed from `FUN_00897ea8` (`0x897ea8`) and `FUN_0089d998`:
//!
//! * speed is px/s, heading is degrees, turn rate 400 deg/s
//! * `head = prev + dt*speed*(cos,sin)`
//! * valid head cells are x 1..=606, y 1..=406
//! * five point probes test the front and a 2x2 head brush
//! * the trail is a 2x2 brush swept at 0.5 px intervals
//! * initial mana is 81.0, not 80; there is no passive regeneration

use crate::sim::grid::{tcolor_rgb, Grid, EMPTY, GRID_H, GRID_W};
use crate::sim::settings::{Job, PlayerKind, PlayerSetup};

pub const MAX_MANA: f64 = 81.0;
pub const MANA_FLOOR: f64 = 1.0;
pub const TURN_RATE_DEG_PER_S: f64 = 400.0;
pub const HEAD_PROBE_DISTANCE: f64 = 3.0;

/// Number of plan slots in the original `TCerv` object (`+0xfe0` / `+0x10e0`).
pub const PLAN_MAX_ENTRIES: usize = 16;

/// One IQ10 plan action. `dir`: 0 = straight, 1 = left, 2 = right.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct PlanEntry {
    pub dir: u8,
    pub duration: f64,
}

impl PlanEntry {
    pub const STRAIGHT: Self = Self {
        dir: 0,
        duration: 0.0,
    };
}

impl Default for PlanEntry {
    fn default() -> Self {
        Self::STRAIGHT
    }
}

/// CPU-controller state, corresponding to `TCerv +0xf40..+0x11e8`.
///
/// Kept as a single sub-struct so the gameplay fields of [`Worm`] stay
/// unchanged. All timers are absolute scene times (seconds) like the original;
/// `clock` is the per-worm scene clock used by the compatibility
/// [`crate::sim::ai::update_cpu`] entry point.
#[derive(Debug, Clone, PartialEq)]
pub struct CpuAi {
    /// Per-worm scene time accumulated from `dt` by the simple entry point.
    pub clock: f64,
    /// IQ0 initial timers have been seeded.
    pub initialized: bool,

    // Virtual CPU keys (+0xf40..+0xf45).
    pub left: bool,
    pub right: bool,
    pub fire: bool,
    pub prev_left: bool,
    pub prev_right: bool,
    pub prev_fire: bool,

    // IQ0 timers (+0xf48/+0xf50, +0xf58/+0xf60, +0xf68/+0xf69).
    pub turn_start: f64,
    pub turn_dur: f64,
    pub fire_start: f64,
    pub fire_dur: f64,
    pub turn_phase: bool,
    pub fire_phase: bool,

    // Shared job latch/timer (+0xf6a, +0xf70/+0xf78).
    pub job_latch: bool,
    pub job_timer_start: f64,
    pub job_timer_dur: f64,

    // Per-job latches (+0xf81..+0xf84) and the rocket toggle (+0xfa0).
    pub latch81: bool,
    pub latch82: bool,
    pub latch83: bool,
    pub latch84: bool,
    pub rocket_latch: bool,

    // Repeller pulse sequence (+0xf88, +0xf90/+0xf98).
    pub repeller_count: i32,
    pub repeller_start: f64,
    pub repeller_dur: f64,

    // Atomic bomber (+0xfa1, +0xfa8/+0xfb0).
    pub atomic_cooldown: bool,
    pub atomic_start: f64,
    pub atomic_dur: f64,

    // Erector / teleporter (+0xfb8, +0xfc0/+0xfc8).
    pub erector_cooldown: bool,
    pub erector_start: f64,
    pub erector_dur: f64,

    // IQ10 plan state (+0xfd0, +0xfd8, +0xfe0, +0x10e0..+0x11e8).
    pub plan_state: u8,
    pub busy_start: f64,
    pub best_plan: [PlanEntry; PLAN_MAX_ENTRIES],
    pub best_count: u8,
    pub plan: [PlanEntry; PLAN_MAX_ENTRIES],
    pub plan_count: u8,
    pub plan_cursor: u8,
    pub plan_start: f64,
}

impl Default for CpuAi {
    fn default() -> Self {
        Self {
            clock: 0.0,
            initialized: false,
            left: false,
            right: false,
            fire: false,
            prev_left: false,
            prev_right: false,
            prev_fire: false,
            turn_start: 0.0,
            turn_dur: 0.0,
            fire_start: 0.0,
            fire_dur: 0.0,
            turn_phase: false,
            fire_phase: false,
            job_latch: false,
            job_timer_start: 0.0,
            job_timer_dur: 0.0,
            latch81: false,
            latch82: false,
            latch83: false,
            latch84: false,
            rocket_latch: false,
            repeller_count: 0,
            repeller_start: 0.0,
            repeller_dur: 0.0,
            atomic_cooldown: false,
            atomic_start: 0.0,
            atomic_dur: 0.0,
            erector_cooldown: false,
            erector_start: 0.0,
            erector_dur: 0.0,
            plan_state: 0,
            busy_start: 0.0,
            best_plan: [PlanEntry::STRAIGHT; PLAN_MAX_ENTRIES],
            best_count: 0,
            plan: [PlanEntry::STRAIGHT; PLAN_MAX_ENTRIES],
            plan_count: 0,
            plan_cursor: 0,
            plan_start: 0.0,
        }
    }
}

#[derive(Debug, Clone)]
pub struct Worm {
    pub index: usize,
    pub kind: PlayerKind,
    pub team: u8,
    pub job: Job,
    pub color: [u8; 3],
    pub color_t: u32,

    pub active: bool,
    pub alive: bool,

    pub x: f64,
    pub y: f64,
    pub prev_x: f64,
    pub prev_y: f64,
    /// Anchor/tail position, swapped by the reverser.
    pub anchor_x: f64,
    pub anchor_y: f64,
    pub anchor_angle: f64,
    pub heading: f64,
    pub speed: f64,

    pub mana: f64,
    pub max_mana: f64,

    pub left: bool,
    pub right: bool,
    pub fire: bool,
    pub key_left: u8,
    pub key_right: u8,
    pub key_fire: u8,

    /// Continuous-job speed multiplier (speeder / bonus).
    pub speed_multiplier: f64,
    pub speed_bonus_active: bool,
    pub speed_bonus_factor: f64,
    pub speed_bonus_until: f64,

    pub anti_rocket: bool,
    pub anti_virus: bool,
    pub thick: bool,
    /// Stopper: this worm is paused by another worm.
    pub paused_by: Option<usize>,

    /// Last painted head cell (2x2 brush origin).
    pub cell_x: i32,
    pub cell_y: i32,

    pub job_cooldown: f64,
    pub job_latch: bool,
    pub reverse_armed: bool,
    pub atomic_armed: bool,
    pub infernal_active: bool,
    pub thick_active: bool,
    pub pauser_active: bool,
    pub fire_edge: bool,
    pub left_edge: bool,
    pub right_edge: bool,
    pub fire_prev: bool,
    pub left_prev: bool,
    pub right_prev: bool,

    /// CPU controller state (IQ0 timers, IQ10 plan, job overlay).
    pub ai: CpuAi,

    /// Remaining trail points for visual body segments (newest first).
    pub visual_trail: Vec<(i32, i32)>,
}

impl Worm {
    pub fn from_setup(index: usize, setup: &PlayerSetup, color_t: u32) -> Self {
        Self {
            index,
            kind: setup.kind,
            team: setup.team,
            job: setup.job(),
            color: tcolor_rgb(color_t),
            color_t,
            active: false,
            alive: false,
            x: 0.0,
            y: 0.0,
            prev_x: 0.0,
            prev_y: 0.0,
            anchor_x: 0.0,
            anchor_y: 0.0,
            anchor_angle: 0.0,
            heading: 0.0,
            speed: 50.0,
            mana: MAX_MANA,
            max_mana: MAX_MANA,
            left: false,
            right: false,
            fire: false,
            key_left: setup.key_left,
            key_right: setup.key_right,
            key_fire: setup.key_fire,
            speed_multiplier: 1.0,
            speed_bonus_active: false,
            speed_bonus_factor: 1.0,
            speed_bonus_until: 0.0,
            anti_rocket: false,
            anti_virus: false,
            thick: false,
            paused_by: None,
            cell_x: 0,
            cell_y: 0,
            job_cooldown: 0.0,
            job_latch: false,
            reverse_armed: false,
            atomic_armed: false,
            infernal_active: false,
            thick_active: false,
            pauser_active: false,
            fire_edge: false,
            left_edge: false,
            right_edge: false,
            fire_prev: false,
            left_prev: false,
            right_prev: false,
            ai: CpuAi::default(),
            visual_trail: Vec::with_capacity(65),
        }
    }

    pub fn spawn(&mut self, grid: &mut Grid, x: f64, y: f64, heading: f64) {
        self.active = true;
        self.alive = true;
        self.x = x;
        self.y = y;
        self.prev_x = x;
        self.prev_y = y;
        self.anchor_x = x;
        self.anchor_y = y;
        self.anchor_angle = (heading + 180.0).rem_euclid(360.0);
        self.heading = heading.rem_euclid(360.0);
        self.speed = 50.0;
        self.mana = MAX_MANA;
        self.paused_by = None;
        self.speed_multiplier = 1.0;
        self.speed_bonus_active = false;
        self.ai = CpuAi::default();
        self.cell_x = x.round_ties_even() as i32;
        self.cell_y = y.round_ties_even() as i32;
        self.visual_trail.clear();
        self.paint_brush(grid, x, y);
    }

    #[inline]
    pub fn can_spend(&self, amount: f64) -> bool {
        self.mana >= amount && self.mana >= MANA_FLOOR
    }

    /// The original subtracts the cost, then raises the value back to 1.0 and
    /// refuses to activate if it fell below 1.0. Use `try_spend` for that.
    #[inline]
    pub fn spend(&mut self, amount: f64) {
        self.mana = (self.mana - amount).max(MANA_FLOOR);
    }

    /// Returns true if the action may trigger after paying `amount`.
    pub fn try_spend(&mut self, amount: f64) -> bool {
        self.mana -= amount;
        if self.mana < MANA_FLOOR {
            self.mana = MANA_FLOOR;
            false
        } else {
            true
        }
    }

    #[inline]
    pub fn gain_mana(&mut self, amount: f64) {
        self.mana += amount;
        if self.mana < MANA_FLOOR {
            self.mana = MANA_FLOOR;
        }
    }

    pub fn has_traveller_ghost(&self) -> bool {
        self.job == Job::Traveller && self.fire && self.mana > MANA_FLOOR
    }

    /// Advance the worm by `dt_raw` seconds. Returns `true` if it died.
    pub fn update(&mut self, grid: &mut Grid, dt_raw: f64) -> bool {
        if !self.active || !self.alive {
            return false;
        }
        if self.paused_by.is_some() {
            return false;
        }

        let dt = dt_raw.min(0.1);
        self.prev_x = self.x;
        self.prev_y = self.y;

        // Speed bonus (bonus pickups set the factor and absolute end time).
        let mut speed = self.speed;
        if self.speed_bonus_active {
            speed *= self.speed_bonus_factor;
        }
        speed *= self.speed_multiplier;

        if self.left {
            self.heading -= TURN_RATE_DEG_PER_S * dt;
        }
        if self.right {
            self.heading += TURN_RATE_DEG_PER_S * dt;
        }
        if self.heading < 0.0 {
            self.heading += 360.0;
        }
        if self.heading > 360.0 {
            self.heading -= 360.0;
        }

        let a = self.heading.to_radians();
        self.x = self.prev_x + dt * speed * a.cos();
        self.y = self.prev_y + dt * speed * a.sin();

        // --- bounds (valid cells 1..606 / 1..406) -------------------------
        let rx = self.x.round_ties_even() as i32;
        let ry = self.y.round_ties_even() as i32;
        let out = !(1..=606).contains(&rx) || !(1..=406).contains(&ry);
        if out {
            if self.job == Job::Warper && self.fire && self.mana > MANA_FLOOR {
                // The original intentionally places the worm just outside the
                // border for one frame; it must move back in while fire is held.
                if rx < 2 {
                    self.x = 612.0;
                    self.prev_x = 612.0;
                }
                if rx >= 606 {
                    self.x = 2.0;
                    self.prev_x = 2.0;
                }
                if ry < 2 {
                    self.y = 405.0;
                    self.prev_y = 405.0;
                }
                if ry >= 406 {
                    self.y = 2.0;
                    self.prev_y = 2.0;
                }
                self.cell_x = self.x.round_ties_even() as i32;
                self.cell_y = self.y.round_ties_even() as i32;
                return false;
            }
            self.die();
            return true;
        }

        // --- five head probes ---------------------------------------------
        let ghost = self.has_traveller_ghost();
        let probes = [
            (
                self.x - 1.0 + HEAD_PROBE_DISTANCE * a.cos(),
                self.y - 1.0 + HEAD_PROBE_DISTANCE * a.sin(),
            ),
            (self.x, self.y),
            (self.x - 1.0, self.y),
            (self.x, self.y - 1.0),
            (self.x - 1.0, self.y - 1.0),
        ];
        for (px, py) in probes {
            let cx = (px.round_ties_even() as i32).clamp(0, GRID_W as i32 - 1);
            let cy = (py.round_ties_even() as i32).clamp(0, GRID_H as i32 - 1);
            let cell = grid.get(cx, cy);
            if cell == EMPTY {
                continue;
            }
            // Ignore the 2x2 brush we painted last frame; otherwise a worm
            // standing still would kill itself. Older cells of its own trail
            // are still lethal (turning back into yourself).
            if cell == self.index as u8 && self.in_own_head_brush(cx, cy) {
                continue;
            }
            if ghost {
                continue;
            }
            self.die();
            return true;
        }

        // --- sweep the 2x2 brush from prev to head -------------------------
        self.paint_trail(grid);
        self.prev_x = self.x;
        self.prev_y = self.y;
        false
    }

    #[inline]
    fn in_own_head_brush(&self, cx: i32, cy: i32) -> bool {
        (cx == self.cell_x || cx == self.cell_x - 1) && (cy == self.cell_y || cy == self.cell_y - 1)
    }

    fn paint_trail(&mut self, grid: &mut Grid) {
        let dx = self.x - self.prev_x;
        let dy = self.y - self.prev_y;
        let dist = (dx * dx + dy * dy).sqrt();
        if dist <= 1.0 {
            self.paint_brush(grid, self.x, self.y);
        } else {
            let n = (dist * 2.0).round_ties_even() as i32 + 1;
            for k in 0..n {
                let t = k as f64 / (2.0 * dist);
                let px = self.prev_x + dx * t;
                let py = self.prev_y + dy * t;
                self.paint_brush(grid, px, py);
            }
        }
    }

    fn paint_brush(&mut self, grid: &mut Grid, px: f64, py: f64) {
        let x0 = (px.round_ties_even() as i32).clamp(0, GRID_W as i32 - 1);
        let y0 = (py.round_ties_even() as i32).clamp(0, GRID_H as i32 - 1);
        let x1 = ((px - 1.0).round_ties_even() as i32).clamp(0, GRID_W as i32 - 1);
        let y1 = ((py - 1.0).round_ties_even() as i32).clamp(0, GRID_H as i32 - 1);
        let value = self.index as u8;
        grid.set(x0, y0, value);
        grid.set(x0, y1, value);
        grid.set(x1, y0, value);
        grid.set(x1, y1, value);
        self.cell_x = x0;
        self.cell_y = y0;
    }

    pub fn die(&mut self) {
        self.active = false;
        self.alive = false;
        self.paused_by = None;
    }

    pub fn head_pixel(&self) -> (i32, i32) {
        (self.cell_x, self.cell_y)
    }

    pub fn heading_radians(&self) -> f64 {
        self.heading.to_radians()
    }

    /// Original reverser: swap head and anchor, then continue from the anchor.
    pub fn apply_reverser(&mut self) {
        let head_x = self.x;
        let head_y = self.y;
        let head_angle = self.heading;
        self.x = self.anchor_x;
        self.y = self.anchor_y;
        self.prev_x = self.x;
        self.prev_y = self.y;
        self.anchor_x = head_x;
        self.anchor_y = head_y;
        self.heading = self.anchor_angle;
        self.anchor_angle = head_angle;
        self.cell_x = self.x.round_ties_even() as i32;
        self.cell_y = self.y.round_ties_even() as i32;
    }
}

pub fn player_color(index: usize) -> u32 {
    crate::sim::grid::WORM_COLORS[index.min(12)]
}

#[cfg(test)]
mod tests {
    use super::*;

    fn worm(job: u8) -> Worm {
        let mut setup = PlayerSetup::new(PlayerKind::Human, job, 0, 0, 0, 1);
        setup.job = job;
        Worm::from_setup(0, &setup, 0x00ff00)
    }

    #[test]
    fn starts_with_81_mana() {
        assert_eq!(worm(6).mana, 81.0);
    }

    #[test]
    fn moves_straight_and_paints_2x2_brush() {
        let mut w = worm(6);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        w.update(&mut grid, 0.05);
        assert!(w.x > 102.0);
        assert_eq!(grid.get(100, 100), 0);
        assert_eq!(grid.get(99, 99), 0);
        assert!(w.alive);
    }

    #[test]
    fn dies_on_existing_foreign_trail() {
        let mut w = worm(6);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        grid.set(105, 100, 1);
        w.update(&mut grid, 0.1); // 5 px, dt is clamped to 0.1
        assert!(!w.alive);
    }

    #[test]
    fn traveller_ghosts_through_trail() {
        let mut w = worm(1);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        w.fire = true;
        grid.set(110, 100, 1);
        w.update(&mut grid, 0.2);
        assert!(w.alive);
    }

    #[test]
    fn warper_wraps_at_edge() {
        let mut w = worm(4);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 604.0, 100.0, 0.0);
        w.fire = true;
        w.update(&mut grid, 0.1);
        assert!(w.x == 2.0 || w.x == 612.0);
    }

    #[test]
    fn spend_keeps_mana_at_floor() {
        let mut w = worm(6);
        assert!(w.try_spend(80.0));
        assert_eq!(w.mana, 1.0);
        assert!(!w.try_spend(20.0));
        assert_eq!(w.mana, 1.0);
    }
}
