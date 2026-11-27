//! Application shell and screen state machine.
//!
//! Menus use the original pre-rendered label textures; gameplay uses the
//! 608x408 raster simulation in `sim`.

use std::path::PathBuf;

use anyhow::{Context, Result};
use macroquad::prelude::{
    clear_background, draw_rectangle, draw_rectangle_lines, get_frame_time, is_mouse_button_pressed,
    mouse_position, screen_height, screen_width, Color, MouseButton, Rect, Vec2, BLACK, WHITE,
};

use crate::assets::{AssetEntry, Assets};
use crate::audio::AudioEngine;
use crate::config;
use crate::dat::DatBundle;
use crate::font::Font;
use crate::keymap;
use crate::render::GameView;
use crate::sim::settings::{self, Job, PlayerKind, Settings, GAME_COUNT_OPTIONS, SPEED_OPTIONS};
use crate::sim::{Game, InputSnapshot, MatchMode, Phase};
use crate::ui::{self, LabelSizes, MainMenu, MenuAction, SetupHit, SetupScreen};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum Screen {
    MainMenu,
    Setup,
    About,
    Match,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum KeySlot {
    Left,
    Right,
    Fire,
}

pub struct App {
    assets: Assets,
    font: Font,
    sizes: LabelSizes,
    data: DatBundle,
    audio: AudioEngine,

    settings: Settings,
    game: Game,
    view: GameView,
    menu: MainMenu,
    setup: SetupScreen,

    screen: Screen,
    snap: InputSnapshot,
    mouse_x: f32,
    mouse_y: f32,
    clicked: bool,

    quit: bool,
    warning: Option<&'static str>,
    warning_timer: f64,
    rebind: Option<(usize, KeySlot)>,
    last_countdown: Option<u8>,
    last_ready: [bool; 12],
    logo_entry: Option<AssetEntry>,
    death_entry: Option<AssetEntry>,
    about_entry: Option<AssetEntry>,
}

const MARQUEE: &str = "WELCOME TO WURMIEMANIA THE ULTIMATE WORMS DEATHMATCH EXPERIENCE     CLICK THE SETUP MENU ITEM TO PREPARE YOUR WORMS     CLICK ONE OF THE DEATHMATCH MENU ITEMS TO START THE GAME     GOOD LUCK";

impl App {
    pub fn new() -> Result<Self> {
        if !config::assets_prepared() {
            anyhow::bail!(
                "assets/manifest.ron not found under {}; run `cargo run --bin prepare_assets` from game/",
                config::assets_root().display()
            );
        }

        let assets = Assets::load().context("loading asset manifest")?;
        let font = Font::load(assets.manifest()).context("loading bitmap font")?;
        let sizes = LabelSizes::from_dat(&DatBundle::load(&config::original_root().join("dat"))
            .context("loading DAT files")?);
        let data = DatBundle::load(&config::original_root().join("dat"))
            .context("loading DAT files")?;

        let settings = settings::load_user_or_shipped();
        let game = Game::new(settings);
        let view = GameView::new();

        let audio_requested = std::env::var("WURMIEMANIA_AUDIO")
            .map(|value| value != "0" && !value.eq_ignore_ascii_case("false"))
            .unwrap_or(true);
        let audio = AudioEngine::try_new(audio_requested);

        let mut assets = assets;
        let logo_entry = assets.manifest().find("gfx", "wurmiemania").cloned();
        let death_entry = assets.manifest().find("gfx", "rip").cloned();
        let about_entry = assets.manifest().find("items", "about_pic_sa").cloned();
        for entry in [&logo_entry, &death_entry, &about_entry].into_iter().flatten() {
            if let Err(err) = assets.ensure_loaded(entry) {
                eprintln!("could not load {}: {err:#}", entry.name);
            }
        }

        Ok(Self {
            assets,
            font,
            sizes,
            data,
            audio,
            settings,
            game,
            view,
            menu: MainMenu::new(),
            setup: SetupScreen::new(),
            screen: Screen::MainMenu,
            snap: InputSnapshot::default(),
            mouse_x: 0.0,
            mouse_y: 0.0,
            clicked: false,
            quit: false,
            warning: None,
            warning_timer: 0.0,
            rebind: None,
            last_countdown: None,
            last_ready: [false; 12],
            logo_entry,
            death_entry,
            about_entry,
        })
    }

    pub fn should_quit(&self) -> bool {
        self.quit
    }

    pub fn tick(&mut self) {
        let dt = get_frame_time().min(0.05) as f64;
        self.snap = keymap::poll_snapshot();
        (self.mouse_x, self.mouse_y) = logical_mouse();
        self.snap.mouse_x = self.mouse_x;
        self.snap.mouse_y = self.mouse_y;
        self.clicked = is_mouse_button_pressed(MouseButton::Left);
        self.snap.mouse_clicked = self.clicked;
        self.warning_timer = (self.warning_timer - dt).max(0.0);
        if self.warning_timer == 0.0 {
            self.warning = None;
        }

        match self.screen {
            Screen::MainMenu => self.tick_main_menu(),
            Screen::Setup => self.tick_setup(),
            Screen::About => {
                if self.clicked || self.snap.key_pressed(27) {
                    self.screen = Screen::MainMenu;
                    self.sound("menuclick.mp3");
                }
            }
            Screen::Match => self.tick_match(dt),
        }

        if self.snap.key_pressed(27) && self.screen == Screen::Match {
            // Original in-game abort returns to the main menu (state 4).
            self.screen = Screen::MainMenu;
            self.game.phase = Phase::MainMenu;
            self.sound("menuclick.mp3");
        }

        if self.screen == Screen::Match {
            self.view.update(&self.game, dt);
        }
    }

    fn tick_main_menu(&mut self) {
        self.menu.hover(self.mouse_x, self.mouse_y);
        if !self.clicked {
            return;
        }
        match self.menu.click() {
            Some(MenuAction::Deathmatch) => {
                if self.settings.active_count() < 2 {
                    self.warning = Some("select_more_players");
                    self.warning_timer = 2.0;
                    self.speech("s_neplayers.mp3");
                } else {
                    self.sound("menuclick.mp3");
                    self.game.set_settings(self.settings);
                    self.game.start_match(MatchMode::Deathmatch);
                    self.screen = Screen::Match;
                    self.last_countdown = None;
                }
            }
            Some(MenuAction::TeamDeathmatch) => {
                if self.settings.active_team_count() < 2 {
                    self.warning = Some("select_more_teams");
                    self.warning_timer = 2.0;
                    self.speech("s_neteams.mp3");
                } else {
                    self.sound("menuclick.mp3");
                    self.game.set_settings(self.settings);
                    self.game.start_match(MatchMode::TeamDeathmatch);
                    self.screen = Screen::Match;
                    self.last_countdown = None;
                }
            }
            Some(MenuAction::Setup) => {
                self.sound("menuclick.mp3");
                self.settings = settings::load_user_or_shipped();
                self.screen = Screen::Setup;
            }
            Some(MenuAction::About) => {
                self.sound("menuclick.mp3");
                self.screen = Screen::About;
            }
            Some(MenuAction::Quit) => {
                self.sound("menuclick.mp3");
                self.quit = true;
            }
            None => {}
        }
    }

    fn tick_setup(&mut self) {
        self.setup.hover(self.mouse_x, self.mouse_y);

        if let Some((player, slot)) = self.rebind {
            if self.snap.key_pressed(27) {
                self.rebind = None;
                return;
            }
            if let Some(vk) = keymap::first_pressed(&self.snap) {
                match slot {
                    KeySlot::Left => self.settings.players[player].key_left = vk,
                    KeySlot::Right => self.settings.players[player].key_right = vk,
                    KeySlot::Fire => self.settings.players[player].key_fire = vk,
                }
                self.rebind = None;
                self.sound("key.mp3");
                self.save_settings();
            }
            return;
        }

        if self.snap.key_pressed(27) {
            self.save_settings();
            self.screen = Screen::MainMenu;
            self.sound("menuclick.mp3");
            return;
        }

        if !self.clicked {
            return;
        }
        let Some(hit) = self.setup.click() else {
            return;
        };
        let mut changed = true;
        match hit {
            SetupHit::Back => {
                self.save_settings();
                self.screen = Screen::MainMenu;
                self.sound("menuclick.mp3");
                return;
            }
            SetupHit::AllActive => {
                let next = self.settings.players[0].kind.cycle();
                for player in &mut self.settings.players {
                    if player.kind.is_active() {
                        player.kind = next;
                    }
                }
            }
            SetupHit::AllJobs => {
                let next = ui::cycle_job(self.settings.players[0].job);
                for player in &mut self.settings.players {
                    if player.kind.is_active() {
                        player.job = next;
                    }
                }
            }
            SetupHit::Active(i) => {
                self.settings.players[i].kind = self.settings.players[i].kind.cycle();
            }
            SetupHit::Team(i) => {
                self.settings.players[i].team = ui::cycle_team(self.settings.players[i].team);
            }
            SetupHit::Job(i) => {
                self.settings.players[i].job = ui::cycle_job(self.settings.players[i].job);
            }
            SetupHit::LeftKey(i) => {
                self.rebind = Some((i, KeySlot::Left));
                changed = false;
            }
            SetupHit::RightKey(i) => {
                self.rebind = Some((i, KeySlot::Right));
                changed = false;
            }
            SetupHit::FireKey(i) => {
                self.rebind = Some((i, KeySlot::Fire));
                changed = false;
            }
            SetupHit::Bonus => {
                self.settings.bonuses = !self.settings.bonuses;
                self.toggle_sound(self.settings.bonuses);
            }
            SetupHit::SpeedMode => {
                self.settings.constant_speed = !self.settings.constant_speed;
                self.sound("menuclick.mp3");
            }
            SetupHit::StartPosition => {
                self.settings.start_position = (self.settings.start_position + 1) % 6;
                self.sound("menuclick.mp3");
            }
            SetupHit::Games => {
                self.settings.game_count_index =
                    ui::cycle_games_index(self.settings.game_count_index);
                self.sound("menuclick.mp3");
            }
            SetupHit::GameNumberFlag => {
                self.settings.show_game_number = !self.settings.show_game_number;
                self.sound("menuclick.mp3");
            }
            SetupHit::GameTimeFlag => {
                self.settings.show_game_time = !self.settings.show_game_time;
                self.sound("menuclick.mp3");
            }
            SetupHit::RealTimeFlag => {
                self.settings.show_real_time = !self.settings.show_real_time;
                self.sound("menuclick.mp3");
            }
            SetupHit::ScoreFlag => {
                self.settings.show_score = !self.settings.show_score;
                self.sound("menuclick.mp3");
            }
            SetupHit::PositionsFlag => {
                self.settings.show_positions = !self.settings.show_positions;
                self.sound("menuclick.mp3");
            }
            SetupHit::Background => {
                self.settings.background_effect = !self.settings.background_effect;
                self.toggle_sound(self.settings.background_effect);
            }
            SetupHit::Sounds => {
                self.settings.sounds = !self.settings.sounds;
                self.toggle_sound(self.settings.sounds);
            }
            SetupHit::Speech => {
                self.settings.speech = !self.settings.speech;
                self.toggle_sound(self.settings.speech);
            }
            SetupHit::Music => {
                self.settings.music = !self.settings.music;
                self.toggle_sound(self.settings.music);
            }
            SetupHit::Stereo => {
                self.settings.stereo_swap = !self.settings.stereo_swap;
                self.sound("menuclick.mp3");
            }
            SetupHit::ConstantSpeed => {
                self.settings.constant_speed_index =
                    ui::cycle_speed_index(self.settings.constant_speed_index);
                self.sound("menuclick.mp3");
            }
            SetupHit::FromSpeed => {
                self.settings.from_speed_index =
                    ui::cycle_speed_index(self.settings.from_speed_index);
                self.sound("menuclick.mp3");
            }
            SetupHit::ToSpeed => {
                self.settings.to_speed_index =
                    ui::cycle_speed_index(self.settings.to_speed_index);
                self.sound("menuclick.mp3");
            }
        }
        if changed {
            self.save_settings();
        }
    }

    fn tick_match(&mut self, dt: f64) {
        // Countdown sounds are triggered on state transitions.
        if let Phase::Countdown { index } = self.game.phase {
            if self.last_countdown != Some(index) {
                self.last_countdown = Some(index);
                match index {
                    0 => self.speech("s_3.mp3"),
                    1 => self.speech("s_2.mp3"),
                    2 => self.speech("s_1.mp3"),
                    3 => self.speech("s_fight.mp3"),
                    _ => {}
                }
            }
        }

        self.game.update(dt, &self.snap);

        for i in 0..12 {
            if self.game.ready[i] && !self.last_ready[i] {
                self.sound("key.mp3");
            }
            self.last_ready[i] = self.game.ready[i];
        }

        // Round-over screens are clickable.
        if matches!(self.game.phase, Phase::RoundOver | Phase::MatchOver) && self.clicked {
            if hit_rect(350.0, 350.0, 97.0, 15.0, self.mouse_x, self.mouse_y)
                || hit_rect(380.0, 370.0, 97.0, 15.0, self.mouse_x, self.mouse_y)
            {
                self.screen = Screen::MainMenu;
                self.game.phase = Phase::MainMenu;
                self.sound("menuclick.mp3");
            } else if hit_rect(350.0, 370.0, 118.0, 18.0, self.mouse_x, self.mouse_y)
                || hit_rect(380.0, 390.0, 118.0, 18.0, self.mouse_x, self.mouse_y)
            {
                self.quit = true;
            }
        }
    }

    pub fn draw(&self) {
        clear_background(BLACK);
        match self.screen {
            Screen::MainMenu => {
                self.menu.draw(
                    &self.font,
                    &self.sizes,
                    &self.assets,
                    macroquad::prelude::get_time(),
                    MARQUEE,
                    self.warning,
                );
                if let Some(sprite) = &self.logo_entry {
                    if let Some(sprite) = self.assets.get(sprite) {
                        let _ = sprite;
                    }
                }
            }
            Screen::Setup => {
                self.setup.draw(
                    &self.settings,
                    &self.font,
                    &self.sizes,
                    &self.assets,
                    |vk| keymap::key_name(vk, &self.data.keys),
                );
                if let Some((i, slot)) = self.rebind {
                    let text = match slot {
                        KeySlot::Left => "LEFT KEY",
                        KeySlot::Right => "RIGHT KEY",
                        KeySlot::Fire => "FIRE KEY",
                    };
                    self.font.draw_text(
                        &format!("PLAYER {}: PRESS A KEY FOR {}", i + 1, text),
                        140.0,
                        220.0,
                        0.6,
                        ui::YELLOW,
                    );
                }
            }
            Screen::About => {
                ui::about(&self.font, &self.sizes, &self.assets);
            }
            Screen::Match => {
                self.view.draw(&self.game);
                self.draw_hud();
            }
        }
    }

    fn draw_hud(&self) {
        let font = &self.font;
        let sizes = &self.sizes;
        let game = &self.game;
        let s = 0.8;

        if game.settings.show_game_number {
            ui::label(font, sizes, "game_number", 128.0, 4.0, s, WHITE);
            draw_number(font, sizes, game.remaining_games as i64, 260.0, 20.0, 12.0);
        }
        if game.settings.show_game_time {
            ui::label(font, sizes, "game_time", 340.0, 4.0, s, WHITE);
            draw_number(font, sizes, game.game_time as i64, 450.0, 20.0, 12.0);
        }
        if game.settings.show_real_time {
            ui::label(font, sizes, "real_time", 496.0, 4.0, s, WHITE);
            let now = time_of_day();
            let text = format!("{:02}:{:02}", now.0, now.1);
            let mut x = 596.0;
            for ch in text.chars() {
                if ch == ':' {
                    ui::label(font, sizes, "dvojbodka", 611.0, 20.0, 1.0, WHITE);
                } else {
                    ui::label(font, sizes, &ch.to_string(), x, 20.0, 1.0, WHITE);
                    x += 12.0;
                }
            }
        }
        if game.settings.show_score {
            ui::label(font, sizes, "score", 128.0, 22.0, s, WHITE);
            self.draw_scoreboard();
        }

        // Countdown / round messages.
        match game.phase {
            Phase::Countdown { index } => {
                let name = match index {
                    0 => "3",
                    1 => "2",
                    2 => "1",
                    _ => "go",
                };
                ui::label(font, sizes, name, 287.0, 223.0, 2.0, WHITE);
            }
            Phase::RoundOver => {
                self.draw_round_over();
            }
            Phase::MatchOver => {
                ui::label(font, sizes, "congratulations", 230.0, 100.0, 1.3, WHITE);
                ui::label(font, sizes, "main_menu", 380.0, 370.0, 1.1, WHITE);
                ui::label(font, sizes, "exit_program", 380.0, 390.0, 1.1, WHITE);
            }
            _ => {}
        }
    }

    fn draw_scoreboard(&self) {
        let game = &self.game;
        if game.mode == MatchMode::Deathmatch {
            let mut order: Vec<usize> = game.active_indices();
            order.sort_by_key(|&i| std::cmp::Reverse(game.scores[i]));
            for (rank, &player) in order.iter().enumerate() {
                let x = 190.0 + 37.0 * rank as f32;
                ui::label(
                    &self.font,
                    &self.sizes,
                    &(player + 1).to_string(),
                    x,
                    28.0,
                    1.0,
                    Color::new(
                        game.worms[player].color[0] as f32 / 255.0,
                        game.worms[player].color[1] as f32 / 255.0,
                        game.worms[player].color[2] as f32 / 255.0,
                        1.0,
                    ),
                );
                draw_number(&self.font, &self.sizes, game.scores[player] as i64, x + 5.0, 48.0, 16.0);
            }
        } else {
            for team in 1..=4u8 {
                if !game.settings.players.iter().any(|p| p.kind.is_active() && p.team == team) {
                    continue;
                }
                let idx = (team - 1) as usize;
                let x = 210.0 + 87.0 * idx as f32;
                ui::label(&self.font, &self.sizes, "team", x, 35.0, 1.0, WHITE);
                ui::label(
                    &self.font,
                    &self.sizes,
                    &format!("{}c", team),
                    x + 36.0,
                    38.0,
                    1.0,
                    WHITE,
                );
                draw_number(
                    &self.font,
                    &self.sizes,
                    game.team_scores[idx] as i64,
                    x - 12.0,
                    48.0,
                    16.0,
                );
            }
        }
    }

    fn draw_round_over(&self) {
        let game = &self.game;
        if let Some(result) = &game.last_result {
            if result.draw {
                ui::label(&self.font, &self.sizes, "draw_game", 265.0, 120.0, 1.2, WHITE);
            } else if let Some(winner) = result.winner {
                let color = game.worms[winner].color_t;
                let rgb = crate::sim::grid::tcolor_rgb(color);
                ui::label(
                    &self.font,
                    &self.sizes,
                    &format!(
                        "c{:02x}{:02x}{:02x}",
                        rgb[0], rgb[1], rgb[2]
                    ),
                    225.0,
                    117.0,
                    1.0,
                    WHITE,
                );
                ui::label(
                    &self.font,
                    &self.sizes,
                    "won_this_round",
                    260.0,
                    120.0,
                    1.2,
                    WHITE,
                );
            } else if let Some(team) = result.winner_team {
                ui::label(
                    &self.font,
                    &self.sizes,
                    &format!("{}c", team),
                    250.0,
                    117.0,
                    1.0,
                    WHITE,
                );
                ui::label(
                    &self.font,
                    &self.sizes,
                    "won_this_round",
                    290.0,
                    120.0,
                    1.2,
                    WHITE,
                );
            }
        }
        ui::label(&self.font, &self.sizes, "main_menu", 350.0, 350.0, 1.1, WHITE);
        ui::label(&self.font, &self.sizes, "exit_program", 350.0, 370.0, 1.1, WHITE);
        let pulse = 1.2 + 0.2 * (macroquad::prelude::get_time() * 6.0).sin().abs() as f32;
        ui::label(
            &self.font,
            &self.sizes,
            "hit_the_fire_button",
            205.0,
            200.0,
            pulse,
            ui::YELLOW,
        );

        for (i, player) in game.settings.players.iter().enumerate() {
            if !player.kind.is_active() {
                continue;
            }
            let (x, y) = match i {
                0..=3 => (30.0, 95.0 + 90.0 * i as f32),
                4..=7 => (539.0, 95.0 + 90.0 * (i - 4) as f32),
                _ => (148.0 + 90.0 * (i - 8) as f32, 440.0),
            };
            let is_ready = player.kind != PlayerKind::Human || game.ready[i];
            ui::label(
                &self.font,
                &self.sizes,
                if is_ready { "ready" } else { "waiting" },
                x,
                y,
                1.0,
                WHITE,
            );
        }
    }

    fn save_settings(&self) {
        if let Err(err) = self.settings.save(&settings::user_config_path()) {
            eprintln!("could not save settings: {err:#}");
        }
    }

    fn sound(&mut self, file: &str) {
        if self.settings.sounds {
            self.audio
                .play_sound(&config::original_root().join("snd"), file);
        }
    }

    fn speech(&mut self, file: &str) {
        if self.settings.speech {
            self.audio
                .play_sound(&config::original_root().join("snd"), file);
        }
    }

    fn toggle_sound(&mut self, on: bool) {
        self.sound(if on { "on.mp3" } else { "off.mp3" });
    }
}

fn hit_rect(x: f32, y: f32, w: f32, h: f32, mx: f32, my: f32) -> bool {
    mx > x && mx < x + w && my > y && my < y + h
}

fn logical_mouse() -> (f32, f32) {
    let (mx, my) = mouse_position();
    let scale = (screen_width() / config::FRAME_WIDTH as f32)
        .min(screen_height() / config::FRAME_HEIGHT as f32);
    let width = config::FRAME_WIDTH as f32 * scale;
    let height = config::FRAME_HEIGHT as f32 * scale;
    let ox = (screen_width() - width) * 0.5;
    let oy = (screen_height() - height) * 0.5;
    ((mx - ox) / scale, (my - oy) / scale)
}

fn time_of_day() -> (u32, u32) {
    // The original displays local wall-clock HH:MM.
    #[cfg(unix)]
    unsafe {
        let mut now: libc::time_t = 0;
        libc::time(&mut now);
        let mut tm: libc::tm = std::mem::zeroed();
        if libc::localtime_r(&now, &mut tm).is_null() {
            return (0, 0);
        }
        (tm.tm_hour as u32, tm.tm_min as u32)
    }
    #[cfg(not(unix))]
    {
        let secs = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH)
            .map(|d| d.as_secs())
            .unwrap_or(0);
        (((secs / 3600) % 24) as u32, ((secs / 60) % 60) as u32)
    }
}

fn draw_number(font: &Font, sizes: &LabelSizes, value: i64, right_x: f32, y: f32, step: f32) {
    let text = value.to_string();
    let mut x = right_x - step * (text.len() as f32 - 1.0);
    for ch in text.chars() {
        ui::label(font, sizes, &ch.to_string(), x, y, 1.0, WHITE);
        x += step;
    }
}

/// Clear the logical 640x480 frame. Called by the main loop before drawing.
pub fn clear_frame() {
    clear_background(BLACK);
}

/// Unused helper reserved for the debug browser / future overlays.
pub fn draw_border(rect: Rect, color: Color) {
    draw_rectangle(rect.x, rect.y, rect.w, rect.h, color);
    draw_rectangle_lines(rect.x, rect.y, rect.w, rect.h, 1.0, color);
    let _ = (Vec2::ZERO, Job::None, GAME_COUNT_OPTIONS, SPEED_OPTIONS, PathBuf::new());
}
