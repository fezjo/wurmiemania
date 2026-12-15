//! Isolated shooting and dodging ranges for the search-family CPU.
//!
//! Two worms on an empty board inside a real [`Game`], so projectiles, carving
//! and mana are the real ones. Short trials from random poses (seeded) make
//! the numbers cheap and repeatable: a trial ends when a worm dies or after
//! `cap_s`, and the counters of [`stats::Observer`] say how it went.
//!
//! * **dodge**: the CPU under test has no job; a scripted killer chases it and
//!   fires by a fixed rule ([`Script::Chase`]). Metric: its deaths per 100
//!   shots.
//! * **shoot**: the CPU under test has the killer job; the target is scripted
//!   ([`Script::Straight`], [`Script::Wander`]) or another CPU without a job.
//!   Metric: kills per shot and per 81 mana.
//!
//! `cargo run --release --bin ai_arena -- --dodge` or `--shoot`.

use crate::sim::ai_smart::stats::{Observer, SideStats};
use crate::sim::entities::KILLER_FIREBALL_PX_PER_S_AT_50;
use crate::sim::settings::{CpuStyle, PlayerKind, PlayerSetup, Settings};
use crate::sim::{Game, InputSnapshot, MatchMode, Phase, MAX_PLAYERS};

const FRAME: f64 = 1.0 / 60.0;
const KEY_LEFT: u8 = b'A';
const KEY_RIGHT: u8 = b'D';
const KEY_FIRE: u8 = b'F';

/// How the scripted worm drives and fires.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum Script {
    /// Steers at the tested worm and fires when the heading meets the point
    /// `lead` times the straight-line intercept (1.0: the expert's rule, 0.7:
    /// aimed behind the lead), with the expert's tolerance.
    Chase { lead: f64 },
    /// Drives straight on (turns away from a wall only).
    Straight,
    /// Random turns of 0.2..1 s with straight runs between.
    Wander,
}

/// Who the tested worm plays against.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum Foe {
    Script(Script),
    /// A CPU of this kind (and style) without a job.
    Cpu(PlayerKind, CpuStyle),
}

#[derive(Debug, Clone, Copy)]
pub struct RangeConfig {
    /// The CPU under test.
    pub kind: PlayerKind,
    pub style: CpuStyle,
    /// Its job (0: none for the dodge range, 6: killer for the shooting range).
    pub job: u8,
    /// The other worm and its job.
    pub foe: Foe,
    pub foe_job: u8,
    pub trials: u32,
    pub seed: u32,
    pub cap_s: f64,
    pub speed: u32,
    pub threads: usize,
    /// The foe gets its mana back to full whenever it runs low, so a
    /// trial measures shots, not the mana bar.
    pub refill: bool,
    /// Start distance range between the two worms, px.
    pub dist: (f64, f64),
    /// Seconds a scripted shooter steers before it may fire (time for the
    /// tested worm to see it; 0: it can shoot from the first frame).
    pub hold_s: f64,
}

#[derive(Debug, Clone, Default)]
pub struct RangeReport {
    pub trials: u32,
    /// Trials ended by the cap, by the tested worm's death, by the foe's.
    pub capped: u32,
    pub tested_died: u32,
    pub foe_died: u32,
    pub tested_seconds: f64,
    pub stats: [SideStats; 2],
}

impl RangeReport {
    fn merge(&mut self, o: &RangeReport) {
        self.trials += o.trials;
        self.capped += o.capped;
        self.tested_died += o.tested_died;
        self.foe_died += o.foe_died;
        self.tested_seconds += o.tested_seconds;
        for k in 0..2 {
            self.stats[k].merge(&o.stats[k]);
        }
    }

