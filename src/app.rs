//! Application shell and screen state machine.
//!
//! Menus use the original pre-rendered label textures; gameplay uses the
//! 608x408 raster simulation in `sim`.

use std::path::PathBuf;

use anyhow::{Context, Result};
use macroquad::prelude::{
    clear_background, draw_rectangle, draw_texture_ex, get_frame_time, is_mouse_button_pressed,
    mouse_position, screen_height, screen_width, Color, MouseButton, Rect, Vec2, BLACK, WHITE,
};

use crate::assets::{AssetEntry, Assets};
use crate::audio::{self, AudioEngine};
use crate::config;
use crate::dat::DatBundle;
use crate::firefx::{self, FireFx};
use crate::font::Font;
use crate::keyboard::{
    default_gamepad_controls, default_keyboard_controls, CapturedInput, DeviceKind, KeyboardManager,
};
use crate::keymap;
use crate::marquee::Marquee;
use crate::music::{MusicCmd, MusicEngine, MusicSequencer, Track};
use crate::previews::PreviewAssets;
use crate::render::GameView;
use crate::sim::sandbox::SandboxSpeedTarget;
use crate::sim::settings::{
    self, CpuStyle, Job, PlayerKind, PlayerSetup, Settings, GAME_COUNT_OPTIONS, MAX_TEAMS,
    SPEED_OPTIONS,
};
use crate::sim::{Game, InputSnapshot, MatchMode, Phase, MAX_PLAYERS};
use crate::ui::{self, KeySlot, LabelSizes, MainMenu, MenuAction, SetupHit, SetupScreen};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum Screen {
    MainMenu,
    Setup,
    /// Auto-join: everybody presses their keys, the game deduces the setup.
    Join,
    About,
    Match,
}

/// Clickable items on the round-over / match-over screens. The original adds
/// them as ordinary menu items, so they use the same hover animation.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
enum ResultButton {
    Setup,
    MainMenu,
    ExitProgram,
}

/// Port-only text buttons (pause overlay, auto-join). They are drawn and
/// hit-tested exactly like the original's menu items: a bare label whose hit
/// box is the label itself, growing on hover via [`ui::HoverState`].
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
enum PortButton {
    PauseResume,
    PauseSetup,
    PauseAbort,
    SetupJoin,
    JoinApply,
    JoinCancel,
    JoinSkip(usize),
    JoinUp(usize),
    JoinDown(usize),
    JoinFlip(usize),
    JoinRemove(usize),
}

struct PortBtn {
    id: PortButton,
    /// Shipped label name when `named`, else free text.
    text: String,
    named: bool,
    /// Centre of the label, in frame pixels.
    cx: f32,
    cy: f32,
    /// Label scale at rest (the hover animation multiplies it).
    scale: f32,
    color: Color,
}

pub struct App {
    assets: Assets,
    font: Font,
    sizes: LabelSizes,
    data: DatBundle,
    audio: AudioEngine,
    music: MusicEngine,
    music_seq: MusicSequencer,
    /// Seconds until the next automatic "random track" request is allowed.
    music_retry: f64,

    settings: Settings,
    config_path: std::path::PathBuf,
    game: Game,
    view: GameView,
    previews: PreviewAssets,
    /// Additive-blend material for the infernal fire fans (`None` falls back
    /// to normal alpha blending if the material cannot be built).
    fire_material: Option<macroquad::prelude::Material>,
    /// Two `TGLFireFXManager` equivalents per worm: A (red) and B (green).
    fire: Vec<[FireFx; 2]>,
    menu: MainMenu,
    marquee: Marquee,
    setup: SetupScreen,
    modal: Option<ui::Modal>,
    /// Setup rebind chain: left, then fire, then right, without reopening.
    /// Where Setup returns to: the main menu, or the round-over screen when
    /// it was opened between rounds.
    setup_return: Screen,
    /// Player setups when Setup was opened between rounds, to find the edits.
    setup_snapshot: [PlayerSetup; MAX_PLAYERS],
    join: Option<crate::join::JoinSession>,
    /// Setup: the player whose controls move to the next device that is used.
    transfer_player: Option<usize>,
    quick_bind: bool,
    quick_bind_device: Option<u32>,

    screen: Screen,
    snap: InputSnapshot,
    keyboards: KeyboardManager,
    mouse_x: f32,
    mouse_y: f32,
    clicked: bool,

    quit: bool,
    /// Two-step in-match abort. A single Escape only asks for confirmation so
    /// an accidental key press cannot throw away a long match.
    abort_confirm: bool,
    warning: Option<&'static str>,
    warning_timer: f64,
    modal_anim: ui::HoverState<ui::ModalChoice>,
    result_anim: ui::HoverState<ResultButton>,
    port_anim: ui::HoverState<PortButton>,
    port_hover: Option<PortButton>,
    last_countdown: Option<u8>,
    last_phase: Phase,
    /// Seconds since the round-over screen was entered (state 8 timestamp).
    round_over_time: f64,
    last_ready: [bool; MAX_PLAYERS],
    /// `s_welcome.mp3` is queued once, 0.35 s after the first menu frame
    /// (`ProcessGamestate, Unit1.pas 4722-4724`; delay constant `0x8aab68`).
    welcome_pending: bool,
    welcome_deadline: Option<f64>,
    /// `crowd.mp3` fires once, 4 s after the final round (0.1 s when speech is
    /// disabled) (`ProcessGamestate, Unit1.pas 4192-4198`, `ProcessGamestate, Unit1.pas 4358-4360`).
    crowd_pending: bool,
    /// `s_winner.mp3` is held back this long so it does not start on top of
    /// the last death sounds (port tweak; the original speaks at once).
    winner_speech_pending: bool,
    crowd_delay: f64,
    match_over_time: f64,
}

// Fixed Windows virtual-key codes for the sandbox debug hotkeys. Letters and
// digits map to their ASCII values; Tab and Escape use the Windows codes.
/// Seconds between the match ending and the winner speech (the 2.9 s clip
/// still ends before `crowd.mp3` at 4 s).
const WINNER_SPEECH_DELAY: f64 = 1.0;
const VK_TAB: u8 = 9;
const VK_Q: u8 = b'Q';
const VK_E: u8 = b'E';
const VK_M: u8 = b'M';
const VK_F: u8 = b'F';
const VK_R: u8 = b'R';
const VK_T: u8 = b'T';
const VK_1: u8 = b'1';
const VK_2: u8 = b'2';
const VK_3: u8 = b'3';
const VK_4: u8 = b'4';
const VK_5: u8 = b'5';
const VK_6: u8 = b'6';

/// The SourceForge/GLScene credit image at the bottom right of the main menu
/// (also visible on the About screen). Clicking it opens the sandbox test
/// level: x, y, w, h in logical pixels (`menu_items.dat`: 116x48).
const SANDBOX_LOGO: (f32, f32, f32, f32) = (480.0, 420.0, 116.0, 48.0);

impl App {
    /// Jump straight to the setup screen (used by the screenshot hook in
    /// `main.rs`; see `WURMIEMANIA_SCREENSHOT`).
    pub fn debug_open_setup(&mut self) {
        self.screen = Screen::Setup;
    }

    /// Screenshot hook: the join screen with two ready rows and one pending.
    pub fn debug_open_join(&mut self) {
        let mut session = crate::join::JoinSession::new();
        for (id, keys) in [
            (1u32, [65u8, 83, 68]),
            (1, [105, 102, 99]),
            (2, [40, 38, 16]),
        ] {
            for _ in 0..3 {
                for key in keys {
                    session.record(id, "Acme USB Keyboard", DeviceKind::Keyboard, key);
                }
            }
        }
        session.record(3, "Other Keyboard", DeviceKind::Keyboard, 74);
        session.toggle_skip(3);
        self.join = Some(session);
        self.screen = Screen::Join;
    }

    pub fn debug_open_about(&mut self) {
        self.screen = Screen::About;
    }

    /// Screenshot hook: the pause overlay over a running match.
    pub fn debug_open_pause(&mut self) {
        self.debug_open_match();
        self.abort_confirm = true;
    }

    /// Screenshot hook: a deathmatch between CPU players, already running.
    pub fn debug_open_match(&mut self) {
        for (i, player) in self.settings.players.iter_mut().take(6).enumerate() {
            player.kind = PlayerKind::CpuIq10;
            player.team = i as u8 + 1;
        }
        self.game.set_settings(self.settings);
        self.game.start_match(MatchMode::Deathmatch);
        self.screen = Screen::Match;
    }

    /// Enter the sandbox test level (`--sandbox`, F9 on the main menu, or a
    /// click on the SourceForge image on the main menu / About screen).
    pub fn start_sandbox(&mut self) {
        self.game.set_settings(self.settings);
        self.game.start_sandbox();
        self.screen = Screen::Match;
        self.last_countdown = None;
        self.last_phase = self.game.phase;
        self.start_match_music();
    }

    /// Apply one captured keyboard/gamepad edge to a player's controls. When
    /// the device kind changes, the other two controls are reset to sensible
    /// defaults for that device.
    fn apply_captured_binding(&mut self, player: usize, slot: KeySlot, captured: CapturedInput) {
        let current = self.settings.players[player];
        let previous_kind = if let Some(device) = self.keyboards.device(current.keyboard_id()) {
            device.kind
        } else if current.input_is_gamepad() {
            DeviceKind::Gamepad
        } else {
            DeviceKind::Keyboard
        };
        let per_keyboard = self.settings.per_keyboard;
        let setup = &mut self.settings.players[player];
        if captured.kind == DeviceKind::Gamepad && previous_kind != DeviceKind::Gamepad {
            let (left, right, fire) = default_gamepad_controls();
            setup.key_left = left;
            setup.key_right = right;
            setup.key_fire = fire;
        } else if captured.kind == DeviceKind::Keyboard && previous_kind == DeviceKind::Gamepad {
            let (left, right, fire) = default_keyboard_controls();
            setup.key_left = left;
            setup.key_right = right;
            setup.key_fire = fire;
        }
        match slot {
            KeySlot::Left => setup.key_left = captured.code,
            KeySlot::Right => setup.key_right = captured.code,
            KeySlot::Fire => setup.key_fire = captured.code,
        }
        setup.set_input_is_gamepad(captured.kind == DeviceKind::Gamepad);
        let tag = self
            .keyboards
            .device(captured.device)
            .map_or(0, |device| crate::keyboard::name_tag(&device.name));
        let setup = &mut self.settings.players[player];
        setup.set_device_name_tag(tag);
        setup.set_keyboard_id(if per_keyboard || captured.kind == DeviceKind::Gamepad {
            captured.device
        } else {
            0
        });
    }

    /// Hand a player's controls to the device that just produced `captured`.
    /// The key bindings stay as they are, so the same keys now work on the
    /// other keyboard; across device kinds they reset to that kind's defaults.
    fn transfer_controls(&mut self, player: usize, captured: CapturedInput) {
        let current = self.settings.players[player];
        let was_pad = current.input_is_gamepad();
        let is_pad = captured.kind == DeviceKind::Gamepad;
        let tag = self
            .keyboards
            .device(captured.device)
            .map_or(0, |device| crate::keyboard::name_tag(&device.name));
        let setup = &mut self.settings.players[player];
        if was_pad != is_pad {
            let (left, right, fire) = if is_pad {
                default_gamepad_controls()
            } else {
                default_keyboard_controls()
            };
            setup.key_left = left;
            setup.key_right = right;
            setup.key_fire = fire;
        }
        setup.set_input_is_gamepad(is_pad);
        setup.set_keyboard_id(captured.device);
        setup.set_device_name_tag(tag);
        self.settings.per_keyboard = true;
    }

