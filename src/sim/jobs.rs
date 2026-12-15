//! The 20 jobs: costs, activation and per-frame effects.
//!
//! `TForm1.ProcessKeyboard` (input stage) turns the fire key into the one-frame `+0x59`
//! flag and the press/release latches; `TCerv.posun` then runs the job case
//! before the worm moves. Both halves live in [`update`]. Costs follow
//! `analysis/behaviour/06_jobs.md`:
//!
//! * continuous jobs: `mana = max(mana - rate*dt, 1.0)`, effect only while
//!   `mana > 1.0` ([`Worm::drain`]);
//! * flat-cost jobs: `mana -= cost`, act only if `mana >= 1.0` afterwards,
//!   otherwise clamp to 1.0 ([`Worm::try_spend`]); the cost is skipped while the
//!   job's projectile or branch set is still alive.
//!
//! Projectile jobs spawn through `sim::entities`. Every activation also
//! returns a [`JobEvent`] for tests and the activity log.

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
        /// `true` = the viruses home towards the controller's head.
        homing: bool,
    },
    Rocket {
        worm: usize,
        x: f64,
        y: f64,
        angle: f64,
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
const INFERNAL_DEG_PER_S: f64 = 300.0;

const TELEPORT_DISC_RADIUS: f64 = 40.0;

/// Press-sound gate shared by all worms (`DAT_0092d15c/_0092d160` infernal,
/// `0x92d168/16c` erector, `0x92d174/178` thicker). A press plays the sound
/// only while `armed`; playing it disarms the gate for 0.3 s, and the first
/// press after that only re-arms it, so spaced presses alternate.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct SoundGate {
    armed: bool,
    until: f64,
}

impl SoundGate {
    pub const fn new() -> Self {
        Self {
            armed: true,
            until: f64::NEG_INFINITY,
        }
    }

    /// Returns whether the sound plays for a press at `now`.
    fn press(&mut self, now: f64) -> bool {
        // B6: a press re-arms first and then plays, like the bomb and fireball
        // gates (the original re-armed only on a press that played nothing).
        if !self.armed && self.until < now {
            self.armed = true;
        }
        if self.armed {
            self.armed = false;
            self.until = now + 0.3;
            true
        } else {
            if self.until < now {
                self.armed = true;
            }
            false
        }
    }
}

impl Default for SoundGate {
    fn default() -> Self {
        Self::new()
    }
}

/// Indices into [`Game::job_sound_gates`].
const GATE_ERECTOR: usize = 0;
const GATE_INFERNAL: usize = 1;
const GATE_THICKER: usize = 2;

fn press_sound(game: &mut Game, gate: usize, name: &'static str, x: f64) {
    if game.job_sound_gates[gate].press(game.game_time) {
        game.cue_at(name, x);
    }
}

/// Per-frame input stage for all worms (`TForm1.ProcessKeyboard`); in the original it runs
/// at the end of a frame, so its results act on the next frame's movement.
pub fn begin_frame(game: &mut Game, events: &mut Vec<JobEvent>) {
    // Input stage (`TForm1.ProcessKeyboard`): edges, then the press/release latches. All of
    // it sees the mana from before this frame's cost.
    for i in 0..game.worms.len() {
        let w = &mut game.worms[i];
        w.fire_edge = w.active && w.alive && w.fire && !w.fire_prev;
        w.fire_prev = w.fire;
        w.paused_by = None;
        w.speed_multiplier = 1.0;
        w.atomic_alarm = false;
        if !(w.active && w.alive) {
            continue;
        }
        if !w.fire {
            w.infernal_active = false;
            w.thick_growing = false;
        } else if w.fire_edge {
            press_latches(game, i);
        }
    }

    // Stopper victims are flagged in the input stage, before any job runs.
    for stopper in 0..game.worms.len() {
        let w = &game.worms[stopper];
        if w.active && w.alive && w.fire && w.job == Job::Stopper && w.mana > MANA_FLOOR {
            apply_stopper(game, stopper, events);
        }
    }
}

