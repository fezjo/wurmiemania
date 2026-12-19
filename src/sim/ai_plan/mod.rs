//! The computer opponent (`PlayerKind::Cpu`, difficulty 1..=5): territory
//! search, adversarial duels and space filling.
//!
//! A different paradigm from `ai_smart` and IQ10, which both sample a set of
//! short manoeuvre programs and keep the one whose end state scores best.
//! Here the worm searches: a beam over macro steps grows free-form paths,
//! the end states are judged on a 4 px lattice (Voronoi territory against
//! the enemy heads, or the reachable area when the field is partitioned),
//! duels with a close enemy are settled by a simultaneous-move maximin over
//! both heads' macro plans, and a worm in a region of its own switches to
//! space filling (wall hugging that keeps the region connected).
//!
//! Design, levels and measurements: `docs/AI_DESIGN.md`. No RNG is used and
//! the game's is untouched.

mod beam;
mod behaviours;
mod duel;
mod lattice;
pub mod prof;
pub mod sim;
#[cfg(test)]
mod tests;
mod trace;

use crate::sim::ai::AiWorld;
use crate::sim::ai_smart::jobs::{self, Want};
use crate::sim::ai_smart::{enemies, hazards, move_speed};
use crate::sim::entities::{
    KILLER_FIREBALL_KILL_RADIUS, KILLER_FIREBALL_PX_PER_S_AT_50, ROCKET_KILL_RADIUS,
    ROCKET_PX_PER_S_AT_50,
};
use crate::sim::settings::{CpuStyle, Job, Personality, PlayerKind};
use crate::sim::worm::{Worm, MANA_FLOOR};
use crate::sim::MAX_PLAYERS;
use beam::Params;
pub use behaviours::Behaviour;
use behaviours::Scratch;
use sim::{Dyn, Env, Foe, Mover, Overlay, TURN_RATE};

/// A best path that dies within this many pixels is an emergency.
const ESCAPE_PX: f64 = 22.0;
/// After firing a digging shot out of a dead end, drive straight on through
/// the gap it makes for this long (the planner cannot see a hole that is
/// still being dug).
const ESCAPE_HOLD_S: f64 = 0.5;
/// Rebuilt when older than this many game seconds.
const MAP_MAX_AGE_S: f64 = 0.03;

/// The few knobs that make the levels differ; the machinery is shared.
#[derive(Debug, Clone, Copy)]
pub struct Knobs {
    /// Beam width and depth in macro steps (about 5 px each).
    pub width: usize,
    pub depth: usize,
    /// Leaves judged with the expensive territory evaluation.
    pub judged: usize,
    /// Decide every this many frames.
    pub replan_frames: u32,
    /// Frames between decisions while the worm is alone in its region
    /// (space filling needs no quick reactions).
    pub calm_frames: u32,
    /// Switch to space filling when no enemy can reach this region.
    pub fill: bool,
    /// React to hazards, projectiles and enemy heads.
    pub aware: bool,
    /// Settle close encounters with the simultaneous-move duel search:
    /// range in px (0 = off), macro steps played, plans compared.
    pub duel_range: f64,
    pub duel_steps: usize,
    pub duel_plans: usize,
    /// Worst case vs mean over the enemy's replies, and enemy territory weight.
    pub caution: f64,
    pub aggression: f64,
    /// Worth of one cell of my own sealed-off region against one of the
    /// enemy's: filling it beats what the enemy manages, so walling off a
    /// fair share is a good deal.
    pub edge: f64,
    /// Drive at the enemy while it is far and the way is clear (a hunter).
    /// The territory score is nearly flat in the open, so it alone never
    /// turns toward anything.
    pub pursue: bool,
    /// Keep out of the line along the heading of an enemy killer, where its
    /// next shot would go.
    pub foresee: bool,
    /// Roam leaves within this fraction of the best score count as equal:
    /// territory differences of a few percent are lattice noise, so the
    /// cheapest of them (most open, fewest turns) wins, as in the fill.
    pub tie_tol: f64,
    /// Press fire for the job (escapes, dig-outs, the pauser's hold).
    pub jobs: bool,
    /// ... also offensively (shots and weapons at enemies).
    pub offence: bool,
    /// Killer aim: fraction of the straight-line intercept time aimed at
    /// (1.0 = straight lead, lower = behind it, which hits turning worms).
    pub aim_lead: f64,
    /// Pauser: stand still in a fill while safe.
    pub patient: bool,
}

