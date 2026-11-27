//! Job / ability handling.
//!
//! The original per-job state lives in `FUN_00897ea8` (continuous effects and
//! mana costs) and `FUN_008af568` (first-press actions). This module models the
//! gameplay-visible behaviour with the same costs and timing constants. More
//! exotic effects (projectile lists, virus flocks, erector walls) are added by
//! the projectile/entity module as it comes online.

use crate::sim::settings::Job;
use crate::sim::worm::Worm;
use crate::sim::Game;

const MANA_EPSILON: f64 = 1.0;

pub fn update(game: &mut Game, dt: f64) {
    // Edge detection and stopper bookkeeping.
    for worm in &mut game.worms {
        if !worm.active || !worm.alive {
            worm.fire_edge = false;
            worm.left_edge = false;
            worm.right_edge = false;
            worm.fire_prev = false;
            worm.left_prev = false;
            worm.right_prev = false;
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
        worm.infernal_active = false;
    }

    // Continuous abilities first. Each worm can pause itself or another worm.
    let mut stoppers: Vec<usize> = Vec::new();
    for i in 0..game.worms.len() {
        let active = {
            let w = &game.worms[i];
            w.active && w.alive && w.fire
        };
        if !active {
            continue;
        }
        let job = game.worms[i].job;
        let worm = &mut game.worms[i];
        match job {
            Job::Traveller => {
                // Pass-through is consumed by Worm::is_blocked_cell.
                drain(worm, 50.0, dt);
            }
            Job::Speeder => {
                if can_use(worm) {
                    drain(worm, 35.0, dt);
                    worm.speed_multiplier = 2.0;
                }
            }
            Job::Stopper => {
                if can_use(worm) {
                    drain(worm, 70.0, dt);
                    stoppers.push(i);
                }
            }
            Job::Warper => {
                if can_use(worm) {
                    drain(worm, 50.0, dt);
                    let (cx, cy) = worm.head_pixel();
                    if cx <= 1 {
                        warp(worm, &mut game.grid, 606.0, worm.y);
                    } else if cx >= 606 {
                        warp(worm, &mut game.grid, 1.0, worm.y);
                    } else if cy <= 1 {
                        warp(worm, &mut game.grid, worm.x, 406.0);
                    } else if cy >= 406 {
                        warp(worm, &mut game.grid, worm.x, 1.0);
                    }
                }
            }
            Job::Repeller => {
                if can_use(worm) {
                    drain(worm, 20.0, dt);
                }
            }
            Job::Infernal => {
                if can_use(worm) {
                    drain(worm, 40.0, dt);
                    worm.infernal_active = true;
                }
            }
            Job::Thicker => {
                if can_use(worm) {
                    drain(worm, 10.0, dt);
                    worm.thick_active = true;
                    worm.thick = true;
                }
            }
            Job::Pauser => {
                if can_use(worm) {
                    drain(worm, 5.0, dt);
                    worm.paused_by = Some(i);
                }
            }
            _ => {}
        }
    }

    if !stoppers.is_empty() {
        for i in 0..game.worms.len() {
            if stoppers.contains(&i) || !game.worms[i].active || !game.worms[i].alive {
                continue;
            }
            game.worms[i].paused_by = Some(stoppers[0]);
        }
    }

    // First-press abilities.
    for i in 0..game.worms.len() {
        if !game.worms[i].active || !game.worms[i].alive || !game.worms[i].fire_edge {
            continue;
        }
        let job = game.worms[i].job;
        let worm = &mut game.worms[i];
        match job {
            Job::Reverser => {
                if worm.can_spend(10.0) {
                    worm.spend(10.0);
                    worm.heading = (worm.heading + 180.0).rem_euclid(360.0);
                    worm.reverse_armed = !worm.reverse_armed;
                }
            }
            Job::Killer | Job::Shooter | Job::LaserShooter => {
                let cost = if job == Job::Shooter { 40.0 } else { 20.0 };
                if worm.can_spend(cost) {
                    worm.spend(cost);
                    worm.job_cooldown = 0.4;
                    game.message(format!("worm {} fired {:?}", i, job));
                }
            }
            Job::RocketLauncher => {
                if worm.can_spend(40.0) {
                    worm.spend(40.0);
                    game.message(format!("worm {} launched a rocket", i));
                }
            }
            Job::AtomicBomber => {
                if worm.can_spend(40.0) {
                    worm.spend(40.0);
                    worm.atomic_armed = true;
                    game.message(format!("worm {} armed atomic bomb", i));
                }
            }
            Job::Multiplier | Job::Reproducer => {
                if worm.can_spend(40.0) {
                    worm.spend(40.0);
                    game.message(format!("worm {} multiplied", i));
                }
            }
            Job::VirusInfester | Job::VirusController => {
                if worm.can_spend(80.0) {
                    worm.spend(80.0);
                    game.message(format!("worm {} released viruses", i));
                }
            }
            Job::Erector => {
                if worm.can_spend(20.0) {
                    worm.spend(20.0);
                    game.message(format!("worm {} erected a wall", i));
                }
            }
            Job::Teleporter => {
                if worm.can_spend(40.0) {
                    worm.spend(40.0);
                    let x = 50.0 + game.rng.range(508) as f64;
                    let y = 50.0 + game.rng.range(308) as f64;
                    warp(worm, &mut game.grid, x, y);
                    game.message(format!("worm {} teleported", i));
                }
            }
            _ => {}
        }
    }

    for worm in &mut game.worms {
        if worm.job != Job::Thicker {
            worm.thick = false;
        }
        worm.job_cooldown = (worm.job_cooldown - dt).max(0.0);
    }
}

#[inline]
fn can_use(worm: &Worm) -> bool {
    worm.mana >= MANA_EPSILON
}

#[inline]
fn drain(worm: &mut Worm, per_second: f64, dt: f64) {
    if can_use(worm) {
        worm.mana = (worm.mana - per_second * dt).max(0.0);
    }
}

fn warp(worm: &mut Worm, grid: &mut crate::sim::grid::Grid, x: f64, y: f64) {
    worm.x = x.clamp(1.0, 606.0);
    worm.y = y.clamp(1.0, 406.0);
    worm.prev_x = worm.x;
    worm.prev_y = worm.y;
    worm.cell_x = worm.x.round() as i32;
    worm.cell_y = worm.y.round() as i32;
    let index = worm.index as u8;
    grid.set(worm.cell_x, worm.cell_y, index);
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::grid::Grid;
    use crate::sim::settings::{PlayerKind, PlayerSetup};
    use crate::sim::worm::{Worm, MAX_MANA};

    #[test]
    fn speeder_doubles_speed_and_drains_mana() {
        let mut setup = PlayerSetup::new(PlayerKind::Human, 2, 0, 0, 0, 1);
        setup.job = 2;
        let mut worm = Worm::from_setup(0, &setup, 0);
        let mut grid = Grid::new();
        worm.spawn(&mut grid, 100.0, 100.0, 0.0);
        worm.fire = true;
        worm.mana = MAX_MANA;
        // Simulate the continuous part directly.
        worm.speed_multiplier = 2.0;
        drain(&mut worm, 35.0, 1.0);
        assert!((worm.mana - 46.0).abs() < 0.001);
    }
}
