//! When the smart CPU presses fire.
//!
//! Escape jobs fire when every manoeuvre dies soon, shot jobs fire on a clear
//! line to an enemy, continuous jobs fire in bursts while an enemy is close.
//! Jobs without a clear benefit for a bot stay idle so mana is not wasted.

use crate::sim::ai::AiWorld;
use crate::sim::entities::{KILLER_FIREBALL_PX_PER_S_AT_50, LASER_KILL_HALF, LASER_PX_PER_S_AT_50};
use crate::sim::grid::{Grid, GRID_H, GRID_W};
use crate::sim::settings::Job;
use crate::sim::worm::{Worm, MANA_FLOOR};

/// What the job logic asks for this decision.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Want {
    Idle,
    /// Keep fire held while the condition lasts.
    Hold,
    /// A one-shot press (edge triggered) followed by a cooldown.
    Pulse,
}

/// Seconds a pulse is held and the pause before the next one.
pub const PULSE_HOLD: f64 = 0.04;
pub fn cooldown(job: Job) -> f64 {
    match job {
        Job::RocketLauncher | Job::AtomicBomber => 2.5,
        Job::VirusInfester | Job::VirusController => 2.0,
        _ => 0.5,
    }
}

/// `offence` false keeps only the defensive uses of the job (escapes,
/// dig-outs, repelling): no shot, weapon or virus at an enemy.
/// `lead` is the fraction of the straight-line intercept time the killer
/// aims at (1.0 straight; below 1 behind it, which hits turning worms: in the
/// shooting range 0.85 raised kills per 100 shots from 28 to 38 on a
/// wandering target and from 54 to 64 on IQ10).
pub fn want_with(me: &Worm, world: &AiWorld, imminent: bool, offence: bool, lead: f64) -> Want {
    let w = want_unchecked(me, world, imminent, offence, lead);
    if w != Want::Idle && world.team_mode && friendly_fire(me, world) {
        Want::Idle
    } else {
        w
    }
}

/// Teammates in the way of what `me`'s job would fire now (H1): nearly all
/// weapons hurt the owner's team too.
fn friendly_fire(me: &Worm, world: &AiWorld) -> bool {
    let mut friends = world
        .worms
        .iter()
        .filter(|o| o.index != me.index && o.active && o.alive && o.team == me.team);
    // On the heading line, where a friend is now or 0.5 s later.
    let on_line = |max: f64, half: f64, o: &Worm| {
        let ve = super::move_speed(o);
        let (s, c) = o.heading.to_radians().sin_cos();
        [0.0, 0.5].iter().any(|&t| {
            let (x, y) = (o.x + c * ve * t, o.y + s * ve * t);
            let d = (x - me.x).hypot(y - me.y);
            if !(2.0..=max).contains(&d) {
                return false;
            }
            let bearing = (y - me.y).atan2(x - me.x).to_degrees();
            let diff = (bearing - me.heading + 540.0).rem_euclid(360.0) - 180.0;
            diff.abs() <= (half / d).min(1.0).asin().to_degrees() + 4.0
        })
    };
    friends.any(|o| {
        let d = dist(me, o);
        match me.job {
            Job::Killer => on_line(270.0, 9.0, o),
            Job::Shooter => on_line(100.0, 9.0, o),
            Job::VirusInfester | Job::VirusController => on_line(80.0, 14.0, o),
            // Axis tips: any friend on my row or column.
            Job::LaserShooter => {
                d < 270.0 && ((o.x - me.x).abs() < 10.0 || (o.y - me.y).abs() < 10.0)
            }
            Job::AtomicBomber => d < 70.0,
            Job::Infernal | Job::Repeller => d < 30.0,
            _ => false,
        }
    })
}

fn rocket_target_far_enough(me: &Worm, world: &AiWorld) -> bool {
    let nearest = enemies(me, world)
        .filter(|e| !e.anti_rocket)
        .map(|e| dist(me, e))
        .fold(f64::INFINITY, f64::min);
    nearest.is_finite() && nearest >= 20.0
}