/// Knobs of a search-family worm. `style` only matters for
/// [`PlayerKind::Cpu`]; the old fixed kinds keep their own levels.
pub fn knobs(_kind: PlayerKind, style: CpuStyle) -> Knobs {
    personality(level(style.difficulty), style.personality)
}

/// Skill: how far and how carefully it plans (difficulty 1..=5).
fn level(difficulty: u8) -> Knobs {
    match difficulty {
        1 => Knobs {
            width: 6,
            depth: 8,
            judged: 3,
            replan_frames: 6,
            calm_frames: 6,
            fill: false,
            aware: false,
            duel_range: 0.0,
            duel_steps: 0,
            duel_plans: 0,
            caution: 0.0,
            aggression: 0.7,
            edge: 1.0,
            pursue: false,
            foresee: false,
            tie_tol: 0.0,
            jobs: false,
            offence: false,
            aim_lead: 1.0,
            patient: false,
        },
        2 => Knobs {
            width: 12,
            depth: 18,
            judged: 6,
            replan_frames: 4,
            calm_frames: 6,
            fill: true,
            aware: true,
            duel_range: 0.0,
            duel_steps: 0,
            duel_plans: 0,
            caution: 0.0,
            aggression: 0.7,
            edge: 1.0,
            pursue: false,
            foresee: false,
            tie_tol: 0.0,
            jobs: false,
            offence: false,
            aim_lead: 1.0,
            patient: false,
        },
        3 => Knobs {
            width: 16,
            depth: 24,
            judged: 8,
            replan_frames: 3,
            calm_frames: 6,
            fill: true,
            aware: true,
            duel_range: 0.0,
            duel_steps: 0,
            duel_plans: 0,
            caution: 0.0,
            aggression: 1.2,
            edge: 2.0,
            pursue: false,
            foresee: false,
            tie_tol: 0.0,
            jobs: true,
            offence: false,
            aim_lead: 1.0,
            patient: false,
        },
        5 => Knobs {
            width: 32,
            depth: 36,
            judged: 32,
            replan_frames: 3,
            calm_frames: 6,
            fill: true,
            aware: true,
            duel_range: 160.0,
            duel_steps: 14,
            duel_plans: 18,
            caution: 0.5,
            aggression: 1.4,
            edge: 2.0,
            pursue: false,
            foresee: true,
            tie_tol: 0.1,
            jobs: true,
            offence: true,
            aim_lead: 0.85,
            patient: true,
        },
        _ => Knobs {
            width: 24,
            depth: 30,
            judged: 24,
            replan_frames: 3,
            calm_frames: 6,
            fill: true,
            aware: true,
            duel_range: 160.0,
            duel_steps: 12,
            duel_plans: 14,
            caution: 0.5,
            aggression: 1.4,
            edge: 2.0,
            pursue: false,
            foresee: true,
            tie_tol: 0.1,
            jobs: true,
            offence: true,
            aim_lead: 1.0,
            patient: false,
        },
    }
}

/// What it goes for: scales the contest knobs of a skill level. The
/// balanced personality is the level as tuned.
fn personality(mut kn: Knobs, p: Personality) -> Knobs {
    match p {
        Personality::Balanced => {}
        Personality::Attacker => {
            kn.aggression *= 2.0;
            kn.duel_range *= 2.0;
            kn.caution *= 0.25;
            kn.edge *= 0.5;
            kn.pursue = true;
        }
        Personality::Defender => {
            kn.aggression *= 0.7;
            kn.duel_range *= 0.75;
            kn.caution = (kn.caution * 1.5).min(1.0);
            kn.edge *= 1.4;
        }
    }
    kn
}

#[derive(Debug, Clone)]
struct Brain {
    dirs: Vec<i8>,
    t0: f64,
    tau: f64,
    next_decide: f64,
    last_now: f64,
    fire: bool,
    fire_off_at: f64,
    pulse_ready_at: f64,
    holding: bool,
    /// Last decision for diagnostics: mode (0 open, 1 tight, 2 sealed),
    /// my territory, theirs, best path length in px, duel value.
    dbg: [f64; 5],
    /// The behaviour that made the last decision.
    behaviour: Behaviour,
    /// Until then the worm drives straight (see `ESCAPE_HOLD_S`).
    escape_until: f64,
}

