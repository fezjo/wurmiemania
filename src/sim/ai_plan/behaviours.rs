//! The behaviours of the search family. Each one turns the situation into a
//! choice among the beam's leaves (`Scratch::beam`) and leaves the chosen
//! path in `Scratch::path`; the driver in `mod.rs` decides which one runs.

use super::beam::Beam;
use super::duel::{Duel, DuelCfg};
use super::lattice::Lattice;
use super::sim::{Dyn, Env, Foe, Mover, Overlay};
use super::{fire_lines, head_foes, projectile_foes, Knobs};
use crate::sim::ai::AiWorld;
use crate::sim::ai_smart::move_speed;
use crate::sim::worm::Worm;

/// What a worm is doing right now (the state of the driver's state machine).
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub enum Behaviour {
    /// Open field: maximise territory against the enemy heads.
    #[default]
    Roam,
    /// Alone in a region: keep the reachable area and fill it tightly.
    Fill,
    /// A close enemy: settle the encounter by a simultaneous-move search.
    Duel,
}

impl Behaviour {
    pub const COUNT: usize = 3;
    pub fn index(self) -> usize {
        self as usize
    }
    pub const NAMES: [&'static str; Self::COUNT] = ["roam", "fill", "duel"];
}

/// Shared scratch space and the lattices of the toolbox.
pub struct Scratch {
    pub fine: Lattice,
    pub quick: Lattice,
    pub ov: Overlay,
    pub beam: Beam,
    pub duel: Duel,
    pub tmp: Vec<u32>,
    pub tmp2: Vec<u32>,
    pub path: Vec<i8>,
}

impl Default for Scratch {
    fn default() -> Self {
        Self {
            fine: Lattice::new(4),
            quick: Lattice::new(8),
            ov: Overlay::default(),
            beam: Beam::default(),
            duel: Duel::default(),
            tmp: Vec::new(),
            tmp2: Vec::new(),
            path: Vec::new(),
        }
    }
}

impl Scratch {
    /// Fill: alone in a region, keep the reachable area, then the tidiest path.
    /// Returns the chosen leaf.
    pub fn fill(&mut self, judged: usize) -> u32 {
        let Scratch {
            fine,
            beam,
            tmp,
            tmp2,
            ..
        } = self;
        let mut areas: Vec<(u32, u32, f64)> = Vec::with_capacity(judged);
        let mut best_area = 0u32;
        for &leaf in beam.leaves.iter().take(judged) {
            beam.trail(leaf, tmp);
            tmp2.clear();
            tmp2.extend(tmp.iter().map(|&r| fine.cell_of_raster(r)));
            tmp2.sort_unstable();
            tmp2.dedup();
            let m = beam.mover(leaf);
            let a = fine.area(fine.cell_of(m.x, m.y), tmp2);
            best_area = best_area.max(a);
            areas.push((leaf, a, beam.cost(leaf)));
        }
        let keep = f64::from(best_area) * 0.97;
        areas
            .iter()
            .filter(|a| f64::from(a.1) >= keep)
            .min_by(|a, b| a.2.total_cmp(&b.2))
            .map_or(0, |a| a.0)
    }

    /// Roam: judge the leaves by Voronoi territory on the quick lattice.
    /// Returns `(score, leaf)` best first.
    pub fn roam(
        &mut self,
        kn: &Knobs,
        dy: &Dyn,
        hostile: &[&Worm],
        judged: usize,
    ) -> Vec<(f64, u32)> {
        let Scratch {
            quick, beam, tmp, ..
        } = self;
        let q_sources: Vec<(u32, usize)> = hostile
            .iter()
            .map(|e| (quick.cell_of(e.x, e.y), 0usize))
            .collect();
        let q_heads: Vec<u32> = q_sources.iter().map(|s| s.0).collect();
        let mut scored: Vec<(f64, u32)> = Vec::with_capacity(judged);
        for &leaf in beam.leaves.iter().take(judged) {
            beam.trail(leaf, tmp);
            let m = beam.mover(leaf);
            let lag = (beam.depth(leaf) as f64 * dy.px / 8.0) as usize;
            quick.begin();
            quick.mark_raster(tmp);
            let head = quick.cell_of(m.x, m.y);
            let sealed_off = !quick.reaches_any(head, &q_heads);
            let sh = quick.voronoi_core(head, lag, &q_sources);
            quick.end();
            let score = if sealed_off {
                // Sealed from the enemy the two regions are filled out. A
                // region that cannot out-last the enemy's is a lost round, not
                // a poor position: never better than any open outcome.
                let won = kn.edge * f64::from(sh.mine) - f64::from(sh.theirs);
                if won >= 0.0 {
                    won
                } else {
                    f64::from(sh.mine) - (kn.aggression + 1.0) * f64::from(sh.theirs)
                }
            } else {
                f64::from(sh.mine) - kn.aggression * f64::from(sh.theirs)
            } - 0.5 * beam.cost(leaf);
            scored.push((score, leaf));
        }
        scored.sort_by(|a, b| b.0.total_cmp(&a.0).then(a.1.cmp(&b.1)));
        // Territory differences of a few percent are within what the lattice
        // can tell apart. Left to the exact maximum, the flat open-field
        // scores pick whatever wiggle or hairpin into a dead end happens to
        // lead by noise, and replanning every few frames drives only its
        // first steps. Among leaves close to the best the cheapest wins.
        if let Some(&(best, _)) = scored.first() {
            let tol = kn.tie_tol * best.abs().max(100.0);
            let n = scored.iter().take_while(|s| s.0 >= best - tol).count();
            scored[..n].sort_by(|a, b| {
                beam.cost(a.1)
                    .total_cmp(&beam.cost(b.1))
                    .then(a.1.cmp(&b.1))
            });
        }
        scored
    }

