//! Player/game settings.
//!
//! The port stores them as human-readable TOML (`wurmiemania.toml`, see
//! `settings_toml.rs`). The original game's 164-byte binary `wurmiemania.cfg`
//! (12 player records of 12 bytes, then 20 global bytes, no header or checksum)
//! is still understood as a one-way legacy import: [`Settings::decode`] reads
//! it (and the port's earlier 188-byte 14-player variant), and the next save
//! writes TOML. The legacy file is never modified.

use std::fs;
use std::path::{Path, PathBuf};

use anyhow::{bail, Context, Result};

/// The port supports up to 14 players. The original engine has 12 worm slots
/// plus a 13th object, so this is a deliberate extension.
pub const MAX_PLAYERS: usize = 14;
/// The original cfg stores team ids `1..=4`; the port keeps the same byte but
/// allows one team per player so 14-player matches can use more than four
/// teams. This is a deliberate extension, not original behaviour.
pub const MAX_TEAMS: usize = MAX_PLAYERS;
pub const PLAYER_RECORD_SIZE: usize = 12;
/// Legacy 12-player `wurmiemania.cfg` length (12*12 + 20).
pub const LEGACY_CFG_SIZE: usize = 12 * PLAYER_RECORD_SIZE + 20;
/// Current 14-player config length (14*12 + 20).
pub const CFG_SIZE: usize = MAX_PLAYERS * PLAYER_RECORD_SIZE + 20;
pub const GLOBAL_OFFSET: usize = MAX_PLAYERS * PLAYER_RECORD_SIZE;

pub const GAME_COUNT_OPTIONS: [u32; 6] = [3, 10, 21, 50, 100, 1000];
pub const SPEED_OPTIONS: [u32; 10] = [30, 40, 50, 60, 70, 80, 90, 100, 120, 150];

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
#[repr(u8)]
pub enum PlayerKind {
    Empty = 0,
    Off = 1,
    Human = 2,
    CpuIq0 = 3,
    CpuIq10 = 4,
    /// The player-facing computer opponent (`sim/ai_plan`): its personality
    /// and difficulty are stored in the two key bytes (see [`CpuStyle`]).
    Cpu = 13,
}

impl PlayerKind {
    pub fn from_u8(value: u8) -> Self {
        match value {
            0 => Self::Empty,
            1 => Self::Off,
            2 => Self::Human,
            3 => Self::CpuIq0,
            4 => Self::CpuIq10,
            // The test opponents of earlier versions read as the `cpu` kind
            // (see `PlayerKind::legacy_difficulty`).
            5..=13 => Self::Cpu,
            _ => Self::Off,
        }
    }

    pub fn label(self) -> &'static str {
        match self {
            Self::Empty | Self::Off => "off",
            Self::Human => "human",
            Self::CpuIq0 => "cpuiq0",
            Self::CpuIq10 => "cpuiq10",
            Self::Cpu => "cpu",
        }
    }

    pub fn is_active(self) -> bool {
        !matches!(self, Self::Empty | Self::Off)
    }

    /// The port's own computer opponent (`sim/ai_plan`).
    pub fn is_plan(self) -> bool {
        self == Self::Cpu
    }

    /// Difficulty a record of an earlier version's test opponent plays at
    /// (codes 5..=12 of the binary file), `None` for any other code.
    pub fn legacy_difficulty(code: u8) -> Option<u8> {
        match code {
            5 => Some(5),
            6 | 10 => Some(2),
            7 | 11 => Some(3),
            8 | 12 => Some(4),
            9 => Some(1),
            _ => None,
        }
    }

    pub fn is_cpu(self) -> bool {
        matches!(self, Self::CpuIq0 | Self::CpuIq10 | Self::Cpu)
    }

    /// Cycle order used by the original player-type modal.
    pub fn cycle(self) -> Self {
        match self {
            Self::Off => Self::Human,
            Self::Human => Self::CpuIq0,
            Self::CpuIq0 => Self::CpuIq10,
            Self::CpuIq10 => Self::Cpu,
            Self::Cpu => Self::Off,
            Self::Empty => Self::Off,
        }
    }
}

/// How a computer opponent plays: what it goes for ([`Personality`]) and how
/// well ([`CpuStyle::difficulty`], 1..=5).
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub struct CpuStyle {
    pub personality: Personality,
    pub difficulty: u8,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, Default)]
#[repr(u8)]
pub enum Personality {
    /// Claims space and fights when it pays.
    #[default]
    Balanced = 0,
    /// Goes for the enemy early and accepts risk.
    Attacker = 1,
    /// Claims and fills, fights only when it has to.
    Defender = 2,
}

impl Personality {
    pub const ALL: [Personality; 3] = [Self::Balanced, Self::Attacker, Self::Defender];

    pub fn from_code(code: u8) -> Self {
        Self::ALL.get(code as usize).copied().unwrap_or_default()
    }

    pub fn label(self) -> &'static str {
        match self {
            Self::Balanced => "balanced",
            Self::Attacker => "attacker",
            Self::Defender => "defender",
        }
    }

    /// At most four letters: the setup row has to leave a gap before the
    /// difficulty cell.
    pub fn short_label(self) -> &'static str {
        match self {
            Self::Balanced => "mix",
            Self::Attacker => "hunt",
            Self::Defender => "safe",
        }
    }

    pub fn from_name(name: &str) -> Option<Self> {
        let lower = name.trim().to_ascii_lowercase();
        Self::ALL
            .into_iter()
            .find(|p| p.label() == lower || p.short_label() == lower)
    }

    pub fn next(self) -> Self {
        Self::ALL[(self as usize + 1) % Self::ALL.len()]
    }
}