fn want_unchecked(me: &Worm, world: &AiWorld, imminent: bool, offence: bool, lead: f64) -> Want {
    let mana = me.mana;
    let pulse = |cond: bool, cost: f64| {
        if cond && mana >= cost + MANA_FLOOR {
            Want::Pulse
        } else {
            Want::Idle
        }
    };
    let near = |r: f64| enemy_within(me, world, r);
    match me.job {
        // Traveller and warper are handled every frame by the ghost guard in
        // `mod.rs`, which presses fire only for the frames that need it.
        Job::Reverser => pulse(imminent, 10.0),
        Job::Teleporter => pulse(imminent, 40.0),
        Job::Erector => pulse(imminent || (offence && near(20.0)), 20.0),
        Job::Multiplier | Job::Reproducer => pulse(imminent && !me.any_branch_active(), 40.0),
        Job::AtomicBomber => pulse(imminent, 40.0),
        // A fireball or a volley digs through trails along the heading: when
        // the plan runs out of road, fire and drive on through the gap.
        Job::Killer => pulse((offence && killer_ready(me, world, lead)) || imminent, 20.0),
        Job::Shooter => pulse(
            (offence && shot_ready(me, world, 6.0, 8.0, 90.0)) || imminent,
            40.0,
        ),
        Job::LaserShooter => pulse(offence && laser_ready(me, world), 20.0),
        // The rocket homes and a worm cannot brake: fire as soon as it is
        // ready, at any distance. It homes on the nearest worm that has no
        // anti-rocket, and too close to me it would take me with it.
        Job::RocketLauncher => pulse(offence && rocket_target_far_enough(me, world), 40.0),
        Job::VirusInfester | Job::VirusController => {
            pulse(offence && shot_ready(me, world, 25.0, 20.0, 70.0), 80.0)
        }
        Job::Infernal => hold((imminent || (offence && near(25.0))) && mana > 10.0),
        Job::Repeller => hold(near(35.0) && mana > 10.0),
        // Speeder, stopper, thicker and pauser change speed, freeze or thicken
        // worms in ways the rollouts cannot predict; they stay idle.
        _ => Want::Idle,
    }
}

fn hold(cond: bool) -> Want {
    if cond {
        Want::Hold
    } else {
        Want::Idle
    }
}

fn enemies<'a>(me: &'a Worm, world: &'a AiWorld) -> impl Iterator<Item = &'a Worm> {
    world.worms.iter().filter(move |o| {
        o.index != me.index && o.active && o.alive && (!world.team_mode || o.team != me.team)
    })
}

fn dist(a: &Worm, b: &Worm) -> f64 {
    (a.x - b.x).hypot(a.y - b.y)
}

fn enemy_within(me: &Worm, world: &AiWorld, r: f64) -> bool {
    enemies(me, world).any(|e| dist(me, e) < r)
}

pub fn near_border(me: &Worm, margin: f64) -> bool {
    me.x < margin || me.y < margin || me.x > GRID_W as f64 - margin || me.y > GRID_H as f64 - margin
}

/// An enemy within `tolerance` degrees of the heading at `min..=max` px with
/// no trail in between.
fn shot_ready(me: &Worm, world: &AiWorld, tolerance: f64, min: f64, max: f64) -> bool {
    enemies(me, world).any(|e| {
        let d = dist(me, e);
        if !(min..=max).contains(&d) {
            return false;
        }
        let bearing = (e.y - me.y).atan2(e.x - me.x).to_degrees();
        let diff = (bearing - me.heading).rem_euclid(360.0);
        let diff = if diff > 180.0 { 360.0 - diff } else { diff };
        diff <= tolerance && line_clear(world.grid, me, e)
    })
}

/// Killer fireballs fly straight at `150 * speed / 50` px/s and carve through
/// trails, so the shot only needs the enemy's predicted position: fire when
/// the heading points at the point `lead` of the way to where a fireball
/// would meet an enemy that keeps going straight.
fn killer_ready(me: &Worm, world: &AiWorld, lead: f64) -> bool {
    let vf = KILLER_FIREBALL_PX_PER_S_AT_50 * world.scale / 50.0;
    enemies(me, world).any(|e| {
        let ve = e.speed
            * if e.speed_bonus_active {
                e.speed_bonus_factor
            } else {
                1.0
            }
            * e.speed_multiplier;
        let (esin, ecos) = e.heading.to_radians().sin_cos();
        let (px, py) = (e.x - me.x, e.y - me.y);
        let (vx, vy) = (ve * ecos, ve * esin);
        // |P + V t| = vf t
        let a = vx * vx + vy * vy - vf * vf;
        let b = 2.0 * (px * vx + py * vy);
        let c = px * px + py * py;
        let t = if a.abs() < 1e-9 {
            if b.abs() < 1e-9 {
                return false;
            }
            -c / b
        } else {
            let disc = b * b - 4.0 * a * c;
            if disc < 0.0 {
                return false;
            }
            let r = disc.sqrt();
            let (t1, t2) = ((-b - r) / (2.0 * a), (-b + r) / (2.0 * a));
            let lo = t1.min(t2);
            let hi = t1.max(t2);
            if lo > 0.0 {
                lo
            } else {
                hi
            }
        };
        if !(0.0..=0.9).contains(&t) {
            return false;
        }
        let (ix, iy) = (px + vx * t, py + vy * t);
        let d = ix.hypot(iy);
        if !(8.0..=260.0).contains(&d) {
            return false;
        }
        // Aim behind the straight-line point (toward where the enemy is now):
        // a worm that turns ends up inside a teardrop whose tip is that point.
        let (ax, ay) = (px + vx * t * lead, py + vy * t * lead);
        let bearing = ay.atan2(ax).to_degrees();
        let diff = (bearing - me.heading).rem_euclid(360.0);
        let diff = if diff > 180.0 { 360.0 - diff } else { diff };
        let tolerance = ((5.0 / d).asin().to_degrees() + 1.0).max(2.5);
        diff <= tolerance
    })
}

