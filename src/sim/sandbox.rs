//! Debug sandbox: a never-ending test level for trying jobs, bonuses and
//! sounds.
//!
//! * A few worms share the field, but only the *controlled* one moves (it
//!   uses player 1's keys, the arrow keys, or J/K/L = left/fire/right).
//!   Cycle the controlled worm with a key.
//! * All eleven bonuses sit on the field permanently and respawn shortly after
//!   being picked up.
//! * The controlled worm's job can be changed live, mana is infinite by
//!   default, dead worms respawn, and the round never ends.
//! * The controlled worm, the other worms, or everybody can be sped up and
//!   slowed down with constant debug keys (never the player's own bindings).
//!
//! Everything here is opt-in (`Game::start_sandbox`); normal matches are
//! untouched.

use crate::sim::bonus::{BonusPhase, BonusType};
use crate::sim::grid::EMPTY;
use crate::sim::settings::{Job, PlayerKind, PlayerSetup, Settings, MAX_PLAYERS};
use crate::sim::worm::MAX_MANA;
use crate::sim::{Game, MatchMode, Phase};

/// Worms present in the sandbox.
pub const SANDBOX_WORMS: usize = 4;
/// Seconds before a picked-up bonus reappears.
const BONUS_RESPAWN: f64 = 1.0;
/// Seconds a dead worm waits before respawning.
const WORM_RESPAWN: f64 = 1.5;
/// Trail radius cleared around a worm that respawns in place.
const RESPAWN_CLEAR_RADIUS: i32 = 8;
/// One press of a speed key changes the movement multiplier by this much.
const SPEED_STEP: f64 = 0.25;
/// Movement multiplier bounds for the sandbox speed keys.
const SPEED_MIN: f64 = 0.25;
const SPEED_MAX: f64 = 4.0;

/// Which worms a sandbox speed key adjusts.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum SandboxSpeedTarget {
    /// The currently controlled worm.
    SelfWorm,
    /// Every worm except the controlled one.
    Others,
    /// Both groups at once.
    All,
}

/// Display names for jobs `1..=20` (index = code - 1).
pub const JOB_NAMES: [&str; 20] = [
    "Traveller",
    "Speeder",
    "Stopper",
    "Warper",
    "Reverser",
    "Killer",
    "Laser shooter",
    "Multiplier",
    "Virus infester",
    "Repeller",
    "Rocket launcher",
    "Atomic bomber",
    "Reproducer",
    "Erector",
    "Teleporter",
    "Shooter",
    "Infernal",
    "Thicker",
    "Pauser",
    "Virus controller",
];

pub fn job_name(job: Job) -> &'static str {
    let code = job as u8;
    JOB_NAMES
        .get((code as usize).wrapping_sub(1))
        .copied()
        .unwrap_or("None")
}

pub fn bonus_name(kind: BonusType) -> &'static str {
    match kind {
        BonusType::Cherry => "Cherry",
        BonusType::Fireball => "Fireball",
        BonusType::Bomb => "Bomb",
        BonusType::Heart => "Heart",
        BonusType::Poison => "Poison",
        BonusType::SpeedUp => "Speed up",
        BonusType::SlowDown => "Slow down",
        BonusType::Digger => "Digger",
        BonusType::Xonix => "Xonix",
        BonusType::AntiRocket => "Anti-rocket",
        BonusType::AntiVirus => "Anti-virus",
    }
}

/// Where each of the eleven bonuses lives (entity space).
pub fn bonus_home(index: usize) -> (i32, i32) {
    // Six along the top, five along the bottom.
    if index < 6 {
        (50 + index as i32 * 100, 45)
    } else {
        (100 + (index as i32 - 6) * 100, 360)
    }
}

#[derive(Debug, Clone)]
pub struct Sandbox {
    /// Worm that receives input.
    pub controlled: usize,
    /// When true every worm moves (CPU input is still idle).
    pub all_move: bool,
    pub infinite_mana: bool,
    /// Movement multiplier for the controlled worm (`1.0` = normal).
    pub speed_self: f64,
    /// Movement multiplier for every other worm (`1.0` = normal).
    pub speed_others: f64,
    /// Seconds since each bonus was collected (or `None` while on the field).
    bonus_wait: [Option<f64>; 11],
    /// Seconds each worm has been dead.
    dead_for: [f64; MAX_PLAYERS],
}

