//! CPU controllers.
//!
//! Reconstruction of the original `FUN_008acf24` (`0x8acf24`) steering and
//! job-overlay logic.
//!
//! * **IQ0** (`PlayerType == 3`) is the original pure-random controller: two
//!   independent absolute-time timers alternate a steering phase and a fire
//!   phase. It does no sensing at all.
//! * **IQ10** (`PlayerType == 4`) evaluates 21 fixed manoeuvres plus 200 random
//!   plans (221 simulations), scores each by simulated survival time, and then
//!   executes the best plan with a per-frame collision re-check.
//!
//! The plan and timer constants are taken from `ai_and_data.md` §3, §4 and §7,
//! cross-checked against `analysis/decomp/decomp2/008ac*.c` and
//! `008ab54c_FUN_008ab54c.c`.
//!
//! Two entry points are provided:
//!
//! * [`update_cpu`] keeps the existing `sim::mod` call signature. It advances a
//!   per-worm scene clock and simulates grid collisions; other worms, projectiles
//!   and bonus boxes are not visible to it (see the TODO in [`simulate`]).
//! * [`update_cpu_with`] is the full controller. It takes the caller-supplied
//!   scene time, [`Settings`], the other worms and generic bonus boxes.

use crate::sim::grid::{Grid, GRID_H, GRID_W};
use crate::sim::rng::DelphiRng;
use crate::sim::settings::{Job, Settings};
use crate::sim::worm::{PlanEntry, Worm, PLAN_MAX_ENTRIES};

// ---------------------------------------------------------------------------
// Constants (ai_and_data.md §3 / §7.2 / §7.3)
// ---------------------------------------------------------------------------

/// IQ10 simulation step, `0x008acc28`.
pub const PLAN_STEP_S: f64 = 0.04;
/// IQ10 turn per simulation step, `0x008acc0c` (16 deg / 0.04 s = 400 deg/s).
pub const PLAN_TURN_PER_STEP_DEG: f64 = 16.0;
/// Number of fixed manoeuvres in `FUN_008ab54c`.
pub const PLAN_FIXED_CANDIDATES: usize = 21;
/// Number of random plans evaluated per replan.
pub const PLAN_RANDOM_CANDIDATES: usize = 200;
/// Planning horizon numerator, `0x008af258` (35 / speed).
pub const PLAN_PLANNING_TARGET: f64 = 35.0;
/// Validation horizon numerator, `0x008af274` (25 / speed).
pub const PLAN_VALIDATION_TARGET: f64 = 25.0;
/// Extra hard-cap time after the target, `0x008acc4c`.
pub const PLAN_HARD_CAP_S: f64 = 10.0;
/// Obstacle grace time, `0x008acc40`.
pub const PLAN_OBSTACLE_GRACE_S: f64 = 0.1;
/// Lower world bound, `0x008acc34`.
pub const PLAN_WORLD_MIN: f64 = 1.0;
/// Upper X bound, `0x008acc38`.
pub const PLAN_WORLD_MAX_X: f64 = 606.0;
/// Upper Y bound, `0x008acc3c`.
pub const PLAN_WORLD_MAX_Y: f64 = 406.0;

/// IQ0 base duration numerator, `0x008a2730` / `0x008af248`.
pub const IQ0_BASE_S: f64 = 5.0;
/// Duration divisor, `0x008a272c` / `0x008af244`.
pub const IQ0_DURATION_DIVISOR: f64 = 100.0;
/// Initial turn/fire random range, `0x008a2728`.
pub const IQ0_INITIAL_RANGE: f64 = 1000.0;
/// Turn-burst random range, `0x008af24c`.
pub const IQ0_TURN_RANGE: f64 = 500.0;
/// Straight-run random range, `0x008af240`.
pub const IQ0_STRAIGHT_RANGE: f64 = 4500.0;
/// Fire-phase random range, `0x008af254`.
pub const IQ0_FIRE_RANGE: f64 = 1000.0;

// ---------------------------------------------------------------------------
// Bonus boxes (generic until the bonus subsystem is ported)
// ---------------------------------------------------------------------------

/// Generic bonus box used by IQ10's plan attraction.
///
/// The original reads the 12-slot arrays at `0x908e48` (state), `0x908e54`
/// (type) and `0x908ec0/0x908ef0` (box centre). `state` is the original state
/// 0..10; only states 3..9 are collectible/attractive. `kind` is the original
/// bonus type 0..10; types 4 (poison), 5 (speed-up) and 6 (slow-down) are not
/// attractive.
///
/// TODO: replace this with the real bonus subsystem once it exists. It is
/// intentionally a plain data struct so the simulation has no dependency on it.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct BonusBox {
    pub x: i32,
    pub y: i32,
    pub kind: u8,
    pub state: u8,
}

// ---------------------------------------------------------------------------
// Fixed manoeuvre catalog (FUN_008ab54c, ai_and_data.md §4.2a)
// ---------------------------------------------------------------------------

type FixedAction = (u8, f64);

/// Explicit actions of the 21 fixed plans. `FUN_008ab54c` appends a final
/// straight 0.8 s action to every one of these before returning (verified in
/// the decompiled function), so the stored plan count is `len() + 1`.
const FIXED_PLANS: [&[FixedAction]; PLAN_FIXED_CANDIDATES] = [
    &[],
    &[(1, 0.30)],
    &[(2, 0.30)],
    &[(1, 0.50)],
    &[(2, 0.50)],
    &[(0, 0.20), (1, 0.30)],
    &[(0, 0.20), (2, 0.30)],
    &[(0, 0.20), (1, 0.70)],
    &[(0, 0.20), (2, 0.70)],
    &[(2, 0.30), (1, 0.70)],
    &[(1, 0.30), (2, 0.70)],
    &[(0, 0.30)],
    &[(0, 0.50)],
    &[(1, 0.40)],
    &[(2, 0.40)],
    &[(1, 0.80)],
    &[(2, 0.80)],
    &[(1, 0.60)],
    &[(2, 0.60)],
    &[(1, 0.15)],
    &[(2, 0.15)],
];