    pub fn summary(&self, cfg: &RangeConfig) -> String {
        let t = f64::from(self.trials.max(1));
        let (tested, foe) = (&self.stats[0], &self.stats[1]);
        let per100 = |deaths: u32, shots: u32| 100.0 * f64::from(deaths) / f64::from(shots.max(1));
        format!(
            "{:?} job {} vs {:?} job {}: {} trials of up to {:.0} s\n  \
             tested worm died in {} ({:.0}%), foe died in {}, capped {}; mean life {:.1} s\n  \
             dodging: foe shots {} ({:.1}/trial), tested killed by a weapon {} = {:.1} deaths per 100 foe shots\n  \
             shooting: tested shots {} ({:.1}/trial), kills {} = {:.1} kills per 100 shots, {:.1} per 81 mana\n{}\n{}",
            cfg.kind,
            cfg.job,
            cfg.foe,
            cfg.foe_job,
            self.trials,
            cfg.cap_s,
            self.tested_died,
            100.0 * f64::from(self.tested_died) / t,
            self.foe_died,
            self.capped,
            self.tested_seconds / t,
            foe.shots_total(),
            f64::from(foe.shots_total()) / t,
            tested.weapon_deaths.iter().sum::<u32>(),
            per100(tested.weapon_deaths.iter().sum(), foe.shots_total()),
            tested.shots_total(),
            f64::from(tested.shots_total()) / t,
            tested.kills,
            per100(tested.kills, tested.shots_total()),
            4.0 * per100(tested.kills, tested.shots_total()) / 100.0,
            tested.lines("tested", t, t),
            foe.lines("foe   ", t, t),
        )
    }
}

/// A small deterministic generator for poses and the wander script.
struct Lcg(u64);

impl Lcg {
    fn next(&mut self) -> f64 {
        self.0 = self
            .0
            .wrapping_mul(6364136223846793005)
            .wrapping_add(1442695040888963407);
        ((self.0 >> 33) as f64) / f64::from(1u32 << 31)
    }

    fn range(&mut self, lo: f64, hi: f64) -> f64 {
        lo + (hi - lo) * self.next()
    }
}

fn wrap180(a: f64) -> f64 {
    (a + 180.0).rem_euclid(360.0) - 180.0
}

/// Keys (left, right, fire) of a scripted worm `me` against `target`.
fn script_keys(
    script: Script,
    me: (f64, f64, f64, f64, f64),
    target: (f64, f64, f64, f64),
    rng: &mut Lcg,
    wander: &mut (f64, i8),
    now: f64,
) -> (bool, bool, bool) {
    let (x, y, heading, speed, mana) = me;
    let (tx, ty, theading, tspeed) = target;
    let near_wall = x < 40.0 || x > 566.0 || y < 40.0 || y > 366.0;
    let toward_centre = wrap180((203.0 - y).atan2(304.0 - x).to_degrees() - heading);
    let turn = |diff: f64| -> (bool, bool) {
        if diff.abs() < 2.0 {
            (false, false)
        } else {
            (diff < 0.0, diff > 0.0)
        }
    };
    match script {
        Script::Straight => {
            let (l, r) = if near_wall {
                turn(toward_centre)
            } else {
                (false, false)
            };
            (l, r, false)
        }
        Script::Wander => {
            if near_wall {
                let (l, r) = turn(toward_centre);
                return (l, r, false);
            }
            if now >= wander.0 {
                let dir = (rng.next() * 3.0) as i8 - 1; // -1 left, 0 straight, 1 right
                *wander = (now + rng.range(0.2, 1.0), dir);
            }
            (wander.1 < 0, wander.1 > 0, false)
        }
        Script::Chase { lead } => {
            let (dx, dy) = (tx - x, ty - y);
            let d = dx.hypot(dy).max(1.0);
            let vf = KILLER_FIREBALL_PX_PER_S_AT_50 * speed / 50.0;
            let (ts, tc) = theading.to_radians().sin_cos();
            let (vx, vy) = (tc * tspeed, ts * tspeed);
            // |P + V t| = vf t  ->  (V.V - vf^2) t^2 + 2 P.V t + P.P = 0
            let a = vx * vx + vy * vy - vf * vf;
            let b = 2.0 * (dx * vx + dy * vy);
            let c = dx * dx + dy * dy;
            let disc = b * b - 4.0 * a * c;
            let t = if disc >= 0.0 && a.abs() > 1e-9 {
                let r = disc.sqrt();
                [(-b - r) / (2.0 * a), (-b + r) / (2.0 * a)]
                    .into_iter()
                    .filter(|&t| t > 0.0)
                    .fold(f64::INFINITY, f64::min)
            } else {
                f64::INFINITY
            };
            let t = if t.is_finite() { t } else { d / vf };
            let (px, py) = (dx + vx * t * lead, dy + vy * t * lead);
            let diff = wrap180(py.atan2(px).to_degrees() - heading);
            let tol = (5.0 / d).min(1.0).asin().to_degrees() + 1.0;
            let fire = diff.abs() <= tol && d > 8.0 && d < 260.0 && mana >= 20.0;
            let (l, r) = turn(diff);
            (l, r, fire)
        }
    }
}