impl Default for Brain {
    fn default() -> Self {
        Self {
            dirs: Vec::new(),
            t0: 0.0,
            tau: 0.1,
            next_decide: f64::NEG_INFINITY,
            last_now: f64::NEG_INFINITY,
            fire: false,
            fire_off_at: 0.0,
            pulse_ready_at: 0.0,
            holding: false,
            dbg: [0.0; 5],
            behaviour: Behaviour::Roam,
            escape_until: f64::NEG_INFINITY,
        }
    }
}

impl Brain {
    fn dir_at(&self, now: f64) -> i8 {
        let k = ((now - self.t0) / self.tau + 1e-9).floor();
        if k < 0.0 {
            return 0;
        }
        self.dirs.get(k as usize).copied().unwrap_or(0)
    }
}

/// Memory of every search-family worm plus shared scratch space.
pub struct PlanBrains {
    brains: Vec<Brain>,
    s: Scratch,
    /// Scratch space of the other threads of a parallel batch.
    #[cfg_attr(target_arch = "wasm32", allow(dead_code))]
    extra: Vec<Scratch>,
    /// Extra diagnostics in `Brain::dbg` (`AI_SEAL`): costs one flood fill.
    diag: bool,
}

/// A copy keeps what the brains remember; the scratch space is rebuilt, it
/// holds no state between plans.
impl Clone for PlanBrains {
    fn clone(&self) -> Self {
        Self {
            brains: self.brains.clone(),
            s: Scratch::default(),
            extra: Vec::new(),
            diag: self.diag,
        }
    }
}

impl Default for PlanBrains {
    fn default() -> Self {
        Self {
            brains: vec![Brain::default(); MAX_PLAYERS],
            s: Scratch::default(),
            extra: Vec::new(),
            diag: std::env::var_os("AI_SEAL").is_some(),
        }
    }
}

impl PlanBrains {
    /// Diagnostics of the last decision of worm `i` (see `Brain::dbg`).
    pub fn debug(&self, i: usize) -> [f64; 5] {
        self.brains[i.min(MAX_PLAYERS - 1)].dbg
    }

    /// The behaviour of worm `i`'s last decision.
    pub fn behaviour(&self, i: usize) -> Behaviour {
        self.brains[i.min(MAX_PLAYERS - 1)].behaviour
    }
}

/// Rebuild the lattices when the map they hold is older than the frame.
fn refresh_map(s: &mut Scratch, world: &AiWorld, now: f64) {
    if now < s.fine.built_at || now - s.fine.built_at >= MAP_MAX_AGE_S {
        let _t = prof::span(prof::Stage::Lattice);
        s.fine.rebuild(world.grid.cells(), now);
        s.fine.compute_clearance();
        s.quick.rebuild_from(&s.fine);
    }
}

/// Worker threads for a batch of decisions: `0` picks automatically.
static THREADS: std::sync::atomic::AtomicUsize = std::sync::atomic::AtomicUsize::new(0);

/// Set how many threads decide in parallel (`1` = none, `0` = automatic).
/// The arena plays whole matches in parallel and sets 1.
pub fn set_threads(n: usize) {
    THREADS.store(n, std::sync::atomic::Ordering::Relaxed);
}

fn worker_count() -> usize {
    #[cfg(target_arch = "wasm32")]
    {
        1
    }
    #[cfg(not(target_arch = "wasm32"))]
    {
        match THREADS.load(std::sync::atomic::Ordering::Relaxed) {
            0 => std::thread::available_parallelism()
                .map_or(1, |n| n.get().saturating_sub(1))
                .clamp(1, 6),
            n => n,
        }
    }
}

/// Make `worm`'s brain ready for this frame; whether it is due to decide.
fn due(pb: &mut PlanBrains, i: usize, now: f64) -> bool {
    if now < pb.brains[i].last_now {
        pb.brains[i] = Brain::default();
    }
    let brain = &mut pb.brains[i];
    brain.last_now = now;
    if brain.next_decide == f64::NEG_INFINITY {
        // A fresh brain: spread the worms over the frames of the interval, so
        // fourteen of them do not all search in the same frame.
        brain.next_decide = now + (i % 3) as f64 / 60.0;
    }
    now >= brain.next_decide
}

