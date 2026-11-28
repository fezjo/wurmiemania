//! Job / ability handling for all 20 jobs.
//!
//! The original per-job state lives in `FUN_00897ea8` (job switch / continuous
//! effects and mana costs) and `FUN_008af568` (input edge detection, first-press
//! actions and the stopper/pauser/atomic bookkeeping). This module models the
//! gameplay-visible behaviour with the same costs, timing constants and grid
//! effects.
//!
//! # Mana rule
//!
//! The original subtracts the cost **before** testing whether the ability may
//! trigger:
//!
//! * continuous jobs: `mana = max(mana - rate*dt, 1.0)`, then the effect runs
//!   only while `mana > 1.0`;
//! * flat-cost jobs: `mana -= cost`, then abort (and clamp to `1.0`) if
//!   `mana < 1.0`. [`Worm::try_spend`] implements exactly this quirk.
//!
//! # Fields used as temporary per-job scratch
//!
//! `Worm` has no dedicated fields for the thicker radius or the two infernal
//! flame angles yet. Because a worm only ever has one job, `job_cooldown` and
//! `anchor_angle` are reused as job-local scratch for those two jobs only.
//! Every other job still uses `job_cooldown` as a cooldown. The eventual
//! worm/branch module should replace these with dedicated fields.
//!
//! # Projectiles / entities
//!
//! The one-shot projectile jobs spawn through the existing `sim::entities`
//! module, including its "one in flight" / virus-slot gates. Each successful
//! activation still returns a [`JobEvent`] for the UI, tests or a future
//! event consumer. Multiplier/reproducer branches and the exact per-shot
//! shooter burst remain events only until the worm/branch module grows branch
//! agents.

use crate::sim::grid::{Grid, EMPTY};
use crate::sim::settings::Job;
use crate::sim::worm::{Worm, MANA_FLOOR};
use crate::sim::{Game, MatchMode};

/// A single branch agent spawned by multiplier/reproducer.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Branch {
    pub x: f64,
    pub y: f64,
    pub angle: f64,
}

/// Gameplay-visible result of a job activation.
///
/// Continuous effects that are applied directly to worms/grid (speed, pause,
/// thickness, repeller push, infernal flame) also produce events where that is
/// useful for rendering or tests. Projectile-like jobs only produce an event;
/// the entity module is responsible for instantiating the actual object.
#[derive(Debug, Clone, PartialEq)]
pub enum JobEvent {
    Reversed {
        worm: usize,
        from: (f64, f64),
        to: (f64, f64),
    },
    Fireball {
        worm: usize,
        x: f64,
        y: f64,
        angle: f64,
    },
    Laser {
        worm: usize,
        x: f64,
        y: f64,
        angle: f64,
    },
    Branches {
        worm: usize,
        job: Job,
        branches: [Branch; 5],
    },
    Viruses {
        worm: usize,
        count: usize,
        radius: f64,
        center: (f64, f64),
    },
    VirusToggle {
        worm: usize,
        /// `true` = following the controller, `false` = random movement.
        follow: bool,
    },
    Rocket {
        worm: usize,
        x: f64,
        y: f64,
        angle: f64,
        target: (f64, f64),
    },
    AtomicBomb {
        worm: usize,
        x: f64,
        y: f64,
    },
    Wall {
        worm: usize,
        from: (f64, f64),
        to: (f64, f64),
    },
    Teleported {
        worm: usize,
        from: (f64, f64),
        to: (f64, f64),
        angle: f64,
    },
    ShooterVolley {
        worm: usize,
        x: f64,
        y: f64,
        angle: f64,
        shots: usize,
        interval: f64,
    },
    Repelled {
        worm: usize,
        target: usize,
        dx: f64,
        dy: f64,
    },
    Stopped {
        worm: usize,
        target: usize,
    },
    Paused {
        worm: usize,
    },
    InfernalFlame {
        worm: usize,
        a: f64,
        b: f64,
        ax: f64,
        ay: f64,
        bx: f64,
        by: f64,
    },
    Thick {
        worm: usize,
        radius: f64,
        x: f64,
        y: f64,
    },
    WormKilled {
        worm: usize,
        victim: usize,
        cause: Job,
    },
    /// The action was attempted but the post-subtraction mana check failed.
    Denied {
        worm: usize,
        job: Job,
    },
    /// The job's entity slot was already occupied (fireball in flight, branch
    /// set alive, virus slots full, ...). No mana is spent.
    Blocked {
        worm: usize,
        job: Job,
    },
}

const TRAVELLER_MANA_PER_S: f64 = 50.0;
const SPEEDER_MANA_PER_S: f64 = 35.0;
const STOPPER_MANA_PER_S: f64 = 70.0;
const WARPER_MANA_PER_S: f64 = 50.0;
const REPELLER_MANA_PER_S: f64 = 20.0;
const INFERNAL_MANA_PER_S: f64 = 40.0;
const THICKER_MANA_PER_S: f64 = 10.0;
const PAUSER_MANA_PER_S: f64 = 5.0;

const REVERSER_COST: f64 = 10.0;
const KILLER_COST: f64 = 20.0;
const LASER_COST: f64 = 20.0;
const MULTIPLIER_COST: f64 = 40.0;
const INFESTER_COST: f64 = 80.0;
const ROCKET_COST: f64 = 40.0;
const ATOMIC_COST: f64 = 40.0;
const REPRODUCER_COST: f64 = 40.0;
const ERECTOR_COST: f64 = 20.0;
const TELEPORTER_COST: f64 = 40.0;
const SHOOTER_COST: f64 = 40.0;
const CONTROLLER_BATCH_COST: f64 = 80.0;
const CONTROLLER_TOGGLE_COST: f64 = 40.0;

const THICK_RADIUS_MIN: f64 = 1.0;
const THICK_RADIUS_MAX: f64 = 16.0;
const THICK_RADIUS_RATE: f64 = 10.0;

const INFERNAL_FLAME_OFFSET: f64 = 10.0;
const INFERNAL_FLAME_DAMAGE: f64 = 6.0;
const INFERNAL_CLEAR_RADIUS: i32 = 4;

const TELEPORT_DISC_RADIUS: f64 = 40.0;

