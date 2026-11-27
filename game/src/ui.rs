//! Menu / setup screen layout using the original pre-rendered label textures.
//!
//! Coordinates and label sizes come from `analysis/specs/ui_state_machine.md`
//! and `menu_items.dat`. The original does not use a VCL UI: every menu entry
//! is a textured sprite laid out in 640x480 coordinates.

use std::collections::HashMap;

use macroquad::prelude::{
    draw_rectangle, draw_rectangle_lines, draw_texture_ex, Color, DrawTextureParams, Rect, Vec2,
    WHITE,
};

use crate::assets::Assets;
use crate::dat::DatBundle;
use crate::font::Font;
use crate::sim::settings::{Job, PlayerKind, Settings, GAME_COUNT_OPTIONS, SPEED_OPTIONS};

pub const MENU_COLOR: Color = Color::new(0.95, 0.95, 0.95, 1.0);
pub const CYAN: Color = Color::new(0.0, 0.95, 1.0, 1.0);
pub const YELLOW: Color = Color::new(1.0, 0.85, 0.1, 1.0);
pub const RED: Color = Color::new(1.0, 0.2, 0.2, 1.0);

pub const PLAYER_SWATCHES: [&str; 12] = [
    "c00ff00", "cff0000", "c0000ff", "c00ffff", "cffff00", "cff00ff", "c00ff80", "c0080ff",
    "c808080", "cff8000", "cff0080", "c8000ff",
];

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum MenuAction {
    Deathmatch,
    TeamDeathmatch,
    Setup,
    About,
    Quit,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum SetupHit {
    Back,
    AllActive,
    AllJobs,
    Active(usize),
    Team(usize),
    Job(usize),
    LeftKey(usize),
    RightKey(usize),
    FireKey(usize),
    Bonus,
    SpeedMode,
    StartPosition,
    Games,
    GameNumberFlag,
    GameTimeFlag,
    RealTimeFlag,
    ScoreFlag,
    PositionsFlag,
    Background,
    Sounds,
    Speech,
    Music,
    Stereo,
    ConstantSpeed,
    FromSpeed,
    ToSpeed,
}

pub struct LabelSizes {
    sizes: HashMap<String, (f32, f32)>,
}

impl LabelSizes {
    pub fn from_dat(data: &DatBundle) -> Self {
        let sizes = data
            .menu_items
            .iter()
            .map(|item| (item.name.clone(), (item.x as f32, item.y as f32)))
            .collect();
        Self { sizes }
    }

    pub fn get(&self, name: &str) -> Option<(f32, f32)> {
        self.sizes.get(name).copied()
    }
}

/// Single-glyph labels are drawn a little smaller than the pre-rendered text,
/// because their `menu_items.dat` boxes use the tight glyph size while the
/// 32-pixel source canvas includes padding.
const GLYPH_LABEL_SCALE: f32 = 0.85;

/// Parse a player-colour texture name (`cRRGGBB`) into a drawable colour.
fn swatch_color(name: &str) -> Option<Color> {
    let hex = name.strip_prefix('c')?;
    if hex.len() != 6 || !hex.bytes().all(|byte| byte.is_ascii_hexdigit()) {
        return None;
    }
    let channel = |range: std::ops::Range<usize>| {
        u8::from_str_radix(&hex[range], 16)
            .ok()
            .map(|v| v as f32 / 255.0)
    };
    Some(Color::new(
        channel(0..2)?,
        channel(2..4)?,
        channel(4..6)?,
        1.0,
    ))
}

/// Draw a label using `menu_items.dat` natural dimensions. Returns false when
/// the texture is missing.
pub fn label(
    font: &Font,
    sizes: &LabelSizes,
    name: &str,
    x: f32,
    y: f32,
    scale: f32,
    color: Color,
) -> bool {
    // Single-character labels are also indexed as glyph textures by `Font`.
    // Drawing the padded 32-pixel glyph canvas at the `menu_items.dat` box
    // would shrink and offset the digit, so compose it through the glyph
    // renderer instead.
    let mut chars = name.chars();
    if let (Some(ch), None) = (chars.next(), chars.next()) {
        if font.has_glyph(ch) {
            font.draw_text(name, x, y, scale * GLYPH_LABEL_SCALE, color);
            return true;
        }
    }

    if let Some((w, h)) = sizes.get(name) {
        if let Some(texture) = font.label(name) {
            // The original `*_sa` BMPs are a 32-pixel-high canvas; the visible
            // ink is only the top `menu_items.dat` height. Crop the source
            // region instead of scaling the whole padded canvas, which used to
            // squash setup text to roughly half height.
            let src_w = w.min(texture.width() as f32);
            let src_h = h.min(texture.height() as f32);
            draw_texture_ex(
                texture,
                x,
                y,
                color,
                DrawTextureParams {
                    dest_size: Some(Vec2::new(src_w * scale, src_h * scale)),
                    source: Some(Rect::new(0.0, 0.0, src_w, src_h)),
                    ..Default::default()
                },
            );
            return true;
        }
    }

    // Player colour swatches are plain 16x16 images in the manifest but are
    // not loaded into the font. The name itself carries the colour.
    if let Some(color) = swatch_color(name) {
        let (w, h) = sizes.get(name).unwrap_or((16.0, 16.0));
        draw_rectangle(x, y, w * scale, h * scale, color);
        return true;
    }

    if font.label_present(name) {
        return font.draw_label(name, x, y, scale, color);
    }
    // Key names and a few legacy strings have no _sa texture; compose them
    // from the single-character glyphs as a fallback.
    font.draw_text(name, x, y, scale * 0.7, color);
    true
}

/// Draw a label centered inside the supplied rectangle, using its natural size.
pub fn label_centered(
    font: &Font,
    sizes: &LabelSizes,
    name: &str,
    cx: f32,
    cy: f32,
    scale: f32,
    color: Color,
) -> bool {
    if let Some((w, h)) = sizes.get(name) {
        label(
            font,
            sizes,
            name,
            cx - w * scale * 0.5,
            cy - h * scale * 0.5,
            scale,
            color,
        )
    } else {
        label(font, sizes, name, cx, cy, scale, color)
    }
}

pub fn item_rect(
    sizes: &LabelSizes,
    name: &str,
    x: f32,
    y: f32,
    scale: f32,
) -> (f32, f32, f32, f32) {
    let (w, h) = sizes.get(name).unwrap_or((80.0, 16.0));
    (x, y, w * scale, h * scale)
}

fn hit(rect: (f32, f32, f32, f32), mx: f32, my: f32) -> bool {
    let (x, y, w, h) = rect;
    mx > x && mx < x + w && my > y && my < y + h
}

pub struct MainMenu {
    pub hovered: Option<MenuAction>,
}

impl MainMenu {
    pub fn new() -> Self {
        Self { hovered: None }
    }

    pub fn hover(&mut self, mx: f32, my: f32) {
        let checks = [
            (
                MenuAction::Deathmatch,
                "deathmatch",
                270.0,
                160.0,
                115.0,
                16.0,
                1.2,
            ),
            (
                MenuAction::TeamDeathmatch,
                "team_deathmatch",
                270.0,
                190.0,
                168.0,
                16.0,
                1.2,
            ),
            (MenuAction::Setup, "set_up", 270.0, 240.0, 56.0, 19.0, 1.2),
            (MenuAction::About, "about", 270.0, 290.0, 60.0, 16.0, 1.2),
            (MenuAction::Quit, "quit", 270.0, 340.0, 45.0, 18.0, 1.2),
        ];
        self.hovered = checks
            .iter()
            .find(|(_, _, x, y, w, h, s)| hit((*x, *y, *w * *s, *h * *s), mx, my))
            .map(|(action, ..)| *action);
    }

    pub fn click(&self) -> Option<MenuAction> {
        self.hovered
    }

    #[allow(clippy::too_many_arguments)]
    pub fn draw(
        &self,
        font: &Font,
        sizes: &LabelSizes,
        assets: &Assets,
        time: f64,
        marquee: &str,
        warning: Option<&str>,
    ) {
        // Logo is a gfx texture, not a menu label.
        if let Some(entry) = assets.find("gfx", "wurmiemania") {
            if let Some(sprite) = assets.get(entry) {
                macroquad::prelude::draw_texture_ex(
                    &sprite.texture,
                    183.0,
                    18.0,
                    WHITE,
                    macroquad::prelude::DrawTextureParams {
                        dest_size: Some(macroquad::prelude::Vec2::new(282.0, 282.0)),
                        ..Default::default()
                    },
                );
            }
        }

        let pulse = 1.0 + 0.18 * ((time * 7.5).sin().abs() as f32);
        let items = [
            (MenuAction::Deathmatch, "deathmatch", 270.0, 160.0, 1.2),
            (
                MenuAction::TeamDeathmatch,
                "team_deathmatch",
                270.0,
                190.0,
                1.2,
            ),
            (MenuAction::Setup, "set_up", 270.0, 240.0, 1.2),
            (MenuAction::About, "about", 270.0, 290.0, 1.2),
            (MenuAction::Quit, "quit", 270.0, 340.0, 1.2),
        ];
        for (action, name, x, y, base) in items {
            let scale = if self.hovered == Some(action) {
                base * pulse
            } else {
                base
            };
            label(font, sizes, name, x, y, scale, MENU_COLOR);
        }

        // Credit labels.
        label(font, sizes, "ultimately", 10.0, 420.0, 1.0, WHITE);
        label(font, sizes, "glscene", 480.0, 420.0, 1.0, WHITE);
        label(font, sizes, "copyright", 210.0, 460.0, 1.0, WHITE);

        if let Some(w) = warning {
            label(font, sizes, w, 250.0, 110.0, 1.2, RED);
        }

        // Cyan scrolling welcome marquee.
        let text = if marquee.is_empty() {
            "WELCOME TO WURMIEMANIA"
        } else {
            marquee
        };
        let width = font.measure_text(text, 0.5);
        let x = 640.0 - (time as f32 * 100.0) % (width + 640.0);
        font.draw_text(text, x, 390.0, 0.5, CYAN);
    }
}

pub struct SetupScreen {
    pub hovered: Option<SetupHit>,
}

impl SetupScreen {
    pub fn new() -> Self {
        Self { hovered: None }
    }

    pub fn hover(&mut self, mx: f32, my: f32) {
        self.hovered = self.hit_test(mx, my);
    }

    pub fn click(&self) -> Option<SetupHit> {
        self.hovered
    }

    pub fn hit_test(&self, mx: f32, my: f32) -> Option<SetupHit> {
        let header = [
            (SetupHit::AllActive, "active", 158.0, 78.0, 61.0, 16.0),
            (SetupHit::AllJobs, "job", 476.0, 78.0, 35.0, 16.0),
        ];
        for (id, _, x, y, w, h) in header {
            if hit((x, y, w * 1.1, h * 1.1), mx, my) {
                return Some(id);
            }
        }
        if hit((574.0, 454.0, 48.0 * 1.1, 15.0 * 1.1), mx, my) {
            return Some(SetupHit::Back);
        }
        for i in 0..12 {
            let y = 98.0 + 16.0 * i as f32;
            if hit((84.0, y, 52.0 * 1.1, 16.0 * 1.1), mx, my) {
                return Some(SetupHit::Team(i));
            }
            if hit((158.0, y, 61.0 * 1.1, 16.0 * 1.1), mx, my) {
                return Some(SetupHit::Active(i));
            }
            if hit((256.0, y, 40.0 * 1.1, 16.0 * 1.1), mx, my) {
                return Some(SetupHit::LeftKey(i));
            }
            if hit((329.0, y, 54.0 * 1.1, 19.0 * 1.1), mx, my) {
                return Some(SetupHit::RightKey(i));
            }
            if hit((402.0, y, 40.0 * 1.1, 16.0 * 1.1), mx, my) {
                return Some(SetupHit::FireKey(i));
            }
            if hit((476.0, y, 120.0 * 1.1, 16.0 * 1.1), mx, my) {
                return Some(SetupHit::Job(i));
            }
        }
        let bottom = [
            (SetupHit::Bonus, 26.0, 302.0, 64.0, 15.0),
            (SetupHit::SpeedMode, 100.0, 327.0, 86.0, 16.0),
            (SetupHit::ConstantSpeed, 222.0, 329.0, 40.0, 16.0),
            (SetupHit::FromSpeed, 320.0, 329.0, 40.0, 16.0),
            (SetupHit::ToSpeed, 448.0, 329.0, 40.0, 16.0),
            (SetupHit::StartPosition, 222.0, 351.0, 205.0, 19.0),
            (SetupHit::Games, 200.0, 377.0, 44.0, 16.0),
            (SetupHit::GameNumberFlag, 520.0, 375.0, 54.0, 16.0),
            (SetupHit::GameTimeFlag, 200.0, 391.0, 54.0, 16.0),
            (SetupHit::RealTimeFlag, 520.0, 391.0, 54.0, 16.0),
            (SetupHit::ScoreFlag, 200.0, 407.0, 54.0, 16.0),
            (SetupHit::PositionsFlag, 520.0, 407.0, 92.0, 16.0),
            (SetupHit::Background, 230.0, 431.0, 40.0, 16.0),
            (SetupHit::Sounds, 114.0, 455.0, 40.0, 16.0),
            (SetupHit::Speech, 256.0, 455.0, 40.0, 16.0),
            (SetupHit::Music, 387.0, 455.0, 40.0, 16.0),
            (SetupHit::Stereo, 450.0, 439.0, 56.0, 32.0),
        ];
        for (id, x, y, w, h) in bottom {
            if hit((x, y, w * 1.1, h * 1.1), mx, my) {
                return Some(id);
            }
        }
        None
    }

    pub fn draw(
        &self,
        settings: &Settings,
        font: &Font,
        sizes: &LabelSizes,
        assets: &Assets,
        key_name: impl Fn(u8) -> String,
    ) {
        // Logo.
        if let Some(entry) = assets.find("gfx", "wurmiemania") {
            if let Some(sprite) = assets.get(entry) {
                macroquad::prelude::draw_texture_ex(
                    &sprite.texture,
                    205.0,
                    -22.0,
                    WHITE,
                    macroquad::prelude::DrawTextureParams {
                        dest_size: Some(macroquad::prelude::Vec2::new(230.0, 230.0)),
                        ..Default::default()
                    },
                );
            }
        }

        let s = |name: &str, x: f32, y: f32| {
            label(font, sizes, name, x, y, 1.1, MENU_COLOR);
        };

        // Header.
        for (name, x) in [
            ("player", 7.0),
            ("team", 84.0),
            ("active", 158.0),
            ("left", 256.0),
            ("right", 329.0),
            ("fire", 402.0),
            ("job", 476.0),
        ] {
            s(name, x, 78.0);
        }
        s("back", 574.0, 454.0);

        for i in 0..12 {
            let y = 98.0 + 16.0 * i as f32;
            let p = settings.players[i];
            // Player number.
            s(&(i + 1).to_string(), 26.0, y + 3.0);
            // Colour swatch.
            label(font, sizes, PLAYER_SWATCHES[i], 7.0, y + 2.0, 0.9, WHITE);
            // Team digit + c.
            label(
                font,
                sizes,
                &format!("{}c", p.team.clamp(1, 4)),
                84.0,
                y,
                1.1,
                CYAN,
            );
            // Active type.
            s(p.kind.label(), 158.0, y);
            // Keys.
            s(&key_name(p.key_left), 256.0, y);
            s(&key_name(p.key_right), 329.0, y);
            s(&key_name(p.key_fire), 402.0, y);
            // Job.
            s(p.job().label(), 476.0, y);
        }

        // Bottom section.
        s("bonus", 26.0, 302.0);
        s(if settings.bonuses { "on" } else { "off" }, 100.0, 302.0);
        s("speed", 26.0, 326.0);
        s(
            if settings.constant_speed {
                "constant"
            } else {
                "accelerating"
            },
            100.0,
            327.0,
        );
        if !settings.constant_speed {
            s("from", 240.0, 327.0);
            label(
                font,
                sizes,
                &format!("{}b", settings.from_speed()),
                320.0,
                329.0,
                1.1,
                MENU_COLOR,
            );
            s("to", 400.0, 327.0);
            label(
                font,
                sizes,
                &format!("{}b", settings.to_speed()),
                448.0,
                329.0,
                1.1,
                MENU_COLOR,
            );
        } else {
            label(
                font,
                sizes,
                &format!("{}b", settings.constant_speed()),
                222.0,
                329.0,
                1.1,
                MENU_COLOR,
            );
        }
        s("starting_position", 26.0, 350.0);
        let pos_name = [
            "into_the_middle",
            "away_from_the_middle",
            "circle",
            "proportional_random",
            "random",
            "race",
        ][settings.start_position.min(5) as usize];
        s(pos_name, 222.0, 351.0);

        s("score_limit", 26.0, 374.0);
        label(
            font,
            sizes,
            &format!("{}b", settings.game_count()),
            200.0,
            377.0,
            1.1,
            MENU_COLOR,
        );
        s("game_number", 340.0, 374.0);
        s(
            if settings.show_game_number {
                "show"
            } else {
                "hide"
            },
            520.0,
            375.0,
        );
        s("game_time", 26.0, 390.0);
        s(
            if settings.show_game_time {
                "show"
            } else {
                "hide"
            },
            200.0,
            391.0,
        );
        s("real_time", 340.0, 390.0);
        s(
            if settings.show_real_time {
                "show"
            } else {
                "hide"
            },
            520.0,
            391.0,
        );
        s("score", 26.0, 406.0);
        s(
            if settings.show_score { "show" } else { "hide" },
            200.0,
            407.0,
        );
        s("positions", 340.0, 406.0);
        s(
            if settings.show_positions {
                "show"
            } else {
                "surprise"
            },
            520.0,
            407.0,
        );
        s("background_effect", 26.0, 430.0);
        s(
            if settings.background_effect {
                "on"
            } else {
                "off"
            },
            230.0,
            431.0,
        );
        s("sounds", 26.0, 454.0);
        s(if settings.sounds { "on" } else { "off" }, 114.0, 455.0);
        s("speech", 170.0, 454.0);
        s(if settings.speech { "on" } else { "off" }, 256.0, 455.0);
        s("music", 314.0, 454.0);
        s(if settings.music { "on" } else { "off" }, 387.0, 455.0);
        s(
            if settings.stereo_swap {
                "rightleft"
            } else {
                "leftright"
            },
            450.0,
            439.0,
        );
    }
}

// ---------------------------------------------------------------------------
// Modal dialogs (spec §3.3)
// ---------------------------------------------------------------------------

/// Which player record a modal writes to. The original uses id 99/199 to apply
/// a choice to all twelve rows.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum ModalTarget {
    Player(usize),
    All,
}

