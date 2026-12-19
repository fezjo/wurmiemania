//! Human-readable `wurmiemania.toml` settings format.
//!
//! The file is hand-editable. Loading is tolerant: unknown fields are ignored,
//! missing fields keep their default, out-of-range values are clamped, and a
//! file that is not valid TOML (or has a field of the wrong type) is an error.
//! Saving writes every field with explanatory comments.

use std::fmt::Write as _;

use anyhow::{Context, Result};
use serde::Deserialize;

use super::settings::{
    CpuStyle, Job, Personality, PlayerKind, PlayerSetup, Settings, GAME_COUNT_OPTIONS, MAX_PLAYERS,
    MAX_TEAMS, SPEED_OPTIONS,
};

/// Names of the `show` list entries, in on-screen order.
const SHOW_NAMES: [&str; 5] = [
    "game_number",
    "game_time",
    "real_time",
    "score",
    "positions",
];

/// Key names for Windows VK codes (the codes the engine stores). Letters and
/// digits are handled separately.
const KEY_NAMES: &[(u8, &str)] = &[
    (37, "Left"),
    (38, "Up"),
    (39, "Right"),
    (40, "Down"),
    (32, "Space"),
    (13, "Enter"),
    (27, "Esc"),
    (9, "Tab"),
    (8, "Backspace"),
    (45, "Insert"),
    (46, "Delete"),
    (36, "Home"),
    (35, "End"),
    (33, "PageUp"),
    (34, "PageDown"),
    (16, "Shift"),
    (17, "Ctrl"),
    (18, "Alt"),
    (20, "CapsLock"),
    (19, "Pause"),
    (44, "PrintScreen"),
    (144, "NumLock"),
    (145, "ScrollLock"),
    (106, "NumMul"),
    (107, "NumAdd"),
    (109, "NumSub"),
    (110, "NumDot"),
    (111, "NumDiv"),
    (188, "Comma"),
    (190, "Period"),
    (191, "Slash"),
    (186, "Semicolon"),
    (187, "Equal"),
    (189, "Minus"),
    (219, "LeftBracket"),
    (221, "RightBracket"),
    (220, "Backslash"),
    (222, "Quote"),
    (192, "Backtick"),
];

const KIND_NAMES: [(PlayerKind, &str); 5] = [
    (PlayerKind::Off, "off"),
    (PlayerKind::Human, "human"),
    (PlayerKind::CpuIq0, "cpu_iq0"),
    (PlayerKind::CpuIq10, "cpu_iq10"),
    (PlayerKind::Cpu, "cpu"),
];

/// Name of a keyboard VK code, or `None` when it has no readable name.
pub fn vk_name(vk: u8) -> Option<String> {
    match vk {
        48..=57 | 65..=90 => Some((vk as char).to_string()),
        96..=105 => Some(format!("Num{}", vk - 96)),
        112..=123 => Some(format!("F{}", vk - 111)),
        _ => KEY_NAMES
            .iter()
            .find(|(code, _)| *code == vk)
            .map(|(_, n)| n.to_string()),
    }
}

/// VK code of a key name (case-insensitive), or `None` if unknown.
pub fn vk_from_name(name: &str) -> Option<u8> {
    let lower = name.trim().to_ascii_lowercase();
    let bytes = lower.as_bytes();
    if bytes.len() == 1 && (bytes[0].is_ascii_lowercase() || bytes[0].is_ascii_digit()) {
        return Some(bytes[0].to_ascii_uppercase());
    }
    if let Some(n) = lower.strip_prefix("num").and_then(|r| r.parse::<u8>().ok()) {
        if n <= 9 && lower.len() == 4 {
            return Some(96 + n);
        }
    }
    if let Some(n) = lower.strip_prefix('f').and_then(|r| r.parse::<u8>().ok()) {
        if (1..=12).contains(&n) {
            return Some(111 + n);
        }
    }
    KEY_NAMES
        .iter()
        .find(|(_, n)| n.eq_ignore_ascii_case(&lower))
        .map(|(code, _)| *code)
}

fn job_name(code: u8) -> &'static str {
    Job::from_code(code).label()
}