impl Game {
    /// Enter the sandbox. Replaces any running match.
    pub fn start_sandbox(&mut self) {
        let mut settings: Settings = self.settings;
        for (i, p) in settings.players.iter_mut().enumerate() {
            if i < SANDBOX_WORMS {
                let keys = (p.key_left, p.key_right, p.key_fire);
                let reserved = p.reserved;
                *p = PlayerSetup::new(
                    PlayerKind::Human,
                    DEFAULT_JOBS[i],
                    keys.0,
                    keys.1,
                    keys.2,
                    1 + i as u8,
                );
                // Keep the device fingerprint so a gamepad assigned to
                // player 1 still drives the controlled sandbox worm.
                p.reserved = reserved;
            } else {
                p.kind = PlayerKind::Off;
            }
        }
        // Player 1 keeps the user's configured keys; the controlled worm
        // always uses them.
        settings.players[0].kind = PlayerKind::Human;
        settings.bonuses = true;
        settings.constant_speed = true;
        settings.start_position = 3;
        self.settings = settings;
        self.ai_enabled = false;

        self.start_match(MatchMode::Deathmatch);
        self.bonus.manual_only = true;
        self.sandbox = Some(Sandbox {
            controlled: 0,
            all_move: false,
            infinite_mana: true,
            speed_self: 1.0,
            speed_others: 1.0,
            bonus_wait: [None; 11],
            dead_for: [0.0; MAX_PLAYERS],
        });
        // Skip the countdown.
        self.phase = Phase::Playing;
        self.phase_timer = 0.0;
        for (i, kind) in BonusType::ALL.iter().enumerate() {
            let (x, y) = bonus_home(i);
            self.bonus.spawn_forced(i, *kind, x, y);
        }
    }

    pub fn in_sandbox(&self) -> bool {
        self.sandbox.is_some()
    }

    /// Pass control to the next worm.
    pub fn sandbox_next_worm(&mut self) {
        if let Some(sb) = &mut self.sandbox {
            sb.controlled = (sb.controlled + 1) % SANDBOX_WORMS;
        }
    }

    /// Set the controlled worm's job to one of the 20 real jobs.
    pub fn sandbox_set_job(&mut self, job: Job) {
        if job.menu_position().is_none() {
            return;
        }
        let Some(i) = self.sandbox.as_ref().map(|sb| sb.controlled) else {
            return;
        };
        self.worms[i].job = job;
        self.settings.players[i].job = job as u8;
        self.cue("menuclick.mp3");
    }

    /// Step the controlled worm's job by `delta` through the 20 real jobs in
    /// the setup menu's order (`Job::MENU_ORDER` without Random).
    pub fn sandbox_cycle_job(&mut self, delta: i32) {
        let Some(sb) = &self.sandbox else { return };
        let i = sb.controlled;
        let order = &Job::MENU_ORDER[..20];
        let pos = order
            .iter()
            .position(|j| *j == self.worms[i].job)
            .unwrap_or(0) as i32;
        let next = order[(pos + delta).rem_euclid(20) as usize];
        self.sandbox_set_job(next);
    }

    /// Adjust the sandbox movement speed by one step. Only the sign of
    /// `direction` matters: negative slows down, positive speeds up. The
    /// multiplier is relative to the game's configured speed; jobs and bonus
    /// effects still multiply it.
    pub fn sandbox_adjust_speed(&mut self, target: SandboxSpeedTarget, direction: i32) {
        if direction == 0 {
            return;
        }
        let Some(sb) = &mut self.sandbox else { return };
        let delta = if direction < 0 {
            -SPEED_STEP
        } else {
            SPEED_STEP
        };
        let mut changed = false;
        let mut adjust = |scale: &mut f64| {
            let next = (*scale + delta).clamp(SPEED_MIN, SPEED_MAX);
            if next != *scale {
                *scale = next;
                changed = true;
            }
        };
        match target {
            SandboxSpeedTarget::SelfWorm => adjust(&mut sb.speed_self),
            SandboxSpeedTarget::Others => adjust(&mut sb.speed_others),
            SandboxSpeedTarget::All => {
                adjust(&mut sb.speed_self);
                adjust(&mut sb.speed_others);
            }
        }
        if changed {
            self.cue("menuclick.mp3");
        }
    }

    pub fn sandbox_toggle_all_move(&mut self) {
        if let Some(sb) = &mut self.sandbox {
            sb.all_move = !sb.all_move;
        }
    }

    pub fn sandbox_toggle_mana(&mut self) {
        if let Some(sb) = &mut self.sandbox {
            sb.infinite_mana = !sb.infinite_mana;
        }
    }