impl ModalTarget {
    /// Player row used to anchor the popup. `All` uses the same position as a
    /// click on the header row (`-1` in the original arithmetic).
    pub fn anchor_row(self) -> f32 {
        match self {
            Self::Player(index) => index.min(11) as f32,
            Self::All => -1.0,
        }
    }

    pub fn index(self) -> Option<usize> {
        match self {
            Self::Player(index) => Some(index.min(11)),
            Self::All => None,
        }
    }
}

/// Which speed value a speed picker edits.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum SpeedTarget {
    Constant,
    From,
    To,
}

impl SpeedTarget {
    pub fn label(self) -> &'static str {
        match self {
            Self::Constant => "constant",
            Self::From => "from",
            Self::To => "to",
        }
    }

    /// Current speed index (0…9) for the selected target.
    pub fn index(self, settings: &Settings) -> u8 {
        match self {
            Self::Constant => settings.constant_speed_index,
            Self::From => settings.from_speed_index,
            Self::To => settings.to_speed_index,
        }
    }
}

/// Rebinding slot. Kept separate from `app::KeySlot` so the UI module has no
/// dependency on the application shell.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum KeySlot {
    Left,
    Right,
    Fire,
}

impl KeySlot {
    pub fn label(self) -> &'static str {
        match self {
            Self::Left => "left",
            Self::Right => "right",
            Self::Fire => "fire",
        }
    }
}

