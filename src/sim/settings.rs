//! Original 164-byte `wurmiemania.cfg` settings format.
//!
//! The format has no header or checksum: 12 player records of 12 bytes each,
//! followed by global settings. Every field is raw and the original game saves
//! the whole 164-byte image after each setup change.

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
}

impl PlayerKind {
    pub fn from_u8(value: u8) -> Self {
        match value {
            0 => Self::Empty,
            1 => Self::Off,
            2 => Self::Human,
            3 => Self::CpuIq0,
            4 => Self::CpuIq10,
            _ => Self::Off,
        }
    }

    pub fn label(self) -> &'static str {
        match self {
            Self::Empty | Self::Off => "off",
            Self::Human => "human",
            Self::CpuIq0 => "cpuiq0",
            Self::CpuIq10 => "cpuiq10",
        }
    }

    pub fn is_active(self) -> bool {
        !matches!(self, Self::Empty | Self::Off)
    }

    pub fn is_cpu(self) -> bool {
        matches!(self, Self::CpuIq0 | Self::CpuIq10)
    }

    /// Cycle order used by the original player-type modal.
    pub fn cycle(self) -> Self {
        match self {
            Self::Off => Self::Human,
            Self::Human => Self::CpuIq0,
            Self::CpuIq0 => Self::CpuIq10,
            Self::CpuIq10 => Self::Off,
            Self::Empty => Self::Off,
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
        Job::Reverser,
        Job::Warper,
        Job::Traveller,
        Job::Teleporter,
        Job::Speeder,
        Job::Stopper,
        Job::Pauser,
        Job::VirusInfester,
        Job::VirusController,
        Job::Multiplier,
        Job::Reproducer,
        Job::Thicker,
        Job::Erector,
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
        }
    }

    pub fn job(&self) -> Job {
        Job::from_code(self.job)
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
        Self {
            kind: PlayerKind::from_u8(record[0]),
            job: record[1],
            reserved: [record[2], record[3], record[4], record[5], record[6], record[7]],
            key_left: record[8],
            key_right: record[9],
            key_fire: record[10],
            team: record[11],
        }
    }

    fn encode(self, out: &mut [u8]) {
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
    /// Master output level, 0..=100. This reuses the original cfg's first
    /// padding byte (`g[17]`, shipped value `0x20` = 32%), so the 164-byte
    /// format is unchanged. 0 means silent.
    pub volume: u8,
    /// Per-physical-keyboard input (Linux evdev). Stored in padding byte
    /// `g[18]`; a value other than `1` keeps the legacy merged input.
    pub per_keyboard: bool,
    /// Remaining original padding byte (`g[19]`).
    pub padding_tail: u8,
}

impl Default for Settings {
    /// The exact shipped `wurmiemania.cfg`.
    fn default() -> Self {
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
            volume: 0x20,
            per_keyboard: false,
            padding_tail: 0x20,
        }
    }
}