impl CpuStyle {
    pub const MIN_DIFFICULTY: u8 = 1;
    pub const MAX_DIFFICULTY: u8 = 5;
    pub const DEFAULT_DIFFICULTY: u8 = 5;
    pub const DIFFICULTY_NAMES: [&'static str; 5] = ["novice", "easy", "normal", "hard", "expert"];

    pub fn new(personality: Personality, difficulty: u8) -> Self {
        Self {
            personality,
            difficulty: difficulty.clamp(Self::MIN_DIFFICULTY, Self::MAX_DIFFICULTY),
        }
    }

    /// Decode the two key bytes of a [`PlayerKind::Cpu`] record; anything that
    /// is not a valid value (a leftover key code) reads as the default.
    pub fn from_codes(left: u8, right: u8) -> Self {
        let difficulty = if (Self::MIN_DIFFICULTY..=Self::MAX_DIFFICULTY).contains(&right) {
            right
        } else {
            Self::DEFAULT_DIFFICULTY
        };
        Self::new(Personality::from_code(left), difficulty)
    }

    pub fn difficulty_label(self) -> &'static str {
        Self::DIFFICULTY_NAMES[self.difficulty as usize - 1]
    }

    pub fn difficulty_from_name(name: &str) -> Option<u8> {
        let lower = name.trim().to_ascii_lowercase();
        if let Ok(n) = lower.parse::<u8>() {
            return (Self::MIN_DIFFICULTY..=Self::MAX_DIFFICULTY)
                .contains(&n)
                .then_some(n);
        }
        Self::DIFFICULTY_NAMES
            .iter()
            .position(|n| *n == lower)
            .map(|i| i as u8 + 1)
    }

    pub fn next_difficulty(self) -> u8 {
        if self.difficulty >= Self::MAX_DIFFICULTY {
            Self::MIN_DIFFICULTY
        } else {
            self.difficulty + 1
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
#[repr(u8)]
pub enum Job {
    None = 0,
    Traveller = 1,
    Speeder = 2,
    Stopper = 3,
    Warper = 4,
    Reverser = 5,
    Killer = 6,
    LaserShooter = 7,
    Multiplier = 8,
    VirusInfester = 9,
    Repeller = 10,
    RocketLauncher = 11,
    AtomicBomber = 12,
    Reproducer = 13,
    Erector = 14,
    Teleporter = 15,
    Shooter = 16,
    Infernal = 17,
    Thicker = 18,
    Pauser = 19,
    VirusController = 20,
    Random = 0xff,
}

impl Job {
    pub fn from_code(code: u8) -> Self {
        match code {
            1 => Self::Traveller,
            2 => Self::Speeder,
            3 => Self::Stopper,
            4 => Self::Warper,
            5 => Self::Reverser,
            6 => Self::Killer,
            7 => Self::LaserShooter,
            8 => Self::Multiplier,
            9 => Self::VirusInfester,
            10 => Self::Repeller,
            11 => Self::RocketLauncher,
            12 => Self::AtomicBomber,
            13 => Self::Reproducer,
            14 => Self::Erector,
            15 => Self::Teleporter,
            16 => Self::Shooter,
            17 => Self::Infernal,
            18 => Self::Thicker,
            19 => Self::Pauser,
            20 => Self::VirusController,
            0xff => Self::Random,
            _ => Self::None,
        }
    }

    pub fn code(self) -> u8 {
        self as u8
    }

    pub fn label(self) -> &'static str {
        match self {
            Self::None => "empty",
            Self::Traveller => "traveller",
            Self::Speeder => "speeder",
            Self::Stopper => "stopper",
            Self::Warper => "warper",
            Self::Reverser => "reverser",
            Self::Killer => "killer",
            Self::LaserShooter => "laser_shooter",
            Self::Multiplier => "multiplier",
            Self::VirusInfester => "virus_infester",
            Self::Repeller => "repeller",
            Self::RocketLauncher => "rocket_launcher",
            Self::AtomicBomber => "atomic_bomber",
            Self::Reproducer => "reproducer",
            Self::Erector => "erector",
            Self::Teleporter => "teleporter",
            Self::Shooter => "shooter",
            Self::Infernal => "w_infernal",
            Self::Thicker => "w_thicker",
            Self::Pauser => "pauser",
            Self::VirusController => "virus_controller",
            Self::Random => "random",
        }
    }

    /// 1-based position in the setup job picker (`MENU_ORDER` without
    /// `Random`), used for display numbers.
    pub fn menu_position(self) -> Option<usize> {
        Self::MENU_ORDER
            .iter()
            .take(Self::MENU_ORDER.len() - 1)
            .position(|&job| job == self)
            .map(|index| index + 1)
    }

    /// One-line description shown in the job preview. Every real job uses the
    /// exact wording from the main-menu marquee (`marquee::TEXT`); `Random`
    /// has no marquee line and gets a short port-only one.
    pub fn description(self) -> Option<&'static str> {
        Some(match self {
            Self::None => return None,
            Self::Traveller => "can go through another worms",
            Self::Speeder => "can go faster",
            Self::Stopper => "can stop other players",
            Self::Warper => "can teleport itself from the edge of the screen",
            Self::Reverser => "can move from its tail",
            Self::Killer => "can shoot a fireball",
            Self::LaserShooter => "can shoot four laser fires",
            Self::Multiplier => "can multiply themselves",
            Self::VirusInfester => "can unleash viruses",
            Self::Repeller => "can repell other players",
            Self::RocketLauncher => "can launch a rocket which pursues the enemy",
            Self::AtomicBomber => "can fire an atomic bomb",
            Self::Reproducer => "can multiply themselves",
            Self::Erector => "can interconnect the starting position with the current position",
            Self::Teleporter => "can teleport itself to a random location",
            Self::Shooter => "can fire seven shots",
            Self::Infernal => "can use infernal fire",
            Self::Thicker => "can become thick",
            Self::Pauser => "can stop itself",
            Self::VirusController => "can unleash and control viruses",
            Self::Random => "picks a random job",
        })
    }

    /// Job-menu order. This is intentionally **not** the original order: the
    /// user asked for offensive abilities first, then movement, then defensive
    /// and structural abilities, with `Random` last. Job ids and cfg encoding
    /// are unchanged; only the popup/cycle order differs.
    pub const MENU_ORDER: [Job; 21] = [
        Job::Killer,
        Job::Shooter,
        Job::LaserShooter,
        Job::Infernal,
        Job::RocketLauncher,
        Job::AtomicBomber,
        Job::Repeller,
        Job::Teleporter,
        Job::Traveller,
        Job::Warper,
        Job::Speeder,
        Job::Stopper,
        Job::Pauser,
        Job::VirusInfester,
        Job::VirusController,
        Job::Multiplier,
        Job::Reproducer,
        Job::Reverser,
        Job::Erector,
        Job::Thicker,
        Job::Random,
    ];
}

/// Exact 12-byte player record.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct PlayerSetup {
    pub kind: PlayerKind,
    /// 1..20, or `0xff` for random.
    pub job: u8,
    pub reserved: [u8; 6],
    pub key_left: u8,
    pub key_right: u8,
    pub key_fire: u8,
    pub team: u8,
    /// The style this slot last played as a [`PlayerKind::Cpu`], kept while
    /// it is another kind (its key cells hold the human keys then), so
    /// switching back to `cpu` brings the personality and difficulty back.
    /// Not part of the file; lives for the session.
    pub cpu_memory: CpuStyle,
}

