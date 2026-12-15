//! Arena counters: shots, kills by weapon, bonus pickups, mana.
//!
//! Everything is read off the game from outside (before and after each
//! `Game::update`), so the AI and the simulation are untouched and a seeded
//! match plays exactly as without it. Side 0 is the challenger, side 1 the
//! opponent.

use crate::sim::bonus::BonusType;
use crate::sim::{Game, MAX_PLAYERS};

/// Weapons that can kill a worm, in the order of [`WEAPONS`].
pub const WEAPONS: [&str; 9] = [
    "killer", "bullet", "laser", "rocket", "atomic", "virus", "fireball", "bomb", "digger",
];
/// Projectile launches that count as a shot, in the order of [`SHOT_KINDS`].
pub const SHOT_KINDS: [&str; 5] = ["killer", "volley", "laser", "rocket", "atomic"];

/// Mana below which the killer, laser and reverser cannot fire (cost 20).
const LOW_MANA: f64 = 21.0;

#[derive(Debug, Clone, Default)]
pub struct SideStats {
    /// Projectiles fired by this side's worms, by [`SHOT_KINDS`].
    pub shots: [u32; 5],
    /// Deaths of the other side's worms caused by this side's weapons.
    pub kills: u32,
    /// Deaths of this side's worms by the weapon that was nearest to them
    /// ([`WEAPONS`]), whoever owned it.
    pub weapon_deaths: [u32; 9],
    /// ... of which the weapon belonged to the same side (self or teammate).
    pub friendly_deaths: u32,
    /// Boxes picked up by [`BonusType::code`].
    pub pickups: [u32; 11],
    pub mana_at_death: f64,
    pub deaths: u32,
    /// Worm frames alive in a round, and of those with mana below one shot.
    pub frames: u64,
    pub low_mana_frames: u64,
}

impl SideStats {
    pub fn merge(&mut self, o: &SideStats) {
        for k in 0..5 {
            self.shots[k] += o.shots[k];
        }
        for k in 0..9 {
            self.weapon_deaths[k] += o.weapon_deaths[k];
        }
        for k in 0..11 {
            self.pickups[k] += o.pickups[k];
        }
        self.kills += o.kills;
        self.friendly_deaths += o.friendly_deaths;
        self.mana_at_death += o.mana_at_death;
        self.deaths += o.deaths;
        self.frames += o.frames;
        self.low_mana_frames += o.low_mana_frames;
    }

    pub fn shots_total(&self) -> u32 {
        self.shots.iter().sum()
    }

    /// Two report lines (indented) for this side.
    pub fn lines(&self, name: &str, rounds: f64, worms: f64) -> String {
        let shots = self.shots_total();
        let list = |names: &[&str], v: &[u32]| {
            names
                .iter()
                .zip(v)
                .filter(|(_, &c)| c > 0)
                .map(|(n, c)| format!("{n} {c}"))
                .collect::<Vec<_>>()
                .join(", ")
        };
        format!(
            "  {name}: shots {shots} ({:.2}/round: {}), kills with shots {} ({:.1}% of shots), \
             boxes {} ({})\n  {name}: deaths by weapon [{}] (friendly {}), mana at death {:.0}, \
             alive with mana < 21: {:.1}%",
            f64::from(shots) / rounds.max(1.0),
            list(&SHOT_KINDS, &self.shots),
            self.kills,
            100.0 * f64::from(self.kills) / f64::from(shots.max(1)),
            self.pickups.iter().sum::<u32>(),
            list(&BonusType::ALL.map(|b| b.label()), &self.pickups),
            list(&WEAPONS, &self.weapon_deaths),
            self.friendly_deaths,
            self.mana_at_death / f64::from(self.deaths.max(1)),
            100.0 * self.low_mana_frames as f64 / (self.frames.max(1) as f64),
        ) + &format!(" ({worms:.0} worms)")
    }
}

/// The nearest weapon within reach of worm `i`'s head: (kind index, owner),
/// owner `None` for bonus bombs and diggers' unowned parts.
fn weapon_near(game: &Game, i: usize) -> Option<(usize, Option<usize>)> {
    let w = &game.worms[i];
    let e = &game.entities;
    let d = |x: f64, y: f64| (x - w.x).hypot(y - w.y);
    let mut best: Option<(f64, usize, Option<usize>)> = None;
    let mut see = |dist: f64, reach: f64, kind: usize, owner: Option<usize>| {
        if dist < reach && best.is_none_or(|(b, _, _)| dist < b) {
            best = Some((dist, kind, owner));
        }
    };
    for f in &e.killer_fireballs {
        see(d(f.x, f.y), 14.0, 0, Some(f.owner));
    }
    for b in &e.bullets {
        see(d(b.x, b.y), 12.0, 1, Some(b.owner));
    }
    for l in &e.lasers {
        for t in &l.beams {
            see(d(t.x, t.y), 14.0, 2, Some(l.owner));
        }
    }
    for r in &e.rockets {
        see(d(r.x, r.y), 24.0, 3, Some(r.owner));
    }
    for a in &e.atomics {
        see(d(a.x, a.y), 56.0, 4, Some(a.owner));
    }
    for v in &e.viruses {
        see(d(v.x, v.y), 12.0, 5, Some(v.owner));
    }
    for f in &e.fireballs {
        see(d(f.x, f.y), 14.0, 6, Some(f.owner));
    }
    for b in &e.bombs {
        see(d(b.x, b.y), 32.0, 7, None);
    }
    for g in &e.diggers {
        see(d(g.x, g.y), 18.0, 8, Some(g.owner));
    }
    best.map(|(_, k, o)| (k, o))
}

