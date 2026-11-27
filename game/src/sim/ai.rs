//! CPU controllers.
//!
//! IQ0 is the original “pure random” controller: two independent timers, one
//! for left/right steering and one for the fire key, with no sensing at all.
//! IQ10 in the original evaluates 21 fixed manoeuvres plus 200 random plans;
//! that full planner is implemented in a second pass. For now IQ10 uses a
//! slightly longer-horizon version of the same random controller, which keeps
//! CPU players playable without pretending to be the original AI.

use crate::sim::grid::Grid;
use crate::sim::rng::DelphiRng;
use crate::sim::worm::Worm;

fn rand_centi(rng: &mut DelphiRng, range: u32) -> f64 {
    if range == 0 {
        0.0
    } else {
        rng.range(range) as f64 / 100.0
    }
}

/// Update the virtual left/right/fire flags for one CPU worm.
pub fn update_cpu(worm: &mut Worm, _grid: &Grid, dt: f64, rng: &mut DelphiRng) {
    if !worm.active || !worm.alive {
        return;
    }
    let speed = worm.speed.max(1.0);
    let turn_on = (500.0 / speed).round().max(1.0) as u32;
    let fire_range = (1000.0 / speed).round().max(1.0) as u32;
    let straight = (4500.0 / speed).round().max(1.0) as u32;

    if worm.ai_turn_timer <= 0.0 {
        if !worm.ai_turn_phase {
            // Begin a short turn burst.
            worm.ai_turn_phase = true;
            if rng.bool() {
                worm.left = true;
                worm.right = false;
            } else {
                worm.left = false;
                worm.right = true;
            }
            worm.ai_turn_timer = rand_centi(rng, turn_on).max(0.01);
        } else {
            // Straight run.
            worm.ai_turn_phase = false;
            worm.left = false;
            worm.right = false;
            worm.ai_turn_timer = 5.0 / speed + rand_centi(rng, straight);
        }
    } else {
        worm.ai_turn_timer -= dt;
    }

    if worm.ai_fire_timer <= 0.0 {
        worm.ai_fire_phase = !worm.ai_fire_phase;
        worm.fire = worm.ai_fire_phase;
        worm.ai_fire_timer = 5.0 / speed + rand_centi(rng, fire_range);
    } else {
        worm.ai_fire_timer -= dt;
    }
}
