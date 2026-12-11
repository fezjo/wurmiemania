//! CPU controllers: `update_AI` and the planner/sensor helpers it calls.
//! Behaviour reference: `analysis/behaviour/12_ai.md`.
//!
//! * IQ0 (`PlayerKind::CpuIq0`) steers and fires on random timers; it has no
//!   job overlay.
//! * IQ10 (`PlayerKind::CpuIq10`) simulates 21 fixed and 200 random plans,
//!   executes the best, and layers the per-job fire overlay on top.

use crate::sim::bonus::{BonusSlot, BonusType};
use crate::sim::entities::Entities;
use crate::sim::grid::{Grid, GRID_H, GRID_W};
use crate::sim::rng::DelphiRng;
use crate::sim::settings::{Job, PlayerKind};
use crate::sim::worm::{PlanEntry, Worm, PLAN_MAX_ENTRIES};

const PLAN_FIXED_COUNT: usize = 21;
const PLAN_RANDOM_COUNT: usize = 200;
/// Planning / look-ahead horizons are `numerator / game speed` seconds.
const PLANNING_HORIZON: f64 = 35.0;
const LOOKAHEAD_HORIZON: f64 = 25.0;
/// Simulation tick and turn per tick (400 deg/s).
const SIM_STEP_S: f64 = 0.04;
const SIM_TURN_DEG: f64 = 16.0;
/// A simulation keeps running past its horizon until the plan ends or this
/// many extra seconds have elapsed.
const SIM_OVERRUN_S: f64 = 10.0;
/// Map hits during the first 0.1 s of a simulation are ignored.
const SIM_GRACE_S: f64 = 0.1;

/// The scale `AI_default` sees: `DAT_00905368` is 50 at match start.
const MATCH_START_SCALE: f64 = 50.0;

/// What the CPU can see. `worms` holds every slot including the one being
/// controlled (skipped by index).
pub struct AiWorld<'a> {
    pub grid: &'a Grid,
    pub worms: &'a [Worm],
    pub entities: &'a Entities,
    pub bonuses: &'a [BonusSlot],
    pub team_mode: bool,
    /// Game speed (`DAT_00905368`), the divisor of every AI duration.
    pub scale: f64,
}

/// The 21 fixed manoeuvres of `create_classic` as `(action, seconds)`; the
/// function appends a straight 0.8 s step to each.
const FIXED_PLANS: [&[(u8, f64)]; PLAN_FIXED_COUNT] = [
    &[],
    &[(1, 0.3)],
    &[(2, 0.3)],
    &[(1, 0.5)],
    &[(2, 0.5)],
    &[(0, 0.2), (1, 0.3)],
    &[(0, 0.2), (2, 0.3)],
    &[(0, 0.2), (1, 0.7)],
    &[(0, 0.2), (2, 0.7)],
    &[(2, 0.3), (1, 0.7)],
    &[(1, 0.3), (2, 0.7)],
    &[(0, 0.3)],
    &[(0, 0.5)],
    &[(1, 0.4)],
    &[(2, 0.4)],
    &[(1, 0.8)],
    &[(2, 0.8)],
    &[(1, 0.6)],
    &[(2, 0.6)],
    &[(1, 0.15)],
    &[(2, 0.15)],
];

const FIXED_TERMINATOR: PlanEntry = PlanEntry {
    dir: 0,
    duration: 0.8,
};

/// `update_AI` for one CPU worm. `now` is the scene time (`DAT_008c8a4c`).
pub fn update_cpu(worm: &mut Worm, world: &AiWorld, now: f64, rng: &mut DelphiRng) {
    match worm.kind {
        PlayerKind::CpuIq0 => iq0_update(worm, world.scale, now, rng),
        PlayerKind::CpuIq10 => {
            iq10_update(worm, world, now, rng);
            job_overlay(worm, world, now, rng);
        }
        _ => return,
    }
    worm.left = worm.ai.left;
    worm.right = worm.ai.right;
    worm.fire = worm.ai.fire;
}

/// `Random(Round(range / scale)) / 100`.
fn random_centi(rng: &mut DelphiRng, range: f64, scale: f64) -> f64 {
    rng.range((range / scale).round_ties_even() as u32) as f64 / 100.0
}

// ---------------------------------------------------------------------------
// IQ0
// ---------------------------------------------------------------------------

/// The IQ0 part of `AI_default`, run for every slot at each round start.
pub fn init_iq0_timers(worm: &mut Worm, now: f64, rng: &mut DelphiRng) {
    let ai = &mut worm.ai;
    ai.turn_start = now;
    ai.turn_dur = 5.0 / MATCH_START_SCALE + random_centi(rng, 1000.0, MATCH_START_SCALE);
    ai.fire_start = now;
    ai.fire_dur = 5.0 / MATCH_START_SCALE + random_centi(rng, 1000.0, MATCH_START_SCALE);
}

fn iq0_update(worm: &mut Worm, scale: f64, now: f64, rng: &mut DelphiRng) {
    let ai = &mut worm.ai;

    if ai.turn_start + ai.turn_dur < now {
        if !ai.turn_phase {
            ai.turn_phase = true;
            if rng.range(2) == 0 {
                ai.left = true;
            } else {
                ai.right = true;
            }
            ai.turn_dur = random_centi(rng, 500.0, scale);
        } else {
            ai.turn_phase = false;
            ai.left = false;
            ai.right = false;
            ai.turn_dur = 5.0 / scale + random_centi(rng, 4500.0, scale);
        }
        ai.turn_start = now;
    }

    if ai.fire_start + ai.fire_dur < now {
        let range = if ai.fire_phase { 4500.0 } else { 1000.0 };
        ai.fire_phase = !ai.fire_phase;
        ai.fire = ai.fire_phase;
        ai.fire_start = now;
        ai.fire_dur = 5.0 / scale + random_centi(rng, range, scale);
    }
}

// ---------------------------------------------------------------------------
// IQ10 planner
// ---------------------------------------------------------------------------

fn iq10_update(worm: &mut Worm, world: &AiWorld, now: f64, rng: &mut DelphiRng) {
    match worm.ai.plan_state {
        0 => replan(worm, world, now, rng),
        2 => {
            let running = execute_plan(worm, now)
                && simulate(worm, world, now, LOOKAHEAD_HORIZON / world.scale).reached_horizon;
            if !running {
                worm.ai.plan_state = 0;
                worm.ai.left = false;
                worm.ai.right = false;
            }
        }
        3 if worm.ai.busy_start + 20.0 / world.scale < now => worm.ai.plan_state = 0,
        _ => {}
    }
}

