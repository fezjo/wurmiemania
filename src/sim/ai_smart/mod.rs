//! Shared helpers of the computer opponents and the headless tools.
//!
//! The search itself lives in `sim/ai_plan`; this module keeps what it
//! shares: the job logic ([`jobs`], when a worm presses fire) and a few
//! queries on the world, and the arena tooling ([`arena`], [`range`],
//! [`stats`]). Nothing here owns an RNG or touches the game's, so a seeded
//! match stays reproducible.

pub mod arena;
pub(crate) mod jobs;
pub mod range;
pub mod stats;

use crate::sim::ai::AiWorld;
use crate::sim::bonus::BonusType;
use crate::sim::worm::Worm;

/// Keep-out radius of a flying rocket (kill radius plus a margin).
const ROCKET_DISC: f64 = 16.0;

pub(crate) fn move_speed(worm: &Worm) -> f64 {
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

pub(crate) fn enemies<'a>(me: &'a Worm, world: &'a AiWorld) -> impl Iterator<Item = &'a Worm> {
    world.worms.iter().filter(move |o| {
        o.index != me.index && o.active && o.alive && (!world.team_mode || o.team != me.team)
    })
}

/// Static keep-out discs around dangerous entities and trap bonuses.
pub(crate) fn hazards(me: &Worm, world: &AiWorld) -> Vec<(f64, f64, f64)> {
    let en = world.entities;
    let live = |owner: usize| world.worms[owner].active && world.worms[owner].alive;
    let mut out = Vec::new();
    let mut add = |x: f64, y: f64, r: f64| {
        if (x - me.x).hypot(y - me.y) < r + 220.0 {
            out.push((x, y, r + 2.0));
        }
    };
    for v in &en.viruses {
        if v.owner != me.index && !me.anti_virus && live(v.owner) {
            add(v.x, v.y, 10.0);
        }
    }
    for r in &en.rockets {
        if r.owner != me.index && !me.anti_rocket && live(r.owner) && !r.exploding {
            add(r.x, r.y, ROCKET_DISC);
        }
    }
    for d in &en.diggers {
        if d.owner != me.index {
            add(d.x, d.y, 12.0);
        }
    }
    for b in &en.bombs {
        add(b.x, b.y, 24.0);
    }
    for f in &en.fireballs {
        if f.owner != me.index {
            add(f.x, f.y, 12.0);
        }
    }
    for a in &en.atomics {
        if live(a.owner) {
            add(a.x, a.y, 60.0);
        }
    }
    for b in world.bonuses {
        if b.phase.is_pickable()
            && matches!(
                b.kind,
                BonusType::Poison | BonusType::SpeedUp | BonusType::SlowDown
            )
        {
            add(b.x as f64, b.y as f64, 8.0);
        }
    }
    out
}