/// Active modal dialog on the setup screen.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum Modal {
    PlayerType {
        target: ModalTarget,
    },
    Job {
        target: ModalTarget,
        /// Panel top-left, already clamped to the 640x480 frame.
        anchor: (f32, f32),
    },
    Rebind {
        player: usize,
        slot: KeySlot,
        /// Panel top-left, already clamped to the 640x480 frame.
        anchor: (f32, f32),
    },
    StartPosition,
    Games {
        anchor: (f32, f32),
    },
    Speed {
        target: SpeedTarget,
        anchor: (f32, f32),
    },
    Team {
        player: usize,
        anchor: (f32, f32),
    },
}

/// Result of clicking inside an active modal. `Cancel` is returned for clicks
/// that miss every choice, matching the original “id 0 = back” behaviour.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum ModalChoice {
    PlayerKind(ModalTarget, PlayerKind),
    Job(ModalTarget, Job),
    StartPosition(u8),
    Games(u8),
    Speed(SpeedTarget, u8),
    Team(usize, u8),
    Cancel,
}

impl ModalChoice {
    pub fn is_cancel(self) -> bool {
        matches!(self, Self::Cancel)
    }

    /// Apply a selected value to the settings image. Returns false for
    /// [`ModalChoice::Cancel`] (and for any out-of-range value).
    ///
    /// `ModalTarget::All` writes the player-type/job choice to all twelve
    /// records, matching the original header-row modals.
    pub fn apply(self, settings: &mut Settings) -> bool {
        match self {
            Self::PlayerKind(target, kind) => {
                match target {
                    ModalTarget::All => {
                        for player in &mut settings.players {
                            player.kind = kind;
                        }
                    }
                    ModalTarget::Player(index) => {
                        settings.players[index.min(11)].kind = kind;
                    }
                }
                true
            }
            Self::Job(target, job) => {
                let code = job.code();
                match target {
                    ModalTarget::All => {
                        for player in &mut settings.players {
                            player.job = code;
                        }
                    }
                    ModalTarget::Player(index) => {
                        settings.players[index.min(11)].job = code;
                    }
                }
                true
            }
            Self::StartPosition(value) if value <= 5 => {
                settings.start_position = value;
                true
            }
            Self::Games(value) if (value as usize) < GAME_COUNT_OPTIONS.len() => {
                settings.game_count_index = value;
                true
            }
            Self::Speed(target, value) if (value as usize) < SPEED_OPTIONS.len() => {
                match target {
                    SpeedTarget::Constant => settings.constant_speed_index = value,
                    SpeedTarget::From => settings.from_speed_index = value,
                    SpeedTarget::To => settings.to_speed_index = value,
                }
                true
            }
            Self::Team(player, team) if (1..=4).contains(&team) => {
                settings.players[player.min(11)].team = team;
                true
            }
            _ => false,
        }
    }
}

