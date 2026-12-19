//! Match simulation and the high-level state machine.
//!
//! This is the Rust equivalent of the original `DAT_00905354` state machine and
//! the per-round world. It deliberately keeps rendering and menu layout out of
//! the simulation.

pub mod ai;
pub mod ai_plan;
pub mod ai_smart;
pub mod bonus;
pub mod entities;
pub mod grid;
pub mod jobs;
pub mod rng;
pub mod sandbox;
pub mod settings;
mod settings_toml;
pub mod worm;

use crate::sim::bonus::{BonusEvent, BonusSystem, SPAWN_SOUND};
use crate::sim::entities::{Entities, EntityContext};
use crate::sim::grid::{Grid, WORM_COLORS};
use crate::sim::jobs::JobEvent;
use crate::sim::rng::DelphiRng;
use crate::sim::settings::{PlayerKind, Settings, MAX_TEAMS};
use crate::sim::worm::{Worm, MAX_MANA};

pub use crate::sim::settings::MAX_PLAYERS;

/// Game speed during the countdown (`ProcessGamestate, Unit1.pas 4073-4092`).
const COUNTDOWN_SPEED: f64 = 15.0;
/// Dwell of "3", "2" and "1" (f80 `0x8aaa08`) and of "go" (f32 `0x8aa89c`).
const COUNTDOWN_STEP: f64 = 0.6;
const GO_HOLD: f64 = 0.5;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum MatchMode {
    Deathmatch,
    TeamDeathmatch,
}

/// A queued sound effect. `x` is the source's world X for stereo panning
/// (`playsoundpos`); `None` plays centred (UI/speech-style sounds).
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct SoundCue {
    pub name: &'static str,
    pub x: Option<f64>,
}