/// Advance all jobs for one frame.
///
/// This keeps the old call-site signature (`jobs::update(game, dt)`) and now
/// returns the frame's [`JobEvent`] list. Existing callers may ignore the
/// return value; the future entity/render module can consume it.
///
/// `dt` is the simulation-frame delta. The original passes the clamped local
/// `dt` to per-second costs and the unclamped global `dt` to the infernal angle
/// and thicker radius; the current frame loop only exposes one value, so the
/// same `dt` is used here.
pub fn update(game: &mut Game, dt: f64) -> Vec<JobEvent> {
    let mut events = Vec::new();

    // --- edge detection and per-frame transient state ---------------------
    for worm in &mut game.worms {
        if !worm.active || !worm.alive {
            worm.fire_edge = false;
            worm.left_edge = false;
            worm.right_edge = false;
            worm.fire_prev = false;
            worm.left_prev = false;
            worm.right_prev = false;
            worm.paused_by = None;
            worm.speed_multiplier = 1.0;
            worm.thick = false;
            worm.thick_active = false;
            worm.infernal_active = false;
            worm.pauser_active = false;
            continue;
        }
        worm.fire_edge = worm.fire && !worm.fire_prev;
        worm.left_edge = worm.left && !worm.left_prev;
        worm.right_edge = worm.right && !worm.right_prev;
        worm.fire_prev = worm.fire;
        worm.left_prev = worm.left;
        worm.right_prev = worm.right;
        worm.paused_by = None;
        worm.speed_multiplier = 1.0;
        worm.thick_active = false;
        // Infernal is latched from the press edge (`008af568:377-391`); a
        // mana refill while fire stays held must not re-show the flames.
        if !worm.fire {
            worm.infernal_active = false;
        }
        worm.pauser_active = false;
    }

    // The atomic alarm consumed by the AI is derived from the entity list, so
    // it clears automatically when the bomb finishes.
    for i in 0..game.worms.len() {
        game.worms[i].atomic_armed = game.entities.atomic_active(i);
    }

    // --- stopper bookkeeping (before any update, like the input function) --
    // The original applies these flags in `FUN_008af568`, before the worm
    // update. That means a worm stopped on this frame cannot be pushed by a
    // repeller later in the same frame.
    let mut stoppers: Vec<usize> = Vec::new();
    for i in 0..game.worms.len() {
        let w = &game.worms[i];
        // `008af568:260-318,479-535`: both the press-edge and held-frame
        // stopper blocks are behind `mana > 1.0`. A stopper at the floor must
        // not keep the other worms frozen.
        if w.active && w.alive && w.fire && w.job == Job::Stopper && w.mana > MANA_FLOOR {
            stoppers.push(i);
        }
    }
    for &stopper in &stoppers {
        let (stopper_team, edge) = {
            let w = &game.worms[stopper];
            (w.team, w.fire_edge)
        };
        if edge {
            // One sound per press, regardless of how many targets are hit.
            let sx = game.worms[stopper].x;
            game.cue_at("pause.mp3", sx);
        }
        for target in 0..game.worms.len() {
            if target == stopper {
                continue;
            }
            let (active, same_team, already_paused) = {
                let t = &game.worms[target];
                (
                    t.active && t.alive,
                    t.team == stopper_team,
                    t.paused_by.is_some(),
                )
            };
            if !active {
                continue;
            }
            // Team filtering only applies in team mode.
            if game.mode == MatchMode::TeamDeathmatch && same_team {
                continue;
            }
            if !already_paused {
                game.worms[target].paused_by = Some(stopper);
            }
            if edge {
                events.push(JobEvent::Stopped {
                    worm: stopper,
                    target,
                });
            }
        }
    }

    // --- continuous jobs (fire held) --------------------------------------
    for i in 0..game.worms.len() {
        let active = {
            let w = &game.worms[i];
            w.active && w.alive && w.fire
        };
        if !active {
            continue;
        }
        let (job, pressed) = {
            let w = &game.worms[i];
            (w.job, w.fire_edge && w.mana > MANA_FLOOR)
        };
        if pressed {
            let wx = game.worms[i].x;
            // Input-stage activation sounds (`008af568:226-247,377-419,479-535`).
            match job {
                Job::Traveller => game.cue_at("traveller.mp3", wx),
                Job::Speeder => game.cue_at("speeder.mp3", wx),
                Job::Repeller => game.cue_at("repeller.mp3", wx),
                Job::Infernal => play_debounced(game, 1, "infernal.mp3", wx),
                _ => {}
            }
        }
        match job {
            Job::Traveller => {
                // Pass-through is consumed by `Worm::has_traveller_ghost`.
                drain(&mut game.worms[i], TRAVELLER_MANA_PER_S, dt);
            }
            Job::Speeder => {
                let w = &mut game.worms[i];
                drain(w, SPEEDER_MANA_PER_S, dt);
                // Continuous jobs test `> 1` after the subtraction.
                if w.mana > MANA_FLOOR {
                    w.speed_multiplier = 2.0;
                }
            }
            Job::Stopper => {
                // Stopping itself was applied in the input-semantics pass above.
                drain(&mut game.worms[i], STOPPER_MANA_PER_S, dt);
            }
            Job::Warper => {
                // The actual wrapping is in `Worm::update` (bounds handling).
                drain(&mut game.worms[i], WARPER_MANA_PER_S, dt);
            }
            Job::Repeller => {
                let w = &mut game.worms[i];
                drain(w, REPELLER_MANA_PER_S, dt);
                if w.mana > MANA_FLOOR {
                    apply_repeller(game, i, dt, &mut events);
                }
            }
            Job::Infernal => {
                let w = &mut game.worms[i];
                drain(w, INFERNAL_MANA_PER_S, dt);
                apply_infernal(game, i, dt, &mut events);
            }
            Job::Pauser => {
                let w = &mut game.worms[i];
                drain(w, PAUSER_MANA_PER_S, dt);
                if w.mana > MANA_FLOOR {
                    // The original clears left/right and sets speed to zero.
                    w.paused_by = Some(i);
                    w.pauser_active = true;
                    w.left = false;
                    w.right = false;
                    if w.fire_edge {
                        events.push(JobEvent::Paused { worm: i });
                    }
                }
            }
            // Thicker runs even after fire is released (it shrinks), so it is
            // handled in its own pass below.
            _ => {}
        }
    }

    // --- thicker (grow while held, shrink otherwise) ----------------------
    for i in 0..game.worms.len() {
        if !game.worms[i].active || !game.worms[i].alive || game.worms[i].job != Job::Thicker {
            continue;
        }
        if game.worms[i].fire {
            drain(&mut game.worms[i], THICKER_MANA_PER_S, dt);
        }
        apply_thicker(game, i, dt, &mut events);
    }

    // --- one-shot jobs (rising fire edge only) ----------------------------
    for i in 0..game.worms.len() {
        if !game.worms[i].active || !game.worms[i].alive || !game.worms[i].fire_edge {
            continue;
        }
        apply_one_shot(game, i, &mut events);
    }

    // --- end-of-frame cleanup ---------------------------------------------
    for worm in &mut game.worms {
        if worm.job != Job::Thicker {
            worm.thick = false;
            worm.thick_active = false;
        } else if !worm.thick {
            // `thick` means "growing/holding"; the disc may still be shrinking.
            worm.thick_active = worm.thick_active && worm.job_cooldown > 1.0;
        }

        // `job_cooldown` is free-form scratch for these jobs; do not count it
        // down or the radius/angle state would decay.
        if !matches!(worm.job, Job::Thicker | Job::Infernal) {
            worm.job_cooldown = (worm.job_cooldown - dt).max(0.0);
        }
    }

    // Keep the old user-visible activity log for one-shot launches. Continuous
    // per-frame effects are event-only to avoid flooding the log.
    for event in &events {
        if let Some(text) = one_shot_message(event) {
            game.message(text);
        }
    }

    events
}

#[inline]
fn drain(worm: &mut Worm, per_second: f64, dt: f64) {
    // The original subtracts first and then floors; the ability effect is
    // gated afterwards by `mana > MANA_FLOOR`.
    worm.mana = (worm.mana - per_second * dt).max(MANA_FLOOR);
}

#[inline]
fn wrap360(angle: f64) -> f64 {
    angle.rem_euclid(360.0)
}

/// Global 0.3 s debounce used by the erektor/infernal/thick press sounds
/// (`008af568:396-409,432-450`, `0x8b0054`). Slots are `[erektor, infernal,
/// thick]`.
const JOB_SOUND_DEBOUNCE: f64 = 0.3;

fn play_debounced(game: &mut Game, slot: usize, name: &'static str, x: f64) {
    if game.game_time - game.job_sound_debounce[slot] >= JOB_SOUND_DEBOUNCE {
        game.job_sound_debounce[slot] = game.game_time;
        game.cue_at(name, x);
    }
}

// ---------------------------------------------------------------------------
// Continuous jobs with side effects
// ---------------------------------------------------------------------------

fn apply_repeller(game: &mut Game, worm_index: usize, dt: f64, events: &mut Vec<JobEvent>) {
    let (hx, hy) = {
        let w = &game.worms[worm_index];
        (w.x, w.y)
    };

    for target in 0..game.worms.len() {
        if target == worm_index {
            continue;
        }
        let (active, stopped, px, py) = {
            let t = &game.worms[target];
            (
                t.active && t.alive,
                // `00897ea8:888-906` skips only the stopper flag `+0x72`.
                // A pauser's self-freeze (`+paused_by == target`) is not that
                // flag, so a pauser is still pushed like any other worm.
                matches!(t.paused_by, Some(by) if by != target),
                t.prev_x,
                t.prev_y,
            )
        };
        if !active || stopped {
            continue;
        }

        let dx = px - hx;
        let dy = py - hy;
        let dist_sq = dx * dx + dy * dy;
        // The original has no `d == 0` guard (division by zero -> inf/NaN).
        // Keep the same arithmetic for fidelity.
        let scale = 1000.0 * dt / dist_sq;
        let push_x = dx * scale;
        let push_y = dy * scale;

        let t = &mut game.worms[target];
        // The original shoves `+0x20/+0x28` (the movement base). In this
        // port `worm.update` overwrites `prev_*` from the current position at
        // the start of the next frame, so the current position is what must
        // carry the shove. Update both so a direct inspection also shows it.
        t.x += push_x;
        t.y += push_y;
        t.prev_x += push_x;
        t.prev_y += push_y;
        // The same shove is applied to every active multiplier/reproducer
        // branch, using the branch's own position.
        for i in 0..crate::sim::worm::BRANCH_COUNT {
            if !t.branch_active[i] {
                continue;
            }
            let bdx = t.branch_x[i] - hx;
            let bdy = t.branch_y[i] - hy;
            let bdist = bdx * bdx + bdy * bdy;
            let bscale = 1000.0 * dt / bdist;
            // `00897ea8:925-1030` pushes the branch current position
            // (`+0x208/+0x230`), not its previous paint position.
            // Branch movement also starts from the stored previous point in
            // this port, so shift both the current and previous positions.
            t.branch_x[i] += bdx * bscale;
            t.branch_y[i] += bdy * bscale;
            t.branch_prev_x[i] += bdx * bscale;
            t.branch_prev_y[i] += bdy * bscale;
        }

        events.push(JobEvent::Repelled {
            worm: worm_index,
            target,
            dx: push_x,
            dy: push_y,
        });
    }
}

fn apply_infernal(game: &mut Game, worm_index: usize, dt: f64, events: &mut Vec<JobEvent>) {
    let (fire, fire_edge, heading, mana) = {
        let w = &game.worms[worm_index];
        (w.fire, w.fire_edge, w.heading, w.mana)
    };

    // A new press resets both flame angles to the head angle and shows the
    // flames. The visibility is latched until release or mana exhaustion:
    // `008af568:377-419`, `00897ea8:1631-1634`.
    if fire_edge && mana > MANA_FLOOR {
        let w = &mut game.worms[worm_index];
        w.anchor_angle = wrap360(heading);
        w.job_cooldown = w.anchor_angle;
        w.infernal_active = true;
    }

    if !fire || mana <= MANA_FLOOR {
        game.worms[worm_index].infernal_active = false;
        return;
    }
    // A refill while fire stays held does not re-show the flames; the player
    // must release and press again.
    if !game.worms[worm_index].infernal_active {
        return;
    }

    let (mut a, mut b) = {
        let w = &game.worms[worm_index];
        (w.anchor_angle, w.job_cooldown)
    };
    a = wrap360(a + 300.0 * dt);
    b = wrap360(b - 300.0 * dt);
    {
        let w = &mut game.worms[worm_index];
        w.anchor_angle = a;
        w.job_cooldown = b;
        w.infernal_active = true;
    }

    let (hx, hy) = {
        let w = &game.worms[worm_index];
        (w.x, w.y)
    };
    let ax = hx + INFERNAL_FLAME_OFFSET * a.to_radians().cos();
    let ay = hy + INFERNAL_FLAME_OFFSET * a.to_radians().sin();
    let bx = hx + INFERNAL_FLAME_OFFSET * b.to_radians().cos();
    let by = hy + INFERNAL_FLAME_OFFSET * b.to_radians().sin();

    // `00897ea8:1951-2228`: flame A clear -> flame A kills -> flame B clear
    // -> flame B kills. Each flame erases a 9x9 square and kills other worms
    // (head or branch) within 6 px. Team is not checked; the owner is excluded
    // from the kill but its own trail is still erased.
    for (fx, fy) in [(ax, ay), (bx, by)] {
        clear_square(&mut game.grid, fx, fy, INFERNAL_CLEAR_RADIUS);
        for victim in 0..game.worms.len() {
            if victim == worm_index {
                continue;
            }
            let (active, px, py) = {
                let t = &game.worms[victim];
                (t.active && t.alive, t.prev_x, t.prev_y)
            };
            if !active {
                continue;
            }
            if (px - fx).powi(2) + (py - fy).powi(2) < INFERNAL_FLAME_DAMAGE.powi(2) {
                if game.worms[victim].kill_or_promote() {
                    events.push(JobEvent::WormKilled {
                        worm: worm_index,
                        victim,
                        cause: Job::Infernal,
                    });
                }
            }
            // Branch points are tested even when the head was just killed.
            game.worms[victim].cut_branch_near(fx, fy, INFERNAL_FLAME_DAMAGE);
        }
    }

    events.push(JobEvent::InfernalFlame {
        worm: worm_index,
        a,
        b,
        ax,
        ay,
        bx,
        by,
    });
}