    /// Respawn the controlled worm at its current coordinates, clearing a
    /// small trail disc around it so it does not die on the old trail.
    pub fn sandbox_respawn_here(&mut self) {
        let Some(controlled) = self.sandbox.as_ref().map(|sb| sb.controlled) else {
            return;
        };
        let worm = &self.worms[controlled];
        let (x, y, heading) = (worm.x, worm.y, worm.heading);
        let (job, team) = (worm.job, worm.team);
        let cx = x.round_ties_even() as i32;
        let cy = y.round_ties_even() as i32;
        self.grid.disc(cx, cy, RESPAWN_CLEAR_RADIUS, EMPTY);
        let worm = &mut self.worms[controlled];
        worm.spawn(&mut self.grid, x, y, heading);
        worm.job = job;
        worm.team = team;
        worm.speed = self.speed;
        if let Some(sb) = &mut self.sandbox {
            sb.dead_for[controlled] = 0.0;
        }
        self.cue_at("teleport.mp3", x);
    }

    /// Wipe the field and respawn every worm (jobs are kept).
    pub fn sandbox_reset(&mut self) {
        if self.sandbox.is_none() {
            return;
        }
        self.grid.clear();
        self.entities.reset();
        for i in 0..SANDBOX_WORMS {
            self.sandbox_respawn(i);
        }
        for (i, kind) in BonusType::ALL.iter().enumerate() {
            let (x, y) = bonus_home(i);
            self.bonus.spawn_forced(i, *kind, x, y);
        }
        if let Some(sb) = &mut self.sandbox {
            sb.bonus_wait = [None; 11];
            sb.dead_for = [0.0; MAX_PLAYERS];
        }
    }

    fn sandbox_respawn(&mut self, i: usize) {
        let x = 60.0 + self.rng.range(488) as f64;
        let y = 100.0 + self.rng.range(208) as f64;
        let heading = self.rng.range(360) as f64;
        let job = self.worms[i].job;
        let team = self.worms[i].team;
        self.worms[i].spawn(&mut self.grid, x, y, heading);
        self.worms[i].job = job;
        self.worms[i].team = team;
        self.worms[i].speed = self.speed;
    }

    /// Per-frame upkeep: respawn dead worms, keep mana full, keep the eleven
    /// bonuses on the field.
    pub(crate) fn sandbox_tick(&mut self, dt: f64) {
        let Some(mut sb) = self.sandbox.take() else {
            return;
        };

        for i in 0..SANDBOX_WORMS {
            if !self.worms[i].active {
                continue;
            }
            if self.worms[i].alive {
                sb.dead_for[i] = 0.0;
                if sb.infinite_mana {
                    self.worms[i].mana = MAX_MANA;
                }
            } else {
                sb.dead_for[i] += dt;
                if sb.dead_for[i] >= WORM_RESPAWN {
                    sb.dead_for[i] = 0.0;
                    self.sandbox = Some(sb);
                    self.sandbox_respawn(i);
                    sb = self.sandbox.take().expect("sandbox state");
                }
            }
        }

        for (i, kind) in BonusType::ALL.iter().enumerate() {
            let phase = self.bonus.slots[i].phase;
            if phase == BonusPhase::Waiting {
                let waited = sb.bonus_wait[i].unwrap_or(0.0) + dt;
                if waited >= BONUS_RESPAWN {
                    let (x, y) = bonus_home(i);
                    self.bonus.spawn_forced(i, *kind, x, y);
                    self.cue_at("bonus.mp3", x as f64);
                    sb.bonus_wait[i] = None;
                } else {
                    sb.bonus_wait[i] = Some(waited);
                }
            } else {
                // Never let a bonus time out: pin the long "visible" state.
                sb.bonus_wait[i] = None;
                if matches!(
                    phase,
                    BonusPhase::Visible
                        | BonusPhase::Blinking0
                        | BonusPhase::Blinking1
                        | BonusPhase::Blinking2
                        | BonusPhase::Blinking3
                        | BonusPhase::Blinking4
                        | BonusPhase::Final
                ) {
                    self.bonus.slots[i].phase = BonusPhase::Visible;
                    self.bonus.slots[i].timer = 1000.0;
                }
            }
        }

        self.sandbox = Some(sb);
    }
}