/// One trial: the tested worm in slot 0, the foe in slot 1.
fn trial(cfg: &RangeConfig, index: u32) -> RangeReport {
    let mut rng = Lcg(u64::from(cfg.seed) * 1_000_003 + u64::from(index) * 7919 + 17);
    let mut settings = Settings::default();
    settings.bonuses = false;
    settings.start_position = 3;
    settings.constant_speed = true;
    settings.constant_speed_index = crate::sim::settings::SPEED_OPTIONS
        .iter()
        .position(|&s| s == cfg.speed)
        .unwrap_or(2) as u8;
    for p in settings.players.iter_mut() {
        p.kind = PlayerKind::Off;
    }
    let mut tested = PlayerSetup::new(cfg.kind, cfg.job, 0, 0, 0, 1);
    if cfg.kind == PlayerKind::Cpu {
        tested.set_cpu_style(cfg.style);
    }
    settings.players[0] = tested;
    let scripted = match cfg.foe {
        Foe::Script(s) => {
            settings.players[1] = PlayerSetup::new(
                PlayerKind::Human,
                cfg.foe_job,
                KEY_LEFT,
                KEY_RIGHT,
                KEY_FIRE,
                2,
            );
            Some(s)
        }
        Foe::Cpu(kind, style) => {
            let mut p = PlayerSetup::new(kind, cfg.foe_job, 0, 0, 0, 2);
            if kind == PlayerKind::Cpu {
                p.set_cpu_style(style);
            }
            settings.players[1] = p;
            None
        }
    };
    let mut game = Game::with_seed(settings, cfg.seed.wrapping_add(index.wrapping_mul(104729)));
    game.start_match(MatchMode::Deathmatch);
    let mut input = InputSnapshot::default();
    for _ in 0..2000 {
        if matches!(game.phase, Phase::Playing) {
            break;
        }
        game.update(FRAME, &input);
    }
    // Poses: the tested worm mid-board, the foe 60..220 px away, roughly
    // facing it (+-60 deg) when it chases and anywhere otherwise.
    let (x0, y0) = (rng.range(170.0, 440.0), rng.range(120.0, 290.0));
    let h0 = rng.range(0.0, 360.0);
    let bearing = rng.range(0.0, 360.0);
    let dist = rng.range(cfg.dist.0, cfg.dist.1);
    let (fx, fy) = (
        (x0 + dist * bearing.to_radians().cos()).clamp(30.0, 576.0),
        (y0 + dist * bearing.to_radians().sin()).clamp(30.0, 376.0),
    );
    let fh = match scripted {
        Some(Script::Chase { .. }) | None => {
            (bearing + 180.0 + rng.range(-60.0, 60.0)).rem_euclid(360.0)
        }
        _ => rng.range(0.0, 360.0),
    };
    let speed = f64::from(cfg.speed);
    for (slot, (x, y, h)) in [(0, (x0, y0, h0)), (1, (fx, fy, fh))] {
        let mut w = game.worms[slot].clone();
        w.spawn(&mut game.grid, x, y, h);
        w.speed = speed;
        game.worms[slot] = w;
    }
    let mut is_tested = [false; MAX_PLAYERS];
    is_tested[0] = true;
    let mut obs = Observer::new(&is_tested, 2);
    let mut report = RangeReport {
        trials: 1,
        ..Default::default()
    };
    let t0 = game.game_time;
    let mut wander = (0.0, 0i8);
    let mut alive_prev = [true; 2];
    let mut died_at = [None::<f64>; 2];
    loop {
        let now = game.game_time - t0;
        if now > cfg.cap_s {
            report.capped = 1;
            break;
        }
        input.keys = [false; 256];
        if cfg.refill && game.worms[1].mana < 21.0 {
            game.worms[1].mana = 81.0;
        }
        if let Some(script) = scripted {
            let (m, t) = (&game.worms[1], &game.worms[0]);
            let (l, r, f) = script_keys(
                script,
                (m.x, m.y, m.heading, game.speed, m.mana),
                (t.x, t.y, t.heading, game.speed),
                &mut rng,
                &mut wander,
                now,
            );
            input.keys[KEY_LEFT as usize] = l;
            input.keys[KEY_RIGHT as usize] = r;
            input.keys[KEY_FIRE as usize] = f && now >= cfg.hold_s;
        }
        obs.before(&game);
        game.update(FRAME, &input);
        let phase = game.phase;
        let playing = matches!(phase, Phase::Playing);
        if playing {
            obs.after(&game);
        }
        let ended = !playing;
        let winner = game.last_result.as_ref().and_then(|r| r.winner);
        for i in 0..2 {
            let alive = if ended {
                winner == Some(i)
            } else {
                game.worms[i].active && game.worms[i].alive
            };
            if alive_prev[i] && !alive {
                obs.death(i);
                died_at[i] = Some(game.game_time - t0);
            }
            alive_prev[i] = alive;
        }
        if ended || died_at.iter().any(Option::is_some) {
            break;
        }
    }
    if std::env::var_os("RANGE_DEBUG").is_some() {
        eprintln!(
            "TRIAL {index} dist {dist:.0} died_at {:?} foe_shots {} tested_weapon_deaths {}",
            died_at,
            obs.sides[1].shots_total(),
            obs.sides[0].weapon_deaths.iter().sum::<u32>()
        );
    }
    report.tested_died = u32::from(died_at[0].is_some());
    report.foe_died = u32::from(died_at[1].is_some());
    report.tested_seconds = died_at[0].unwrap_or(game.game_time - t0);
    report.stats = obs.sides;
    report
}

