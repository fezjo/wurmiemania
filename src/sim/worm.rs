//! Worm state and exact raster physics.
//!
//! Reconstructed from `TCerv.posun` and `TCerv.place`:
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
/// Traveller and warper cost per second (jobs 1 and 4, also the IQ10 save).
pub const AUTO_PRESS_MANA_PER_S: f64 = 50.0;
/// Five extra agents created by multiplier (8) / reproducer (13).
pub const BRANCH_COUNT: usize = 5;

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
/// All timers are absolute scene times (seconds), like the original.
#[derive(Debug, Clone, Default, PartialEq)]
pub struct CpuAi {
    // Virtual CPU keys (+0xf40..+0xf42).
    pub left: bool,
    pub right: bool,
    pub fire: bool,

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

    // IQ10 planner: state (+0xfd0), state-3 timestamp (+0xfd8), best buffer
    // (+0xfe0), current plan (+0x10e0), step count (+0x11e0), start (+0x11e8).
    pub plan_state: u8,
    pub busy_start: f64,
    pub best_plan: [PlanEntry; PLAN_MAX_ENTRIES],
    pub plan: [PlanEntry; PLAN_MAX_ENTRIES],
    pub plan_count: u8,
    pub plan_start: f64,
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
    /// Speed bonus: factor applies while active; expires 5 s after `speed_bonus_start`.
    pub speed_bonus_active: bool,
    pub speed_bonus_factor: f64,
    pub speed_bonus_start: f64,

    pub anti_rocket: bool,
    pub anti_virus: bool,
    /// Stopper: this worm is paused by another worm.
    pub paused_by: Option<usize>,

    /// Multiplier/reproducer branch agents (`+0x200` in the original).
    /// Each active branch is an independent trail-drawing head.
    pub branch_active: [bool; BRANCH_COUNT],
    pub branch_x: [f64; BRANCH_COUNT],
    pub branch_y: [f64; BRANCH_COUNT],
    pub branch_prev_x: [f64; BRANCH_COUNT],
    pub branch_prev_y: [f64; BRANCH_COUNT],
    pub branch_angle: [f64; BRANCH_COUNT],
    /// `+0x2d0`: the fifth (anchor) branch has already been created once.
    pub branch_used: bool,

    /// Last painted head cell (2x2 brush origin).
    pub cell_x: i32,
    pub cell_y: i32,

    /// `+0xf80`: set on the frame an atomic bomb arms, cleared on the next.
    pub atomic_alarm: bool,
    /// Infernal flames shown (`[+0x120c].+0x78 == 0`).
    pub infernal_active: bool,
    /// Infernal flame angles A and B in degrees (`+0x1230`, `+0x1238`).
    pub flame_angles: [f64; 2],
    /// Heading at the previous infernal update, to carry the flames along
    /// with the worm's own turning.
    pub flame_heading: f64,
    /// Thicker radius (`+0x1248`) and grow state (`+0x1240 == 1`).
    pub thick_radius: f64,
    pub thick_growing: bool,
    /// Offset subtracted from `(x, y)` to get the look-ahead probe origin
    /// (1.0 is the original, 0.5 the centre of the head). Set by the game.
    pub probe_origin: f64,
    /// Number of axes wrapped by the warper on the current frame (0..=2).
    /// The caller plays one `teleport.mp3` per wrapped axis
    /// (`TCerv.posun`).
    pub warp_events: u8,
    /// Death-routine calls this frame (0..=5). Every lethal probe calls it
    /// again and each call plays `death.mp3`.
    pub death_events: u8,
    pub fire_edge: bool,
    pub fire_prev: bool,

    /// CPU controller state (IQ0 timers, IQ10 plan, job overlay).
    pub ai: CpuAi,

    /// Remaining trail points for visual body segments (newest first).
    pub visual_trail: Vec<(i32, i32)>,
}