/// Final straight action appended by `FUN_008ab54c`.
const FIXED_TERMINATOR: PlanEntry = PlanEntry {
    dir: 0,
    duration: 0.8,
};

// ---------------------------------------------------------------------------
// Public entry points
// ---------------------------------------------------------------------------

/// Compatibility entry point used by `sim::mod`.
///
/// Existing signature kept verbatim so the caller does not need to change:
/// `ai::update_cpu(w, &self.grid, dt, &mut self.rng)`.
///
/// It advances `worm.ai.clock` by `dt` and runs the controller against the grid
/// only. Use [`update_cpu_with`] when the other worms and bonus boxes are
/// available.
pub fn update_cpu(worm: &mut Worm, grid: &Grid, dt: f64, rng: &mut DelphiRng) {
    if !worm.active || !worm.alive {
        return;
    }
    let now = worm.ai.clock + dt.max(0.0);
    worm.ai.clock = now;
    let world = SimWorld {
        grid,
        others: &[],
        bonuses: &[],
        settings: None,
        team_mode: false,
        base_speed: worm.speed.max(1.0),
    };
    run_controller(worm, &world, now, rng);
}

/// Full CPU controller.
///
/// * `now` is the original scene time (`0x8c8a4c`) in seconds.
/// * `dt` is accepted for API symmetry and for future time-based work; all
///   original AI timers use absolute `now`.
/// * `others` must contain the other worms only (the controller skips `worm`
///   by index anyway). It may be empty.
/// * `settings` supplies the authoritative team ids for the job overlay.
/// * `bonuses` is the generic bonus-box list for IQ10 attraction.
/// * `team_mode` is the original `DAT_0092cf94` (0 individual, 1 team).
///
/// The caller must not pass `worm` itself inside `others`; use the other slots
/// (or an empty slice) to avoid aliasing.
pub fn update_cpu_with(
    worm: &mut Worm,
    grid: &Grid,
    others: &[Worm],
    settings: &Settings,
    bonuses: &[BonusBox],
    team_mode: bool,
    now: f64,
    dt: f64,
    rng: &mut DelphiRng,
) {
    if !worm.active || !worm.alive {
        return;
    }
    let _ = dt;
    worm.ai.clock = now;
    let world = SimWorld {
        grid,
        others,
        bonuses,
        settings: Some(settings),
        team_mode,
        base_speed: worm.speed.max(1.0),
    };
    run_controller(worm, &world, now, rng);
}

// ---------------------------------------------------------------------------
// Controller dispatch
// ---------------------------------------------------------------------------

struct SimWorld<'a> {
    grid: &'a Grid,
    others: &'a [Worm],
    bonuses: &'a [BonusBox],
    settings: Option<&'a Settings>,
    team_mode: bool,
    base_speed: f64,
}

fn run_controller(worm: &mut Worm, world: &SimWorld, now: f64, rng: &mut DelphiRng) {
    let ai = &mut worm.ai;
    ai.prev_left = ai.left;
    ai.prev_right = ai.right;
    ai.prev_fire = ai.fire;

    match worm.kind {
        crate::sim::settings::PlayerKind::CpuIq0 => iq0_update(worm, now, rng),
        crate::sim::settings::PlayerKind::CpuIq10 => iq10_update(worm, world, now, rng),
        _ => {}
    }

    job_overlay(worm, world, now, rng);

    // Map virtual keys to the flags consumed by the worm update.
    worm.left = worm.ai.left;
    worm.right = worm.ai.right;
    worm.fire = worm.ai.fire;
}

// ---------------------------------------------------------------------------
// IQ0 — pure random (ai_and_data.md §3)
// ---------------------------------------------------------------------------

fn iq0_update(worm: &mut Worm, now: f64, rng: &mut DelphiRng) {
    let speed = worm.speed.max(1.0);

    if !worm.ai.initialized {
        // FUN_008a2354 initialises both timers with the 1000/speed range.
        worm.ai.turn_start = now;
        worm.ai.turn_dur = IQ0_BASE_S / speed + random_centi(rng, IQ0_INITIAL_RANGE / speed);
        worm.ai.fire_start = now;
        worm.ai.fire_dur = IQ0_BASE_S / speed + random_centi(rng, IQ0_INITIAL_RANGE / speed);
        worm.ai.turn_phase = false;
        worm.ai.fire_phase = false;
        worm.ai.initialized = true;
    }

    // Steering: short turn burst, then a longer straight run.
    if worm.ai.turn_start + worm.ai.turn_dur < now {
        if !worm.ai.turn_phase {
            worm.ai.turn_phase = true;
            if rng.range(2) == 0 {
                worm.ai.left = true;
                worm.ai.right = false;
            } else {
                worm.ai.left = false;
                worm.ai.right = true;
            }
            worm.ai.turn_dur = random_centi(rng, IQ0_TURN_RANGE / speed);
        } else {
            worm.ai.turn_phase = false;
            worm.ai.left = false;
            worm.ai.right = false;
            worm.ai.turn_dur = IQ0_BASE_S / speed + random_centi(rng, IQ0_STRAIGHT_RANGE / speed);
        }
        worm.ai.turn_start = now;
    }

    // Fire: held for one phase, released for one phase.
    if worm.ai.fire_start + worm.ai.fire_dur < now {
        if !worm.ai.fire_phase {
            worm.ai.fire_phase = true;
            worm.ai.fire = true;
        } else {
            worm.ai.fire_phase = false;
            worm.ai.fire = false;
        }
        worm.ai.fire_dur = IQ0_BASE_S / speed + random_centi(rng, IQ0_FIRE_RANGE / speed);
        worm.ai.fire_start = now;
    }
}

// ---------------------------------------------------------------------------
// IQ10 — plan state machine (ai_and_data.md §4)
// ---------------------------------------------------------------------------

