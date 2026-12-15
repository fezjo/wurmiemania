use super::*;
use crate::sim::bonus::BonusSlot;
use crate::sim::entities::Entities;
use crate::sim::grid::Grid;
use crate::sim::settings::PlayerSetup;
use crate::sim::worm::physics_dt;

struct Field {
    grid: Grid,
    worms: Vec<Worm>,
    ents: Entities,
    bonuses: Vec<BonusSlot>,
}

impl Field {
    fn new() -> Self {
        Self {
            grid: Grid::new(),
            worms: Vec::new(),
            ents: Entities::new(),
            bonuses: Vec::new(),
        }
    }

    /// A `cpu` worm of difficulty `level` (1..=5).
    fn add(&mut self, level: u8, x: f64, y: f64, heading: f64) {
        let i = self.worms.len();
        let mut setup = PlayerSetup::new(PlayerKind::Cpu, 0, 0, 0, 0, i as u8 + 1);
        setup.set_cpu_style(CpuStyle::new(Personality::Balanced, level));
        let mut w = Worm::from_setup(i, &setup, 0x00ff00);
        w.spawn(&mut self.grid, x, y, heading);
        w.speed = 50.0;
        self.worms.push(w);
    }

    /// A still enemy driven by nothing (the original IQ0 kind, never updated
    /// by `step`).
    fn add_iq0(&mut self, x: f64, y: f64, heading: f64) {
        let i = self.worms.len();
        let setup = PlayerSetup::new(PlayerKind::CpuIq0, 0, 0, 0, 0, i as u8 + 1);
        let mut w = Worm::from_setup(i, &setup, 0x00ff00);
        w.spawn(&mut self.grid, x, y, heading);
        w.speed = 50.0;
        self.worms.push(w);
    }

    /// One frame: every plan worm decides, then everybody moves.
    fn step(&mut self, brains: &mut PlanBrains, now: f64, dt: f64) {
        for i in 0..self.worms.len() {
            if !self.worms[i].alive || !self.worms[i].kind.is_plan() {
                continue;
            }
            let snapshot = self.worms.clone();
            let world = AiWorld {
                grid: &self.grid,
                worms: &snapshot,
                entities: &self.ents,
                bonuses: &self.bonuses,
                team_mode: false,
                scale: 50.0,
            };
            update(brains, &mut self.worms[i], &world, now);
        }
        for w in self.worms.iter_mut() {
            w.update(&mut self.grid, physics_dt(dt));
        }
    }
}

const LEVELS: [u8; 5] = [1, 2, 3, 4, 5];

#[test]
fn levels_get_more_search_and_the_stronger_ones_play_a_minute_alone() {
    for pair in LEVELS.windows(2) {
        let knobs_of = |l: u8| knobs(PlayerKind::Cpu, CpuStyle::new(Personality::Balanced, l));
        let (lo, hi) = (knobs_of(pair[0]), knobs_of(pair[1]));
        assert!(hi.depth >= lo.depth && hi.width >= lo.width);
        assert!(hi.replan_frames <= lo.replan_frames);
    }
    // Level 1 is the weak one and may crash; the others must not.
    for kind in &LEVELS[1..] {
        let mut f = Field::new();
        f.add(*kind, 300.0, 200.0, 0.0);
        let mut brains = PlanBrains::default();
        for frame in 0..3600 {
            f.step(&mut brains, frame as f64 / 60.0, 1.0 / 60.0);
            assert!(f.worms[0].alive, "{kind:?} died after {frame} frames");
        }
    }
}

#[test]
fn a_worm_sealed_in_a_pocket_fills_it() {
    // A 120 x 120 pocket walled off by another colour. A wanderer dies within
    // seconds; a space filler lasts far longer.
    for kind in [2u8, 4] {
        let mut f = Field::new();
        for k in 0..=124 {
            for (x, y) in [
                (200 + k, 100),
                (200 + k, 224),
                (200, 100 + k),
                (324, 100 + k),
            ] {
                f.grid.set(x, y, 9);
                f.grid.set(x + 1, y + 1, 9);
            }
        }
        f.add(kind, 262.0, 162.0, 30.0);
        let mut brains = PlanBrains::default();
        let mut frames = 0;
        while f.worms[0].alive && frames < 3600 {
            f.step(&mut brains, frames as f64 / 60.0, 1.0 / 60.0);
            frames += 1;
        }
        assert!(
            frames > 25 * 60,
            "{kind:?} lasted only {:.1} s",
            frames as f64 / 60.0
        );
    }
}