fn apply_thicker(game: &mut Game, worm_index: usize, dt: f64, events: &mut Vec<JobEvent>) {
    let pressed = {
        let w = &game.worms[worm_index];
        w.fire_edge && w.mana > MANA_FLOOR
    };
    if pressed {
        // `008af568:432-450`, global 0.3 s debounce.
        let wx = game.worms[worm_index].x;
        play_debounced(game, 2, "thick.mp3", wx);
    }
    let (cx, cy, radius, value, active, growing) = {
        let w = &mut game.worms[worm_index];
        // `+0x1240` is latched by the input stage: set only on a press edge
        // with mana > 1, cleared on release or when mana hits the floor
        // (`008af568:432-450,556-561`, `00897ea8:1644-1645`). A mana refill
        // while fire stays held must not resume growth.
        if w.fire_edge && w.mana > MANA_FLOOR {
            w.thick = true;
        }
        if !w.fire || w.mana <= MANA_FLOOR {
            w.thick = false;
        }
        let growing = w.thick;

        // `job_cooldown` is job-local scratch for the thick radius.
        let mut radius = if w.job_cooldown.is_finite() {
            w.job_cooldown
        } else {
            THICK_RADIUS_MIN
        }
        .clamp(THICK_RADIUS_MIN, THICK_RADIUS_MAX);

        if growing {
            radius = (radius + THICK_RADIUS_RATE * dt).min(THICK_RADIUS_MAX);
        } else {
            radius = (radius - THICK_RADIUS_RATE * dt).max(THICK_RADIUS_MIN);
        }
        w.job_cooldown = radius;
        w.thick = growing;
        w.thick_active = radius.round_ties_even() > 1.0;

        let angle = (w.heading + 180.0).to_radians();
        let cx = w.x + radius * angle.cos();
        let cy = w.y + radius * angle.sin();
        (cx, cy, radius, w.index as u8, w.thick_active, growing)
    };

    if !active {
        return;
    }

    // Filled disc centred `radius` px behind the head.
    let x0 = (cx - radius + 1.0).round_ties_even() as i32;
    let x1 = (cx + radius - 1.0).round_ties_even() as i32;
    // Original asymmetry: y upper bound is `cy + R + 1`.
    let y0 = (cy - radius + 1.0).round_ties_even() as i32;
    let y1 = (cy + radius + 1.0).round_ties_even() as i32;
    for y in y0..=y1 {
        for x in x0..=x1 {
            let dx = x as f64 - cx;
            let dy = y as f64 - cy;
            if (dx * dx + dy * dy).sqrt() < radius {
                game.grid.set(x, y, value);
            }
        }
    }

    // Only emit the (potentially noisy) event on a press or while growing.
    if growing {
        events.push(JobEvent::Thick {
            worm: worm_index,
            radius,
            x: cx,
            y: cy,
        });
    }
}

// ---------------------------------------------------------------------------
// One-shot jobs
// ---------------------------------------------------------------------------

fn apply_one_shot(game: &mut Game, worm_index: usize, events: &mut Vec<JobEvent>) {
    let job = game.worms[worm_index].job;
    match job {
        Job::Reverser => {
            let w = &mut game.worms[worm_index];
            if w.try_spend(REVERSER_COST) {
                let from = (w.x, w.y);
                w.apply_reverser();
                let to = (w.x, w.y);
                game.cue_at("reverser.mp3", from.0);
                events.push(JobEvent::Reversed {
                    worm: worm_index,
                    from,
                    to,
                });
            } else {
                events.push(JobEvent::Denied {
                    worm: worm_index,
                    job,
                });
            }
        }

        Job::Killer => {
            // One fireball in flight (worm +0x90) costs nothing.
            if game.entities.killer_fireball_active(worm_index) {
                events.push(JobEvent::Blocked {
                    worm: worm_index,
                    job,
                });
            } else {
                let (x, y, heading, paid) = {
                    let w = &mut game.worms[worm_index];
                    let paid = w.try_spend(KILLER_COST);
                    (w.x, w.y, w.heading, paid)
                };
                if paid {
                    let a = heading.to_radians();
                    let sx = x + 7.0 * a.cos();
                    let sy = y + 7.0 * a.sin();
                    game.entities.spawn_fireball(worm_index, sx, sy, heading);
                    events.push(JobEvent::Fireball {
                        worm: worm_index,
                        x: sx,
                        y: sy,
                        angle: heading,
                    });
                } else {
                    events.push(JobEvent::Denied {
                        worm: worm_index,
                        job,
                    });
                }
            }
        }

        Job::LaserShooter => {
            // One laser volley at a time.
            if game.entities.laser_active(worm_index) {
                events.push(JobEvent::Blocked {
                    worm: worm_index,
                    job,
                });
            } else {
                let (x, y, heading, paid) = {
                    let w = &mut game.worms[worm_index];
                    let paid = w.try_spend(LASER_COST);
                    (w.x, w.y, w.heading, paid)
                };
                if paid {
                    game.entities.spawn_laser(worm_index, x, y);
                    events.push(JobEvent::Laser {
                        worm: worm_index,
                        x,
                        y,
                        angle: heading,
                    });
                } else {
                    events.push(JobEvent::Denied {
                        worm: worm_index,
                        job,
                    });
                }
            }
        }

        Job::Multiplier => {
            let w = &mut game.worms[worm_index];
            if w.any_branch_active() {
                // No cost while a branch set is alive.
                events.push(JobEvent::Blocked {
                    worm: worm_index,
                    job,
                });
            } else if w.try_spend(MULTIPLIER_COST) {
                let branches = multiplier_branches(w);
                w.spawn_branches(branch_seeds(&branches));
                let wx = w.x;
                game.cue_at("multiplier.mp3", wx);
                events.push(JobEvent::Branches {
                    worm: worm_index,
                    job,
                    branches,
                });
            } else {
                events.push(JobEvent::Denied {
                    worm: worm_index,
                    job,
                });
            }
        }

        Job::VirusInfester => {
            // Job 9 requires more than 15 free slots among the first 65.
            if game.entities.free_virus_slots(worm_index) > 15 {
                let (x, y, paid) = {
                    let w = &mut game.worms[worm_index];
                    let paid = w.try_spend(INFESTER_COST);
                    (w.x, w.y, paid)
                };
                if paid {
                    game.entities
                        .spawn_viruses(worm_index, x, y, false, &mut game.rng);
                    game.cue_at("viruses.mp3", x);
                    events.push(JobEvent::Viruses {
                        worm: worm_index,
                        count: 16,
                        radius: 24.0,
                        center: (x, y),
                    });
                } else {
                    events.push(JobEvent::Denied {
                        worm: worm_index,
                        job,
                    });
                }
            } else {
                events.push(JobEvent::Blocked {
                    worm: worm_index,
                    job,
                });
            }
        }

        Job::RocketLauncher => {
            if game.entities.rocket_active(worm_index) {
                events.push(JobEvent::Blocked {
                    worm: worm_index,
                    job,
                });
            } else {
                let (hx, hy, heading, paid) = {
                    let w = &mut game.worms[worm_index];
                    let paid = w.try_spend(ROCKET_COST);
                    (w.x, w.y, w.heading, paid)
                };
                if paid {
                    let mut target = (
                        hx + 300.0 * heading.to_radians().cos(),
                        hy + 300.0 * heading.to_radians().sin(),
                    );
                    let mut nearest = 10_000.0;
                    for other in 0..game.worms.len() {
                        if other == worm_index {
                            continue;
                        }
                        let t = &game.worms[other];
                        if !t.active || !t.alive || t.anti_rocket {
                            continue;
                        }
                        let d = ((t.prev_x - hx).powi(2) + (t.prev_y - hy).powi(2)).sqrt();
                        if d < nearest {
                            nearest = d;
                            target = (t.prev_x, t.prev_y);
                        }
                    }
                    let sx = hx + 5.0 * heading.to_radians().cos();
                    let sy = hy + 5.0 * heading.to_radians().sin();
                    game.entities.spawn_rocket(worm_index, hx, hy, heading);
                    events.push(JobEvent::Rocket {
                        worm: worm_index,
                        x: sx,
                        y: sy,
                        angle: heading,
                        target,
                    });
                } else {
                    events.push(JobEvent::Denied {
                        worm: worm_index,
                        job,
                    });
                }
            }
        }

        Job::AtomicBomber => {
            if game.entities.atomic_active(worm_index) {
                events.push(JobEvent::Blocked {
                    worm: worm_index,
                    job,
                });
            } else {
                let (x, y, paid) = {
                    let w = &mut game.worms[worm_index];
                    let paid = w.try_spend(ATOMIC_COST);
                    (w.x, w.y, paid)
                };
                if paid {
                    game.entities.spawn_atomic(worm_index, x, y);
                    game.worms[worm_index].atomic_armed = true;
                    events.push(JobEvent::AtomicBomb {
                        worm: worm_index,
                        x,
                        y,
                    });
                } else {
                    events.push(JobEvent::Denied {
                        worm: worm_index,
                        job,
                    });
                }
            }
        }

        Job::Reproducer => {
            let w = &mut game.worms[worm_index];
            if w.any_branch_active() {
                events.push(JobEvent::Blocked {
                    worm: worm_index,
                    job,
                });
            } else if w.try_spend(REPRODUCER_COST) {
                let branches = reproducer_branches(w);
                w.spawn_branches(branch_seeds(&branches));
                let wx = w.x;
                game.cue_at("multiplier.mp3", wx);
                events.push(JobEvent::Branches {
                    worm: worm_index,
                    job,
                    branches,
                });
            } else {
                events.push(JobEvent::Denied {
                    worm: worm_index,
                    job,
                });
            }
        }

        Job::Erector => {
            // Press-edge sound with the global 0.3 s debounce (`008af568`
            // `erekcia.mp3`).
            if game.worms[worm_index].mana > MANA_FLOOR {
                let wx = game.worms[worm_index].x;
                play_debounced(game, 0, "erekcia.mp3", wx);
            }
            let (ax, ay, hx, hy, value, paid) = {
                let w = &mut game.worms[worm_index];
                let paid = w.try_spend(ERECTOR_COST);
                (w.anchor_x, w.anchor_y, w.x, w.y, w.index as u8, paid)
            };
            if paid {
                erase_trail(&mut game.grid, value);
                draw_wall(&mut game.grid, ax, ay, hx, hy, value);
                events.push(JobEvent::Wall {
                    worm: worm_index,
                    from: (ax, ay),
                    to: (hx, hy),
                });
            } else {
                events.push(JobEvent::Denied {
                    worm: worm_index,
                    job,
                });
            }
        }

        Job::Teleporter => {
            let paid = {
                let w = &mut game.worms[worm_index];
                w.try_spend(TELEPORTER_COST)
            };
            if paid {
                // Exact original ranges: Random(0x224)+30 / Random(0x15c)+30 /
                // Random(0x168).
                let x = game.rng.range(0x224) as f64 + 30.0;
                let y = game.rng.range(0x15c) as f64 + 30.0;
                let angle = game.rng.range(0x168) as f64;
                let from = {
                    let w = &mut game.worms[worm_index];
                    let from = (w.x, w.y);
                    w.x = x;
                    w.y = y;
                    w.prev_x = x;
                    w.prev_y = y;
                    w.heading = angle;
                    w.cell_x = x.round_ties_even() as i32;
                    w.cell_y = y.round_ties_even() as i32;
                    from
                };
                // The original clears a radius-40 disc around the arrival.
                clear_disc(&mut game.grid, x, y, TELEPORT_DISC_RADIUS);
                events.push(JobEvent::Teleported {
                    worm: worm_index,
                    from,
                    to: (x, y),
                    angle,
                });
            } else {
                events.push(JobEvent::Denied {
                    worm: worm_index,
                    job,
                });
            }
        }

        Job::Shooter => {
            // 7-shot burst; busy while a volley or any bullet is alive.
            if game.entities.shooter_active(worm_index) {
                events.push(JobEvent::Blocked {
                    worm: worm_index,
                    job,
                });
            } else {
                let (x, y, heading, speed, paid) = {
                    let w = &mut game.worms[worm_index];
                    let paid = w.try_spend(SHOOTER_COST);
                    (w.x, w.y, w.heading, w.speed, paid)
                };
                if paid {
                    let a = heading.to_radians();
                    game.entities
                        .spawn_shooter_volley(worm_index, x, y, heading);
                    events.push(JobEvent::ShooterVolley {
                        worm: worm_index,
                        x: x + 7.0 * a.cos(),
                        y: y + 7.0 * a.sin(),
                        angle: heading,
                        shots: 7,
                        interval: 11.5 / speed.max(1.0),
                    });
                } else {
                    events.push(JobEvent::Denied {
                        worm: worm_index,
                        job,
                    });
                }
            }
        }

        Job::VirusController => {
            if game.entities.virus_controller_slots_free(worm_index) {
                let (x, y, paid) = {
                    let w = &mut game.worms[worm_index];
                    let paid = w.try_spend(CONTROLLER_BATCH_COST);
                    (w.x, w.y, paid)
                };
                if paid {
                    game.entities
                        .spawn_viruses(worm_index, x, y, true, &mut game.rng);
                    game.cue_at("viruses.mp3", x);
                    events.push(JobEvent::Viruses {
                        worm: worm_index,
                        count: 24,
                        radius: 32.0,
                        center: (x, y),
                    });
                } else {
                    events.push(JobEvent::Denied {
                        worm: worm_index,
                        job,
                    });
                }
            } else {
                let paid = {
                    let w = &mut game.worms[worm_index];
                    w.try_spend(CONTROLLER_TOGGLE_COST)
                };
                if paid {
                    let follow = game.entities.toggle_virus_follow(worm_index);
                    events.push(JobEvent::VirusToggle {
                        worm: worm_index,
                        follow,
                    });
                } else {
                    events.push(JobEvent::Denied {
                        worm: worm_index,
                        job,
                    });
                }
            }
        }

        _ => {}
    }
}