/// The laser sends a tip along each axis at `100 * speed / 50` px/s that
/// kills inside a small box; the heading does not matter. Fire when an
/// enemy that keeps going straight meets one of the four tips.
fn laser_ready(me: &Worm, world: &AiWorld) -> bool {
    let vl = LASER_PX_PER_S_AT_50 * world.scale / 50.0;
    enemies(me, world).any(|e| {
        let ve = e.speed
            * if e.speed_bonus_active {
                e.speed_bonus_factor
            } else {
                1.0
            }
            * e.speed_multiplier;
        let (esin, ecos) = e.heading.to_radians().sin_cos();
        let (px, py) = (e.x - me.x, e.y - me.y);
        let (vx, vy) = (ve * ecos, ve * esin);
        [(1.0, 0.0), (-1.0, 0.0), (0.0, 1.0), (0.0, -1.0)]
            .iter()
            .any(|&(ux, uy)| {
                // Along the beam: the tip at vl * t meets the enemy at s + sv * t.
                let (s, sv) = (px * ux + py * uy, vx * ux + vy * uy);
                if vl <= sv {
                    return false;
                }
                let t = s / (vl - sv);
                if !(0.0..=1.3).contains(&t) {
                    return false;
                }
                // Across the beam at that moment.
                let across = (py * ux - px * uy) + (vy * ux - vx * uy) * t;
                s >= -2.0 && across.abs() < LASER_KILL_HALF - 1.0
            })
    })
}

/// No occupied cell strictly between the worms along the straight line.
fn line_clear(grid: &Grid, me: &Worm, e: &Worm) -> bool {
    let d = dist(me, e);
    let (ux, uy) = ((e.x - me.x) / d, (e.y - me.y) / d);
    let mut t = 6.0;
    while t < d - 4.0 {
        let (x, y) = (me.x + ux * t, me.y + uy * t);
        if !grid.is_empty(x.round() as i32, y.round() as i32) {
            return false;
        }
        t += 1.0;
    }
    true
}

#[cfg(test)]
mod tests {
    use super::*;

    fn want(me: &Worm, world: &AiWorld, imminent: bool) -> Want {
        want_with(me, world, imminent, true, 0.85)
    }

    use crate::sim::bonus::BonusSlot;
    use crate::sim::entities::Entities;
    use crate::sim::settings::{PlayerKind, PlayerSetup};

    fn scene(job: u8, enemy: (f64, f64)) -> (Grid, Vec<Worm>) {
        let mut grid = Grid::new();
        let mut worms = Vec::new();
        for (i, (x, y, j)) in [(100.0, 200.0, job), (enemy.0, enemy.1, 1)]
            .into_iter()
            .enumerate()
        {
            let mut w = Worm::from_setup(
                i,
                &PlayerSetup::new(PlayerKind::Cpu, j, 0, 0, 0, i as u8 + 1),
                0,
            );
            w.spawn(&mut grid, x, y, 0.0);
            worms.push(w);
        }
        (grid, worms)
    }

    fn ask(grid: &Grid, worms: &[Worm], imminent: bool) -> Want {
        let ents = Entities::new();
        let bonuses: Vec<BonusSlot> = Vec::new();
        let world = AiWorld {
            grid,
            worms,
            entities: &ents,
            bonuses: &bonuses,
            team_mode: false,
            scale: 50.0,
        };
        want(&worms[0], &world, imminent)
    }