/// Apply the current plan to the controls and run the per-frame job logic.
fn drive(pb: &mut PlanBrains, i: usize, worm: &mut Worm, world: &AiWorld, now: f64) {
    let brain = &mut pb.brains[i];
    let dir = brain.dir_at(now);
    worm.left = dir < 0;
    worm.right = dir > 0;
    if brain.fire && now >= brain.fire_off_at {
        brain.fire = false;
    }
    worm.fire = brain.fire;
    if knobs(worm.kind, worm.cpu_style()).jobs && matches!(worm.job, Job::Traveller | Job::Warper) {
        worm.fire = ghost_guard(pb, i, worm, world, now);
    }
}

/// Drive one search-family CPU worm: sets `left`, `right` and `fire`.
pub fn update(pb: &mut PlanBrains, worm: &mut Worm, world: &AiWorld, now: f64) {
    let i = worm.index.min(MAX_PLAYERS - 1);
    if due(pb, i, now) {
        refresh_map(&mut pb.s, world, now);
        let PlanBrains {
            brains, s, diag, ..
        } = pb;
        decide(&mut brains[i], s, *diag, worm, world, now);
    }
    drive(pb, i, worm, world, now);
}

/// [`update`] for several worms of one frame (`ids` index `worms`). They all
/// look at the same start-of-frame world, so their decisions do not depend on
/// each other and are made on several threads when that pays.
pub fn update_batch(
    pb: &mut PlanBrains,
    worms: &mut [Worm],
    ids: &[usize],
    world: &AiWorld,
    now: f64,
) {
    let due_ids: Vec<usize> = ids
        .iter()
        .copied()
        .filter(|&w| due(pb, worms[w].index.min(MAX_PLAYERS - 1), now))
        .collect();
    if !due_ids.is_empty() {
        refresh_map(&mut pb.s, world, now);
        let threads = worker_count();
        // Cheap searches are not worth a thread.
        let heavy = due_ids
            .iter()
            .filter(|&&w| knobs(worms[w].kind, worms[w].cpu_style()).width >= 12)
            .count();
        if threads <= 1 || heavy < 2 {
            let PlanBrains {
                brains, s, diag, ..
            } = pb;
            for &w in &due_ids {
                let i = worms[w].index.min(MAX_PLAYERS - 1);
                decide(&mut brains[i], s, *diag, &worms[w], world, now);
            }
        } else {
            decide_parallel(pb, worms, &due_ids, threads.min(heavy), world, now);
        }
    }
    for &w in ids {
        let i = worms[w].index.min(MAX_PLAYERS - 1);
        drive(pb, i, &mut worms[w], world, now);
    }
}

#[cfg(not(target_arch = "wasm32"))]
fn decide_parallel(
    pb: &mut PlanBrains,
    worms: &[Worm],
    due_ids: &[usize],
    threads: usize,
    world: &AiWorld,
    now: f64,
) {
    let PlanBrains {
        brains,
        s,
        extra,
        diag,
    } = pb;
    let diag = *diag;
    while extra.len() + 1 < threads {
        extra.push(Scratch::default());
    }
    for x in extra.iter_mut().take(threads - 1) {
        if x.fine.built_at != s.fine.built_at {
            x.fine.copy_map_from(&s.fine);
            x.quick.copy_map_from(&s.quick);
        }
    }
    // Hand every worm's brain to one worker, round robin.
    let mut slots: Vec<Option<&mut Brain>> = brains.iter_mut().map(Some).collect();
    let mut buckets: Vec<Vec<(usize, &mut Brain)>> = (0..threads).map(|_| Vec::new()).collect();
    for (k, &w) in due_ids.iter().enumerate() {
        let i = worms[w].index.min(MAX_PLAYERS - 1);
        if let Some(brain) = slots[i].take() {
            buckets[k % threads].push((w, brain));
        }
    }
    let mut scratches: Vec<&mut Scratch> = std::iter::once(s)
        .chain(extra.iter_mut().take(threads - 1))
        .collect();
    std::thread::scope(|scope| {
        let first_scratch = scratches.remove(0);
        let first_bucket = buckets.remove(0);
        for (scratch, bucket) in scratches.into_iter().zip(buckets) {
            scope.spawn(move || {
                for (w, brain) in bucket {
                    decide(brain, scratch, diag, &worms[w], world, now);
                }
            });
        }
        for (w, brain) in first_bucket {
            decide(brain, first_scratch, diag, &worms[w], world, now);
        }
    });
}