    fn capture_setup_input(&self) -> Option<CapturedInput> {
        self.keyboards.first_captured().or_else(|| {
            keymap::first_pressed(&self.snap).map(|vk| CapturedInput {
                device: 0,
                kind: DeviceKind::Keyboard,
                code: vk,
            })
        })
    }

    /// Sandbox hotkeys: Tab worm, Q/E job, M mana, F all-move, R reset,
    /// T respawn in place.
    ///
    /// The six speed keys are constant debug bindings on the number row, not
    /// player 1's configured controls: 1/2 self, 3/4 others, 5/6 all.
    fn sandbox_keys(&mut self) {
        if !self.game.in_sandbox() {
            return;
        }
        if self.snap.key_pressed(VK_TAB) {
            self.game.sandbox_next_worm();
        }
        if self.snap.key_pressed(VK_Q) {
            self.game.sandbox_cycle_job(-1);
        }
        if self.snap.key_pressed(VK_E) {
            self.game.sandbox_cycle_job(1);
        }
        if self.snap.key_pressed(VK_M) {
            self.game.sandbox_toggle_mana();
        }
        if self.snap.key_pressed(VK_F) {
            self.game.sandbox_toggle_all_move();
        }
        if self.snap.key_pressed(VK_R) {
            self.game.sandbox_reset();
        }
        if self.snap.key_pressed(VK_T) {
            self.game.sandbox_respawn_here();
        }
        if self.snap.key_pressed(VK_1) {
            self.game
                .sandbox_adjust_speed(SandboxSpeedTarget::SelfWorm, -1);
        }
        if self.snap.key_pressed(VK_2) {
            self.game
                .sandbox_adjust_speed(SandboxSpeedTarget::SelfWorm, 1);
        }
        if self.snap.key_pressed(VK_3) {
            self.game
                .sandbox_adjust_speed(SandboxSpeedTarget::Others, -1);
        }
        if self.snap.key_pressed(VK_4) {
            self.game
                .sandbox_adjust_speed(SandboxSpeedTarget::Others, 1);
        }
        if self.snap.key_pressed(VK_5) {
            self.game.sandbox_adjust_speed(SandboxSpeedTarget::All, -1);
        }
        if self.snap.key_pressed(VK_6) {
            self.game.sandbox_adjust_speed(SandboxSpeedTarget::All, 1);
        }
    }

    fn draw_sandbox(&self) {
        let Some(sb) = &self.game.sandbox else { return };
        let ctl = &self.game.worms[sb.controlled];
        // Ring around the controlled worm's head.
        macroquad::prelude::draw_circle_lines(
            config::screen_x(ctl.x),
            config::screen_y(ctl.y),
            9.0,
            1.5,
            ui::YELLOW,
        );
        let top = config::PLAYFIELD_Y + config::PLAYFIELD_DRAW_HEIGHT - 44.0;
        // Stop one pixel short of the bottom edge so the white playfield border
        // stays visible below the status panel.
        draw_rectangle(
            config::PLAYFIELD_X,
            top,
            config::PLAYFIELD_DRAW_WIDTH,
            43.0,
            Color::new(0.0, 0.0, 0.0, 0.55),
        );
        let pct = |scale: f64| (scale * 100.0).round() as i32;
        let line1 = format!(
            "SANDBOX  WORM {}/{}  JOB {} - {}   MANA {}  OTHERS {}",
            sb.controlled + 1,
            crate::sim::sandbox::SANDBOX_WORMS,
            ctl.job as u8,
            crate::sim::sandbox::job_name(ctl.job).to_uppercase(),
            if sb.infinite_mana { "INF" } else { "NORMAL" },
            if sb.all_move { "MOVE" } else { "FROZEN" },
        );
        let line2 = "TAB WORM  Q/E JOB  M MANA  F OTHERS MOVE  R RESET  T RESPAWN  ESC ESC EXIT";
        let line3 = format!(
            "SPEED: SELF {}%   OTHERS {}%   1/2 SELF  3/4 OTHERS  5/6 ALL",
            pct(sb.speed_self),
            pct(sb.speed_others),
        );
        let x = config::PLAYFIELD_X + 6.0;
        self.font
            .draw_text_dyn(&line1, x, top + 2.0, 0.5, ui::YELLOW);
        self.font.draw_text_dyn(line2, x, top + 18.0, 0.42, WHITE);
        self.font.draw_text_dyn(&line3, x, top + 32.0, 0.4, WHITE);
    }

    pub fn new(config_path: Option<std::path::PathBuf>) -> Result<Self> {
        if !config::assets_prepared() {
            anyhow::bail!(
                "assets/manifest.ron not found under {}; run `cargo run --bin prepare_assets` from game/",
                config::assets_root().display()
            );
        }

        let assets = Assets::load().context("loading asset manifest")?;
        let font = Font::load(assets.manifest()).context("loading bitmap font")?;
        let data =
            DatBundle::load(&config::assets_root().join("dat")).context("loading DAT files")?;
        let sizes = LabelSizes::from_dat(&data);

        let requested = config_path.unwrap_or_else(settings::user_config_path);
        let settings = settings::load_user_or_shipped_with(Some(&requested));
        // Saving always writes TOML and never overwrites a legacy binary cfg.
        let config_path = settings::save_target(Some(&requested));
        let game = Game::new(settings);
        let mut view = GameView::new();
        let previews = PreviewAssets::load().context("loading ability previews")?;
        let keyboards = KeyboardManager::new();
        eprintln!("per-keyboard: {}", keyboards.status());
        let fire_material = make_fire_material();
        let fire = (0..MAX_PLAYERS)
            .map(|i| [FireFx::new(i as u32 * 2), FireFx::new(i as u32 * 2 + 1)])
            .collect();

        let audio_requested = std::env::var("WURMIEMANIA_AUDIO")
            .map(|value| value != "0" && !value.eq_ignore_ascii_case("false"))
            .unwrap_or(true);
        let mut audio = AudioEngine::try_new(audio_requested);
        let preloaded = audio.preload(&config::assets_root().join("snd"));
        let music = MusicEngine::try_new(audio_requested);
        eprintln!("audio: {} ({preloaded} effects preloaded)", audio.status());
        eprintln!("music: {}", music.status());

        let mut assets = assets;
        // The gameplay layer references sprites by original material name.
        // 307 small textures are cheap enough to keep resident, and this avoids
        // frame-time hitches when a bonus or projectile first appears.
        let gfx_entries: Vec<AssetEntry> = assets.manifest().gfx_entries().cloned().collect();
        for entry in gfx_entries {
            if let Err(err) = assets.ensure_loaded(&entry) {
                eprintln!("could not load {}: {err:#}", entry.name);
            }
        }

        if let Some(entry) = assets.find("gfx", "rip2") {
            if let Some(sprite) = assets.get(entry) {
                view.set_grave_icon(&sprite.texture.get_texture_data());
            }
        }

        let mut app = Self {
            assets,
            font,
            sizes,
            data,
            audio,
            music,
            music_seq: MusicSequencer::new(),
            music_retry: 0.0,
            settings,
            config_path,
            game,
            view,
            previews,
            fire_material,
            fire,
            menu: MainMenu::new(),
            marquee: Marquee::new(),
            setup: SetupScreen::new(),
            modal: None,
            setup_return: Screen::MainMenu,
            setup_snapshot: Settings::default().players,
            join: None,
            transfer_player: None,
            quick_bind: false,
            quick_bind_device: None,
            screen: Screen::MainMenu,
            snap: InputSnapshot::default(),
            keyboards,
            mouse_x: 0.0,
            mouse_y: 0.0,
            clicked: false,
            quit: false,
            abort_confirm: false,
            warning: None,
            warning_timer: 0.0,
            modal_anim: ui::HoverState::new(),
            result_anim: ui::HoverState::new(),
            port_anim: ui::HoverState::new(),
            port_hover: None,
            last_countdown: None,
            last_phase: Phase::MainMenu,
            round_over_time: 0.0,
            last_ready: [false; MAX_PLAYERS],
            welcome_pending: true,
            welcome_deadline: None,
            crowd_pending: false,
            winner_speech_pending: false,
            crowd_delay: 0.0,
            match_over_time: 0.0,
        };
        app.apply_volume();
        if settings.music {
            app.play_music("dlz-i1rm.xm");
        }
        Ok(app)
    }

    /// Apply the persisted master volume to both output engines. There is no
    /// hidden per-engine factor: one setup value controls effects and music.
    fn apply_volume(&mut self) {
        let master = self.settings.volume.min(100) as f32 / 100.0;
        self.audio.set_volume(master);
        self.music.set_volume(master);
    }

    pub fn should_quit(&self) -> bool {
        self.quit
    }

    pub fn tick(&mut self) {
        let dt = get_frame_time().min(0.05) as f64;
        self.update_music(dt);
        self.snap = keymap::poll_macroquad_snapshot();
        if self.keyboards.reclaim(&mut self.settings) {
            self.save_settings();
        }
        self.keyboards.poll(&mut self.snap, &self.settings);
        (self.mouse_x, self.mouse_y) = logical_mouse();
        self.snap.mouse_x = self.mouse_x;
        self.snap.mouse_y = self.mouse_y;
        self.clicked = is_mouse_button_pressed(MouseButton::Left);
        self.snap.mouse_clicked = self.clicked;
        let hovered = self.port_buttons().iter().find_map(|b| {
            let (x, y, w, h) = self.port_rect(b);
            hit_rect(x, y, w, h, self.mouse_x, self.mouse_y).then_some(b.id)
        });
        self.port_hover = hovered;
        self.port_anim.update(hovered, dt as f32);
        self.warning_timer = (self.warning_timer - dt).max(0.0);
        if self.warning_timer == 0.0 {
            self.warning = None;
        }

        // Escape during a match only pauses (people hit it by accident). The
        // match is dropped solely by clicking ABORT on the pause overlay. Only
        // a second Escape or the RESUME button resumes: stray keys and clicks
        // (alt+tab, refocusing the window) must not. The original aborts on
        // Escape immediately, but the user explicitly asked for this safety
        // deviation.
        if self.screen == Screen::Match && self.snap.key_pressed(27) {
            // A second Escape resumes; only the ABORT button (mouse) aborts.
            self.abort_confirm = !self.abort_confirm;
            self.sound("menuclick.mp3");
            return;
        }
        if self.abort_confirm {
            if self.screen != Screen::Match {
                self.abort_confirm = false;
            } else {
                // The pause never times out on its own: it ends only on Esc
                // (handled above) or a click on RESUME; ABORT drops the match.
                let clicked = if self.clicked { self.port_hover } else { None };
                if clicked == Some(PortButton::PauseAbort) {
                    self.abort_match();
                    return;
                }
                if self.snap.key_pressed(113) || clicked == Some(PortButton::PauseSetup) {
                    // Setup from the pause menu: keys swap at once, the
                    // roster changes from the next round.
                    self.abort_confirm = false;
                    self.open_setup_between_rounds();
                    return;
                }
                if clicked == Some(PortButton::PauseResume) {
                    self.abort_confirm = false;
                    self.sound("menuclick.mp3");
                    return;
                }
                // Stay paused: no other input resumes.
                return;
            }
        }

        if matches!(self.screen, Screen::MainMenu | Screen::About) {
            self.marquee.step(dt);
        }
        match self.screen {
            Screen::MainMenu => self.tick_main_menu(),
            Screen::Setup => self.tick_setup(),
            Screen::Join => self.tick_join(),
            Screen::About => {
                if self.snap.key_pressed(113) {
                    self.open_setup_from_menu();
                    self.play_music("dlz-i1rm.xm");
                } else if self.clicked
                    && hit_rect(
                        SANDBOX_LOGO.0,
                        SANDBOX_LOGO.1,
                        SANDBOX_LOGO.2,
                        SANDBOX_LOGO.3,
                        self.mouse_x,
                        self.mouse_y,
                    )
                {
                    // The SourceForge image opens the ability test level.
                    self.sound("menuclick.mp3");
                    self.start_sandbox();
                } else if self.clicked || self.snap.key_pressed(27) {
                    self.screen = Screen::MainMenu;
                    self.sound("menuclick.mp3");
                    self.play_music("dlz-i1rm.xm");
                }
            }
            Screen::Match => self.tick_match(dt),
        }

        if self.screen == Screen::Match {
            self.view.update(&self.game, dt);
        }
    }