/// The job switch of `TCerv.posun` for one worm; the caller moves it right after,
/// before the next worm's job runs. `dt` is the clamped frame delta used for
/// per-second costs; `global_dt` is the unclamped one the original uses for
/// the infernal angles and the thicker radius.
pub fn run_worm(game: &mut Game, i: usize, dt: f64, global_dt: f64, events: &mut Vec<JobEvent>) {
    if game.worms[i].fire {
        continuous(game, i, dt, global_dt, events);
    }
    if game.worms[i].job == Job::Thicker {
        apply_thicker(game, i, global_dt, events);
    }
    if game.worms[i].fire_edge {
        apply_one_shot(game, i, events);
    }
    if game.worms[i].job == Job::Shooter {
        let (now, speed) = (game.game_time, game.speed);
        let before = game.entities.bullets.len();
        game.entities
            .release_volley_shot(&game.worms[i], now, speed);
        if game.entities.bullets.len() > before {
            let w = &game.worms[i];
            let (x, y, heading) = (w.x, w.y, w.heading);
            crate::sim::entities::carve_muzzle(&mut game.grid, x, y, heading);
        }
    }
}

/// Press-edge actions of `TForm1.ProcessKeyboard`.
fn press_latches(game: &mut Game, i: usize) {
    let (job, wx, heading, has_mana) = {
        let w = &game.worms[i];
        (w.job, w.x, w.heading, w.mana > MANA_FLOOR)
    };
    match job {
        Job::Infernal => {
            // The angles are reset on every press, the flames only shown with mana.
            game.worms[i].flame_angles = [heading; 2];
            game.worms[i].flame_heading = heading;
            if has_mana {
                game.worms[i].infernal_active = true;
                press_sound(game, GATE_INFERNAL, "infernal.mp3", wx);
            }
        }
        _ if !has_mana => {}
        Job::Traveller => game.cue_at("traveller.mp3", wx),
        Job::Speeder => game.cue_at("speeder.mp3", wx),
        Job::Repeller => game.cue_at("repeller.mp3", wx),
        Job::Thicker => {
            game.worms[i].thick_growing = true;
            press_sound(game, GATE_THICKER, "thick.mp3", wx);
        }
        _ => {}
    }
}

/// Stopper: freeze every other worm (not teammates in team mode) for this
/// frame, `pause.mp3` once per press (`TForm1.ProcessKeyboard`).
fn apply_stopper(game: &mut Game, stopper: usize, events: &mut Vec<JobEvent>) {
    let (team, edge, x) = {
        let w = &game.worms[stopper];
        (w.team, w.fire_edge, w.x)
    };
    if edge {
        game.cue_at("pause.mp3", x);
    }
    for target in 0..game.worms.len() {
        let t = &game.worms[target];
        if target == stopper || !(t.active && t.alive) {
            continue;
        }
        if game.mode == MatchMode::TeamDeathmatch && t.team == team {
            continue;
        }
        game.worms[target].paused_by = Some(stopper);
        if edge {
            events.push(JobEvent::Stopped {
                worm: stopper,
                target,
            });
        }
    }
}