// Panel/choice geometry. All coordinates are 640x480, Y down.
const PLAYER_TYPE_PANEL_X: f32 = 132.0;
const PLAYER_TYPE_PANEL_W: f32 = 122.0;
const PLAYER_TYPE_PANEL_H: f32 = 94.0;
const PLAYER_TYPE_CHOICE_X: f32 = 148.0;
const PLAYER_TYPE_CHOICE_Y: f32 = 90.0;
const PLAYER_TYPE_ROW: f32 = 16.0;
const PLAYER_TYPE_ROW_W: f32 = 106.0;

const JOB_PANEL_X: f32 = 440.0;
const JOB_PANEL_W: f32 = 188.0;
const JOB_PANEL_H: f32 = 368.0;
const JOB_CHOICE_X: f32 = 456.0;
const JOB_CHOICE_TOP: f32 = 16.0;
const JOB_ROW: f32 = 16.0;
const JOB_ROW_W: f32 = 172.0;

const REBIND_PANEL_W: f32 = 138.0;
const REBIND_PANEL_H: f32 = 48.0;
const REBIND_MOUSE_DX: f32 = -69.0;
const REBIND_MOUSE_DY: f32 = 18.0;

const START_PANEL: (f32, f32, f32, f32) = (206.0, 341.0, 260.0, 128.0);
const START_CHOICE_X: f32 = 222.0;
const START_CHOICE_Y: [f32; 6] = [357.0, 373.0, 389.0, 405.0, 421.0, 438.0];
const START_CHOICE_W: f32 = 244.0;
const START_NAMES: [&str; 6] = [
    "into_the_middle",
    "away_from_the_middle",
    "circle",
    "proportional_random",
    "random",
    "race",
];

const GAMES_PANEL_W: f32 = 76.0;
const GAMES_PANEL_H: f32 = 124.0;
const SPEED_PANEL_W: f32 = 68.0;
const SPEED_PANEL_H: f32 = 188.0;
const TEAM_PANEL_W: f32 = 48.0;
const TEAM_PANEL_H: f32 = 92.0;

/// Popup panels start 14 px below their top edge, one 16-px row per choice
/// (except the job list, whose first row is 16 px below the panel top).
const PICKER_ROW_TOP: f32 = 14.0;
const PICKER_ROW: f32 = 16.0;
const PICKER_CHOICE_DX: f32 = 16.0;