#[cfg(target_arch = "wasm32")]
fn decide_parallel(
    pb: &mut PlanBrains,
    worms: &[Worm],
    due_ids: &[usize],
    _threads: usize,
    world: &AiWorld,
    now: f64,
) {
    let PlanBrains {
        brains, s, diag, ..
    } = pb;
    for &w in due_ids {
        let i = worms[w].index.min(MAX_PLAYERS - 1);
        decide(&mut brains[i], s, *diag, &worms[w], world, now);
    }
}

/// Traveller ghosts through trails and warper wraps at the border only while
/// fire is held and mana lasts; hold fire just for the frames in which the
/// current course would end in a collision.
fn ghost_guard(pb: &mut PlanBrains, i: usize, worm: &Worm, world: &AiWorld, now: f64) -> bool {
    if worm.mana <= MANA_FLOOR + 1.0 {
        return false;
    }
    let speed = move_speed(worm);
    if speed <= 0.0 {
        return false;
    }
    let dy = Dyn::for_speed(speed);
    let env = Env::new(world.grid.cells(), &[], &[]);
    pb.s.ov.fresh();
    let mut m = Mover::new(
        worm.x,
        worm.y,
        worm.heading,
        speed,
        worm.index as u8,
        0,
        &[],
    );
    let dir = pb.brains[i].dir_at(now);
    let dead = !m.macro_step(&mut pb.s.ov, &env, dir, &dy, 0.0, None);
    dead && (worm.job == Job::Traveller || jobs::near_border(worm, 14.0))
}

/// Pursuit range (px): nearer than this the duel search takes over, farther
/// the enemy is not worth a detour.
const PURSUE_NEAR: f64 = 90.0;
const PURSUE_FAR: f64 = 700.0;
/// Macro steps a pursuit course must survive to be taken (about 2 s).
const PURSUE_STEPS: usize = 15;
/// In front of the enemy within this angle off its heading, approach beside
/// it by this many px instead of head-on.
const PURSUE_CONE: f64 = 40.0;
const PURSUE_SIDE: f64 = 90.0;

/// A course straight at where the nearest enemy head will be in a second:
/// turn only when the error is more than half a turn step (so it never
/// flips between left and right), otherwise go straight. `None` when no
/// enemy is in range or the course would crash within [`PURSUE_STEPS`].
fn pursuit_path(
    ov: &mut Overlay,
    env: &Env,
    start: Mover,
    dy: &Dyn,
    hostile: &[&Worm],
) -> Option<Vec<i8>> {
    let target = hostile
        .iter()
        .map(|e| {
            let (s, c) = e.heading.to_radians().sin_cos();
            let v = move_speed(e);
            let (px, py) = (e.x + c * v, e.y + s * v);
            // Coming at its nose is coming down its fire line: when I am in
            // front of it, aim for a point beside it, on my side.
            let to_me = (start.y - e.y).atan2(start.x - e.x).to_degrees();
            let off = (to_me - e.heading + 540.0).rem_euclid(360.0) - 180.0;
            if off.abs() < PURSUE_CONE {
                let side = if off >= 0.0 { 1.0 } else { -1.0 };
                let (ss, cc) = (e.heading + side * 90.0).to_radians().sin_cos();
                (px + cc * PURSUE_SIDE, py + ss * PURSUE_SIDE)
            } else {
                (px, py)
            }
        })
        .min_by(|a, b| {
            let da = (a.0 - start.x).hypot(a.1 - start.y);
            let db = (b.0 - start.x).hypot(b.1 - start.y);
            da.total_cmp(&db)
        })?;
    let d = (target.0 - start.x).hypot(target.1 - start.y);
    if !(PURSUE_NEAR..=PURSUE_FAR).contains(&d) {
        return None;
    }
    let half_turn = TURN_RATE * dy.tau * 0.5;
    let mut m = start;
    ov.fresh();
    let mut dirs = Vec::with_capacity(PURSUE_STEPS);
    for k in 0..PURSUE_STEPS {
        let bearing = (target.1 - m.y).atan2(target.0 - m.x).to_degrees();
        let err = (bearing - m.heading + 540.0).rem_euclid(360.0) - 180.0;
        let dir = if err > half_turn {
            1
        } else if err < -half_turn {
            -1
        } else {
            0
        };
        if !m.macro_step(ov, env, dir, dy, k as f64 * dy.tau, None) {
            return None;
        }
        dirs.push(dir);
    }
    Some(dirs)
}