#[test]
fn decisions_are_deterministic() {
    let run = || {
        let mut f = Field::new();
        f.add(4, 200.0, 150.0, 30.0);
        f.add(3, 400.0, 250.0, 200.0);
        let mut brains = PlanBrains::default();
        for frame in 0..900 {
            f.step(&mut brains, frame as f64 / 60.0, 1.0 / 60.0);
        }
        (
            f.worms[0].x.to_bits(),
            f.worms[0].y.to_bits(),
            f.worms[1].x.to_bits(),
            f.worms[0].alive,
        )
    };
    assert_eq!(run(), run());
}

#[test]
fn a_new_round_clock_resets_the_memory() {
    let mut f = Field::new();
    f.add(2, 300.0, 200.0, 0.0);
    let mut brains = PlanBrains::default();
    f.step(&mut brains, 5.0, 1.0 / 60.0);
    assert_eq!(brains.brains[0].last_now, 5.0);
    f.step(&mut brains, 0.0, 1.0 / 60.0);
    assert_eq!(brains.brains[0].last_now, 0.0);
    assert!(brains.brains[0].next_decide <= 0.2);
}

#[test]
fn it_turns_away_from_a_wall() {
    let mut f = Field::new();
    f.add(3, 570.0, 200.0, 0.0);
    let mut brains = PlanBrains::default();
    let mut turned = false;
    for frame in 0..120 {
        f.step(&mut brains, frame as f64 / 60.0, 1.0 / 60.0);
        turned |= f.worms[0].left || f.worms[0].right;
        assert!(f.worms[0].alive);
    }
    assert!(turned);
}

#[test]
fn a_duel_does_not_drive_head_on_into_the_enemy() {
    // Two worms facing each other 60 px apart: the master must swerve (the
    // other just drives straight on, as IQ0 does between its timers).
    let mut f = Field::new();
    f.add(4, 270.0, 200.0, 0.0);
    f.add_iq0(330.0, 200.0, 180.0);
    let mut brains = PlanBrains::default();
    for frame in 0..240 {
        f.step(&mut brains, frame as f64 / 60.0, 1.0 / 60.0);
        assert!(f.worms[0].alive, "died at frame {frame}");
    }
}

/// A recorded situation (master vs expert, 42 s into a round, enemy far away
/// in the north-east corner of the right-hand strip): the master has run down
/// a 35 px wide channel between its own old and new trail and sits at the
/// mouth of it. Straight back up the channel is a dead end (the beam finds it
/// cheapest, there is nothing to turn around for); the way out is a left turn
/// to the south. It used to take the dead end, judge it "sealed" and curl up.
#[test]
fn at_the_mouth_of_a_channel_it_leaves_instead_of_driving_back_into_the_dead_end() {
    let mut f = Field::new();
    for line in include_str!("fixtures/hook_wedge.txt")
        .lines()
        .filter(|l| !l.starts_with('#'))
    {
        let v: Vec<u32> = line
            .split_whitespace()
            .map(|t| t.parse().unwrap())
            .collect();
        for x in v[1]..=v[2] {
            f.grid.set(x as i32, v[0] as i32, v[3] as u8);
        }
    }
    f.add_iq0(553.2, 50.2, 61.7);
    f.add(4, 480.5, 184.4, 148.3);
    let mut brains = PlanBrains::default();
    for frame in 0..180 {
        f.step(&mut brains, frame as f64 / 60.0, 1.0 / 60.0);
        assert!(f.worms[1].alive, "died at frame {frame}");
    }
    // Out of the channel and into the open strip to the south, not curled up
    // in its upper end (y < 180).
    assert!(
        f.worms[1].y > 200.0,
        "still in the channel at y = {:.0}",
        f.worms[1].y
    );
}