impl PartialEq<&str> for SoundCue {
    fn eq(&self, other: &&str) -> bool {
        self.name == *other
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Phase {
    MainMenu,
    Setup,
    About,
    /// State 2: 0.5 s `get_ready` pause before "3".
    GetReady,
    /// Countdown 3, 2, 1, GO (`index` 0..=3).
    Countdown {
        index: u8,
    },
    Playing,
    /// Intermediate result, waiting for human fire keys.
    RoundOver,
    /// Final result screen.
    MatchOver,
}

impl Phase {
    pub fn is_countdown(self) -> bool {
        matches!(self, Phase::GetReady | Phase::Countdown { .. })
    }
}

/// Gamepad actions for one player. Gamepads are mapped to these three actions
/// instead of virtual key codes, because a controller has no keyboard layout.
#[derive(Debug, Clone, Copy, Default, PartialEq, Eq)]
pub struct PadState {
    pub left: bool,
    pub right: bool,
    pub fire: bool,
    /// Fire changed from up to down on this poll.
    pub fire_pressed: bool,
}

const VK_LEFT: u8 = 37;
const VK_UP: u8 = 38;
const VK_RIGHT: u8 = 39;
const VK_DOWN: u8 = 40;
const VK_J: u8 = b'J';
const VK_K: u8 = b'K';
const VK_L: u8 = b'L';

#[derive(Debug, Clone, Copy)]
pub struct InputSnapshot {
    /// Windows virtual-key state, indexed by VK code. This is the union of
    /// every keyboard and drives menus and any unassigned player.
    pub keys: [bool; 256],
    /// Set for one frame when a key transitions from up to down.
    pub pressed: [bool; 256],
    /// Per-player keyboard state when per-keyboard input is active. Players
    /// with no assigned device (or a missing one) fall back to `keys`.
    pub player_keys: [[bool; 256]; MAX_PLAYERS],
    pub player_pressed: [[bool; 256]; MAX_PLAYERS],
    /// Gamepad actions per player. Filled even when per-keyboard routing is
    /// off, because a gamepad is always a per-player device.
    pub player_pad: [PadState; MAX_PLAYERS],
    /// True when `player_keys`/`player_pressed` should be consulted instead of
    /// the merged arrays. Tests and single-keyboard play leave this false.
    pub per_player: bool,
    pub mouse_x: f32,
    pub mouse_y: f32,
    pub mouse_clicked: bool,
}

impl Default for InputSnapshot {
    fn default() -> Self {
        Self {
            keys: [false; 256],
            pressed: [false; 256],
            player_keys: [[false; 256]; MAX_PLAYERS],
            player_pressed: [[false; 256]; MAX_PLAYERS],
            player_pad: [PadState::default(); MAX_PLAYERS],
            per_player: false,
            mouse_x: 0.0,
            mouse_y: 0.0,
            mouse_clicked: false,
        }
    }
}

impl InputSnapshot {
    pub fn key(&self, vk: u8) -> bool {
        self.keys[vk as usize]
    }

    pub fn key_pressed(&self, vk: u8) -> bool {
        self.pressed[vk as usize]
    }

    /// Key state for one player. Falls back to the merged state when
    /// per-keyboard routing is off or the player has no device.
    pub fn key_for(&self, player: usize, vk: u8) -> bool {
        if self.per_player && player < MAX_PLAYERS {
            self.player_keys[player][vk as usize]
        } else {
            self.keys[vk as usize]
        }
    }

    pub fn key_pressed_for(&self, player: usize, vk: u8) -> bool {
        if self.per_player && player < MAX_PLAYERS {
            self.player_pressed[player][vk as usize]
        } else {
            self.pressed[vk as usize]
        }
    }

    pub fn pad_for(&self, player: usize) -> PadState {
        self.player_pad.get(player).copied().unwrap_or_default()
    }
}

#[derive(Debug, Clone)]
pub struct RoundResult {
    pub winner: Option<usize>,
    pub winner_team: Option<u8>,
    pub draw: bool,
}

#[derive(Clone)]
pub struct Game {
    pub settings: Settings,
    pub grid: Grid,
    pub worms: [Worm; MAX_PLAYERS],
    pub entities: Entities,
    pub bonus: BonusSystem,
    pub pending_sounds: Vec<SoundCue>,
    /// Debug test level (`--sandbox`); `None` in normal matches.
    pub sandbox: Option<sandbox::Sandbox>,
    pub rng: DelphiRng,
    pub phase: Phase,
    pub mode: MatchMode,
    pub scores: [u32; MAX_PLAYERS],
    pub team_scores: [u32; MAX_TEAMS],
    pub remaining_games: u32,
    /// Roster edits made while a round was running; applied by `start_round`.
    pending_roster: Vec<(usize, settings::PlayerSetup)>,
    /// True for players whose class was rolled from "random" for this setup;
    /// the HUD shows their rolled class next to the mana bar.
    pub job_rolled: [bool; MAX_PLAYERS],
    /// Seconds since this round's state 0 (`now - DAT_00905360`). It runs
    /// through the countdown and is the "now" of every timer, the speed ramp
    /// and the HUD game time; only worm movement uses the clamped delta.
    pub game_time: f64,
    pub phase_timer: f64,
    pub speed: f64,
    pub last_result: Option<RoundResult>,
    pub ready: [bool; MAX_PLAYERS],
    /// Teleport visual effects: (x, y, age).
    pub teleport_fx: Vec<(f64, f64, f64)>,
    /// Where each worm finally died this round (one entry per worm: a
    /// multiplier's promoted branches do not add marks). Shown as a
    /// tombstone on the round-over screen.
    pub graves: [Option<(f64, f64)>; MAX_PLAYERS],
    pub ai_enabled: bool,
    /// What the search-family computer players pressed in the last tick
    /// (left, right, fire); `None` for everybody else. The online host
    /// sends it with the tick.
    pub bot_keys: [Option<(bool, bool, bool)>; MAX_PLAYERS],
    /// When set, search-family computer players press these keys instead of
    /// planning: an online client follows what the host's bots decided, so
    /// only one computer runs the search.
    pub forced_bot_keys: Option<[(bool, bool, bool); MAX_PLAYERS]>,
    /// The seed this game was created with (`with_seed`); the online music
    /// schedule is derived from it so every computer plays the same tracks.
    pub seed0: u32,
    /// Set on the throw-away copy a client plays ahead of the host's ticks:
    /// search-family opponents then keep their last steering instead of
    /// planning again (the next host tick corrects them anyway).
    pub predicting: bool,
    /// Memory of the search-family players (`ai_plan`).
    plan: ai_plan::PlanBrains,
    /// Press-sound gates for erector / infernal / thicker, shared by all
    /// players.
    pub job_sound_gates: [jobs::SoundGate; 3],

    /// `setup_background_effect`: per-round background grid parameters.
    pub grid_spacing_x: i32,
    pub grid_spacing_y: i32,
    pub grid_speed_x: f64,
    pub grid_speed_y: f64,
    pub grid_dir_x: f64,
    pub grid_dir_y: f64,
    pub grid_color: [u8; 3],
}

impl Game {
    /// Queue a sound panned by the world X of its source.
    pub fn cue_at(&mut self, name: &'static str, x: f64) {
        self.pending_sounds.push(SoundCue { name, x: Some(x) });
    }

    /// Queue a centred sound.
    pub fn cue(&mut self, name: &'static str) {
        self.pending_sounds.push(SoundCue { name, x: None });
    }

    /// Every human of the round is dead and only computer opponents are left
    /// alive. The round may then be played faster (`Settings::bot_speedup`) so
    /// nobody waits for the bots to finish; the same fixed steps are simply
    /// run more often, so the outcome is the same as at normal speed.
    pub fn bots_only(&self) -> bool {
        if self.sandbox.is_some() || self.phase != Phase::Playing {
            return false;
        }
        // A dead worm is no longer `active`, so the humans of the round come
        // from the setup and only the living ones from the worms.
        let humans = self
            .settings
            .players
            .iter()
            .filter(|p| p.kind == PlayerKind::Human)
            .count();
        let humans_alive = self
            .worms
            .iter()
            .filter(|w| w.active && w.alive && w.kind == PlayerKind::Human)
            .count();
        humans > 0 && humans_alive == 0
    }

    /// FNV-1a digest of the semantic state that peers must keep identical.
    pub fn state_digest(&self) -> u64 {
        fn mix(hash: &mut u64, value: u64) {
            *hash ^= value;
            *hash = hash.wrapping_mul(0x0000_0100_0000_01b3);
        }
        let mut hash = 0xcbf2_9ce4_8422_2325_u64;
        mix(&mut hash, self.rng.seed() as u64);
        mix(&mut hash, self.game_time.to_bits());
        mix(&mut hash, self.phase_timer.to_bits());
        mix(&mut hash, self.remaining_games as u64);
        for &score in &self.scores {
            mix(&mut hash, score as u64);
        }
        for &score in &self.team_scores {
            mix(&mut hash, score as u64);
        }
        for worm in &self.worms {
            mix(&mut hash, worm.active as u64);
            mix(&mut hash, worm.alive as u64);
            mix(&mut hash, worm.job.code() as u64);
            mix(&mut hash, worm.x.to_bits());
            mix(&mut hash, worm.y.to_bits());
            mix(&mut hash, worm.heading.to_bits());
            mix(&mut hash, worm.mana.to_bits());
        }
        for slot in &self.bonus.slots {
            mix(&mut hash, slot.phase.code() as u64);
            mix(&mut hash, slot.kind as u64);
            mix(&mut hash, slot.x as i64 as u64);
            mix(&mut hash, slot.y as i64 as u64);
            mix(&mut hash, slot.timer.to_bits());
        }
        let counts = [
            self.entities.killer_fireballs.len(),
            self.entities.fireballs.len(),
            self.entities.bullets.len(),
            self.entities.shooter_volleys.len(),
            self.entities.lasers.len(),
            self.entities.rockets.len(),
            self.entities.atomics.len(),
            self.entities.bombs.len(),
            self.entities.diggers.len(),
            self.entities.xonixes.len(),
            self.entities.viruses.len(),
            self.entities.rips.len(),
        ];
        for count in counts {
            mix(&mut hash, count as u64);
        }
        hash
    }

    /// Build a game with an explicit RNG seed. The normal constructor mirrors
    /// the original's clock-derived startup seed; tests and replays use this
    /// so the same inputs produce the same match.
    pub fn with_seed(settings: Settings, seed: u32) -> Self {
        let mut game = Self::new(settings);
        game.rng = DelphiRng::new(seed);
        game.seed0 = seed;
        game
    }

    pub fn new(settings: Settings) -> Self {
        let worms =
            std::array::from_fn(|i| Worm::from_setup(i, &settings.players[i], WORM_COLORS[i]));
        Self {
            settings,
            grid: Grid::new(),
            worms,
            entities: Entities::new(),
            bonus: BonusSystem::new(),
            pending_sounds: Vec::new(),
            sandbox: None,
            rng: DelphiRng::from_time(),
            phase: Phase::MainMenu,
            mode: MatchMode::Deathmatch,
            scores: [0; MAX_PLAYERS],
            team_scores: [0; MAX_TEAMS],
            remaining_games: settings.game_count(),
            pending_roster: Vec::new(),
            job_rolled: [false; MAX_PLAYERS],
            game_time: 0.0,
            phase_timer: 0.0,
            speed: settings.constant_speed() as f64,
            last_result: None,
            ready: [false; MAX_PLAYERS],
            teleport_fx: Vec::new(),
            graves: [None; MAX_PLAYERS],
            ai_enabled: true,
            bot_keys: [None; MAX_PLAYERS],
            forced_bot_keys: None,
            seed0: 0,
            predicting: false,
            plan: ai_plan::PlanBrains::default(),
            job_sound_gates: [jobs::SoundGate::new(); 3],
            grid_spacing_x: 100,
            grid_spacing_y: 70,
            grid_speed_x: 35.0,
            grid_speed_y: 35.0,
            grid_dir_x: 1.0,
            grid_dir_y: 1.0,
            grid_color: [55, 56, 26],
        }
    }

    pub fn set_settings(&mut self, settings: Settings) {
        self.settings = settings;
        self.job_rolled = [false; MAX_PLAYERS];
        for (i, worm) in self.worms.iter_mut().enumerate() {
            *worm = Worm::from_setup(i, &self.settings.players[i], WORM_COLORS[i]);
        }
        self.remaining_games = self.settings.game_count();
    }

    /// Take over edited player setups. Only the listed players change, so
    /// already rolled random jobs of everyone else are kept. Between rounds
    /// the whole setup applies at once. While a round is running only the
    /// controls apply at once (so a keyboard can be swapped mid-round); who
    /// plays, teams and jobs wait for the next `start_round`. Scores stay.
    pub fn adopt_players(&mut self, changed: &[(usize, settings::PlayerSetup)]) {
        let between_rounds = matches!(self.phase, Phase::RoundOver | Phase::MatchOver);
        for &(index, setup) in changed {
            if between_rounds {
                self.settings.players[index] = setup;
                self.job_rolled[index] = false;
                continue;
            }
            let player = &mut self.settings.players[index];
            if player.kind.is_active() && setup.kind.is_active() {
                player.key_left = setup.key_left;
                player.key_right = setup.key_right;
                player.key_fire = setup.key_fire;
                player.reserved = setup.reserved;
            }
            self.pending_roster.retain(|(i, _)| *i != index);
            self.pending_roster.push((index, setup));
        }
    }

    /// Take over edited match rules. Everything but the roster is read where
    /// it is used, so a new value counts from then on: speed, bonuses and the
    /// HUD flags at once, the starting position from the next round. The
    /// number of games keeps the rounds already played.
    pub fn adopt_rules(&mut self, new: &Settings) {
        let played = self
            .settings
            .game_count()
            .saturating_sub(self.remaining_games);
        let s = &mut self.settings;
        s.bonuses = new.bonuses;
        s.constant_speed = new.constant_speed;
        s.constant_speed_index = new.constant_speed_index;
        s.from_speed_index = new.from_speed_index;
        s.to_speed_index = new.to_speed_index;
        s.start_position = new.start_position;
        s.show_game_number = new.show_game_number;
        s.show_game_time = new.show_game_time;
        s.show_real_time = new.show_real_time;
        s.show_score = new.show_score;
        s.show_positions = new.show_positions;
        s.infernal_follows_heading = new.infernal_follows_heading;
        s.rockets_ignore_teammates = new.rockets_ignore_teammates;
        s.symmetric_probe = new.symmetric_probe;
        if s.game_count_index != new.game_count_index {
            s.game_count_index = new.game_count_index;
            // The round being played counts as one of the games left.
            self.remaining_games = s.game_count().saturating_sub(played).max(1);
        }
    }

    pub fn active_indices(&self) -> Vec<usize> {
        self.settings
            .players
            .iter()
            .enumerate()
            .filter(|(_, p)| p.kind.is_active())
            .map(|(i, _)| i)
            .collect()
    }

    pub fn alive_indices(&self) -> Vec<usize> {
        self.worms
            .iter()
            .filter(|w| w.active && w.alive)
            .map(|w| w.index)
            .collect()
    }

    pub fn alive_team_count(&self) -> usize {
        let mut teams = [false; MAX_TEAMS + 1];
        for w in &self.worms {
            if w.active && w.alive && (1..=MAX_TEAMS as u8).contains(&w.team) {
                teams[w.team as usize] = true;
            }
        }
        teams.iter().filter(|&&v| v).count()
    }

    /// Diagnostics of the last decision of a search-family worm.
    pub fn plan_debug(&self, i: usize) -> [f64; 5] {
        self.plan.debug(i)
    }

    /// Behaviour index (see `ai_plan::Behaviour`) of worm `i`'s last decision.
    pub fn plan_behaviour(&self, i: usize) -> usize {
        self.plan.behaviour(i).index()
    }

    pub fn start_match(&mut self, mode: MatchMode) {
        self.sandbox = None;
        self.bonus.manual_only = false;
        self.mode = mode;
        self.scores = [0; MAX_PLAYERS];
        self.team_scores = [0; MAX_TEAMS];
        self.remaining_games = self.settings.game_count();
        self.last_result = None;
        self.start_round();
    }

    /// State 0 of the original: everything a round needs, then the 0.5 s
    /// `get_ready` pause. The draw order (jobs, grid, AI timers, shuffle,
    /// spawn) follows `ProcessGamestate, Unit1.pas 3933-4072`.
    pub fn start_round(&mut self) {
        for (index, setup) in std::mem::take(&mut self.pending_roster) {
            self.settings.players[index] = setup;
            self.job_rolled[index] = false;
        }
        self.game_time = 0.0;
        self.job_sound_gates = [jobs::SoundGate::new(); 3];
        self.grid.clear();
        self.last_result = None;
        self.ready = [false; MAX_PLAYERS];
        self.teleport_fx.clear();
        self.graves = [None; MAX_PLAYERS];
        self.entities.reset();
        self.bonus.reset();
        self.bonus
            .set_team_mode(matches!(self.mode, MatchMode::TeamDeathmatch));
        self.pending_sounds.clear();

        // A random job is rolled every round for the running worm only; the
        // setup keeps `0xff` (state 0 rolls into the in-memory copy that
        // `loadsetup` replaces next round, `Unit1.pas` 3935-3937).
        let mut rolled_jobs = [None; MAX_PLAYERS];
        for (index, player) in self.settings.players.iter().enumerate() {
            self.job_rolled[index] = false;
            if player.job == 0xff {
                rolled_jobs[index] = Some((self.rng.range(20) + 1) as u8);
                self.job_rolled[index] = true;
            }
        }

        // `setup_background_effect`. Colour channels are each `random(0x40)`, which is
        // why the reference line colour is the dark olive #37381A.
        if self.settings.background_effect {
            self.grid_color = [
                self.rng.range(0x40) as u8,
                self.rng.range(0x40) as u8,
                self.rng.range(0x40) as u8,
            ];
            self.grid_speed_y = (self.rng.range(0xA0) + 5) as f64;
            self.grid_speed_x = (self.rng.range(0x78) + 5) as f64;
            self.grid_spacing_x = (self.rng.range(100) + 20) as i32;
            self.grid_spacing_y = (self.rng.range(0x50) + 20) as i32;
            self.grid_dir_y = if self.rng.range(2) == 0 { -1.0 } else { 1.0 };
            self.grid_dir_x = if self.rng.range(2) == 0 { -1.0 } else { 1.0 };
        }

        // `AI_default` runs for all twelve slots and rolls the IQ0 timers
        // whatever the slot's kind.
        for (i, &color) in WORM_COLORS.iter().enumerate().take(MAX_PLAYERS) {
            self.worms[i] = Worm::from_setup(i, &self.settings.players[i], color);
            if let Some(job) = rolled_jobs[i] {
                self.worms[i].job = settings::Job::from_code(job);
            }
            ai::init_iq0_timers(&mut self.worms[i], 0.0, &mut self.rng);
        }

        let active = self.active_indices();
        self.place_worms(&active);

        // State 2 forces the speed to 15 for the whole countdown.
        self.speed = COUNTDOWN_SPEED;
        for w in &mut self.worms {
            if w.active {
                w.speed = self.speed;
            }
        }
        self.phase = Phase::GetReady;
        self.phase_timer = 0.5;
    }

    /// The "positions" option hides every trail during the countdown
    /// (`TForm1.GLSceneViewer1BeforeRender, Unit1.pas 7883-7887`).
    pub fn trails_hidden(&self) -> bool {
        self.phase.is_countdown() && !self.settings.show_positions
    }

    fn place_worms(&mut self, active: &[usize]) {
        let n = active.len().max(1);
        // `+0xf24`: each active worm gets a slot; 101 random pairs of worms
        // swap slots (`ProcessGamestate`).
        let mut slots: Vec<usize> = (0..active.len()).collect();
        for _ in 0..101 {
            let a = self.rng.range(active.len() as u32) as usize;
            let b = self.rng.range(active.len() as u32) as usize;
            slots.swap(a, b);
        }

        let mode = self.settings.start_position;
        let mut used: Vec<(f64, f64)> = Vec::new();
        for (&index, &slot) in active.iter().zip(&slots) {
            let (x, y, mut heading) = match mode {
                0 => {
                    let a = 360.0 * slot as f64 / n as f64;
                    (
                        304.0 + 273.6 * a.to_radians().cos(),
                        204.0 + 183.6 * a.to_radians().sin(),
                        0.0,
                    )
                }
                1 => {
                    let a = 360.0 * slot as f64 / n as f64;
                    (
                        304.0 + 60.8 * a.to_radians().cos(),
                        204.0 + 40.8 * a.to_radians().sin(),
                        0.0,
                    )
                }
                2 => {
                    let a = 360.0 * slot as f64 / n as f64;
                    (
                        304.0 + 243.2 * a.to_radians().cos(),
                        204.0 + 163.2 * a.to_radians().sin(),
                        0.0,
                    )
                }
                3 => {
                    // `TCerv.place`. Note the transpose: x uses
                    // `slot % rows` and divides by `rows+1`, y uses
                    // `slot / rows` and divides by `cols+1`.
                    if n == 3 {
                        (((slot + 1) as f64) * 608.0 / 4.0, 204.0, 0.0)
                    } else if n == 2 {
                        (((slot + 1) as f64) * 608.0 / 3.0, 204.0, 0.0)
                    } else {
                        let (cols, rows) = grid_dims(n);
                        (
                            (((slot % rows) + 1) as f64) * 608.0 / (rows + 1) as f64,
                            (((slot / rows) + 1) as f64) * 408.0 / (cols + 1) as f64,
                            0.0,
                        )
                    }
                }
                5 => (16.0, ((slot + 1) as f64) * 408.0 / (n + 1) as f64, 0.0),
                _ => {
                    // Mode 4: random with 100 px clearance from earlier worms.
                    let mut x = 50.0;
                    let mut y = 50.0;
                    for _ in 0..200 {
                        x = 50.0 + self.rng.range(508) as f64;
                        y = 50.0 + self.rng.range(308) as f64;
                        if used
                            .iter()
                            .all(|&(ux, uy)| ((x - ux).powi(2) + (y - uy).powi(2)).sqrt() >= 100.0)
                        {
                            break;
                        }
                    }
                    (x, y, 0.0)
                }
            };
            if mode <= 2 {
                heading = spawn_heading(mode, x, y);
            }
            if mode == 3 || mode == 4 {
                heading = self.rng.range(360) as f64;
            }
            if mode == 5 {
                heading = 0.0;
            }
            used.push((x, y));

            let worm = &mut self.worms[index];
            worm.spawn(&mut self.grid, x, y, heading);
            worm.team = self.settings.players[index].team;
        }
    }

    /// Advance the state machine and, while playing, the simulation.
    pub fn update(&mut self, dt: f64, input: &InputSnapshot) {
        self.phase_timer -= dt;
        if matches!(
            self.phase,
            Phase::GetReady | Phase::Countdown { .. } | Phase::Playing
        ) {
            self.game_time += dt;
        }

        match self.phase {
            Phase::GetReady => {
                self.tick_countdown_worms(dt);
                if self.phase_timer <= 0.0 {
                    self.phase = Phase::Countdown { index: 0 };
                    self.phase_timer = COUNTDOWN_STEP;
                }
            }
            Phase::Countdown { index } => {
                self.tick_countdown_worms(dt);
                if self.phase_timer <= 0.0 {
                    if index == 3 {
                        self.phase = Phase::Playing;
                    } else {
                        self.phase = Phase::Countdown { index: index + 1 };
                        self.phase_timer = if index == 2 { GO_HOLD } else { COUNTDOWN_STEP };
                    }
                }
            }
            Phase::Playing => {
                self.tick_playing(dt, input);
                self.record_graves();
            }
            Phase::RoundOver => {
                // Roster changes made during the round take effect now, so
                // nobody who left is waited for and whoever joined can ready up.
                for (index, setup) in std::mem::take(&mut self.pending_roster) {
                    self.settings.players[index] = setup;
                    self.job_rolled[index] = false;
                    self.ready[index] = false;
                }
                // Each human latches ready independently when their own fire
                // key is pressed. CPU players are ready immediately.
                for i in self.active_indices() {
                    let player = self.settings.players[i];
                    if player.kind == PlayerKind::Human
                        && (input.key_pressed_for(i, player.key_fire)
                            || input.pad_for(i).fire_pressed)
                    {
                        self.ready[i] = true;
                    }
                }
                if self
                    .active_indices()
                    .iter()
                    .all(|&i| self.settings.players[i].kind != PlayerKind::Human || self.ready[i])
                {
                    self.start_round();
                }
            }
            _ => {}
        }
    }

    /// `ProcessGamestate` states 2 and 200..204 call the worm update without applying
    /// player input, so worms already drift along their heading at speed 15.
    fn tick_countdown_worms(&mut self, dt: f64) {
        let dt = worm::physics_dt(dt);
        let mut deaths = Vec::new();
        for i in 0..MAX_PLAYERS {
            if !self.worms[i].active || !self.worms[i].alive {
                continue;
            }
            let w = &mut self.worms[i];
            w.left = false;
            w.right = false;
            w.fire = false;
            w.speed = self.speed;
            self.step_worm(i, dt, &mut deaths);
        }
        self.record_deaths(deaths);
    }

    /// Move one worm; a death is queued as (index, x, y, death-sound count).
    fn step_worm(&mut self, i: usize, dt: f64, deaths: &mut Vec<(usize, f64, f64, u8)>) {
        let w = &mut self.worms[i];
        w.probe_origin = self.settings.probe_origin();
        if w.update(&mut self.grid, dt) {
            deaths.push((i, w.prev_x, w.prev_y, w.death_events));
        }
    }

    /// Remember the first death sprite of every worm this round.
    fn record_graves(&mut self) {
        for rip in &self.entities.rips {
            if let Some(slot) = self.graves.get_mut(rip.owner) {
                slot.get_or_insert((rip.x, rip.y));
            }
        }
    }

    fn record_deaths(&mut self, deaths: Vec<(usize, f64, f64, u8)>) {
        for (index, x, y, calls) in deaths {
            let heading = self.worms[index].heading;
            self.entities.spawn_rip(index, x, y, heading);
            for _ in 0..calls {
                self.cue_at("death.mp3", x);
            }
        }
    }

    fn tick_playing(&mut self, dt: f64, input: &InputSnapshot) {
        let global_dt = dt;
        let dt = worm::physics_dt(dt);

        // 10-second ramp, measured from the round start (the countdown eats
        // the first ~2.8 s).
        if !self.settings.constant_speed {
            let from = self.settings.from_speed() as f64;
            let to = self.settings.to_speed() as f64;
            let t = (self.game_time / 10.0).min(1.0);
            self.speed = from + (to - from) * t;
        } else {
            self.speed = self.settings.constant_speed() as f64;
        }

        // The reticle lives `50 / speed` seconds; `.2` is the fraction elapsed.
        for fx in &mut self.teleport_fx {
            fx.2 += dt * self.speed / 50.0;
        }
        self.teleport_fx.retain(|fx| fx.2 <= 1.0);
        let others_snapshot = self.worms.clone();

        // Input stage (`TForm1.ProcessKeyboard`, end of the original's previous frame):
        // sampled before anything moves, so a worm's job sees the same
        // start-of-frame state as the original.
        let mut plan_ids = Vec::new();
        for i in 0..MAX_PLAYERS {
            if !self.worms[i].active || !self.worms[i].alive {
                continue;
            }
            let setup = self.settings.players[i];
            // Sandbox speed keys scale movement per group; normal matches use
            // the configured global speed unchanged.
            let sandbox_scale = self.sandbox.as_ref().map_or(1.0, |sb| {
                if sb.controlled == i {
                    sb.speed_self
                } else {
                    sb.speed_others
                }
            });
            let w = &mut self.worms[i];
            w.speed = self.speed * sandbox_scale;
            if let Some(sb) = &self.sandbox {
                // Sandbox: only the controlled worm listens, using player 1's
                // keys or gamepad; the rest idle.
                let p0 = self.settings.players[0];
                let pad = input.pad_for(0);
                let ctl = sb.controlled == i;
                // The arrow keys and J/K/L always work too, whatever player 1
                // is bound to.
                let any = |keys: &[u8]| keys.iter().any(|&k| input.key_for(0, k));
                w.left = ctl && (any(&[p0.key_left, VK_LEFT, VK_J]) || pad.left);
                w.right = ctl && (any(&[p0.key_right, VK_RIGHT, VK_L]) || pad.right);
                w.fire = ctl && (any(&[p0.key_fire, VK_UP, VK_DOWN, VK_K]) || pad.fire);
            } else if setup.kind == PlayerKind::Human {
                let pad = input.pad_for(i);
                w.left = input.key_for(i, setup.key_left) || pad.left;
                w.right = input.key_for(i, setup.key_right) || pad.right;
                w.fire = input.key_for(i, setup.key_fire) || pad.fire;
            } else if self.ai_enabled {
                let world = ai::AiWorld {
                    grid: &self.grid,
                    worms: &others_snapshot,
                    entities: &self.entities,
                    bonuses: &self.bonus.slots,
                    team_mode: matches!(self.mode, MatchMode::TeamDeathmatch),
                    scale: self.speed,
                };
                if setup.kind.is_plan() {
                    if let Some(forced) = self.forced_bot_keys {
                        let (left, right, fire) = forced[i];
                        w.left = left;
                        w.right = right;
                        w.fire = fire;
                    } else {
                        // Decided together after the loop (speeds are set by now).
                        plan_ids.push(i);
                    }
                } else {
                    ai::update_cpu(w, &world, self.game_time, &mut self.rng);
                }
            } else {
                w.left = false;
                w.right = false;
                w.fire = false;
            }
        }
        if !plan_ids.is_empty() && !self.predicting {
            let world = ai::AiWorld {
                grid: &self.grid,
                worms: &others_snapshot,
                entities: &self.entities,
                bonuses: &self.bonus.slots,
                team_mode: matches!(self.mode, MatchMode::TeamDeathmatch),
                scale: self.speed,
            };
            ai_plan::update_batch(
                &mut self.plan,
                &mut self.worms,
                &plan_ids,
                &world,
                self.game_time,
            );
        }

        self.bot_keys = [None; MAX_PLAYERS];
        for i in 0..MAX_PLAYERS {
            let w = &self.worms[i];
            if w.active && w.alive && self.settings.players[i].kind.is_plan() && self.ai_enabled {
                self.bot_keys[i] = Some((w.left, w.right, w.fire));
            }
        }

        // `TCerv.posun` per worm: job switch, then movement/bounds/collision,
        // before the next worm's job. The job comes first, so a teleporter
        // pressed on the death frame teleports instead of dying, and
        // branches created by a job move in the same update.
        let mut job_events = Vec::new();
        let mut deaths = Vec::new();
        jobs::begin_frame(self, &mut job_events);
        for i in 0..MAX_PLAYERS {
            if !self.worms[i].active || !self.worms[i].alive {
                continue;
            }
            jobs::run_worm(self, i, dt, global_dt, &mut job_events);
            if !self.worms[i].alive {
                continue;
            }
            if let Some(sb) = &self.sandbox {
                if !sb.all_move && sb.controlled != i {
                    continue;
                }
            }
            self.step_worm(i, dt, &mut deaths);
        }
        self.handle_job_events(job_events);
        // Warper: `TCerv.posun` plays `teleport.mp3` once for
        // each axis that wrapped on this frame.
        for i in 0..MAX_PLAYERS {
            let wraps = std::mem::take(&mut self.worms[i].warp_events);
            for _ in 0..wraps {
                self.cue_at("teleport.mp3", self.worms[i].x);
            }
        }
        self.record_deaths(deaths);

        self.update_effects(dt);

        if self.sandbox.is_some() {
            self.sandbox_tick(dt);
            return;
        }

        let remaining = match self.mode {
            MatchMode::Deathmatch => self.alive_indices().len(),
            MatchMode::TeamDeathmatch => self.alive_team_count(),
        };
        if remaining < 2 {
            self.finish_round();
        }
    }

    fn update_effects(&mut self, dt: f64) {
        // Shots, then bonuses, then the bonus entities (`ProcessGamestate`
        // state 1): a worm killed by a shot cannot collect a bonus this frame.
        let mut ctx = EntityContext {
            grid: &mut self.grid,
            worms: &mut self.worms,
            rng: &mut self.rng,
            now: self.game_time,
            team_mode: self.mode == MatchMode::TeamDeathmatch
                && self.settings.rockets_ignore_teammates,
        };
        self.entities.update_shots(&mut ctx, dt);

        self.bonus.speed = self.speed;
        let events = self.bonus.update(
            &mut self.worms,
            &self.settings,
            &mut self.rng,
            self.game_time,
            dt,
        );
        for event in events {
            match event {
                // Pan is taken from the beam sprite x (X + 15) minus 16.
                BonusEvent::Spawn { x, .. } => self.cue_at(SPAWN_SOUND, x as f64 - 1.0),
                BonusEvent::Pickup { sound, worm, .. } => {
                    if let Some(sound) = sound {
                        let x = self.worms.get(worm).map_or(304.0, |w| w.x);
                        self.cue_at(sound, x);
                    }
                }
                BonusEvent::Fireball {
                    owner,
                    x,
                    y,
                    dx,
                    dy,
                } => {
                    self.entities.spawn_bonus_fireball(owner, x, y, dx, dy);
                }
                BonusEvent::Bomb { x, y, .. } => {
                    self.entities.spawn_bomb(x, y);
                }
                BonusEvent::Digger { owner, x, y } => {
                    self.entities.spawn_digger_at(owner, x, y);
                }
                BonusEvent::Xonix { x, y } => {
                    self.entities.spawn_xonix_at(x, y);
                }
            }
        }

        let mut ctx = EntityContext {
            grid: &mut self.grid,
            worms: &mut self.worms,
            rng: &mut self.rng,
            now: self.game_time,
            team_mode: false,
        };
        self.entities.update_field(&mut ctx, dt);
        for sound in self.entities.take_sounds() {
            self.cue_at(sound.name, sound.x);
        }
    }

    fn handle_job_events(&mut self, events: Vec<JobEvent>) {
        for event in events {
            match event {
                // jobs.rs already spawns projectiles/entities through
                // `game.entities`; consume the remaining presentation events
                // here. Only job-inflicted kills need a death marker/sound.
                JobEvent::Teleported { to, .. } => {
                    self.teleport_fx.push((to.0, to.1, 0.0));
                    self.cue_at("teleport.mp3", to.0);
                }
                JobEvent::WormKilled { victim, .. } => {
                    let worm = &self.worms[victim];
                    let (x, y, heading) = (worm.x, worm.y, worm.heading);
                    self.entities.spawn_rip(victim, x, y, heading);
                    self.cue_at("death.mp3", x);
                }
                _ => {}
            }
        }
    }

    fn finish_round(&mut self) {
        let alive = self.alive_indices();
        let result = match self.mode {
            MatchMode::Deathmatch => {
                let winner = if alive.len() == 1 {
                    Some(alive[0])
                } else {
                    None
                };
                if let Some(w) = winner {
                    self.scores[w] += 1;
                }
                RoundResult {
                    winner,
                    winner_team: None,
                    draw: winner.is_none(),
                }
            }
            MatchMode::TeamDeathmatch => {
                let mut teams: Vec<u8> = self
                    .worms
                    .iter()
                    .filter(|w| w.active && w.alive && (1..=MAX_TEAMS as u8).contains(&w.team))
                    .map(|w| w.team)
                    .collect();
                teams.sort_unstable();
                teams.dedup();
                let winner_team = if teams.len() == 1 {
                    Some(teams[0])
                } else {
                    None
                };
                if let Some(t) = winner_team {
                    if (1..=MAX_TEAMS as u8).contains(&t) {
                        self.team_scores[(t - 1) as usize] += 1;
                    }
                }
                RoundResult {
                    winner: None,
                    winner_team,
                    draw: winner_team.is_none(),
                }
            }
        };

        self.last_result = Some(result);
        // `ProcessGamestate, Unit1.pas 4174-4292` (state 6): restore `+4 = 1` and mana 81.0 for
        // every configured player. This is why the twelve mana bars stay
        // visible on the result screen and show who has not pressed fire.
        // Only the "more rounds" branch does this (`Unit1.pas` 4286-4289);
        // after the final round only the survivors keep their bars.
        let more_rounds = self.remaining_games > 1;
        for i in 0..MAX_PLAYERS {
            if more_rounds && self.settings.players[i].kind.is_active() {
                let w = &mut self.worms[i];
                w.active = true;
                w.alive = true;
                w.mana = MAX_MANA;
                w.paused_by = None;
            }
        }
        // CPU players are ready immediately; humans must press fire.
        for i in self.active_indices() {
            self.ready[i] = self.settings.players[i].kind.is_cpu();
        }
        self.remaining_games = self.remaining_games.saturating_sub(1);
        self.phase = if self.remaining_games == 0 {
            Phase::MatchOver
        } else {
            Phase::RoundOver
        };
        self.phase_timer = 0.0;
    }

    /// The HUD game number. `update_gamenumber` runs only in states 0 and 7
    /// (`Unit1.pas` 4068, 4356), so the round-over screen still shows the
    /// count from before the decrement and the next round start updates it.
    pub fn displayed_game_number(&self) -> u32 {
        if self.phase == Phase::RoundOver {
            self.remaining_games + 1
        } else {
            self.remaining_games
        }
    }

    pub fn winner_score(&self, index: usize) -> u32 {
        self.scores.get(index).copied().unwrap_or(0)
    }

    pub fn team_score(&self, team: u8) -> u32 {
        if (1..=MAX_TEAMS as u8).contains(&team) {
            self.team_scores[(team - 1) as usize]
        } else {
            0
        }
    }
}

/// Start heading for modes 0-2: `get_angle(mapa_x/2, mapa_y/2, start_x, start_y)`
/// is the bearing from the spawn point **to** the map centre (`Unit1.pas`
/// 2585-2600), plus 0/180/90 for modes 0/1/2 (2619, 2629, 2639).
fn spawn_heading(mode: u8, x: f64, y: f64) -> f64 {
    let mut h = (204.0 - y).atan2(304.0 - x).to_degrees();
    match mode {
        1 => h += 180.0,
        2 => h += 90.0,
        _ => {}
    }
    h.rem_euclid(360.0)
}

/// Mode 3 grid for `n >= 4` worms (`Unit1.pas` 2653-2657): `cols =
/// trunc(sqrt(n))`, `rows = trunc(n/cols)`, plus one when `n` is not a square.
fn grid_dims(n: usize) -> (usize, usize) {
    let cols = ((n as f64).sqrt().trunc() as usize).max(1);
    let mut rows = n / cols;
    if n != cols * cols {
        rows += 1;
    }
    (cols, rows)
}

#[cfg(test)]
mod tests {
    #![allow(clippy::field_reassign_with_default)]
    use super::*;
    use crate::sim::settings::Settings;

    #[test]
    fn spawn_heading_modes_0_to_2_point_at_the_centre() {
        // Right extreme: mode 0 faces left (inward), mode 1 right, mode 2 +90.
        assert!((spawn_heading(0, 577.6, 204.0) - 180.0).abs() < 1e-9);
        assert!((spawn_heading(1, 364.8, 204.0) - 0.0).abs() < 1e-9);
        assert!((spawn_heading(2, 486.4, 204.0) - 270.0).abs() < 1e-9);
        // Below the centre (y grows downward): inward is up, i.e. 270.
        assert!((spawn_heading(0, 304.0, 380.0) - 270.0).abs() < 1e-9);
        assert!((spawn_heading(0, 304.0, 20.0) - 90.0).abs() < 1e-9);
    }

    #[test]
    fn mode_3_grid_truncates() {
        assert_eq!(grid_dims(4), (2, 2));
        assert_eq!(grid_dims(7), (2, 4));
        assert_eq!(grid_dims(8), (2, 5));
        assert_eq!(grid_dims(9), (3, 3));
        assert_eq!(grid_dims(10), (3, 4));
        assert_eq!(grid_dims(12), (3, 5));
    }

    #[test]
    fn adopt_players_changes_only_listed_players() {
        let mut game = Game::new(Settings::default());
        game.settings.players[5].job = 7; // a rolled random job
        let mut edited = game.settings.players[3];
        edited.key_left = 99;
        game.phase = Phase::RoundOver;
        game.adopt_players(&[(3, edited)]);
        assert_eq!(game.settings.players[3].key_left, 99);
        assert_eq!(game.settings.players[5].job, 7);
    }

    #[test]
    fn mid_round_edits_swap_keys_now_and_the_roster_later() {
        let mut game = Game::new(Settings::default());
        game.start_match(MatchMode::Deathmatch);
        game.phase = Phase::Playing;
        let before = game.settings.players[0];
        let mut edited = before;
        edited.key_left = 99;
        edited.team = 7;
        let mut off = game.settings.players[1];
        off.kind = crate::sim::settings::PlayerKind::Off;
        game.adopt_players(&[(0, edited), (1, off)]);
        assert_eq!(game.settings.players[0].key_left, 99, "keys swap at once");
        assert_eq!(game.settings.players[0].team, before.team, "team waits");
        assert!(game.settings.players[1].kind.is_active(), "removal waits");
        game.start_round();
        assert_eq!(game.settings.players[0].team, 7);
        assert!(!game.settings.players[1].kind.is_active());
    }

    #[test]
    fn match_starts_with_two_active_worms() {
        let settings = Settings::default();
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        assert_eq!(game.active_indices(), vec![0, 1]);
        assert!(game.worms[0].alive);
        assert!(game.worms[1].alive);
        assert_eq!(game.remaining_games, 50);
    }

    #[test]
    fn bots_play_faster_once_every_human_is_dead() {
        let mut settings = Settings::default();
        settings.players[2].kind = PlayerKind::CpuIq0;
        settings.players[3].kind = PlayerKind::CpuIq0;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        game.phase = Phase::Playing;
        assert!(!game.bots_only());
        game.worms[0].alive = false;
        assert!(!game.bots_only(), "one human still plays");
        game.worms[1].alive = false;
        assert!(game.bots_only());
        game.phase = Phase::RoundOver;
        assert!(!game.bots_only());
        // A match of bots only is not sped up: nobody is waiting.
        let mut settings = Settings::default();
        settings.players[0].kind = PlayerKind::CpuIq0;
        settings.players[1].kind = PlayerKind::CpuIq0;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        game.phase = Phase::Playing;
        assert!(!game.bots_only());
    }

    #[test]
    fn a_real_round_speeds_up_when_the_human_dies() {
        use crate::sim::settings::{CpuStyle, Personality, PlayerSetup};
        let mut settings = Settings::default();
        settings.players[0].kind = PlayerKind::Human;
        for slot in 1..5 {
            let mut cpu = PlayerSetup::new(PlayerKind::Cpu, 6, 0, 0, 0, slot as u8 + 1);
            cpu.set_cpu_style(CpuStyle::new(Personality::Balanced, 1));
            settings.players[slot] = cpu;
        }
        settings.players[5].kind = PlayerKind::Off;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        let snap = InputSnapshot::default();
        let mut seen = false;
        for _ in 0..6000 {
            game.update(1.0 / 60.0, &snap);
            let bots = game.worms.iter().filter(|w| w.active && w.alive).count();
            if game.phase == Phase::Playing && !game.worms[0].alive && bots > 1 {
                assert!(game.bots_only());
                seen = true;
                break;
            }
        }
        assert!(seen, "never saw bots-only play");
    }

    #[test]
    fn adopted_rules_count_from_then_on_and_keep_the_rounds_played() {
        let mut settings = Settings::default();
        settings.game_count_index = 2;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        let total = settings.game_count();
        game.remaining_games = total - 3;
        let mut new = settings;
        new.start_position = 1;
        new.show_score = !settings.show_score;
        new.bonuses = !settings.bonuses;
        new.game_count_index = 4;
        game.adopt_rules(&new);
        assert_eq!(game.settings.start_position, 1);
        assert_eq!(game.settings.show_score, new.show_score);
        assert_eq!(game.settings.bonuses, new.bonuses);
        assert_eq!(game.remaining_games, new.game_count() - 3);
        // Local options are not rules.
        let mut other = new;
        other.sounds = !other.sounds;
        game.adopt_rules(&other);
        assert_eq!(game.settings.sounds, settings.sounds);
    }

    #[test]
    fn race_mode_keeps_last_player_inside_field() {
        let mut settings = Settings::default();
        for player in settings.players.iter_mut().take(6) {
            player.kind = PlayerKind::CpuIq0;
        }
        settings.start_position = 5;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        for worm in game.worms.iter().take(6) {
            assert!(worm.active && worm.alive);
            assert!(worm.y >= 0.0 && worm.y < 408.0);
        }
        assert!(game.worms[5].y < 400.0);
    }

    #[test]
    fn fourteen_players_start_inside_the_field() {
        let mut settings = Settings::default();
        for (index, player) in settings.players.iter_mut().enumerate() {
            player.kind = PlayerKind::CpuIq0;
            player.job = 6;
            player.team = (index % 4 + 1) as u8;
        }
        settings.start_position = 5;
        assert_eq!(settings.active_count(), MAX_PLAYERS);
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        assert_eq!(game.active_indices().len(), MAX_PLAYERS);
        for worm in game.worms.iter().take(MAX_PLAYERS) {
            assert!(worm.active && worm.alive);
            assert!(worm.x >= 0.0 && worm.x < 608.0);
            assert!(worm.y >= 0.0 && worm.y < 408.0);
        }
        assert!(game.worms[MAX_PLAYERS - 1].y < 408.0);
        assert_eq!(game.bonus.slots.len(), MAX_PLAYERS);
    }

    #[test]
    fn team_match_awards_team_round_win() {
        let mut settings = Settings::default();
        settings.players[1].team = 2;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::TeamDeathmatch);
        assert_eq!(game.alive_team_count(), 2);
        game.worms[0].die();
        game.finish_round();
        assert_eq!(game.team_scores[1], 1);
        assert!(matches!(game.phase, Phase::RoundOver));
    }

    #[test]
    fn team_mode_supports_more_than_four_teams() {
        let mut settings = Settings::default();
        for index in 0..6 {
            settings.players[index].kind = PlayerKind::Human;
            settings.players[index].team = index as u8 + 1;
        }
        let mut game = Game::new(settings);
        game.start_match(MatchMode::TeamDeathmatch);
        assert_eq!(game.alive_team_count(), 6);
        for index in 0..5 {
            game.worms[index].die();
        }
        game.finish_round();
        assert_eq!(game.team_score(6), 1);
        assert_eq!(game.team_scores.len(), MAX_TEAMS);
    }

    #[test]
    fn job_activation_precedes_movement_on_the_death_frame() {
        // `TCerv.posun` (job switch) runs before movement/bounds at
        // `TCerv.posun`. A teleporter pressed while heading out of bounds must
        // teleport first, not die on that frame.
        let mut settings = Settings::default();
        settings.players[0].kind = PlayerKind::Human;
        settings.players[0].job = 15;
        settings.players[0].key_fire = 40;
        settings.players[0].key_left = 37;
        settings.players[0].key_right = 39;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        game.phase = Phase::Playing;
        game.ai_enabled = false;
        game.worms[0].spawn(&mut game.grid, 606.0, 200.0, 0.0);
        game.worms[0].job = crate::sim::settings::Job::Teleporter;
        game.worms[0].mana = MAX_MANA;

        let mut input = InputSnapshot::default();
        input.keys[40] = true;
        game.update(1.0 / 60.0, &input);

        assert!(game.worms[0].alive, "teleporter died before its job ran");
        assert!((30.0..=577.0).contains(&game.worms[0].x));
    }

    #[test]
    fn final_round_enters_match_over() {
        let settings = Settings::default();
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        game.remaining_games = 1;
        game.worms[0].die();
        game.finish_round();
        assert_eq!(game.phase, Phase::MatchOver);
    }

    #[test]
    fn a_worm_gets_one_grave_at_its_first_death_sprite() {
        let mut game = Game::new(Settings::default());
        game.start_match(MatchMode::Deathmatch);
        game.entities.spawn_rip(1, 100.0, 50.0, 0.0);
        game.record_graves();
        game.entities.rips.clear();
        game.entities.spawn_rip(1, 300.0, 60.0, 0.0);
        game.record_graves();
        assert_eq!(game.graves[1], Some((100.0, 50.0)));
        assert_eq!(game.graves[0], None);
        game.start_round();
        assert_eq!(game.graves[1], None);
    }

    #[test]
    fn a_bonus_spawns_in_a_long_enough_normal_round() {
        let mut settings = Settings::default();
        // Two stationary humans on the race grid never collide, so the round
        // lasts long enough for a bonus (cooldown 0..2.9 s, beam 1.44 s).
        settings.start_position = 5;
        settings.bonuses = true;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        let input = InputSnapshot::default();
        for _ in 0..(45 * 60) {
            game.update(1.0 / 60.0, &input);
        }
        let spawned = game.bonus.slots.iter().any(|slot| {
            !matches!(
                slot.phase,
                crate::sim::bonus::BonusPhase::Waiting | crate::sim::bonus::BonusPhase::Cooldown
            )
        });
        assert!(spawned, "no bonus slot left the cooldown phase");
    }

    /// Drive a fixed six-second replay with scripted turning and fire. Round
    /// start, bonus spawns, projectiles and death all consume the seeded RNG.
    fn run_replay(seed: u32) -> (u64, usize) {
        let mut settings = Settings::default();
        settings.bonuses = true;
        // Race spacing keeps the two spawn points apart.
        settings.start_position = 5;
        let mut game = Game::with_seed(settings, seed);
        game.start_match(MatchMode::Deathmatch);
        game.ai_enabled = false;

        let mut input = InputSnapshot::default();
        let p0_fire = settings.players[0].key_fire as usize;
        let p1_fire = settings.players[1].key_fire as usize;
        let mut frames = 0;
        for frame in 0..360 {
            input.keys = [false; 256];
            input.keys[if (frame / 30) % 2 == 0 { 37 } else { 39 }] = true;
            input.keys[p0_fire] = true; // player 0 fire
            input.keys[p1_fire] = true; // player 1 fire
            game.update(1.0 / 60.0, &input);
            frames += 1;
            if matches!(game.phase, Phase::RoundOver | Phase::MatchOver) {
                break;
            }
        }
        (game.state_digest(), frames)
    }

    #[test]
    fn gamepad_actions_drive_a_normal_human_worm() {
        let mut settings = Settings::default();
        settings.start_position = 5;
        settings.players[0].job = 0;
        settings.players[1].job = 0;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        game.phase = Phase::Playing;
        game.phase_timer = 0.0;
        let before = game.worms[0].heading;
        let mut input = InputSnapshot::default();
        input.player_pad[0] = PadState {
            left: false,
            right: true,
            fire: true,
            fire_pressed: true,
        };
        for _ in 0..10 {
            game.update(1.0 / 60.0, &input);
        }
        assert_ne!(game.worms[0].heading, before, "gamepad did not turn");
        assert!(game.worms[0].fire, "gamepad fire was not applied");
    }

    #[test]
    fn per_player_input_overrides_only_when_enabled() {
        let mut input = InputSnapshot::default();
        input.keys[37] = true;
        input.player_keys[0][37] = false;
        input.player_keys[1][37] = true;
        assert!(
            input.key_for(0, 37),
            "single-keyboard mode uses merged keys"
        );

        input.per_player = true;
        assert!(!input.key_for(0, 37));
        assert!(input.key_for(1, 37));
        // Out-of-range indices fall back instead of panicking.
        assert!(input.key_for(MAX_PLAYERS, 37));

        input.player_pressed[1][65] = true;
        assert!(input.key_pressed_for(1, 65));
        assert!(!input.key_pressed_for(0, 65));
    }

    #[test]
    fn seeded_replay_is_deterministic() {
        let first = run_replay(0x1234_5678);
        let second = run_replay(0x1234_5678);
        assert_eq!(first, second, "same seed and inputs diverged");

        // Regression anchor: update deliberately if simulation behaviour
        // changes. `eprintln!` shows the new value under `--nocapture`.
        eprintln!("replay digest {:#018x} after {} frames", first.0, first.1);
        assert_eq!(first, (0x654b_efbd_a5af_cde3, 360));
    }

    #[test]
    fn cpu_match_runs_every_job_without_panicking() {
        use crate::sim::settings::PlayerSetup;
        for job in 1..=20u8 {
            let mut settings = Settings::default();
            settings.start_position = 5;
            settings.players[0] = PlayerSetup::new(PlayerKind::CpuIq10, job, 0, 0, 0, 1);
            settings.players[1] = PlayerSetup::new(PlayerKind::CpuIq10, 12, 0, 0, 0, 2);
            settings.players[2] = PlayerSetup::new(PlayerKind::CpuIq0, job, 0, 0, 0, 3);
            let mut game = Game::new(settings);
            game.start_match(MatchMode::Deathmatch);
            let input = InputSnapshot::default();
            let mut steered = false;
            for _ in 0..900 {
                game.update(1.0 / 60.0, &input);
                steered |= game.worms[0].left || game.worms[0].right || game.worms[2].left;
            }
            assert!(steered, "job {job}: the CPU never steered");
        }
    }

    #[test]
    fn countdown_takes_2_8_seconds_and_runs_at_speed_15() {
        let mut settings = Settings::default();
        settings.start_position = 5;
        settings.constant_speed = true;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        let x0 = game.worms[0].x;
        let input = InputSnapshot::default();
        let dt = 0.01;
        let mut frames = 0;
        while game.phase != Phase::Playing {
            assert_eq!(game.speed, COUNTDOWN_SPEED);
            game.update(dt, &input);
            frames += 1;
            assert!(frames < 400);
        }
        // 0.5 + 3 * 0.6 + 0.5 s (the f32 0.5 compares strictly in the
        // original, so allow a frame of slack).
        assert!(
            (2.79..=2.82).contains(&game.game_time),
            "{}",
            game.game_time
        );
        // Race start: heading 0, 15 px/s for 2.8 s.
        assert!((game.worms[0].x - x0 - 42.0).abs() < 1.0);

        game.update(dt, &input);
        assert_eq!(game.speed, settings.constant_speed() as f64);
    }

    #[test]
    fn speed_ramp_counts_from_the_round_start() {
        let mut settings = Settings::default();
        settings.start_position = 5;
        settings.constant_speed = false;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        game.ai_enabled = false;
        let input = InputSnapshot::default();
        while game.phase != Phase::Playing {
            game.update(0.01, &input);
        }
        game.update(0.01, &input);
        let (from, to) = (settings.from_speed() as f64, settings.to_speed() as f64);
        let expected = from + (to - from) * game.game_time / 10.0;
        assert!((game.speed - expected).abs() < 1e-9);
        assert!(game.game_time > 2.8, "ramp did not include the countdown");
    }

    #[test]
    fn random_job_is_rerolled_every_round_and_not_saved() {
        let mut settings = Settings::default();
        settings.players[0].job = 0xff;
        let mut game = Game::with_seed(settings, 99);
        let mut seen = std::collections::HashSet::new();
        for _ in 0..12 {
            game.start_round();
            assert_eq!(game.settings.players[0].job, 0xff);
            assert!(game.job_rolled[0]);
            let job = game.worms[0].job.code();
            assert!((1..=20).contains(&job));
            seen.insert(job);
        }
        assert!(seen.len() > 1, "the job never changed between rounds");
    }

    #[test]
    fn game_number_updates_at_round_start_not_round_end() {
        let mut game = Game::with_seed(Settings::default(), 5);
        game.start_match(MatchMode::Deathmatch);
        let start = game.remaining_games;
        assert_eq!(game.displayed_game_number(), start);
        game.finish_round();
        assert_eq!(game.phase, Phase::RoundOver);
        assert_eq!(game.displayed_game_number(), start);
        game.start_round();
        assert_eq!(game.displayed_game_number(), start - 1);
    }

    #[test]
    fn match_over_keeps_only_survivors_active() {
        let mut game = Game::with_seed(Settings::default(), 5);
        game.start_match(MatchMode::Deathmatch);
        game.remaining_games = 1;
        for w in game.worms.iter_mut().filter(|w| w.active).skip(1) {
            w.alive = false;
        }
        game.finish_round();
        assert_eq!(game.phase, Phase::MatchOver);
        let alive = game.worms.iter().filter(|w| w.active && w.alive).count();
        assert_eq!(alive, 1);
    }

    #[test]
    fn round_over_restores_every_player() {
        let mut game = Game::with_seed(Settings::default(), 5);
        game.start_match(MatchMode::Deathmatch);
        game.remaining_games = 3;
        let configured = game.active_indices().len();
        for w in game.worms.iter_mut().filter(|w| w.active).skip(1) {
            w.alive = false;
        }
        game.finish_round();
        assert_eq!(game.phase, Phase::RoundOver);
        let alive = game.worms.iter().filter(|w| w.active && w.alive).count();
        assert_eq!(alive, configured);
    }

    #[test]
    fn positions_off_hides_trails_only_during_the_countdown() {
        let mut settings = Settings::default();
        settings.show_positions = false;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        assert!(game.trails_hidden());
        game.phase = Phase::Playing;
        assert!(!game.trails_hidden());
    }

    #[test]
    fn countdown_reaches_playing() {
        let mut settings = Settings::default();
        // Race spacing keeps the two countdown-driven worms apart; the
        // default proportional spawn can collide before the countdown ends.
        settings.start_position = 5;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        let input = InputSnapshot::default();
        for _ in 0..240 {
            game.update(1.0 / 60.0, &input);
        }
        assert_eq!(game.phase, Phase::Playing);
    }
}