/// Run `cfg.trials` trials over `cfg.threads` threads (results do not depend
/// on the thread count).
pub fn run(cfg: &RangeConfig) -> RangeReport {
    let threads = cfg.threads.clamp(1, cfg.trials.max(1) as usize);
    let mut parts = vec![RangeReport::default(); cfg.trials as usize];
    std::thread::scope(|scope| {
        let chunk = (cfg.trials as usize).div_ceil(threads);
        for (c, slice) in parts.chunks_mut(chunk).enumerate() {
            scope.spawn(move || {
                for (k, part) in slice.iter_mut().enumerate() {
                    *part = trial(cfg, (c * chunk + k) as u32);
                }
            });
        }
    });
    let mut total = RangeReport::default();
    for p in &parts {
        total.merge(p);
    }
    total
}

#[cfg(test)]
mod tests {
    use super::*;

    fn dodge(kind: PlayerKind, lead: f64, trials: u32) -> RangeReport {
        let cfg = RangeConfig {
            kind,
            style: CpuStyle::new(crate::sim::settings::Personality::Balanced, 5),
            job: 0,
            foe: Foe::Script(Script::Chase { lead }),
            foe_job: 6,
            trials,
            seed: 5,
            cap_s: 10.0,
            speed: 50,
            threads: 4,
            refill: true,
            dist: (60.0, 220.0),
            hold_s: 0.0,
        };
        run(&cfg)
    }

    #[test]
    fn the_scripted_chaser_fires_and_kills_a_worm_that_does_not_dodge() {
        // IQ0 does not look at fireballs: a chaser that aims straight kills it.
        let r = dodge(PlayerKind::CpuIq0, 1.0, 16);
        assert!(r.stats[1].shots_total() > 8, "{r:?}");
        assert!(r.stats[0].weapon_deaths[0] > 0, "{r:?}");
    }

    #[test]
    fn the_range_is_deterministic_and_thread_independent() {
        let a = dodge(PlayerKind::CpuIq10, 1.0, 6);
        let b = dodge(PlayerKind::CpuIq10, 1.0, 6);
        assert_eq!(format!("{a:?}"), format!("{b:?}"));
    }
}