fn iq10_update(worm: &mut Worm, world: &SimWorld, now: f64, rng: &mut DelphiRng) {
    let base_speed = world.base_speed.max(1.0);
    let sim_speed = effective_speed(worm);

    match worm.ai.plan_state {
        // Plan: 21 fixed + 200 random candidates.
        0 => {
            let target = PLAN_PLANNING_TARGET / base_speed;
            let mut best_score = 0.0_f64;
            let mut stop = false;
            let mut found = false;
            worm.ai.best_plan = [PlanEntry::STRAIGHT; PLAN_MAX_ENTRIES];
            worm.ai.best_count = 0;

            for k in 0..PLAN_FIXED_CANDIDATES {
                build_fixed_plan(worm, k, now);
                let outcome = simulate(worm, world, now, target, sim_speed);
                if !stop && (outcome.score > best_score || outcome.bonus) {
                    best_score = outcome.score;
                    worm.ai.best_plan = worm.ai.plan;
                    worm.ai.best_count = worm.ai.plan_count;
                    found = true;
                    if outcome.bonus {
                        stop = true;
                    }
                }
            }

            for _ in 0..PLAN_RANDOM_CANDIDATES {
                build_random_plan(worm, now, rng);
                let outcome = simulate(worm, world, now, target, sim_speed);
                if !stop && (outcome.score > best_score || outcome.bonus) {
                    best_score = outcome.score;
                    worm.ai.best_plan = worm.ai.plan;
                    worm.ai.best_count = worm.ai.plan_count;
                    found = true;
                    if outcome.bonus {
                        stop = true;
                    }
                }
            }

            if found {
                worm.ai.plan = worm.ai.best_plan;
                worm.ai.plan_count = worm.ai.best_count;
            } else {
                // The original promotes the stale `+0xfe0` buffer when every
                // candidate scores 0; use an explicitly empty plan instead.
                worm.ai.plan = [PlanEntry::STRAIGHT; PLAN_MAX_ENTRIES];
                worm.ai.plan_count = 0;
            }
            worm.ai.plan_start = now;
            worm.ai.plan_cursor = 0;
            worm.ai.plan_state = 2;
        }

        // Execute one step and re-validate the rest of the plan.
        2 => {
            if !execute_plan_step(worm, now) {
                worm.ai.plan_state = 0;
                worm.ai.turn_phase = false;
                worm.ai.left = false;
                worm.ai.right = false;
            } else {
                let target = PLAN_VALIDATION_TARGET / base_speed;
                let outcome = simulate(worm, world, now, target, sim_speed);
                if !outcome.success {
                    worm.ai.plan_state = 0;
                    worm.ai.turn_phase = false;
                    worm.ai.left = false;
                    worm.ai.right = false;
                }
            }
        }

        // Job-induced busy state (killer/shooter), 20/speed seconds.
        3 => {
            if worm.ai.busy_start + 20.0 / base_speed < now {
                worm.ai.plan_state = 0;
            }
        }

        _ => {}
    }
}

fn build_fixed_plan(worm: &mut Worm, k: usize, now: f64) {
    let actions = FIXED_PLANS[k.min(PLAN_FIXED_CANDIDATES - 1)];
    let mut count = 0_usize;
    for &(dir, duration) in actions {
        worm.ai.plan[count] = PlanEntry { dir, duration };
        count += 1;
    }
    // FUN_008ab54c appends {dir=0, duration=0.8} to every fixed plan.
    worm.ai.plan[count] = FIXED_TERMINATOR;
    count += 1;

    worm.ai.plan_count = count as u8;
    worm.ai.plan_start = now;
    worm.ai.plan_cursor = 0;
}

fn build_random_plan(worm: &mut Worm, now: f64, rng: &mut DelphiRng) {
    // FUN_008ac030: 1..14 actions, no appended terminator.
    let n = rng.range(14) as usize + 1;
    for i in 0..n {
        let dir = rng.range(3) as u8;
        let duration = if dir == 0 {
            (rng.range(0x50) + 1) as f64 / 100.0
        } else {
            (rng.range(0x28) + 1) as f64 / 100.0
        };
        worm.ai.plan[i] = PlanEntry { dir, duration };
    }
    worm.ai.plan_count = n as u8;
    worm.ai.plan_start = now;
    worm.ai.plan_cursor = 0;
}

#[derive(Debug, Clone, Copy)]
struct SimOutcome {
    /// Simulated survival time in seconds (the original `DAT_0092d104`).
    score: f64,
    /// Came within 6 px of an attractive bonus box.
    bonus: bool,
    /// Reached the requested target time.
    success: bool,
}