/// Perturbed starts of the recorded round-4 situation of `master vs expert`,
/// seed 5 (`fixtures/hook_spiral.txt`, 4 s before the master died): a big
/// region, the enemy parked far away. Returns `(deaths, runs)` within 30 s over
/// heading offsets `-60..=60` in steps of `step` degrees and three x offsets.
fn spot_deaths(step: usize) -> (usize, usize) {
    let mut cells = Vec::new();
    for line in include_str!("fixtures/hook_spiral.txt")
        .lines()
        .filter(|l| !l.starts_with('#'))
    {
        let v: Vec<u32> = line
            .split_whitespace()
            .map(|t| t.parse().unwrap())
            .collect();
        cells.push((v[0], v[1], v[2], v[3]));
    }
    let (mut dead, mut runs) = (0, 0);
    for dh in (-60..=60).step_by(step) {
        for dx in [-12.0, 0.0, 12.0] {
            let mut f = Field::new();
            for &(y, x0, x1, o) in &cells {
                for x in x0..=x1 {
                    f.grid.set(x as i32, y as i32, o as u8);
                }
            }
            f.add_iq0(55.2, 186.6, 234.7);
            f.add(4, 337.9 + dx, 347.6, 17.3 + f64::from(dh));
            let mut brains = PlanBrains::default();
            for frame in 0..30 * 60 {
                f.worms[0].speed = 0.0; // the enemy stays where it is
                f.step(&mut brains, frame as f64 / 60.0, 1.0 / 60.0);
                if !f.worms[1].alive {
                    // Some offsets start inside a wall: not a decision.
                    if frame > 0 {
                        dead += 1;
                        runs += 1;
                    }
                    break;
                }
                if frame == 30 * 60 - 1 {
                    runs += 1;
                }
            }
        }
    }
    (dead, runs)
}

/// The master used to die in 3 of 10 starts here (curled into its own trail
/// after wiggling around in the open): near-equal plans are now resolved by
/// cost, not by lattice noise.
#[test]
fn in_a_big_region_with_the_enemy_far_away_it_rarely_kills_itself() {
    let (dead, runs) = spot_deaths(9);
    assert!(dead * 100 <= runs * 22, "{dead} of {runs} starts died");
}

/// The full version (117 starts, about a minute): `cargo test --release
/// spot_survival -- --ignored --nocapture`.
#[test]
#[ignore]
fn spot_survival_full() {
    let (dead, runs) = spot_deaths(3);
    eprintln!("SPOT {dead} of {runs} starts died within 30 s");
}

#[test]
fn difficulty_levels_search_more_and_personalities_shift_the_contest_knobs() {
    let kn =
        |personality, difficulty| knobs(PlayerKind::Cpu, CpuStyle::new(personality, difficulty));
    for d in 1..5 {
        let (lo, hi) = (
            kn(Personality::Balanced, d),
            kn(Personality::Balanced, d + 1),
        );
        assert!(
            hi.depth >= lo.depth && hi.width >= lo.width && hi.replan_frames <= lo.replan_frames,
            "level {d}"
        );
    }
    let (b, a, d) = (
        kn(Personality::Balanced, 4),
        kn(Personality::Attacker, 4),
        kn(Personality::Defender, 4),
    );
    assert!(a.aggression > b.aggression && b.aggression > d.aggression);
    assert!(a.duel_range > b.duel_range && b.duel_range > d.duel_range);
    assert!(a.edge < b.edge && b.edge < d.edge);
}

/// With no road left a digging job fires, and the worm then keeps going
/// straight through the gap instead of steering about in the dead end.
#[test]
fn a_digging_job_fires_when_the_plan_runs_out_and_the_worm_drives_on_straight() {
    for job in [Job::Killer, Job::Shooter] {
        let mut f = Field::new();
        // A 26 x 26 cell: too small to turn around in more than once.
        for k in 0..=26 {
            for (x, y) in [
                (300 + k, 200),
                (300 + k, 226),
                (300, 200 + k),
                (326, 200 + k),
            ] {
                f.grid.set(x, y, 9);
                f.grid.set(x + 1, y + 1, 9);
            }
        }
        f.add(4, 313.0, 213.0, 0.0);
        f.worms[0].job = job;
        f.worms[0].mana = 100.0;
        let mut brains = PlanBrains::default();
        let mut fired_at = None;
        let mut turned_after = false;
        for frame in 0..180 {
            f.step(&mut brains, frame as f64 / 60.0, 1.0 / 60.0);
            if !f.worms[0].alive {
                break;
            }
            match fired_at {
                None if f.worms[0].fire => fired_at = Some(frame),
                Some(at) if frame - at > 2 && frame - at < 24 => {
                    turned_after |= f.worms[0].left || f.worms[0].right;
                }
                _ => {}
            }
        }
        assert!(fired_at.is_some(), "{job:?} never fired");
        assert!(!turned_after, "{job:?} steered while digging");
    }
}