    /// Entering state `0x28` rebuilds the menu and restarts the marquee.
    /// Open the auto-join screen (F3 or the Setup button).
    fn open_join(&mut self) {
        // Without per-keyboard devices (macOS, Windows, no evdev access) the
        // join screen listens to the merged keyboard instead: one keyboard,
        // as many players as fit on it.
        self.join = Some(crate::join::JoinSession::new());
        self.screen = Screen::Join;
        self.sound("menuclick.mp3");
    }

    fn tick_join(&mut self) {
        let Some(session) = self.join.as_mut() else {
            self.screen = Screen::Setup;
            return;
        };
        session.set_time(macroquad::prelude::get_time());
        for edge in self.keyboards.captured_edges() {
            let name = self
                .keyboards
                .device(edge.device)
                .map(|device| device.name.clone())
                .unwrap_or_default();
            session.record(edge.device, &name, edge.kind, edge.code);
        }
        if !self.keyboards.available() {
            for vk in 0..256u16 {
                // Skip Esc and F1..F12: they are UI keys, not player keys.
                if self.snap.pressed[vk as usize] && vk != 27 && !(112..=123).contains(&vk) {
                    session.record(
                        1,
                        "Keyboard",
                        crate::keyboard::DeviceKind::Keyboard,
                        vk as u8,
                    );
                }
            }
        }
        if self.snap.key_pressed(27) {
            self.join = None;
            self.screen = Screen::Setup;
            self.sound("menuclick.mp3");
            return;
        }
        if !self.clicked {
            return;
        }
        let hover = self.port_hover;
        for slot in 0..MAX_PLAYERS {
            if hover == Some(PortButton::JoinSkip(slot)) {
                session.toggle_skip(slot);
            } else if hover == Some(PortButton::JoinUp(slot)) {
                session.move_up(slot);
            } else if hover == Some(PortButton::JoinDown(slot)) {
                session.move_down(slot);
            } else if hover == Some(PortButton::JoinFlip(slot)) {
                session.flip(slot);
            } else if hover == Some(PortButton::JoinRemove(slot)) {
                session.remove(slot);
            } else {
                continue;
            }
            self.sound("menuclick.mp3");
            return;
        }
        if hover == Some(PortButton::JoinApply) {
            self.apply_join();
        } else if hover == Some(PortButton::JoinCancel) {
            self.join = None;
            self.screen = Screen::Setup;
            self.sound("menuclick.mp3");
        }
    }

    /// Turn the join slots into players: slot 1 is player 1 (green), and so
    /// on. Free and skipped slots that held a human are switched off; CPU
    /// players, teams and jobs stay as they are.
    fn apply_join(&mut self) {
        let Some(session) = self.join.take() else {
            return;
        };
        if session.rows().is_empty() {
            self.join = Some(session);
            self.sound("off.mp3");
            return;
        }
        for slot in 0..MAX_PLAYERS {
            let player = &mut self.settings.players[slot];
            let Some(row) = session.row_at(slot) else {
                if player.kind == PlayerKind::Human {
                    player.kind = PlayerKind::Off;
                }
                continue;
            };
            let (left, right, fire) = row.controls();
            player.kind = PlayerKind::Human;
            player.key_left = left;
            player.key_right = right;
            player.key_fire = fire;
            player.set_input_is_gamepad(row.kind == DeviceKind::Gamepad);
            // Merged-keyboard fallback rows carry no real device identity.
            let per_device = self.keyboards.available();
            player.set_keyboard_id(if per_device { row.device } else { 0 });
            player.set_device_name_tag(if per_device {
                crate::keyboard::name_tag(&row.name)
            } else {
                0
            });
        }
        if self.keyboards.available() {
            self.settings.per_keyboard = true;
        }
        self.save_settings();
        self.screen = Screen::Setup;
        self.sound("key.mp3");
    }

    /// Open Setup from the round-over screen. Edits apply next round.
    fn open_setup_between_rounds(&mut self) {
        self.setup_return = Screen::Match;
        self.setup_snapshot = self.settings.players;
        self.screen = Screen::Setup;
        self.modal = None;
        self.sound("menuclick.mp3");
    }

    /// Leave Setup for wherever it was opened from.
    fn leave_setup(&mut self) {
        self.save_settings();
        if self.setup_return == Screen::Match {
            let changed: Vec<(usize, PlayerSetup)> = self
                .settings
                .players
                .iter()
                .enumerate()
                .filter(|(i, player)| **player != self.setup_snapshot[*i])
                .map(|(i, player)| (i, *player))
                .collect();
            self.game.adopt_players(&changed);
            self.screen = Screen::Match;
        } else {
            self.enter_main_menu();
        }
        self.sound("menuclick.mp3");
    }

    fn enter_main_menu(&mut self) {
        self.screen = Screen::MainMenu;
        self.marquee = Marquee::new();
    }

    fn abort_match(&mut self) {
        // Original in-game abort returns to the main menu (state 4).
        self.abort_confirm = false;
        self.enter_main_menu();
        self.game.phase = Phase::MainMenu;
        self.sound("menuclick.mp3");
        self.play_music("dlz-i1rm.xm");
    }

    /// FormCreate sets the pending flag, and the first menu frame starts a
    /// 0.35 s deadline (`TForm1.FormCreate`, `ProcessGamestate, Unit1.pas 4722-4724`). The clip is
    /// played once and the flag is cleared even when speech is disabled.
    fn tick_welcome_speech(&mut self) {
        if !self.welcome_pending {
            return;
        }
        let now = macroquad::prelude::get_time();
        match self.welcome_deadline {
            None => self.welcome_deadline = Some(now + 0.35),
            Some(deadline) if now >= deadline => {
                self.speech("s_welcome.mp3");
                self.welcome_pending = false;
            }
            Some(_) => {}
        }
    }

    /// Main menu -> Setup (the Setup item or F2).
    fn open_setup_from_menu(&mut self) {
        self.sound("menuclick.mp3");
        // Reload the same file the app was started with, so `--config` is
        // honoured.
        self.settings = settings::load_user_or_shipped_with(Some(&self.config_path));
        self.apply_volume();
        self.keyboards.rescan();
        self.setup_return = Screen::MainMenu;
        self.screen = Screen::Setup;
    }