impl Worm {
    /// Personality and difficulty when this is a [`PlayerKind::Cpu`] worm.
    pub fn cpu_style(&self) -> crate::sim::settings::CpuStyle {
        crate::sim::settings::CpuStyle::from_codes(self.key_left, self.key_right)
    }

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
            speed_bonus_start: 0.0,
            anti_rocket: false,
            anti_virus: false,
            paused_by: None,
            branch_active: [false; BRANCH_COUNT],
            branch_x: [0.0; BRANCH_COUNT],
            branch_y: [0.0; BRANCH_COUNT],
            branch_prev_x: [0.0; BRANCH_COUNT],
            branch_prev_y: [0.0; BRANCH_COUNT],
            branch_angle: [0.0; BRANCH_COUNT],
            branch_used: false,
            cell_x: 0,
            cell_y: 0,
            atomic_alarm: false,
            infernal_active: false,
            flame_angles: [0.0; 2],
            flame_heading: 0.0,
            thick_radius: 1.0,
            thick_growing: false,
            probe_origin: 1.0,
            warp_events: 0,
            death_events: 0,
            fire_edge: false,
            fire_prev: false,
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
        self.warp_events = 0;
        self.branch_active = [false; BRANCH_COUNT];
        self.branch_used = false;
        self.infernal_active = false;
        // The original resets the radius to 0 and the countdown frames shrink
        // it to the 1.0 floor before play starts.
        self.thick_radius = 1.0;
        self.thick_growing = false;
        self.ai = CpuAi::default();
        self.visual_trail.clear();
        // Non-original: the first update sweep would stamp this cell anyway.
        (self.cell_x, self.cell_y) = stamp(grid, x, y, self.index as u8);
    }

    /// Per-second cost of a continuous job: subtract, then floor at 1.0
    /// (`TCerv.posun, Unit1.pas 1598-1601`). The x87 multiply keeps the product in extended
    /// precision, so a fused multiply-add is the closest f64 equivalent.
    pub fn drain(&mut self, per_second: f64, dt: f64) {
        self.mana = (-per_second).mul_add(dt, self.mana).max(MANA_FLOOR);
    }

    /// IQ10 save (`AI_shoot`): a CPU traveller or warper that is about to
    /// die presses fire itself and pays one frame of its cost.
    fn auto_press(&mut self, job: Job, dt: f64) {
        if self.kind == PlayerKind::CpuIq10 && self.job == job && !self.fire {
            self.fire = true;
            self.drain(AUTO_PRESS_MANA_PER_S, dt);
        }
    }

    /// Flat cost of a one-shot job: subtract first, then act only if the
    /// result is still at least 1.0 (`TCerv.posun, Unit1.pas 1635-1654`).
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

    pub fn any_branch_active(&self) -> bool {
        self.branch_active.iter().any(|&active| active)
    }

    /// Create the multiplier/reproducer agents from `(x, y, angle)` seeds.
    ///
    /// The original stores the seeds verbatim: no clamping and no angle
    /// reflection. Branch 4 (the anchor) is created only on the first
    /// activation of the round (`+0x2d0`); later activations create four.
    pub fn spawn_branches(&mut self, seeds: [(f64, f64, f64); BRANCH_COUNT]) {
        let count = if self.branch_used { 4 } else { BRANCH_COUNT };
        for (i, (x, y, angle)) in seeds.into_iter().enumerate().take(count) {
            self.branch_active[i] = true;
            self.branch_x[i] = x;
            self.branch_y[i] = y;
            self.branch_prev_x[i] = x;
            self.branch_prev_y[i] = y;
            self.branch_angle[i] = angle.rem_euclid(360.0);
        }
        self.branch_used = true;
    }

    /// Kill the worm, or promote its first active branch into the head.
    ///
    /// Returns `true` when the worm actually died; `false` when a branch took
    /// over (`TCerv.die`).
    pub fn kill_or_promote(&mut self) -> bool {
        if matches!(self.job, Job::Multiplier | Job::Reproducer) {
            if let Some(i) = self.branch_active.iter().position(|&active| active) {
                self.x = self.branch_x[i];
                self.y = self.branch_y[i];
                self.prev_x = self.x;
                self.prev_y = self.y;
                self.heading = self.branch_angle[i];
                self.cell_x = self.x.round_ties_even() as i32;
                self.cell_y = self.y.round_ties_even() as i32;
                self.branch_active[i] = false;
                return false;
            }
        }
        self.die();
        true
    }

    /// Deactivate every branch that a projectile/effect touched. Returns
    /// `true` when at least one branch was cut.
    ///
    /// The original loops all five branch entries (`TCerv.posun` for
    /// infernal, `processShots` for rockets/atomic) and calls
    /// `TCerv.die_multi` for each one inside the radius; it does not stop after
    /// the first hit.
    pub fn cut_branch_near(&mut self, x: f64, y: f64, radius: f64) -> bool {
        let r2 = radius * radius;
        let mut cut = false;
        for i in 0..BRANCH_COUNT {
            if !self.branch_active[i] {
                continue;
            }
            let dx = self.branch_x[i] - x;
            let dy = self.branch_y[i] - y;
            if dx * dx + dy * dy < r2 {
                self.branch_active[i] = false;
                cut = true;
            }
        }
        cut
    }

    /// Advance the worm by `dt` seconds (already passed through [`physics_dt`]).
    /// Returns `true` if it is dead afterwards.
    pub fn update(&mut self, grid: &mut Grid, dt: f64) -> bool {
        if !self.active || !self.alive {
            return false;
        }

        self.warp_events = 0;
        self.death_events = 0;

        // The bonus factor still applies on the frame it expires.
        let mut speed = self.speed;
        if self.speed_bonus_active {
            speed *= self.speed_bonus_factor;
        }
        speed *= self.speed_multiplier;

        // Stopper/pauser: zero speed and turn flags, but bounds, probes and
        // the trail paint still run (`TCerv.posun`).
        let paused = self.paused_by.is_some();
        let (left, right) = if paused {
            speed = 0.0;
            (false, false)
        } else {
            (self.left, self.right)
        };

        // Movement starts from the previous head, which is the same point
        // unless a job or a promotion moved the worm.
        self.heading = turned(self.heading, left, right, dt);
        let a = self.heading.to_radians();
        let step = dt * speed;
        self.x = step.mul_add(a.cos(), self.prev_x);
        self.y = step.mul_add(a.sin(), self.prev_y);

        for i in 0..BRANCH_COUNT {
            if !self.branch_active[i] {
                continue;
            }
            self.branch_angle[i] = turned(self.branch_angle[i], left, right, dt);
            let ba = self.branch_angle[i].to_radians();
            self.branch_x[i] = step.mul_add(ba.cos(), self.branch_x[i]);
            self.branch_y[i] = step.mul_add(ba.sin(), self.branch_y[i]);
        }

        let rx = self.x.round_ties_even() as i32;
        let ry = self.y.round_ties_even() as i32;
        let out = !in_bounds(rx, ry);
        if out {
            self.auto_press(Job::Warper, dt);
        }
        let warping = self.warping();
        // An out-of-bounds head skips the probes and the paint.
        let mut skip_head = false;
        if out && !warping {
            self.hit();
            skip_head = true;
        }

        // While the warper holds fire with mana, the wrap checks run every
        // frame, even in bounds (`TCerv.posun`). Destinations lie just
        // inside the opposite edge.
        if warping {
            let mut wraps = 0u8;
            if rx < 2 {
                self.x = 605.0;
                self.prev_x = 605.0;
                wraps += 1;
            } else if rx >= 606 {
                self.x = 2.0;
                self.prev_x = 2.0;
                wraps += 1;
            }
            if ry < 2 {
                self.y = 405.0;
                self.prev_y = 405.0;
                wraps += 1;
            } else if ry >= 406 {
                self.y = 2.0;
                self.prev_y = 2.0;
                wraps += 1;
            }
            if wraps > 0 {
                self.warp_events = wraps;
                self.cell_x = self.x.round_ties_even() as i32;
                self.cell_y = self.y.round_ties_even() as i32;
            }
        }

        // The original has no early exit between probes: every lethal probe
        // calls the death routine again, and later probes read the head as
        // moved by an earlier promotion.
        if !skip_head {
            for probe in 0..5 {
                let (px, py) = probe_point(
                    self.x,
                    self.y,
                    self.heading.to_radians(),
                    self.probe_origin,
                    probe,
                );
                if !probe_lethal(grid, self.index as u8, probe, px, py) {
                    continue;
                }
                self.auto_press(Job::Traveller, dt);
                if !self.has_traveller_ghost() {
                    self.hit();
                    // B2: one death or promotion per frame (the original calls
                    // the death routine once per lethal probe).
                    break;
                }
            }
        }

        if self.alive && !skip_head {
            (self.cell_x, self.cell_y) = sweep(
                grid,
                (self.prev_x, self.prev_y),
                (self.x, self.y),
                self.index as u8,
            );
            self.prev_x = self.x;
            self.prev_y = self.y;
        }

        self.update_branches(grid);
        !self.alive
    }

    fn warping(&self) -> bool {
        self.job == Job::Warper && self.fire && self.mana > MANA_FLOOR
    }

    /// One call of the death routine `TCerv.die` from the update.
    fn hit(&mut self) {
        if self.kill_or_promote() {
            self.death_events += 1;
        }
    }

    /// Bounds test, five collision probes and the trail sweep for every
    /// active branch. A branch cut by a probe still paints this frame.
    fn update_branches(&mut self, grid: &mut Grid) {
        let ghost = self.has_traveller_ghost();
        let warping = self.warping();
        let own = self.index as u8;
        for i in 0..BRANCH_COUNT {
            if !self.branch_active[i] {
                continue;
            }
            let (bx, by) = (self.branch_x[i], self.branch_y[i]);
            // An out-of-bounds branch dies silently without painting; the
            // warper keeps it alive but does not wrap it.
            let out = !in_bounds(bx.round_ties_even() as i32, by.round_ties_even() as i32);
            if out && !warping {
                self.branch_active[i] = false;
                continue;
            }

            let ba = self.branch_angle[i].to_radians();
            let cut = (0..5).any(|probe| {
                let (px, py) = probe_point(bx, by, ba, self.probe_origin, probe);
                probe_lethal(grid, own, probe, px, py)
            });
            if cut && !ghost {
                self.branch_active[i] = false;
            }

            sweep(
                grid,
                (self.branch_prev_x[i], self.branch_prev_y[i]),
                (bx, by),
                own,
            );
            self.branch_prev_x[i] = bx;
            self.branch_prev_y[i] = by;
        }
    }

    pub fn die(&mut self) {
        self.active = false;
        self.alive = false;
        self.paused_by = None;
        self.branch_active = [false; BRANCH_COUNT];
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

/// A frame delta over 0.1 s is capped at 0.1 s before moving worms
/// (`TCerv.posun`, B1: the original used 0.01 s); effects keep the raw delta.
pub fn physics_dt(dt: f64) -> f64 {
    dt.min(0.1)
}

/// Valid head/branch cells (rounded): x 1..=606, y 1..=406.
fn in_bounds(rx: i32, ry: i32) -> bool {
    (1..=606).contains(&rx) && (1..=406).contains(&ry)
}

/// Turn by `TURN_RATE * dt`, wrapping once by 360 (`TCerv.posun`).
/// Each step is a double store; `mul_add` stands in for the exact x87 product.
fn turned(mut angle: f64, left: bool, right: bool, dt: f64) -> f64 {
    if left {
        angle = (-TURN_RATE_DEG_PER_S).mul_add(dt, angle);
    }
    if right {
        angle = TURN_RATE_DEG_PER_S.mul_add(dt, angle);
    }
    if angle < 0.0 {
        angle += 360.0;
    }
    if angle > 360.0 {
        angle -= 360.0;
    }
    angle
}

/// The five collision sample points: the 3 px look-ahead, then the four
/// brush cells. The `origin` offset (1 in the original) is applied before
/// rounding.
fn probe_point(x: f64, y: f64, angle: f64, origin: f64, probe: usize) -> (f64, f64) {
    match probe {
        0 => (
            x - origin + HEAD_PROBE_DISTANCE * angle.cos(),
            y - origin + HEAD_PROBE_DISTANCE * angle.sin(),
        ),
        1 => (x, y),
        2 => (x - 1.0, y),
        3 => (x, y - 1.0),
        _ => (x - 1.0, y - 1.0),
    }
}

/// Only the look-ahead reacts to the worm's own colour; the brush cells kill
/// on any other occupied cell (other trails and xonix walls).
fn probe_lethal(grid: &Grid, own: u8, probe: usize, px: f64, py: f64) -> bool {
    let cx = (px.round_ties_even() as i32).clamp(0, GRID_W as i32 - 1);
    let cy = (py.round_ties_even() as i32).clamp(0, GRID_H as i32 - 1);
    let cell = grid.get(cx, cy);
    if probe == 0 {
        cell == own
    } else {
        cell != EMPTY && cell != own
    }
}

/// Stamp the 2x2 brush along `from -> to` at 0.5 px steps (a single stamp at
/// `to` when closer than 1 px). Returns the last stamp's primary cell.
fn sweep(grid: &mut Grid, from: (f64, f64), to: (f64, f64), value: u8) -> (i32, i32) {
    let (dx, dy) = (to.0 - from.0, to.1 - from.1);
    let dist = (dx * dx + dy * dy).sqrt();
    if dist <= 1.0 {
        return stamp(grid, to.0, to.1, value);
    }
    let n = (dist * 2.0).round_ties_even() as i32 + 1;
    let mut cell = (0, 0);
    for k in 0..n {
        let t = k as f64 / (2.0 * dist);
        cell = stamp(grid, from.0 + dx * t, from.1 + dy * t, value);
    }
    cell
}

/// Stamp the 2x2 brush at `(px, py)`; returns the primary cell.
fn stamp(grid: &mut Grid, px: f64, py: f64, value: u8) -> (i32, i32) {
    let clamp_x = |v: f64| (v.round_ties_even() as i32).clamp(0, GRID_W as i32 - 1);
    let clamp_y = |v: f64| (v.round_ties_even() as i32).clamp(0, GRID_H as i32 - 1);
    let (x0, y0) = (clamp_x(px), clamp_y(py));
    let (x1, y1) = (clamp_x(px - 1.0), clamp_y(py - 1.0));
    for (x, y) in [(x0, y0), (x0, y1), (x1, y0), (x1, y1)] {
        grid.set(x, y, value);
    }
    (x0, y0)
}

pub fn player_color(index: usize) -> u32 {
    crate::sim::grid::WORM_COLORS[index.min(crate::sim::MAX_PLAYERS - 1)]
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
        w.update(&mut grid, 0.1);
        assert!(w.alive);
    }

    #[test]
    fn long_frames_move_the_worm_by_one_hundredth_of_a_second() {
        assert_eq!(physics_dt(0.1), 0.1);
        assert_eq!(physics_dt(0.11), 0.1);
        assert_eq!(physics_dt(0.5), 0.1);
    }

    #[test]
    fn a_wall_hit_calls_the_death_routine_once() {
        let mut w = worm(6);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        for y in 98..=102 {
            grid.set(104, y, 1);
            grid.set(105, y, 1);
        }
        assert!(w.update(&mut grid, 0.1));
        // Probes 2-5 all see the foreign wall, but the worm dies once (B2).
        assert_eq!(w.death_events, 1);
        // The dead worm leaves no trail segment.
        assert_eq!(grid.get(103, 100), EMPTY);
    }

    #[test]
    fn out_of_bounds_death_is_a_single_call() {
        let mut w = worm(6);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 604.0, 100.0, 0.0);
        assert!(w.update(&mut grid, 0.1));
        assert_eq!(w.death_events, 1);
    }

    #[test]
    fn a_lethal_probe_promotes_one_branch_per_frame() {
        let mut w = worm(8);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        w.spawn_branches([
            (300.0, 300.0, 0.0),
            (200.0, 300.0, 0.0),
            (0.0, 0.0, 0.0),
            (0.0, 0.0, 0.0),
            (0.0, 0.0, 0.0),
        ]);
        w.branch_active[2..].fill(false);
        // The head dies on probe 1 and branch 0 takes over at (305, 300). The
        // next probe would be lethal there, but there is one promotion per
        // frame (B2): branch 1 waits for the next frame.
        grid.set(105, 100, 1);
        grid.set(304, 300, 1);
        assert!(!w.update(&mut grid, 0.1));
        assert_eq!(w.death_events, 0);
        assert!(!w.branch_active[0] && w.branch_active[1]);
        assert_eq!((w.x, w.y), (305.0, 300.0));
        // The promoted head is stamped even though it was just promoted.
        assert_eq!(grid.get(305, 300), 0);
        assert_eq!(w.prev_x, 305.0);
    }

    #[test]
    fn branches_integrate_from_their_current_position() {
        let mut w = worm(8);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        w.spawn_branches([(300.0, 300.0, 90.0); BRANCH_COUNT]);
        w.branch_active[1..].fill(false);
        w.branch_x[0] = 310.0;
        w.update(&mut grid, 0.1);
        assert_eq!(w.branch_x[0].round(), 310.0);
        assert!((w.branch_y[0] - 305.0).abs() < 1e-9);
    }

    #[test]
    fn turning_wraps_once_and_applies_left_before_right() {
        assert_eq!(turned(10.0, true, false, 0.05), 350.0);
        assert_eq!(turned(350.0, false, true, 0.05), 10.0);
        assert_eq!(turned(90.0, true, true, 0.05), 90.0);
    }

    fn cpu_worm(job: u8, kind: PlayerKind) -> Worm {
        Worm::from_setup(0, &PlayerSetup::new(kind, job, 0, 0, 0, 1), 0x00ff00)
    }

    #[test]
    fn iq10_traveller_presses_fire_itself_instead_of_dying() {
        let mut w = cpu_worm(1, PlayerKind::CpuIq10);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        grid.set(105, 100, 1);
        w.update(&mut grid, 0.1);
        assert!(w.alive && w.fire);
        assert!((w.mana - (MAX_MANA - 5.0)).abs() < 1e-9);
    }

    #[test]
    fn other_cpus_and_humans_do_not_auto_press() {
        for (job, kind) in [
            (1, PlayerKind::CpuIq0),
            (1, PlayerKind::Human),
            (2, PlayerKind::CpuIq10),
        ] {
            let mut w = cpu_worm(job, kind);
            let mut grid = Grid::new();
            w.spawn(&mut grid, 100.0, 100.0, 0.0);
            grid.set(105, 100, 1);
            w.update(&mut grid, 0.1);
            assert!(!w.alive && !w.fire);
        }
    }

    #[test]
    fn iq10_warper_presses_fire_to_wrap_at_the_edge() {
        let mut w = cpu_worm(4, PlayerKind::CpuIq10);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 604.0, 100.0, 0.0);
        w.update(&mut grid, 0.1);
        assert!(w.alive && w.fire);
        assert_eq!(w.x, 2.0);
        assert!((w.mana - (MAX_MANA - 5.0)).abs() < 1e-9);
    }

    #[test]
    fn auto_press_at_the_mana_floor_still_dies() {
        let mut w = cpu_worm(1, PlayerKind::CpuIq10);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        w.mana = MANA_FLOOR;
        grid.set(105, 100, 1);
        w.update(&mut grid, 0.1);
        assert!(!w.alive);
    }

    #[test]
    fn warper_wraps_at_edge() {
        let mut w = worm(4);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 604.0, 100.0, 0.0);
        w.fire = true;
        w.update(&mut grid, 0.1);
        // 604 + 5 = 609 -> `round(x) >= 606` -> x = 2.0.
        assert_eq!(w.x, 2.0);
        assert_eq!(w.prev_x, 2.0);
        assert_eq!(w.warp_events, 1);
        assert!(w.alive);
    }

    #[test]
    fn warper_wraps_left_edge_into_bounds_and_keeps_moving() {
        let mut w = worm(4);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 1.2, 100.0, 180.0);
        w.fire = true;
        w.update(&mut grid, 0.01);
        // 1.2 - 0.5 = 0.7 -> `round(x) < 2` -> x = 605, still heading left.
        assert_eq!(w.x, 605.0);
        assert_eq!(w.prev_x, 605.0);
        assert_eq!(w.warp_events, 1);
        assert!(w.alive);

        // The next frame must move inward from 605, not wrap again.
        w.update(&mut grid, 0.01);
        assert!(w.x < 605.0, "warper did not re-enter the field: {}", w.x);
        assert_eq!(w.warp_events, 0);
        assert!(w.alive);
    }

    #[test]
    fn warper_wraps_both_axes_and_plays_one_event_per_axis() {
        let mut w = worm(4);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 606.0, 406.0, 0.0);
        w.fire = true;
        w.update(&mut grid, 0.01);
        assert_eq!(w.x, 2.0);
        assert_eq!(w.y, 2.0);
        assert_eq!(w.warp_events, 2);
        assert!(w.alive);
    }

    #[test]
    fn warper_without_fire_still_dies_at_the_edge() {
        let mut w = worm(4);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 606.0, 100.0, 0.0);
        w.fire = false;
        w.update(&mut grid, 0.1);
        assert!(!w.alive);
        assert_eq!(w.warp_events, 0);
    }

    #[test]
    fn warper_lets_out_of_bounds_branches_survive_but_does_not_wrap_them() {
        let mut w = worm(4);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 300.0, 200.0, 0.0);
        w.fire = true;
        w.branch_active[0] = true;
        w.branch_x[0] = 606.0;
        w.branch_y[0] = 200.0;
        w.branch_prev_x[0] = 606.0;
        w.branch_prev_y[0] = 200.0;
        w.branch_angle[0] = 0.0;
        w.update(&mut grid, 0.1);
        assert!(w.branch_active[0], "warper branch was deactivated");
        // The branch keeps its out-of-bounds position; it is not wrapped.
        assert!(w.branch_x[0] > 606.0, "branch was wrapped");
    }

    #[test]
    fn branches_move_and_paint_their_own_trail() {
        let mut w = worm(8);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        let start = w.x;
        w.spawn_branches([
            (80.0, 200.0, 0.0),
            (80.0, 220.0, 90.0),
            (80.0, 240.0, 180.0),
            (80.0, 260.0, 270.0),
            (w.anchor_x, w.anchor_y, w.anchor_angle),
        ]);
        assert!(w.any_branch_active());
        w.update(&mut grid, 0.05);
        assert!(w.x > start);
        assert!(w.branch_x[0] > 80.0);
        assert!(w.branch_y[1] > 220.0);
        assert!(w.alive);
        // The branch trail is painted with the worm's index. The 2x2 brush is
        // anchored around the branch position, so accept any of its four cells.
        let bx = w.branch_x[0].round_ties_even() as i32;
        let by = w.branch_y[0].round_ties_even() as i32;
        let painted = [(bx, by), (bx - 1, by), (bx, by - 1), (bx - 1, by - 1)]
            .iter()
            .any(|&(x, y)| grid.get(x, y) == 0);
        assert!(painted);
    }

    #[test]
    fn branches_keep_exact_spawn_positions_and_out_of_bounds_die() {
        let mut w = worm(13);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 16.0, 17.0, 0.0);
        w.spawn_branches([
            (16.0, -8.0, 270.0),
            (16.0, 42.0, 90.0),
            (16.0, 67.0, 90.0),
            (16.0, 92.0, 90.0),
            (w.anchor_x, w.anchor_y, w.anchor_angle),
        ]);
        // No clamping: the stored seed is exactly -8.
        assert_eq!(w.branch_y[0], -8.0);
        w.update(&mut grid, 0.05);
        // Out-of-bounds branches are deactivated; no reflection workaround.
        assert!(!w.branch_active[0], "out-of-bounds branch survived");
    }

    #[test]
    fn anchor_branch_is_created_only_once_per_round() {
        let mut w = worm(8);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        let seeds = [
            (90.0, 100.0, 60.0),
            (90.0, 100.0, 300.0),
            (90.0, 100.0, 120.0),
            (90.0, 100.0, 240.0),
            (w.anchor_x, w.anchor_y, w.anchor_angle),
        ];
        w.spawn_branches(seeds);
        assert!(w.branch_active[4]);
        w.branch_active = [false; BRANCH_COUNT];
        w.spawn_branches(seeds);
        assert!(w.branch_active[0]);
        assert!(!w.branch_active[4], "anchor branch was recreated");
    }

    #[test]
    fn head_death_promotes_the_first_active_branch() {
        let mut w = worm(13);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        w.spawn_branches([
            (300.0, 300.0, 45.0),
            (310.0, 310.0, 90.0),
            (320.0, 320.0, 135.0),
            (330.0, 330.0, 180.0),
            (340.0, 340.0, 225.0),
        ]);
        assert!(!w.kill_or_promote());
        assert!(w.alive);
        assert_eq!(w.x, 300.0);
        assert_eq!(w.y, 300.0);
        assert_eq!(w.heading, 45.0);
        assert!(!w.branch_active[0]);
        assert!(w.branch_active[1]);
    }

    #[test]
    fn cut_branch_near_removes_every_branch_in_radius() {
        // `TCerv.posun` / `processShots`: every branch point in
        // the radius is deactivated, not only the first one.
        let mut w = worm(13);
        let mut grid = Grid::new();
        w.spawn(&mut grid, 100.0, 100.0, 0.0);
        w.spawn_branches([
            (200.0, 200.0, 0.0),
            (202.0, 200.0, 0.0),
            (204.0, 200.0, 0.0),
            (500.0, 300.0, 0.0),
            (w.anchor_x, w.anchor_y, w.anchor_angle),
        ]);
        assert!(w.cut_branch_near(201.0, 201.0, 6.0));
        assert!(!w.branch_active[0]);
        assert!(!w.branch_active[1]);
        assert!(!w.branch_active[2]);
        assert!(w.branch_active[3], "far branch must survive");
    }

    #[test]
    fn spend_keeps_mana_at_floor() {
        let mut w = worm(6);
        assert!(w.try_spend(80.0));
        assert_eq!(w.mana, 1.0);
        assert!(!w.try_spend(20.0));
        assert_eq!(w.mana, 1.0);
    }

    #[test]
    fn symmetric_probe_reaches_equally_far_east_and_west() {
        // Head block cells are round(x-1)..round(x). Mean distance from the
        // block's edge to the look-ahead cell, over sub-pixel head positions.
        let reach = |origin: f64, heading: f64| {
            let a = heading.to_radians();
            let n = 100;
            let total: f64 = (0..n)
                .map(|i| {
                    let x = 100.0 + i as f64 / n as f64;
                    let (px, _) = probe_point(x, 100.0, a, origin, 0);
                    let cell = px.round_ties_even();
                    if heading == 0.0 {
                        cell - x.round_ties_even()
                    } else {
                        (x - 1.0).round_ties_even() - cell
                    }
                })
                .sum();
            total / n as f64
        };
        // Original: 2 px east, 3 px west.
        assert!((reach(1.0, 0.0) - 2.0).abs() < 0.1);
        assert!((reach(1.0, 180.0) - 3.0).abs() < 0.1);
        // Symmetric: 2.5 px either way.
        assert!((reach(0.5, 0.0) - reach(0.5, 180.0)).abs() < 0.1);
        assert!((reach(0.5, 0.0) - 2.5).abs() < 0.1);
    }
}