const MODAL_BG: Color = Color::new(0.0, 0.0, 0.0, 1.0);
const MODAL_BORDER: Color = Color::new(0.4, 0.4, 0.4, 1.0);

fn clamp_panel(x: f32, y: f32, w: f32, h: f32) -> (f32, f32) {
    (
        x.clamp(0.0, (640.0 - w).max(0.0)),
        y.clamp(0.0, (480.0 - h).max(0.0)),
    )
}

impl Modal {
    pub fn player_type(target: ModalTarget) -> Self {
        Self::PlayerType { target }
    }

    /// Job popup anchored from the row, as if it had been opened by a click on
    /// that row. Use [`Modal::job_at`] to reproduce the original mouse-relative
    /// placement.
    pub fn job(target: ModalTarget) -> Self {
        let y = 58.0 + PLAYER_TYPE_ROW * target.anchor_row();
        let (ax, ay) = clamp_panel(JOB_PANEL_X, y, JOB_PANEL_W, JOB_PANEL_H);
        Self::Job {
            target,
            anchor: (ax, ay),
        }
    }

    pub fn job_at(target: ModalTarget, _mouse_x: f32, mouse_y: f32) -> Self {
        // Original: y = mouseY - 8 + 0x42 + 16*row, clamped to the frame.
        let y = mouse_y - 8.0 + 0x42 as f32 + PLAYER_TYPE_ROW * target.anchor_row();
        let (ax, ay) = clamp_panel(JOB_PANEL_X, y, JOB_PANEL_W, JOB_PANEL_H);
        Self::Job {
            target,
            anchor: (ax, ay),
        }
    }

    pub fn rebind(player: usize, slot: KeySlot) -> Self {
        Self::rebind_at(player, slot, 140.0, 200.0)
    }

    pub fn rebind_at(player: usize, slot: KeySlot, mouse_x: f32, mouse_y: f32) -> Self {
        let (ax, ay) = clamp_panel(
            mouse_x + REBIND_MOUSE_DX,
            mouse_y + REBIND_MOUSE_DY,
            REBIND_PANEL_W,
            REBIND_PANEL_H,
        );
        Self::Rebind {
            player: player.min(11),
            slot,
            anchor: (ax, ay),
        }
    }

    pub fn start_position() -> Self {
        Self::StartPosition
    }

    pub fn games() -> Self {
        let (ax, ay) = clamp_panel(162.0, 331.0, GAMES_PANEL_W, GAMES_PANEL_H);
        Self::Games { anchor: (ax, ay) }
    }

    pub fn games_at(mouse_x: f32, mouse_y: f32) -> Self {
        let (ax, ay) = clamp_panel(mouse_x - 38.0, mouse_y - 46.0, GAMES_PANEL_W, GAMES_PANEL_H);
        Self::Games { anchor: (ax, ay) }
    }

    pub fn speed(target: SpeedTarget) -> Self {
        let (x, y) = match target {
            SpeedTarget::Constant => (188.0, 267.0),
            SpeedTarget::From => (286.0, 267.0),
            SpeedTarget::To => (414.0, 267.0),
        };
        let (ax, ay) = clamp_panel(x, y, SPEED_PANEL_W, SPEED_PANEL_H);
        Self::Speed {
            target,
            anchor: (ax, ay),
        }
    }

    pub fn constant_speed() -> Self {
        Self::speed(SpeedTarget::Constant)
    }

    pub fn from_speed() -> Self {
        Self::speed(SpeedTarget::From)
    }

    pub fn to_speed() -> Self {
        Self::speed(SpeedTarget::To)
    }

    pub fn speed_at(target: SpeedTarget, mouse_x: f32, mouse_y: f32) -> Self {
        let (ax, ay) = clamp_panel(mouse_x - 34.0, mouse_y - 62.0, SPEED_PANEL_W, SPEED_PANEL_H);
        Self::Speed {
            target,
            anchor: (ax, ay),
        }
    }

    pub fn team(player: usize) -> Self {
        let player = player.min(11);
        let (ax, ay) = clamp_panel(
            60.0,
            52.0 + PLAYER_TYPE_ROW * player as f32,
            TEAM_PANEL_W,
            TEAM_PANEL_H,
        );
        Self::Team {
            player,
            anchor: (ax, ay),
        }
    }

    pub fn team_at(player: usize, mouse_x: f32, mouse_y: f32) -> Self {
        let (ax, ay) = clamp_panel(mouse_x - 24.0, mouse_y - 46.0, TEAM_PANEL_W, TEAM_PANEL_H);
        Self::Team {
            player: player.min(11),
            anchor: (ax, ay),
        }
    }

    /// Build the modal opened by a setup-screen hit. Toggle/bool/flags have no
    /// modal and return `None`. Popups that the original places at the mouse
    /// use `mouse_x`/`mouse_y`.
    pub fn from_setup_hit(hit: SetupHit, mouse_x: f32, mouse_y: f32) -> Option<Self> {
        Some(match hit {
            SetupHit::AllActive => Self::player_type(ModalTarget::All),
            SetupHit::Active(index) => Self::player_type(ModalTarget::Player(index)),
            SetupHit::AllJobs => Self::job(ModalTarget::All),
            SetupHit::Job(index) => Self::job_at(ModalTarget::Player(index), mouse_x, mouse_y),
            SetupHit::LeftKey(index) => Self::rebind_at(index, KeySlot::Left, mouse_x, mouse_y),
            SetupHit::RightKey(index) => Self::rebind_at(index, KeySlot::Right, mouse_x, mouse_y),
            SetupHit::FireKey(index) => Self::rebind_at(index, KeySlot::Fire, mouse_x, mouse_y),
            SetupHit::StartPosition => Self::start_position(),
            SetupHit::Games => Self::games_at(mouse_x, mouse_y),
            SetupHit::ConstantSpeed => Self::speed_at(SpeedTarget::Constant, mouse_x, mouse_y),
            SetupHit::FromSpeed => Self::speed_at(SpeedTarget::From, mouse_x, mouse_y),
            SetupHit::ToSpeed => Self::speed_at(SpeedTarget::To, mouse_x, mouse_y),
            SetupHit::Team(index) => Self::team_at(index, mouse_x, mouse_y),
            _ => return None,
        })
    }