/// `FUN_008ac21c`: simulate the current plan from `now`.
///
/// The original returns only the "reached target" flag and publishes the score
/// and bonus flag through globals. Both are returned here.
fn simulate(worm: &Worm, world: &SimWorld, now: f64, target: f64, speed: f64) -> SimOutcome {
    let count = (worm.ai.plan_count as usize).min(PLAN_MAX_ENTRIES);
    let mut cursor = (worm.ai.plan_cursor as usize).min(count);
    let mut start = worm.ai.plan_start;

    let mut sim_time = now;
    let end = now + target;
    let mut score = 0.0_f64;
    let mut bonus = false;
    let mut success = false;

    let mut x = worm.x;
    let mut y = worm.y;
    let mut angle = worm.heading;
    let speed = speed.max(0.0);

    loop {
        if cursor >= count {
            if sim_time >= end {
                success = true;
            }
            return SimOutcome {
                score,
                bonus,
                success,
            };
        }

        // Skip actions whose absolute end time has already passed.
        if start + worm.ai.plan[cursor].duration < sim_time {
            loop {
                start += worm.ai.plan[cursor].duration;
                cursor += 1;
                if cursor >= count {
                    if sim_time >= end {
                        success = true;
                    }
                    return SimOutcome {
                        score,
                        bonus,
                        success,
                    };
                }
                if !(start + worm.ai.plan[cursor].duration < sim_time) {
                    break;
                }
            }
        }

        match worm.ai.plan[cursor].dir {
            1 => angle -= PLAN_TURN_PER_STEP_DEG,
            2 => angle += PLAN_TURN_PER_STEP_DEG,
            _ => {}
        }
        angle = wrap360(angle);

        let radians = angle.to_radians();
        x += PLAN_STEP_S * speed * radians.cos();
        y += PLAN_STEP_S * speed * radians.sin();

        // World bounds, `0x008acc34..0x008acc3c`.
        if x < PLAN_WORLD_MIN || x > PLAN_WORLD_MAX_X || y < PLAN_WORLD_MIN || y > PLAN_WORLD_MAX_Y
        {
            return SimOutcome {
                score,
                bonus,
                success,
            };
        }

        // Occupied cells: round(x),round(y) plus the +1/+1 corners. Ignored
        // during the first 0.1 s grace period.
        if sim_time - now > PLAN_OBSTACLE_GRACE_S {
            let ix = x.round_ties_even() as i32;
            let iy = y.round_ties_even() as i32;
            for (dx, dy) in [(0, 0), (1, 0), (0, 1), (1, 1)] {
                if !world.grid.is_empty(ix + dx, iy + dy) {
                    return SimOutcome {
                        score,
                        bonus,
                        success,
                    };
                }
            }
        }

        // Other-worm hazards. The original also checks 65 virus positions,
        // rockets and the three projectile lists; those systems are not ported
        // yet, so only the atomic-bomb launch position is available here.
        // TODO: add virus lists, rockets and fireball/laser/shooter bullets.
        for other in world.others {
            if other.index == worm.index || !other.active || !other.alive {
                continue;
            }
            if other.atomic_armed {
                let dx = x - other.x;
                let dy = y - other.y;
                if dx * dx + dy * dy < 60.0 * 60.0 {
                    return SimOutcome {
                        score,
                        bonus,
                        success,
                    };
                }
            }
        }

        // Bonus attraction: states 3..9, excluding poison/speed-up/slow-down.
        for b in world.bonuses {
            if (3..=9).contains(&b.state) && !matches!(b.kind, 4 | 5 | 6) {
                let dx = x - b.x as f64;
                let dy = y - b.y as f64;
                if dx * dx + dy * dy <= 6.0 * 6.0 {
                    bonus = true;
                }
            }
        }

        sim_time += PLAN_STEP_S;
        score += PLAN_STEP_S;
        if sim_time >= end {
            success = true;
        }

        // Hard cap: target + 10 s.
        if sim_time - now > target + PLAN_HARD_CAP_S {
            return SimOutcome {
                score,
                bonus,
                success,
            };
        }
    }
}

/// `FUN_008acc64`: advance the plan cursor to the action covering `now` and
/// write the corresponding virtual keys. Returns false when the plan is done.
fn execute_plan_step(worm: &mut Worm, now: f64) -> bool {
    let count = (worm.ai.plan_count as usize).min(PLAN_MAX_ENTRIES);
    let mut cursor = (worm.ai.plan_cursor as usize).min(count);
    let mut start = worm.ai.plan_start;

    if cursor < count && start + worm.ai.plan[cursor].duration < now {
        loop {
            start += worm.ai.plan[cursor].duration;
            cursor += 1;
            if cursor >= count {
                break;
            }
            if !(start + worm.ai.plan[cursor].duration < now) {
                break;
            }
        }
    }

    worm.ai.plan_cursor = cursor as u8;
    worm.ai.plan_start = start;

    if cursor >= count {
        return false;
    }

    match worm.ai.plan[cursor].dir {
        0 => {
            worm.ai.turn_phase = false;
            worm.ai.left = false;
            worm.ai.right = false;
        }
        1 => {
            worm.ai.turn_phase = true;
            worm.ai.left = true;
            worm.ai.right = false;
        }
        2 => {
            worm.ai.turn_phase = true;
            worm.ai.left = false;
            worm.ai.right = true;
        }
        _ => {}
    }
    true
}

// ---------------------------------------------------------------------------
// Shared job/ability overlay (ai_and_data.md §5, FUN_008acf24 switch)
// ---------------------------------------------------------------------------