fn branch_seeds(branches: &[Branch; 5]) -> [(f64, f64, f64); 5] {
    std::array::from_fn(|i| (branches[i].x, branches[i].y, branches[i].angle))
}

fn multiplier_branches(w: &Worm) -> [Branch; 5] {
    let a = w.heading.to_radians();
    // All four front branches start 5 px behind the head.
    let bx = w.x - 5.0 * a.cos();
    let by = w.y - 5.0 * a.sin();
    [
        Branch {
            x: bx,
            y: by,
            angle: wrap360(w.heading + 60.0),
        },
        Branch {
            x: bx,
            y: by,
            angle: wrap360(w.heading - 60.0),
        },
        Branch {
            x: bx,
            y: by,
            angle: wrap360(w.heading + 120.0),
        },
        Branch {
            x: bx,
            y: by,
            angle: wrap360(w.heading - 120.0),
        },
        Branch {
            x: w.anchor_x,
            y: w.anchor_y,
            angle: wrap360(w.anchor_angle),
        },
    ]
}

fn reproducer_branches(w: &Worm) -> [Branch; 5] {
    // Four wing branches perpendicular to the heading, two on each side.
    let left_x = (w.heading + 90.0).to_radians().cos();
    let left_y = (w.heading + 90.0).to_radians().sin();
    let right_x = (w.heading - 90.0).to_radians().cos();
    let right_y = (w.heading - 90.0).to_radians().sin();
    [
        Branch {
            x: w.x - 25.0 * left_x,
            y: w.y - 25.0 * left_y,
            angle: wrap360(w.heading),
        },
        Branch {
            x: w.x - 50.0 * left_x,
            y: w.y - 50.0 * left_y,
            angle: wrap360(w.heading),
        },
        Branch {
            x: w.x - 25.0 * right_x,
            y: w.y - 25.0 * right_y,
            angle: wrap360(w.heading),
        },
        Branch {
            x: w.x - 50.0 * right_x,
            y: w.y - 50.0 * right_y,
            angle: wrap360(w.heading),
        },
        Branch {
            x: w.anchor_x,
            y: w.anchor_y,
            angle: wrap360(w.anchor_angle),
        },
    ]
}

// ---------------------------------------------------------------------------
// Grid helpers
// ---------------------------------------------------------------------------

fn clear_square(grid: &mut Grid, px: f64, py: f64, radius: i32) {
    let cx = px.round_ties_even() as i32;
    let cy = py.round_ties_even() as i32;
    // `Grid::set` ignores out-of-bounds writes, which is equivalent to the
    // original clamped loop bounds.
    for y in (cy - radius)..=(cy + radius) {
        for x in (cx - radius)..=(cx + radius) {
            grid.set(x, y, EMPTY);
        }
    }
}

fn clear_disc(grid: &mut Grid, cx: f64, cy: f64, radius: f64) {
    let icx = cx.round_ties_even() as i32;
    let icy = cy.round_ties_even() as i32;
    let ir = radius.round_ties_even() as i32;
    for y in (icy - ir)..=(icy + ir) {
        for x in (icx - ir)..=(icx + ir) {
            let dx = x as f64 - cx;
            let dy = y as f64 - cy;
            if (dx * dx + dy * dy).sqrt() < radius {
                grid.set(x, y, EMPTY);
            }
        }
    }
}

fn erase_trail(grid: &mut Grid, owner: u8) {
    for cell in grid.cells_mut() {
        if *cell == owner {
            *cell = EMPTY;
        }
    }
}