fn job_from_name(name: &str) -> Option<u8> {
    let lower = name.trim().to_ascii_lowercase();
    (0..=20u8)
        .chain([0xff])
        .find(|&code| Job::from_code(code).label() == lower)
}

fn kind_name(kind: PlayerKind) -> &'static str {
    KIND_NAMES
        .iter()
        .find(|(k, _)| *k == kind)
        .map(|(_, n)| *n)
        .unwrap_or("off")
}

/// Difficulty of an earlier version's test opponent (`cpu_easy` ...).
fn legacy_name_difficulty(compact: &str) -> Option<u8> {
    match compact {
        "cpucadet" => Some(1),
        "cpueasy" | "cpupilot" => Some(2),
        "cpumedium" | "cpuace" => Some(3),
        "cpuhard" | "cpumaster" => Some(4),
        "cpuexpert" | "cpusmart" => Some(5),
        _ => None,
    }
}

fn kind_from_name(name: &str) -> Option<PlayerKind> {
    let lower = name.trim().to_ascii_lowercase();
    let lower = lower.replace('_', "");
    match lower.as_str() {
        "off" | "empty" => Some(PlayerKind::Off),
        "human" => Some(PlayerKind::Human),
        "cpuiq0" => Some(PlayerKind::CpuIq0),
        "cpuiq10" => Some(PlayerKind::CpuIq10),
        // Test opponents of earlier versions: the `cpu` kind at that level.
        _ if legacy_name_difficulty(&lower).is_some() => Some(PlayerKind::Cpu),
        "cpu" => Some(PlayerKind::Cpu),
        _ => None,
    }
}

/// Index of the option closest to `value`.
fn nearest_index(options: &[u32], value: i64) -> u8 {
    options
        .iter()
        .enumerate()
        .min_by_key(|(_, &o)| (o as i64 - value).abs())
        .map(|(i, _)| i as u8)
        .unwrap_or(0)
}

#[derive(Deserialize, Default)]
#[serde(default)]
struct Doc {
    game: GameDoc,
    sound: SoundDoc,
    input: InputDoc,
    player: Vec<PlayerDoc>,
}

#[derive(Deserialize, Default)]
#[serde(default)]
struct GameDoc {
    bonuses: Option<bool>,
    constant_speed: Option<bool>,
    start_position: Option<i64>,
    games: Option<i64>,
    speed: Option<i64>,
    speed_from: Option<i64>,
    speed_to: Option<i64>,
    show: Option<Vec<String>>,
    infernal_follows_heading: Option<bool>,
    rockets_ignore_teammates: Option<bool>,
    symmetric_probe: Option<bool>,
    bot_speedup: Option<i64>,
}

#[derive(Deserialize, Default)]
#[serde(default)]
struct SoundDoc {
    sounds: Option<bool>,
    speech: Option<bool>,
    music: Option<bool>,
    background_effect: Option<bool>,
    stereo_swap: Option<bool>,
    volume: Option<i64>,
}

#[derive(Deserialize, Default)]
#[serde(default)]
struct InputDoc {
    per_keyboard: Option<bool>,
}

/// A key: a readable name or a raw number.
#[derive(Deserialize, Clone)]
#[serde(untagged)]
enum KeyDoc {
    Num(i64),
    Name(String),
}

impl KeyDoc {
    fn resolve(&self, gamepad: bool) -> Option<u8> {
        match self {
            KeyDoc::Num(n) => Some((*n).clamp(0, 255) as u8),
            KeyDoc::Name(s) if !gamepad => vk_from_name(s),
            KeyDoc::Name(s) => s.trim().parse::<u8>().ok(),
        }
    }
}

#[derive(Deserialize, Default)]
#[serde(default)]
struct PlayerDoc {
    kind: Option<String>,
    job: Option<String>,
    team: Option<i64>,
    input: Option<String>,
    left: Option<KeyDoc>,
    right: Option<KeyDoc>,
    fire: Option<KeyDoc>,
    /// `kind = "cpu"` only: balanced | attacker | defender.
    personality: Option<String>,
    /// `kind = "cpu"` only: 1..5 or novice | easy | normal | hard | expert.
    difficulty: Option<KeyDoc>,
    keyboard_id: Option<i64>,
    device_tag: Option<i64>,
}