fn job_overlay(worm: &mut Worm, world: &SimWorld, now: f64, rng: &mut DelphiRng) {
    let speed = world.base_speed.max(1.0);
    let team = team_of(world.settings, worm);

    match worm.job {
        // Speeder: enemy closer than 30 px; fire for 25/speed s.
        Job::Speeder => {
            if !worm.ai.job_latch {
                if enemy_within(worm, world, team, 30.0) {
                    worm.ai.fire = true;
                    worm.ai.job_latch = true;
                    worm.ai.job_timer_start = now;
                    worm.ai.job_timer_dur = 25.0 / speed;
                }
            } else if worm.ai.job_timer_start + worm.ai.job_timer_dur < now {
                worm.ai.fire = false;
                worm.ai.job_latch = false;
            }
        }

        // Stopper: atomic alarm armed or enemy closer than 20 px.
        Job::Stopper => {
            if !worm.ai.job_latch {
                let atomic = world
                    .others
                    .iter()
                    .any(|other| is_enemy(worm, other, world, team) && other.atomic_armed);
                if atomic || enemy_within(worm, world, team, 20.0) {
                    worm.ai.fire = true;
                    worm.ai.job_latch = true;
                    worm.ai.job_timer_start = now;
                    worm.ai.job_timer_dur = 20.0 / speed;
                }
            } else if worm.ai.job_timer_start + worm.ai.job_timer_dur < now {
                worm.ai.fire = false;
                worm.ai.job_latch = false;
            }
        }

        // Reverser: one-frame pulse when the path is blocked or near an edge.
        Job::Reverser => {
            if !worm.ai.fire {
                if !path_clear(worm, world.grid, 3.0, 6.0) || near_border(worm, 3.0) {
                    worm.ai.fire = true;
                }
            } else {
                worm.ai.fire = false;
            }
        }

        // Killer / shooter: forward cone or blocked path; enters the 0.4 s
        // busy state and cancels the current movement plan.
        Job::Killer | Job::Shooter => {
            if !worm.ai.latch81 {
                let blocked = !path_clear(worm, world.grid, 3.0, 4.0);
                let cone = forward_cone(worm, world, team, 10.0, 1.0, 48.0);
                if blocked || cone {
                    worm.ai.fire = true;
                    worm.ai.latch81 = true;
                    worm.ai.plan_state = 3;
                    worm.ai.busy_start = now;
                    worm.ai.turn_phase = false;
                    worm.ai.left = false;
                    worm.ai.right = false;
                } else {
                    worm.ai.fire = false;
                    worm.ai.latch81 = false;
                }
            } else {
                worm.ai.fire = false;
                worm.ai.latch81 = false;
            }
        }

        // Laser shooter: axis alignment or blocked path.
        Job::LaserShooter => {
            if !worm.ai.latch82 {
                let blocked = !path_clear(worm, world.grid, 3.0, 4.0);
                let aligned = laser_aligned(worm, world, team);
                if blocked || aligned {
                    worm.ai.fire = true;
                    worm.ai.latch82 = true;
                } else {
                    worm.ai.fire = false;
                    worm.ai.latch82 = false;
                }
            } else {
                worm.ai.fire = false;
                worm.ai.latch82 = false;
            }
        }

        // Multiplier / reproducer: one-frame pulse every other frame.
        Job::Multiplier | Job::Reproducer => {
            if !worm.ai.latch83 {
                worm.ai.fire = true;
                worm.ai.latch83 = true;
            } else {
                worm.ai.fire = false;
                worm.ai.latch83 = false;
            }
        }

        // Virus infester: blocked path or an enemy at 18..28 px.
        Job::VirusInfester => {
            if !worm.ai.latch81 {
                let blocked = !path_clear(worm, world.grid, 3.0, 4.0);
                let near = enemy_in_band(worm, world, team, 18.0, 28.0);
                if blocked || near {
                    worm.ai.fire = true;
                    worm.ai.latch81 = true;
                } else {
                    worm.ai.fire = false;
                    worm.ai.latch81 = false;
                }
            } else {
                worm.ai.fire = false;
                worm.ai.latch81 = false;
            }
        }

        // Repeller: four pulsed bursts.
        Job::Repeller => {
            if !worm.ai.latch84 {
                if enemy_in_band(worm, world, team, 1.0, 40.0) {
                    worm.ai.latch84 = true;
                    worm.ai.repeller_count = 1;
                    worm.ai.repeller_start = now;
                    worm.ai.repeller_dur = random_centi(rng, 5000.0 / speed);
                }
            } else {
                worm.ai.fire = true;
                if worm.ai.repeller_start + worm.ai.repeller_dur < now {
                    worm.ai.repeller_count += 1;
                    worm.ai.repeller_start = now;
                    // The original uses 2000/speed on odd pulses and
                    // 1000/speed on even pulses after the initial burst.
                    let range = if worm.ai.repeller_count % 2 == 1 {
                        2000.0
                    } else {
                        1000.0
                    };
                    worm.ai.repeller_dur = random_centi(rng, range / speed);
                    if worm.ai.repeller_count == 4 {
                        worm.ai.latch84 = false;
                        worm.ai.fire = false;
                    }
                }
            }
        }

        // Rocket launcher: toggle every frame.
        Job::RocketLauncher => {
            if !worm.ai.rocket_latch {
                worm.ai.fire = true;
                worm.ai.rocket_latch = true;
            } else {
                worm.ai.fire = false;
                worm.ai.rocket_latch = false;
            }
        }

        // Atomic bomber: enemy at 1..32 px or blocked path, then a cooldown.
        Job::AtomicBomber => {
            if !worm.ai.fire {
                if !worm.ai.atomic_cooldown {
                    let near = enemy_in_band(worm, world, team, 1.0, 32.0);
                    let blocked = !path_clear(worm, world.grid, 3.0, 4.0);
                    if near || blocked {
                        worm.ai.fire = true;
                        worm.ai.atomic_start = now;
                        worm.ai.atomic_dur = 150.0 / speed;
                        worm.ai.atomic_cooldown = true;
                    }
                }
            } else {
                worm.ai.fire = false;
            }
            if worm.ai.atomic_cooldown && worm.ai.atomic_start + worm.ai.atomic_dur < now {
                worm.ai.atomic_cooldown = false;
                worm.ai.fire = false;
            }
        }

        // Erector: enemy at 1..20 px or blocked path.
        Job::Erector => {
            erector_like_trigger(worm, world, team, now, speed, 20.0);
        }

        // Teleporter: enemy at 1..10 px or blocked path.
        Job::Teleporter => {
            erector_like_trigger(worm, world, team, now, speed, 10.0);
        }

        // Infernal: enemy closer than 30 px, or blocked path.
        Job::Infernal => {
            if !worm.ai.job_latch {
                if enemy_within(worm, world, team, 30.0) {
                    worm.ai.fire = true;
                    worm.ai.job_latch = true;
                    worm.ai.job_timer_start = now;
                    worm.ai.job_timer_dur = 40.0 / speed;
                } else if !path_clear(worm, world.grid, 3.0, 4.0) {
                    worm.ai.fire = true;
                    worm.ai.job_latch = true;
                    worm.ai.job_timer_start = now;
                    worm.ai.job_timer_dur = 5.0 / speed;
                }
            } else if worm.ai.job_timer_start + worm.ai.job_timer_dur < now {
                worm.ai.fire = false;
                worm.ai.job_latch = false;
            }
        }

        // Thicker: enemy closer than 30 px.
        Job::Thicker => {
            if !worm.ai.job_latch {
                if enemy_within(worm, world, team, 30.0) {
                    worm.ai.fire = true;
                    worm.ai.job_latch = true;
                    worm.ai.job_timer_start = now;
                    worm.ai.job_timer_dur = 50.0 / speed;
                }
            } else if worm.ai.job_timer_start + worm.ai.job_timer_dur < now {
                worm.ai.fire = false;
                worm.ai.job_latch = false;
            }
        }

        // Pauser: enemy closer than 30 px, 1.0..3.9 s at speed 50.
        Job::Pauser => {
            if !worm.ai.job_latch {
                if enemy_within(worm, world, team, 30.0) {
                    worm.ai.fire = true;
                    worm.ai.job_latch = true;
                    worm.ai.job_timer_start = now;
                    let factor = 1.0 + rng.range(30) as f64 / 10.0;
                    worm.ai.job_timer_dur = factor * 50.0 / speed;
                }
            } else if worm.ai.job_timer_start + worm.ai.job_timer_dur < now {
                worm.ai.fire = false;
                worm.ai.job_latch = false;
            }
        }

        // Virus controller: blocked path or an enemy at 28..36 px.
        Job::VirusController => {
            if !worm.ai.latch81 {
                let blocked = !path_clear(worm, world.grid, 3.0, 4.0);
                let near = enemy_in_band(worm, world, team, 28.0, 36.0);
                if blocked || near {
                    worm.ai.fire = true;
                    worm.ai.latch81 = true;
                } else {
                    worm.ai.fire = false;
                    worm.ai.latch81 = false;
                }
            } else {
                worm.ai.fire = false;
                worm.ai.latch81 = false;
            }
        }

        // Traveller and warper have no auto-ability in the original.
        _ => {}
    }
}