#[test]
fn an_attacker_drives_at_a_distant_enemy_and_a_balanced_worm_does_not() {
    // An enemy that stands still across an empty field; the cpu starts
    // facing away. In 5 s the hunter closes in, the builder does not.
    let closest = |personality: Personality| {
        let mut f = Field::new();
        f.add(4, 300.0, 240.0, 180.0);
        f.worms[0].key_left = personality as u8;
        f.add_iq0(560.0, 240.0, 0.0);
        f.worms[1].speed = 0.0;
        let mut brains = PlanBrains::default();
        let mut best: f64 = 1e9;
        for frame in 0..5 * 60 {
            f.step(&mut brains, frame as f64 / 60.0, 1.0 / 60.0);
            if !f.worms[0].alive {
                break;
            }
            best = best.min((f.worms[0].x - 560.0).hypot(f.worms[0].y - 240.0));
        }
        best
    };
    let (hunter, builder) = (
        closest(Personality::Attacker),
        closest(Personality::Balanced),
    );
    assert!(hunter < 120.0, "the hunter got within {hunter:.0} px");
    assert!(
        hunter + 60.0 < builder,
        "hunter {hunter:.0} vs balanced {builder:.0}"
    );
}

#[test]
fn an_attacker_does_not_drive_down_the_nose_of_the_enemy() {
    // The enemy stands facing the attacker along the row. Driving straight
    // at it would stay on that row; the hunter swings to the side first.
    let mut f = Field::new();
    f.add(4, 300.0, 240.0, 0.0);
    f.worms[0].key_left = Personality::Attacker as u8;
    f.add_iq0(560.0, 240.0, 180.0);
    f.worms[1].speed = 0.0;
    let mut brains = PlanBrains::default();
    let mut off_row: f64 = 0.0;
    for frame in 0..3 * 60 {
        f.step(&mut brains, frame as f64 / 60.0, 1.0 / 60.0);
        assert!(f.worms[0].alive);
        off_row = off_row.max((f.worms[0].y - 240.0).abs());
    }
    assert!(off_row > 25.0, "stayed within {off_row:.0} px of its line");
}

#[test]
fn a_killer_enemy_threatens_its_fire_line_unless_its_fireball_flies_or_it_has_no_mana() {
    use crate::sim::entities::KillerFireball;
    let mut f = Field::new();
    f.add(4, 300.0, 200.0, 0.0);
    f.add(4, 400.0, 200.0, 180.0);
    f.worms[1].job = Job::Killer;
    let count = |f: &Field| {
        let world = AiWorld {
            grid: &f.grid,
            worms: &f.worms,
            entities: &f.ents,
            bonuses: &f.bonuses,
            team_mode: false,
            scale: 50.0,
        };
        let mut out = Vec::new();
        fire_lines(&f.worms[0], &world, &mut out);
        out
    };
    let line = count(&f);
    assert!(line.len() > 30, "{}", line.len());
    assert!(
        line.iter().all(|p| (p.y - 200.0).abs() < 1.0),
        "only along its heading"
    );
    assert!(
        line.windows(2).all(|w| w[0].t < w[1].t),
        "later points are hit later"
    );
    f.worms[1].x = 560.0;
    assert!(count(&f).is_empty(), "beyond 220 px nothing is threatened");
    f.worms[1].x = 400.0;
    f.ents.killer_fireballs.push(KillerFireball {
        owner: 1,
        x: 390.0,
        y: 200.0,
        angle: 180.0,
        timer: 0.0,
        frame: 0,
        finished: false,
    });
    assert!(count(&f).is_empty(), "its fireball is still flying");
    f.ents.killer_fireballs.clear();
    f.worms[1].mana = 10.0;
    assert!(count(&f).is_empty(), "no mana for a shot");
}