impl PlayerDoc {
    fn apply(&self, p: &mut PlayerSetup) {
        if let Some(kind) = self.kind.as_deref().and_then(kind_from_name) {
            p.kind = kind;
            let compact = self
                .kind
                .as_deref()
                .map(|k| k.trim().to_ascii_lowercase().replace('_', ""));
            if let Some(d) = compact.as_deref().and_then(legacy_name_difficulty) {
                p.set_cpu_style(CpuStyle::new(Personality::Balanced, d));
            }
        }
        if let Some(job) = self.job.as_deref().and_then(job_from_name) {
            p.job = job;
        }
        if let Some(team) = self.team {
            p.team = team.clamp(1, MAX_TEAMS as i64) as u8;
        }
        let gamepad = match self.input.as_deref().map(|s| s.trim().to_ascii_lowercase()) {
            Some(s) if s == "gamepad" => true,
            Some(s) if s == "keyboard" => false,
            _ => p.input_is_gamepad(),
        };
        p.set_input_is_gamepad(gamepad);
        if let Some(k) = self.left.as_ref().and_then(|k| k.resolve(gamepad)) {
            p.key_left = k;
        }
        if let Some(k) = self.right.as_ref().and_then(|k| k.resolve(gamepad)) {
            p.key_right = k;
        }
        if let Some(k) = self.fire.as_ref().and_then(|k| k.resolve(gamepad)) {
            p.key_fire = k;
        }
        if p.kind == PlayerKind::Cpu {
            // The two cells that hold a human's left and right key.
            let mut style = p.cpu_style();
            if let Some(name) = self.personality.as_deref() {
                style.personality = Personality::from_name(name).unwrap_or(style.personality);
            }
            match &self.difficulty {
                Some(KeyDoc::Num(n)) => style.difficulty = (*n).clamp(1, 5) as u8,
                Some(KeyDoc::Name(name)) => {
                    style.difficulty =
                        CpuStyle::difficulty_from_name(name).unwrap_or(style.difficulty);
                }
                None => {}
            }
            p.set_cpu_style(CpuStyle::new(style.personality, style.difficulty));
        }
        if let Some(id) = self.keyboard_id {
            p.set_keyboard_id(id.clamp(0, u32::MAX as i64) as u32);
        }
        if let Some(tag) = self.device_tag {
            p.set_device_name_tag(tag.clamp(0, 255) as u8);
        }
    }
}

impl Settings {
    /// Parse the TOML format on top of the shipped defaults.
    pub fn from_toml(text: &str) -> Result<Self> {
        let doc: Doc = toml::from_str(text).context("parsing settings TOML")?;
        let mut s = Settings::default();
        let g = &doc.game;
        if let Some(v) = g.bonuses {
            s.bonuses = v;
        }
        if let Some(v) = g.constant_speed {
            s.constant_speed = v;
        }
        if let Some(v) = g.infernal_follows_heading {
            s.infernal_follows_heading = v;
        }
        if let Some(v) = g.rockets_ignore_teammates {
            s.rockets_ignore_teammates = v;
        }
        if let Some(v) = g.symmetric_probe {
            s.symmetric_probe = v;
        }
        if let Some(v) = g.bot_speedup {
            s.bot_speedup = v.clamp(1, Settings::MAX_BOT_SPEEDUP as i64) as u8;
        }
        if let Some(v) = g.start_position {
            s.start_position = v.clamp(0, 5) as u8;
        }
        if let Some(v) = g.games {
            s.game_count_index = nearest_index(&GAME_COUNT_OPTIONS, v);
        }
        if let Some(v) = g.speed {
            s.constant_speed_index = nearest_index(&SPEED_OPTIONS, v);
        }
        if let Some(v) = g.speed_from {
            s.from_speed_index = nearest_index(&SPEED_OPTIONS, v);
        }
        if let Some(v) = g.speed_to {
            s.to_speed_index = nearest_index(&SPEED_OPTIONS, v);
        }
        if let Some(show) = &g.show {
            let has = |name: &str| show.iter().any(|s| s.eq_ignore_ascii_case(name));
            s.show_game_number = has(SHOW_NAMES[0]);
            s.show_game_time = has(SHOW_NAMES[1]);
            s.show_real_time = has(SHOW_NAMES[2]);
            s.show_score = has(SHOW_NAMES[3]);
            s.show_positions = has(SHOW_NAMES[4]);
        }
        let a = &doc.sound;
        if let Some(v) = a.sounds {
            s.sounds = v;
        }
        if let Some(v) = a.speech {
            s.speech = v;
        }
        if let Some(v) = a.music {
            s.music = v;
        }
        if let Some(v) = a.background_effect {
            s.background_effect = v;
        }
        if let Some(v) = a.stereo_swap {
            s.stereo_swap = v;
        }
        if let Some(v) = a.volume {
            s.volume = v.clamp(0, 100) as u8;
        }
        if let Some(v) = doc.input.per_keyboard {
            s.per_keyboard = v;
        }
        for (slot, pd) in doc.player.iter().take(MAX_PLAYERS).enumerate() {
            pd.apply(&mut s.players[slot]);
        }
        Ok(s)
    }