/// Rasterise the erector wall from the anchor to the head with the original
/// 3-cell brush. The major axis is iterated; the minor coordinate is rounded.
fn draw_wall(grid: &mut Grid, x0: f64, y0: f64, x1: f64, y1: f64, value: u8) {
    let ix0 = x0.round_ties_even() as i32;
    let iy0 = y0.round_ties_even() as i32;
    let ix1 = x1.round_ties_even() as i32;
    let iy1 = y1.round_ties_even() as i32;
    let dx = ix1 - ix0;
    let dy = iy1 - iy0;

    if dx.abs() > dy.abs() {
        let step = if dx >= 0 { 1 } else { -1 };
        let mut x = ix0;
        loop {
            let t = if dx == 0 {
                0.0
            } else {
                (x - ix0) as f64 / dx as f64
            };
            let y = (y0 + t * (y1 - y0)).round_ties_even() as i32;
            grid.set(x, y, value);
            grid.set(x - 1, y, value);
            grid.set(x - 1, y - 1, value);
            if x == ix1 {
                break;
            }
            x += step;
        }
    } else {
        let step = if dy >= 0 { 1 } else { -1 };
        let mut y = iy0;
        loop {
            let t = if dy == 0 {
                0.0
            } else {
                (y - iy0) as f64 / dy as f64
            };
            let x = (x0 + t * (x1 - x0)).round_ties_even() as i32;
            // The original writes the same fixed 3-cell brush in both
            // rasteriser branches: `(x,y)`, `(x-1,y)`, `(x-1,y-1)`
            // (`00897528`, offsets 0, -1, -0x261). It also chooses the
            // y-major branch on a tie (`|dx| <= |dy|`).
            grid.set(x, y, value);
            grid.set(x - 1, y, value);
            grid.set(x - 1, y - 1, value);
            if y == iy1 {
                break;
            }
            y += step;
        }
    }
}