/// Killer fireballs and rockets as timed keep-outs.
pub(super) fn projectile_foes(me: &Worm, world: &AiWorld, out: &mut Vec<Foe>) {
    for f in &world.entities.killer_fireballs {
        if f.owner == me.index || (f.x - me.x).hypot(f.y - me.y) > 400.0 {
            continue;
        }
        let v = KILLER_FIREBALL_PX_PER_S_AT_50 * world.scale / 50.0;
        let (sin, cos) = f.angle.to_radians().sin_cos();
        for k in 0..=26 {
            let t = k as f64 * 0.03;
            out.push(Foe {
                x: f.x + cos * v * t,
                y: f.y + sin * v * t,
                t,
                radius: KILLER_FIREBALL_KILL_RADIUS + 4.0,
                persists: false,
            });
        }
    }
    for r in &world.entities.rockets {
        if r.owner == me.index || me.anti_rocket || r.exploding {
            continue;
        }
        let (dx, dy) = (me.x - r.x, me.y - r.y);
        let d = dx.hypot(dy);
        if !(1.0..=300.0).contains(&d) {
            continue;
        }
        let v = ROCKET_PX_PER_S_AT_50 * world.scale / 50.0;
        for k in 0..=24 {
            let t = k as f64 * 0.05;
            let run = (v * t).min(d);
            out.push(Foe {
                x: r.x + dx / d * run,
                y: r.y + dy / d * run,
                t,
                radius: ROCKET_KILL_RADIUS + 5.0,
                persists: false,
            });
        }
    }
}

/// Enemies that carry the killer job may shoot along their heading: keep
/// out of that line at the moment a fireball would pass.
pub(super) fn fire_lines(me: &Worm, world: &AiWorld, out: &mut Vec<Foe>) {
    let v = KILLER_FIREBALL_PX_PER_S_AT_50 * world.scale / 50.0;
    for e in enemies(me, world) {
        if e.job != Job::Killer || e.mana < 20.0 + MANA_FLOOR {
            continue;
        }
        // One fireball at a time: while the enemy's is in flight (it is a
        // `projectile_foes` entry) it cannot fire again.
        if world
            .entities
            .killer_fireballs
            .iter()
            .any(|f| f.owner == e.index)
        {
            continue;
        }
        let d0 = (e.x - me.x).hypot(e.y - me.y);
        if d0 > 220.0 {
            continue;
        }
        let (sin, cos) = e.heading.to_radians().sin_cos();
        let mut d = 12.0;
        while d < 220.0 {
            out.push(Foe {
                x: e.x + cos * d,
                y: e.y + sin * d,
                t: d / v,
                radius: KILLER_FIREBALL_KILL_RADIUS + 5.0,
                persists: false,
            });
            d += 5.0;
        }
    }
}

/// Enemy heads driving straight on, as moving keep-outs.
pub(super) fn head_foes(me: &Worm, world: &AiWorld, skip: Option<usize>, out: &mut Vec<Foe>) {
    let mut near: Vec<(f64, &Worm)> = enemies(me, world)
        .filter(|e| Some(e.index) != skip)
        .map(|e| ((e.x - me.x).hypot(e.y - me.y), e))
        .filter(|(d, _)| *d < 240.0)
        .collect();
    near.sort_by(|a, b| a.0.total_cmp(&b.0));
    for (_, e) in near.iter().take(4) {
        let v = move_speed(e);
        let (sin, cos) = e.heading.to_radians().sin_cos();
        for k in 0..8 {
            let t = k as f64 * 0.07;
            let (x, y) = (e.x + cos * v * t, e.y + sin * v * t);
            if k > 0 && !world.grid.is_empty(x.round() as i32, y.round() as i32) {
                break;
            }
            out.push(Foe {
                x,
                y,
                t,
                radius: 5.5,
                persists: true,
            });
        }
    }
}

fn fill_params(kn: &Knobs) -> Params {
    Params {
        width: kn.width,
        depth: kn.depth,
        gap: 1.0,
        hug_w: 1.0,
        open_w: 0.0,
        open_cap: 0.0,
        turn_w: 0.1,
        switch_w: 0.3,
        per_opening: kn.width,
    }
}

