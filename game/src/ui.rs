//! Menu / setup screen layout using the original pre-rendered label textures.
//!
//! Coordinates and label sizes come from `analysis/specs/ui_state_machine.md`
//! and `menu_items.dat`. The original does not use a VCL UI: every menu entry
//! is a textured sprite laid out in 640x480 coordinates.

use std::collections::HashMap;

use macroquad::prelude::{draw_rectangle, Color, WHITE};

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
    if let Some((w, h)) = sizes.get(name) {
        if font.draw_label_sized(name, x, y, w * scale, h * scale, color) {
            return true;
        }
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
        label(font, sizes, name, cx - w * scale * 0.5, cy - h * scale * 0.5, scale, color)
    } else {
        label(font, sizes, name, cx, cy, scale, color)
    }
}

pub fn item_rect(sizes: &LabelSizes, name: &str, x: f32, y: f32, scale: f32) -> (f32, f32, f32, f32) {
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
            (MenuAction::Deathmatch, "deathmatch", 270.0, 160.0, 115.0, 16.0, 1.2),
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
            .find(|(_, _, x, y, w, h, s)| {
                hit((*x, *y, *w * *s, *h * *s), mx, my)
            })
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
            (MenuAction::TeamDeathmatch, "team_deathmatch", 270.0, 190.0, 1.2),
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
            label(
                font,
                sizes,
                PLAYER_SWATCHES[i],
                7.0,
                y + 2.0,
                0.9,
                WHITE,
            );
            // Team digit + c.
            label(font, sizes, &format!("{}c", p.team.clamp(1, 4)), 84.0, y, 1.1, CYAN);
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
        s(if settings.show_game_number { "show" } else { "hide" }, 520.0, 375.0);
        s("game_time", 26.0, 390.0);
        s(if settings.show_game_time { "show" } else { "hide" }, 200.0, 391.0);
        s("real_time", 340.0, 390.0);
        s(if settings.show_real_time { "show" } else { "hide" }, 520.0, 391.0);
        s("score", 26.0, 406.0);
        s(if settings.show_score { "show" } else { "hide" }, 200.0, 407.0);
        s("positions", 340.0, 406.0);
        s(if settings.show_positions { "show" } else { "surprise" }, 520.0, 407.0);
        s("background_effect", 26.0, 430.0);
        s(if settings.background_effect { "on" } else { "off" }, 230.0, 431.0);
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

pub fn about(font: &Font, sizes: &LabelSizes, assets: &Assets) {
    draw_rectangle(60.0, 26.0, 520.0, 344.0, Color::new(0.0, 0.0, 0.0, 1.0));
    if let Some(entry) = assets.find("items", "about_pic_sa") {
        if let Some(sprite) = assets.get(entry) {
            macroquad::prelude::draw_texture_ex(
                &sprite.texture,
                64.0,
                30.0,
                WHITE,
                macroquad::prelude::DrawTextureParams {
                    dest_size: Some(macroquad::prelude::Vec2::new(512.0, 336.0)),
                    ..Default::default()
                },
            );
        }
    } else {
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