/// State 0. Only the 16 steps travel from the best buffer into the plan; the
/// count and start time stay those of the last plan built, which is rarely
/// the winner's (and the winner's unused tail is leftover from earlier plans).
fn replan(worm: &mut Worm, world: &AiWorld, now: f64, rng: &mut DelphiRng) {
    let horizon = PLANNING_HORIZON / world.scale;
    let mut best_score = 0.0;
    let mut stop = false;
    let mut best_count = worm.ai.plan_count;
    let mut consider = |worm: &mut Worm| {
        let sim = simulate(worm, world, now, horizon);
        if !stop && (sim.score > best_score || sim.force) {
            best_score = sim.score;
            best_count = worm.ai.plan_count;
            worm.ai.best_plan = worm.ai.plan;
            stop = sim.force;
        }
    };

    for k in 0..PLAN_FIXED_COUNT {
        build_fixed_plan(worm, k, now);
        consider(worm);
    }
    for _ in 0..PLAN_RANDOM_COUNT {
        build_random_plan(worm, now, rng);
        consider(worm);
    }
    worm.ai.plan = worm.ai.best_plan;
    // B14: the winner keeps its own step count.
    worm.ai.plan_count = best_count;
    worm.ai.plan_state = 2;
}

fn build_fixed_plan(worm: &mut Worm, k: usize, now: f64) {
    let ai = &mut worm.ai;
    let steps = FIXED_PLANS[k];
    for (slot, &(dir, duration)) in ai.plan.iter_mut().zip(steps) {
        *slot = PlanEntry { dir, duration };
    }
    ai.plan[steps.len()] = FIXED_TERMINATOR;
    ai.plan_count = steps.len() as u8 + 1;
    ai.plan_start = now;
}

fn build_random_plan(worm: &mut Worm, now: f64, rng: &mut DelphiRng) {
    let count = rng.range(14) as usize + 1;
    for slot in &mut worm.ai.plan[..count] {
        let dir = rng.range(3) as u8;
        let limit = if dir == 0 { 80 } else { 40 };
        let duration = (rng.range(limit) + 1) as f64 / 100.0;
        *slot = PlanEntry { dir, duration };
    }
    worm.ai.plan_count = count as u8;
    worm.ai.plan_start = now;
}

/// The plan step covering time `t`, or `None` once the plan is over. Every
/// call rescans from step 0; the original never stores the step back.
fn active_step(
    plan: &[PlanEntry; PLAN_MAX_ENTRIES],
    count: usize,
    start: f64,
    t: f64,
) -> Option<usize> {
    let mut step = 0;
    let mut end = start;
    if end + plan[0].duration < t {
        loop {
            end += plan[step].duration;
            step += 1;
            // Skips on an exact boundary hit, unlike the entry test above.
            if t < end + plan[step].duration || step >= count {
                break;
            }
        }
    }
    (step < count).then_some(step)
}

/// `move_on_track`: steer by the step covering `now`. False once the plan is
/// over.
fn execute_plan(worm: &mut Worm, now: f64) -> bool {
    let ai = &mut worm.ai;
    let Some(step) = active_step(&ai.plan, ai.plan_count as usize, ai.plan_start, now) else {
        return false;
    };
    ai.left = ai.plan[step].dir == 1;
    ai.right = ai.plan[step].dir == 2;
    true
}

struct Simulation {
    /// `DAT_0092d104`: simulated seconds survived.
    score: f64,
    /// `DAT_0092d114`: passed within 6 px of a collectable bonus.
    force: bool,
    /// The return value of `run_on_track`.
    reached_horizon: bool,
}

/// `run_on_track`: run the current plan from the worm's position in 0.04 s
/// ticks until it ends, dies, or overruns the horizon by 10 s.
fn simulate(worm: &Worm, world: &AiWorld, now: f64, horizon: f64) -> Simulation {
    let ai = &worm.ai;
    let count = ai.plan_count as usize;
    let speed = move_speed(worm);
    let end = now + horizon;
    let (mut x, mut y, mut heading) = (worm.x, worm.y, worm.heading);
    let mut t = now;
    let mut sim = Simulation {
        score: 0.0,
        force: false,
        reached_horizon: false,
    };

    loop {
        sim.reached_horizon = t >= end;
        let Some(step) = active_step(&ai.plan, count, ai.plan_start, t) else {
            return sim;
        };
        match ai.plan[step].dir {
            1 => heading -= SIM_TURN_DEG,
            2 => heading += SIM_TURN_DEG,
            _ => {}
        }
        heading = wrap360(heading);
        let (sin, cos) = heading.to_radians().sin_cos();
        x += SIM_STEP_S * speed * cos;
        y += SIM_STEP_S * speed * sin;

        if is_hazard(worm, world, x, y, t - now > SIM_GRACE_S) {
            return sim;
        }

        t += SIM_STEP_S;
        sim.score += SIM_STEP_S;
        sim.force |= bonus_in_reach(world, x, y);
        if t >= end + SIM_OVERRUN_S {
            sim.reached_horizon = true;
            return sim;
        }
    }
}