    /// Target player record for the player-type and job popups.
    pub fn target(self) -> Option<ModalTarget> {
        match self {
            Self::PlayerType { target } | Self::Job { target, .. } => Some(target),
            _ => None,
        }
    }

    /// Player index for the team picker and key rebinding.
    pub fn player(self) -> Option<usize> {
        match self {
            Self::Rebind { player, .. } | Self::Team { player, .. } => Some(player),
            _ => None,
        }
    }

    pub fn speed_target(self) -> Option<SpeedTarget> {
        match self {
            Self::Speed { target, .. } => Some(target),
            _ => None,
        }
    }

    /// Rebinding target (player, slot), when this is a rebind modal.
    pub fn key_slot(self) -> Option<(usize, KeySlot)> {
        match self {
            Self::Rebind { player, slot, .. } => Some((player, slot)),
            _ => None,
        }
    }

    /// Panel rectangle in 640x480 coordinates.
    pub fn panel_rect(self) -> (f32, f32, f32, f32) {
        match self {
            Self::PlayerType { target } => (
                PLAYER_TYPE_PANEL_X,
                58.0 + PLAYER_TYPE_ROW * target.anchor_row(),
                PLAYER_TYPE_PANEL_W,
                PLAYER_TYPE_PANEL_H,
            ),
            Self::Job { anchor, .. } => (anchor.0, anchor.1, JOB_PANEL_W, JOB_PANEL_H),
            Self::Rebind { anchor, .. } => (anchor.0, anchor.1, REBIND_PANEL_W, REBIND_PANEL_H),
            Self::StartPosition => START_PANEL,
            Self::Games { anchor } => (anchor.0, anchor.1, GAMES_PANEL_W, GAMES_PANEL_H),
            Self::Speed { anchor, .. } => (anchor.0, anchor.1, SPEED_PANEL_W, SPEED_PANEL_H),
            Self::Team { anchor, .. } => (anchor.0, anchor.1, TEAM_PANEL_W, TEAM_PANEL_H),
        }
    }

    fn player_type_choice_rect(self, index: usize) -> (f32, f32, f32, f32) {
        let target = match self {
            Self::PlayerType { target } => target,
            _ => ModalTarget::All,
        };
        (
            PLAYER_TYPE_CHOICE_X,
            PLAYER_TYPE_CHOICE_Y + PLAYER_TYPE_ROW * (target.anchor_row() + index as f32),
            PLAYER_TYPE_ROW_W,
            PLAYER_TYPE_ROW,
        )
    }

    fn job_choice_rect(self, index: usize) -> (f32, f32, f32, f32) {
        let (_, py, _, _) = self.panel_rect();
        (
            JOB_CHOICE_X,
            py + JOB_CHOICE_TOP + JOB_ROW * index as f32,
            JOB_ROW_W,
            JOB_ROW,
        )
    }

    fn picker_choice_rect(anchor: (f32, f32), index: usize, row_w: f32) -> (f32, f32, f32, f32) {
        (
            anchor.0 + PICKER_CHOICE_DX,
            anchor.1 + PICKER_ROW_TOP + PICKER_ROW * index as f32,
            row_w,
            PICKER_ROW,
        )
    }

    fn start_choice_rect(index: usize) -> (f32, f32, f32, f32) {
        (
            START_CHOICE_X,
            START_CHOICE_Y[index.min(5)],
            START_CHOICE_W,
            PICKER_ROW,
        )
    }

    fn team_choice_rect(anchor: (f32, f32), index: usize) -> (f32, f32, f32, f32) {
        (
            anchor.0 + 8.0,
            anchor.1 + PICKER_ROW_TOP + PICKER_ROW * index as f32,
            TEAM_PANEL_W - 16.0,
            PICKER_ROW,
        )
    }

    /// Map a mouse position to the selected choice. Clicks that hit no choice
    /// (including the panel padding) return [`ModalChoice::Cancel`].
    pub fn modal_hit(&self, mx: f32, my: f32) -> Option<ModalChoice> {
        match *self {
            Self::PlayerType { target } => {
                const KINDS: [PlayerKind; 4] = [
                    PlayerKind::Off,
                    PlayerKind::Human,
                    PlayerKind::CpuIq0,
                    PlayerKind::CpuIq10,
                ];
                for (index, kind) in KINDS.iter().enumerate() {
                    if hit(self.player_type_choice_rect(index), mx, my) {
                        return Some(ModalChoice::PlayerKind(target, *kind));
                    }
                }
            }
            Self::Job { target, .. } => {
                for (index, job) in Job::MENU_ORDER.iter().enumerate() {
                    if hit(self.job_choice_rect(index), mx, my) {
                        return Some(ModalChoice::Job(target, *job));
                    }
                }
            }
            Self::Rebind { .. } => {
                // Any click cancels; the key itself arrives through the
                // keyboard, exactly like the original state 0x2d–0x2f.
            }
            Self::StartPosition => {
                for index in 0..6 {
                    if hit(Self::start_choice_rect(index), mx, my) {
                        return Some(ModalChoice::StartPosition(index as u8));
                    }
                }
            }
            Self::Games { anchor } => {
                for index in 0..GAME_COUNT_OPTIONS.len() {
                    if hit(
                        Self::picker_choice_rect(anchor, index, GAMES_PANEL_W - 24.0),
                        mx,
                        my,
                    ) {
                        return Some(ModalChoice::Games(index as u8));
                    }
                }
            }
            Self::Speed { target, anchor } => {
                for index in 0..SPEED_OPTIONS.len() {
                    if hit(
                        Self::picker_choice_rect(anchor, index, SPEED_PANEL_W - 24.0),
                        mx,
                        my,
                    ) {
                        return Some(ModalChoice::Speed(target, index as u8));
                    }
                }
            }
            Self::Team { player, anchor } => {
                for index in 0..4 {
                    if hit(Self::team_choice_rect(anchor, index), mx, my) {
                        return Some(ModalChoice::Team(player, index as u8 + 1));
                    }
                }
            }
        }
        Some(ModalChoice::Cancel)
    }

    /// Backwards-friendly alias used by callers that read the API description.
    pub fn hit(&self, mx: f32, my: f32) -> Option<ModalChoice> {
        self.modal_hit(mx, my)
    }