/// Starting jobs for the four sandbox worms.
const DEFAULT_JOBS: [u8; SANDBOX_WORMS] = [7, 11, 6, 12];

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::{InputSnapshot, PadState};

    fn game() -> Game {
        let mut g = Game::with_seed(Settings::default(), 7);
        g.start_sandbox();
        g
    }

    #[test]
    fn starts_in_playing_with_all_bonuses_on_the_field() {
        let g = game();
        assert_eq!(g.phase, Phase::Playing);
        assert_eq!(g.worms.iter().filter(|w| w.active).count(), SANDBOX_WORMS);
        for (i, kind) in BonusType::ALL.iter().enumerate() {
            assert_eq!(g.bonus.slots[i].kind, *kind);
            assert_eq!(g.bonus.slots[i].phase, BonusPhase::Beam);
        }
    }

    #[test]
    fn only_the_controlled_worm_moves() {
        let mut g = game();
        let before: Vec<(f64, f64)> = g.worms.iter().map(|w| (w.x, w.y)).collect();
        let input = InputSnapshot::default();
        for _ in 0..30 {
            g.update(1.0 / 60.0, &input);
        }
        assert_ne!((g.worms[0].x, g.worms[0].y), before[0]);
        for (i, b) in before.iter().enumerate().take(SANDBOX_WORMS).skip(1) {
            assert_eq!((g.worms[i].x, g.worms[i].y), *b, "worm {i} moved");
        }
        g.sandbox_next_worm();
        let before: Vec<(f64, f64)> = g.worms.iter().map(|w| (w.x, w.y)).collect();
        for _ in 0..30 {
            g.update(1.0 / 60.0, &input);
        }
        assert_eq!((g.worms[0].x, g.worms[0].y), before[0]);
        assert_ne!((g.worms[1].x, g.worms[1].y), before[1]);
    }

    #[test]
    fn round_never_ends_and_dead_worms_respawn() {
        let mut g = game();
        let input = InputSnapshot::default();
        for i in 1..SANDBOX_WORMS {
            g.worms[i].alive = false;
        }
        g.worms[0].alive = false;
        for _ in 0..200 {
            g.update(1.0 / 60.0, &input);
        }
        assert_eq!(g.phase, Phase::Playing);
        assert!(g.worms.iter().take(SANDBOX_WORMS).all(|w| w.alive));
    }

    /// Park the controlled worm at the right edge heading out, as a Warper.
    fn edge_warper(fire: bool) -> (Game, InputSnapshot) {
        let mut g = game();
        g.worms[0].job = Job::Warper;
        g.worms[0].x = 600.0;
        g.worms[0].y = 200.0;
        g.worms[0].prev_x = 600.0;
        g.worms[0].prev_y = 200.0;
        g.worms[0].heading = 0.0;
        let mut input = InputSnapshot::default();
        input.keys[g.settings.players[0].key_fire as usize] = fire;
        (g, input)
    }

    #[test]
    fn jkl_and_arrow_keys_steer_the_controlled_worm() {
        for (key, left, right, fire) in [
            (b'J', true, false, false),
            (b'L', false, true, false),
            (b'K', false, false, true),
            (37, true, false, false),
            (39, false, true, false),
            (38, false, false, true),
        ] {
            let mut g = game();
            g.settings.players[0].key_left = 65;
            g.settings.players[0].key_right = 68;
            g.settings.players[0].key_fire = 83;
            let mut input = InputSnapshot::default();
            input.keys[key as usize] = true;
            g.update(1.0 / 60.0, &input);
            let w = &g.worms[0];
            assert_eq!((w.left, w.right, w.fire), (left, right, fire), "key {key}");
        }
    }

    #[test]
    fn the_field_has_walls_that_kill() {
        let (mut g, input) = edge_warper(false);
        for _ in 0..30 {
            g.update(1.0 / 60.0, &input);
        }
        assert!(!g.worms[0].alive, "worm should die at the wall");
    }

    #[test]
    fn warper_wraps_the_edge_only_while_holding_fire() {
        let (mut g, input) = edge_warper(true);
        let mut wrapped = false;
        for _ in 0..30 {
            g.update(1.0 / 60.0, &input);
            wrapped |= g.worms[0].x < 100.0;
        }
        assert!(g.worms[0].alive, "warper holding fire must survive");
        assert!(wrapped, "warper never re-entered on the left side");
    }

    #[test]
    fn job_cycles_and_wraps() {
        let mut g = game();
        // Starts as the laser shooter; the next job is the setup menu's next.
        assert_eq!(g.worms[0].job, Job::LaserShooter);
        g.sandbox_cycle_job(1);
        assert_eq!(g.worms[0].job, Job::Infernal);
        for _ in 0..19 {
            g.sandbox_cycle_job(1);
        }
        assert_eq!(g.worms[0].job, Job::LaserShooter);
        g.sandbox_cycle_job(-3);
        assert_eq!(g.worms[0].job, Job::Erector);
        assert_eq!(g.settings.players[0].job, g.worms[0].job as u8);
    }

    #[test]
    fn job_numbers_follow_the_setup_order() {
        assert_eq!(Job::Killer.menu_position(), Some(1));
        assert_eq!(Job::Shooter.menu_position(), Some(2));
        assert_eq!(Job::Erector.menu_position(), Some(20));
        assert_eq!(Job::Random.menu_position(), None);
    }

    #[test]
    fn set_job_accepts_only_real_jobs_and_updates_the_saved_slot() {
        let mut g = game();
        g.sandbox_set_job(Job::Erector);
        assert_eq!(g.worms[0].job, Job::Erector);
        assert_eq!(g.settings.players[0].job, Job::Erector.code());
        g.sandbox_set_job(Job::Random);
        assert_eq!(g.worms[0].job, Job::Erector);
    }

    #[test]
    fn speed_keys_adjust_self_others_and_all_independently() {
        let mut g = game();
        let sb = |g: &Game| g.sandbox.as_ref().unwrap().clone();

        g.sandbox_adjust_speed(SandboxSpeedTarget::SelfWorm, 1);
        assert_eq!(sb(&g).speed_self, 1.25);
        assert_eq!(sb(&g).speed_others, 1.0);

        g.sandbox_adjust_speed(SandboxSpeedTarget::Others, -1);
        assert_eq!(sb(&g).speed_self, 1.25);
        assert_eq!(sb(&g).speed_others, 0.75);

        g.sandbox_adjust_speed(SandboxSpeedTarget::All, 1);
        g.sandbox_adjust_speed(SandboxSpeedTarget::All, 1);
        assert_eq!(sb(&g).speed_self, 1.75);
        assert_eq!(sb(&g).speed_others, 1.25);

        // Clamp at both ends instead of growing without bound.
        for _ in 0..40 {
            g.sandbox_adjust_speed(SandboxSpeedTarget::All, 1);
        }
        assert_eq!(sb(&g).speed_self, SPEED_MAX);
        assert_eq!(sb(&g).speed_others, SPEED_MAX);
        for _ in 0..40 {
            g.sandbox_adjust_speed(SandboxSpeedTarget::All, -1);
        }
        assert_eq!(sb(&g).speed_self, SPEED_MIN);
        assert_eq!(sb(&g).speed_others, SPEED_MIN);
    }

    #[test]
    fn speed_keys_scale_the_selected_group_in_the_simulation() {
        let mut g = game();
        let input = InputSnapshot::default();
        g.sandbox_adjust_speed(SandboxSpeedTarget::SelfWorm, 1);
        g.sandbox_adjust_speed(SandboxSpeedTarget::Others, -1);
        g.update(1.0 / 60.0, &input);
        assert!((g.worms[0].speed - g.speed * 1.25).abs() < 1e-9);
        assert!((g.worms[1].speed - g.speed * 0.75).abs() < 1e-9);
    }

    #[test]
    fn respawn_here_keeps_position_and_clears_the_surrounding_trail() {
        let mut g = game();
        g.worms[0].x = 300.0;
        g.worms[0].y = 200.0;
        g.worms[0].prev_x = 300.0;
        g.worms[0].prev_y = 200.0;
        g.worms[0].heading = 45.0;
        // Another worm's trail surrounds the head.
        g.grid.disc(300, 200, RESPAWN_CLEAR_RADIUS + 4, 1);

        g.sandbox_respawn_here();

        assert_eq!((g.worms[0].x, g.worms[0].y), (300.0, 200.0));
        assert_eq!(g.worms[0].heading, 45.0);
        assert!(g.worms[0].active && g.worms[0].alive);
        assert!(g.grid.is_empty(306, 200), "nearby trail was not cleared");
        assert_eq!(g.grid.get(300, 200), 0, "respawn should paint its own head");
    }

    #[test]
    fn gamepad_actions_drive_the_controlled_worm() {
        let mut g = game();
        g.worms[0].job = Job::None;
        let before = g.worms[0].heading;
        let mut input = InputSnapshot::default();
        input.player_pad[0] = PadState {
            left: false,
            right: true,
            fire: true,
            fire_pressed: true,
        };
        for _ in 0..10 {
            g.update(1.0 / 60.0, &input);
        }
        assert_ne!(g.worms[0].heading, before, "gamepad did not turn");
        assert!(g.worms[0].fire, "gamepad fire was not applied");
    }

    #[test]
    fn mana_stays_full_and_bonuses_respawn_after_pickup() {
        let mut g = game();
        let input = InputSnapshot::default();
        g.worms[0].mana = 5.0;
        g.bonus.slots[3].phase = BonusPhase::Waiting;
        for _ in 0..90 {
            g.update(1.0 / 60.0, &input);
        }
        assert_eq!(g.worms[0].mana, MAX_MANA);
        assert_ne!(g.bonus.slots[3].phase, BonusPhase::Waiting);
    }
}