fn erector_like_trigger(
    worm: &mut Worm,
    world: &SimWorld,
    team: u8,
    now: f64,
    speed: f64,
    radius: f64,
) {
    if !worm.ai.fire {
        if !worm.ai.erector_cooldown {
            let near = enemy_in_band(worm, world, team, 1.0, radius);
            let blocked = !path_clear(worm, world.grid, 3.0, 4.0);
            if near || blocked {
                worm.ai.fire = true;
                worm.ai.erector_start = now;
                worm.ai.erector_dur = 50.0 / speed;
                worm.ai.erector_cooldown = true;
            }
        }
    } else {
        worm.ai.fire = false;
    }

    if worm.ai.erector_cooldown && worm.ai.erector_start + worm.ai.erector_dur < now {
        worm.ai.erector_cooldown = false;
        worm.ai.fire = false;
    }
}

// ---------------------------------------------------------------------------
// Job sensing helpers (ai_and_data.md §5 / §7.5)
// ---------------------------------------------------------------------------

fn team_of(settings: Option<&Settings>, worm: &Worm) -> u8 {
    settings
        .and_then(|s| s.players.get(worm.index))
        .map(|p| p.team)
        .unwrap_or(worm.team)
}

fn is_enemy(worm: &Worm, other: &Worm, world: &SimWorld, worm_team: u8) -> bool {
    if other.index == worm.index || !other.active || !other.alive {
        return false;
    }
    if world.team_mode {
        let other_team = team_of(world.settings, other);
        other_team != worm_team
    } else {
        true
    }
}

/// `FUN_008aaf5c` analogue: any enemy strictly closer than `max`.
fn enemy_within(worm: &Worm, world: &SimWorld, team: u8, max: f64) -> bool {
    world.others.iter().any(|other| {
        if !is_enemy(worm, other, world, team) {
            return false;
        }
        let dx = worm.x - other.x;
        let dy = worm.y - other.y;
        dx * dx + dy * dy < max * max
    })
}

/// `FUN_008aaf5c`: any enemy distance in `[min, max]`.
fn enemy_in_band(worm: &Worm, world: &SimWorld, team: u8, min: f64, max: f64) -> bool {
    world.others.iter().any(|other| {
        if !is_enemy(worm, other, world, team) {
            return false;
        }
        let dx = worm.x - other.x;
        let dy = worm.y - other.y;
        let distance = (dx * dx + dy * dy).sqrt();
        min <= distance && distance <= max
    })
}

/// `FUN_008ab148`: forward fire cone of `tolerance` degrees and `[min,max]` px.
fn forward_cone(
    worm: &Worm,
    world: &SimWorld,
    team: u8,
    tolerance: f64,
    min: f64,
    max: f64,
) -> bool {
    world.others.iter().any(|other| {
        if !is_enemy(worm, other, world, team) {
            return false;
        }
        let dx = other.x - worm.x;
        let dy = other.y - worm.y;
        let distance = (dx * dx + dy * dy).sqrt();
        if distance < min || distance > max {
            return false;
        }
        let bearing = dy.atan2(dx).to_degrees();
        let mut difference = (bearing - worm.heading).rem_euclid(360.0);
        if difference > 180.0 {
            difference = 360.0 - difference;
        }
        difference <= tolerance
    })
}

/// `FUN_008ab3ac`: same row (`|dy| < 5`, `|dx| < 20`) or same column
/// (`|dx| < 5`, `|dy| >= 20`).
fn laser_aligned(worm: &Worm, world: &SimWorld, team: u8) -> bool {
    world.others.iter().any(|other| {
        if !is_enemy(worm, other, world, team) {
            return false;
        }
        let dx = (worm.x - other.x).abs();
        let dy = (worm.y - other.y).abs();
        (dy < 5.0 && dx < 20.0) || (dx < 5.0 && dy >= 20.0)
    })
}

/// `FUN_008aada8`: sample the current heading at 1-px steps between the rounded
/// `min_steps` and `max_steps` (inclusive); true if every cell is free.
fn path_clear(worm: &Worm, grid: &Grid, min_steps: f64, max_steps: f64) -> bool {
    let lo = min_steps.round_ties_even() as i32;
    let hi = max_steps.round_ties_even() as i32;
    if lo > hi {
        return true;
    }
    let radians = worm.heading.to_radians();
    let (cos, sin) = (radians.cos(), radians.sin());
    for step in lo..=hi {
        let x = worm.x + step as f64 * cos;
        let y = worm.y + step as f64 * sin;
        let ix = x.round_ties_even() as i32;
        let iy = y.round_ties_even() as i32;
        if ix < 0 || ix >= GRID_W as i32 || iy < 0 || iy >= GRID_H as i32 {
            return false;
        }
        if !grid.is_empty(ix, iy) {
            return false;
        }
    }
    true
}

/// `FUN_008ab090`: near any border with the given margin.
fn near_border(worm: &Worm, margin: f64) -> bool {
    worm.x < margin || worm.y < margin || worm.x > 608.0 - margin || worm.y > 408.0 - margin
}