    /// Render the settings as a commented, hand-editable TOML file.
    pub fn to_toml(&self) -> String {
        let mut o = String::new();
        let b = |v: bool| if v { "true" } else { "false" };
        o.push_str("# WurmieMania settings. Safe to edit by hand; missing or invalid\n");
        o.push_str("# values fall back to the defaults.\n\n[game]\n");
        let _ = writeln!(o, "bonuses = {}", b(self.bonuses));
        let _ = writeln!(o, "constant_speed = {}", b(self.constant_speed));
        let _ = writeln!(
            o,
            "start_position = {}   # 0..5",
            self.start_position.min(5)
        );
        let _ = writeln!(
            o,
            "games = {}   # one of 3, 10, 21, 50, 100, 1000",
            self.game_count()
        );
        let _ = writeln!(
            o,
            "speed = {}   # constant speed: 30 40 50 60 70 80 90 100 120 150",
            self.constant_speed()
        );
        let _ = writeln!(
            o,
            "speed_from = {}   # varying speed, first value",
            self.from_speed()
        );
        let _ = writeln!(
            o,
            "speed_to = {}   # varying speed, last value",
            self.to_speed()
        );
        let shown = [
            self.show_game_number,
            self.show_game_time,
            self.show_real_time,
            self.show_score,
            self.show_positions,
        ];
        let list: Vec<String> = SHOW_NAMES
            .iter()
            .zip(shown)
            .filter(|(_, on)| *on)
            .map(|(n, _)| format!("\"{n}\""))
            .collect();
        let _ = writeln!(
            o,
            "show = [{}]   # info shown on the playfield",
            list.join(", ")
        );
        let _ = writeln!(
            o,
            "infernal_follows_heading = {}   # true: the orbiting flames also turn with the worm; false: original (they keep their own angle)",
            b(self.infernal_follows_heading)
        );
        let _ = writeln!(
            o,
            "rockets_ignore_teammates = {}   # true: in team games rockets skip teammates; false: original (they hit them)",
            b(self.rockets_ignore_teammates)
        );
        let _ = writeln!(
            o,
            "symmetric_probe = {}   # true: the death look-ahead is centred on the 2x2 head; false: original (it sees 1 px less towards east and south)",
            b(self.symmetric_probe)
        );
        let _ = writeln!(
            o,
            "bot_speedup = {}   # once only computer players are left alive the round runs this many times faster (1 = off, at most {})",
            self.bot_speedup,
            Settings::MAX_BOT_SPEEDUP
        );
        o.push_str("\n[sound]\n");
        let _ = writeln!(o, "sounds = {}", b(self.sounds));
        let _ = writeln!(o, "speech = {}", b(self.speech));
        let _ = writeln!(o, "music = {}", b(self.music));
        let _ = writeln!(o, "background_effect = {}", b(self.background_effect));
        let _ = writeln!(o, "stereo_swap = {}", b(self.stereo_swap));
        let _ = writeln!(o, "volume = {}   # 0..100", self.volume.min(100));
        o.push_str("\n[input]\n");
        let _ = writeln!(
            o,
            "per_keyboard = {}   # one player set per physical keyboard",
            b(self.per_keyboard)
        );
        o.push_str(
            "\n# One [[player]] entry per slot, in slot order.\n\
             # kind: off | human | cpu_iq0 | cpu_iq10 | cpu\n\
             # kind cpu: personality = balanced | attacker | defender,\n\
             #           difficulty = novice | easy | normal | hard | expert (or 1..5)\n\
             # job: a job name or \"random\"; input: keyboard | gamepad\n\
             # Keys are names (A-Z, 0-9, Left, Space, F1, Num0, ...) or raw VK numbers;\n\
             # gamepad controls are numbers.\n",
        );
        for p in &self.players {
            let gamepad = p.input_is_gamepad();
            o.push_str("\n[[player]]\n");
            let _ = writeln!(o, "kind = \"{}\"", kind_name(p.kind));
            let _ = writeln!(o, "job = \"{}\"", job_name(p.job));
            let _ = writeln!(o, "team = {}", p.team);
            let _ = writeln!(
                o,
                "input = \"{}\"",
                if gamepad { "gamepad" } else { "keyboard" }
            );
            if p.kind == PlayerKind::Cpu {
                let style = p.cpu_style();
                let _ = writeln!(o, "personality = \"{}\"", style.personality.label());
                let _ = writeln!(o, "difficulty = \"{}\"", style.difficulty_label());
            }
            for (field, code) in [
                ("left", p.key_left),
                ("right", p.key_right),
                ("fire", p.key_fire),
            ] {
                if p.kind == PlayerKind::Cpu && field != "fire" {
                    continue; // these two cells hold the style
                }
                match (gamepad, vk_name(code)) {
                    (false, Some(name)) => {
                        let _ = writeln!(o, "{field} = \"{name}\"");
                    }
                    _ => {
                        let _ = writeln!(o, "{field} = {code}");
                    }
                }
            }
            if p.keyboard_id() != 0 {
                let _ = writeln!(o, "keyboard_id = {}", p.keyboard_id());
            }
            if p.device_name_tag() != 0 {
                let _ = writeln!(o, "device_tag = {}", p.device_name_tag());
            }
        }
        o
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn custom() -> Settings {
        let mut s = Settings::default();
        s.bonuses = false;
        s.constant_speed = false;
        s.start_position = 1;
        s.show_score = false;
        s.show_real_time = false;
        s.game_count_index = 5;
        s.constant_speed_index = 9;
        s.from_speed_index = 0;
        s.to_speed_index = 7;
        s.sounds = false;
        s.stereo_swap = true;
        s.volume = 77;
        s.per_keyboard = true;
        s.players[0].kind = PlayerKind::CpuIq10;
        s.players[3].kind = PlayerKind::CpuIq0;
        s.players[4].kind = PlayerKind::Human;
        s.players[0].job = 0xff;
        s.players[0].team = 9;
        s.players[0].set_keyboard_id(0xdead_beef);
        s.players[0].set_device_name_tag(7);
        s.players[1].set_input_is_gamepad(true);
        s.players[1].key_left = 3;
        s.players[1].key_fire = 250;
        s.players[2].key_left = 123; // F12
        s.players[2].key_right = 250; // no name -> number
        s.players[2].job = 20;
        s
    }

    #[test]
    fn toml_round_trips_non_default_settings() {
        let s = custom();
        let text = s.to_toml();
        assert_eq!(Settings::from_toml(&text).unwrap(), s, "{text}");
    }

    #[test]
    fn default_round_trips() {
        let s = Settings::default();
        assert_eq!(Settings::from_toml(&s.to_toml()).unwrap(), s);
    }

    #[test]
    fn test_opponents_of_earlier_versions_load_as_cpu_levels() {
        for (name, difficulty) in [
            ("cpu_cadet", 1),
            ("cpu_easy", 2),
            ("cpu_pilot", 2),
            ("cpu_medium", 3),
            ("cpu_ace", 3),
            ("cpu_hard", 4),
            ("cpu_master", 4),
            ("cpu_expert", 5),
            ("Cpu_Smart", 5),
        ] {
            let s = Settings::from_toml(&format!("[[player]]\nkind = \"{name}\"\n")).unwrap();
            assert_eq!(s.players[0].kind, PlayerKind::Cpu, "{name}");
            assert_eq!(s.players[0].cpu_style().difficulty, difficulty, "{name}");
        }
        // An explicit difficulty wins over the old name's level.
        let s = Settings::from_toml("[[player]]\nkind = \"cpu_easy\"\ndifficulty = 5\n").unwrap();
        assert_eq!(s.players[0].cpu_style().difficulty, 5);
    }

    #[test]
    fn missing_fields_use_defaults() {
        assert_eq!(Settings::from_toml("").unwrap(), Settings::default());
        let s = Settings::from_toml("[sound]\nmusic = false\n[[player]]\nkind = \"cpu_iq0\"\n")
            .unwrap();
        let mut want = Settings::default();
        want.music = false;
        want.players[0].kind = PlayerKind::CpuIq0;
        assert_eq!(s, want);
    }

    #[test]
    fn out_of_range_values_are_clamped() {
        let s = Settings::from_toml(
            "[game]\nstart_position = 99\ngames = 40\nspeed = 5000\nspeed_from = -3\n\
             [sound]\nvolume = 500\n[[player]]\nteam = 99\nleft = 9999\nfire = \"Nonsense\"\n\
             job = \"bogus\"\nunknown_field = 1\n",
        )
        .unwrap();
        assert_eq!(s.start_position, 5);
        assert_eq!(s.game_count(), 50); // 40 is closer to 50 than to 21
        assert_eq!(s.constant_speed(), 150);
        assert_eq!(s.from_speed(), 30);
        assert_eq!(s.volume, 100);
        assert_eq!(s.players[0].team, MAX_TEAMS as u8);
        assert_eq!(s.players[0].key_left, 255);
        assert_eq!(
            s.players[0].key_fire,
            Settings::default().players[0].key_fire
        );
        assert_eq!(s.players[0].job, Settings::default().players[0].job);
    }

    #[test]
    fn malformed_toml_is_an_error() {
        assert!(Settings::from_toml("[game\nbonuses = ").is_err());
        assert!(Settings::from_toml("[sound]\nvolume = \"loud\"\n").is_err());
    }

    #[test]
    fn key_names_round_trip() {
        for vk in 0..=255u8 {
            if let Some(name) = vk_name(vk) {
                assert_eq!(vk_from_name(&name), Some(vk), "{name}");
            }
        }
        assert_eq!(vk_from_name("left"), Some(37));
        assert_eq!(vk_from_name("num3"), Some(99));
    }

    #[test]
    fn cpu_personality_and_difficulty_have_readable_names_and_survive_a_round_trip() {
        let mut s = Settings::default();
        s.players[1].kind = PlayerKind::Cpu;
        s.players[1].set_cpu_style(CpuStyle::new(Personality::Attacker, 4));
        let text = s.to_toml();
        assert!(text.contains("kind = \"cpu\""), "{text}");
        assert!(text.contains("personality = \"attacker\""), "{text}");
        assert!(text.contains("difficulty = \"hard\""), "{text}");
        let back = Settings::from_toml(&text).unwrap();
        assert_eq!(back.players[1].kind, PlayerKind::Cpu);
        assert_eq!(
            back.players[1].cpu_style(),
            CpuStyle::new(Personality::Attacker, 4)
        );
        // Numbers work, unknown names keep the default, a bare `cpu` is balanced/expert.
        let doc = "[[player]]\nkind = \"cpu\"\ndifficulty = 5\n[[player]]\nkind = \"cpu\"\npersonality = \"nonsense\"\n";
        let s = Settings::from_toml(doc).unwrap();
        assert_eq!(
            s.players[0].cpu_style(),
            CpuStyle::new(Personality::Balanced, 5)
        );
        assert_eq!(
            s.players[1].cpu_style(),
            CpuStyle::new(Personality::Balanced, 5)
        );
    }
}