    /// Draw the modal background and its options. The current value(s) are
    /// highlighted in yellow.
    pub fn draw_modal(&self, font: &Font, sizes: &LabelSizes, settings: &Settings) {
        let (px, py, pw, ph) = self.panel_rect();
        draw_rectangle(px, py, pw, ph, MODAL_BG);
        draw_rectangle_lines(px, py, pw, ph, 1.0, MODAL_BORDER);

        match *self {
            Self::PlayerType { target } => {
                const KINDS: [PlayerKind; 4] = [
                    PlayerKind::Off,
                    PlayerKind::Human,
                    PlayerKind::CpuIq0,
                    PlayerKind::CpuIq10,
                ];
                let current = target.index().map(|i| settings.players[i].kind);
                for (index, kind) in KINDS.iter().enumerate() {
                    let (x, y, _, _) = self.player_type_choice_rect(index);
                    let color = if current == Some(*kind) {
                        YELLOW
                    } else {
                        MENU_COLOR
                    };
                    label(font, sizes, kind.label(), x, y, 1.0, color);
                }
            }
            Self::Job { target, .. } => {
                let current = target.index().map(|i| settings.players[i].job);
                for (index, job) in Job::MENU_ORDER.iter().enumerate() {
                    let (x, y, _, _) = self.job_choice_rect(index);
                    let color = if current == Some(job.code()) {
                        YELLOW
                    } else {
                        MENU_COLOR
                    };
                    label(font, sizes, job.label(), x, y, 1.0, color);
                }
            }
            Self::Rebind { .. } => {
                label(
                    font,
                    sizes,
                    "press_a_key",
                    px + 16.0,
                    py + PICKER_ROW_TOP,
                    1.0,
                    YELLOW,
                );
            }
            Self::StartPosition => {
                for (index, name) in START_NAMES.iter().enumerate() {
                    let (x, y, _, _) = Self::start_choice_rect(index);
                    let color = if settings.start_position as usize == index {
                        YELLOW
                    } else {
                        MENU_COLOR
                    };
                    label(font, sizes, name, x, y, 1.0, color);
                }
            }
            Self::Games { anchor } => {
                for (index, games) in GAME_COUNT_OPTIONS.iter().enumerate() {
                    let (x, y, _, _) =
                        Self::picker_choice_rect(anchor, index, GAMES_PANEL_W - 24.0);
                    let color = if settings.game_count_index as usize == index {
                        YELLOW
                    } else {
                        MENU_COLOR
                    };
                    label(font, sizes, &format!("{games}b"), x, y, 1.0, color);
                }
            }
            Self::Speed { target, anchor } => {
                let current = target.index(settings) as usize;
                for (index, speed) in SPEED_OPTIONS.iter().enumerate() {
                    let (x, y, _, _) =
                        Self::picker_choice_rect(anchor, index, SPEED_PANEL_W - 24.0);
                    let color = if current == index { YELLOW } else { MENU_COLOR };
                    label(font, sizes, &format!("{speed}b"), x, y, 1.0, color);
                }
            }
            Self::Team { player, anchor } => {
                let current = settings.players[player.min(11)].team;
                for team in 1..=4u8 {
                    let (x, y, _, _) = Self::team_choice_rect(anchor, team as usize - 1);
                    let color = if current == team { YELLOW } else { MENU_COLOR };
                    label(font, sizes, &format!("{team}c"), x, y, 1.0, color);
                }
            }
        }
    }
}

/// Free-function forms of the modal API, mirroring the spec wording.
pub fn draw_modal(modal: &Modal, font: &Font, sizes: &LabelSizes, settings: &Settings) {
    modal.draw_modal(font, sizes, settings);
}

pub fn modal_hit(modal: &Modal, mx: f32, my: f32) -> Option<ModalChoice> {
    modal.modal_hit(mx, my)
}

pub fn about(font: &Font, sizes: &LabelSizes, assets: &Assets) {
    draw_rectangle(60.0, 26.0, 520.0, 344.0, Color::new(0.0, 0.0, 0.0, 1.0));
    let _ = assets;
    if !font.draw_label_sized("about_pic", 64.0, 30.0, 512.0, 336.0, WHITE) {
        label(font, sizes, "about", 280.0, 180.0, 2.0, MENU_COLOR);
    }
}

/// Cycle helpers shared by the setup click handler.
pub fn cycle_kind(kind: PlayerKind) -> PlayerKind {
    kind.cycle()
}

pub fn cycle_job(job: u8) -> u8 {
    let current = Job::from_code(job);
    let index = Job::MENU_ORDER
        .iter()
        .position(|j| *j == current)
        .unwrap_or(0);
    Job::MENU_ORDER[(index + 1) % Job::MENU_ORDER.len()].code()
}

pub fn cycle_team(team: u8) -> u8 {
    if team >= 4 {
        1
    } else {
        team + 1
    }
}

pub fn cycle_speed_index(index: u8) -> u8 {
    (index + 1) % SPEED_OPTIONS.len() as u8
}

