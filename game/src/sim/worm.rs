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
    /// Thicker radius (`+0x1248`) and grow state (`+0x1240 == 1`).
    pub thick_radius: f64,
    pub thick_growing: bool,
    /// Number of axes wrapped by the warper on the current frame (0..=2).
    /// The caller plays one `teleport.mp3` per wrapped axis
    /// (`00897ea8:2554,2566,2578,2590`).
    pub warp_events: u8,
    pub fire_edge: bool,
    pub fire_prev: bool,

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
            thick_radius: 1.0,
            thick_growing: false,
            warp_events: 0,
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
        self.cell_x = x.round_ties_even() as i32;
        self.cell_y = y.round_ties_even() as i32;
        self.visual_trail.clear();
        self.paint_brush(grid, x, y);
    }

    /// Per-second cost of a continuous job: subtract, then floor at 1.0
    /// (`00897ea8:342-348`). The x87 multiply keeps the product in extended
    /// precision, so a fused multiply-add is the closest f64 equivalent.
    pub fn drain(&mut self, per_second: f64, dt: f64) {
        self.mana = (-per_second).mul_add(dt, self.mana).max(MANA_FLOOR);
    }

    /// IQ10 save (`FUN_00897c84`): a CPU traveller or warper that is about to
    /// die presses fire itself and pays one frame of its cost.
    fn auto_press(&mut self, job: Job, dt: f64) {
        if self.kind == PlayerKind::CpuIq10 && self.job == job && !self.fire {
            self.fire = true;
            self.drain(AUTO_PRESS_MANA_PER_S, dt);
        }
    }

    /// Flat cost of a one-shot job: subtract first, then act only if the
    /// result is still at least 1.0 (`00897ea8:411-415`).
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
    /// over (`FUN_0089e114`).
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
    /// The original loops all five branch entries (`00897ea8:2038-2105` for
    /// infernal, `008b42cc:1046-1079` for rockets/atomic) and calls
    /// `FUN_0089e340` for each one inside the radius; it does not stop after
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

    /// Advance the worm by `dt_raw` seconds. Returns `true` if it died.
    pub fn update(&mut self, grid: &mut Grid, dt_raw: f64) -> bool {
        if !self.active || !self.alive {
            return false;
        }

        let dt = dt_raw.min(0.1);
        self.warp_events = 0;
        self.prev_x = self.x;
        self.prev_y = self.y;

        // Speed bonus factor (set by pickups; expired in `BonusSystem::update`).
        let mut speed = self.speed;
        if self.speed_bonus_active {
            speed *= self.speed_bonus_factor;
        }
        speed *= self.speed_multiplier;

        // Stopper/pauser: `00897ea8:2319-2332` zeroes speed and both turn
        // flags but still runs bounds, probes and the trail paint.
        let paused = self.paused_by.is_some();
        let (left, right) = if paused {
            (false, false)
        } else {
            (self.left, self.right)
        };
        if paused {
            speed = 0.0;
        }

        if left {
            self.heading -= TURN_RATE_DEG_PER_S * dt;
        }
        if right {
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

        // --- branch movement (`+0x208/+0x230`, §7.2) ----------------------
        for i in 0..BRANCH_COUNT {
            if !self.branch_active[i] {
                continue;
            }
            if left {
                self.branch_angle[i] -= TURN_RATE_DEG_PER_S * dt;
            }
            if right {
                self.branch_angle[i] += TURN_RATE_DEG_PER_S * dt;
            }
            if self.branch_angle[i] < 0.0 {
                self.branch_angle[i] += 360.0;
            }
            if self.branch_angle[i] > 360.0 {
                self.branch_angle[i] -= 360.0;
            }
            let ba = self.branch_angle[i].to_radians();
            self.branch_x[i] = self.branch_prev_x[i] + dt * speed * ba.cos();
            self.branch_y[i] = self.branch_prev_y[i] + dt * speed * ba.sin();
        }

        // --- bounds (valid cells 1..606 / 1..406) -------------------------
        let rx = self.x.round_ties_even() as i32;
        let ry = self.y.round_ties_even() as i32;
        let out = !(1..=606).contains(&rx) || !(1..=406).contains(&ry);
        if out {
            self.auto_press(Job::Warper, dt);
        }
        let warping = self.job == Job::Warper && self.fire && self.mana > MANA_FLOOR;
        let mut skip_head = false;
        if out && !warping {
            // A multiplier/reproducer branch may take over the head.
            let died = self.kill_or_promote();
            if died {
                self.update_branches(grid);
                return true;
            }
            skip_head = true;
        }

        // `00897ea8:2549-2594`: while the warper holds fire with mana, the
        // edge wrap checks run **every** frame, even while still in bounds.
        // The destinations are inside the opposite edge (605/405), never
        // outside the map: x<2 -> 605, x>=606 -> 2, y<2 -> 405, y>=406 -> 2.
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

        // --- five head probes ---------------------------------------------
        if !skip_head {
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
            for (probe_index, (px, py)) in probes.into_iter().enumerate() {
                let cx = (px.round_ties_even() as i32).clamp(0, GRID_W as i32 - 1);
                let cy = (py.round_ties_even() as i32).clamp(0, GRID_H as i32 - 1);
                let cell = grid.get(cx, cy);
                // Probe 1 is the only self-trail check. Probes 2-5 ignore the
                // worm's own colour but die on every other occupied cell.
                let lethal = if probe_index == 0 {
                    cell == self.index as u8
                } else {
                    cell != EMPTY && cell != self.index as u8
                };
                if !lethal {
                    continue;
                }
                self.auto_press(Job::Traveller, dt);
                if self.has_traveller_ghost() {
                    continue;
                }
                let died = self.kill_or_promote();
                if died {
                    self.update_branches(grid);
                    return true;
                }
                skip_head = true;
                break;
            }
        }

        // --- sweep the 2x2 brush from prev to head -------------------------
        if !skip_head {
            self.paint_trail(grid);
            self.prev_x = self.x;
            self.prev_y = self.y;
        }

        self.update_branches(grid);
        false
    }

    /// Bounds test, five collision probes and the 2x2 trail sweep for every
    /// active branch (`+0x200`, §7.6). The trail is painted even when a probe
    /// just deactivated the branch, exactly as the original does.
    fn update_branches(&mut self, grid: &mut Grid) {
        let ghost = self.has_traveller_ghost();
        for i in 0..BRANCH_COUNT {
            if !self.branch_active[i] {
                continue;
            }
            let bx = self.branch_x[i];
            let by = self.branch_y[i];
            let rx = bx.round_ties_even() as i32;
            let ry = by.round_ties_even() as i32;
            let out = !(1..=606).contains(&rx) || !(1..=406).contains(&ry);
            // `00897ea8:3258-3301`: an out-of-bounds branch is deactivated
            // unless the warper is active. The warper does not wrap branches;
            // the branch simply survives and its probe cells are clamped.
            let warping = self.job == Job::Warper && self.fire && self.mana > MANA_FLOOR;
            if out && !warping {
                // Out-of-bounds branches are deactivated and skip their paint.
                self.branch_active[i] = false;
                continue;
            }

            if self.branch_active[i] {
                let ba = self.branch_angle[i].to_radians();
                let probes = [
                    (
                        bx - 1.0 + HEAD_PROBE_DISTANCE * ba.cos(),
                        by - 1.0 + HEAD_PROBE_DISTANCE * ba.sin(),
                    ),
                    (bx, by),
                    (bx - 1.0, by),
                    (bx, by - 1.0),
                    (bx - 1.0, by - 1.0),
                ];
                for (probe_index, (px, py)) in probes.into_iter().enumerate() {
                    let cx = (px.round_ties_even() as i32).clamp(0, GRID_W as i32 - 1);
                    let cy = (py.round_ties_even() as i32).clamp(0, GRID_H as i32 - 1);
                    let cell = grid.get(cx, cy);
                    let lethal = if probe_index == 0 {
                        // Own trail at the +3 px look-ahead point kills.
                        cell == self.index as u8
                    } else {
                        // The 2x2 cell itself ignores the parent's colour; any
                        // other trail or xonix wall kills.
                        cell != EMPTY && cell != self.index as u8
                    };
                    if lethal && !ghost {
                        self.branch_active[i] = false;
                        break;
                    }
                }
            }

            // Paint regardless of a probe deactivation (but not an
            // out-of-bounds deactivation, which `continue`s above).
            let dx = bx - self.branch_prev_x[i];
            let dy = by - self.branch_prev_y[i];
            let dist = (dx * dx + dy * dy).sqrt();
            if dist <= 1.0 {
                paint_brush_at(grid, bx, by, self.index as u8);
            } else {
                let n = (dist * 2.0).round_ties_even() as i32 + 1;
                for k in 0..n {
                    let t = k as f64 / (2.0 * dist);
                    paint_brush_at(
                        grid,
                        self.branch_prev_x[i] + dx * t,
                        self.branch_prev_y[i] + dy * t,
                        self.index as u8,
                    );
                }
            }
            self.branch_prev_x[i] = bx;
            self.branch_prev_y[i] = by;
        }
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
        let x0 = paint_brush_at(grid, px, py, self.index as u8);
        self.cell_x = x0.0;
        self.cell_y = x0.1;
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

/// Paint the 2x2 brush at `(px, py)` for `value`; returns the primary cell.
fn paint_brush_at(grid: &mut Grid, px: f64, py: f64, value: u8) -> (i32, i32) {
    let x0 = (px.round_ties_even() as i32).clamp(0, GRID_W as i32 - 1);
    let y0 = (py.round_ties_even() as i32).clamp(0, GRID_H as i32 - 1);
    let x1 = ((px - 1.0).round_ties_even() as i32).clamp(0, GRID_W as i32 - 1);
    let y1 = ((py - 1.0).round_ties_even() as i32).clamp(0, GRID_H as i32 - 1);
    grid.set(x0, y0, value);
    grid.set(x0, y1, value);
    grid.set(x1, y0, value);
    grid.set(x1, y1, value);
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
        w.update(&mut grid, 0.2);
        assert!(w.alive);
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
        // `00897ea8:2038-2105` / `008b42cc:1046-1079`: every branch point in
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
}