/// Which projectiles each worm has in flight (a volley counts while it has
/// bullets or bullets left to fire).
fn in_flight(game: &Game) -> [[bool; 5]; MAX_PLAYERS] {
    let mut f = [[false; 5]; MAX_PLAYERS];
    let e = &game.entities;
    for x in &e.killer_fireballs {
        f[x.owner][0] = true;
    }
    for x in &e.bullets {
        f[x.owner][1] = true;
    }
    for x in &e.shooter_volleys {
        f[x.owner][1] = true;
    }
    for x in &e.lasers {
        f[x.owner][2] = true;
    }
    for x in &e.rockets {
        f[x.owner][3] = true;
    }
    for x in &e.atomics {
        f[x.owner][4] = true;
    }
    f
}

/// Per-match observer; call [`Observer::before`] ahead of `Game::update`,
/// [`Observer::after`] behind it and [`Observer::death`] when a worm died.
pub struct Observer {
    side: [usize; MAX_PLAYERS],
    n: usize,
    flying: [[bool; 5]; MAX_PLAYERS],
    near: [Option<(usize, Option<usize>)>; MAX_PLAYERS],
    mana: [f64; MAX_PLAYERS],
    /// Pickable slots before the update: (kind, x, y).
    slots: [Option<(BonusType, i32, i32)>; 16],
    pub sides: [SideStats; 2],
}

impl Observer {
    pub fn new(is_challenger: &[bool; MAX_PLAYERS], n: usize) -> Self {
        let mut side = [0; MAX_PLAYERS];
        for (i, s) in side.iter_mut().enumerate() {
            *s = usize::from(!is_challenger[i]);
        }
        Self {
            side,
            n,
            flying: [[false; 5]; MAX_PLAYERS],
            near: [None; MAX_PLAYERS],
            mana: [0.0; MAX_PLAYERS],
            slots: [None; 16],
            sides: Default::default(),
        }
    }

    pub fn before(&mut self, game: &Game) {
        self.flying = in_flight(game);
        for i in 0..self.n {
            let w = &game.worms[i];
            self.mana[i] = w.mana;
            self.near[i] = if w.active && w.alive {
                weapon_near(game, i)
            } else {
                None
            };
        }
        for (k, s) in game.bonus.slots.iter().enumerate().take(self.slots.len()) {
            self.slots[k] = (s.phase.is_pickable()
                || s.phase == crate::sim::bonus::BonusPhase::Final)
                .then_some((s.kind, s.x, s.y));
        }
    }

    /// Frames of a round in progress: shots fired, boxes taken, mana.
    pub fn after(&mut self, game: &Game) {
        let now = in_flight(game);
        for i in 0..self.n {
            let w = &game.worms[i];
            if !(w.active && w.alive) {
                continue;
            }
            let st = &mut self.sides[self.side[i]];
            for k in 0..5 {
                if now[i][k] && !self.flying[i][k] {
                    st.shots[k] += 1;
                }
            }
            st.frames += 1;
            st.low_mana_frames += u64::from(w.mana < LOW_MANA);
        }
        for (k, slot) in game.bonus.slots.iter().enumerate().take(self.slots.len()) {
            let Some((kind, x, y)) = self.slots[k] else {
                continue;
            };
            if slot.phase != crate::sim::bonus::BonusPhase::Waiting {
                continue;
            }
            // Taken (or expired): credit the nearest head within reach.
            let taker = (0..self.n)
                .filter(|&i| game.worms[i].active)
                .map(|i| {
                    let w = &game.worms[i];
                    (i, (w.x - f64::from(x)).hypot(w.y - f64::from(y)))
                })
                .filter(|&(_, d)| d < 20.0)
                .min_by(|a, b| a.1.total_cmp(&b.1));
            if let Some((i, _)) = taker {
                self.sides[self.side[i]].pickups[kind.code() as usize] += 1;
            }
        }
    }

    /// Worm `i` died during the last update (not a forced draw).
    pub fn death(&mut self, i: usize) {
        let me = self.side[i];
        self.sides[me].deaths += 1;
        self.sides[me].mana_at_death += self.mana[i];
        if let Some((kind, owner)) = self.near[i] {
            self.sides[me].weapon_deaths[kind] += 1;
            if let Some(o) = owner {
                if self.side[o] == me {
                    self.sides[me].friendly_deaths += 1;
                } else {
                    self.sides[self.side[o]].kills += 1;
                }
            }
        }
    }
}