/// The held-key part of the job switch (`TCerv.posun, Unit1.pas 1598-1614; 1841-1862`,
/// `1623-1656`, infernal flames `1951-2229`).
fn continuous(game: &mut Game, i: usize, dt: f64, global_dt: f64, events: &mut Vec<JobEvent>) {
    match game.worms[i].job {
        Job::Traveller => game.worms[i].drain(TRAVELLER_MANA_PER_S, dt),
        Job::Stopper => game.worms[i].drain(STOPPER_MANA_PER_S, dt),
        Job::Warper => game.worms[i].drain(WARPER_MANA_PER_S, dt),
        Job::Speeder => {
            let w = &mut game.worms[i];
            w.drain(SPEEDER_MANA_PER_S, dt);
            if w.mana > MANA_FLOOR {
                w.speed_multiplier = 2.0;
            }
        }
        Job::Repeller => {
            game.worms[i].drain(REPELLER_MANA_PER_S, dt);
            if game.worms[i].mana > MANA_FLOOR {
                apply_repeller(game, i, dt, events);
            }
        }
        Job::Infernal => {
            game.worms[i].drain(INFERNAL_MANA_PER_S, dt);
            if game.worms[i].mana <= MANA_FLOOR {
                game.worms[i].infernal_active = false;
            }
        }
        Job::Thicker => {
            game.worms[i].drain(THICKER_MANA_PER_S, dt);
            if game.worms[i].mana <= MANA_FLOOR {
                game.worms[i].thick_growing = false;
            }
        }
        Job::Pauser => {
            let w = &mut game.worms[i];
            w.drain(PAUSER_MANA_PER_S, dt);
            if w.mana > MANA_FLOOR {
                w.paused_by = Some(i);
                if w.fire_edge {
                    events.push(JobEvent::Paused { worm: i });
                }
            }
        }
        _ => {}
    }
    if game.worms[i].job == Job::Infernal && game.worms[i].infernal_active {
        apply_infernal(game, i, global_dt, events);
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
    // `d` is the distance to the pushed point; the push is `dx*1000*dt/d^2`
    // with no cutoff and no `d == 0` guard (inf/NaN at coincident points).
    let shove = |px: f64, py: f64| {
        let (dx, dy) = (px - hx, py - hy);
        let d = (dx * dx + dy * dy).sqrt();
        if d == 0.0 {
            // B3: no push at zero distance instead of inf/NaN.
            return (0.0, 0.0);
        }
        (dx * 1000.0 * dt / (d * d), dy * 1000.0 * dt / (d * d))
    };
    for target in 0..game.worms.len() {
        let t = &mut game.worms[target];
        // A stopper-flagged worm is skipped; a pauser's own freeze is not that flag.
        let stopped = matches!(t.paused_by, Some(by) if by != target);
        if target == worm_index || !(t.active && t.alive) || stopped {
            continue;
        }
        // The original shoves the movement base `+0x20`; here the head is
        // recomputed from `prev` and `x` is read later, so both carry it.
        let (push_x, push_y) = shove(t.prev_x, t.prev_y);
        t.x += push_x;
        t.y += push_y;
        t.prev_x += push_x;
        t.prev_y += push_y;
        for i in 0..crate::sim::worm::BRANCH_COUNT {
            if !t.branch_active[i] {
                continue;
            }
            let (bx, by) = shove(t.branch_x[i], t.branch_y[i]);
            // Only the current point moves (`1853-1858`): the paint then draws a
            // stroke from the old previous point.
            t.branch_x[i] += bx;
            t.branch_y[i] += by;
        }
        events.push(JobEvent::Repelled {
            worm: worm_index,
            target,
            dx: push_x,
            dy: push_y,
        });
    }
}

fn apply_infernal(game: &mut Game, worm_index: usize, global_dt: f64, events: &mut Vec<JobEvent>) {
    let follow = game.settings.infernal_follows_heading;
    let [a, b] = {
        let w = &mut game.worms[worm_index];
        let [a, b] = w.flame_angles;
        // When the flames follow the heading, they also turn by however much
        // the worm turned since the last update, on top of the orbit.
        let turned = if follow {
            w.heading - w.flame_heading
        } else {
            0.0
        };
        w.flame_heading = w.heading;
        w.flame_angles = [
            wrap360(a + turned + INFERNAL_DEG_PER_S * global_dt),
            wrap360(b + turned - INFERNAL_DEG_PER_S * global_dt),
        ];
        w.flame_angles
    };
    let (hx, hy) = {
        let w = &game.worms[worm_index];
        (w.x, w.y)
    };
    let flame = |angle: f64| {
        let rad = angle.to_radians();
        (
            hx + INFERNAL_FLAME_OFFSET * rad.cos(),
            hy + INFERNAL_FLAME_OFFSET * rad.sin(),
        )
    };
    let (ax, ay) = flame(a);
    let (bx, by) = flame(b);

    // Per flame (A then B): erase a 9x9 square, then kill every other worm's
    // head or branches within 6 px. Teams are ignored; the owner's own trail is
    // erased too (`TCerv.posun`).
    for (fx, fy) in [(ax, ay), (bx, by)] {
        clear_square(&mut game.grid, fx, fy, INFERNAL_CLEAR_RADIUS);
        for victim in 0..game.worms.len() {
            let t = &game.worms[victim];
            if victim == worm_index || !(t.active && t.alive) {
                continue;
            }
            let (dx, dy) = (t.prev_x - fx, t.prev_y - fy);
            if dx * dx + dy * dy < INFERNAL_FLAME_DAMAGE * INFERNAL_FLAME_DAMAGE
                && game.worms[victim].kill_or_promote()
            {
                events.push(JobEvent::WormKilled {
                    worm: worm_index,
                    victim,
                    cause: Job::Infernal,
                });
            }
            // Branches are tested even when the head was just killed.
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

/// Thicker: the radius shrinks or grows every frame (`+0x1240`), and a disc is
/// stamped `R` px behind the head while `Round(R) > 1`.
fn apply_thicker(game: &mut Game, worm_index: usize, global_dt: f64, events: &mut Vec<JobEvent>) {
    let w = &mut game.worms[worm_index];
    let step = THICK_RADIUS_RATE * global_dt;
    w.thick_radius = if w.thick_growing {
        (w.thick_radius + step).min(THICK_RADIUS_MAX)
    } else {
        (w.thick_radius - step).max(THICK_RADIUS_MIN)
    };
    let radius = w.thick_radius;
    if radius.round_ties_even() <= 1.0 {
        return;
    }
    let behind = (w.heading + 180.0).to_radians();
    let cx = w.x + radius * behind.cos();
    let cy = w.y + radius * behind.sin();
    let value = w.index as u8;
    let growing = w.thick_growing;

    // The y range ends at `cy + R + 1`, one more than the x range does.
    // B5: all four sides use `+-R` and the distance test shapes the disc (the
    // original's y range ended at `cy + R + 1` and x/y started one inside).
    let x0 = (cx - radius).round_ties_even() as i32;
    let x1 = (cx + radius).round_ties_even() as i32;
    let y0 = (cy - radius).round_ties_even() as i32;
    let y1 = (cy + radius).round_ties_even() as i32;
    for y in y0..=y1 {
        for x in x0..=x1 {
            let dx = x as f64 - cx;
            let dy = y as f64 - cy;
            if (dx * dx + dy * dy).sqrt() < radius {
                game.grid.set(x, y, value);
            }
        }
    }

    if growing {
        events.push(JobEvent::Thick {
            worm: worm_index,
            radius,
            x: cx,
            y: cy,
        });
    }
}

#[inline]
fn wrap360(angle: f64) -> f64 {
    angle.rem_euclid(360.0)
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
                // Played after the swap, so it pans by the new head (`1631`).
                game.cue_at("reverser.mp3", to.0);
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
                    crate::sim::entities::carve_muzzle(&mut game.grid, x, y, heading);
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
                    let o = game.settings.probe_origin();
                    game.entities.spawn_laser(worm_index, x - o, y - o);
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
                    // The seeker picks its target on the first entity update.
                    game.entities.spawn_rocket(worm_index, hx, hy, heading);
                    events.push(JobEvent::Rocket {
                        worm: worm_index,
                        x: hx,
                        y: hy,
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
                    game.worms[worm_index].atomic_alarm = true;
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
            let (ax, ay, hx, hy, value, paid) = {
                let w = &mut game.worms[worm_index];
                let paid = w.try_spend(ERECTOR_COST);
                (w.anchor_x, w.anchor_y, w.x, w.y, w.index as u8, paid)
            };
            if paid {
                erase_trail(&mut game.grid, value);
                draw_wall(&mut game.grid, ax, ay, hx, hy, value);
                press_sound(game, GATE_ERECTOR, "erekcia.mp3", hx);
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
                    crate::sim::entities::carve_muzzle(&mut game.grid, x, y, heading);
                    game.entities.spawn_shooter_volley(
                        worm_index,
                        x,
                        y,
                        heading,
                        game.game_time,
                        game.speed,
                    );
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
                    let homing = !game.entities.toggle_virus_follow(worm_index);
                    events.push(JobEvent::VirusToggle {
                        worm: worm_index,
                        homing,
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

/// Erector wall from the anchor to the head (`erector`): walk the major
/// axis over the rounded endpoints (lowest cell first), interpolate the minor
/// coordinate from the exact head, and stamp `(x,y)`, `(x-1,y)`, `(x-1,y-1)`.
/// Cells are addressed by linear index, so a stamp at `x == 0` lands on the
/// right end of the previous row.
fn draw_wall(grid: &mut Grid, ax: f64, ay: f64, hx: f64, hy: f64, value: u8) {
    use crate::sim::grid::{GRID_LEN, GRID_W};
    if ax == hx && ay == hy {
        return;
    }
    let mut stamp = |x: i32, y: i32| {
        let index = y as i64 * GRID_W as i64 + x as i64;
        for (n, cell) in [index, index - 1, index - GRID_W as i64 - 1]
            .into_iter()
            .enumerate()
        {
            // B4: fixed, a cell left of column 0 is dropped instead of
            // landing on the previous row.
            let cx = x as i64 - i64::from(n > 0);
            if cx < 0 {
                continue;
            }
            if (0..GRID_LEN as i64).contains(&cell) {
                grid.cells_mut()[cell as usize] = value;
            }
        }
    };
    let round = |v: f64| v.round_ties_even() as i32;
    if (ax - hx).abs() > (ay - hy).abs() {
        for x in round(ax.min(hx))..=round(ax.max(hx)) {
            stamp(x, round(hy + (ay - hy) * (x as f64 - hx) / (ax - hx)));
        }
    } else {
        for y in round(ay.min(hy))..=round(ay.max(hy)) {
            stamp(round(hx + (ax - hx) * (y as f64 - hy) / (ay - hy)), y);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::rng::DelphiRng;
    use crate::sim::settings::{PlayerKind, PlayerSetup, Settings};
    use crate::sim::worm::MAX_MANA;

    /// Input stage plus every alive worm's job, without movement.
    fn update(game: &mut Game, dt: f64) -> Vec<JobEvent> {
        update_with(game, dt, dt)
    }

    fn update_with(game: &mut Game, dt: f64, global_dt: f64) -> Vec<JobEvent> {
        let mut events = Vec::new();
        super::begin_frame(game, &mut events);
        for i in 0..game.worms.len() {
            if game.worms[i].active && game.worms[i].alive {
                super::run_worm(game, i, dt, global_dt, &mut events);
            }
        }
        events
    }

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
        // `TForm1.ProcessKeyboard`: the input stage only writes the stop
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
        assert!((game.worms[i].mana - (MAX_MANA - 0.5)).abs() < 1e-9);

        let (mut game, i) = one_worm(19, 300.0, 200.0, 0.0);
        game.worms[i].mana = MANA_FLOOR;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert_eq!(game.worms[i].paused_by, None);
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
        // The previous point stays put (D46), so the paint draws a stroke.
        assert!((game.worms[target].branch_prev_x[0] - 500.0).abs() < 1e-9);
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
        assert!((game.worms[i].thick_radius - 2.0).abs() < 1e-9);
        assert!(game.worms[i].thick_growing);
        // Disc centred 2 px behind the head: (298, 200).
        assert_eq!(game.grid.get(298, 200), i as u8);
        assert_eq!(game.grid.get(298, 199), i as u8);
        assert_eq!(game.grid.get(296, 200), EMPTY);

        // Grow to the 16 px cap.
        for _ in 0..40 {
            update(&mut game, 0.1);
        }
        assert!((game.worms[i].thick_radius - THICK_RADIUS_MAX).abs() < 1e-9);

        // Release: shrink back to 1 and stop painting.
        game.worms[i].fire = false;
        for _ in 0..40 {
            update(&mut game, 0.1);
        }
        assert!((game.worms[i].thick_radius - THICK_RADIUS_MIN).abs() < 1e-9);
        assert!(!game.worms[i].thick_growing);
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
    fn atomic_alarm_is_a_one_frame_pulse() {
        let (mut game, i) = one_worm(12, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert!(game.worms[i].atomic_alarm);
        assert!(game.entities.atomic_active(i));

        update(&mut game, 0.1);
        assert!(!game.worms[i].atomic_alarm);
        assert!(game.entities.atomic_active(i));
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
        assert!(events.iter().any(|e| matches!(
            e,
            JobEvent::Blocked {
                job: Job::Multiplier,
                ..
            }
        )));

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
            .any(|e| matches!(e, JobEvent::VirusToggle { homing: true, .. })));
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
            game.pending_sounds
                .iter()
                .filter(|s| **s == "erekcia.mp3")
                .count(),
            1
        );

        let sounds = |game: &Game| {
            game.pending_sounds
                .iter()
                .filter(|s| **s == "erekcia.mp3")
                .count()
        };
        let press_at = |game: &mut Game, i: usize, now: f64| {
            game.worms[i].mana = MAX_MANA;
            game.worms[i].fire = false;
            update(game, 0.1);
            game.game_time = now;
            game.worms[i].fire = true;
            update(game, 0.1);
        };

        // 0.1 s later: inside the 0.3 s window.
        press_at(&mut game, i, 0.1);
        assert_eq!(sounds(&game), 1);
        // After the window the next press is audible again (B6: the original
        // needed one silent press to re-arm).
        press_at(&mut game, i, 1.0);
        assert_eq!(sounds(&game), 2);
    }

    #[test]
    fn sound_gate_plays_after_the_window() {
        let mut gate = SoundGate::new();
        assert!(gate.press(0.0));
        assert!(!gate.press(0.1));
        assert!(gate.press(0.5));
    }

    #[test]
    fn denied_erector_press_is_silent() {
        let (mut game, i) = one_worm(14, 300.0, 200.0, 0.0);
        game.worms[i].mana = 15.0;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert!(!game.pending_sounds.iter().any(|s| *s == "erekcia.mp3"));
    }

    #[test]
    fn thicker_press_at_the_floor_edge_still_plays_its_sound() {
        // The input stage tests the mana from before this frame's cost.
        let (mut game, i) = one_worm(18, 300.0, 200.0, 0.0);
        game.worms[i].mana = 1.05;
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        assert!(game.pending_sounds.iter().any(|s| *s == "thick.mp3"));
        assert!(!game.worms[i].thick_growing);
    }

    #[test]
    fn continuous_cost_is_a_single_rounded_multiply_add() {
        let mut w = Worm::from_setup(0, &PlayerSetup::new(PlayerKind::Human, 1, 37, 39, 40, 1), 0);
        w.mana = 81.0;
        let dt = 1.0 / 60.0;
        w.drain(35.0, dt);
        assert_eq!(w.mana, 81.0f64 - 35.0 * dt);
        w.mana = 5.0;
        w.drain(50.0, 1.0);
        assert_eq!(w.mana, MANA_FLOOR);
    }

    #[test]
    fn infernal_angles_use_the_unclamped_frame_delta() {
        let (mut game, i) = one_worm(17, 300.0, 200.0, 90.0);
        game.settings.infernal_follows_heading = false;
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        update_with(&mut game, 0.01, 0.2);
        let [a, b] = game.worms[i].flame_angles;
        assert!((a - 150.0).abs() < 1e-9, "{a}");
        assert!((b - 30.0).abs() < 1e-9, "{b}");
    }

    #[test]
    fn infernal_flames_follow_the_heading_by_default() {
        let (mut game, i) = one_worm(17, 300.0, 200.0, 90.0);
        assert!(game.settings.infernal_follows_heading);
        game.worms[i].mana = MAX_MANA;
        hold_fire(&mut game, i);
        update_with(&mut game, 0.01, 0.2);
        // Turn the worm by 40 degrees: the flames turn with it as well.
        game.worms[i].heading += 40.0;
        update_with(&mut game, 0.01, 0.0);
        let [a, b] = game.worms[i].flame_angles;
        assert!((a - 190.0).abs() < 1e-9, "{a}");
        assert!((b - 70.0).abs() < 1e-9, "{b}");
    }

    #[test]
    fn controller_viruses_draw_interval_then_both_velocities_per_virus() {
        let (mut game, i) = one_worm(20, 300.0, 200.0, 0.0);
        game.worms[i].mana = MAX_MANA;
        let mut expect = DelphiRng::new(1234);
        let first = (
            expect.range(5),
            expect.range(200) as i32,
            expect.range(200) as i32,
        );
        hold_fire(&mut game, i);
        update(&mut game, 0.1);
        let v = &game.entities.viruses[0];
        assert_eq!(v.interval, 0.02 + first.0 as f64 / 100.0);
        assert_eq!(v.base_vx, first.1 + 4 - 100);
        assert_eq!(v.base_vy, first.2 + 4 - 100);
    }

    #[test]
    fn erector_wall_interpolates_from_the_exact_head_and_walks_the_rounded_span() {
        let mut grid = crate::sim::grid::Grid::new();
        // |dx| > |dy|: x runs over Round(head)..=Round(anchor), y from the head.
        draw_wall(&mut grid, 20.4, 10.0, 10.0, 12.0, 3);
        assert_eq!(grid.get(10, 12), 3);
        assert_eq!(
            grid.get(20, 10),
            3,
            "y = 12 + (10-12)*(20-10)/10.4 rounds to 10"
        );
        assert_eq!(grid.get(21, 10), EMPTY);
    }

    #[test]
    fn erector_wall_does_not_wrap_to_the_previous_row() {
        let mut grid = crate::sim::grid::Grid::new();
        draw_wall(&mut grid, 0.0, 5.0, 0.0, 2.0, 3);
        assert_eq!(grid.get(607, 4), EMPTY);
        assert_eq!(grid.get(0, 4), 3, "the in-field cell is still stamped");
    }

    #[test]
    fn erector_vertical_brush_uses_the_original_three_cells() {
        // `erector`: both rasteriser branches write `(x,y)`, `(x-1,y)`,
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
        assert!(game.worms[i].thick_growing);

        game.worms[i].mana = MANA_FLOOR;
        update(&mut game, 0.1);
        assert!(!game.worms[i].thick_growing);

        game.worms[i].mana = 50.0;
        update(&mut game, 0.1);
        assert!(
            !game.worms[i].thick_growing,
            "refill resumed growth while held"
        );

        game.worms[i].fire = false;
        update(&mut game, 0.1);
        game.worms[i].fire = true;
        update(&mut game, 0.1);
        assert!(game.worms[i].thick_growing, "new press must restart growth");
    }
}