fn open_params(kn: &Knobs) -> Params {
    Params {
        width: kn.width,
        depth: kn.depth,
        gap: 0.0,
        hug_w: 0.0,
        open_w: 0.25,
        open_cap: 5.0,
        turn_w: 0.05,
        switch_w: 0.1,
        per_opening: 3,
    }
}

fn decide(brain: &mut Brain, s: &mut Scratch, diag: bool, worm: &Worm, world: &AiWorld, now: f64) {
    let kn = knobs(worm.kind, worm.cpu_style());
    let speed = move_speed(worm);
    let dy = Dyn::for_speed(speed);
    brain.next_decide = now + f64::from(kn.replan_frames) / 60.0;
    brain.tau = dy.tau;
    brain.t0 = now;
    if speed <= 0.0 {
        brain.dirs.clear();
        // Standing still (the pauser's own hold, or frozen): keep checking
        // that holding is still safe, `finish` is not reached from here.
        if brain.holding && worm.job == Job::Pauser && !pause_is_safe(worm, world) {
            brain.fire = false;
            brain.holding = false;
        }
        return;
    }
    if now < brain.escape_until {
        // Digging out: straight on through the gap.
        brain.dirs.clear();
        brain.dirs.resize(8, 0);
        brain.behaviour = Behaviour::Roam;
        return;
    }
    prof::decision();
    let prepare = prof::span(prof::Stage::Prepare);

    let discs = if kn.aware {
        hazards(worm, world)
    } else {
        Vec::new()
    };
    let mut foes: Vec<Foe> = Vec::new();
    if kn.aware {
        head_foes(worm, world, None, &mut foes);
        projectile_foes(worm, world, &mut foes);
        if kn.foresee {
            fire_lines(worm, world, &mut foes);
        }
    }
    prof::sizes(discs.len(), foes.len());
    let hostile: Vec<&Worm> = enemies(worm, world).collect();
    let heads: Vec<u32> = hostile.iter().map(|e| s.fine.cell_of(e.x, e.y)).collect();
    let my_cell = s.fine.cell_of(worm.x, worm.y);
    let sealed = heads.is_empty() || (kn.fill && !s.fine.reaches_any(my_cell, &heads));
    // Only a worm alone in its region can afford to look less often.
    let calm = sealed;
    brain.next_decide = now
        + f64::from(if calm {
            kn.calm_frames
        } else {
            kn.replan_frames
        }) / 60.0;
    let mut kn = kn;
    if calm && kn.calm_frames != kn.replan_frames {
        kn.width = (kn.width * 2 / 3).max(4);
    }

    let env = Env::new(world.grid.cells(), &discs, &foes);
    let params = if sealed && kn.fill {
        fill_params(&kn)
    } else {
        open_params(&kn)
    };
    let start = Mover::new(
        worm.x,
        worm.y,
        worm.heading,
        speed,
        worm.index as u8,
        0,
        &discs,
    );
    drop(prepare);
    let beam = prof::span(prof::Stage::Beam);
    s.ov.fresh();
    s.beam.search(&mut s.ov, &env, &s.fine, start, &dy, &params);
    drop(beam);

    let judged = s.beam.leaves.len().min(kn.judged);
    if sealed {
        let fill = prof::span(prof::Stage::Fill);
        let pick = s.fill(judged);
        drop(fill);
        s.beam.path(pick, &mut s.path);
        let imminent = s.beam.depth(pick) as f64 * dy.px < ESCAPE_PX;
        let region = if diag {
            f64::from(s.fine.area(my_cell, &[]))
        } else {
            0.0
        };
        let dbg = [
            Behaviour::Fill.index() as f64,
            region,
            f64::from(u8::from(heads.is_empty())),
            s.beam.depth(pick) as f64 * dy.px,
            0.0,
        ];
        return finish(
            brain,
            worm,
            world,
            now,
            &kn,
            &s.path,
            imminent,
            dbg,
            Behaviour::Fill,
        );
    }
    if kn.pursue && !sealed {
        if let Some(dirs) = pursuit_path(&mut s.ov, &env, start, &dy, &hostile) {
            s.path.clear();
            s.path.extend_from_slice(&dirs);
            let dbg = [
                Behaviour::Roam.index() as f64,
                0.0,
                0.0,
                s.path.len() as f64 * dy.px,
                0.0,
            ];
            return finish(
                brain,
                worm,
                world,
                now,
                &kn,
                &s.path,
                false,
                dbg,
                Behaviour::Roam,
            );
        }
    }
    let roam = prof::span(prof::Stage::Roam);
    let scored = s.roam(&kn, &dy, &hostile, judged);
    drop(roam);
    if trace::wants_dump(now) {
        trace::dump_decision(s, now, worm, world, &hostile, &scored, &env, &discs, &dy);
    }
    if let Some(adv) = Scratch::adversary(&kn, worm, &hostile) {
        let duel = prof::span(prof::Stage::Duel);
        let (value, imminent) =
            s.duel(&kn, worm, world, &hostile, adv, &scored, start, &discs, &dy);
        drop(duel);
        let dbg = [
            Behaviour::Duel.index() as f64,
            0.0,
            0.0,
            s.path.len() as f64 * dy.px,
            value,
        ];
        return finish(
            brain,
            worm,
            world,
            now,
            &kn,
            &s.path,
            imminent,
            dbg,
            Behaviour::Duel,
        );
    }
    let pick = scored.first().map_or(0, |x| x.1);
    s.beam.path(pick, &mut s.path);
    let imminent = s.beam.depth(pick) as f64 * dy.px < ESCAPE_PX;
    let dbg = [
        Behaviour::Roam.index() as f64,
        0.0,
        0.0,
        s.beam.depth(pick) as f64 * dy.px,
        0.0,
    ];
    finish(
        brain,
        worm,
        world,
        now,
        &kn,
        &s.path,
        imminent,
        dbg,
        Behaviour::Roam,
    )
}