    #[test]
    fn killer_leads_the_target_and_shoots_through_trails() {
        // Fireballs fly at 150 px/s and carve through trails: an enemy
        // driving away straight ahead is hit, wall or not.
        let (mut grid, worms) = scene(6, (150.0, 201.0));
        assert_eq!(ask(&grid, &worms, false), Want::Pulse);
        for y in 190..210 {
            grid.set(125, y, 5);
        }
        assert_eq!(ask(&grid, &worms, false), Want::Pulse);
        let (grid, worms) = scene(6, (150.0, 260.0));
        assert_eq!(ask(&grid, &worms, false), Want::Idle, "enemy off the line");
        // A crossing enemy is led: aiming straight at it would miss.
        let (grid, mut worms) = scene(6, (160.0, 150.0));
        worms[1].heading = 90.0;
        assert_eq!(ask(&grid, &worms, false), Want::Idle);
    }

    #[test]
    fn laser_fires_along_a_row_or_column_regardless_of_heading() {
        // Enemy 60 px to the right, level with me and driving along the row.
        let (grid, worms) = scene(7, (160.0, 201.0));
        assert_eq!(ask(&grid, &worms, false), Want::Pulse);
        // Same row but I face the other way: still fires.
        let (grid, mut worms) = scene(7, (160.0, 201.0));
        worms[0].heading = 180.0;
        assert_eq!(ask(&grid, &worms, false), Want::Pulse);
        // Diagonal: no beam gets there.
        let (grid, worms) = scene(7, (160.0, 260.0));
        assert_eq!(ask(&grid, &worms, false), Want::Idle);
    }

    #[test]
    fn shooter_needs_a_clear_line() {
        let (mut grid, worms) = scene(16, (150.0, 201.0));
        assert_eq!(ask(&grid, &worms, false), Want::Pulse);
        for y in 190..210 {
            grid.set(125, y, 5);
        }
        assert_eq!(ask(&grid, &worms, false), Want::Idle);
    }

    #[test]
    fn escape_jobs_fire_only_when_death_is_imminent() {
        for job in [5u8, 15, 8] {
            let (grid, worms) = scene(job, (400.0, 300.0));
            assert_eq!(ask(&grid, &worms, false), Want::Idle, "job {job}");
            assert_ne!(ask(&grid, &worms, true), Want::Idle, "job {job}");
        }
    }

    #[test]
    fn a_teammate_in_the_line_stops_the_shot() {
        let mut grid = Grid::new();
        let mut worms = Vec::new();
        // Me (team 1) facing a foe at 150, a teammate at 130 on the line.
        for (i, (x, y, team)) in [(100.0, 200.0, 1u8), (150.0, 201.0, 2), (130.0, 200.0, 1)]
            .into_iter()
            .enumerate()
        {
            let mut w = Worm::from_setup(
                i,
                &PlayerSetup::new(PlayerKind::Cpu, 6, 0, 0, 0, i as u8 + 1),
                0,
            );
            w.team = team;
            w.spawn(&mut grid, x, y, 0.0);
            worms.push(w);
        }
        let ents = Entities::new();
        let bonuses: Vec<BonusSlot> = Vec::new();
        let ask = |team_mode: bool, worms: &[Worm]| {
            let world = AiWorld {
                grid: &grid,
                worms,
                entities: &ents,
                bonuses: &bonuses,
                team_mode,
                scale: 50.0,
            };
            want(&worms[0], &world, false)
        };
        assert_eq!(ask(true, &worms), Want::Idle, "friend in the line");
        assert_eq!(ask(false, &worms), Want::Pulse, "no teams: fire");
        worms[2].y = 260.0;
        assert_eq!(ask(true, &worms), Want::Pulse, "friend off the line");
    }

    #[test]
    fn rocket_fires_at_any_distance_but_not_point_blank() {
        let (grid, worms) = scene(11, (400.0, 300.0));
        assert_eq!(ask(&grid, &worms, false), Want::Pulse, "far away");
        let (grid, worms) = scene(11, (110.0, 200.0));
        assert_eq!(ask(&grid, &worms, false), Want::Idle, "point blank");
    }

    #[test]
    fn a_defensive_level_keeps_the_escape_but_drops_the_shot() {
        let (grid, worms) = scene(6, (150.0, 201.0));
        let ents = Entities::new();
        let bonuses: Vec<BonusSlot> = Vec::new();
        let world = AiWorld {
            grid: &grid,
            worms: &worms,
            entities: &ents,
            bonuses: &bonuses,
            team_mode: false,
            scale: 50.0,
        };
        let w = |imminent| want_with(&worms[0], &world, imminent, false, 0.85);
        assert_eq!(w(false), Want::Idle, "no offensive shot");
        assert_eq!(w(true), Want::Pulse, "dig out when death is imminent");
    }

    #[test]
    fn no_mana_means_no_shot() {
        let (grid, mut worms) = scene(6, (150.0, 201.0));
        worms[0].mana = MANA_FLOOR;
        assert_eq!(ask(&grid, &worms, false), Want::Idle);
    }
}