impl PlayerSetup {
    pub const fn new(kind: PlayerKind, job: u8, left: u8, right: u8, fire: u8, team: u8) -> Self {
        Self {
            kind,
            job,
            reserved: [0; 6],
            key_left: left,
            key_right: right,
            key_fire: fire,
            team,
            cpu_memory: CpuStyle {
                personality: Personality::Balanced,
                difficulty: CpuStyle::DEFAULT_DIFFICULTY,
            },
        }
    }

    pub fn job(&self) -> Job {
        Job::from_code(self.job)
    }

    /// Personality and difficulty of a [`PlayerKind::Cpu`] player. The two
    /// cells of the setup row that hold the left and right key of a human
    /// hold these instead.
    pub fn cpu_style(&self) -> CpuStyle {
        CpuStyle::from_codes(self.key_left, self.key_right)
    }

    pub fn set_cpu_style(&mut self, style: CpuStyle) {
        self.key_left = style.personality as u8;
        self.key_right = style.difficulty;
        self.cpu_memory = style;
    }

    /// Stable fingerprint of the physical input device this player's keys were
    /// rebound on. `0` means "any keyboard" / the legacy merged input.
    /// Stored in the first four reserved cfg bytes, so the record size is
    /// unchanged.
    pub fn keyboard_id(&self) -> u32 {
        u32::from_le_bytes([
            self.reserved[0],
            self.reserved[1],
            self.reserved[2],
            self.reserved[3],
        ])
    }

    pub fn set_keyboard_id(&mut self, id: u32) {
        self.reserved[..4].copy_from_slice(&id.to_le_bytes());
    }

    /// Whether the three key bytes hold logical gamepad controls rather than
    /// keyboard VK codes. Stored in reserved byte 4; zero (old configs) means
    /// keyboard.
    pub fn input_is_gamepad(&self) -> bool {
        self.reserved[4] != 0
    }

    pub fn set_input_is_gamepad(&mut self, gamepad: bool) {
        self.reserved[4] = u8::from(gamepad);
    }

    /// One-byte tag of the assigned device's name, in reserved byte 5. It lets
    /// the assignment follow the same keyboard model to a new USB port, whose
    /// fingerprint differs. Zero means unknown.
    pub fn device_name_tag(&self) -> u8 {
        self.reserved[5]
    }

    pub fn set_device_name_tag(&mut self, tag: u8) {
        self.reserved[5] = tag;
    }

    fn decode(record: &[u8]) -> Self {
        let legacy = PlayerKind::legacy_difficulty(record[0]);
        let mut setup = Self {
            cpu_memory: Self::new(PlayerKind::Off, 0, 0, 0, 0, 0).cpu_memory,
            kind: PlayerKind::from_u8(record[0]),
            job: record[1],
            reserved: [
                record[2], record[3], record[4], record[5], record[6], record[7],
            ],
            key_left: record[8],
            key_right: record[9],
            key_fire: record[10],
            team: record[11],
        };
        if let Some(difficulty) = legacy {
            setup.set_cpu_style(CpuStyle::new(Personality::Balanced, difficulty));
        } else if setup.kind == PlayerKind::Cpu {
            setup.cpu_memory = setup.cpu_style();
        }
        setup
    }