/// Pauser (Q4): alone in a region, standing still adds up to 16 s to my life
/// without using any of my space, so the enemy has to run out first. Safe
/// while nothing of another owner is in flight near me and a rocket (which
/// homes) is not around; needs mana for the hold.
fn pause_is_safe(me: &Worm, world: &AiWorld) -> bool {
    if me.mana < 6.0 {
        return false;
    }
    let e = world.entities;
    let near = |x: f64, y: f64| (x - me.x).hypot(y - me.y) < 150.0;
    !(e.killer_fireballs
        .iter()
        .any(|f| f.owner != me.index && near(f.x, f.y))
        || e.bullets
            .iter()
            .any(|b| b.owner != me.index && near(b.x, b.y))
        || e.shooter_volleys.iter().any(|v| v.owner != me.index)
        || e.lasers.iter().any(|l| l.owner != me.index)
        || e.rockets.iter().any(|r| r.owner != me.index)
        || e.atomics.iter().any(|a| a.owner != me.index)
        || e.viruses
            .iter()
            .any(|v| v.owner != me.index && near(v.x, v.y)))
}

/// Store the chosen plan and run the job logic.
#[allow(clippy::too_many_arguments)]
fn finish(
    brain: &mut Brain,
    worm: &Worm,
    world: &AiWorld,
    now: f64,
    kn: &Knobs,
    path: &[i8],
    imminent: bool,
    dbg: [f64; 5],
    behaviour: Behaviour,
) {
    trace::decision(worm, now, behaviour, &dbg, path);
    brain.behaviour = behaviour;
    brain.dirs.clear();
    brain.dirs.extend_from_slice(path);
    brain.dbg = dbg;

    let _jobs = prof::span(prof::Stage::Jobs);
    let want = if kn.jobs {
        if kn.patient
            && worm.job == Job::Pauser
            && behaviour == Behaviour::Fill
            && pause_is_safe(worm, world)
        {
            Want::Hold
        } else {
            jobs::want_with(worm, world, imminent, kn.offence, kn.aim_lead)
        }
    } else {
        Want::Idle
    };
    match want {
        Want::Idle => {
            if brain.holding {
                brain.fire = false;
                brain.holding = false;
            }
        }
        Want::Hold => {
            brain.fire = true;
            brain.holding = true;
            brain.fire_off_at = f64::INFINITY;
        }
        Want::Pulse => {
            if brain.holding {
                brain.fire = false;
                brain.holding = false;
            }
            if now >= brain.pulse_ready_at && !brain.fire {
                brain.fire = true;
                brain.fire_off_at = now + jobs::PULSE_HOLD;
                brain.pulse_ready_at = now + jobs::cooldown(worm.job);
                if imminent && matches!(worm.job, Job::Killer | Job::Shooter) {
                    brain.escape_until = now + ESCAPE_HOLD_S;
                    brain.dirs.fill(0);
                }
            }
        }
    }
}