    fn tick_main_menu(&mut self) {
        self.tick_welcome_speech();
        if self.snap.key_pressed(113) {
            // F2: Setup, same as everywhere else.
            self.open_setup_from_menu();
            return;
        }
        if self.snap.key_pressed(120) {
            // F9: debug sandbox.
            self.start_sandbox();
            return;
        }

        let previous = self.menu.hovered;
        self.menu.hover(self.mouse_x, self.mouse_y);
        let hovered = self.menu.hovered;

        // `ProcessGamestate, Unit1.pas 4835-4847`: the warning labels and speech are tied to the
        // *highlighted* menu item changing, not to a click. The label stays
        // visible while the item stays highlighted and hides when the mouse
        // leaves it; the clip only plays on the transition.
        match hovered {
            Some(MenuAction::Deathmatch) if self.settings.active_count() < 2 => {
                self.warning = Some("select_more_players");
                self.warning_timer = 0.1;
                if previous != Some(MenuAction::Deathmatch) {
                    self.speech("s_neplayers.mp3");
                }
            }
            Some(MenuAction::TeamDeathmatch) if self.settings.active_team_count() < 2 => {
                self.warning = Some("select_more_teams");
                self.warning_timer = 0.1;
                if previous != Some(MenuAction::TeamDeathmatch) {
                    self.speech("s_neteams.mp3");
                }
            }
            _ => {
                if matches!(
                    self.warning,
                    Some("select_more_players") | Some("select_more_teams")
                ) {
                    self.warning = None;
                }
            }
        }

        if !self.clicked {
            return;
        }
        if hit_rect(
            SANDBOX_LOGO.0,
            SANDBOX_LOGO.1,
            SANDBOX_LOGO.2,
            SANDBOX_LOGO.3,
            self.mouse_x,
            self.mouse_y,
        ) {
            self.sound("menuclick.mp3");
            self.start_sandbox();
            return;
        }
        match self.menu.click() {
            Some(MenuAction::Deathmatch) => {
                if self.settings.active_count() < 2 {
                    // The warning was already raised when the row was
                    // highlighted; do not replay the clip on click.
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
                    // See the Deathmatch branch above.
                } else {
                    self.sound("menuclick.mp3");
                    self.game.set_settings(self.settings);
                    self.game.start_match(MatchMode::TeamDeathmatch);
                    self.screen = Screen::Match;
                    self.last_countdown = None;
                }
            }
            Some(MenuAction::Setup) => self.open_setup_from_menu(),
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
        self.setup
            .hover(&self.settings, &self.sizes, self.mouse_x, self.mouse_y);

        if let Some(modal) = self.modal {
            let hovered = match modal.modal_hit(self.mouse_x, self.mouse_y) {
                Some(ui::ModalChoice::Cancel) | None => None,
                other => other,
            };
            self.modal_anim.update(hovered, get_frame_time());
            if let ui::Modal::Difficulty { player, .. } = modal {
                // Typing a digit picks that level directly.
                let level = (49u8..=53u8)
                    .find(|&vk| self.snap.key_pressed(vk))
                    .map(|vk| vk - 48)
                    .or_else(|| {
                        (97u8..=101u8)
                            .find(|&vk| self.snap.key_pressed(vk))
                            .map(|vk| vk - 96)
                    });
                if let Some(level) = level {
                    ui::ModalChoice::Difficulty(player, level).apply(&mut self.settings);
                    self.save_settings();
                    self.sound("menuclick.mp3");
                    self.modal = None;
                    return;
                }
            }
            let team_target = match modal {
                ui::Modal::Team { player, .. } => Some(Some(player)),
                ui::Modal::TeamAll { .. } => Some(None),
                _ => None,
            };
            if let Some(player) = team_target {
                // Typing a digit selects that team directly. `0` is team 10;
                // 11..=MAX_TEAMS remain clickable in the popup. `TeamAll`
                // writes the choice to every active player.
                let top_row = (49u8..=57u8)
                    .find(|&vk| self.snap.key_pressed(vk))
                    .map(|vk| vk - 48);
                let keypad = (97u8..=105u8)
                    .find(|&vk| self.snap.key_pressed(vk))
                    .map(|vk| vk - 96);
                let zero = if self.snap.key_pressed(48) || self.snap.key_pressed(96) {
                    Some(10)
                } else {
                    None
                };
                if let Some(team) = top_row.or(keypad).or(zero) {
                    if (1..=MAX_TEAMS as u8).contains(&team) {
                        match player {
                            Some(index) => self.settings.players[index].team = team,
                            None => {
                                for player in &mut self.settings.players {
                                    if player.kind.is_active() {
                                        player.team = team;
                                    }
                                }
                            }
                        }
                        self.save_settings();
                        self.sound("menuclick.mp3");
                        self.modal = None;
                    }
                    return;
                }
            }
            if self.snap.key_pressed(27) {
                self.modal = None;
                return;
            }
            if self.clicked {
                if let Some(choice) = ui::modal_hit(&modal, self.mouse_x, self.mouse_y) {
                    if !choice.is_cancel() {
                        choice.apply(&mut self.settings);
                        self.save_settings();
                        self.sound("menuclick.mp3");
                    }
                    self.modal = None;
                    return;
                }
            }
            if let Some((player, slot)) = modal.key_slot() {
                // Prefer the evdev edge so the physical device is recorded.
                // The macroquad fallback keeps single-keyboard play working
                // when /dev/input is not readable.
                if let Some(captured) = self.capture_setup_input() {
                    // During a quick bind only the device that pressed the
                    // first key may continue, so a neighbour cannot hijack it.
                    if self.quick_bind {
                        if let Some(device) = self.quick_bind_device {
                            if captured.device != device {
                                return;
                            }
                        } else if captured.device != 0 {
                            self.quick_bind_device = Some(captured.device);
                        }
                    }
                    self.apply_captured_binding(player, slot, captured);
                    let next = if self.quick_bind {
                        quick_bind_next(slot)
                    } else {
                        None
                    };
                    self.modal = match (next, modal) {
                        (Some(next), ui::Modal::Rebind { anchor, .. }) => Some(ui::Modal::Rebind {
                            player,
                            slot: next,
                            anchor,
                        }),
                        _ => {
                            self.quick_bind = false;
                            None
                        }
                    };
                    self.save_settings();
                    self.sound("key.mp3");
                }
                return;
            }
            return;
        }

        if let Some(player) = self.transfer_player {
            if self.snap.key_pressed(27) || self.clicked {
                self.transfer_player = None;
            } else if let Some(captured) = self.keyboards.first_captured() {
                self.transfer_controls(player, captured);
                self.transfer_player = None;
                self.save_settings();
                self.sound("key.mp3");
            }
            return;
        }

        if self.snap.key_pressed(27) {
            self.leave_setup();
            return;
        }

        // F3: everybody presses their three keys and the game deduces the
        // setup.
        if self.snap.key_pressed(114) {
            self.open_join();
            return;
        }

        if !self.clicked {
            return;
        }
        if self.port_hover == Some(PortButton::SetupJoin) {
            self.open_join();
            return;
        }
        let Some(hit) = self.setup.click() else {
            return;
        };
        // A computer opponent has no keys: its left and right cell cycle the
        // personality and the difficulty.
        if let SetupHit::LeftKey(i) | SetupHit::RightKey(i) | SetupHit::FireKey(i) = hit {
            let player = &mut self.settings.players[i.min(MAX_PLAYERS - 1)];
            if player.kind == PlayerKind::Cpu {
                let style = player.cpu_style();
                match hit {
                    SetupHit::LeftKey(_) => {
                        player.set_cpu_style(CpuStyle::new(
                            style.personality.next(),
                            style.difficulty,
                        ));
                    }
                    SetupHit::RightKey(_) => {
                        // The difficulty is a list: click a level, or press
                        // 1..5 while it is open.
                        self.modal = Some(ui::Modal::difficulty_at(i, self.mouse_x, self.mouse_y));
                        self.modal_anim = ui::HoverState::new();
                    }
                    _ => {}
                }
                self.sound("menuclick.mp3");
                return;
            }
        }
        if let Some(modal) = ui::Modal::from_setup_hit(hit, self.mouse_x, self.mouse_y) {
            // Clicking a player's Left key starts a quick bind: one press each
            // of left, fire and right, in one go. Right/Fire rebind one key.
            self.quick_bind = matches!(hit, SetupHit::LeftKey(_));
            self.quick_bind_device = None;
            self.modal = Some(modal);
            self.modal_anim = ui::HoverState::new();
            return;
        }
        match hit {
            SetupHit::Back => {
                self.leave_setup();
                return;
            }
            SetupHit::AllActive
            | SetupHit::AllJobs
            | SetupHit::AllTeams
            | SetupHit::Active(_)
            | SetupHit::Team(_)
            | SetupHit::Job(_)
            | SetupHit::LeftKey(_)
            | SetupHit::RightKey(_)
            | SetupHit::FireKey(_)
            | SetupHit::StartPosition
            | SetupHit::Games
            | SetupHit::ConstantSpeed
            | SetupHit::FromSpeed
            | SetupHit::ToSpeed => unreachable!("these open a modal"),
            SetupHit::Color(player) => {
                // Next key pressed on any device takes the player over.
                self.transfer_player = Some(player);
                self.sound("menuclick.mp3");
                return;
            }
            SetupHit::Bonus => {
                let on = !self.settings.bonuses;
                self.flag_sound(on);
                self.settings.bonuses = on;
            }
            SetupHit::SpeedMode => {
                self.settings.constant_speed = !self.settings.constant_speed;
                self.sound("menuclick.mp3");
            }
            SetupHit::GameNumberFlag => {
                let on = !self.settings.show_game_number;
                self.flag_sound(on);
                self.settings.show_game_number = on;
            }
            SetupHit::GameTimeFlag => {
                let on = !self.settings.show_game_time;
                self.flag_sound(on);
                self.settings.show_game_time = on;
            }
            SetupHit::RealTimeFlag => {
                let on = !self.settings.show_real_time;
                self.flag_sound(on);
                self.settings.show_real_time = on;
            }
            SetupHit::ScoreFlag => {
                let on = !self.settings.show_score;
                self.flag_sound(on);
                self.settings.show_score = on;
            }
            SetupHit::PositionsFlag => {
                let on = !self.settings.show_positions;
                self.flag_sound(on);
                self.settings.show_positions = on;
            }
            SetupHit::Background => {
                let on = !self.settings.background_effect;
                self.flag_sound(on);
                self.settings.background_effect = on;
            }
            SetupHit::Sounds => {
                // The flag changes before the clip, so it is heard when
                // turning sounds on (`off.mp3`) and not when turning them off.
                let on = !self.settings.sounds;
                self.settings.sounds = on;
                self.flag_sound(on);
            }
            SetupHit::Speech => {
                let on = !self.settings.speech;
                self.flag_sound(on);
                self.settings.speech = on;
            }
            SetupHit::Music => {
                let on = !self.settings.music;
                self.flag_sound(on);
                self.settings.music = on;
                if !on {
                    self.stop_music_now();
                }
            }
            SetupHit::Volume => {
                self.settings.cycle_volume();
                self.apply_volume();
                self.save_settings();
                self.sound("menuclick.mp3");
            }
            SetupHit::Stereo => {
                self.settings.stereo_swap = !self.settings.stereo_swap;
                self.sound("menuclick.mp3");
            }
            SetupHit::PerKeyboard => {
                self.settings.per_keyboard = !self.settings.per_keyboard;
                self.keyboards.rescan();
                self.sound("menuclick.mp3");
            }
        }
        self.save_settings();
    }

    /// Advance the two GLScene fire managers of every worm. The flame
    /// anchors (head + 10 px at angle A / B, `TCerv.posun`) are only
    /// updated while the infernal is firing; a released flame keeps burning
    /// out at its last position because the manager keeps progressing and
    /// rendering with `Disabled` set.
    fn update_fire(&mut self, dt: f32) {
        let new_round = matches!(self.game.phase, Phase::GetReady | Phase::Countdown { .. });
        for (worm, pair) in self.game.worms.iter().zip(self.fire.iter_mut()) {
            let firing = worm.active && worm.alive && worm.infernal_active;
            let angles = worm.flame_angles;
            for (fx, angle) in pair.iter_mut().zip(angles) {
                if new_round {
                    fx.clear();
                }
                fx.disabled = !firing;
                if firing {
                    let rad = angle.to_radians();
                    fx.anchor = (worm.x + 10.0 * rad.cos(), worm.y + 10.0 * rad.sin());
                }
                fx.step(dt);
            }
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

        self.sandbox_keys();
        self.game.update(dt, &self.snap);
        self.update_fire(dt as f32);
        if self.game.phase == Phase::RoundOver {
            self.round_over_time += dt;
        }
        if self.game.phase != self.last_phase {
            if self.game.phase == Phase::RoundOver {
                self.round_over_time = 0.0;
            }
            match self.game.phase {
                // State 0 calls `play_game_music` at every round start, which
                // fades out whatever plays (`Unit1.pas` 3947).
                Phase::GetReady => self.start_match_music(),
                Phase::RoundOver => self.play_music("antipa38.mod"),
                Phase::MatchOver => {
                    // `ProcessGamestate, Unit1.pas 4174-4292`: fade the music to 0 over 1 s.
                    self.music_seq.fade_out(crate::music::SWITCH_FADE);
                    self.winner_speech_pending = true;
                    // `ProcessGamestate, Unit1.pas 4192-4198`: crowd.mp3 is scheduled 4 s after
                    // the final round, or 0.1 s when speech is disabled.
                    self.crowd_pending = true;
                    self.crowd_delay = if self.settings.speech { 4.0 } else { 0.1 };
                    self.match_over_time = 0.0;
                }
                Phase::MainMenu => self.play_music("dlz-i1rm.xm"),
                _ => {}
            }
            self.last_phase = self.game.phase;
        }

        if self.game.phase == Phase::MatchOver {
            self.match_over_time += dt;
            if self.winner_speech_pending && self.match_over_time >= WINNER_SPEECH_DELAY {
                self.winner_speech_pending = false;
                self.speech("s_winner.mp3");
            }
            if self.crowd_pending && self.match_over_time >= self.crowd_delay {
                self.crowd_pending = false;
                self.sound("crowd.mp3");
            }
        } else {
            // Leaving state 7 before the deadline cancels the pending crowd
            // sound, matching the original one-shot flag.
            self.crowd_pending = false;
            self.winner_speech_pending = false;
        }

        for sound in std::mem::take(&mut self.game.pending_sounds) {
            self.sound_at(sound.name, sound.x);
        }

        for i in 0..MAX_PLAYERS {
            if self.game.ready[i] && !self.last_ready[i] {
                self.sound("key.mp3");
            }
            self.last_ready[i] = self.game.ready[i];
        }

        // Round-over screens are clickable. Use a separate hit layout per
        // phase: the old OR of both layouts made the RoundOver “Exit program”
        // label overlap the MatchOver “Main menu” rectangle.
        let (menu_rect, exit_rect) = match self.game.phase {
            // The original hit box is the `menu_items.dat` size times the
            // item's base scale (1.1): 97x15 -> 106.7x16.5 and 118x18 ->
            // 129.8x19.8.
            Phase::RoundOver => (
                (350.0, 350.0, 97.0 * 1.1, 15.0 * 1.1),
                (350.0, 370.0, 118.0 * 1.1, 18.0 * 1.1),
            ),
            Phase::MatchOver => (
                (380.0, 370.0, 97.0 * 1.1, 15.0 * 1.1),
                (380.0, 390.0, 118.0 * 1.1, 18.0 * 1.1),
            ),
            _ => ((0.0, 0.0, 0.0, 0.0), (0.0, 0.0, 0.0, 0.0)),
        };
        let setup_rect = (350.0, 328.0, 56.0 * 1.1, 19.0 * 1.1);
        let setup_hovered = self.game.phase == Phase::RoundOver
            && hit_rect(
                setup_rect.0,
                setup_rect.1,
                setup_rect.2,
                setup_rect.3,
                self.mouse_x,
                self.mouse_y,
            );
        let result_hover = match self.game.phase {
            Phase::RoundOver | Phase::MatchOver => {
                if setup_hovered {
                    Some(ResultButton::Setup)
                } else if hit_rect(
                    menu_rect.0,
                    menu_rect.1,
                    menu_rect.2,
                    menu_rect.3,
                    self.mouse_x,
                    self.mouse_y,
                ) {
                    Some(ResultButton::MainMenu)
                } else if hit_rect(
                    exit_rect.0,
                    exit_rect.1,
                    exit_rect.2,
                    exit_rect.3,
                    self.mouse_x,
                    self.mouse_y,
                ) {
                    Some(ResultButton::ExitProgram)
                } else {
                    None
                }
            }
            _ => None,
        };
        self.result_anim.update(result_hover, dt as f32);

        if self.game.phase == Phase::RoundOver
            && (self.snap.key_pressed(113) || (self.clicked && setup_hovered))
        {
            // F2 or the Setup button: change players and keys between rounds.
            self.open_setup_between_rounds();
            return;
        }

        if self.clicked {
            if self.game.phase != Phase::RoundOver && self.game.phase != Phase::MatchOver {
                // not a result screen
            } else if hit_rect(
                menu_rect.0,
                menu_rect.1,
                menu_rect.2,
                menu_rect.3,
                self.mouse_x,
                self.mouse_y,
            ) {
                self.enter_main_menu();
                self.game.phase = Phase::MainMenu;
                self.sound("menuclick.mp3");
                self.play_music("dlz-i1rm.xm");
            } else if hit_rect(
                exit_rect.0,
                exit_rect.1,
                exit_rect.2,
                exit_rect.3,
                self.mouse_x,
                self.mouse_y,
            ) {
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
                    &self.marquee,
                    self.warning,
                );
            }
            Screen::Setup => {
                self.setup.draw(
                    &self.settings,
                    &self.font,
                    &self.sizes,
                    &self.assets,
                    |vk| keymap::key_name(vk, &self.data.keys),
                    &self.keyboards,
                );
                if let Some(player) = self.transfer_player {
                    draw_rectangle(0.0, 196.0, 640.0, 60.0, Color::new(0.0, 0.0, 0.0, 0.85));
                    let line = format!(
                        "Player {}: press any key on the keyboard to move to",
                        player + 1
                    );
                    let w = self.font.measure_text_dyn(&line, 0.8);
                    self.font
                        .draw_text_dyn(&line, (640.0 - w) / 2.0, 206.0, 0.8, ui::YELLOW);
                    let hint = "(the keys stay the same; Esc or a click cancels)";
                    let w = self.font.measure_text_dyn(hint, 0.6);
                    self.font
                        .draw_text_dyn(hint, (640.0 - w) / 2.0, 232.0, 0.6, WHITE);
                }
                if self.modal.is_none() {
                    // Port-only hint for the auto-join shortcut.
                    self.draw_port_buttons();
                }
                if let Some(modal) = &self.modal {
                    ui::draw_modal(
                        modal,
                        &self.font,
                        &self.sizes,
                        &self.settings,
                        (self.mouse_x, self.mouse_y),
                        &self.modal_anim,
                        &self.previews,
                    );
                }
            }
            Screen::Join => self.draw_join(),
            Screen::About => {
                self.menu
                    .draw(&self.font, &self.sizes, &self.assets, &self.marquee, None);
                ui::about(&self.font, &self.sizes);
            }
            Screen::Match => {
                self.view.draw(&self.game);
                self.draw_mana_bars();
                self.draw_entities();
                self.draw_bonuses();
                self.draw_hud();
                self.draw_sandbox();
                self.draw_abort_confirm();
            }
        }
    }

    fn draw_mana_bars(&self) {
        // `TForm1.GLSceneViewer1BeforeRender` and the repeated blocks: twelve bars, four on
        // each side and four below the playfield. Anchor constants come from
        // `0x8b4190` (64/154/244/334 vertical, 144/234/324/414 horizontal).
        // Each bar is a 1-px white outline plus a 3-px bright and 2-px dark
        // fill; the fill length is `min(mana, 81)` pixels, not a fraction.
        //
        // Port extension: with 13/14 players the bottom row uses six bars
        // evenly across the playfield width (16 + 105*k, width 83), which ends
        // exactly at x=624.
        let six_bottom = self.game.settings.active_count() > 12;
        let mana_len = |mana: f64| mana.clamp(0.0, 81.0) as f32;
        for i in 0..MAX_PLAYERS {
            let worm = &self.game.worms[i];
            if !worm.active || !worm.alive {
                continue;
            }
            let bright = Color::new(
                worm.color[0] as f32 / 255.0,
                worm.color[1] as f32 / 255.0,
                worm.color[2] as f32 / 255.0,
                1.0,
            );
            let dark = Color::new(
                (worm.color[0] / 2) as f32 / 255.0,
                (worm.color[1] / 2) as f32 / 255.0,
                (worm.color[2] / 2) as f32 / 255.0,
                1.0,
            );
            let len = mana_len(worm.mana);
            let icon = self.game.job_rolled[i].then_some(worm.job);
            let icon_color = if self.game.job_rolled[i] {
                bright
            } else {
                WHITE
            };
            match i {
                0..=3 => {
                    let y = 64.0 + BAR_SPACING * i as f32;
                    if let Some(job) = icon {
                        crate::job_icons::draw_job_icon(job, 0.0, y - 17.0, icon_color);
                    }
                    crate::ui::draw_frame(5.0, y, 7.0, 83.0, 1.0, WHITE);
                    draw_rectangle(6.0, y + 1.0, 3.0, len, bright);
                    draw_rectangle(9.0, y + 1.0, 2.0, len, dark);
                }
                4..=7 => {
                    let y = 64.0 + BAR_SPACING * (i - 4) as f32;
                    if let Some(job) = icon {
                        // above the bar, so the last one never meets the bottom row's icon
                        crate::job_icons::draw_job_icon(job, 624.0, y - 17.0, icon_color);
                    }
                    crate::ui::draw_frame(629.0, y, 7.0, 83.0, 1.0, WHITE);
                    draw_rectangle(630.0, y + 1.0, 3.0, len, bright);
                    draw_rectangle(633.0, y + 1.0, 2.0, len, dark);
                }
                _ => {
                    let x = if six_bottom {
                        16.0 + 105.0 * (i - 8) as f32
                    } else {
                        144.0 + BAR_SPACING * (i - 8) as f32
                    };
                    if let Some(job) = icon {
                        crate::job_icons::draw_job_icon(
                            job,
                            (x + 85.0).min(640.0 - crate::job_icons::ICON_SIZE),
                            464.0,
                            icon_color,
                        );
                    }
                    crate::ui::draw_frame(x, 469.0, 83.0, 7.0, 1.0, WHITE);
                    draw_rectangle(x + 1.0, 470.0, len, 3.0, bright);
                    draw_rectangle(x + 1.0, 473.0, len, 2.0, dark);
                }
            }
        }
    }

    fn draw_entities(&self) {
        let draw = |name: &str, x: f64, y: f64, w: f32, h: f32, rot: f32| {
            if let Some(sprite) = self.gfx(name) {
                draw_texture_ex(
                    &sprite.texture,
                    config::screen_x(x) - w * 0.5,
                    config::screen_y(y) - h * 0.5,
                    WHITE,
                    macroquad::prelude::DrawTextureParams {
                        dest_size: Some(Vec2::new(w, h)),
                        rotation: rot,
                        ..Default::default()
                    },
                );
            }
        };
        let native = |name: &str, x: f64, y: f64, rot: f32| {
            if let Some(sprite) = self.gfx(name) {
                draw_texture_ex(
                    &sprite.texture,
                    config::screen_x(x) - sprite.width as f32 * 0.5,
                    config::screen_y(y) - sprite.height as f32 * 0.5,
                    WHITE,
                    macroquad::prelude::DrawTextureParams {
                        dest_size: Some(Vec2::new(sprite.width as f32, sprite.height as f32)),
                        rotation: rot,
                        ..Default::default()
                    },
                );
            }
        };

        // Killer fireball: 16/18 px, never rotated.
        for f in &self.game.entities.killer_fireballs {
            let size = f.size() as f32;
            draw(f.material(), f.x, f.y, size, size, 0.0);
        }
        // Bonus fireball: 16x16, re-rolled to a random angle every frame.
        for f in &self.game.entities.fireballs {
            let size = f.size() as f32;
            draw(
                f.material(),
                f.x,
                f.y,
                size,
                size,
                f.rotation.to_radians() as f32,
            );
        }
        // Shooter shots: 10x10, never rotated (`TForm1.nastavSprity`).
        for b in &self.game.entities.bullets {
            draw(b.material(), b.x, b.y, 10.0, 10.0, 0.0);
        }
        // Lasers: `laserh` is already horizontal and `laserv` already vertical,
        // so no rotation is applied. Each tip is 12 px long and its thickness
        // alternates 12/14 px.
        for laser in &self.game.entities.lasers {
            let thickness = laser.thickness() as f32;
            for (i, beam) in laser.beams.iter().enumerate() {
                let (w, h) = if i < 2 {
                    (12.0, thickness)
                } else {
                    (thickness, 12.0)
                };
                draw(
                    crate::sim::entities::Laser::material(i),
                    beam.x,
                    beam.y,
                    w,
                    h,
                    0.0,
                );
            }
        }
        // Rocket: 24x24 while flying (reset in `TForm1.nastavSprity`), 32x32 explosion
        // (`processShots`). The flight sprite rotates along its heading.
        for r in &self.game.entities.rockets {
            let mat = r.material();
            if r.exploding {
                draw(&mat, r.x, r.y, 32.0, 32.0, 0.0);
            } else {
                let rot = (r.aim_y - r.y).atan2(r.aim_x - r.x) as f32;
                draw(&mat, r.x, r.y, 24.0, 24.0, rot);
            }
        }
        // Atomic bomb: 48x48 target and 128x192 cloud (`processShots`).
        for a in &self.game.entities.atomics {
            if a.detonated() {
                draw(
                    &a.material(),
                    a.x + crate::sim::entities::ATOMIC_CLOUD_SPRITE_DX,
                    a.y + a.sprite_dy,
                    a.sprite_width() as f32,
                    a.sprite_height() as f32,
                    0.0,
                );
            } else if a.frame % 2 == 0 {
                draw("target", a.x, a.y, 48.0, 48.0, 0.0);
            }
        }
        // Bomb fuse/blast sprites are natively 48x48.
        for b in &self.game.entities.bombs {
            let mat = b.material();
            if mat.starts_with("x_bomb") || mat.starts_with("s_bomb") {
                native(mat, b.x, b.y, 0.0);
            } else {
                draw(mat, b.x, b.y, 16.0, 16.0, 0.0);
            }
        }
        // Digger spawn sets 30x30 (`spracuj_bonus` case 7).
        for d in &self.game.entities.diggers {
            draw(d.material(), d.x, d.y, 30.0, 30.0, 0.0);
        }
        // Xonix has no sprite in the original: `spracuj_bonus` spawns a
        // 16x16 object but hides it, and `processxonix` only writes map value
        // 12 (rendered white). Drawing `b_xonix_1` here was the "broken
        // square" seen in the port.
        // Virus sprites are 12x12 after the per-round reset.
        for v in &self.game.entities.viruses {
            draw(&v.material(), v.x, v.y, 12.0, 12.0, 0.0);
        }
        // Death sprite starts at 16x16 and shrinks over its one-second life.
        for r in &self.game.entities.rips {
            if r.visible {
                draw(r.material(), r.x, r.y, r.width as f32, r.height as f32, 0.0);
            }
        }
        // Infernal (job 17): two GLScene `TGLFireFXManager` effects per worm,
        // see `firefx.rs`.
        self.draw_fire();

        // Teleporter reticle (`processTele`): 24 frames over its lifetime.
        for (x, y, progress) in &self.game.teleport_fx {
            let frame = ((progress * 24.0).round_ties_even() as i32).clamp(0, 23);
            draw(&format!("tele{frame:02}"), *x, *y, 24.0, 48.0, 0.0);
        }
    }

    /// `TGLBFireFX.Render`: every live particle is a 7-vertex
    /// triangle fan, centre = inner colour with alpha `Alpha*TTL/Life²`, rim =
    /// outer colour with alpha 0, blended additively (`SRC_ALPHA, ONE`).
    fn draw_fire(&self) {
        use macroquad::models::{draw_mesh, Mesh, Vertex};
        use macroquad::prelude::{gl_use_default_material, gl_use_material};

        let mut vertices: Vec<Vertex> = Vec::new();
        let mut indices: Vec<u16> = Vec::new();
        for pair in &self.fire {
            for (fx, outer) in pair.iter().zip([firefx::OUTER_RED, firefx::OUTER_GREEN]) {
                let (ax, ay) = (config::screen_x(fx.anchor.0), config::screen_y(fx.anchor.1));
                for p in &fx.particles {
                    // GLScene's Y axis points up, the screen's down.
                    let cx = ax + p.pos[0];
                    let cy = ay - p.pos[1];
                    let alpha = p.render_alpha().clamp(0.0, 1.0);
                    let first = vertices.len() as u16;
                    let inner = firefx::INNER_COLOR;
                    vertices.push(Vertex::new(
                        cx,
                        cy,
                        0.0,
                        0.0,
                        0.0,
                        Color::new(inner[0], inner[1], inner[2], alpha),
                    ));
                    let rim_color = Color::new(outer[0], outer[1], outer[2], 0.0);
                    for [dx, dy] in firefx::fan_rim(firefx::PARTICLE_SIZE) {
                        vertices.push(Vertex::new(cx + dx, cy - dy, 0.0, 0.0, 0.0, rim_color));
                    }
                    // Fan: centre, rim[0..=6].
                    for k in 0..6u16 {
                        indices.extend_from_slice(&[first, first + 1 + k, first + 2 + k]);
                    }
                }
            }
        }
        if vertices.is_empty() {
            return;
        }
        if let Some(material) = &self.fire_material {
            gl_use_material(material);
        }
        draw_mesh(&Mesh {
            vertices,
            indices,
            texture: None,
        });
        if self.fire_material.is_some() {
            gl_use_default_material();
        }
    }

    fn draw_bonuses(&self) {
        use crate::sim::bonus::BonusPhase;
        for slot in &self.game.bonus.slots {
            let x = config::screen_x(slot.x as f64);
            let y = config::screen_y(slot.y as f64);
            if matches!(slot.phase, BonusPhase::Beam | BonusPhase::BeamWithIcon) {
                if let Some(sprite) = self.gfx(&slot.beam_asset()) {
                    // Original: 96x192 beam centred at sprite (x+15, y+57),
                    // i.e. entity (slot.x - 1, slot.y + 1), with the 16x16
                    // icon centred on the same point.
                    draw_texture_ex(
                        &sprite.texture,
                        config::screen_x(slot.x as f64 - 1.0) - 48.0,
                        config::screen_y(slot.y as f64 + 1.0) - 96.0,
                        WHITE,
                        macroquad::prelude::DrawTextureParams {
                            dest_size: Some(Vec2::new(96.0, 192.0)),
                            ..Default::default()
                        },
                    );
                }
            }
            // Visibility follows `BonusPhase::icon_visible`: states 5, 7 and 9
            // are the hidden blink phases, not the visible ones.
            let icon_visible = slot.phase.icon_visible();
            if icon_visible {
                if let Some(sprite) = self.gfx(slot.icon_material()) {
                    draw_texture_ex(
                        &sprite.texture,
                        x - 8.0,
                        y - 8.0,
                        WHITE,
                        macroquad::prelude::DrawTextureParams {
                            dest_size: Some(Vec2::new(16.0, 16.0)),
                            ..Default::default()
                        },
                    );
                }
            }
        }
    }

    /// Port buttons live on the current screen, in draw order.
    fn port_buttons(&self) -> Vec<PortBtn> {
        let white = WHITE;
        // Shipped labels where the original has one; other text uses the
        // same dynamic font. Scale 1.0 is the Setup screen's item scale.
        let mk = |id, text: &str, cx, cy, scale, color| PortBtn {
            id,
            text: text.to_string(),
            named: self.sizes.get(text).is_some(),
            cx,
            cy,
            scale,
            color,
        };
        let mut out = Vec::new();
        if self.abort_confirm && self.screen == Screen::Match {
            out.push(mk(
                PortButton::PauseResume,
                "back",
                320.0,
                267.0,
                1.0,
                white,
            ));
            out.push(mk(
                PortButton::PauseSetup,
                "set_up",
                320.0,
                297.0,
                1.0,
                white,
            ));
            out.push(mk(
                PortButton::PauseAbort,
                "main_menu",
                320.0,
                327.0,
                1.0,
                white,
            ));
        } else if self.screen == Screen::Setup && self.modal.is_none() {
            out.push(mk(
                PortButton::SetupJoin,
                "Auto Setup All",
                548.0,
                17.0,
                1.0,
                white,
            ));
        } else if self.screen == Screen::Join {
            let Some(session) = &self.join else {
                return out;
            };
            let grey = Color::new(0.6, 0.6, 0.6, 1.0);
            for slot in 0..MAX_PLAYERS {
                let cy = JOIN_ROW_Y + JOIN_ROW_H * slot as f32 + 9.0;
                if session.row_at(slot).is_none() {
                    let text = if session.is_skipped(slot) {
                        "use"
                    } else {
                        "skip"
                    };
                    out.push(mk(
                        PortButton::JoinSkip(slot),
                        text,
                        JOIN_UP_X + 10.0,
                        cy,
                        1.0,
                        white,
                    ));
                    continue;
                }
                out.push(mk(
                    PortButton::JoinUp(slot),
                    "▲",
                    JOIN_UP_X + 10.0,
                    cy,
                    1.0,
                    white,
                ));
                out.push(mk(
                    PortButton::JoinDown(slot),
                    "▼",
                    JOIN_DOWN_X + 10.0,
                    cy,
                    1.0,
                    white,
                ));
                out.push(mk(
                    PortButton::JoinFlip(slot),
                    "‹›",
                    JOIN_FLIP_X + 10.0,
                    cy,
                    1.0,
                    white,
                ));
                out.push(mk(
                    PortButton::JoinRemove(slot),
                    "×",
                    JOIN_REMOVE_X + 10.0,
                    cy,
                    1.0,
                    white,
                ));
            }
            let ready = session.ready_count();
            let apply = format!("Apply ({ready})");
            out.push(mk(
                PortButton::JoinApply,
                &apply,
                245.0,
                448.0,
                1.0,
                if ready > 0 { white } else { grey },
            ));
            out.push(mk(PortButton::JoinCancel, "back", 395.0, 448.0, 1.0, white));
        }
        out
    }

    /// Hit box of a port button at rest: the label itself, nothing more.
    fn port_rect(&self, b: &PortBtn) -> (f32, f32, f32, f32) {
        let (w, h) = if matches!(b.text.as_str(), "▲" | "▼") {
            (10.0, 8.0)
        } else if b.named {
            ui::label_size(&self.font, &self.sizes, &b.text)
        } else {
            ui::dynamic_text_size(&self.font, &b.text)
        };
        let (w, h) = (w * b.scale, h * b.scale);
        (b.cx - w * 0.5, b.cy - h * 0.5, w, h)
    }

    fn draw_port_buttons(&self) {
        for b in self.port_buttons() {
            let (x, y, _, _) = self.port_rect(&b);
            let grow = self.port_anim.get(b.id);
            // Words hover like the original's items (growth only). The small
            // symbols are too tiny for 5 % to show, so they also turn yellow.
            let icon = matches!(b.text.as_str(), "▲" | "▼" | "‹›" | "×");
            let color = if icon && self.port_hover == Some(b.id) {
                ui::YELLOW
            } else {
                b.color
            };
            if matches!(b.text.as_str(), "▲" | "▼") {
                // The font has no arrows: a plain triangle in the label colour.
                let (cx, cy) = (b.cx, b.cy);
                let (hw, hh) = (5.0 * b.scale * grow, 4.0 * b.scale * grow);
                let (a, bb, c) = if b.text == "▲" {
                    ((cx, cy - hh), (cx - hw, cy + hh), (cx + hw, cy + hh))
                } else {
                    ((cx, cy + hh), (cx - hw, cy - hh), (cx + hw, cy - hh))
                };
                macroquad::prelude::draw_triangle(
                    Vec2::new(a.0, a.1),
                    Vec2::new(bb.0, bb.1),
                    Vec2::new(c.0, c.1),
                    color,
                );
            } else if b.named {
                ui::label_scaled_from_centre(
                    &self.font,
                    &self.sizes,
                    &b.text,
                    x,
                    y,
                    b.scale,
                    b.scale * grow,
                    color,
                );
            } else {
                ui::text_scaled_from_centre(
                    &self.font,
                    &b.text,
                    x,
                    y,
                    b.scale,
                    b.scale * grow,
                    color,
                );
            }
        }
    }

    fn gfx(&self, name: &str) -> Option<&crate::assets::Sprite> {
        let entry = self.assets.find("gfx", name)?;
        self.assets.get(entry)
    }

    fn draw_abort_confirm(&self) {
        if !self.abort_confirm {
            return;
        }
        let frame = Rect::new(
            0.0,
            0.0,
            config::FRAME_WIDTH as f32,
            config::FRAME_HEIGHT as f32,
        );
        draw_rectangle(
            frame.x,
            frame.y,
            frame.w,
            frame.h,
            Color::new(0.0, 0.0, 0.0, 0.65),
        );
        let line1 = "PAUSED";
        let scale = 0.75;
        let w1 = self.font.measure_text_dyn(line1, scale);
        self.font
            .draw_text_dyn(line1, (frame.w - w1) * 0.5, 222.0, scale, ui::YELLOW);
        self.draw_port_buttons();
    }

    fn draw_hud(&self) {
        let font = &self.font;
        let sizes = &self.sizes;
        let game = &self.game;
        let s = 0.8;

        // Small logo in the HUD corner, as in the original.
        if let Some(sprite) = self.gfx("wurmiemania") {
            draw_texture_ex(
                &sprite.texture,
                -8.0,
                -8.0,
                WHITE,
                macroquad::prelude::DrawTextureParams {
                    dest_size: Some(Vec2::new(128.0, 128.0)),
                    ..Default::default()
                },
            );
        }

        if game.settings.show_game_number {
            ui::label(font, sizes, "game_number", 128.0, 4.0, s, WHITE);
            let number = game.displayed_game_number();
            let digits = number.to_string().len() as f32;
            draw_number(
                font,
                sizes,
                number as i64,
                244.0 + 12.0 * (digits - 1.0),
                4.0,
                12.0,
            );
        }
        if game.settings.show_game_time {
            ui::label(font, sizes, "game_time", 340.0, 4.0, s, WHITE);
            // `Round` rounds to nearest even.
            let seconds = game.game_time.round_ties_even() as i64;
            let digits = seconds.to_string().len() as f32;
            draw_number(
                font,
                sizes,
                seconds,
                434.0 + 12.0 * (digits - 1.0),
                4.0,
                12.0,
            );
        }
        if game.settings.show_real_time {
            ui::label(font, sizes, "real_time", 496.0, 4.0, s, WHITE);
            let (hh, mm) = time_of_day();
            let digits = [
                (580.0, (hh / 10) % 10),
                (592.0, hh % 10),
                (611.0, (mm / 10) % 10),
                (623.0, mm % 10),
            ];
            for (x, digit) in digits {
                ui::label(font, sizes, &digit.to_string(), x, 4.0, 0.8, WHITE);
            }
            ui::label(font, sizes, "dvojbodka", 603.0, 4.0, 0.8, WHITE);
        }
        if game.settings.show_score {
            ui::label(font, sizes, "score", 128.0, 22.0, s, WHITE);
            self.draw_scoreboard();
        }

        // Countdown / round messages.
        match game.phase {
            Phase::GetReady => {
                // State 2: `get_ready` at (215,235), scale 2.5.
                ui::label(font, sizes, "get_ready", 215.0, 235.0, 2.5, WHITE);
            }
            Phase::Countdown { index } => {
                // `ProcessGamestate, Unit1.pas 4386-4401; 4402-4420; 4421-4439; 4440-4458`: scale 5.0 at y=223; "go" is
                // placed at x=247 (0xf7), the digits at x=287 (0x11f).
                let (name, x) = match index {
                    0 => ("3", 287.0),
                    1 => ("2", 287.0),
                    2 => ("1", 287.0),
                    _ => ("go", 247.0),
                };
                ui::label(font, sizes, name, x, 223.0, 5.0, WHITE);
            }
            Phase::RoundOver => {
                self.draw_round_over();
            }
            Phase::MatchOver => {
                ui::label(font, sizes, "congratulations", 230.0, 100.0, 1.3, WHITE);
                ui::label_scaled_from_centre(
                    font,
                    sizes,
                    "main_menu",
                    380.0,
                    370.0,
                    1.1,
                    1.1 * self.result_anim.get(ResultButton::MainMenu),
                    WHITE,
                );
                ui::label_scaled_from_centre(
                    font,
                    sizes,
                    "exit_program",
                    380.0,
                    390.0,
                    1.1,
                    1.1 * self.result_anim.get(ResultButton::ExitProgram),
                    WHITE,
                );
            }
            _ => {}
        }
    }

    /// Colour swatches of the players on `team`, so nobody forgets who they
    /// are playing with (port-only; the original shows only the team score).
    /// `origin` is the top-left of the area, `max_w` its width. Swatches wrap
    /// into at most two rows and shrink when the team is large.
    fn draw_team_swatches(&self, team: u8, origin: (f32, f32), max_w: f32, rows: usize) {
        let members: Vec<usize> = (0..MAX_PLAYERS)
            .filter(|&i| {
                let p = &self.game.settings.players[i];
                p.kind.is_active() && p.team == team
            })
            .collect();
        if members.is_empty() {
            return;
        }
        let per_row = members.len().div_ceil(rows).max(1);
        let pitch = (max_w / per_row as f32).clamp(3.0, 9.0);
        let size = (pitch - 1.5).max(2.0);
        for (n, &player) in members.iter().enumerate() {
            let (row, col) = (n / per_row, n % per_row);
            let x = origin.0 + pitch * col as f32;
            let y = origin.1 + (size + 2.0) * row as f32;
            let c = self.game.worms[player].color;
            let color = Color::new(
                c[0] as f32 / 255.0,
                c[1] as f32 / 255.0,
                c[2] as f32 / 255.0,
                1.0,
            );
            draw_rectangle(x, y, size, size, color);
            if size >= 5.0 {
                crate::ui::draw_frame(x, y, size, size, 1.0, WHITE);
            }
        }
    }

    /// Auto-join screen: one row per device that was pressed, in player order.
    fn draw_join(&self) {
        let Some(session) = &self.join else {
            return;
        };
        let font = &self.font;
        let white = WHITE;
        let grey = Color::new(0.6, 0.6, 0.6, 1.0);
        font.draw_text_dyn("Auto-join", 20.0, 8.0, 1.0, white);
        font.draw_text_dyn(
            "Everybody: press your left, fire and right keys a few times, also when sharing a keyboard.",
            20.0,
            32.0,
            0.5,
            grey,
        );
        font.draw_text_dyn("left  fire  right", 290.0, 42.0, 0.45, grey);
        for slot in 0..MAX_PLAYERS {
            let y = JOIN_ROW_Y + JOIN_ROW_H * slot as f32;
            let rgb = crate::sim::grid::tcolor_rgb(crate::sim::grid::WORM_COLORS[slot]);
            let color = Color::new(
                rgb[0] as f32 / 255.0,
                rgb[1] as f32 / 255.0,
                rgb[2] as f32 / 255.0,
                1.0,
            );
            let skipped = session.is_skipped(slot);
            draw_rectangle(20.0, y + 2.0, 16.0, 14.0, color);
            font.draw_text_dyn(&(slot + 1).to_string(), 44.0, y, 0.7, white);
            let Some(trace) = session.row_at(slot) else {
                let text = if skipped { "skipped" } else { "free" };
                font.draw_text_dyn(text, 76.0, y + 2.0, 0.5, grey);
                continue;
            };
            let mut name = trace.name.clone();
            if name.chars().count() > 22 {
                name = name.chars().take(21).collect::<String>() + "…";
            }
            font.draw_text_dyn(&name, 76.0, y + 2.0, 0.5, grey);
            let (left, right, fire) = trace.controls();
            let text = format!(
                "{}  {}  {}",
                crate::join::control_name(trace.kind, left),
                crate::join::control_name(trace.kind, fire),
                crate::join::control_name(trace.kind, right),
            );
            font.draw_text_dyn(&text, 290.0, y + 2.0, 0.6, white);
        }
        let mut y = JOIN_ROW_Y + JOIN_ROW_H * MAX_PLAYERS as f32 + 4.0;
        for trace in session.pending() {
            font.draw_text_dyn(
                &format!("{}: keep pressing… {}/3 keys", trace.name, trace.progress()),
                76.0,
                y,
                0.5,
                grey,
            );
            y += 14.0;
        }
        self.draw_port_buttons();
        font.draw_text_dyn(
            "Colours go to players in the order they started pressing.  skip: leave a colour unused",
            20.0,
            412.0,
            0.5,
            grey,
        );
    }

    fn draw_scoreboard(&self) {
        let game = &self.game;
        if game.mode == MatchMode::Deathmatch {
            let mut order: Vec<usize> = game.active_indices();
            order.sort_by_key(|&i| std::cmp::Reverse(game.scores[i]));
            // 14 swatches at the original 37-px pitch would run off the frame;
            // compress the pitch only when the extension is in use.
            let pitch = if order.len() > 12 { 30.0 } else { 37.0 };
            for (rank, &player) in order.iter().enumerate() {
                let x = 184.0 + pitch * rank as f32;
                let color = Color::new(
                    game.worms[player].color[0] as f32 / 255.0,
                    game.worms[player].color[1] as f32 / 255.0,
                    game.worms[player].color[2] as f32 / 255.0,
                    1.0,
                );
                draw_rectangle(x, 22.0, 12.0, 12.0, color);
                crate::ui::draw_frame(x, 22.0, 12.0, 12.0, 1.0, WHITE);
                let text = game.scores[player].to_string();
                // Centre multi-digit scores on the swatch: the single-digit
                // position is the anchor, extra digits grow both ways.
                let left = x - 1.0 - 0.5 * 12.0 * (text.len() as f32 - 1.0);
                draw_number_scaled(
                    &self.font,
                    &self.sizes,
                    game.scores[player] as i64,
                    left + 12.0 * (text.len() as f32 - 1.0),
                    36.0,
                    12.0,
                    0.8,
                );
            }
        } else {
            // Columns are ranks: teams sorted by score, ties by team number
            // (`i_ty_tim_utriedeny`).
            let mut teams: Vec<u8> = (1..=MAX_TEAMS as u8)
                .filter(|&team| {
                    game.settings
                        .players
                        .iter()
                        .any(|p| p.kind.is_active() && p.team == team)
                })
                .collect();
            teams.sort_by_key(|&team| std::cmp::Reverse(game.team_score(team)));
            if teams.len() <= 5 {
                for (rank, team) in teams.into_iter().enumerate() {
                    let idx = (team - 1) as usize;
                    // `create_gamenumber_sprites` team layout. The `team` sprite is
                    // 51.2x25.6 (height/width were swapped in an earlier note),
                    // centred at (210+87t,35); its ink lands at x≈186, y≈24.
                    // The team number uses the plain digit texture in a 32x32
                    // sprite centred at (246+87t,38), and the score digits sit at
                    // y=48 with their ink at y≈37.
                    let base = 87.0 * rank as f32;
                    self.font
                        .draw_label_sized("team", 184.4 + base, 22.2, 51.2, 25.6, WHITE);
                    ui::label(
                        &self.font,
                        &self.sizes,
                        &team.to_string(),
                        230.0 + base,
                        22.0,
                        1.0,
                        WHITE,
                    );
                    let text = game.team_scores[idx].to_string();
                    let step = 8.0;
                    let right_x = 186.0 + base + step * (text.len() as f32 - 1.0);
                    draw_number_scaled(
                        &self.font,
                        &self.sizes,
                        game.team_scores[idx] as i64,
                        right_x,
                        36.0,
                        step,
                        0.8,
                    );
                    // Members' colours to the right of the score digits.
                    let rows = if self
                        .game
                        .settings
                        .players
                        .iter()
                        .filter(|p| p.kind.is_active() && p.team == team)
                        .count()
                        > 6
                    {
                        2
                    } else {
                        1
                    };
                    self.draw_team_swatches(team, (base + 216.0, 36.0), 48.0, rows);
                }
            } else {
                // Port-only extension: more than five teams. Drop the `team`
                // word and compress the columns so every active team remains
                // visible without running off the 640-px frame.
                let pitch = ((640.0 - 184.0 - 60.0) / teams.len() as f32).max(20.0);
                for (column, team) in teams.iter().enumerate() {
                    let idx = (*team - 1) as usize;
                    let x = 184.0 + pitch * column as f32;
                    ui::label(
                        &self.font,
                        &self.sizes,
                        &team.to_string(),
                        x,
                        22.0,
                        0.8,
                        WHITE,
                    );
                    let text = game.team_scores[idx].to_string();
                    let step = 8.0;
                    let right_x = x + step * (text.len() as f32 - 1.0);
                    draw_number_scaled(
                        &self.font,
                        &self.sizes,
                        game.team_scores[idx] as i64,
                        right_x,
                        36.0,
                        step,
                        0.8,
                    );
                    self.draw_team_swatches(*team, (x, 50.0), pitch - 6.0, 1);
                }
            }
        }
    }

    fn draw_round_over(&self) {
        let game = &self.game;
        if let Some(result) = &game.last_result {
            if result.draw {
                ui::label(
                    &self.font,
                    &self.sizes,
                    "draw_game",
                    265.0,
                    120.0,
                    1.2,
                    WHITE,
                );
            } else if let Some(winner) = result.winner {
                let color = game.worms[winner].color_t;
                let rgb = crate::sim::grid::tcolor_rgb(color);
                ui::label(
                    &self.font,
                    &self.sizes,
                    &format!("c{:02x}{:02x}{:02x}", rgb[0], rgb[1], rgb[2]),
                    225.0,
                    117.0,
                    1.4,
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
                ui::label(&self.font, &self.sizes, "team", 196.0, 120.0, 1.2, WHITE);
                ui::label(
                    &self.font,
                    &self.sizes,
                    &format!("{}c", team),
                    266.0,
                    124.0,
                    1.2,
                    WHITE,
                );
                ui::label(
                    &self.font,
                    &self.sizes,
                    "won_this_round",
                    291.0,
                    121.0,
                    1.2,
                    WHITE,
                );
            }
        }
        let base = 1.1;
        ui::label_scaled_from_centre(
            &self.font,
            &self.sizes,
            "set_up",
            350.0,
            330.0,
            base,
            base * self.result_anim.get(ResultButton::Setup),
            WHITE,
        );
        ui::label_scaled_from_centre(
            &self.font,
            &self.sizes,
            "main_menu",
            350.0,
            350.0,
            base,
            base * self.result_anim.get(ResultButton::MainMenu),
            WHITE,
        );
        ui::label_scaled_from_centre(
            &self.font,
            &self.sizes,
            "exit_program",
            350.0,
            370.0,
            base,
            base * self.result_anim.get(ResultButton::ExitProgram),
            WHITE,
        );
        // `ProcessGamestate` state 8: every frame calls
        // `TMenuZoznam.changesizesIndexom(list, 0x4e2a, ..., 0.03*sin(elapsed*4.0) + 1.0)`.
        // The created base scale is 1.5, so the visible scale is
        // `1.5 * (1 + 0.03*sin(4t))`. It is not a hover item and not static.
        let pulse = 1.0 + 0.03 * (4.0 * self.round_over_time).sin() as f32;
        ui::label_scaled_from_centre(
            &self.font,
            &self.sizes,
            "hit_the_fire_button",
            205.0,
            200.0,
            1.5,
            1.5 * pulse,
            WHITE,
        );

        let six_bottom = game.settings.active_count() > 12;
        for (i, player) in game.settings.players.iter().enumerate() {
            if !player.kind.is_active() {
                continue;
            }
            let is_ready = player.kind != PlayerKind::Human || game.ready[i];
            let (x, y) = match i {
                0..=3 => (30.0, 95.0 + 90.0 * i as f32),
                // `ProcessGamestate`: the right column shifts from 539 to 553 when
                // the label changes from waiting to ready.
                4..=7 => (
                    if is_ready { 553.0 } else { 539.0 },
                    95.0 + 90.0 * (i - 4) as f32,
                ),
                _ => {
                    let bar_x = if six_bottom {
                        16.0 + 105.0 * (i - 8) as f32
                    } else {
                        144.0 + 90.0 * (i - 8) as f32
                    };
                    // Centre the visible label over the 83-px mana bar.
                    let name = if is_ready { "ready" } else { "waiting" };
                    let label_w = self.sizes.get(name).map(|(w, _)| w).unwrap_or(48.0);
                    (bar_x + (83.0 - label_w) * 0.5, 440.0)
                }
            };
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
        if let Err(err) = self.settings.save(&self.config_path) {
            eprintln!(
                "could not save settings to {}: {err:#}",
                self.config_path.display()
            );
        }
    }

    /// Request a track through the original fade/timer state machine.
    fn play_music(&mut self, file: &str) {
        if !self.settings.music {
            return;
        }
        let Some(def) = self.data.music.iter().find(|m| m.file == file) else {
            return;
        };
        self.music_seq.request(Track {
            file: def.file.clone(),
            fade_in: def.fade_in as f64,
            fade_out: def.fade_out as f64,
            duration: def.duration_secs as f64,
        });
    }

    fn stop_music_now(&mut self) {
        for cmd in self.music_seq.stop_now() {
            self.apply_music_cmd(cmd);
        }
    }

    fn apply_music_cmd(&mut self, cmd: MusicCmd) {
        match cmd {
            MusicCmd::Load(file) => {
                self.music.set_level(0.0);
                let path = config::assets_root().join("music").join(file);
                self.music.play(&path);
            }
            MusicCmd::Gain(g) => self.music.set_level(g),
            MusicCmd::Stop => self.music.stop(),
        }
    }

    /// Pick one of the random-rotation tracks (`play_game_music`): every
    /// track except the menu and between-rounds ones.
    fn random_music_file(&self) -> Option<String> {
        let pool: Vec<&str> = self
            .data
            .music
            .iter()
            .map(|m| m.file.as_str())
            .filter(|f| is_random_rotation_track(f))
            .collect();
        if pool.is_empty() {
            return None;
        }
        let i = crate::sim::rng::DelphiRng::from_time().range(pool.len() as u32) as usize;
        Some(pool[i].to_string())
    }

    fn start_match_music(&mut self) {
        if let Some(file) = self.random_music_file() {
            self.play_music(&file);
        }
    }

    /// Drive the music state machine, and queue a random track whenever the
    /// channel is idle in the main menu or while a round is running
    /// (`ProcessGamestate, Unit1.pas 4102-4156; 4712-4854`); no other state restarts music.
    fn update_music(&mut self, dt: f64) {
        self.music.poll();
        let active = self.music.is_playing();
        for cmd in self.music_seq.tick(dt, active) {
            self.apply_music_cmd(cmd);
        }
        self.music_retry = (self.music_retry - dt).max(0.0);
        let autostart = match self.screen {
            Screen::MainMenu => true,
            Screen::Match => self.game.phase == Phase::Playing,
            Screen::Setup | Screen::Join | Screen::About => false,
        };
        if self.settings.music
            && self.music.available()
            && self.music_seq.is_idle()
            && autostart
            && self.music_retry <= 0.0
        {
            self.music_retry = 1.0;
            self.start_match_music();
        }
    }

    /// Centred sound (UI feedback), pan 0.
    fn sound(&mut self, file: &str) {
        self.sound_at(file, None);
    }

    /// Sound panned by the source's world X (`playsoundpos`); `None` = centre.
    fn sound_at(&mut self, file: &str, x: Option<f64>) {
        if self.settings.sounds {
            let pan = x.map_or(0, |x| audio::pan_from_x(x, self.settings.stereo_swap));
            self.audio
                .play_sound(&config::assets_root().join("snd"), file, pan);
        }
    }

    fn speech(&mut self, file: &str) {
        if self.settings.speech {
            self.audio
                .play_sound(&config::assets_root().join("snd"), file, 0);
        }
    }

    /// Setup feedback for an on/off flag: `on.mp3` when it turns on, `off.mp3`
    /// when it turns off (B12: the original,
    /// `ProcessGamestate, Unit1.pas 4868-5109`, played them the other way round).
    fn flag_sound(&mut self, new_value: bool) {
        self.sound(if new_value { "on.mp3" } else { "off.mp3" });
    }
}

/// Distance between neighbouring mana bars (the original 90 px plus room for
/// the 16 px class icon of random players).
const BAR_SPACING: f32 = 102.0;
const JOIN_ROW_Y: f32 = 58.0;
const JOIN_ROW_H: f32 = 22.0;
const JOIN_UP_X: f32 = 516.0;
const JOIN_DOWN_X: f32 = 542.0;
const JOIN_FLIP_X: f32 = 572.0;
const JOIN_REMOVE_X: f32 = 600.0;

/// Tracks `play_game_music` can start: all but the menu and between-rounds
/// tracks. This includes `antipa24.mod`, which the original never plays
/// because it looks it up as `'antipa24.mod '` (trailing space, `Unit1.pas`
/// 10524); the port deliberately fixes that typo.
fn is_random_rotation_track(file: &str) -> bool {
    !matches!(file, "dlz-i1rm.xm" | "antipa38.mod")
}

#[cfg(test)]
mod music_pool_tests {
    use super::is_random_rotation_track;

    #[test]
    fn rotation_skips_menu_and_between_rounds_tracks() {
        for f in ["dlz-i1rm.xm", "antipa38.mod"] {
            assert!(!is_random_rotation_track(f));
        }
        assert!(is_random_rotation_track("poppia.xm"));
        assert!(is_random_rotation_track("antipa24.mod"));
    }
}

/// Order of a quick bind: the keys are pressed left, fire, right.
fn quick_bind_next(slot: KeySlot) -> Option<KeySlot> {
    match slot {
        KeySlot::Left => Some(KeySlot::Fire),
        KeySlot::Fire => Some(KeySlot::Right),
        KeySlot::Right => None,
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
    #[cfg(target_arch = "wasm32")]
    {
        let minutes = crate::web::local_minutes();
        ((minutes / 60) as u32, (minutes % 60) as u32)
    }
    #[cfg(all(not(unix), not(target_arch = "wasm32")))]
    {
        let secs = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH)
            .map(|d| d.as_secs())
            .unwrap_or(0);
        (((secs / 3600) % 24) as u32, ((secs / 60) % 60) as u32)
    }
}

fn draw_number(font: &Font, sizes: &LabelSizes, value: i64, right_x: f32, y: f32, step: f32) {
    draw_number_scaled(font, sizes, value, right_x, y, step, 1.0);
}

fn draw_number_scaled(
    font: &Font,
    sizes: &LabelSizes,
    value: i64,
    right_x: f32,
    y: f32,
    step: f32,
    scale: f32,
) {
    let text = value.to_string();
    let mut x = right_x - step * (text.len() as f32 - 1.0);
    for ch in text.chars() {
        ui::label(font, sizes, &ch.to_string(), x, y, scale, WHITE);
        x += step;
    }
}

/// Additive material for the fire fans: `glBlendFunc(GL_SRC_ALPHA, GL_ONE)`
/// (`TGLBFireFX.Render`). Plain vertex colours, no texture.
fn make_fire_material() -> Option<macroquad::prelude::Material> {
    use macroquad::miniquad::{BlendFactor, BlendState, BlendValue, Equation, PipelineParams};
    use macroquad::prelude::{load_material, MaterialParams, ShaderSource};

    const VERTEX: &str = r#"#version 100
    attribute vec3 position;
    attribute vec2 texcoord;
    attribute vec4 color0;
    varying lowp vec4 color;
    uniform mat4 Model;
    uniform mat4 Projection;
    void main() {
        gl_Position = Projection * Model * vec4(position, 1);
        color = color0 / 255.0;
    }"#;
    const FRAGMENT: &str = r#"#version 100
    varying lowp vec4 color;
    void main() {
        gl_FragColor = color;
    }"#;
    let blend = BlendState::new(
        Equation::Add,
        BlendFactor::Value(BlendValue::SourceAlpha),
        BlendFactor::One,
    );
    load_material(
        ShaderSource::Glsl {
            vertex: VERTEX,
            fragment: FRAGMENT,
        },
        MaterialParams {
            pipeline_params: PipelineParams {
                color_blend: Some(blend),
                ..Default::default()
            },
            ..Default::default()
        },
    )
    .map_err(|err| eprintln!("fire material unavailable: {err}"))
    .ok()
}

/// Clear the logical 640x480 frame. Called by the main loop before drawing.
pub fn clear_frame() {
    clear_background(BLACK);
}

/// Unused helper reserved for the debug browser / future overlays.
pub fn draw_border(rect: Rect, color: Color) {
    draw_rectangle(rect.x, rect.y, rect.w, rect.h, color);
    crate::ui::draw_frame(rect.x, rect.y, rect.w, rect.h, 1.0, color);
    let _ = (
        Vec2::ZERO,
        Job::None,
        GAME_COUNT_OPTIONS,
        SPEED_OPTIONS,
        PathBuf::new(),
    );
}