impl Settings {
    pub fn decode(bytes: &[u8]) -> Result<Self> {
        // Accept both the original 164-byte 12-player file and the port's
        // 188-byte 14-player extension. The global block always follows the
        // player records in the file.
        let (player_count, global_offset) = match bytes.len() {
            LEGACY_CFG_SIZE => (12, 12 * PLAYER_RECORD_SIZE),
            CFG_SIZE => (MAX_PLAYERS, GLOBAL_OFFSET),
            other => bail!(
                "wurmiemania.cfg must be {LEGACY_CFG_SIZE} or {CFG_SIZE} bytes, got {other}"
            ),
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
            volume: g[17].min(100),
            // The shipped file has arbitrary padding (0x20) here. Only the
            // explicit value 1 enables the port-only per-keyboard mode.
            per_keyboard: g[18] == 1,
            padding_tail: g[19],
        })
    }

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
        g[19] = self.padding_tail;
        out
    }

    pub fn load(path: &Path) -> Result<Self> {
        let bytes = fs::read(path).with_context(|| format!("reading {}", path.display()))?;
        Self::decode(&bytes)
    }

    pub fn load_or_default(path: &Path) -> Self {
        Self::load(path).unwrap_or_default()
    }

    pub fn save(&self, path: &Path) -> Result<()> {
        if let Some(parent) = path.parent() {
            fs::create_dir_all(parent).ok();
        }
        fs::write(path, self.encode()).with_context(|| format!("writing {}", path.display()))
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

/// Default writable config location for the port. This is deliberately in the
/// user's config directory, never next to the game assets or the original
/// distribution, so running the port cannot overwrite a shipped/reference
/// `wurmiemania.cfg`.
pub fn user_config_path() -> PathBuf {
    if let Some(value) = std::env::var_os("WURMIEMANIA_CFG") {
        return PathBuf::from(value);
    }
    if let Some(xdg) = std::env::var_os("XDG_CONFIG_HOME") {
        return PathBuf::from(xdg)
            .join("wurmiemania")
            .join("wurmiemania.cfg");
    }
    #[cfg(windows)]
    if let Some(appdata) = std::env::var_os("APPDATA") {
        return PathBuf::from(appdata)
            .join("wurmiemania")
            .join("wurmiemania.cfg");
    }
    #[cfg(target_os = "macos")]
    if let Some(home) = std::env::var_os("HOME") {
        return PathBuf::from(home)
            .join("Library")
            .join("Application Support")
            .join("wurmiemania")
            .join("wurmiemania.cfg");
    }
    if let Some(home) = std::env::var_os("HOME") {
        return PathBuf::from(home)
            .join(".config")
            .join("wurmiemania")
            .join("wurmiemania.cfg");
    }
    PathBuf::from("wurmiemania.cfg")
}

/// Read the user's saved config. If no user config exists yet, a legacy
/// `./wurmiemania.cfg` is read for compatibility, but it is never written back
/// to. Otherwise the shipped default is used.
pub fn load_user_or_shipped_with(explicit: Option<&Path>) -> Settings {
    let user = explicit
        .map(Path::to_path_buf)
        .unwrap_or_else(user_config_path);
    if user.is_file() {
        if let Ok(settings) = Settings::load(&user) {
            return settings;
        }
    }
    let legacy = PathBuf::from("wurmiemania.cfg");
    if legacy.is_file() && legacy != user {
        if let Ok(settings) = Settings::load(&legacy) {
            return settings;
        }
    }
    Settings::load(&crate::config::original_root().join("wurmiemania.cfg"))
        .unwrap_or_default()
}

pub fn load_user_or_shipped() -> Settings {
    load_user_or_shipped_with(None)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn shipped_cfg_round_trips() {
        let path = crate::config::original_root().join("wurmiemania.cfg");
        if !path.is_file() {
            eprintln!("shipped cfg missing at {}; skipping", path.display());
            return;
        }
        let settings = Settings::load(&path).unwrap();
        assert_eq!(settings.players[0].kind, PlayerKind::Human);
        assert_eq!(settings.players[0].team, 1);
        assert_eq!(settings.players[1].key_left, 65);
        assert_eq!(settings.players[1].key_right, 68);
        assert_eq!(settings.players[1].key_fire, 83);
        assert_eq!(settings.players[2].job, 0xff);
        assert!(settings.background_effect);
        assert!(settings.music);
        assert!(!settings.stereo_swap);
        assert_eq!(settings.game_count(), 50);
        assert_eq!(settings.constant_speed(), 50);
        assert_eq!(settings.from_speed(), 70);
        assert_eq!(settings.to_speed(), 50);
        // The shipped file is the legacy 164-byte 12-player format; loading
        // it and re-encoding as the 14-player format must preserve every
        // shared field.
        assert_eq!(Settings::decode(&settings.encode()).unwrap(), settings);
    }

    #[test]
    fn default_matches_the_shipped_cfg() {
        let path = crate::config::original_root().join("wurmiemania.cfg");
        let Ok(shipped) = fs::read(&path) else {
            return;
        };
        let encoded = Settings::default().encode();
        let records = 12 * PLAYER_RECORD_SIZE;
        assert_eq!(encoded[..records], shipped[..records]);
        // Globals up to the port's per-keyboard flag; the shipped padding is 0x20.
        assert_eq!(encoded[GLOBAL_OFFSET..GLOBAL_OFFSET + 18], shipped[records..records + 18]);
    }

    #[test]
    fn active_and_team_counts() {
        let settings = Settings::default();
        assert_eq!(settings.active_count(), 2);
        assert_eq!(settings.active_team_count(), 1);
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
        assert_eq!(
            &encoded[2..6],
            &0xdead_beef_u32.to_le_bytes(),
            "device id lives in the player record's reserved bytes"
        );
        let decoded = Settings::decode(&encoded).unwrap();
        assert_eq!(decoded, settings);
        assert_eq!(decoded.players[0].keyboard_id(), 0xdead_beef);
        assert_eq!(decoded.players[1].keyboard_id(), 0x0000_1234);
        assert!(decoded.players[0].input_is_gamepad());
        assert!(!decoded.players[1].input_is_gamepad());
    }

    #[test]
    fn volume_is_stored_in_the_first_padding_byte_and_cycles() {
        let mut settings = Settings::default();
        // The shipped cfg has 0x20 in g[17]; it decodes as 32 % without
        // changing the 164-byte on-disk format.
        assert_eq!(settings.volume, 0x20);
        settings.cycle_volume();
        assert_eq!(settings.volume, 40);
        settings.cycle_volume();
        assert_eq!(settings.volume, 50);

        let encoded = settings.encode();
        assert_eq!(encoded[GLOBAL_OFFSET + 17], 50);
        let decoded = Settings::decode(&encoded).unwrap();
        assert_eq!(decoded.volume, 50);
    }
}