pub fn cycle_games_index(index: u8) -> u8 {
    (index + 1) % GAME_COUNT_OPTIONS.len() as u8
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn player_type_modal_maps_all_four_rows() {
        let modal = Modal::player_type(ModalTarget::Player(0));
        assert_eq!(modal.panel_rect(), (132.0, 58.0, 122.0, 94.0));

        assert_eq!(
            modal.modal_hit(150.0, 92.0),
            Some(ModalChoice::PlayerKind(
                ModalTarget::Player(0),
                PlayerKind::Off
            ))
        );
        assert_eq!(
            modal.modal_hit(150.0, 108.0),
            Some(ModalChoice::PlayerKind(
                ModalTarget::Player(0),
                PlayerKind::Human
            ))
        );
        assert_eq!(
            modal.modal_hit(150.0, 124.0),
            Some(ModalChoice::PlayerKind(
                ModalTarget::Player(0),
                PlayerKind::CpuIq0
            ))
        );
        assert_eq!(
            modal.modal_hit(150.0, 140.0),
            Some(ModalChoice::PlayerKind(
                ModalTarget::Player(0),
                PlayerKind::CpuIq10
            ))
        );
        assert_eq!(modal.modal_hit(10.0, 10.0), Some(ModalChoice::Cancel));
    }

    #[test]
    fn player_type_modal_for_all_uses_header_anchor() {
        let modal = Modal::player_type(ModalTarget::All);
        assert_eq!(modal.panel_rect(), (132.0, 42.0, 122.0, 94.0));
        assert_eq!(
            modal.modal_hit(150.0, 76.0),
            Some(ModalChoice::PlayerKind(ModalTarget::All, PlayerKind::Off))
        );
        assert_eq!(
            modal.modal_hit(150.0, 92.0),
            Some(ModalChoice::PlayerKind(ModalTarget::All, PlayerKind::Human))
        );
    }

    #[test]
    fn job_modal_maps_first_and_last_jobs_and_random() {
        let modal = Modal::job(ModalTarget::Player(0));
        assert_eq!(modal.panel_rect(), (440.0, 58.0, 188.0, 368.0));

        assert_eq!(
            modal.modal_hit(460.0, 76.0),
            Some(ModalChoice::Job(ModalTarget::Player(0), Job::Traveller))
        );
        assert_eq!(
            modal.modal_hit(460.0, 156.0),
            Some(ModalChoice::Job(ModalTarget::Player(0), Job::Killer))
        );
        assert_eq!(
            modal.modal_hit(460.0, 400.0),
            Some(ModalChoice::Job(ModalTarget::Player(0), Job::Random))
        );
        assert_eq!(modal.modal_hit(430.0, 76.0), Some(ModalChoice::Cancel));
    }

    #[test]
    fn job_modal_clamps_panel_and_still_hits_last_row() {
        let modal = Modal::job(ModalTarget::Player(11));
        assert_eq!(modal.panel_rect(), (440.0, 112.0, 188.0, 368.0));
        assert_eq!(
            modal.modal_hit(460.0, 456.0),
            Some(ModalChoice::Job(ModalTarget::Player(11), Job::Random))
        );
    }

    #[test]
    fn starting_position_modal_uses_spec_coordinates() {
        let modal = Modal::start_position();
        assert_eq!(modal.panel_rect(), (206.0, 341.0, 260.0, 128.0));

        let points = [
            (360.0, 0u8),
            (376.0, 1),
            (392.0, 2),
            (408.0, 3),
            (424.0, 4),
            (440.0, 5),
        ];
        for (y, expected) in points {
            assert_eq!(
                modal.modal_hit(230.0, y),
                Some(ModalChoice::StartPosition(expected))
            );
        }
        assert_eq!(modal.modal_hit(500.0, 360.0), Some(ModalChoice::Cancel));
    }

    #[test]
    fn games_and_speed_pickers_map_indices() {
        let games = Modal::games();
        assert_eq!(games.modal_hit(180.0, 347.0), Some(ModalChoice::Games(0)));
        assert_eq!(games.modal_hit(180.0, 427.0), Some(ModalChoice::Games(5)));
        assert_eq!(games.modal_hit(10.0, 10.0), Some(ModalChoice::Cancel));

        let speed = Modal::from_speed();
        assert_eq!(speed.speed_target(), Some(SpeedTarget::From));
        assert_eq!(
            speed.modal_hit(304.0, 283.0),
            Some(ModalChoice::Speed(SpeedTarget::From, 0))
        );
        assert_eq!(
            speed.modal_hit(304.0, 430.0),
            Some(ModalChoice::Speed(SpeedTarget::From, 9))
        );
    }

    #[test]
    fn team_picker_maps_rows_to_team_numbers() {
        let modal = Modal::team(2);
        assert_eq!(modal.player(), Some(2));
        for (index, team) in (1u8..=4).enumerate() {
            let y = 98.0 + 16.0 * index as f32;
            assert_eq!(
                modal.modal_hit(70.0, y + 2.0),
                Some(ModalChoice::Team(2, team))
            );
        }
        assert_eq!(modal.modal_hit(10.0, 10.0), Some(ModalChoice::Cancel));
    }

    #[test]
    fn rebind_modal_only_cancels_and_exposes_slot() {
        let modal = Modal::rebind(3, KeySlot::Left);
        assert_eq!(modal.key_slot(), Some((3, KeySlot::Left)));
        assert_eq!(modal.panel_rect(), (71.0, 218.0, 138.0, 48.0));
        assert_eq!(modal.modal_hit(80.0, 230.0), Some(ModalChoice::Cancel));
        assert_eq!(modal.modal_hit(0.0, 0.0), Some(ModalChoice::Cancel));
        assert!(ModalChoice::Cancel.is_cancel());
    }

    #[test]
    fn speed_constructor_selects_the_right_index_field() {
        assert_eq!(
            Modal::constant_speed().speed_target(),
            Some(SpeedTarget::Constant)
        );
        assert_eq!(Modal::from_speed().speed_target(), Some(SpeedTarget::From));
        assert_eq!(Modal::to_speed().speed_target(), Some(SpeedTarget::To));
    }

    #[test]
    fn setup_hits_open_the_expected_modal() {
        assert_eq!(
            Modal::from_setup_hit(SetupHit::Active(4), 0.0, 0.0),
            Some(Modal::player_type(ModalTarget::Player(4)))
        );
        assert_eq!(
            Modal::from_setup_hit(SetupHit::AllJobs, 0.0, 0.0),
            Some(Modal::job(ModalTarget::All))
        );
        assert!(matches!(
            Modal::from_setup_hit(SetupHit::LeftKey(2), 100.0, 100.0),
            Some(Modal::Rebind {
                player: 2,
                slot: KeySlot::Left,
                ..
            })
        ));
        assert!(matches!(
            Modal::from_setup_hit(SetupHit::FromSpeed, 100.0, 100.0),
            Some(Modal::Speed {
                target: SpeedTarget::From,
                ..
            })
        ));
        assert_eq!(Modal::from_setup_hit(SetupHit::Back, 0.0, 0.0), None);
        assert_eq!(Modal::from_setup_hit(SetupHit::Bonus, 0.0, 0.0), None);
    }

    #[test]
    fn choices_apply_to_settings() {
        let mut settings = Settings::default();

        assert!(
            ModalChoice::PlayerKind(ModalTarget::Player(3), PlayerKind::Human).apply(&mut settings)
        );
        assert_eq!(settings.players[3].kind, PlayerKind::Human);
        assert_eq!(settings.players[2].kind, PlayerKind::Off);

        assert!(ModalChoice::Job(ModalTarget::All, Job::Random).apply(&mut settings));
        assert!(settings.players.iter().all(|player| player.job == 0xff));

        assert!(ModalChoice::Speed(SpeedTarget::To, 9).apply(&mut settings));
        assert_eq!(settings.to_speed_index, 9);
        assert!(!ModalChoice::Cancel.apply(&mut settings));
    }
}