    pub fn encode(self, out: &mut [u8]) {
        out[0] = self.kind as u8;
        out[1] = self.job;
        out[2..8].copy_from_slice(&self.reserved);
        out[8] = self.key_left;
        out[9] = self.key_right;
        out[10] = self.key_fire;
        out[11] = self.team;
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Settings {
    pub players: [PlayerSetup; MAX_PLAYERS],
    pub bonuses: bool,
    pub constant_speed: bool,
    pub start_position: u8,
    pub show_game_number: bool,
    pub show_game_time: bool,
    pub show_real_time: bool,
    pub show_score: bool,
    pub show_positions: bool,
    pub game_count_index: u8,
    pub constant_speed_index: u8,
    pub from_speed_index: u8,
    pub to_speed_index: u8,
    pub sounds: bool,
    pub background_effect: bool,
    pub speech: bool,
    pub music: bool,
    pub stereo_swap: bool,
    /// The orbiting infernal flames also turn with the worm (port default);
    /// false is the original, where they keep their own angle. Only in the
    /// TOML settings.
    pub infernal_follows_heading: bool,
    /// In team mode a rocket neither targets nor hits its owner's teammates
    /// (port default); false is the original. Only in the TOML settings.
    pub rockets_ignore_teammates: bool,
    /// The 3 px look-ahead death probe is measured from the centre of the 2x2
    /// head, `(x - 0.5, y - 0.5)` (port default), so it reaches equally far in
    /// every direction. false is the original, `(x - 1, y - 1)`, which sees
    /// 1 px less ahead towards east and south. Only in the TOML settings.
    pub symmetric_probe: bool,
    /// How many times faster a round runs once every human is dead and only
    /// computer opponents are left (1 = no speed-up). Only this computer's
    /// choice; an online match follows the host's. Only in the TOML settings.
    pub bot_speedup: u8,
    /// Master output level, 0..=100; 0 means silent. In a legacy cfg it lives
    /// in the first padding byte (`g[17]`, shipped value `0x20` = 32%).
    pub volume: u8,
    /// Per-physical-keyboard input (Linux evdev). In a legacy cfg it is
    /// padding byte `g[18]`; a value other than `1` keeps the merged input.
    pub per_keyboard: bool,
}

/// Set in the last padding byte of the binary form when it carries the
/// simulation rules (bits 0..=2).
const RULE_MARKER: u8 = 0x80;

impl Settings {
    pub const DEFAULT_BOT_SPEEDUP: u8 = 4;
    pub const MAX_BOT_SPEEDUP: u8 = 16;
}

impl Default for Settings {
    /// The shipped defaults (`assets/wurmiemania.toml` must equal this).
    fn default() -> Self {
        let mut players = [PlayerSetup::new(PlayerKind::Off, 6, 37, 39, 40, 1); MAX_PLAYERS];
        players[0] = PlayerSetup::new(PlayerKind::Human, 6, 37, 39, 38, 1);
        players[1] = PlayerSetup::new(PlayerKind::Human, 6, 90, 67, 88, 2);
        players[2] = PlayerSetup::new(PlayerKind::Off, 6, 74, 76, 75, 1);
        players[3] = PlayerSetup::new(PlayerKind::Off, 6, 49, 65, 81, 1);
        players[4] = PlayerSetup::new(PlayerKind::Off, 6, 100, 102, 101, 1);
        players[5] = PlayerSetup::new(PlayerKind::Off, 6, 82, 89, 84, 1);
        players[6] = PlayerSetup::new(PlayerKind::Off, 6, 187, 187, 187, 1);
        players[7] = PlayerSetup::new(PlayerKind::Off, 6, 187, 187, 187, 1);
        players[8] = PlayerSetup::new(PlayerKind::Off, 6, 187, 187, 187, 1);
        players[9] = PlayerSetup::new(PlayerKind::Off, 6, 187, 187, 187, 1);
        players[10] = PlayerSetup::new(PlayerKind::Off, 6, 187, 187, 187, 1);
        players[11] = PlayerSetup::new(PlayerKind::Off, 6, 187, 187, 187, 1);
        players[12] = PlayerSetup::new(PlayerKind::Off, 6, 187, 187, 187, 1);
        players[13] = PlayerSetup::new(PlayerKind::Off, 6, 187, 187, 187, 1);

        Self {
            players,
            bonuses: true,
            constant_speed: true,
            start_position: 4,
            show_game_number: true,
            show_game_time: true,
            show_real_time: true,
            show_score: true,
            show_positions: true,
            game_count_index: 3,
            constant_speed_index: 2,
            from_speed_index: 4,
            to_speed_index: 2,
            sounds: true,
            background_effect: true,
            speech: true,
            music: true,
            stereo_swap: false,
            infernal_follows_heading: true,
            rockets_ignore_teammates: true,
            symmetric_probe: true,
            bot_speedup: Settings::DEFAULT_BOT_SPEEDUP,
            volume: 50,
            per_keyboard: false,
        }
    }
}

impl Settings {
    /// Offset subtracted from the head position to get the probe origin.
    pub fn probe_origin(&self) -> f64 {
        if self.symmetric_probe {
            0.5
        } else {
            1.0
        }
    }

    /// The original game's shipped `wurmiemania.cfg` (imports of it must equal this).
    #[cfg(test)]
    pub(crate) fn original_default() -> Self {
        let mut players = [PlayerSetup::new(PlayerKind::Off, 6, 37, 39, 40, 2); MAX_PLAYERS];
        players[0] = PlayerSetup::new(PlayerKind::Human, 6, 37, 39, 40, 1);
        players[1] = PlayerSetup::new(PlayerKind::Human, 6, 65, 68, 83, 1);
        players[2] = PlayerSetup::new(PlayerKind::Off, 0xff, 37, 39, 40, 2);
        players[3] = PlayerSetup::new(PlayerKind::Off, 6, 81, 69, 87, 2);
        players[4] = PlayerSetup::new(PlayerKind::Off, 6, 33, 36, 35, 2);
        players[5] = PlayerSetup::new(PlayerKind::Off, 6, 55, 36, 96, 2);
        players[6] = PlayerSetup::new(PlayerKind::Off, 6, 65, 66, 67, 2);
        players[7] = PlayerSetup::new(PlayerKind::Off, 6, 27, 47, 40, 2);
        players[8] = PlayerSetup::new(PlayerKind::Off, 6, 68, 76, 40, 2);
        players[9] = PlayerSetup::new(PlayerKind::Off, 6, 33, 36, 35, 2);
        players[10] = PlayerSetup::new(PlayerKind::Off, 6, 81, 90, 65, 2);
        players[11] = PlayerSetup::new(PlayerKind::Off, 6, 32, 51, 40, 2);
        players[12] = PlayerSetup::new(PlayerKind::Off, 6, 74, 76, 75, 3);
        players[13] = PlayerSetup::new(PlayerKind::Off, 6, 73, 79, 80, 4);

        Self {
            players,
            bonuses: true,
            constant_speed: true,
            start_position: 3,
            show_game_number: true,
            show_game_time: true,
            show_real_time: true,
            show_score: true,
            show_positions: true,
            game_count_index: 3,
            constant_speed_index: 2,
            from_speed_index: 4,
            to_speed_index: 2,
            sounds: true,
            background_effect: true,
            speech: true,
            music: true,
            stereo_swap: false,
            infernal_follows_heading: true,
            rockets_ignore_teammates: true,
            symmetric_probe: true,
            bot_speedup: Settings::DEFAULT_BOT_SPEEDUP,
            volume: 0x20,
            per_keyboard: false,
        }
    }
}

impl Settings {
    /// Import the original binary `wurmiemania.cfg` (legacy, read-only).
    pub fn decode(bytes: &[u8]) -> Result<Self> {
        // Accept both the original 164-byte 12-player file and the port's
        // 188-byte 14-player extension. The global block always follows the
        // player records in the file.
        let (player_count, global_offset) = match bytes.len() {
            LEGACY_CFG_SIZE => (12, 12 * PLAYER_RECORD_SIZE),
            CFG_SIZE => (MAX_PLAYERS, GLOBAL_OFFSET),
            other => {
                bail!("wurmiemania.cfg must be {LEGACY_CFG_SIZE} or {CFG_SIZE} bytes, got {other}")
            }
        };
        let mut players = [PlayerSetup::new(PlayerKind::Off, 6, 0, 0, 0, 1); MAX_PLAYERS];
        for (index, player) in players.iter_mut().take(player_count).enumerate() {
            let start = index * PLAYER_RECORD_SIZE;
            *player = PlayerSetup::decode(&bytes[start..start + PLAYER_RECORD_SIZE]);
        }
        if player_count < MAX_PLAYERS {
            // A legacy 12-player file has no records for slots 12/13; give
            // them usable default keys instead of leaving VK 0.
            let defaults = Self::default();
            players[player_count..].copy_from_slice(&defaults.players[player_count..]);
        }
        let g = &bytes[global_offset..];
        Ok(Self {
            players,
            bonuses: g[0] != 0,
            constant_speed: g[1] != 0,
            start_position: g[2],
            show_game_number: g[3] != 0,
            show_game_time: g[4] != 0,
            show_real_time: g[5] != 0,
            show_score: g[6] != 0,
            show_positions: g[7] != 0,
            game_count_index: g[8].min(5),
            constant_speed_index: g[9].min(9),
            from_speed_index: g[10].min(9),
            to_speed_index: g[11].min(9),
            sounds: g[12] != 0,
            background_effect: g[13] != 0,
            speech: g[14] != 0,
            music: g[15] != 0,
            stereo_swap: g[16] != 0,
            // The simulation rules that the file format has no place for ride
            // in the last padding byte when the marker bit is set (the
            // shipped padding is 0x20, so old files read as the defaults).
            // An online match carries the host's rules this way.
            infernal_follows_heading: g[19] & RULE_MARKER == 0 || g[19] & 1 != 0,
            rockets_ignore_teammates: g[19] & RULE_MARKER == 0 || g[19] & 2 != 0,
            symmetric_probe: g[19] & RULE_MARKER == 0 || g[19] & 4 != 0,
            bot_speedup: Settings::DEFAULT_BOT_SPEEDUP,
            volume: g[17].min(100),
            // The shipped file has arbitrary padding (0x20) here. Only the
            // explicit value 1 enables the port-only per-keyboard mode.
            per_keyboard: g[18] == 1,
        })
    }

    /// Legacy binary writer, used by binary fixtures and the online config.
    pub fn encode(&self) -> [u8; CFG_SIZE] {
        let mut out = [0u8; CFG_SIZE];
        for (index, player) in self.players.iter().enumerate() {
            let start = index * PLAYER_RECORD_SIZE;
            player.encode(&mut out[start..start + PLAYER_RECORD_SIZE]);
        }
        let g = &mut out[GLOBAL_OFFSET..];
        g[0] = self.bonuses as u8;
        g[1] = self.constant_speed as u8;
        g[2] = self.start_position;
        g[3] = self.show_game_number as u8;
        g[4] = self.show_game_time as u8;
        g[5] = self.show_real_time as u8;
        g[6] = self.show_score as u8;
        g[7] = self.show_positions as u8;
        g[8] = self.game_count_index;
        g[9] = self.constant_speed_index;
        g[10] = self.from_speed_index;
        g[11] = self.to_speed_index;
        g[12] = self.sounds as u8;
        g[13] = self.background_effect as u8;
        g[14] = self.speech as u8;
        g[15] = self.music as u8;
        g[16] = self.stereo_swap as u8;
        g[17] = self.volume.min(100);
        g[18] = self.per_keyboard as u8;
        g[19] = 0x20
            | RULE_MARKER
            | self.infernal_follows_heading as u8
            | (self.rockets_ignore_teammates as u8) << 1
            | (self.symmetric_probe as u8) << 2;
        out
    }

    /// Read a settings file. The format is chosen by content, not extension:
    /// a legacy cfg is a 164/188-byte binary blob, anything else is TOML.
    pub fn load(path: &Path) -> Result<Self> {
        let bytes =
            crate::source::read(path).with_context(|| format!("reading {}", path.display()))?;
        Self::parse(&bytes).with_context(|| format!("loading {}", path.display()))
    }

    pub fn parse(bytes: &[u8]) -> Result<Self> {
        if is_legacy_cfg(bytes) {
            return Self::decode(bytes);
        }
        let text = std::str::from_utf8(bytes).context("settings file is not UTF-8 text")?;
        Self::from_toml(text)
    }

    pub fn load_or_default(path: &Path) -> Self {
        Self::load(path).unwrap_or_default()
    }

    /// Always writes TOML.
    pub fn save(&self, path: &Path) -> Result<()> {
        if let Some(parent) = path.parent() {
            fs::create_dir_all(parent).ok();
        }
        crate::source::write(path, self.to_toml().as_bytes())
            .with_context(|| format!("writing {}", path.display()))
    }

    pub fn active_count(&self) -> usize {
        self.players.iter().filter(|p| p.kind.is_active()).count()
    }

    pub fn active_team_count(&self) -> usize {
        let mut teams = [false; MAX_TEAMS + 1];
        for p in &self.players {
            if p.kind.is_active() && (1..=MAX_TEAMS as u8).contains(&p.team) {
                teams[p.team as usize] = true;
            }
        }
        teams.iter().filter(|&&present| present).count()
    }

    pub fn game_count(&self) -> u32 {
        GAME_COUNT_OPTIONS[self.game_count_index.min(5) as usize]
    }

    pub fn constant_speed(&self) -> u32 {
        SPEED_OPTIONS[self.constant_speed_index.min(9) as usize]
    }

    pub fn from_speed(&self) -> u32 {
        SPEED_OPTIONS[self.from_speed_index.min(9) as usize]
    }

    pub fn to_speed(&self) -> u32 {
        SPEED_OPTIONS[self.to_speed_index.min(9) as usize]
    }

    /// Cycle the master volume through 0, 10, ... 100 percent.
    pub fn cycle_volume(&mut self) {
        let base = (self.volume / 10) * 10;
        self.volume = if base >= 100 { 0 } else { base + 10 };
    }
}

/// A legacy cfg is exactly 164 or 188 bytes and is not plain text (it has NUL
/// or non-UTF-8 bytes); a TOML file of that size is still TOML.
fn is_legacy_cfg(bytes: &[u8]) -> bool {
    matches!(bytes.len(), LEGACY_CFG_SIZE | CFG_SIZE)
        && (bytes.contains(&0) || std::str::from_utf8(bytes).is_err())
}

/// Default writable config location for the port. This is deliberately in the
/// user's config directory, never next to the game assets or the original
/// distribution. `WURMIEMANIA_CFG` overrides it (TOML or a legacy cfg).
pub fn user_config_path() -> PathBuf {
    const NAME: &str = "wurmiemania.toml";
    if let Some(value) = std::env::var_os("WURMIEMANIA_CFG") {
        return PathBuf::from(value);
    }
    if let Some(xdg) = std::env::var_os("XDG_CONFIG_HOME") {
        return PathBuf::from(xdg).join("wurmiemania").join(NAME);
    }
    #[cfg(windows)]
    if let Some(appdata) = std::env::var_os("APPDATA") {
        return PathBuf::from(appdata).join("wurmiemania").join(NAME);
    }
    #[cfg(target_os = "macos")]
    if let Some(home) = std::env::var_os("HOME") {
        return PathBuf::from(home)
            .join("Library")
            .join("Application Support")
            .join("wurmiemania")
            .join(NAME);
    }
    if let Some(home) = std::env::var_os("HOME") {
        return PathBuf::from(home)
            .join(".config")
            .join("wurmiemania")
            .join(NAME);
    }
    PathBuf::from(NAME)
}

fn is_legacy_file(path: &Path) -> bool {
    crate::source::read(path)
        .map(|b| is_legacy_cfg(&b))
        .unwrap_or(false)
}

/// Where settings are saved for a requested config path (`--config`,
/// `WURMIEMANIA_CFG` or the default). It is the path itself unless that file is
/// a legacy binary cfg, which is never overwritten: then a sibling `.toml`.
pub fn save_target(requested: Option<&Path>) -> PathBuf {
    let base = requested
        .map(Path::to_path_buf)
        .unwrap_or_else(user_config_path);
    if !is_legacy_file(&base) {
        return base;
    }
    let toml = base.with_extension("toml");
    if toml == base {
        base.with_extension("new.toml")
    } else {
        toml
    }
}

/// Read the user's saved settings. Order: the TOML file at `explicit` (or the
/// default user path); a legacy binary cfg at that path or next to it as
/// `wurmiemania.cfg`/`<name>.cfg`, or the old `./wurmiemania.cfg` (imported,
/// never written back); finally the shipped default.
pub fn load_user_or_shipped_with(explicit: Option<&Path>) -> Settings {
    let requested = explicit
        .map(Path::to_path_buf)
        .unwrap_or_else(user_config_path);
    let target = save_target(Some(&requested));
    let mut candidates = vec![target.clone()];
    if requested != target {
        candidates.push(requested.clone());
    }
    candidates.push(target.with_extension("cfg"));
    if let Some(dir) = target.parent() {
        candidates.push(dir.join("wurmiemania.cfg"));
    }
    candidates.push(PathBuf::from("wurmiemania.cfg"));
    for path in candidates {
        if crate::source::is_file(&path) {
            if let Ok(settings) = Settings::load(&path) {
                return settings;
            }
        }
    }
    Settings::load(&crate::config::assets_root().join("wurmiemania.toml")).unwrap_or_default()
}

pub fn load_user_or_shipped() -> Settings {
    load_user_or_shipped_with(None)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn the_cpu_kind_cycles_last_and_old_test_codes_read_as_cpu_levels() {
        assert_eq!(PlayerKind::CpuIq0 as u8, 3);
        assert_eq!(PlayerKind::CpuIq10 as u8, 4);
        assert_eq!(PlayerKind::CpuIq10.cycle(), PlayerKind::Cpu);
        assert_eq!(PlayerKind::Cpu.cycle(), PlayerKind::Off);
        assert!(PlayerKind::from_u8(13).is_plan() && PlayerKind::Cpu.is_cpu());
        for (code, difficulty) in [(5u8, 5u8), (6, 2), (7, 3), (8, 4), (9, 1), (12, 4)] {
            let mut record = [0u8; PLAYER_RECORD_SIZE];
            record[0] = code;
            let p = PlayerSetup::decode(&record);
            assert_eq!(p.kind, PlayerKind::Cpu, "code {code}");
            assert_eq!(p.cpu_style().difficulty, difficulty, "code {code}");
        }
    }

    fn temp_dir(tag: &str) -> PathBuf {
        let dir = std::env::temp_dir().join(format!("wm_settings_{tag}_{}", std::process::id()));
        let _ = fs::remove_dir_all(&dir);
        fs::create_dir_all(&dir).unwrap();
        dir
    }

    #[test]
    fn shipped_toml_equals_default() {
        let path = crate::config::assets_root().join("wurmiemania.toml");
        let shipped = Settings::load(&path).unwrap();
        assert_eq!(shipped, Settings::default());
        assert_eq!(shipped.players[0].kind, PlayerKind::Human);
        assert_eq!(shipped.players[1].key_left, 90); // Z
        assert_eq!(shipped.players[2].job, 6);
        assert_eq!(shipped.game_count(), 50);
        assert_eq!(shipped.constant_speed(), 50);
        assert_eq!(shipped.from_speed(), 70);
        assert_eq!(shipped.to_speed(), 50);
    }

    #[test]
    fn legacy_imports_match_the_toml_result() {
        let mut want = Settings::default();
        want.volume = 55;
        want.per_keyboard = true;
        want.players[0].set_keyboard_id(0x1234_5678);
        want.players[3].set_input_is_gamepad(true);
        let full = want.encode();
        assert_eq!(Settings::decode(&full).unwrap(), want);
        assert_eq!(Settings::parse(&full).unwrap(), want);
        assert_eq!(Settings::from_toml(&want.to_toml()).unwrap(), want);

        // The original 12-player 164-byte layout: records then 20 globals.
        let mut legacy = Vec::new();
        legacy.extend_from_slice(&full[..12 * PLAYER_RECORD_SIZE]);
        legacy.extend_from_slice(&full[GLOBAL_OFFSET..]);
        assert_eq!(legacy.len(), LEGACY_CFG_SIZE);
        let imported = Settings::parse(&legacy).unwrap();
        let mut expect = want;
        expect.players[12] = Settings::default().players[12];
        expect.players[13] = Settings::default().players[13];
        assert_eq!(imported, expect);
        assert_eq!(Settings::from_toml(&imported.to_toml()).unwrap(), imported);
    }

    #[test]
    fn original_shipped_cfg_imports_as_default() {
        let path =
            PathBuf::from(env!("CARGO_MANIFEST_DIR")).join("../original/game-1.6/wurmiemania.cfg");
        let Ok(bytes) = fs::read(&path) else {
            return; // the archive is not part of the public tree
        };
        // The 164-byte file has no records for slots 12 and 13: they come from
        // the current defaults.
        let mut want = Settings::original_default();
        want.players[12] = Settings::default().players[12];
        want.players[13] = Settings::default().players[13];
        assert_eq!(Settings::parse(&bytes).unwrap(), want);
    }

    #[test]
    fn toml_of_legacy_size_is_still_toml() {
        let text = format!("[sound]\nvolume = 12\n{}", "#".repeat(LEGACY_CFG_SIZE));
        let text = &text[..LEGACY_CFG_SIZE - 1];
        let mut bytes = text.as_bytes().to_vec();
        bytes.push(b'\n');
        assert_eq!(bytes.len(), LEGACY_CFG_SIZE);
        assert_eq!(Settings::parse(&bytes).unwrap().volume, 12);
    }

    #[test]
    fn legacy_file_is_imported_and_never_overwritten() {
        let dir = temp_dir("migrate");
        let mut old = Settings::default();
        old.volume = 70;
        let cfg = dir.join("wurmiemania.cfg");
        fs::write(&cfg, old.encode()).unwrap();
        let toml = dir.join("wurmiemania.toml");

        let loaded = load_user_or_shipped_with(Some(&toml));
        assert_eq!(loaded.volume, 70);
        loaded.save(&save_target(Some(&toml))).unwrap();
        assert!(Settings::from_toml(&fs::read_to_string(&toml).unwrap()).is_ok());
        assert_eq!(
            fs::read(&cfg).unwrap(),
            old.encode(),
            "legacy file untouched"
        );
        // Once the TOML exists it wins.
        fs::write(&toml, "[sound]\nvolume = 9\n").unwrap();
        assert_eq!(load_user_or_shipped_with(Some(&toml)).volume, 9);

        // Pointing --config at the binary file saves next to it as TOML.
        let target = save_target(Some(&cfg));
        assert_eq!(target, toml);
        let _ = fs::remove_dir_all(&dir);
    }

    #[test]
    fn active_and_team_counts() {
        let settings = Settings::default();
        assert_eq!(settings.active_count(), 2);
        assert_eq!(settings.active_team_count(), 2);
    }

    #[test]
    fn per_keyboard_flag_and_device_ids_round_trip() {
        let mut settings = Settings::default();
        assert!(!settings.per_keyboard, "shipped padding must not enable it");
        settings.per_keyboard = true;
        settings.players[0].set_keyboard_id(0xdead_beef);
        settings.players[1].set_keyboard_id(0x0000_1234);
        settings.players[0].set_input_is_gamepad(true);

        let encoded = settings.encode();
        assert_eq!(encoded[GLOBAL_OFFSET + 18], 1);
        assert_eq!(&encoded[2..6], &0xdead_beef_u32.to_le_bytes());
        let decoded = Settings::decode(&encoded).unwrap();
        assert_eq!(decoded, settings);
        assert_eq!(decoded.players[0].keyboard_id(), 0xdead_beef);
        assert!(decoded.players[0].input_is_gamepad());
        assert!(!decoded.players[1].input_is_gamepad());
        assert_eq!(Settings::from_toml(&settings.to_toml()).unwrap(), settings);
    }

    #[test]
    fn volume_cycles() {
        let mut settings = Settings::default();
        assert_eq!(settings.volume, 50);
        settings.cycle_volume();
        assert_eq!(settings.volume, 60);
        settings.cycle_volume();
        assert_eq!(settings.volume, 70);
        assert_eq!(Settings::decode(&settings.encode()).unwrap().volume, 70);
    }

    #[test]
    fn cpu_style_lives_in_the_key_bytes_and_falls_back_to_defaults() {
        let mut p = PlayerSetup::new(PlayerKind::Cpu, 1, 65, 68, 32, 1);
        // Leftover key codes are not a style: balanced, expert.
        assert_eq!(p.cpu_style(), CpuStyle::new(Personality::Balanced, 5));
        p.set_cpu_style(CpuStyle::new(Personality::Defender, 5));
        assert_eq!((p.key_left, p.key_right), (2, 5));
        assert_eq!(p.cpu_style().personality, Personality::Defender);
        assert_eq!(p.cpu_style().difficulty_label(), "expert");
        assert_eq!(Personality::Defender.next(), Personality::Balanced);
        assert_eq!(CpuStyle::new(Personality::Attacker, 5).next_difficulty(), 1);
        assert_eq!(CpuStyle::difficulty_from_name("Hard"), Some(4));
        assert_eq!(CpuStyle::difficulty_from_name("2"), Some(2));
        assert_eq!(CpuStyle::difficulty_from_name("9"), None);
        assert_eq!(
            Personality::from_name("ATTACKER"),
            Some(Personality::Attacker)
        );
    }

    #[test]
    fn simulation_rules_travel_in_the_binary_form() {
        let mut s = Settings::default();
        s.infernal_follows_heading = false;
        s.symmetric_probe = false;
        let back = Settings::decode(&s.encode()).unwrap();
        assert!(!back.infernal_follows_heading);
        assert!(back.rockets_ignore_teammates);
        assert!(!back.symmetric_probe);
        // An old file has plain padding there: the port defaults.
        let mut old = Settings::default().encode();
        old[GLOBAL_OFFSET + 19] = 0x20;
        let old = Settings::decode(&old).unwrap();
        assert!(old.infernal_follows_heading && old.rockets_ignore_teammates && old.symmetric_probe);
    }
}