    /// The close enemy a duel would be played against, if any.
    pub fn adversary<'a>(kn: &Knobs, worm: &Worm, hostile: &[&'a Worm]) -> Option<&'a Worm> {
        if kn.duel_range <= 0.0 {
            return None;
        }
        hostile
            .iter()
            .map(|e| ((e.x - worm.x).hypot(e.y - worm.y), *e))
            .filter(|(d, e)| *d < kn.duel_range && move_speed(e) > 0.0)
            .min_by(|a, b| a.0.total_cmp(&b.0))
            .map(|(_, e)| e)
    }

    /// Duel: play the best roam leaves against replies of `adv`. Leaves the
    /// chosen path in `self.path`; returns `(value, imminent)`.
    #[allow(clippy::too_many_arguments)]
    pub fn duel(
        &mut self,
        kn: &Knobs,
        worm: &Worm,
        world: &AiWorld,
        hostile: &[&Worm],
        adv: &Worm,
        scored: &[(f64, u32)],
        start: Mover,
        discs: &[(f64, f64, f64)],
        dy: &Dyn,
    ) -> (f64, bool) {
        let Scratch {
            quick,
            ov,
            beam,
            duel,
            path,
            ..
        } = self;
        let steps = kn.duel_steps;
        let mut plans: Vec<Vec<i8>> = Vec::new();
        let mut owners: Vec<u32> = Vec::new();
        for &(_, leaf) in scored {
            if plans.len() >= kn.duel_plans {
                break;
            }
            beam.path(leaf, path);
            path.truncate(steps);
            if !plans.contains(path) {
                plans.push(path.clone());
                owners.push(leaf);
            }
        }
        let mut foes_me: Vec<Foe> = Vec::new();
        head_foes(worm, world, Some(adv.index), &mut foes_me);
        projectile_foes(worm, world, &mut foes_me);
        if kn.foresee {
            fire_lines(worm, world, &mut foes_me);
        }
        let env_me = Env::new(world.grid.cells(), discs, &foes_me);
        let env_en = Env::new(world.grid.cells(), &[], &[]);
        let en = Mover::new(
            adv.x,
            adv.y,
            adv.heading,
            move_speed(adv),
            adv.index as u8,
            1,
            &[],
        );
        let others: Vec<(u32, usize)> = hostile
            .iter()
            .filter(|e| e.index != adv.index)
            .map(|e| (quick.cell_of(e.x, e.y), 0usize))
            .collect();
        let cfg = DuelCfg {
            steps,
            caution: kn.caution,
            aggression: kn.aggression,
            others_alive: !others.is_empty(),
        };
        let refs: Vec<&[i8]> = plans.iter().map(|p| p.as_slice()).collect();
        let mut values = Vec::new();
        duel.values(
            ov,
            &env_me,
            &env_en,
            quick,
            start,
            en,
            &others,
            &refs,
            dy,
            &cfg,
            &mut values,
        );
        let mut best = (f64::NEG_INFINITY, 0usize);
        for (k, v) in values.iter().enumerate() {
            // The static territory rank breaks ties (earlier = better).
            let v = v - 1e-3 * k as f64;
            if v > best.0 {
                best = (v, k);
            }
        }
        beam.path(owners[best.1], path);
        let imminent = values.get(best.1).is_some_and(|v| *v < -50_000.0);
        (values[best.1], imminent)
    }
}