/// `worm+0x60`: base speed times the speed bonus and the speeder boost.
fn move_speed(worm: &Worm) -> f64 {
    // Stopper-paused and self-paused worms have `cervik_speed_actual = 0`
    // (`Unit1.pas` 2220-2231), which `run_on_track` reads (5999-6000).
    if worm.paused_by.is_some() {
        return 0.0;
    }
    let bonus = if worm.speed_bonus_active {
        worm.speed_bonus_factor
    } else {
        1.0
    };
    worm.speed * bonus * worm.speed_multiplier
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

fn distance(ax: f64, ay: f64, bx: f64, by: f64) -> f64 {
    ((ax - bx) * (ax - bx) + (ay - by) * (ay - by)).sqrt()
}

/// Whether a simulated head at `(x, y)` is dead. `map_counts` is false during
/// the grace period, when only the map is ignored.
fn is_hazard(worm: &Worm, world: &AiWorld, x: f64, y: f64, map_counts: bool) -> bool {
    if !(1.0..=606.0).contains(&x) || !(1.0..=406.0).contains(&y) {
        return true;
    }
    if map_counts {
        let (ix, iy) = (x.round_ties_even() as i32, y.round_ties_even() as i32);
        if [(0, 0), (1, 0), (0, 1), (1, 1)]
            .iter()
            .any(|&(dx, dy)| !world.grid.is_empty(ix + dx, iy + dy))
        {
            return true;
        }
    }

    let en = world.entities;
    let me = worm.index;
    // Entities only count while their owner worm is on the field.
    let live = |owner: usize| world.worms[owner].active && world.worms[owner].alive;
    let within = |ex: f64, ey: f64, radius: f64| distance(x, y, ex, ey) < radius;

    (!worm.anti_virus
        && en
            .viruses
            .iter()
            .any(|v| v.owner != me && live(v.owner) && within(v.x, v.y, 10.0)))
        || (!worm.anti_rocket
            && en
                .rockets
                .iter()
                .any(|r| r.owner != me && live(r.owner) && !r.exploding && within(r.x, r.y, 40.0)))
        || en
            .diggers
            .iter()
            .any(|d| d.owner != me && within(d.x, d.y, 12.0))
        || en.bombs.iter().any(|b| within(b.x, b.y, 24.0))
        || en
            .fireballs
            .iter()
            .any(|f| f.owner != me && within(f.x, f.y, 12.0))
        || en
            .atomics
            .iter()
            .any(|a| live(a.owner) && within(a.x, a.y, 60.0))
}

/// Collectable box within 6 px of `(x, y)`; poison, speed-up and slow-down
/// do not attract.
fn bonus_in_reach(world: &AiWorld, x: f64, y: f64) -> bool {
    world.bonuses.iter().any(|b| {
        b.phase.is_pickable()
            && !matches!(
                b.kind,
                BonusType::Poison | BonusType::SpeedUp | BonusType::SlowDown
            )
            && distance(b.x as f64, b.y as f64, x, y) <= 6.0
    })
}

// ---------------------------------------------------------------------------
// Job overlay (IQ10 only)
// ---------------------------------------------------------------------------

fn job_overlay(worm: &mut Worm, world: &AiWorld, now: f64, rng: &mut DelphiRng) {
    let scale = world.scale;
    let grid = world.grid;
    // Line-of-sight ranges are the hidden stack arguments of `free_to_go`.
    let blocked = |worm: &Worm, from, to| !line_clear(worm, grid, from, to);

    match worm.job {
        Job::Speeder => latch_job(worm, now, |w| {
            enemy_within(w, world, 30.0).then(|| 25.0 / scale)
        }),
        Job::Stopper => latch_job(worm, now, |w| {
            (enemies(w, world).any(|e| e.atomic_alarm) || enemy_within(w, world, 20.0))
                .then(|| 20.0 / scale)
        }),
        Job::Infernal => latch_job(worm, now, |w| {
            // A blocked path overrides the enemy timer when both hold.
            if blocked(w, 3.0, 8.0) {
                Some(5.0 / scale)
            } else {
                enemy_within(w, world, 30.0).then(|| 40.0 / scale)
            }
        }),
        Job::Thicker => latch_job(worm, now, |w| {
            enemy_within(w, world, 30.0).then(|| 50.0 / scale)
        }),
        Job::Pauser => latch_job(worm, now, |w| {
            // The draw happens on target lock even when the path is blocked too.
            let hold = enemy_within(w, world, 30.0)
                .then(|| (1.0 + rng.range(30) as f64 / 10.0) * 50.0 / scale);
            if blocked(w, 3.0, 8.0) {
                Some(400.0 / scale)
            } else {
                hold
            }
        }),

        Job::Reverser => {
            worm.ai.fire = !worm.ai.fire && (blocked(worm, 3.0, 6.0) || near_border(worm, 3.0));
        }
        Job::Killer | Job::Shooter => {
            if !worm.ai.latch81
                && (blocked(worm, 3.0, 16.0) || forward_cone(worm, world, 10.0, 1.0, 48.0))
            {
                let ai = &mut worm.ai;
                ai.fire = true;
                ai.latch81 = true;
                ai.plan_state = 3;
                ai.busy_start = now;
                ai.left = false;
                ai.right = false;
            } else {
                worm.ai.fire = false;
                worm.ai.latch81 = false;
            }
        }
        Job::LaserShooter => {
            if !worm.ai.latch82 && (blocked(worm, 3.0, 16.0) || laser_aligned(worm, world)) {
                worm.ai.fire = true;
                worm.ai.latch82 = true;
            } else {
                worm.ai.fire = false;
                worm.ai.latch82 = false;
            }
        }
        Job::Multiplier | Job::Reproducer => {
            worm.ai.latch83 = !worm.ai.latch83;
            worm.ai.fire = worm.ai.latch83;
        }
        Job::VirusInfester => {
            let hit = blocked(worm, 18.0, 24.0) || enemy_in_band(worm, world, 18.0, 28.0);
            pulse_job(worm, hit);
        }
        Job::VirusController => {
            let hit = blocked(worm, 26.0, 32.0) || enemy_in_band(worm, world, 28.0, 36.0);
            pulse_job(worm, hit);
        }
        Job::Repeller => repeller(worm, world, now, rng),
        Job::RocketLauncher => {
            worm.ai.rocket_latch = !worm.ai.rocket_latch;
            worm.ai.fire = worm.ai.rocket_latch;
        }
        Job::AtomicBomber => {
            if !worm.ai.fire {
                // B15: a new bomb waits for the 3 s cooldown (the original never
                // tested it).
                if !worm.ai.atomic_cooldown
                    && (enemy_in_band(worm, world, 1.0, 32.0) || blocked(worm, 3.0, 4.0))
                {
                    let ai = &mut worm.ai;
                    ai.fire = true;
                    ai.atomic_start = now;
                    ai.atomic_dur = 150.0 / scale;
                    ai.atomic_cooldown = true;
                }
            } else {
                worm.ai.fire = false;
            }
            let ai = &mut worm.ai;
            if ai.atomic_cooldown && ai.atomic_start + ai.atomic_dur < now {
                ai.atomic_cooldown = false;
                ai.fire = false;
            }
        }
        Job::Erector | Job::Teleporter => {
            let reach = if worm.job == Job::Erector { 20.0 } else { 10.0 };
            if !worm.ai.fire {
                if !worm.ai.erector_cooldown
                    && (enemy_in_band(worm, world, 1.0, reach) || blocked(worm, 3.0, 6.0))
                {
                    let ai = &mut worm.ai;
                    ai.fire = true;
                    ai.erector_start = now;
                    ai.erector_dur = 50.0 / scale;
                    ai.erector_cooldown = true;
                }
            } else {
                worm.ai.fire = false;
            }
            let ai = &mut worm.ai;
            if ai.erector_cooldown && ai.erector_start + ai.erector_dur < now {
                ai.erector_cooldown = false;
                ai.fire = false;
            }
        }
        // Traveller and warper are driven by the movement code's auto-press.
        _ => {}
    }
}

/// Jobs 2, 3, 17, 18, 19: hold fire for the `Some(seconds)` the trigger
/// returns, then release.
fn latch_job(worm: &mut Worm, now: f64, trigger: impl FnOnce(&Worm) -> Option<f64>) {
    if worm.ai.job_latch {
        let ai = &mut worm.ai;
        if ai.job_timer_start + ai.job_timer_dur < now {
            ai.fire = false;
            ai.job_latch = false;
        }
    } else if let Some(hold) = trigger(worm) {
        let ai = &mut worm.ai;
        ai.fire = true;
        ai.job_latch = true;
        ai.job_timer_start = now;
        ai.job_timer_dur = hold;
    }
}

/// Jobs 9 and 20: a one-frame pulse; the frame after a pulse always clears.
fn pulse_job(worm: &mut Worm, hit: bool) {
    let ai = &mut worm.ai;
    if ai.latch81 {
        ai.fire = false;
        ai.latch81 = false;
    } else if hit {
        ai.fire = true;
        ai.latch81 = true;
    }
}

/// Job 10: once an enemy is within 1..40 px, hold fire for three random
/// intervals (the last ends the burst).
fn repeller(worm: &mut Worm, world: &AiWorld, now: f64, rng: &mut DelphiRng) {
    let scale = world.scale;
    if !worm.ai.latch84 {
        if enemy_in_band(worm, world, 1.0, 40.0) {
            let ai = &mut worm.ai;
            ai.latch84 = true;
            ai.repeller_count = 1;
            ai.repeller_start = now;
            ai.repeller_dur = random_centi(rng, 5000.0, scale);
        }
        return;
    }
    let ai = &mut worm.ai;
    ai.fire = true;
    if ai.repeller_start + ai.repeller_dur < now {
        ai.repeller_count += 1;
        ai.repeller_start = now;
        let range = if ai.repeller_count % 2 == 1 {
            2000.0
        } else {
            1000.0
        };
        ai.repeller_dur = random_centi(rng, range, scale);
        if ai.repeller_count == 4 {
            ai.latch84 = false;
            ai.fire = false;
        }
    }
}

// ---------------------------------------------------------------------------
// Sensors
// ---------------------------------------------------------------------------

/// Active worms the CPU treats as targets (all others, or other teams).
fn enemies<'a>(me: &'a Worm, world: &'a AiWorld) -> impl Iterator<Item = &'a Worm> {
    world.worms.iter().filter(move |o| {
        o.index != me.index && o.active && o.alive && (!world.team_mode || o.team != me.team)
    })
}

/// An enemy strictly closer than `max`.
fn enemy_within(me: &Worm, world: &AiWorld, max: f64) -> bool {
    enemies(me, world).any(|e| distance(me.x, me.y, e.x, e.y) < max)
}

/// `enemy_in_ring`: an enemy at a distance in `[min, max]`.
fn enemy_in_band(me: &Worm, world: &AiWorld, min: f64, max: f64) -> bool {
    enemies(me, world).any(|e| (min..=max).contains(&distance(me.x, me.y, e.x, e.y)))
}

/// `enemy_in_front`: an enemy in `[min, max]` px whose bearing is within
/// `tolerance` degrees of the heading.
fn forward_cone(me: &Worm, world: &AiWorld, tolerance: f64, min: f64, max: f64) -> bool {
    enemies(me, world).any(|e| {
        if !(min..=max).contains(&distance(me.x, me.y, e.x, e.y)) {
            return false;
        }
        let bearing = (e.y - me.y).atan2(e.x - me.x).to_degrees();
        let diff = (bearing - me.heading).rem_euclid(360.0);
        // The original narrows `diff` to f32 on this fold; irrelevant here.
        let diff = if diff > 180.0 { 360.0 - diff } else { diff };
        diff < tolerance
    })
}

/// `enemy_can_be_hit_by_laser`: an enemy in a 10x40 box centred on the worm, either way
/// round.
fn laser_aligned(me: &Worm, world: &AiWorld) -> bool {
    enemies(me, world).any(|e| {
        let (dx, dy) = ((me.x - e.x).abs(), (me.y - e.y).abs());
        (dx < 5.0 && dy < 20.0) || (dx < 20.0 && dy < 5.0)
    })
}

/// `free_to_go`: every map cell along the heading at distances
/// `round(from)..=round(to)` is empty and inside the map. The sample is
/// offset by -1 on both axes.
fn line_clear(worm: &Worm, grid: &Grid, from: f64, to: f64) -> bool {
    let (sin, cos) = worm.heading.to_radians().sin_cos();
    (from.round_ties_even() as i32..=to.round_ties_even() as i32).all(|t| {
        let ix = (cos * t as f64 + worm.x - 1.0).round_ties_even() as i32;
        let iy = (sin * t as f64 + worm.y - 1.0).round_ties_even() as i32;
        (0..GRID_W as i32).contains(&ix)
            && (0..GRID_H as i32).contains(&iy)
            && grid.is_empty(ix, iy)
    })
}

/// `vzdialenost_od_kraja`: within `margin` of the 608x408 map edge.
fn near_border(worm: &Worm, margin: f64) -> bool {
    worm.x < margin || worm.y < margin || worm.x > 608.0 - margin || worm.y > 408.0 - margin
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::bonus::BonusPhase;
    use crate::sim::entities::{Atomic, Bomb, BombState, Digger, Virus};
    use crate::sim::settings::PlayerSetup;

    struct Scene {
        grid: Grid,
        worms: Vec<Worm>,
        entities: Entities,
        bonuses: Vec<BonusSlot>,
        team_mode: bool,
        scale: f64,
    }

    impl Scene {
        fn new() -> Self {
            Self {
                grid: Grid::new(),
                worms: Vec::new(),
                entities: Entities::new(),
                bonuses: Vec::new(),
                team_mode: false,
                scale: 50.0,
            }
        }

        fn add(&mut self, kind: PlayerKind, job: u8, team: u8, x: f64, y: f64, heading: f64) {
            let i = self.worms.len();
            let setup = PlayerSetup::new(kind, job, 0, 0, 0, team);
            let mut worm = Worm::from_setup(i, &setup, 0x00ff00);
            worm.spawn(&mut self.grid, x, y, heading);
            worm.speed = self.scale;
            self.worms.push(worm);
        }

        /// Run the controller of worm 0 at `now`.
        fn step(&mut self, now: f64, rng: &mut DelphiRng) {
            let mut me = self.worms[0].clone();
            let world = AiWorld {
                grid: &self.grid,
                worms: &self.worms,
                entities: &self.entities,
                bonuses: &self.bonuses,
                team_mode: self.team_mode,
                scale: self.scale,
            };
            update_cpu(&mut me, &world, now, rng);
            self.worms[0] = me;
        }

        fn sim(&self, horizon: f64) -> Simulation {
            let world = AiWorld {
                grid: &self.grid,
                worms: &self.worms,
                entities: &self.entities,
                bonuses: &self.bonuses,
                team_mode: self.team_mode,
                scale: self.scale,
            };
            simulate(&self.worms[0], &world, 0.0, horizon)
        }

        fn straight_plan(&mut self, seconds: f64) {
            let ai = &mut self.worms[0].ai;
            ai.plan[0] = PlanEntry {
                dir: 0,
                duration: seconds,
            };
            ai.plan_count = 1;
            ai.plan_start = 0.0;
        }
    }

    fn rng() -> DelphiRng {
        DelphiRng::new(0x1234_5678)
    }

    fn pickable_bonus(kind: BonusType, x: i32, y: i32) -> BonusSlot {
        BonusSlot {
            phase: BonusPhase::Visible,
            kind,
            x,
            y,
            ..BonusSlot::default()
        }
    }

    // --- IQ0 -------------------------------------------------------------

    #[test]
    fn iq0_initial_timers_use_scale_50_and_draw_movement_first() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq0, 1, 0, 100.0, 100.0, 0.0);
        let mut r = rng();
        let mut expected = rng();
        let turn = 5.0 / 50.0 + expected.range(20) as f64 / 100.0;
        let fire = 5.0 / 50.0 + expected.range(20) as f64 / 100.0;

        init_iq0_timers(&mut scene.worms[0], 3.0, &mut r);

        let ai = &scene.worms[0].ai;
        assert_eq!((ai.turn_start, ai.fire_start), (3.0, 3.0));
        assert_eq!(ai.turn_dur, turn);
        assert_eq!(ai.fire_dur, fire);
    }

    #[test]
    fn iq0_turn_burst_and_straight_run_ranges() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq0, 1, 0, 100.0, 100.0, 0.0);
        let mut r = rng();
        let (mut max_turn, mut max_straight) = (0.0_f64, 0.0_f64);
        for k in 0..400 {
            let now = 10.0 + k as f64 * 2.0;
            scene.worms[0].ai.turn_start = now - 1.0;
            scene.worms[0].ai.turn_dur = 0.5;
            scene.step(now, &mut r);
            let ai = &scene.worms[0].ai;
            if ai.turn_phase {
                assert!(ai.left ^ ai.right);
                assert!(ai.turn_dur < 0.10);
                max_turn = max_turn.max(ai.turn_dur);
            } else {
                assert!(!ai.left && !ai.right);
                assert!((0.10..1.0).contains(&ai.turn_dur));
                max_straight = max_straight.max(ai.turn_dur);
            }
        }
        assert!(max_turn > 0.05 && max_straight > 0.5);
    }

    #[test]
    fn iq0_fire_off_phase_lasts_up_to_a_second() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq0, 1, 0, 100.0, 100.0, 0.0);
        let mut r = rng();
        let (mut max_on, mut max_off) = (0.0_f64, 0.0_f64);
        for k in 0..400 {
            let now = 10.0 + k as f64 * 2.0;
            scene.worms[0].ai.fire_start = now - 1.0;
            scene.worms[0].ai.fire_dur = 0.5;
            scene.step(now, &mut r);
            let ai = &scene.worms[0].ai;
            let slot = if ai.fire { &mut max_on } else { &mut max_off };
            *slot = slot.max(ai.fire_dur);
            assert!(ai.fire_dur >= 0.10);
        }
        // On: Random(20) -> < 0.30 s. Off: Random(90) -> up to 0.99 s.
        assert!(max_on < 0.30);
        assert!(max_off > 0.5 && max_off < 1.0);
    }

    #[test]
    fn iq0_has_no_job_overlay() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq0, 6, 0, 100.0, 100.0, 0.0);
        scene.grid.set(104, 99, 1);
        let mut r = rng();
        scene.worms[0].ai.turn_start = 1000.0;
        scene.worms[0].ai.fire_start = 1000.0;
        scene.step(0.0, &mut r);
        let ai = &scene.worms[0].ai;
        assert!(!ai.fire && !ai.latch81);
        assert_eq!(ai.plan_state, 0);
    }

    // --- IQ10 plans ------------------------------------------------------

    #[test]
    fn fixed_catalog_matches_the_decompilation() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 100.0, 100.0, 0.0);
        for (k, steps) in FIXED_PLANS.iter().enumerate() {
            build_fixed_plan(&mut scene.worms[0], k, 3.0);
            let ai = &scene.worms[0].ai;
            assert_eq!(ai.plan_count as usize, steps.len() + 1);
            assert_eq!(ai.plan_start, 3.0);
            assert_eq!(ai.plan[steps.len()], FIXED_TERMINATOR);
            for (entry, &(dir, duration)) in ai.plan.iter().zip(*steps) {
                assert_eq!((entry.dir, entry.duration), (dir, duration));
            }
        }
        assert_eq!(FIXED_PLANS[9], &[(2, 0.3), (1, 0.7)]);
        assert_eq!(FIXED_PLANS[19], &[(1, 0.15)]);
    }

    #[test]
    fn random_plan_shape_and_draw_order() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 100.0, 100.0, 0.0);
        let mut r = rng();
        let mut mirror = rng();
        for _ in 0..300 {
            build_random_plan(&mut scene.worms[0], 1.0, &mut r);
            let ai = &scene.worms[0].ai;
            let count = mirror.range(14) as usize + 1;
            assert_eq!(ai.plan_count as usize, count);
            for entry in &ai.plan[..count] {
                let dir = mirror.range(3) as u8;
                let limit = if dir == 0 { 80 } else { 40 };
                assert_eq!(entry.dir, dir);
                assert_eq!(entry.duration, (mirror.range(limit) + 1) as f64 / 100.0);
            }
        }
    }

    #[test]
    fn active_step_scans_from_the_start_and_skips_on_exact_boundaries() {
        let mut plan = [PlanEntry::STRAIGHT; PLAN_MAX_ENTRIES];
        plan[0] = PlanEntry {
            dir: 1,
            duration: 0.5,
        };
        plan[1] = PlanEntry {
            dir: 2,
            duration: 0.5,
        };
        plan[2] = PlanEntry {
            dir: 0,
            duration: 0.8,
        };
        assert_eq!(active_step(&plan, 3, 0.0, 0.25), Some(0));
        assert_eq!(active_step(&plan, 3, 0.0, 0.5), Some(0));
        assert_eq!(active_step(&plan, 3, 0.0, 0.75), Some(1));
        // t equals the end of step 1: the skip loop passes it by.
        assert_eq!(active_step(&plan, 3, 0.0, 1.0), Some(2));
        assert_eq!(active_step(&plan, 3, 0.0, 1.7), Some(2));
        assert_eq!(active_step(&plan, 3, 0.0, 1.9), None);
    }

    #[test]
    fn replan_keeps_the_winners_count_and_the_best_buffers_tail() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 100.0, 100.0, 0.0);
        // A bonus under the head forces plan 0 (terminator only) and stops
        // the search.
        scene
            .bonuses
            .push(pickable_bonus(BonusType::Cherry, 100, 100));
        let marker = PlanEntry {
            dir: 2,
            duration: 0.33,
        };
        scene.worms[0].ai.plan = [marker; PLAN_MAX_ENTRIES];

        scene.step(0.0, &mut rng());

        let ai = &scene.worms[0].ai;
        assert_eq!(ai.plan_state, 2);
        assert_eq!(ai.plan[0], FIXED_TERMINATOR);
        assert_eq!(ai.plan[1], marker);
        assert_eq!(ai.plan_count, 1, "the winner's own step count (B14)");
        assert_eq!(ai.plan_start, 0.0);
    }

    #[test]
    fn replan_draws_the_random_plans_even_after_the_search_stopped() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 100.0, 100.0, 0.0);
        scene
            .bonuses
            .push(pickable_bonus(BonusType::Cherry, 100, 100));
        let mut r = rng();
        scene.step(0.0, &mut r);

        let mut mirror = rng();
        let mut worm = scene.worms[0].clone();
        for _ in 0..PLAN_RANDOM_COUNT {
            build_random_plan(&mut worm, 0.0, &mut mirror);
        }
        assert_eq!(r.range(1 << 20), mirror.range(1 << 20));
    }

    #[test]
    fn replan_picks_the_first_of_equal_scores() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 300.0, 200.0, 0.0);
        scene.step(0.0, &mut rng());
        // Open field: every plan survives, so the first (terminator only)
        // is kept unless a random plan outlasts it.
        let ai = &scene.worms[0].ai;
        assert_eq!(ai.best_plan[0].dir, ai.plan[0].dir);
        assert_eq!(ai.plan_state, 2);
    }

    #[test]
    fn executing_a_finished_plan_replans() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 300.0, 200.0, 0.0);
        scene.worms[0].ai.plan_state = 2;
        scene.worms[0].ai.left = true;
        scene.straight_plan(1.0);
        let mut r = rng();

        scene.step(0.2, &mut r);
        assert_eq!(scene.worms[0].ai.plan_state, 2);
        assert!(!scene.worms[0].ai.left);

        scene.worms[0].ai.left = true;
        scene.step(1.1, &mut r);
        assert_eq!(scene.worms[0].ai.plan_state, 0);
        assert!(!scene.worms[0].ai.left && !scene.worms[0].ai.right);
    }

    #[test]
    fn executor_steers_by_the_current_step() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 300.0, 200.0, 0.0);
        let ai = &mut scene.worms[0].ai;
        ai.plan[0] = PlanEntry {
            dir: 1,
            duration: 0.3,
        };
        ai.plan[1] = PlanEntry {
            dir: 2,
            duration: 0.3,
        };
        ai.plan[2] = PlanEntry {
            dir: 0,
            duration: 0.8,
        };
        ai.plan_count = 3;
        ai.plan_start = 0.0;
        assert!(execute_plan(&mut scene.worms[0], 0.1));
        assert_eq!(
            (scene.worms[0].ai.left, scene.worms[0].ai.right),
            (true, false)
        );
        assert!(execute_plan(&mut scene.worms[0], 0.4));
        assert_eq!(
            (scene.worms[0].ai.left, scene.worms[0].ai.right),
            (false, true)
        );
        assert!(execute_plan(&mut scene.worms[0], 0.9));
        assert_eq!(
            (scene.worms[0].ai.left, scene.worms[0].ai.right),
            (false, false)
        );
        assert!(!execute_plan(&mut scene.worms[0], 5.0));
    }

    #[test]
    fn busy_state_ends_after_twenty_over_scale_seconds() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 300.0, 200.0, 0.0);
        scene.worms[0].ai.plan_state = 3;
        scene.worms[0].ai.busy_start = 1.0;
        let mut r = rng();
        scene.step(1.39, &mut r);
        assert_eq!(scene.worms[0].ai.plan_state, 3);
        scene.step(1.41, &mut r);
        assert_eq!(scene.worms[0].ai.plan_state, 0);
    }

    // --- simulation ------------------------------------------------------

    #[test]
    fn simulation_scores_survival_and_stops_at_the_bounds() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 600.0, 200.0, 0.0);
        scene.straight_plan(5.0);
        let sim = scene.sim(0.7);
        // 2 px per tick: 602, 604, 606 survive, 608 is out of bounds.
        assert!((sim.score - 0.12).abs() < 1e-9);
        assert!(!sim.reached_horizon);
    }

    #[test]
    fn simulation_runs_past_the_horizon_until_the_plan_ends() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 100.0, 200.0, 0.0);
        scene.straight_plan(2.0);
        let sim = scene.sim(0.7);
        assert!(sim.reached_horizon);
        assert!(sim.score > 1.9 && sim.score < 2.1);
    }

    #[test]
    fn simulation_ignores_map_hits_for_the_first_tenth_of_a_second() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 100.0, 200.0, 0.0);
        scene.straight_plan(2.0);
        // A wall 4 px ahead is reached on tick 2 (0.04 s) and ignored; one
        // 12 px ahead is reached on tick 6 (0.2 s) and kills.
        for y in 198..204 {
            scene.grid.set(104, y, 1);
        }
        let early = scene.sim(0.7);
        assert!(early.score > 1.9);

        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 100.0, 200.0, 0.0);
        scene.straight_plan(2.0);
        for y in 198..204 {
            scene.grid.set(112, y, 1);
        }
        let late = scene.sim(0.7);
        assert!(late.score > 0.15 && late.score < 0.3);
    }

    #[test]
    fn simulation_avoids_enemy_viruses_and_rockets_unless_bonus_immune() {
        let virus = |owner| Virus {
            owner,
            slot: 0,
            x: 110.0,
            y: 200.0,
            base_vx: 0,
            base_vy: 0,
            edge_state: 0,
            timer: 0.0,
            interval: 0.02,
            frame: 0,
            finished: false,
        };
        let build = |owner: usize| {
            let mut scene = Scene::new();
            scene.add(PlayerKind::CpuIq10, 1, 0, 100.0, 200.0, 0.0);
            scene.add(PlayerKind::Human, 1, 0, 500.0, 50.0, 0.0);
            scene.straight_plan(1.0);
            scene.entities.viruses.push(virus(owner));
            scene
        };
        // Within 10 px of the second tick, grace period included.
        let hostile = build(1).sim(0.7);
        assert!(hostile.score < 0.1);
        // Own viruses never count.
        assert!(build(0).sim(0.7).score > 0.9);
        let mut immune = build(1);
        immune.worms[0].anti_virus = true;
        assert!(immune.sim(0.7).score > 0.9);
        // A virus of an inactive worm does not count either.
        let mut gone = build(1);
        gone.worms[1].alive = false;
        assert!(gone.sim(0.7).score > 0.9);
    }

    #[test]
    fn simulation_hazard_radii_and_owner_rules() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 100.0, 200.0, 0.0);
        scene.add(PlayerKind::Human, 1, 0, 500.0, 50.0, 0.0);
        scene.straight_plan(1.0);
        let at = |x: f64| (x, 200.0);

        // Own digger (radius 12) is ignored, another owner's is not.
        scene.entities.diggers.push(Digger {
            owner: 0,
            x: at(105.0).0,
            y: at(105.0).1,
            start_time: None,
            frame: 0,
            finished: false,
        });
        assert!(scene.sim(0.7).score > 0.9);
        scene.entities.diggers[0].owner = 1;
        assert!(scene.sim(0.7).score < 0.1);
        scene.entities.diggers.clear();

        // Bombs have no owner and radius 24: 20 px ahead is hit.
        scene.entities.bombs.push(Bomb {
            x: 120.0,
            y: 200.0,
            state: BombState::Fuse,
            frame: 0,
            start_time: 0.0,
            timer: 0.0,
            started: true,
            finished: false,
        });
        assert!(scene.sim(0.7).score < 0.3);
        scene.entities.bombs.clear();

        // The worm's own atomic bomb counts too (radius 60).
        scene.entities.atomics.push(Atomic {
            owner: 0,
            x: 150.0,
            y: 200.0,
            frame: 200,
            timer: 0.0,
            sprite_dy: 0.0,
            finished: false,
        });
        assert!(scene.sim(0.7).score < 0.3);
    }

    #[test]
    fn simulation_flags_collectable_bonuses_within_six_pixels() {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, 1, 0, 100.0, 200.0, 0.0);
        scene.straight_plan(0.5);
        scene
            .bonuses
            .push(pickable_bonus(BonusType::Poison, 110, 200));
        assert!(!scene.sim(0.7).force);
        scene
            .bonuses
            .push(pickable_bonus(BonusType::Heart, 110, 205));
        assert!(scene.sim(0.7).force);
        scene.bonuses[1].phase = BonusPhase::Beam;
        assert!(!scene.sim(0.7).force);
    }

    // --- job overlay -----------------------------------------------------

    /// IQ10 worm 0 at (100, 100) heading east plus an optional enemy, parked
    /// in the busy state so the planner stays out of the way.
    fn overlay_scene(job: u8, enemy: Option<(f64, f64)>) -> Scene {
        let mut scene = Scene::new();
        scene.add(PlayerKind::CpuIq10, job, 0, 100.0, 100.0, 0.0);
        if let Some((x, y)) = enemy {
            scene.add(PlayerKind::CpuIq0, 1, 0, x, y, 0.0);
        }
        scene.worms[0].ai.plan_state = 3;
        scene.worms[0].ai.busy_start = 1e9;
        scene
    }

    #[test]
    fn line_of_sight_samples_one_cell_up_left_of_the_heading() {
        let mut scene = overlay_scene(5, None);
        // t = 5 samples (104, 99); the reverser looks at distances 3..6.
        scene.grid.set(104, 99, 1);
        scene.step(0.0, &mut rng());
        assert!(scene.worms[0].ai.fire);

        let mut scene = overlay_scene(5, None);
        scene.grid.set(105, 100, 1);
        scene.step(0.0, &mut rng());
        assert!(!scene.worms[0].ai.fire);
    }

    #[test]
    fn line_of_sight_ranges_differ_per_job() {
        // A wall 12 px ahead: seen by 3..16 (killer), not by 3..6 (reverser)
        // or 18..24 (infester).
        for (job, seen) in [(6, true), (7, true), (5, false), (9, false), (12, false)] {
            let mut scene = overlay_scene(job, None);
            scene.grid.set(111, 99, 1);
            scene.step(0.0, &mut rng());
            assert_eq!(scene.worms[0].ai.fire, seen, "job {job}");
        }
        let mut scene = overlay_scene(9, None);
        scene.grid.set(121, 99, 1);
        scene.step(0.0, &mut rng());
        assert!(scene.worms[0].ai.fire);
    }

    #[test]
    fn line_of_sight_outside_the_map_counts_as_blocked() {
        let mut scene = overlay_scene(5, None);
        scene.worms[0].x = 606.0;
        scene.worms[0].y = 200.0;
        scene.step(0.0, &mut rng());
        assert!(scene.worms[0].ai.fire);
    }

    #[test]
    fn reverser_pulses_every_other_frame_and_reacts_to_the_wall() {
        let mut scene = overlay_scene(5, None);
        scene.worms[0].x = 2.0;
        let mut r = rng();
        let mut levels = Vec::new();
        for k in 0..4 {
            scene.step(k as f64 * 0.02, &mut r);
            levels.push(scene.worms[0].ai.fire);
        }
        assert_eq!(levels, [true, false, true, false]);
    }

    #[test]
    fn killer_pulse_enters_the_busy_state_and_clears_steering() {
        let mut scene = overlay_scene(6, Some((130.0, 100.0)));
        scene.worms[0].ai.left = true;
        let mut r = rng();
        scene.step(1.0, &mut r);
        let ai = &scene.worms[0].ai;
        assert!(ai.fire && ai.latch81);
        assert_eq!((ai.plan_state, ai.busy_start), (3, 1.0));
        assert!(!ai.left && !ai.right);

        // The next frame always releases.
        scene.step(1.02, &mut r);
        assert!(!scene.worms[0].ai.fire && !scene.worms[0].ai.latch81);
    }

    #[test]
    fn killer_cone_is_ten_degrees_and_one_to_forty_eight_pixels() {
        for (enemy, hit) in [
            ((130.0, 100.0), true),
            ((130.0, 104.0), true),
            ((130.0, 120.0), false),
            ((160.0, 100.0), false),
            ((70.0, 100.0), false),
        ] {
            let mut scene = overlay_scene(6, Some(enemy));
            scene.step(0.0, &mut rng());
            assert_eq!(scene.worms[0].ai.fire, hit, "enemy at {enemy:?}");
        }
    }

    #[test]
    fn laser_alignment_box_is_five_by_twenty_either_way_round() {
        for (enemy, hit) in [
            ((103.0, 115.0), true),
            ((115.0, 103.0), true),
            ((115.0, 115.0), false),
            ((103.0, 125.0), false),
            ((125.0, 103.0), false),
        ] {
            let mut scene = overlay_scene(7, Some(enemy));
            scene.step(0.0, &mut rng());
            assert_eq!(scene.worms[0].ai.fire, hit, "enemy at {enemy:?}");
        }
    }

    #[test]
    fn stopper_reacts_to_the_atomic_alarm_from_anywhere() {
        let mut scene = overlay_scene(3, Some((400.0, 300.0)));
        scene.step(0.0, &mut rng());
        assert!(!scene.worms[0].ai.fire);

        scene.worms[1].atomic_alarm = true;
        scene.step(0.1, &mut rng());
        let ai = &scene.worms[0].ai;
        assert!(ai.fire && ai.job_latch);
        assert!((ai.job_timer_dur - 0.4).abs() < 1e-12);
    }

    #[test]
    fn latch_jobs_hold_then_release() {
        let mut scene = overlay_scene(2, Some((120.0, 100.0)));
        let mut r = rng();
        scene.step(1.0, &mut r);
        assert!(scene.worms[0].ai.fire);
        scene.step(1.4, &mut r);
        assert!(scene.worms[0].ai.fire);
        scene.step(1.51, &mut r);
        assert!(!scene.worms[0].ai.fire && !scene.worms[0].ai.job_latch);
        // The enemy is still close: the next frame latches again.
        scene.step(1.53, &mut r);
        assert!(scene.worms[0].ai.fire);
    }

    #[test]
    fn infernal_blocked_path_overrides_the_enemy_timer() {
        let mut scene = overlay_scene(17, Some((120.0, 100.0)));
        scene.grid.set(105, 99, 1);
        scene.step(0.0, &mut rng());
        assert!((scene.worms[0].ai.job_timer_dur - 0.1).abs() < 1e-12);

        let mut scene = overlay_scene(17, Some((120.0, 100.0)));
        scene.step(0.0, &mut rng());
        assert!((scene.worms[0].ai.job_timer_dur - 0.8).abs() < 1e-12);
    }

    #[test]
    fn pauser_timers_and_random_draws() {
        // Enemy in range, clear path: (Random(30)/10 + 1) * 50 / scale.
        let mut scene = overlay_scene(19, Some((120.0, 100.0)));
        let mut mirror = rng();
        let draw = mirror.range(30);
        scene.step(0.0, &mut rng());
        let expected = (1.0 + draw as f64 / 10.0) * 50.0 / 50.0;
        assert!((scene.worms[0].ai.job_timer_dur - expected).abs() < 1e-12);

        // Blocked path wins (8 s), but the draw still happens.
        let mut scene = overlay_scene(19, Some((120.0, 100.0)));
        scene.grid.set(105, 99, 1);
        let mut r = rng();
        scene.step(0.0, &mut r);
        assert!((scene.worms[0].ai.job_timer_dur - 8.0).abs() < 1e-12);
        assert_eq!(r.range(1000), {
            let mut m = rng();
            m.range(30);
            m.range(1000)
        });

        // No enemy, blocked path: 8 s without a draw.
        let mut scene = overlay_scene(19, None);
        scene.grid.set(105, 99, 1);
        let mut r = rng();
        scene.step(0.0, &mut r);
        assert!((scene.worms[0].ai.job_timer_dur - 8.0).abs() < 1e-12);
        assert_eq!(r.range(1000), rng().range(1000));
    }

    #[test]
    fn infester_and_controller_pulse_bands() {
        for (job, enemy, hit) in [
            (9, (122.0, 100.0), true),
            (9, (110.0, 100.0), false),
            (9, (140.0, 100.0), false),
            (20, (132.0, 100.0), true),
            (20, (122.0, 100.0), false),
        ] {
            let mut scene = overlay_scene(job, Some(enemy));
            scene.step(0.0, &mut rng());
            assert_eq!(scene.worms[0].ai.fire, hit, "job {job} enemy {enemy:?}");
        }
    }

    #[test]
    fn repeller_burst_draw_order_and_length() {
        let mut scene = overlay_scene(10, Some((120.0, 100.0)));
        let mut r = rng();
        let mut mirror = rng();
        scene.step(0.0, &mut r);
        assert!(scene.worms[0].ai.latch84);
        assert_eq!(
            scene.worms[0].ai.repeller_dur,
            mirror.range(100) as f64 / 100.0
        );

        // Each expiry draws Random(20) for even counts and Random(40) for odd
        // ones; the fourth ends the burst.
        let mut now = 0.0;
        for (count, limit) in [(2, 20), (3, 40), (4, 20)] {
            now += scene.worms[0].ai.repeller_dur + 0.001;
            scene.step(now, &mut r);
            assert_eq!(scene.worms[0].ai.repeller_count, count);
            assert_eq!(
                scene.worms[0].ai.repeller_dur,
                mirror.range(limit) as f64 / 100.0
            );
        }
        assert!(!scene.worms[0].ai.latch84 && !scene.worms[0].ai.fire);
    }

    #[test]
    fn atomic_bomber_waits_out_its_cooldown() {
        let mut scene = overlay_scene(12, Some((120.0, 100.0)));
        let mut r = rng();
        let mut levels = Vec::new();
        for k in 0..4 {
            scene.step(k as f64 * 0.02, &mut r);
            levels.push(scene.worms[0].ai.fire);
        }
        assert_eq!(levels, [true, false, false, false]);
        assert!((scene.worms[0].ai.atomic_dur - 3.0).abs() < 1e-12);
    }

    #[test]
    fn erector_waits_out_its_cooldown() {
        let mut scene = overlay_scene(14, Some((110.0, 100.0)));
        let mut r = rng();
        scene.step(0.0, &mut r);
        assert!(scene.worms[0].ai.fire);
        scene.step(0.02, &mut r);
        assert!(!scene.worms[0].ai.fire);
        scene.step(0.04, &mut r);
        assert!(!scene.worms[0].ai.fire);
        scene.step(1.01, &mut r);
        assert!(!scene.worms[0].ai.erector_cooldown);
        scene.step(1.03, &mut r);
        assert!(scene.worms[0].ai.fire);
    }

    #[test]
    fn toggling_jobs_alternate_every_frame() {
        for job in [8, 11, 13] {
            let mut scene = overlay_scene(job, None);
            let mut r = rng();
            let mut levels = Vec::new();
            for k in 0..4 {
                scene.step(k as f64 * 0.02, &mut r);
                levels.push(scene.worms[0].ai.fire);
            }
            assert_eq!(levels, [true, false, true, false], "job {job}");
        }
    }

    #[test]
    fn planner_speed_is_zero_while_paused() {
        let mut w = Worm::from_setup(
            0,
            &PlayerSetup::new(PlayerKind::CpuIq10, 1, 0, 0, 0, 1),
            0x00ff00,
        );
        w.speed = 50.0;
        assert_eq!(move_speed(&w), 50.0);
        w.paused_by = Some(3);
        assert_eq!(move_speed(&w), 0.0);
    }

    #[test]
    fn teammates_are_not_targets_in_team_mode() {
        let mut scene = overlay_scene(2, Some((120.0, 100.0)));
        scene.team_mode = true;
        scene.worms[0].team = 3;
        scene.worms[1].team = 3;
        scene.step(0.0, &mut rng());
        assert!(!scene.worms[0].ai.fire);
        scene.worms[1].team = 4;
        scene.step(0.0, &mut rng());
        assert!(scene.worms[0].ai.fire);
    }
}