// ---------------------------------------------------------------------------
// Small numeric helpers
// ---------------------------------------------------------------------------

fn random_centi(rng: &mut DelphiRng, range: f64) -> f64 {
    random_units(rng, range) as f64 / IQ0_DURATION_DIVISOR
}

fn random_units(rng: &mut DelphiRng, range: f64) -> u32 {
    let rounded = range.round_ties_even();
    if rounded <= 0.0 {
        0
    } else {
        rng.range(rounded as u32)
    }
}

fn effective_speed(worm: &Worm) -> f64 {
    let mut speed = worm.speed;
    if worm.speed_bonus_active {
        speed *= worm.speed_bonus_factor;
    }
    speed *= worm.speed_multiplier;
    speed.max(0.0)
}

fn wrap360(mut angle: f64) -> f64 {
    if angle < 0.0 {
        angle += 360.0;
    }
    if angle > 360.0 {
        angle -= 360.0;
    }
    angle
}

// ---------------------------------------------------------------------------
// Tests
// ---------------------------------------------------------------------------

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::grid::Grid;
    use crate::sim::settings::{PlayerKind, PlayerSetup, Settings};
    use crate::sim::worm::Worm;

    fn make_worm(kind: PlayerKind, job: u8, speed: f64) -> (Worm, Grid) {
        let setup = PlayerSetup::new(kind, job, 0, 0, 0, 1);
        let mut worm = Worm::from_setup(0, &setup, 0x00ff00);
        let mut grid = Grid::new();
        worm.spawn(&mut grid, 100.0, 100.0, 0.0);
        worm.speed = speed;
        (worm, grid)
    }

    fn step(
        worm: &mut Worm,
        grid: &Grid,
        settings: &Settings,
        bonuses: &[BonusBox],
        now: f64,
        rng: &mut DelphiRng,
    ) {
        update_cpu_with(worm, grid, &[], settings, bonuses, false, now, 0.0, rng);
    }

    #[test]
    fn iq0_initial_timers_use_exact_formula_and_random_order() {
        let (mut worm, grid) = make_worm(PlayerKind::CpuIq0, 1, 50.0);
        let mut rng = DelphiRng::new(0x1234_5678);
        let mut expected = DelphiRng::new(0x1234_5678);
        let bad = 0.0;

        // Turn timer is initialised first, then the fire timer.
        let expected_turn = 5.0 / 50.0 + expected.range(20) as f64 / 100.0;
        let expected_fire = 5.0 / 50.0 + expected.range(20) as f64 / 100.0;

        update_cpu(&mut worm, &grid, 0.0, &mut rng);

        assert_eq!(worm.ai.turn_start, 0.0);
        assert_eq!(worm.ai.fire_start, 0.0);
        assert!((worm.ai.turn_dur - expected_turn).abs() < 1e-12);
        assert!((worm.ai.fire_dur - expected_fire).abs() < 1e-12);
        assert!(!worm.ai.turn_phase);
        assert!(!worm.ai.fire_phase);
        assert!((worm.ai.turn_dur - bad).abs() > 1e-12);
    }

    #[test]
    fn iq0_toggles_only_when_absolute_timer_expires() {
        let (mut worm, grid) = make_worm(PlayerKind::CpuIq0, 1, 50.0);
        let settings = Settings::default();
        let mut rng = DelphiRng::new(7);

        // Seed the controller at t = 0.
        step(&mut worm, &grid, &settings, &[], 0.0, &mut rng);

        // Force known turn timing.
        worm.ai.turn_start = 0.0;
        worm.ai.turn_dur = 0.5;
        worm.ai.turn_phase = false;
        worm.ai.left = false;
        worm.ai.right = false;

        // Before expiry nothing changes.
        step(&mut worm, &grid, &settings, &[], 0.49, &mut rng);
        assert!(!worm.ai.turn_phase);
        assert!(!worm.ai.left && !worm.ai.right);

        // At/after expiry a turn burst begins and picks exactly one side.
        step(&mut worm, &grid, &settings, &[], 0.51, &mut rng);
        assert!(worm.ai.turn_phase);
        assert!(worm.ai.left ^ worm.ai.right);
        // 500/speed = 10 -> 0..0.09 s.
        assert!(worm.ai.turn_dur >= 0.0 && worm.ai.turn_dur <= 0.09 + 1e-12);

        // Fire: force known timing and toggle on.
        worm.ai.fire_start = 0.51;
        worm.ai.fire_dur = 0.5;
        worm.ai.fire_phase = false;
        worm.ai.fire = false;
        step(&mut worm, &grid, &settings, &[], 1.02, &mut rng);
        assert!(worm.ai.fire_phase);
        assert!(worm.ai.fire);
        // 5/50 + Random(20)/100 -> 0.10..0.29 s.
        assert!(worm.ai.fire_dur >= 0.10 - 1e-12 && worm.ai.fire_dur <= 0.29 + 1e-12);

        // Next expiry releases fire.
        let release_at = worm.ai.fire_start + worm.ai.fire_dur + 1e-6;
        step(&mut worm, &grid, &settings, &[], release_at, &mut rng);
        assert!(!worm.ai.fire_phase);
        assert!(!worm.ai.fire);
    }

    #[test]
    fn fixed_catalog_matches_original_and_appends_terminator() {
        for k in 0..PLAN_FIXED_CANDIDATES {
            let (mut worm, _grid) = make_worm(PlayerKind::CpuIq10, 1, 50.0);
            build_fixed_plan(&mut worm, k, 3.0);
            let explicit = FIXED_PLANS[k].len();
            assert_eq!(worm.ai.plan_count as usize, explicit + 1);
            assert_eq!(worm.ai.plan_start, 3.0);
            assert_eq!(worm.ai.plan_cursor, 0);
            let terminator = worm.ai.plan[explicit];
            assert_eq!(terminator.dir, 0);
            assert!((terminator.duration - 0.8).abs() < 1e-12);
            for (i, &(dir, duration)) in FIXED_PLANS[k].iter().enumerate() {
                assert_eq!(worm.ai.plan[i].dir, dir);
                assert!((worm.ai.plan[i].duration - duration).abs() < 1e-12);
            }
        }
        // Spot checks against ai_and_data.md §4.2a.
        assert_eq!(FIXED_PLANS[5], &[(0, 0.20), (1, 0.30)]);
        assert_eq!(FIXED_PLANS[9], &[(2, 0.30), (1, 0.70)]);
        assert_eq!(FIXED_PLANS[19], &[(1, 0.15)]);
        assert_eq!(FIXED_PLANS[20], &[(2, 0.15)]);
    }

    #[test]
    fn random_plan_shape_matches_original() {
        let (mut worm, _grid) = make_worm(PlayerKind::CpuIq10, 1, 50.0);
        let mut rng = DelphiRng::new(99);
        for _ in 0..500 {
            build_random_plan(&mut worm, 1.0, &mut rng);
            let count = worm.ai.plan_count as usize;
            assert!((1..=14).contains(&count));
            assert_eq!(worm.ai.plan_start, 1.0);
            assert_eq!(worm.ai.plan_cursor, 0);
            for i in 0..count {
                let entry = worm.ai.plan[i];
                assert!(entry.dir <= 2);
                if entry.dir == 0 {
                    assert!(entry.duration >= 0.01 && entry.duration <= 0.80);
                } else {
                    assert!(entry.duration >= 0.01 && entry.duration <= 0.40);
                }
            }
        }
    }

    #[test]
    fn iq10_plans_and_selects_at_least_as_well_as_straight() {
        let (mut worm, grid) = make_worm(PlayerKind::CpuIq10, 1, 50.0);
        let settings = Settings::default();
        let mut rng = DelphiRng::new(123);
        let world = SimWorld {
            grid: &grid,
            others: &[],
            bonuses: &[],
            settings: Some(&settings),
            team_mode: false,
            base_speed: 50.0,
        };

        // Score a plain straight 0.8 s plan for comparison.
        let mut straight = worm.clone();
        straight.ai.plan = [PlanEntry::STRAIGHT; PLAN_MAX_ENTRIES];
        straight.ai.plan[0] = FIXED_TERMINATOR;
        straight.ai.plan_count = 1;
        straight.ai.plan_start = 0.0;
        straight.ai.plan_cursor = 0;
        let straight_score =
            simulate(&straight, &world, 0.0, PLAN_PLANNING_TARGET / 50.0, 50.0).score;

        step(&mut worm, &grid, &settings, &[], 0.0, &mut rng);

        assert_eq!(worm.ai.plan_state, 2);
        assert!((1..=PLAN_MAX_ENTRIES as u8).contains(&worm.ai.plan_count));
        assert_eq!(worm.ai.plan_start, 0.0);
        assert_eq!(worm.ai.plan_cursor, 0);
        for i in 0..worm.ai.plan_count as usize {
            assert!(worm.ai.plan[i].dir <= 2);
        }

        let world = SimWorld {
            grid: &grid,
            others: &[],
            bonuses: &[],
            settings: Some(&settings),
            team_mode: false,
            base_speed: 50.0,
        };
        let chosen_score = simulate(&worm, &world, 0.0, PLAN_PLANNING_TARGET / 50.0, 50.0).score;
        assert!(chosen_score + 1e-12 >= straight_score);
        assert!(chosen_score > 0.0);
    }

    #[test]
    fn iq10_stops_at_first_bonus_plan() {
        let (mut worm, grid) = make_worm(PlayerKind::CpuIq10, 1, 50.0);
        let settings = Settings::default();
        let mut rng = DelphiRng::new(42);
        // The worm spawns on top of an attractive cherry; the first fixed plan
        // reaches it, so the search stops and that plan is promoted.
        let bonuses = [BonusBox {
            x: 100,
            y: 100,
            kind: 0,
            state: 3,
        }];

        step(&mut worm, &grid, &settings, &bonuses, 0.0, &mut rng);

        assert_eq!(worm.ai.plan_state, 2);
        assert_eq!(worm.ai.plan_count, 1);
        assert_eq!(worm.ai.plan[0], FIXED_TERMINATOR);
    }

    #[test]
    fn job_overlay_killer_enters_busy_state_on_blocked_path() {
        let (mut worm, mut grid) = make_worm(PlayerKind::CpuIq10, 6, 50.0);
        let settings = Settings::default();
        let mut rng = DelphiRng::new(11);

        // A wall directly in front of the worm triggers the killer/shooter
        // forward-path test. The overlay runs after IQ10 planning and must
        // cancel the movement plan for the 20/speed busy period.
        grid.set(103, 100, 1);
        grid.set(104, 100, 1);

        step(&mut worm, &grid, &settings, &[], 0.0, &mut rng);

        assert_eq!(worm.ai.plan_state, 3);
        assert!(worm.ai.fire);
        assert!(!worm.ai.left && !worm.ai.right);
    }

    #[test]
    fn iq10_executes_then_replans_when_plan_is_finished() {
        let (mut worm, grid) = make_worm(PlayerKind::CpuIq10, 1, 50.0);
        let settings = Settings::default();
        let mut rng = DelphiRng::new(5);

        // Plan with a bonus so the selected plan is the short fixed S0.8.
        let bonuses = [BonusBox {
            x: 100,
            y: 100,
            kind: 0,
            state: 3,
        }];
        step(&mut worm, &grid, &settings, &bonuses, 0.0, &mut rng);
        assert_eq!(worm.ai.plan_count, 1);

        // Inside the plan the controller stays in state 2 as long as the
        // remaining plan covers the 25/speed validation horizon.
        step(&mut worm, &grid, &settings, &bonuses, 0.2, &mut rng);
        assert_eq!(worm.ai.plan_state, 2);

        // Past the plan end, execution returns false and the state resets.
        step(&mut worm, &grid, &settings, &bonuses, 0.9, &mut rng);
        assert_eq!(worm.ai.plan_state, 0);
        assert!(!worm.ai.left && !worm.ai.right);
    }
}