fn one_shot_message(event: &JobEvent) -> Option<String> {
    match event {
        JobEvent::Reversed { worm, .. } => Some(format!("worm {worm} reversed")),
        JobEvent::Fireball { worm, .. } => Some(format!("worm {worm} fired a fireball")),
        JobEvent::Laser { worm, .. } => Some(format!("worm {worm} fired lasers")),
        JobEvent::Branches { worm, job, .. } => Some(format!("worm {worm} used {:?}", job)),
        JobEvent::Viruses { worm, count, .. } => {
            Some(format!("worm {worm} released {count} viruses"))
        }
        JobEvent::VirusToggle { worm, follow } => Some(format!(
            "worm {worm} set virus mode to {}",
            if *follow { "follow" } else { "random" }
        )),
        JobEvent::Rocket { worm, .. } => Some(format!("worm {worm} launched a rocket")),
        JobEvent::AtomicBomb { worm, .. } => Some(format!("worm {worm} armed an atomic bomb")),
        JobEvent::Wall { worm, .. } => Some(format!("worm {worm} erected a wall")),
        JobEvent::Teleported { worm, .. } => Some(format!("worm {worm} teleported")),
        JobEvent::ShooterVolley { worm, shots, .. } => {
            Some(format!("worm {worm} started a {shots}-shot volley"))
        }
        _ => None,
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::rng::DelphiRng;
    use crate::sim::settings::{PlayerKind, PlayerSetup, Settings};
    use crate::sim::worm::MAX_MANA;

    fn blank_settings() -> Settings {
        let mut settings = Settings::default();
        for i in 0..crate::sim::MAX_PLAYERS {
            settings.players[i] = PlayerSetup::new(PlayerKind::Off, 0, 0, 0, 0, 1);
        }
        settings.bonuses = false;
        settings
    }

    /// Create a game containing exactly one active worm with `job` at `(x,y)`.
    fn one_worm(job: u8, x: f64, y: f64, heading: f64) -> (Game, usize) {
        let mut settings = blank_settings();
        settings.players[0] = PlayerSetup::new(PlayerKind::Human, job, 37, 39, 40, 1);
        let mut game = Game::new(settings);
        game.grid.clear();
        game.rng = DelphiRng::new(1234);
        game.mode = MatchMode::Deathmatch;
        game.worms[0].spawn(&mut game.grid, x, y, heading);
        (game, 0)
    }

    fn two_worms(job0: u8, job1: u8, team0: u8, team1: u8) -> (Game, usize, usize) {
        let mut settings = blank_settings();
        settings.players[0] = PlayerSetup::new(PlayerKind::Human, job0, 37, 39, 40, team0);
        settings.players[1] = PlayerSetup::new(PlayerKind::Human, job1, 37, 39, 40, team1);
        let mut game = Game::new(settings);
        game.grid.clear();
        game.rng = DelphiRng::new(1234);
        game.mode = MatchMode::Deathmatch;
        game.worms[0].spawn(&mut game.grid, 100.0, 200.0, 0.0);
        game.worms[1].spawn(&mut game.grid, 400.0, 200.0, 180.0);
        (game, 0, 1)
    }

    fn hold_fire(game: &mut Game, index: usize) {
        let w = &mut game.worms[index];
        w.fire = true;
        w.fire_prev = false;
    }

    #[test]
    fn every_job_can_be_activated_without_panicking() {
        for job in 1..=20u8 {
            let (mut game, i) = one_worm(job, 300.0, 200.0, 0.0);
            game.worms[i].mana = MAX_MANA;
            hold_fire(&mut game, i);
            update(&mut game, 0.05);
            assert!(
                game.worms[i].mana >= MANA_FLOOR,
                "job {job} dropped below the mana floor"
            );
            assert!(
                game.worms[i].mana <= MAX_MANA,
                "job {job} gained mana unexpectedly"
            );
        }
    }

    #[test]
    fn continuous_jobs_use_exact_rates_and_floor() {
        // (job, expected mana after 0.1 s from 81)
        let cases = [
            (1u8, 81.0 - 5.0), // traveller 50/s
            (2, 81.0 - 3.5),   // speeder 35/s
            (3, 81.0 - 7.0),   // stopper 70/s
            (4, 81.0 - 5.0),   // warper 50/s
            (10, 81.0 - 2.0),  // repeller 20/s
            (17, 81.0 - 4.0),  // infernal 40/s
            (18, 81.0 - 1.0),  // thicker 10/s
            (19, 81.0 - 0.5),  // pauser 5/s
        ];
        for (job, expected) in cases {
            let (mut game, i) = one_worm(job, 300.0, 200.0, 0.0);
            game.worms[i].mana = MAX_MANA;
            hold_fire(&mut game, i);
            update(&mut game, 0.1);
            assert!(
                (game.worms[i].mana - expected).abs() < 1e-9,
                "job {job}: expected {expected}, got {}",
                game.worms[i].mana
            );
        }
    }

    #[test]
    fn continuous_effects_are_gated_by_mana_above_one() {
        for job in [1u8, 2, 3, 4, 10, 17, 18, 19] {
            let (mut game, i) = one_worm(job, 300.0, 200.0, 0.0);
            game.worms[i].mana = MANA_FLOOR;
            hold_fire(&mut game, i);
            update(&mut game, 0.1);
            assert_eq!(game.worms[i].mana, MANA_FLOOR, "job {job} must floor at 1");
        }

        let (mut game, i) = one_worm(2, 300.0, 200.0, 0.0);
        game.worms[i].mana = MANA_FLOOR;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert_eq!(game.worms[i].speed_multiplier, 1.0);

        let (mut game, i) = one_worm(19, 300.0, 200.0, 0.0);
        game.worms[i].mana = MANA_FLOOR;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert_eq!(game.worms[i].paused_by, None);

        let (mut game, i) = one_worm(17, 300.0, 200.0, 0.0);
        game.worms[i].mana = MANA_FLOOR;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert!(!game.worms[i].infernal_active);
    }

    #[test]
    fn every_job_is_denied_at_the_mana_floor() {
        // Every job pays before it acts; at the floor no job may spawn an
        // entity, change speed or move mana. This is the denied-path matrix
        // missing from the earlier smoke test.
        for job in 1..=20u8 {
            let (mut game, i) = one_worm(job, 300.0, 200.0, 0.0);
            game.worms[i].mana = MANA_FLOOR;
            let counts = |game: &Game| {
                [
                    game.entities.killer_fireballs.len(),
                    game.entities.fireballs.len(),
                    game.entities.bullets.len(),
                    game.entities.shooter_volleys.len(),
                    game.entities.lasers.len(),
                    game.entities.rockets.len(),
                    game.entities.atomics.len(),
                    game.entities.bombs.len(),
                    game.entities.diggers.len(),
                    game.entities.xonixes.len(),
                    game.entities.viruses.len(),
                    game.entities.rips.len(),
                ]
            };
            let before = counts(&game);
            hold_fire(&mut game, i);
            update(&mut game, 0.1);
            assert_eq!(
                game.worms[i].mana, MANA_FLOOR,
                "job {job} spent mana below the floor"
            );
            assert_eq!(counts(&game), before, "job {job} spawned at the floor");
            assert_eq!(
                game.worms[i].speed_multiplier, 1.0,
                "job {job} changed speed at the floor"
            );
            assert!(
                game.pending_sounds.is_empty(),
                "job {job} played an activation cue at the floor"
            );
        }
    }

    #[test]
    fn stopper_reaches_every_index_at_fourteen_players() {
        let mut settings = blank_settings();
        for (index, player) in settings.players.iter_mut().enumerate() {
            *player = PlayerSetup::new(PlayerKind::Human, 6, 37, 39, 40, 1);
            if index == 0 {
                player.job = 3; // stopper
            }
        }
        let mut game = Game::with_seed(settings, 4321);
        game.mode = MatchMode::Deathmatch;
        game.grid.clear();
        for index in 0..crate::sim::MAX_PLAYERS {
            let x = if index % 2 == 0 { 120.0 } else { 480.0 };
            let y = 20.0 + index as f64 * 26.0;
            game.worms[index].spawn(&mut game.grid, x, y, 0.0);
        }
        assert_eq!(game.alive_indices().len(), crate::sim::MAX_PLAYERS);
        game.worms[0].mana = MAX_MANA;
        hold_fire(&mut game, 0);
        update(&mut game, 0.1);
        for index in 1..crate::sim::MAX_PLAYERS {
            assert_eq!(
                game.worms[index].paused_by,
                Some(0),
                "stopper did not reach worm {index}"
            );
        }
    }

    #[test]
    fn speeder_doubles_speed_and_drains_mana() {
        let (mut game, i) = one_worm(2, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert!((game.worms[i].mana - (MAX_MANA - 3.5)).abs() < 1e-9);
        assert_eq!(game.worms[i].speed_multiplier, 2.0);
    }

    #[test]
    fn warper_drains_and_wraps_at_edge() {
        let (mut game, i) = one_worm(4, 604.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        // Movement happens before jobs::update in the real frame loop.
        game.worms[i].update(&mut game.grid, 0.1);
        assert_eq!(game.worms[i].x, 2.0);
        assert!(game.worms[i].alive);
        update(&mut game, 0.1);
        assert!((game.worms[i].mana - (MAX_MANA - 5.0)).abs() < 1e-9);
    }

    #[test]
    fn stopper_pauses_other_worms_and_skips_teammates_in_team_mode() {
        // Deathmatch: every other worm is stopped.
        let (mut game, stopper, target) = two_worms(3, 6, 1, 1);
        game.worms[stopper].mana = MAX_MANA;
        hold_fire(&mut game, stopper);
        update(&mut game, 0.1);
        assert_eq!(game.worms[target].paused_by, Some(stopper));
        assert_eq!(game.worms[stopper].paused_by, None);

        // Team mode, same team: not stopped.
        let (mut game, stopper, target) = two_worms(3, 6, 1, 1);
        game.mode = MatchMode::TeamDeathmatch;
        game.worms[stopper].mana = MAX_MANA;
        hold_fire(&mut game, stopper);
        update(&mut game, 0.1);
        assert_eq!(game.worms[target].paused_by, None);

        // Team mode, different team: stopped.
        let (mut game, stopper, target) = two_worms(3, 6, 1, 2);
        game.mode = MatchMode::TeamDeathmatch;
        game.worms[stopper].mana = MAX_MANA;
        hold_fire(&mut game, stopper);
        update(&mut game, 0.1);
        assert_eq!(game.worms[target].paused_by, Some(stopper));
    }

    #[test]
    fn stopper_stops_pausing_at_mana_floor() {
        // `008af568:260-318,479-535`: the input stage only writes the stop
        // flags while the stopper's own mana is above 1.0.
        let (mut game, stopper, target) = two_worms(3, 6, 1, 2);
        game.worms[stopper].mana = MANA_FLOOR;
        hold_fire(&mut game, stopper);
        update(&mut game, 0.1);
        assert_eq!(game.worms[stopper].mana, MANA_FLOOR);
        assert_eq!(game.worms[target].paused_by, None);

        let (mut game, stopper, target) = two_worms(3, 6, 1, 2);
        game.worms[stopper].mana = MAX_MANA;
        hold_fire(&mut game, stopper);
        update(&mut game, 0.1);
        assert_eq!(game.worms[target].paused_by, Some(stopper));
    }

    #[test]
    fn pauser_pauses_self_only_while_mana_above_floor() {
        let (mut game, i) = one_worm(19, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert_eq!(game.worms[i].paused_by, Some(i));
        assert!(game.worms[i].pauser_active);
        assert!((game.worms[i].mana - (MAX_MANA - 0.5)).abs() < 1e-9);

        let (mut game, i) = one_worm(19, 300.0, 200.0, 0.0);
        game.worms[i].mana = MANA_FLOOR;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert_eq!(game.worms[i].paused_by, None);
        assert!(!game.worms[i].pauser_active);
    }

    #[test]
    fn repeller_pushes_the_target_head_and_branches() {
        let (mut game, i, target) = two_worms(10, 6, 1, 1);
        game.worms[i].x = 300.0;
        game.worms[i].y = 200.0;
        game.worms[target].prev_x = 400.0;
        game.worms[target].prev_y = 200.0;
        game.worms[target].branch_active[0] = true;
        game.worms[target].branch_x[0] = 500.0;
        game.worms[target].branch_y[0] = 200.0;
        game.worms[target].branch_prev_x[0] = 500.0;
        game.worms[target].branch_prev_y[0] = 200.0;
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        // 100 px apart: push = 100 * 1000 * 0.1 / 100^2 = 1 px. The port moves
        // from the current head, so both x and prev must carry the shove.
        assert!((game.worms[target].x - 401.0).abs() < 1e-9);
        assert!((game.worms[target].prev_x - 401.0).abs() < 1e-9);
        assert!((game.worms[target].prev_y - 200.0).abs() < 1e-9);
        // Branch at 200 px: push = 200 * 1000 * 0.1 / 200^2 = 0.5 px.
        assert!((game.worms[target].branch_x[0] - 500.5).abs() < 1e-9);
        assert!((game.worms[target].branch_prev_x[0] - 500.5).abs() < 1e-9);
        assert!((game.worms[i].mana - (MAX_MANA - 2.0)).abs() < 1e-9);
    }

    #[test]
    fn repeller_does_not_push_worms_stopped_on_the_same_frame() {
        // Stopper input flags are applied before the repeller in the original
        // frame order.
        let mut settings = blank_settings();
        settings.players[0] = PlayerSetup::new(PlayerKind::Human, 3, 37, 39, 40, 1);
        settings.players[1] = PlayerSetup::new(PlayerKind::Human, 10, 37, 39, 40, 1);
        settings.players[2] = PlayerSetup::new(PlayerKind::Human, 6, 37, 39, 40, 1);
        let mut game = Game::new(settings);
        game.grid.clear();
        game.worms[0].spawn(&mut game.grid, 100.0, 100.0, 0.0);
        game.worms[1].spawn(&mut game.grid, 200.0, 100.0, 0.0);
        game.worms[2].spawn(&mut game.grid, 400.0, 100.0, 0.0);
        game.worms[0].mana = MAX_MANA;
        game.worms[1].mana = MAX_MANA;
        game.worms[2].prev_x = 500.0;
        game.worms[2].prev_y = 100.0;
        game.worms[0].fire = true;
        game.worms[1].fire = true;

        update(&mut game, 0.1);
        assert_eq!(game.worms[2].paused_by, Some(0));
        // The stopper paused the victim before the repeller ran.
        assert!((game.worms[2].prev_x - 500.0).abs() < 1e-9);
        assert!((game.worms[2].prev_y - 100.0).abs() < 1e-9);
    }

    #[test]
    fn thicker_grows_paints_a_disc_and_shrinks() {
        let (mut game, i) = one_worm(18, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);

        // Radius starts at 1 and grows 10 px/s; after 0.1 s R = 2.
        assert!((game.worms[i].job_cooldown - 2.0).abs() < 1e-9);
        assert!(game.worms[i].thick);
        assert!(game.worms[i].thick_active);
        // Disc centred 2 px behind the head: (298, 200).
        assert_eq!(game.grid.get(298, 200), i as u8);
        assert_eq!(game.grid.get(298, 199), i as u8);
        assert_eq!(game.grid.get(296, 200), EMPTY);

        // Grow to the 16 px cap.
        for _ in 0..40 {
            update(&mut game, 0.1);
        }
        assert!((game.worms[i].job_cooldown - THICK_RADIUS_MAX).abs() < 1e-9);

        // Release: shrink back to 1 and stop painting.
        game.worms[i].fire = false;
        for _ in 0..40 {
            update(&mut game, 0.1);
        }
        assert!((game.worms[i].job_cooldown - THICK_RADIUS_MIN).abs() < 1e-9);
        assert!(!game.worms[i].thick);
        assert!(!game.worms[i].thick_active);
    }

    #[test]
    fn infernal_clears_grid_and_kills_nearby_worm() {
        let (mut game, i, victim) = two_worms(17, 6, 1, 1);
        game.worms[i].x = 300.0;
        game.worms[i].y = 200.0;
        game.worms[i].heading = 0.0;
        // A/B start at the heading, then advance by 300 deg/s on this frame.
        // With dt=0.1 the first flame is 30 degrees from the heading.
        let flame_ax = 300.0 + 10.0 * 30.0_f64.to_radians().cos();
        let flame_ay = 200.0 + 10.0 * 30.0_f64.to_radians().sin();
        game.worms[victim].prev_x = flame_ax;
        game.worms[victim].prev_y = flame_ay;
        // A cell inside the 9x9 clear square around that flame.
        game.grid.set(312, 204, 7);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);

        let events = update(&mut game, 0.1);
        assert!((game.worms[i].mana - (MAX_MANA - 4.0)).abs() < 1e-9);
        assert!(!game.worms[victim].alive);
        assert!(game.grid.is_empty(312, 204));
        assert!(events.iter().any(|e| matches!(
            e,
            JobEvent::WormKilled {
                worm,
                victim: v,
                cause: Job::Infernal
            } if *worm == i && *v == victim
        )));
    }

    #[test]
    fn projectile_jobs_are_blocked_while_busy_without_spending() {
        for (job, cost) in [
            (6u8, KILLER_COST),
            (7, LASER_COST),
            (11, ROCKET_COST),
            (12, ATOMIC_COST),
            (16, SHOOTER_COST),
        ] {
            let (mut game, i) = one_worm(job, 300.0, 200.0, 0.0);
            game.worms[i].mana = MAX_MANA;
            hold_fire(&mut game, i);
            let first = update(&mut game, 0.1);
            assert!(first.iter().any(|e| !matches!(e, JobEvent::Denied { .. })));
            assert!(
                (game.worms[i].mana - (MAX_MANA - cost)).abs() < 1e-9,
                "job {job} first use"
            );

            // Release and press again while the entity is still alive.
            game.worms[i].fire = false;
            update(&mut game, 0.1);
            game.worms[i].fire = true;
            let blocked = update(&mut game, 0.1);
            assert!(
                (game.worms[i].mana - (MAX_MANA - cost)).abs() < 1e-9,
                "job {job} charged while busy"
            );
            assert!(blocked.iter().any(|e| matches!(
                e,
                JobEvent::Blocked { job: j, .. } if *j == game.worms[i].job
            )));

            // Once the entity is gone, the next press spends again.
            game.entities.reset();
            game.worms[i].fire = false;
            update(&mut game, 0.1);
            game.worms[i].fire = true;
            update(&mut game, 0.1);
            assert!(
                (game.worms[i].mana - (MAX_MANA - 2.0 * cost)).abs() < 1e-9,
                "job {job} did not fire after the entity was cleared"
            );
        }
    }

    #[test]
    fn atomic_armed_tracks_the_entity_lifecycle() {
        let (mut game, i) = one_worm(12, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert!(game.worms[i].atomic_armed);
        assert!(game.entities.atomic_active(i));

        game.entities.reset();
        game.worms[i].fire = false;
        update(&mut game, 0.1);
        assert!(!game.worms[i].atomic_armed);
    }

    #[test]
    fn one_shot_jobs_only_fire_on_rising_edge() {
        let (mut game, i) = one_worm(6, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);

        let first = update(&mut game, 0.1);
        assert!((game.worms[i].mana - (MAX_MANA - KILLER_COST)).abs() < 1e-9);
        assert_eq!(
            first
                .iter()
                .filter(|e| matches!(e, JobEvent::Fireball { .. }))
                .count(),
            1
        );

        // Holding fire must not repeat the one-shot.
        let second = update(&mut game, 0.1);
        assert!((game.worms[i].mana - (MAX_MANA - KILLER_COST)).abs() < 1e-9);
        assert!(!second
            .iter()
            .any(|e| matches!(e, JobEvent::Fireball { .. })));

        // Release and press again: another shot, once the first fireball is
        // gone (the test does not run the entity simulation).
        game.worms[i].fire = false;
        update(&mut game, 0.1);
        game.entities.reset();
        game.worms[i].fire = true;
        let third = update(&mut game, 0.1);
        assert!((game.worms[i].mana - (MAX_MANA - 2.0 * KILLER_COST)).abs() < 1e-9);
        assert!(third.iter().any(|e| matches!(e, JobEvent::Fireball { .. })));
    }

    #[test]
    fn one_shot_costs_are_subtracted_before_the_mana_check() {
        // 81 -> 61 -> 41 -> 21 -> 1: four uses of a 20-point action.
        let (mut game, i) = one_worm(6, 300.0, 200.0, 0.0);
        game.worms[i].mana = 21.0;
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);
        // 21 - 20 = 1, which is NOT below 1, so the shot fires and leaves 1.
        assert_eq!(game.worms[i].mana, MANA_FLOOR);
        assert!(events
            .iter()
            .any(|e| matches!(e, JobEvent::Fireball { .. })));

        // At exactly 20 the subtraction reaches 0, is clamped to 1, and fails.
        let (mut game, i) = one_worm(6, 300.0, 200.0, 0.0);
        game.worms[i].mana = 20.0;
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);
        assert_eq!(game.worms[i].mana, MANA_FLOOR);
        assert!(!events
            .iter()
            .any(|e| matches!(e, JobEvent::Fireball { .. })));
        assert!(events.iter().any(|e| matches!(e, JobEvent::Denied { .. })));
    }

    #[test]
    fn exactly_one_use_for_an_80_point_action() {
        let (mut game, i) = one_worm(9, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);
        assert_eq!(game.worms[i].mana, MANA_FLOOR);
        assert!(events
            .iter()
            .any(|e| matches!(e, JobEvent::Viruses { count: 16, .. })));

        // Release and press again: mana is already 1, so the batch is denied.
        game.worms[i].fire = false;
        update(&mut game, 0.1);
        game.worms[i].fire = true;
        let events = update(&mut game, 0.1);
        assert!(!events.iter().any(|e| matches!(e, JobEvent::Viruses { .. })));
    }

    #[test]
    fn all_flat_cost_jobs_spend_the_exact_amount() {
        let cases = [
            (5u8, 10.0), // reverser
            (6, 20.0),   // killer
            (7, 20.0),   // laser
            (8, 40.0),   // multiplier
            (9, 80.0),   // infester
            (11, 40.0),  // rocket
            (12, 40.0),  // atomic
            (13, 40.0),  // reproducer
            (14, 20.0),  // erector
            (15, 40.0),  // teleporter
            (16, 40.0),  // shooter
            (20, 80.0),  // controller batch
        ];
        for (job, cost) in cases {
            let (mut game, i) = one_worm(job, 300.0, 200.0, 0.0);
            game.worms[i].mana = MAX_MANA;
            hold_fire(&mut game, i);
            let events = update(&mut game, 0.1);
            assert!(
                (game.worms[i].mana - (MAX_MANA - cost)).abs() < 1e-9,
                "job {job}: expected {}, got {}",
                MAX_MANA - cost,
                game.worms[i].mana
            );
            assert!(
                events.iter().any(|e| !matches!(e, JobEvent::Denied { .. })),
                "job {job} produced no effect event"
            );
        }
    }

    #[test]
    fn reverser_swaps_head_and_anchor_and_uses_try_spend() {
        let (mut game, i) = one_worm(5, 100.0, 100.0, 0.0);
        {
            let w = &mut game.worms[i];
            w.mana = MAX_MANA;
            w.anchor_x = 50.0;
            w.anchor_y = 60.0;
            w.anchor_angle = 180.0;
            w.x = 100.0;
            w.y = 100.0;
            w.heading = 0.0;
        }
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);

        let w = &game.worms[i];
        assert_eq!(w.mana, MAX_MANA - REVERSER_COST);
        assert_eq!((w.x, w.y), (50.0, 60.0));
        assert_eq!(w.heading, 180.0);
        assert_eq!((w.anchor_x, w.anchor_y), (100.0, 100.0));
        assert_eq!(w.anchor_angle, 0.0);
        assert!(events
            .iter()
            .any(|e| matches!(e, JobEvent::Reversed { .. })));

        // Not enough mana: 5 - 10 < 1 -> clamp, no swap.
        let (mut game, i) = one_worm(5, 100.0, 100.0, 0.0);
        game.worms[i].mana = 5.0;
        game.worms[i].anchor_x = 50.0;
        game.worms[i].anchor_y = 60.0;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert_eq!(game.worms[i].mana, MANA_FLOOR);
        assert_eq!((game.worms[i].x, game.worms[i].y), (100.0, 100.0));
    }

    #[test]
    fn multiplier_and_reproducer_emit_five_branch_agents() {
        let (mut game, i) = one_worm(8, 300.0, 200.0, 0.0);
        // Move the anchor behind the head so the anchor branch's backward
        // look-ahead does not run into the four head branches' first paint.
        game.worms[i].anchor_x = 250.0;
        game.worms[i].anchor_y = 200.0;
        game.worms[i].anchor_angle = 180.0;
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);
        assert_eq!(game.worms[i].mana, MAX_MANA - MULTIPLIER_COST);
        let branches = events
            .iter()
            .find_map(|e| match e {
                JobEvent::Branches { branches, .. } => Some(*branches),
                _ => None,
            })
            .expect("multiplier branch event");
        assert!((branches[0].x - 295.0).abs() < 1e-9);
        assert!((branches[0].y - 200.0).abs() < 1e-9);
        // b0 is H+60, b1 H-60, b2 H+120, b3 H-120.
        assert_eq!(branches[0].angle, 60.0);
        assert_eq!(branches[1].angle, 300.0);
        assert_eq!(branches[2].angle, 120.0);
        assert_eq!(branches[3].angle, 240.0);
        assert!(game.worms[i].any_branch_active());

        // Regression: the old port gave b0 the parent heading, so it ran down
        // its own freshly painted trail and died on the +3 px look-ahead. The
        // original uses H+60; all five branches must survive normal flight.
        for _ in 0..20 {
            game.worms[i].fire = false;
            game.worms[i].update(&mut game.grid, 0.016);
        }
        assert_eq!(
            game.worms[i].branch_active.iter().filter(|&&a| a).count(),
            5,
            "multiplier branches died on their own trail"
        );

        // While the branch set is alive the original charges nothing and
        // refuses to create another set.
        let mana = game.worms[i].mana;
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);
        assert_eq!(game.worms[i].mana, mana);
        assert!(events
            .iter()
            .any(|e| matches!(e, JobEvent::Blocked { job: Job::Multiplier, .. })));

        let (mut game, i) = one_worm(13, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);
        assert_eq!(game.worms[i].mana, MAX_MANA - REPRODUCER_COST);
        assert!(events.iter().any(|e| matches!(
            e,
            JobEvent::Branches {
                job: Job::Reproducer,
                ..
            }
        )));
    }

    /// Regression for "one reproducer branch dies right after spawning":
    /// launch the multiplier (job 8) and reproducer (job 13) from many
    /// headings, including non-axis-aligned and fractional ones, and require
    /// every branch to survive a second of normal flight in an open field.
    #[test]
    fn multiplier_and_reproducer_branches_survive_every_heading() {
        for job in [8u8, 13u8] {
            let mut failures = Vec::new();
            let mut heading = 0.0f64;
            while heading < 360.0 {
                let (mut game, i) = one_worm(job, 300.0, 200.0, heading);
                let back = (heading + 180.0).to_radians();
                // The fifth branch seeds from the anchor: park it behind the
                // head, heading away from it, as in the existing test.
                game.worms[i].anchor_x = 300.0 + 50.0 * back.cos();
                game.worms[i].anchor_y = 200.0 + 50.0 * back.sin();
                game.worms[i].anchor_angle = (heading + 180.0).rem_euclid(360.0);
                game.worms[i].mana = MAX_MANA;
                hold_fire(&mut game, i);
                update(&mut game, 0.1);
                let created = game.worms[i].branch_active.iter().filter(|&&a| a).count();
                for _ in 0..60 {
                    game.worms[i].fire = false;
                    game.worms[i].update(&mut game.grid, 0.016);
                }
                let alive = game.worms[i].branch_active.iter().filter(|&&a| a).count();
                if created != 5 || alive != 5 || !game.worms[i].alive {
                    failures.push((heading, created, alive));
                }
                heading += 7.5;
            }
            assert!(
                failures.is_empty(),
                "job {job}: (heading, created, alive) = {failures:?}"
            );
        }
    }

    #[test]
    fn rocket_targets_nearest_other_worm() {
        let (mut game, i, other) = two_worms(11, 6, 1, 1);
        game.worms[i].x = 100.0;
        game.worms[i].y = 100.0;
        game.worms[i].heading = 0.0;
        game.worms[other].prev_x = 250.0;
        game.worms[other].prev_y = 100.0;
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);
        let rocket = events
            .iter()
            .find_map(|e| match e {
                JobEvent::Rocket { target, .. } => Some(*target),
                _ => None,
            })
            .expect("rocket event");
        assert_eq!(rocket, (250.0, 100.0));
    }

    #[test]
    fn teleporter_uses_exact_ranges_and_clears_a_disc() {
        let (mut game, i) = one_worm(15, 300.0, 200.0, 0.0);
        game.grid.cells_mut().fill(7);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);

        let w = &game.worms[i];
        assert_eq!(w.mana, MAX_MANA - TELEPORTER_COST);
        assert!((30.0..=577.0).contains(&w.x));
        assert!((30.0..=377.0).contains(&w.y));
        assert!((0.0..=359.0).contains(&w.heading));
        assert_eq!(w.prev_x, w.x);
        assert_eq!(w.prev_y, w.y);

        // The arrival cell is inside the cleared radius-40 disc.
        let cx = w.x.round_ties_even() as i32;
        let cy = w.y.round_ties_even() as i32;
        assert!(game.grid.is_empty(cx, cy));
        // Far away the pre-filled value remains.
        assert_eq!(game.grid.get(1, 1), 7);
        assert!(events
            .iter()
            .any(|e| matches!(e, JobEvent::Teleported { .. })));
    }

    #[test]
    fn erector_erases_its_trail_and_draws_a_wall() {
        let (mut game, i) = one_worm(14, 300.0, 200.0, 0.0);
        game.grid.cells_mut().fill(i as u8);
        game.worms[i].anchor_x = 250.0;
        game.worms[i].anchor_y = 200.0;
        game.worms[i].x = 300.0;
        game.worms[i].y = 200.0;
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);

        assert_eq!(game.worms[i].mana, MAX_MANA - ERECTOR_COST);
        // Old trail cells are gone.
        assert!(game.grid.is_empty(100, 100));
        // The wall runs from the anchor to the head.
        assert_eq!(game.grid.get(275, 200), i as u8);
        assert_eq!(game.grid.get(275, 199), i as u8);
        assert!(events.iter().any(|e| matches!(e, JobEvent::Wall { .. })));
    }

    #[test]
    fn virus_controller_spawns_a_batch_then_toggles() {
        let (mut game, i) = one_worm(20, 300.0, 200.0, 0.0);
        game.worms[i].mana = 200.0;
        hold_fire(&mut game, i);
        let events = update(&mut game, 0.1);
        assert_eq!(game.worms[i].mana, 200.0 - CONTROLLER_BATCH_COST);
        assert!(events
            .iter()
            .any(|e| matches!(e, JobEvent::Viruses { count: 24, .. })));

        // Release and press again: toggle costs 40.
        game.worms[i].fire = false;
        update(&mut game, 0.1);
        game.worms[i].fire = true;
        let events = update(&mut game, 0.1);
        assert_eq!(
            game.worms[i].mana,
            200.0 - CONTROLLER_BATCH_COST - CONTROLLER_TOGGLE_COST
        );
        assert!(events
            .iter()
            .any(|e| matches!(e, JobEvent::VirusToggle { follow: false, .. })));
    }

    #[test]
    fn virus_infester_respects_free_slots() {
        // 65 slots, 16 per batch, batch allowed only while more than 15 free.
        let (mut game, i) = one_worm(9, 300.0, 200.0, 0.0);
        game.worms[i].mana = 500.0;
        let mut batches = 0;
        for _ in 0..5 {
            game.worms[i].fire = true;
            let events = update(&mut game, 0.1);
            if events
                .iter()
                .any(|e| matches!(e, JobEvent::Viruses { count: 16, .. }))
            {
                batches += 1;
            }
            game.worms[i].fire = false;
            update(&mut game, 0.1);
        }
        assert_eq!(batches, 4);
        // 65 slots; four 16-virus batches leave one free slot, below the
        // `free > 15` gate for a fifth batch.
        assert_eq!(game.entities.free_virus_slots(i), 1);
    }

    #[test]
    fn job_activation_sounds_are_queued_on_the_press_edge() {
        let cases: [(u8, &str); 11] = [
            (1, "traveller.mp3"),
            (2, "speeder.mp3"),
            (3, "pause.mp3"),
            (5, "reverser.mp3"),
            (8, "multiplier.mp3"),
            (9, "viruses.mp3"),
            (10, "repeller.mp3"),
            (13, "multiplier.mp3"),
            (14, "erekcia.mp3"),
            (17, "infernal.mp3"),
            (18, "thick.mp3"),
        ];
        for (job, sound) in cases {
            let (mut game, i) = one_worm(job, 300.0, 200.0, 0.0);
            game.worms[i].mana = MAX_MANA;
            hold_fire(&mut game, i);
            update(&mut game, 0.1);
            assert!(
                game.pending_sounds.iter().any(|s| *s == sound),
                "job {job} did not queue {sound}: {:?}",
                game.pending_sounds
            );
            // Held fire must not repeat a press-edge sound.
            let before = game.pending_sounds.iter().filter(|s| **s == sound).count();
            update(&mut game, 0.1);
            let after = game.pending_sounds.iter().filter(|s| **s == sound).count();
            assert_eq!(after, before, "job {job} repeated {sound} while held");
        }
    }

    #[test]
    fn erektor_sound_uses_the_shared_zero_point_three_second_debounce() {
        let (mut game, i) = one_worm(14, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        game.game_time = 0.0;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert_eq!(
            game.pending_sounds.iter().filter(|s| **s == "erekcia.mp3").count(),
            1
        );

        // Release and press again 0.1 s later: still inside the 0.3 s window.
        game.worms[i].fire = false;
        update(&mut game, 0.1);
        game.game_time = 0.1;
        game.worms[i].fire = true;
        update(&mut game, 0.1);
        assert_eq!(
            game.pending_sounds.iter().filter(|s| **s == "erekcia.mp3").count(),
            1,
            "debounce did not suppress the second press"
        );

        // A press after the window is audible again.
        game.worms[i].fire = false;
        update(&mut game, 0.1);
        game.game_time = 1.0;
        game.worms[i].fire = true;
        update(&mut game, 0.1);
        assert_eq!(
            game.pending_sounds.iter().filter(|s| **s == "erekcia.mp3").count(),
            2
        );
    }

    #[test]
    fn erector_vertical_brush_uses_the_original_three_cells() {
        // `00897528`: both rasteriser branches write `(x,y)`, `(x-1,y)`,
        // `(x-1,y-1)`. The old y-major branch wrote `(x,y-1)` instead, which
        // moves the lower-left cell one row up on a steep wall.
        let mut grid = crate::sim::grid::Grid::new();
        draw_wall(&mut grid, 10.0, 0.0, 11.0, 7.0, 0);
        // Sample at row 3: x is 10, so the correct brush writes (9,3).
        assert_eq!(grid.get(9, 3), 0);
        // The old brush wrote (11,3) instead.
        assert_eq!(grid.get(11, 3), EMPTY);
    }

    #[test]
    fn repeller_still_pushes_a_self_paused_worm() {
        // Job 19's self-freeze is not the stopper flag `+0x72`.
        let (mut game, i, target) = two_worms(10, 19, 1, 2);
        game.worms[i].x = 300.0;
        game.worms[i].y = 200.0;
        game.worms[target].x = 400.0;
        game.worms[target].prev_x = 400.0;
        game.worms[target].prev_y = 200.0;
        game.worms[target].paused_by = Some(target);
        let mut events = Vec::new();
        apply_repeller(&mut game, i, 0.1, &mut events);
        assert!((game.worms[target].prev_x - 401.0).abs() < 1e-9);
        assert_eq!(events.len(), 1);
    }

    #[test]
    fn infernal_stays_hidden_after_a_refill_until_fire_is_pressed_again() {
        let (mut game, i) = one_worm(17, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert!(game.worms[i].infernal_active);

        // Mana floor hides the flames while fire stays held.
        game.worms[i].mana = MANA_FLOOR;
        update(&mut game, 0.1);
        assert!(!game.worms[i].infernal_active);

        // A refill does not re-show them; only a new press does.
        game.worms[i].mana = 50.0;
        update(&mut game, 0.1);
        assert!(!game.worms[i].infernal_active);

        game.worms[i].fire = false;
        update(&mut game, 0.1);
        game.worms[i].fire = true;
        update(&mut game, 0.1);
        assert!(game.worms[i].infernal_active);
    }

    #[test]
    fn thicker_growth_is_latched_until_fire_is_pressed_again() {
        let (mut game, i) = one_worm(18, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert!(game.worms[i].thick);

        game.worms[i].mana = MANA_FLOOR;
        update(&mut game, 0.1);
        assert!(!game.worms[i].thick);

        game.worms[i].mana = 50.0;
        update(&mut game, 0.1);
        assert!(!game.worms[i].thick, "refill resumed growth while held");

        game.worms[i].fire = false;
        update(&mut game, 0.1);
        game.worms[i].fire = true;
        update(&mut game, 0.1);
        assert!(game.worms[i].thick, "new press must restart growth");
    }

}
