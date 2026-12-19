//! Application shell and screen state machine.
//!
//! Menus use the original pre-rendered label textures; gameplay uses the
//! 608x408 raster simulation in `sim`.

use std::path::PathBuf;

use anyhow::{Context, Result};
use macroquad::input::get_char_pressed;
use macroquad::prelude::{
    clear_background, draw_line, draw_rectangle, draw_rectangle_lines, draw_texture_ex,
    get_frame_time, is_mouse_button_pressed, mouse_position, screen_height, screen_width,
    set_camera, set_default_camera, Camera2D, Color, MouseButton, Rect, Vec2, BLACK, WHITE,
};

use crate::assets::{AssetEntry, Assets};
use crate::audio::{self, AudioEngine};
use crate::command_palette::{self, CommandPalette, Item};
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
use crate::net::{self, ClientMessage, HostMessage, BTN_FIRE, BTN_LEFT, BTN_RIGHT, TICK_SECONDS};
use crate::net_bridge::{self, NetEvent};
use crate::online::{self, OnlineFocus, OnlinePhase, OnlineState, Peer};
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
    /// Browser online lobby and room setup.
    Online,
    /// Port-only advanced settings, opened from Setup and the online lobby.
    Advanced,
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

/// The options of the advanced settings page.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
enum AdvOption {
    BotSpeedup,
    InfernalFollows,
    RocketsIgnoreTeammates,
    SymmetricProbe,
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
    AdvancedBack,
    Advanced(AdvOption),
    JoinApply,
    JoinCancel,
    JoinSkip(usize),
    JoinUp(usize),
    JoinDown(usize),
    JoinFlip(usize),
    JoinRemove(usize),
}

struct AdvancedRow {
    option: AdvOption,
    text: String,
    help: &'static str,
    enabled: bool,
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
    online: OnlineState,
    online_menu: ui::OnlineMenu,
    /// F1 command palette. It pauses whatever screen is underneath while open.
    palette: CommandPalette,
    /// Whether the open palette lists commands or the sandbox job picker.
    palette_mode: PaletteMode,
    /// Index of the last palette command that ran, promoted on the next open.
    palette_recent: Option<usize>,
    snap: InputSnapshot,
    keyboards: KeyboardManager,
    mouse_x: f32,
    mouse_y: f32,
    clicked: bool,
    /// Page shown on the About screen (see `about.rs`).
    about_page: usize,

    quit: bool,
    /// Two-step in-match abort. A single Escape only asks for confirmation so
    /// an accidental key press cannot throw away a long match.
    abort_confirm: bool,
    advanced_return: Screen,
    /// Screenshot hook: where the pointer is taken to be.
    debug_pointer: Option<(f32, f32)>,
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
/// Seconds of one frame that fast-forwarded bots may use; more would only
/// trade smoothness for the same simulation throughput.
const FAST_FORWARD_BUDGET: f64 = 0.014;
const VK_TAB: u8 = 9;
const VK_Q: u8 = b'Q';
const VK_E: u8 = b'E';
const VK_W: u8 = b'W';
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

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum PaletteMode {
    Commands,
    /// `W` in the sandbox: pick the controlled worm's job from the setup order.
    SandboxJob,
}

const PALETTE_ITEMS: [Item; 3] = [
    Item {
        title: "Start sandbox",
        keywords: "debug test level",
    },
    Item {
        title: "Quit game",
        keywords: "exit close",
    },
    Item {
        title: "Latency graph: show / hide",
        keywords: "ping rtt lag network online debug overlay",
    },
];

const PALETTE_X: f32 = 70.0;
const PALETTE_Y: f32 = 112.0;
const PALETTE_W: f32 = 500.0;
const PALETTE_INPUT_H: f32 = 34.0;
const PALETTE_ROW_H: f32 = 26.0;
const PALETTE_COMMAND_ROWS: usize = 3;
const PALETTE_JOB_ROWS: usize = 10;
const PALETTE_LIST_Y: f32 = PALETTE_Y + PALETTE_INPUT_H + 4.0;

impl App {
    /// Jump straight to the setup screen (used by the screenshot hook in
    /// Screenshot hook: Setup with the volume list open.
    pub fn debug_open_volume_popup(&mut self) {
        self.debug_open_setup();
        self.modal = Some(ui::Modal::values_at(ui::ValueList::Volume, 50, 400.0, 250.0));
    }

    /// Screenshot hook: the advanced settings page.
    pub fn debug_open_advanced(&mut self) {
        self.advanced_return = Screen::Setup;
        self.screen = Screen::Advanced;
        // Over the second row, so the screenshot shows a tooltip.
        self.debug_pointer = Some((300.0, 196.0));
    }

    /// Screenshot hook: the online menu with a few open rooms.
    pub fn debug_open_online_menu(&mut self) {
        self.online.clear_lobby();
        self.online.browse_connected = true;
        self.online.server_display = "ws://localhost:8787/ws".into();
        self.online.rooms = vec![
            net_bridge::RoomInfo {
                code: "ATHH".into(),
                players: 1,
            },
            net_bridge::RoomInfo {
                code: "QWRZ".into(),
                players: 3,
            },
        ];
        self.screen = Screen::Online;
    }

    /// Screenshot hook: a populated online lobby without a server.
    pub fn debug_open_online(&mut self, host: bool) {
        self.online.clear_lobby();
        self.online.room = Some("WORM".into());
        self.online.self_peer = if host { 0 } else { 3 };
        self.online.phase = if host {
            OnlinePhase::HostLobby
        } else {
            OnlinePhase::ClientLobby
        };
        self.online.client_connected = true;
        let claim = |owner, job, team| {
            Some(online::LobbyClaim {
                owner,
                job,
                team,
                cpu: None,
            })
        };
        self.online.claims[0] = claim(0, 6, 1);
        self.online.claims[1] = claim(2, 3, 2);
        self.online.claims[2] = claim(2, 0xff, 2);
        self.online.claims[4] = claim(3, 6, 1);
        self.online.claims[5] = Some(online::LobbyClaim {
            owner: 0,
            job: 9,
            team: 2,
            cpu: Some(CpuStyle::new(
                crate::sim::settings::Personality::Attacker,
                4,
            )),
        });
        for (id, ready) in [(2u32, true), (3, false)] {
            self.online.peers.push(Peer {
                id,
                connected: true,
                ready,
                since: 0.0,
            });
        }
        self.online.settings = online::compose_settings(self.settings, &self.online.claims);
        self.screen = Screen::Online;
    }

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
        self.about_page = std::env::var("WURMIEMANIA_ABOUT_PAGE")
            .ok()
            .and_then(|v| v.parse().ok())
            .unwrap_or(0);
    }

    /// Screenshot hook: the command palette over the sandbox.
    pub fn debug_open_palette(&mut self) {
        self.start_sandbox();
        self.open_command_palette();
    }

    /// Screenshot hook: the latency graph over a match, with made-up samples
    /// (host view with three computers, or the client view).
    pub fn debug_open_latency(&mut self, host: bool) {
        self.debug_open_match();
        let monitor = &mut self.online.latency;
        monitor.visible = true;
        let now = macroquad::prelude::get_time();
        let wave = |i: usize, base: f32, spike: f32, lose: usize| -> Option<f32> {
            if lose > 0 && i % lose == lose - 1 {
                return None;
            }
            let t = i as f32;
            let mut v = base + (t * 0.9).sin() * base * 0.12 + (t * 2.3).cos() * 3.0;
            if spike > 0.0 && (i % 37) < 3 {
                v += spike;
            }
            Some(v.max(1.0))
        };
        if host {
            self.online.phase = OnlinePhase::HostMatch;
            self.online.match_owners = [255; MAX_PLAYERS];
            self.online.match_owners[..4].copy_from_slice(&[0, 1, 2, 3]);
            for i in 0..crate::latency::HISTORY {
                monitor.record_peer(1, now, wave(i, 24.0, 0.0, 0));
                monitor.record_peer(2, now, wave(i, 70.0, 90.0, 0));
                monitor.record_peer(3, now, wave(i, 130.0, 60.0, 17));
            }
        } else {
            self.online.phase = OnlinePhase::ClientMatch;
            self.online.self_peer = 1;
            self.online.match_owners = [255; MAX_PLAYERS];
            self.online.match_owners[..2].copy_from_slice(&[0, 1]);
            for i in 0..crate::latency::HISTORY {
                monitor.record_local(now, wave(i, 70.0, 90.0, 0));
            }
        }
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

    fn open_command_palette(&mut self) {
        self.palette_mode = PaletteMode::Commands;
        self.palette.open();
    }

    fn open_sandbox_job_palette(&mut self) {
        self.palette_mode = PaletteMode::SandboxJob;
        self.palette.open();
        let current = self
            .game
            .sandbox
            .as_ref()
            .map(|sb| self.game.worms[sb.controlled].job);
        if let Some(index) = current.and_then(|job| {
            Job::MENU_ORDER[..20]
                .iter()
                .position(|candidate| *candidate == job)
        }) {
            self.palette.set_selected(index);
        }
    }

    fn palette_items(&self) -> Vec<Item> {
        match self.palette_mode {
            PaletteMode::Commands => PALETTE_ITEMS.to_vec(),
            PaletteMode::SandboxJob => Job::MENU_ORDER[..20]
                .iter()
                .map(|&job| Item {
                    title: crate::sim::sandbox::job_name(job),
                    keywords: job.description().unwrap_or(""),
                })
                .collect(),
        }
    }

    fn palette_rows(&self, result_count: usize) -> usize {
        match self.palette_mode {
            PaletteMode::Commands => PALETTE_COMMAND_ROWS,
            PaletteMode::SandboxJob => result_count.clamp(1, PALETTE_JOB_ROWS),
        }
    }

    fn palette_height(&self, rows: usize) -> f32 {
        PALETTE_INPUT_H + 4.0 + PALETTE_ROW_H * rows as f32 + 22.0
    }

    fn palette_results(&self) -> Vec<usize> {
        let items = self.palette_items();
        let recent = match self.palette_mode {
            PaletteMode::Commands => self.palette_recent,
            PaletteMode::SandboxJob => None,
        };
        command_palette::filter(self.palette.query(), &items, recent)
            .into_iter()
            .filter(|&index| match self.palette_mode {
                PaletteMode::Commands => index != 0 || self.screen != Screen::Match,
                PaletteMode::SandboxJob => index < Job::MENU_ORDER.len() - 1,
            })
            .collect()
    }

    fn close_palette(&mut self) {
        self.palette.close();
    }

    fn run_palette_command(&mut self, index: usize) {
        match self.palette_mode {
            PaletteMode::SandboxJob => {
                let Some(&job) = Job::MENU_ORDER[..20].get(index) else {
                    return;
                };
                self.close_palette();
                self.game.sandbox_set_job(job);
            }
            PaletteMode::Commands => {
                if index == 0 && self.screen == Screen::Match {
                    return;
                }
                self.palette_recent = Some(index);
                self.close_palette();
                self.sound("menuclick.mp3");
                match index {
                    0 => self.start_sandbox(),
                    1 => self.quit = true,
                    2 => self.online.latency.visible = !self.online.latency.visible,
                    _ => {}
                }
            }
        }
    }

    fn tick_command_palette(&mut self) {
        if self.snap.key_pressed(27) {
            self.close_palette();
            self.sound("menuclick.mp3");
            return;
        }
        if self.snap.key_pressed(8) {
            self.palette.backspace();
        }
        if self.snap.keys[17] && self.snap.key_pressed(85) {
            self.palette.clear_query();
        }
        while let Some(ch) = get_char_pressed() {
            self.palette.insert_char(ch);
        }
        let results = self.palette_results();
        let rows = self.palette_rows(results.len());
        let palette_h = self.palette_height(rows);
        self.palette.clamp_selection(results.len());
        if self.snap.key_pressed(38) {
            self.palette.move_selection(-1, results.len());
        }
        if self.snap.key_pressed(40) {
            self.palette.move_selection(1, results.len());
        }

        if self.snap.key_pressed(13) && !results.is_empty() {
            let index = results[self.palette.selected()];
            self.run_palette_command(index);
            return;
        }

        if self.clicked {
            let row = ((self.mouse_y - PALETTE_LIST_Y) / PALETTE_ROW_H) as i32;
            let inside_rows = row >= 0
                && (row as usize) < rows
                && self.mouse_x >= PALETTE_X
                && self.mouse_x <= PALETTE_X + PALETTE_W;
            if inside_rows {
                let first = palette_visible_start(self.palette.selected(), results.len(), rows);
                let position = first + row as usize;
                if position < results.len() {
                    let index = results[position];
                    self.run_palette_command(index);
                    return;
                }
            }
            let outside = self.mouse_x < PALETTE_X
                || self.mouse_x > PALETTE_X + PALETTE_W
                || self.mouse_y < PALETTE_Y
                || self.mouse_y > PALETTE_Y + palette_h;
            if outside {
                self.close_palette();
            }
        }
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
        if self.snap.key_pressed(VK_W) {
            self.open_sandbox_job_palette();
            self.sound("menuclick.mp3");
            return;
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
            ctl.job.menu_position().unwrap_or(0),
            crate::sim::sandbox::job_name(ctl.job).to_uppercase(),
            if sb.infinite_mana { "INF" } else { "NORMAL" },
            if sb.all_move { "MOVE" } else { "FROZEN" },
        );
        let line2 = "TAB WORM  Q/E JOB  W JOB LIST  M MANA  F OTHERS MOVE  R RESET  T RESPAWN  ESC ESC EXIT";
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
            online: OnlineState::default(),
            online_menu: ui::OnlineMenu::new(),
            palette: CommandPalette::new(),
            palette_mode: PaletteMode::Commands,
            palette_recent: None,
            snap: InputSnapshot::default(),
            keyboards,
            mouse_x: 0.0,
            mouse_y: 0.0,
            clicked: false,
            about_page: 0,
            quit: false,
            abort_confirm: false,
            advanced_return: Screen::Setup,
            debug_pointer: None,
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
        // Typed characters queue up until somebody reads them. Only a text box
        // that is open right now may read them; everything typed while playing
        // or in menus is thrown away, so it cannot pour into a box later.
        let wants_text = self.palette.is_open()
            || (self.screen == Screen::Online && self.online.focus != OnlineFocus::None);
        if !wants_text {
            while get_char_pressed().is_some() {}
        }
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
        self.poll_online_events();

        if self.snap.key_pressed(112) {
            if self.palette.is_open() {
                self.close_palette();
            } else {
                self.open_command_palette();
            }
            self.sound("menuclick.mp3");
            return;
        }
        if self.palette.is_open() {
            self.tick_command_palette();
            return;
        }

        // F8: the advanced settings, from everywhere F2 opens Setup (and from
        // Setup, the online lobby and its in-match editor); not during play.
        // F8 again goes back.
        if self.snap.key_pressed(119) && self.modal.is_none() {
            let reachable = matches!(self.screen, Screen::Setup | Screen::MainMenu | Screen::About)
                || (self.screen == Screen::Online
                    && (self.online.in_lobby() || self.roster_editing()))
                || (self.screen == Screen::Match
                    && (self.abort_confirm
                        || matches!(self.game.phase, Phase::RoundOver | Phase::MatchOver)));
            if reachable {
                self.open_advanced();
                return;
            }
            if self.screen == Screen::Advanced {
                self.leave_advanced();
                return;
            }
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
        self.sync_host_pause();
        if self.abort_confirm && self.screen != Screen::Advanced {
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
                if self.online.in_match() {
                    // Online: the match keeps running under the pause menu,
                    // so run the whole match frame (view, sounds, phases),
                    // not just the simulation steps. A click belongs to the
                    // pause menu, not to the result buttons underneath it.
                    self.clicked = false;
                    self.snap.mouse_clicked = false;
                    self.tick_match(dt);
                    self.update_view(dt);
                }
                if self.snap.key_pressed(113) || clicked == Some(PortButton::PauseSetup) {
                    // Setup from the pause menu: keys swap at once, the
                    // roster changes from the next round.
                    if self.online.in_match() {
                        self.open_roster_editor();
                    } else {
                        self.abort_confirm = false;
                        self.open_setup_between_rounds();
                    }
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
            Screen::Advanced => {
                if self.online.in_match() {
                    // The online match runs on behind this page.
                    self.tick_online_match_step(dt);
                }
                self.tick_advanced();
            }
            Screen::Online => self.tick_online(dt),
            Screen::About => self.tick_about(),
            Screen::Match => self.tick_match(dt),
        }

        if self.screen == Screen::Match {
            self.update_view(dt);
        }
    }

    /// Redraw the playfield texture from the state that is shown.
    fn update_view(&mut self, dt: f64) {
        let mut local_mask = 0u16;
        for slot in self.local_match_slots() {
            local_mask |= 1 << slot;
        }
        let predicted = self
            .online
            .pred
            .confirmed
            .as_deref()
            .filter(|_| {
                self.online.phase == OnlinePhase::ClientMatch
                    && !self.online.pred.local_hist.is_empty()
            })
            .map(|confirmed| (confirmed, local_mask));
        self.view
            .update(&self.game, dt, self.settings.background_effect, predicted);
    }

    fn tick_about(&mut self) {
        let last = crate::about::page_count() - 1;
        let hit = if self.clicked {
            crate::about::hit(&self.font, self.mouse_x, self.mouse_y)
        } else {
            None
        };
        if self.snap.key_pressed(113) {
            self.open_setup_from_menu();
            self.play_music("dlz-i1rm.xm");
        } else if self.snap.key_pressed(39) || matches!(hit, Some(crate::about::Hit::Next)) {
            if self.about_page < last {
                self.about_page += 1;
                self.sound("menuclick.mp3");
            }
        } else if self.snap.key_pressed(37) || matches!(hit, Some(crate::about::Hit::Prev)) {
            if self.about_page > 0 {
                self.about_page -= 1;
                self.sound("menuclick.mp3");
            }
        } else if let Some(crate::about::Hit::Section(section)) = hit {
            self.about_page = crate::about::first_page_of(section);
            self.sound("menuclick.mp3");
        } else if matches!(hit, Some(crate::about::Hit::Back)) || self.snap.key_pressed(27) {
            self.screen = Screen::MainMenu;
            self.sound("menuclick.mp3");
            self.play_music("dlz-i1rm.xm");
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
            self.game.adopt_rules(&self.settings);
            self.screen = Screen::Match;
        } else {
            self.enter_main_menu();
        }
        self.sound("menuclick.mp3");
    }

    /// Host: end the match for everybody and return to the lobby with the
    /// same room, players and rules, ready to start again.
    fn host_back_to_lobby(&mut self) {
        let bytes = HostMessage::ToLobby.encode();
        for peer in self.online.peers.iter().filter(|peer| peer.connected) {
            net_bridge::send(peer.id, &bytes);
        }
        net_bridge::lock_room(false);
        // Players of computers that left during the match are gone.
        let present: Vec<u32> = self
            .online
            .peers
            .iter()
            .filter(|peer| peer.connected)
            .map(|peer| peer.id)
            .collect();
        for claim in &mut self.online.claims {
            if claim.is_some_and(|c| c.owner != 0 && !present.contains(&c.owner)) {
                *claim = None;
            }
        }
        self.online.peers.retain(|peer| peer.connected);
        self.online.host_session = None;
        self.online.paused = false;
        self.online.incoming_ticks.clear();
        self.online.last_lobby_sent.clear();
        self.online.local_ready = false;
        self.online.phase = OnlinePhase::HostLobby;
        self.online.match_owners = [255; MAX_PLAYERS];
        self.abort_confirm = false;
        self.modal = None;
        self.screen = Screen::Online;
        self.game.phase = Phase::MainMenu;
        self.refresh_host_lobby_settings();
        self.sound("menuclick.mp3");
        self.play_music("dlz-i1rm.xm");
    }

    /// Client: the host went back to the lobby.
    fn client_to_lobby(&mut self) {
        self.online.client_session = None;
        self.online.pred = online::Prediction::default();
        self.online.paused = false;
        self.online.incoming_ticks.clear();
        self.online.local_ready = false;
        self.online.match_owners = [255; MAX_PLAYERS];
        self.online.phase = OnlinePhase::ClientLobby;
        self.online.status = "Back in the lobby".into();
        self.abort_confirm = false;
        self.modal = None;
        self.screen = Screen::Online;
        self.game.phase = Phase::MainMenu;
        self.play_music("dlz-i1rm.xm");
    }

    fn enter_main_menu(&mut self) {
        self.restore_borrowed();
        if self.online.phase != OnlinePhase::Menu {
            net_bridge::disconnect();
            self.online.clear_lobby();
        }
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

    fn open_online(&mut self) {
        self.sound("menuclick.mp3");
        self.modal = None;
        self.quick_bind = false;
        net_bridge::disconnect();
        self.online.clear_lobby();
        self.online.room = None;
        self.online.settings = online::normalized(self.settings);
        self.online.phase = OnlinePhase::Menu;
        self.screen = Screen::Online;
        net_bridge::connect(self.online.server_url.trim());
    }

    fn reconnect_browse(&mut self) {
        net_bridge::disconnect();
        self.online.clear_lobby();
        self.online.error = None;
        self.online.status = "Connecting to server...".into();
        self.screen = Screen::Online;
        net_bridge::connect(self.online.server_url.trim());
    }

    fn leave_online_to_main(&mut self) {
        self.restore_borrowed();
        self.modal = None;
        self.quick_bind = false;
        net_bridge::disconnect();
        self.online.clear_lobby();
        self.screen = Screen::MainMenu;
        self.game.phase = Phase::MainMenu;
        self.sound("menuclick.mp3");
        self.play_music("dlz-i1rm.xm");
    }

    fn fail_online(&mut self, message: &str) {
        self.modal = None;
        self.quick_bind = false;
        net_bridge::disconnect();
        self.online.clear_lobby();
        self.online.error = Some(message.to_string());
        self.screen = Screen::Online;
        self.game.phase = Phase::MainMenu;
        self.play_music("dlz-i1rm.xm");
        // Reopen the room browser so the player can retry without backing out.
        net_bridge::connect(self.online.server_url.trim());
    }

    /// Hosting with no server reachable: run the signalling server inside
    /// this game, so a LAN needs no setup. Only for the automatic address; a
    /// server the player typed is never replaced.
    fn start_local_server_if_needed(&mut self) {
        #[cfg(not(target_arch = "wasm32"))]
        {
            if self.online.browse_connected
                || !self.online.server_url.trim().is_empty()
                || std::env::var_os("WURMIEMANIA_SIGNAL").is_some()
                || self.online.local_server.is_some()
            {
                return;
            }
            let addr = std::net::SocketAddr::from(([0, 0, 0, 0], 8787));
            // A port already in use is fine: another copy is serving.
            if let Ok(bound) = crate::signal_server::spawn(addr) {
                self.online.local_server = Some(bound);
            }
        }
    }

    fn start_host_connect(&mut self) {
        self.online.error = None;
        self.online.focus = OnlineFocus::None;
        self.online.phase = OnlinePhase::ConnectingHost;
        self.start_local_server_if_needed();
        if self.online.browse_connected {
            self.online.status = "Creating room...".into();
            net_bridge::create_room();
        } else {
            self.online.status = "Connecting to signalling server...".into();
            net_bridge::connect(self.online.server_url.trim());
        }
    }

    fn start_join_connect(&mut self) {
        let code = self.online.code_input.trim().to_ascii_uppercase();
        if code.len() != 4 || !code.bytes().all(|b| b.is_ascii_uppercase()) {
            self.online.error = Some("Enter the four-letter room code".into());
            self.online.focus = OnlineFocus::Code;
            return;
        }
        self.online.code_input = code.clone();
        self.online.error = None;
        self.online.focus = OnlineFocus::None;
        self.online.phase = OnlinePhase::ConnectingJoin;
        if self.online.browse_connected {
            self.online.status = "Joining room...".into();
            net_bridge::join_room(&code);
        } else {
            self.online.status = "Connecting to signalling server...".into();
            net_bridge::connect(self.online.server_url.trim());
        }
    }

    fn send_client_ready(&self) {
        let msg = ClientMessage::Ready {
            ready: self.online.local_ready,
        };
        net_bridge::send(0, &msg.encode());
    }

    fn local_match_slots(&self) -> Vec<usize> {
        (0..MAX_PLAYERS)
            .filter(|&slot| self.online.match_owners[slot] == self.online.self_peer as u8)
            .collect()
    }

    fn refresh_host_lobby_settings(&mut self) {
        self.online.settings = online::compose_settings(self.settings, &self.online.claims);
        // Any rule/roster change invalidates previous READY acknowledgements.
        for peer in &mut self.online.peers {
            peer.ready = false;
        }
        self.online.lobby_dirty = true;
    }

    fn send_client_roster(&self) {
        let claims: Vec<crate::net::SlotClaim> = self
            .online
            .claims
            .iter()
            .enumerate()
            .filter_map(|(slot, claim)| {
                let claim = (*claim)?;
                (claim.owner == self.online.self_peer).then_some(crate::net::SlotClaim {
                    slot: slot as u8,
                    job: claim.job,
                    team: claim.team,
                })
            })
            .collect();
        let message = ClientMessage::Roster { claims };
        net_bridge::send(0, &message.encode());
    }

    fn local_roster_changed(&mut self) {
        if self.online.local_ready {
            self.online.local_ready = false;
            if self.online.phase == OnlinePhase::ClientLobby {
                self.send_client_ready();
            }
        }
        if self.online.phase == OnlinePhase::HostLobby {
            self.refresh_host_lobby_settings();
        } else if matches!(
            self.online.phase,
            OnlinePhase::ClientLobby | OnlinePhase::ClientMatch
        ) {
            self.send_client_roster();
        } else if self.online.phase == OnlinePhase::HostMatch {
            self.host_apply_roster_change();
        }
    }

    fn host_can_start(&self) -> bool {
        if self.online.phase != OnlinePhase::HostLobby || self.online.peers.is_empty() {
            return false;
        }
        if self
            .online
            .peers
            .iter()
            .any(|peer| !peer.connected || !peer.ready)
        {
            return false;
        }
        let mut players = 0;
        let mut teams = [false; MAX_TEAMS + 1];
        for claim in self.online.claims.iter().flatten() {
            players += 1;
            if (1..=MAX_TEAMS as u8).contains(&claim.team) {
                teams[claim.team as usize] = true;
            }
        }
        if players < 2 {
            return false;
        }
        if self.online.mode == MatchMode::TeamDeathmatch
            && teams.iter().filter(|&&present| present).count() < 2
        {
            return false;
        }
        true
    }

    fn send_lobby_updates(&mut self) {
        let settings = self.online.settings.encode();
        let mode = net::mode_code(self.online.mode);
        let mut owners = [255u8; MAX_PLAYERS];
        for (slot, claim) in self.online.claims.iter().enumerate() {
            if let Some(claim) = claim {
                owners[slot] = claim.owner as u8;
            }
        }
        let peers = self.online.peers.clone();
        let mut last = Vec::new();
        for peer in peers.into_iter().filter(|peer| peer.connected) {
            let bytes = HostMessage::Lobby {
                settings,
                mode,
                owners,
            }
            .encode();
            let unchanged = self
                .online
                .last_lobby_sent
                .iter()
                .any(|(id, old)| *id == peer.id && *old == bytes);
            if unchanged {
                last.push((peer.id, bytes));
            } else if net_bridge::send(peer.id, &bytes) {
                last.push((peer.id, bytes));
            }
        }
        self.online.last_lobby_sent = last;
        self.online.lobby_dirty = false;
    }

    fn start_host_match(&mut self) {
        if !self.host_can_start() {
            return;
        }
        self.online.latency.reset();
        let settings = online::compose_settings(self.settings, &self.online.claims);
        let mode = self.online.mode;
        let seed =
            ((macroquad::prelude::get_time() * 1_000_000.0) as u64 ^ 0x9e37_79b9_7f4a_7c15) as u32;
        let mut occupied = 0u16;
        let mut match_owners = [255u8; MAX_PLAYERS];
        for (slot, claim) in self.online.claims.iter().enumerate() {
            // Computer opponents are played by the simulation: nobody sends
            // input for them.
            if let Some(claim) = claim.filter(|claim| claim.cpu.is_none()) {
                occupied |= 1 << slot;
                match_owners[slot] = claim.owner as u8;
            }
        }
        let mut session = crate::net::HostSession::new(occupied);
        let start = session.start_match(settings, mode, seed, match_owners);
        net_bridge::lock_room(true);
        let bytes = start.encode();
        for peer in self.online.peers.iter().filter(|peer| peer.connected) {
            net_bridge::send(peer.id, &bytes);
        }
        self.game = Game::with_seed(settings, seed);
        self.game.start_match(mode);
        self.online.settings = settings;
        self.online.host_session = Some(session);
        self.online.match_owners = match_owners;
        self.online.local_ready = true;
        self.online.phase = OnlinePhase::HostMatch;
        self.online.paused = false;
        self.modal = None;
        self.online.incoming_ticks.clear();
        self.online.tick_accumulator = 0.0;
        self.online.prev_fire = [false; MAX_PLAYERS];
        self.online.last_sent_input = None;
        self.online.peer_input_seq.clear();
        self.screen = Screen::Match;
        self.last_countdown = None;
        self.last_phase = Phase::MainMenu;
        self.sound("menuclick.mp3");
    }

    fn start_client_match(&mut self, message: &HostMessage) -> Result<(), String> {
        self.online.latency.reset();
        let match_owners = match message {
            HostMessage::StartMatch { owners, .. } => *owners,
            _ => [255u8; MAX_PLAYERS],
        };
        let mut session = crate::net::ClientSession::new(0);
        let game = session
            .receive_start(message)
            .map_err(|err| format!("could not start online match: {err:?}"))?;
        self.online.settings = game.settings;
        self.online.client_session = Some(session);
        self.online.match_owners = match_owners;
        self.online.local_ready = false;
        self.online.phase = OnlinePhase::ClientMatch;
        self.modal = None;
        self.online.incoming_ticks.clear();
        self.online.prev_fire = [false; MAX_PLAYERS];
        self.online.last_sent_input = None;
        self.online.input_seq = 0;
        self.game = game.clone();
        self.online.pred = online::Prediction::default();
        self.online.paused = false;
        self.online.pred.confirmed = Some(Box::new(game));
        self.screen = Screen::Match;
        self.last_countdown = None;
        self.last_phase = Phase::MainMenu;
        self.sound("menuclick.mp3");
        Ok(())
    }

    /// Rebuild the claim table from the settings and owner map the host sent.
    fn claims_from_wire(
        settings: &Settings,
        owners: &[u8; MAX_PLAYERS],
    ) -> [Option<online::LobbyClaim>; MAX_PLAYERS] {
        let mut claims = [None; MAX_PLAYERS];
        for (slot, &owner) in owners.iter().enumerate() {
            let setup = settings.players[slot];
            if owner == 255 && setup.kind != PlayerKind::Cpu {
                continue;
            }
            claims[slot] = Some(online::LobbyClaim {
                owner: if owner == 255 { 0 } else { owner as u32 },
                job: setup.job,
                team: setup.team,
                cpu: (setup.kind == PlayerKind::Cpu).then(|| setup.cpu_style()),
            });
        }
        claims
    }

    /// Validate and apply one computer's full roster. Returns whether the
    /// claim table changed.
    fn apply_peer_roster(&mut self, peer: u32, claims: Vec<crate::net::SlotClaim>) -> bool {
        let member = self
            .online
            .peers
            .iter()
            .any(|p| p.id == peer && p.connected);
        if !member {
            return false;
        }
        let mut seen = [false; MAX_PLAYERS];
        let valid = claims.iter().all(|claim| {
            let slot = claim.slot as usize;
            let okay_job = claim.job == 0xff || (1..=20).contains(&claim.job);
            let okay_team = (1..=MAX_TEAMS as u8).contains(&claim.team);
            if slot >= MAX_PLAYERS || !okay_job || !okay_team || seen[slot] {
                return false;
            }
            seen[slot] = true;
            true
        });
        if !valid {
            return false;
        }
        let mut next = self.online.claims;
        for slot in next.iter_mut() {
            if slot.is_some_and(|claim| claim.owner == peer) {
                *slot = None;
            }
        }
        for claim in claims {
            let slot = claim.slot as usize;
            if next[slot].is_some() {
                // Somebody else holds it: the sender learns from the next
                // roster/lobby update.
                self.online.lobby_dirty = true;
                return false;
            }
            next[slot] = Some(online::LobbyClaim {
                owner: peer,
                job: claim.job,
                team: claim.team,
                cpu: None,
            });
        }
        let changed = next != self.online.claims;
        self.online.claims = next;
        changed
    }

    /// Host, mid-match: take the current claims as the roster, apply them to
    /// the simulation and tell every computer at the same point of the tick
    /// stream.
    fn host_apply_roster_change(&mut self) {
        let settings = online::compose_settings(self.settings, &self.online.claims);
        let mut occupied = 0u16;
        let mut owners = [255u8; MAX_PLAYERS];
        for (slot, claim) in self.online.claims.iter().enumerate() {
            if let Some(claim) = claim.filter(|claim| claim.cpu.is_none()) {
                occupied |= 1 << slot;
                owners[slot] = claim.owner as u8;
            }
        }
        if let Some(session) = self.online.host_session.as_mut() {
            session.set_occupied(occupied);
        }
        self.online.match_owners = owners;
        net::apply_roster(&mut self.game, &settings);
        let bytes = HostMessage::Roster {
            settings: settings.encode(),
            owners,
        }
        .encode();
        for peer in self.online.peers.iter().filter(|peer| peer.connected) {
            net_bridge::send(peer.id, &bytes);
        }
        self.online.settings = settings;
    }

    /// Host, during a match: a computer left or dropped. Its players are
    /// removed through the normal roster change, so the next round-over screen
    /// no longer waits for a fire press nobody can give.
    fn host_drop_peer(&mut self, peer: u32) {
        if let Some(session) = self.online.host_session.as_mut() {
            for (slot, owner) in self.online.match_owners.iter().enumerate() {
                if *owner == peer as u8 {
                    session.clear_slot(slot);
                }
            }
        }
        self.online.peer_input_seq.retain(|(id, _)| *id != peer);
        if let Some(info) = self.online.peers.iter_mut().find(|p| p.id == peer) {
            info.connected = false;
        }
        for claim in &mut self.online.claims {
            if claim.is_some_and(|c| c.owner == peer) {
                *claim = None;
            }
        }
        self.host_apply_roster_change();
    }

    fn handle_online_message(&mut self, peer: u32, bytes: &[u8]) {
        match self.online.phase {
            OnlinePhase::HostLobby => match ClientMessage::decode(bytes) {
                Ok(ClientMessage::Ready { ready }) => {
                    if let Some(info) = self.online.peers.iter_mut().find(|p| p.id == peer) {
                        info.ready = ready;
                        self.online.lobby_dirty = true;
                    }
                }
                Ok(ClientMessage::Roster { claims }) => {
                    if self.apply_peer_roster(peer, claims) {
                        self.refresh_host_lobby_settings();
                    }
                }
                _ => {}
            },
            OnlinePhase::HostMatch => {
                let Ok(message) = ClientMessage::decode(bytes) else {
                    return;
                };
                match message {
                    ClientMessage::Input { seq, inputs } => {
                        let last = self
                            .online
                            .peer_input_seq
                            .iter()
                            .find_map(|&(id, seq)| (id == peer).then_some(seq));
                        if last.is_some_and(|last| seq <= last) {
                            return;
                        }
                        if let Some(entry) = self
                            .online
                            .peer_input_seq
                            .iter_mut()
                            .find(|(id, _)| *id == peer)
                        {
                            entry.1 = seq;
                        } else {
                            self.online.peer_input_seq.push((peer, seq));
                        }
                        if let Some(session) = self.online.host_session.as_mut() {
                            for (slot, input) in inputs {
                                let slot = slot as usize;
                                if slot < MAX_PLAYERS
                                    && self.online.match_owners[slot] == peer as u8
                                {
                                    let _ = session.set_input(slot, input);
                                }
                            }
                        }
                    }
                    ClientMessage::Ping { nonce, rtt_ms } => {
                        net_bridge::send(peer, &HostMessage::Pong { nonce }.encode());
                        let sample = match rtt_ms {
                            crate::net::RTT_NONE => None,
                            crate::net::RTT_LOST => Some(None),
                            ms => Some(Some(f32::from(ms))),
                        };
                        if let Some(sample) = sample {
                            let now = macroquad::prelude::get_time();
                            self.online.latency.record_peer(peer, now, sample);
                        }
                    }
                    ClientMessage::Roster { claims } => {
                        // Always answer, so a refused claim is corrected on the
                        // sender's screen too.
                        self.apply_peer_roster(peer, claims);
                        self.host_apply_roster_change();
                    }
                    ClientMessage::Leave => self.host_drop_peer(peer),
                    _ => {}
                }
            }
            OnlinePhase::ClientLobby => {
                let Ok(message) = HostMessage::decode(bytes) else {
                    return;
                };
                match message {
                    HostMessage::Lobby {
                        settings,
                        mode,
                        owners,
                    } => {
                        let Ok(settings) = Settings::decode(&settings) else {
                            return;
                        };
                        let Ok(mode) = net::mode_from_code(mode) else {
                            return;
                        };
                        let mut claims = [None; MAX_PLAYERS];
                        for (slot, &owner) in owners.iter().enumerate() {
                            if owner == 255 {
                                continue;
                            }
                            let setup = settings.players[slot];
                            claims[slot] = Some(online::LobbyClaim {
                                owner: owner as u32,
                                job: setup.job,
                                team: setup.team,
                                cpu: (setup.kind == PlayerKind::Cpu).then(|| setup.cpu_style()),
                            });
                        }
                        let changed = settings != self.online.settings
                            || mode != self.online.mode
                            || claims != self.online.claims;
                        self.online.settings = settings;
                        self.online.mode = mode;
                        self.online.claims = claims;
                        if changed && self.online.local_ready {
                            self.online.local_ready = false;
                            self.send_client_ready();
                        }
                    }
                    message @ HostMessage::StartMatch { .. } => {
                        if let Err(err) = self.start_client_match(&message) {
                            self.online.error = Some(err);
                        }
                    }
                    _ => {}
                }
            }
            OnlinePhase::ClientMatch => match HostMessage::decode(bytes) {
                Ok(message @ (HostMessage::Tick { .. } | HostMessage::Roster { .. })) => {
                    self.online.incoming_ticks.push(message);
                }
                Ok(HostMessage::Pong { nonce }) => {
                    if let Some((sent_nonce, sent)) = self.online.pred.ping_sent {
                        if sent_nonce == nonce {
                            let now = macroquad::prelude::get_time();
                            let rtt = (now - sent).max(0.0);
                            self.online.pred.add_rtt(rtt);
                            self.online.pred.ping_sent = None;
                            let ms = (rtt * 1000.0) as f32;
                            self.online.latency.record_local(now, Some(ms));
                            self.online.pred.last_rtt_ms = ms.round().min(60000.0) as u16;
                        }
                    }
                }
                Ok(HostMessage::Pause { paused }) => {
                    self.online.paused = paused;
                    self.online.pred.pending_pressed = [false; MAX_PLAYERS];
                    self.online.prev_fire = [false; MAX_PLAYERS];
                }
                Ok(HostMessage::ToLobby) => self.client_to_lobby(),
                _ => {}
            },
            _ => {}
        }
    }

    fn handle_online_event(&mut self, event: NetEvent) {
        match event {
            NetEvent::Server(url) => self.online.server_display = url,
            NetEvent::Open => match self.online.phase {
                OnlinePhase::Menu => {
                    self.online.browse_connected = true;
                    self.online.status.clear();
                    self.online.last_room_refresh = 0.0;
                    net_bridge::list_rooms();
                }
                OnlinePhase::ConnectingHost => {
                    net_bridge::create_room();
                    self.online.status = "Creating room...".into();
                }
                OnlinePhase::ConnectingJoin => {
                    net_bridge::join_room(self.online.code_input.trim());
                    self.online.status = "Joining room...".into();
                }
                _ => {}
            },
            NetEvent::Closed => {
                // Established WebRTC channels keep working without signalling.
                if self.online.phase == OnlinePhase::Menu {
                    self.online.browse_connected = false;
                    self.online.rooms.clear();
                    if self.online.status.is_empty() {
                        self.online.status = "Could not connect to the signalling server".into();
                    }
                } else if !self.online.in_match() {
                    self.fail_online("Disconnected from the signalling server");
                }
            }
            NetEvent::Room { code, peer } => {
                if !matches!(
                    self.online.phase,
                    OnlinePhase::ConnectingHost | OnlinePhase::ConnectingJoin
                ) {
                    return;
                }
                self.online.room = Some(code);
                self.online.self_peer = peer;
                self.online.rooms.clear();
                self.online.client_connected = false;
                if self.online.phase == OnlinePhase::ConnectingHost {
                    self.online.phase = OnlinePhase::HostLobby;
                    self.online.peers.clear();
                    self.online.claims = [None; MAX_PLAYERS];
                    self.online.self_peer = 0;
                    self.online.mode = MatchMode::Deathmatch;
                    self.refresh_host_lobby_settings();
                    self.online.status = "Waiting for computers to join".into();
                } else {
                    self.online.phase = OnlinePhase::ClientLobby;
                    self.online.claims = [None; MAX_PLAYERS];
                    self.online.local_ready = false;
                    self.online.status = "Connected. Waiting for host settings...".into();
                }
            }
            NetEvent::PeerJoined(peer) => {
                if self.online.phase == OnlinePhase::HostLobby
                    && !self.online.peers.iter().any(|p| p.id == peer)
                {
                    self.online.peers.push(Peer {
                        id: peer,
                        connected: false,
                        ready: false,
                        since: macroquad::prelude::get_time(),
                    });
                    self.online.status = format!("Peer {peer} connected to the room");
                }
            }
            NetEvent::PeerReady(peer) => {
                if self.online.phase == OnlinePhase::HostLobby {
                    if let Some(info) = self.online.peers.iter_mut().find(|p| p.id == peer) {
                        info.connected = true;
                        self.online.lobby_dirty = true;
                    }
                } else if self.online.phase == OnlinePhase::ClientLobby && peer == 0 {
                    self.online.client_connected = true;
                    self.online.local_ready = false;
                    self.online.status = "Connected to the host".into();
                    self.send_client_roster();
                    self.send_client_ready();
                }
            }
            NetEvent::PeerLeft(peer) => match self.online.phase {
                OnlinePhase::HostLobby => {
                    self.online.peers.retain(|p| p.id != peer);
                    for claim in &mut self.online.claims {
                        if claim.map(|c| c.owner) == Some(peer) {
                            *claim = None;
                        }
                    }
                    self.refresh_host_lobby_settings();
                }
                OnlinePhase::HostMatch => {
                    self.host_drop_peer(peer);
                    self.online.peers.retain(|p| p.id != peer);
                    self.online.latency.forget_peer(peer);
                }
                OnlinePhase::ClientLobby | OnlinePhase::ClientMatch if peer == 0 => {
                    self.fail_online("The host left the game");
                }
                _ => {}
            },
            NetEvent::RoomClosed => {
                if matches!(
                    self.online.phase,
                    OnlinePhase::ClientLobby | OnlinePhase::ClientMatch
                ) {
                    self.fail_online("The room was closed");
                }
            }
            NetEvent::Rooms(rooms) => {
                if self.online.phase == OnlinePhase::Menu {
                    self.online.rooms = rooms;
                }
            }
            NetEvent::Error(message) => {
                if self.online.phase == OnlinePhase::Menu {
                    self.online.status = message;
                } else if matches!(
                    self.online.phase,
                    OnlinePhase::ConnectingHost | OnlinePhase::ConnectingJoin
                ) {
                    self.fail_online(&message);
                } else {
                    self.online.error = Some(message);
                }
            }
            NetEvent::Message { peer, bytes } => self.handle_online_message(peer, &bytes),
        }
    }

    fn poll_online_events(&mut self) {
        for event in net_bridge::poll() {
            self.handle_online_event(event);
        }
    }

    fn tick_online_text(&mut self) {
        if self.online.focus == OnlineFocus::None {
            return;
        }
        if self.snap.key_pressed(27) {
            self.online.focus = OnlineFocus::None;
            return;
        }
        if self.snap.key_pressed(8) {
            match self.online.focus {
                OnlineFocus::Code => {
                    self.online.code_input.pop();
                }
                OnlineFocus::Server => {
                    self.online.server_url.pop();
                }
                OnlineFocus::None => {}
            }
        }
        while let Some(ch) = get_char_pressed() {
            if !(ch.is_ascii_graphic() || ch == ' ') {
                continue;
            }
            match self.online.focus {
                OnlineFocus::Code => {
                    let upper = ch.to_ascii_uppercase();
                    if upper.is_ascii_alphabetic() && self.online.code_input.len() < 4 {
                        self.online.code_input.push(upper);
                    }
                }
                OnlineFocus::Server => {
                    if self.online.server_url.len() < 120 {
                        self.online.server_url.push(ch);
                    }
                }
                OnlineFocus::None => {}
            }
        }
        if self.snap.key_pressed(13) {
            match self.online.focus {
                OnlineFocus::Code => self.start_join_connect(),
                OnlineFocus::Server => {
                    self.online.focus = OnlineFocus::None;
                    self.reconnect_browse();
                }
                OnlineFocus::None => {}
            }
        }
    }

    /// Who holds each colour, as the local computer shows it in the table.
    fn lobby_roster(&self) -> [ui::RowOwner; MAX_PLAYERS] {
        let me = self.online.self_peer;
        std::array::from_fn(|slot| match self.online.claims[slot] {
            None => ui::RowOwner::Free,
            Some(claim) if claim.owner == me => ui::RowOwner::Mine,
            Some(claim) => ui::RowOwner::Other {
                name: if claim.cpu.is_some() {
                    "cpu".to_string()
                } else if claim.owner == 0 {
                    "host".to_string()
                } else {
                    format!("pc_{}", claim.owner.min(14))
                },
                team: claim.team,
                job: Job::from_code(claim.job).label().to_string(),
                cpu: claim.cpu.map(|style| {
                    (
                        style.personality.short_label().to_string(),
                        style.difficulty_label().to_string(),
                    )
                }),
            },
        })
    }

    /// Rules the lobby shows: the host edits its own, everybody else sees the
    /// host's.
    fn lobby_rules(&self) -> &Settings {
        if matches!(
            self.online.phase,
            OnlinePhase::HostLobby | OnlinePhase::HostMatch
        ) {
            &self.settings
        } else {
            &self.online.settings
        }
    }

    /// The lobby reuses the setup screen's popups. Team and job live in the
    /// local player records of the colours this computer owns, so after a
    /// popup closes they are copied into the claims that go to the host.
    fn sync_claims_from_local(&mut self) {
        let me = self.online.self_peer;
        let mut changed = false;
        for slot in 0..MAX_PLAYERS {
            let Some(claim) = self.online.claims[slot].as_mut() else {
                continue;
            };
            if claim.owner != me {
                continue;
            }
            let setup = self.settings.players[slot];
            let team = setup.team.clamp(1, MAX_TEAMS as u8);
            if claim.job != setup.job || claim.team != team {
                claim.job = setup.job;
                claim.team = team;
                changed = true;
            }
        }
        if changed {
            self.local_roster_changed();
        }
        // Only what the match is made of counts: volume, music and the other
        // local options must not send a roster update to everybody.
        if online::match_relevant(online::compose_settings(self.settings, &self.online.claims))
            != online::match_relevant(self.online.settings)
        {
            if self.online.phase == OnlinePhase::HostLobby {
                self.refresh_host_lobby_settings();
            } else if self.online.phase == OnlinePhase::HostMatch {
                // A rule the host changed during the match.
                self.host_apply_roster_change();
            }
        }
    }

    /// Take the difficulty chosen in the popup back into the claim and give
    /// the local player record back.
    fn finish_cpu_edit(&mut self) {
        let Some((slot, original)) = self.online.cpu_edit.take() else {
            return;
        };
        let style = self.settings.players[slot].cpu_style();
        if let Some(claim) = self.online.claims[slot].as_mut() {
            claim.cpu = Some(style);
        }
        self.settings.players[slot] = original;
        self.save_settings();
        self.local_roster_changed();
    }

    fn tick_lobby_input(&mut self) {
        if let Some(modal) = self.modal {
            self.tick_setup_modal(modal);
            if self.modal.is_none() {
                self.finish_cpu_edit();
            }
            self.sync_claims_from_local();
            return;
        }
        let roster = self.lobby_roster();
        // The host edits the rules in the lobby and during the match.
        let host = matches!(
            self.online.phase,
            OnlinePhase::HostLobby | OnlinePhase::HostMatch
        );
        let rules = *self.lobby_rules();
        let local = self.settings;
        self.setup.hover_online(
            &rules,
            &local,
            &self.sizes,
            &roster,
            host,
            self.online.is_host(),
            self.mouse_x,
            self.mouse_y,
        );
        if self.online.in_match() && self.setup.hovered == Some(SetupHit::OnlineMode) {
            // The match mode stays fixed once the match runs.
            self.setup.hovered = None;
        }
    }

    /// Give back every local record that was borrowed for this room.
    fn restore_borrowed(&mut self) {
        let mut changed = false;
        if let Some((slot, original)) = self.online.cpu_edit.take() {
            self.settings.players[slot] = original;
            changed = true;
        }
        for slot in 0..MAX_PLAYERS {
            if let Some(original) = self.online.borrowed[slot].take() {
                self.settings.players[slot] = original;
                changed = true;
            }
        }
        if changed {
            self.save_settings();
        }
    }

    fn claim_color(&mut self, slot: usize) {
        // A local computer opponent keeps its style in the key bytes, so the
        // record is borrowed as a human for this room and given back when the
        // colour is released or the lobby ends. Keys bound meanwhile stay.
        if self.settings.players[slot].kind == PlayerKind::Cpu {
            self.online.borrowed[slot] = Some(self.settings.players[slot]);
            ui::ModalChoice::PlayerKind(ui::ModalTarget::Player(slot), PlayerKind::Human)
                .apply(&mut self.settings);
        }
        let setup = self.settings.players[slot];
        self.online.claims[slot] = Some(online::LobbyClaim {
            owner: self.online.self_peer,
            job: setup.job,
            team: setup.team.clamp(1, MAX_TEAMS as u8),
            cpu: None,
        });
        self.online.error = None;
        self.local_roster_changed();
        // Same quick bind as the setup screen: left, fire, right in one go.
        self.quick_bind = true;
        self.quick_bind_device = None;
        self.modal = Some(ui::Modal::rebind_at(
            slot,
            KeySlot::Left,
            self.mouse_x,
            self.mouse_y,
        ));
        self.modal_anim = ui::HoverState::new();
    }

    fn lobby_click(&mut self) {
        let Some(hit) = self.setup.click() else {
            return;
        };
        let host = self.online.phase == OnlinePhase::HostLobby;
        let me = self.online.self_peer;
        let editing = self.online.in_match();
        if self.online.phase == OnlinePhase::ClientLobby
            && !self.online.client_connected
            && hit != SetupHit::Back
        {
            return;
        }
        match hit {
            SetupHit::Back => {
                if editing {
                    self.back_to_match();
                } else {
                    self.leave_online_to_main();
                }
                return;
            }
            SetupHit::OnlineAction => {
                if editing {
                    self.back_to_match();
                } else if host {
                    if self.host_can_start() {
                        self.start_host_match();
                    } else {
                        self.online.error = Some("Everyone must be ready; 2+ players".into());
                    }
                } else {
                    self.online.local_ready = !self.online.local_ready;
                    self.send_client_ready();
                    self.online.error = None;
                    self.sound("menuclick.mp3");
                }
                return;
            }
            SetupHit::OnlineMode => {
                self.online.mode = match self.online.mode {
                    MatchMode::Deathmatch => MatchMode::TeamDeathmatch,
                    MatchMode::TeamDeathmatch => MatchMode::Deathmatch,
                };
                self.refresh_host_lobby_settings();
                self.sound("menuclick.mp3");
                return;
            }
            SetupHit::OnlineAddCpu(slot) => {
                if self.online.claims[slot].is_some() {
                    return;
                }
                let setup = self.settings.players[slot];
                self.online.claims[slot] = Some(online::LobbyClaim {
                    owner: me,
                    job: setup.job,
                    team: setup.team.clamp(1, MAX_TEAMS as u8),
                    cpu: Some(CpuStyle::new(
                        crate::sim::settings::Personality::Balanced,
                        CpuStyle::DEFAULT_DIFFICULTY,
                    )),
                });
                self.local_roster_changed();
                self.sound("menuclick.mp3");
                return;
            }
            SetupHit::LeftKey(slot) | SetupHit::RightKey(slot)
                if self.online.claims[slot].is_some_and(|claim| claim.cpu.is_some()) =>
            {
                let Some(style) = self.online.claims[slot].and_then(|claim| claim.cpu) else {
                    return;
                };
                if matches!(hit, SetupHit::RightKey(_)) {
                    // The setup screen's difficulty popup edits the local
                    // player record, so lend it this opponent while it is open.
                    self.online.cpu_edit = Some((slot, self.settings.players[slot]));
                    let player = &mut self.settings.players[slot];
                    player.kind = PlayerKind::Cpu;
                    player.set_cpu_style(style);
                    self.modal = Some(ui::Modal::difficulty_at(slot, self.mouse_x, self.mouse_y));
                    self.modal_anim = ui::HoverState::new();
                    return;
                }
                if let Some(claim) = self.online.claims[slot].as_mut() {
                    claim.cpu = Some(CpuStyle::new(style.personality.next(), style.difficulty));
                }
                self.local_roster_changed();
                self.sound("menuclick.mp3");
                return;
            }
            SetupHit::FireKey(slot)
                if self.online.claims[slot].is_some_and(|claim| claim.cpu.is_some()) =>
            {
                return;
            }
            SetupHit::Active(slot) => {
                match self.online.claims[slot] {
                    None => self.claim_color(slot),
                    Some(claim) if claim.owner == me => {
                        self.online.claims[slot] = None;
                        if let Some(original) = self.online.borrowed[slot].take() {
                            self.settings.players[slot] = original;
                            self.save_settings();
                        }
                        self.local_roster_changed();
                    }
                    Some(_) => return,
                }
                self.sound("menuclick.mp3");
                return;
            }
            _ => {}
        }
        if self.toggle_setup_flag(hit) {
            self.save_settings();
            self.sync_claims_from_local();
            return;
        }
        if let Some(modal) = self.modal_for_hit(hit) {
            self.quick_bind = matches!(hit, SetupHit::LeftKey(_));
            self.quick_bind_device = None;
            self.modal = Some(modal);
            self.modal_anim = ui::HoverState::new();
        }
    }
    fn online_click(&mut self) {
        match self.online.phase {
            OnlinePhase::Menu | OnlinePhase::ConnectingHost | OnlinePhase::ConnectingJoin => {
                let Some(hit) = self.online_menu.click() else {
                    return;
                };
                let in_menu = self.online.phase == OnlinePhase::Menu;
                match hit {
                    ui::OnlineMenuHit::Back => self.leave_online_to_main(),
                    ui::OnlineMenuHit::Server if in_menu => {
                        self.online.focus = OnlineFocus::Server;
                        self.online.error = None;
                        self.sound("menuclick.mp3");
                    }
                    ui::OnlineMenuHit::Code if in_menu => {
                        self.online.focus = OnlineFocus::Code;
                        self.online.error = None;
                        self.sound("menuclick.mp3");
                    }
                    ui::OnlineMenuHit::Host if in_menu => self.start_host_connect(),
                    ui::OnlineMenuHit::Join if in_menu => self.start_join_connect(),
                    ui::OnlineMenuHit::Room(row) if in_menu => {
                        if let Some(room) = self.online.rooms.get(row) {
                            self.online.code_input = room.code.clone();
                            self.start_join_connect();
                            self.sound("menuclick.mp3");
                        }
                    }
                    _ => {}
                }
            }
            OnlinePhase::HostLobby | OnlinePhase::ClientLobby => self.lobby_click(),
            OnlinePhase::HostMatch | OnlinePhase::ClientMatch => self.lobby_click(),
        }
    }

    /// The roster editor opened from a running online match: the lobby
    /// screen, drawn over a match that keeps ticking.
    fn roster_editing(&self) -> bool {
        self.online.in_match() && self.screen == Screen::Online
    }

    fn open_roster_editor(&mut self) {
        self.abort_confirm = false;
        self.modal = None;
        self.screen = Screen::Online;
        self.sound("menuclick.mp3");
    }

    fn back_to_match(&mut self) {
        self.modal = None;
        self.screen = Screen::Match;
        self.sound("menuclick.mp3");
    }

    /// One frame of the online match without the match screen's own extras.
    fn tick_online_match_step(&mut self, dt: f64) {
        match self.online.phase {
            OnlinePhase::HostMatch => self.tick_host_match(dt),
            OnlinePhase::ClientMatch => self.tick_client_match(dt),
            _ => {}
        }
    }

    fn tick_online(&mut self, dt: f64) {
        if self.online.in_match() {
            self.tick_online_match_step(dt);
        }
        if matches!(
            self.online.phase,
            OnlinePhase::Menu | OnlinePhase::ConnectingHost | OnlinePhase::ConnectingJoin
        ) {
            let busy = self.online.phase != OnlinePhase::Menu;
            self.online_menu
                .hover(self.online.rooms.len(), busy, self.mouse_x, self.mouse_y);
        }
        if !self.online.in_lobby() && !self.online.in_match() {
            // The lobby ended (host left, connection lost): give back any
            // borrowed local record, also one lent to an open popup.
            self.restore_borrowed();
        }
        if self.online.in_lobby() || self.roster_editing() {
            // A click that picks an option inside an open popup is consumed by
            // the popup; it must not also reach the table underneath, which
            // would open the next popup under the cursor.
            let had_modal = self.modal.is_some();
            self.tick_lobby_input();
            if self.modal.is_some() || had_modal {
                return;
            }
            // Escape steps back one level: from the roster editor to the
            // match. In the lobby it would leave the room, so it does nothing.
            if self.roster_editing() && self.snap.key_pressed(27) {
                self.back_to_match();
                return;
            }
        }
        self.tick_online_text();
        if self.online.phase == OnlinePhase::Menu {
            let now = macroquad::prelude::get_time();
            if self.online.browse_connected && now - self.online.last_room_refresh >= 2.0 {
                self.online.last_room_refresh = now;
                net_bridge::list_rooms();
            }
        }
        if self.online.phase == OnlinePhase::HostLobby {
            let now = macroquad::prelude::get_time();
            let mut removed = Vec::new();
            self.online.peers.retain(|peer| {
                let keep = peer.connected || now - peer.since < 15.0;
                if !keep {
                    removed.push(peer.id);
                }
                keep
            });
            if !removed.is_empty() {
                for id in &removed {
                    net_bridge::kick_peer(*id);
                }
                for claim in &mut self.online.claims {
                    if claim.is_some_and(|c| removed.contains(&c.owner)) {
                        *claim = None;
                    }
                }
                self.refresh_host_lobby_settings();
                self.online.status = "Removed a computer that could not connect".into();
            }
            if self.online.lobby_dirty {
                self.send_lobby_updates();
            }
        }
        if self.clicked {
            self.online_click();
        }
    }

    /// The popup a Setup click opens. The value lists open with the current
    /// value under the cursor.
    fn modal_for_hit(&self, hit: SetupHit) -> Option<ui::Modal> {
        if hit == SetupHit::Volume {
            return Some(ui::Modal::values_at(
                ui::ValueList::Volume,
                self.settings.volume,
                self.mouse_x,
                self.mouse_y,
            ));
        }
        ui::Modal::from_setup_hit(hit, self.mouse_x, self.mouse_y)
    }

    fn open_advanced(&mut self) {
        self.advanced_return = self.screen;
        self.screen = Screen::Advanced;
        self.modal = None;
        self.sound("menuclick.mp3");
    }

    fn leave_advanced(&mut self) {
        self.save_settings();
        if self.advanced_return == Screen::Match && !self.online.in_match() {
            // An offline match picks the changed rules up at once.
            self.game.adopt_rules(&self.settings);
        }
        self.screen = self.advanced_return;
        self.sound("menuclick.mp3");
    }

    /// Rows of the advanced page. The options that change the simulation must
    /// be the same on every computer of an online match, which does not carry
    /// them, so they can only be changed outside online play.
    fn advanced_rows(&self) -> Vec<AdvancedRow> {
        // In an online match the host's rules count; the others see them.
        let guest = (self.online.in_lobby() || self.online.in_match()) && !self.online.is_host();
        let rules = if guest { &self.online.settings } else { &self.settings };
        let on = |v: bool| if v { "On" } else { "Off" };
        let s = &self.settings;
        let speed = if s.bot_speedup <= 1 {
            "off".to_string()
        } else {
            format!("{}x", s.bot_speedup)
        };
        vec![
            AdvancedRow {
                option: AdvOption::BotSpeedup,
                text: format!("Bot speed-up: {speed}"),
                help: "Once only computer players are left alive the round runs faster.\nOnline, the host's value counts.",
                enabled: true,
            },
            AdvancedRow {
                option: AdvOption::InfernalFollows,
                text: format!("Infernal flames follow the worm: {}", on(rules.infernal_follows_heading)),
                help: "Off is the original: the orbiting flames keep their own angle.",
                enabled: !guest,
            },
            AdvancedRow {
                option: AdvOption::RocketsIgnoreTeammates,
                text: format!("Rockets spare teammates: {}", on(rules.rockets_ignore_teammates)),
                help: "Off is the original: in team games rockets also target and hit teammates.",
                enabled: !guest,
            },
            AdvancedRow {
                option: AdvOption::SymmetricProbe,
                text: format!("Look-ahead centred on the head: {}", on(rules.symmetric_probe)),
                help: "Off is the original: the death look-ahead sees 1 px less towards east and south.",
                enabled: !guest,
            },
        ]
    }

    fn tick_advanced(&mut self) {
        if let Some(modal) = self.modal {
            self.tick_setup_modal(modal);
            return;
        }
        if self.snap.key_pressed(27) {
            self.leave_advanced();
            return;
        }
        if !self.clicked {
            return;
        }
        match self.port_hover {
            Some(PortButton::AdvancedBack) => self.leave_advanced(),
            Some(PortButton::Advanced(option)) => {
                let s = &mut self.settings;
                match option {
                    AdvOption::BotSpeedup => {
                        self.modal = Some(ui::Modal::values_at(
                            ui::ValueList::BotSpeedup,
                            self.settings.bot_speedup,
                            self.mouse_x,
                            self.mouse_y,
                        ));
                        self.modal_anim = ui::HoverState::new();
                        return;
                    }
                    AdvOption::InfernalFollows => {
                        s.infernal_follows_heading = !s.infernal_follows_heading
                    }
                    AdvOption::RocketsIgnoreTeammates => {
                        s.rockets_ignore_teammates = !s.rockets_ignore_teammates
                    }
                    AdvOption::SymmetricProbe => s.symmetric_probe = !s.symmetric_probe,
                }
                self.save_settings();
                self.sound("menuclick.mp3");
                self.advanced_rules_changed();
            }
            _ => {}
        }
    }

    /// The host's rules went into the match: tell the other computers.
    fn advanced_rules_changed(&mut self) {
        match self.online.phase {
            OnlinePhase::HostLobby => self.refresh_host_lobby_settings(),
            OnlinePhase::HostMatch => self.host_apply_roster_change(),
            _ => {}
        }
    }

    fn draw_advanced(&self) {
        let w = self.font.measure_text_dyn("Advanced settings", 0.9);
        self.font
            .draw_text_dyn("Advanced settings", (640.0 - w) / 2.0, 20.0, 0.9, ui::YELLOW);
        let grey = Color::new(0.65, 0.65, 0.7, 1.0);
        for (i, row) in self.advanced_rows().iter().enumerate() {
            let y = 112.0 + 62.0 * i as f32;
            if !row.enabled {
                let w = self.font.measure_text_dyn(&row.text, 0.9);
                self.font
                    .draw_text_dyn(&row.text, (640.0 - w) / 2.0, y - 10.0, 0.9, Color::new(0.45, 0.45, 0.5, 1.0));
            }
        }
        // Which build this is, so it can be compared with the newest one.
        let build = format!(
            "Build {} ({}), protocol {}",
            config::BUILD_COMMIT,
            config::BUILD_DATE,
            net::PROTOCOL_VERSION
        );
        self.font
            .draw_text_dyn(&build, 8.0, 452.0, 0.6, Color::new(0.65, 0.65, 0.7, 1.0));
        if (self.online.in_lobby() || self.online.in_match()) && !self.online.is_host() {
            let note = "Greyed options change the simulation: the host decides them for everybody.";
            let w = self.font.measure_text_dyn(note, 0.55);
            self.font
                .draw_text_dyn(note, (640.0 - w) / 2.0, 410.0, 0.55, grey);
        }
        if self.modal.is_none() {
            self.draw_port_buttons();
        }
        // Last, so it covers everything else.
        self.draw_advanced_tooltip();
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

    /// The row under the cursor explains itself in a small box.
    fn draw_advanced_tooltip(&self) {
        if self.modal.is_some() {
            return;
        }
        let (mx, my) = self.debug_pointer.unwrap_or((self.mouse_x, self.mouse_y));
        let rows = self.advanced_rows();
        let Some(row) = rows.iter().enumerate().find_map(|(i, row)| {
            let y = 112.0 + 62.0 * i as f32;
            (mx > 60.0 && mx < 580.0 && my > y - 24.0 && my < y + 24.0).then_some(row)
        }) else {
            return;
        };
        let scale = 0.6;
        let max_w = 340.0;
        let mut lines: Vec<String> = Vec::new();
        for paragraph in row.help.split('\n') {
            let mut line = String::new();
            for word in paragraph.split_whitespace() {
                let candidate = if line.is_empty() {
                    word.to_string()
                } else {
                    format!("{line} {word}")
                };
                if !line.is_empty() && self.font.measure_text_dyn(&candidate, scale) > max_w {
                    lines.push(std::mem::take(&mut line));
                    line = word.to_string();
                } else {
                    line = candidate;
                }
            }
            lines.push(line);
        }
        // The box hugs the text, with the same margin on every side.
        let line_h = 16.0 * scale * 1.5;
        let text_w = lines
            .iter()
            .map(|l| self.font.measure_text_dyn(l, scale))
            .fold(0.0_f32, f32::max);
        let pad = 8.0;
        let w = text_w + 2.0 * pad;
        let h = line_h * lines.len() as f32 + 2.0 * pad;
        let x = (mx + 14.0).clamp(4.0, 636.0 - w);
        let y = (my + 18.0).clamp(4.0, 476.0 - h);
        draw_rectangle(x, y, w, h, Color::new(0.04, 0.04, 0.08, 1.0));
        ui::draw_frame(x, y, w, h, 1.0, ui::CYAN);
        for (n, line) in lines.iter().enumerate() {
            let lw = self.font.measure_text_dyn(line, scale);
            self.font.draw_text_dyn(
                line,
                x + (w - lw) * 0.5,
                y + pad + line_h * n as f32 + (line_h - 16.0 * scale) * 0.5 - 1.5,
                scale,
                WHITE,
            );
        }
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
            Some(MenuAction::Online) => self.open_online(),
            Some(MenuAction::Setup) => self.open_setup_from_menu(),
            Some(MenuAction::About) => {
                self.sound("menuclick.mp3");
                self.about_page = 0;
                self.screen = Screen::About;
            }
            Some(MenuAction::Quit) => {
                self.sound("menuclick.mp3");
                self.quit = true;
            }
            None => {}
        }
    }

    /// Toggle one of the on/off rule rows of the setup screen. Returns false
    /// when `hit` is not such a row.
    fn toggle_setup_flag(&mut self, hit: SetupHit) -> bool {
        match hit {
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
            SetupHit::Stereo => {
                self.settings.stereo_swap = !self.settings.stereo_swap;
                self.sound("menuclick.mp3");
            }
            _ => return false,
        }
        true
    }

    /// Hover, typed shortcuts, clicks and key capture for the setup popups.
    /// Shared by the local setup screen and the online lobby.
    fn tick_setup_modal(&mut self, modal: ui::Modal) {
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
                    self.apply_volume();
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
    }

    fn tick_setup(&mut self) {
        self.setup
            .hover(&self.settings, &self.sizes, self.mouse_x, self.mouse_y);

        if let Some(modal) = self.modal {
            self.tick_setup_modal(modal);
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
        if let Some(modal) = self.modal_for_hit(hit) {
            // Clicking a player's Left key starts a quick bind: one press each
            // of left, fire and right, in one go. Right/Fire rebind one key.
            self.quick_bind = matches!(hit, SetupHit::LeftKey(_));
            self.quick_bind_device = None;
            self.modal = Some(modal);
            self.modal_anim = ui::HoverState::new();
            return;
        }
        if self.toggle_setup_flag(hit) {
            self.save_settings();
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
            SetupHit::OnlineAction | SetupHit::OnlineMode | SetupHit::OnlineAddCpu(_) => return,
            SetupHit::Color(player) => {
                // Next key pressed on any device takes the player over.
                self.transfer_player = Some(player);
                self.sound("menuclick.mp3");
                return;
            }
            SetupHit::Bonus
            | SetupHit::SpeedMode
            | SetupHit::GameNumberFlag
            | SetupHit::GameTimeFlag
            | SetupHit::RealTimeFlag
            | SetupHit::ScoreFlag
            | SetupHit::PositionsFlag => unreachable!("handled by toggle_setup_flag"),
            SetupHit::Background
            | SetupHit::Sounds
            | SetupHit::Speech
            | SetupHit::Music
            | SetupHit::Volume
            | SetupHit::Stereo => unreachable!("handled by toggle_setup_flag"),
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

    fn sample_online_buttons(&mut self, slot: usize) -> crate::net::WireInput {
        // Each computer uses its own local controls for every player it owns.
        let setup = self.settings.players[slot];
        let pad = self.snap.pad_for(slot);
        let left = if setup.input_is_gamepad() {
            pad.left
        } else {
            self.snap.key_for(slot, setup.key_left)
        };
        let right = if setup.input_is_gamepad() {
            pad.right
        } else {
            self.snap.key_for(slot, setup.key_right)
        };
        let fire = if setup.input_is_gamepad() {
            pad.fire
        } else {
            self.snap.key_for(slot, setup.key_fire)
        };
        let mut held = 0;
        if left {
            held |= BTN_LEFT;
        }
        if right {
            held |= BTN_RIGHT;
        }
        if fire {
            held |= BTN_FIRE;
        }
        let pressed = if fire && !self.online.prev_fire[slot] {
            BTN_FIRE
        } else {
            0
        };
        self.online.prev_fire[slot] = fire;
        crate::net::WireInput { held, pressed }
    }

    /// The host's pause menu really pauses the online match for everybody;
    /// a client's menu does not (the match runs on under it).
    fn sync_host_pause(&mut self) {
        if self.online.phase != OnlinePhase::HostMatch {
            // A client's `paused` comes from the host's Pause message; only
            // the host derives it from its own menu.
            return;
        }
        let want = self.online.phase == OnlinePhase::HostMatch
            && self.abort_confirm
            && (self.screen == Screen::Match
                || (self.screen == Screen::Advanced && self.advanced_return == Screen::Match));
        if want == self.online.paused {
            return;
        }
        self.online.paused = want;
        // Presses made while paused must not fire when play resumes.
        self.online.prev_fire = [false; MAX_PLAYERS];
        self.online.tick_accumulator = 0.0;
        let bytes = HostMessage::Pause { paused: want }.encode();
        for peer in self.online.peers.iter().filter(|peer| peer.connected) {
            net_bridge::send(peer.id, &bytes);
        }
    }

    /// Simulation steps per frame: faster once only bots are left.
    fn bot_speedup(&self) -> u32 {
        if self.game.bots_only() {
            u32::from(self.settings.bot_speedup.clamp(1, Settings::MAX_BOT_SPEEDUP))
        } else {
            1
        }
    }

    fn tick_host_match(&mut self, dt: f64) {
        if self.online.paused {
            return;
        }
        let local_slots = self.local_match_slots();
        // Bots-only rounds run faster; clients just receive more ticks.
        let factor = self.bot_speedup();
        self.online.tick_accumulator += dt * factor as f64;
        let max_steps = 6 * factor;
        let mut steps = 0;
        let began = macroquad::prelude::get_time();
        while self.online.tick_accumulator >= TICK_SECONDS && steps < max_steps {
            if factor > 1 && steps > 0 && macroquad::prelude::get_time() - began > FAST_FORWARD_BUDGET
            {
                // Bots at speed: keep the frame rate, carry the rest over.
                self.online.tick_accumulator = self.online.tick_accumulator.min(0.25);
                return;
            }
            self.online.tick_accumulator -= TICK_SECONDS;
            let local_inputs: Vec<(usize, crate::net::WireInput)> = local_slots
                .iter()
                .map(|&slot| (slot, self.sample_online_buttons(slot)))
                .collect();
            let mut tick_message = {
                let Some(session) = self.online.host_session.as_mut() else {
                    return;
                };
                for (slot, input) in local_inputs {
                    let _ = session.set_input(slot, input);
                }
                session.next_tick()
            };
            if factor > 1 {
                // Bots at speed: only the last step of a frame is heard.
                self.game.pending_sounds.clear();
            }
            net::host_tick(&mut self.game, &mut tick_message);
            let bytes = tick_message.encode();
            for peer in self.online.peers.iter().filter(|peer| peer.connected) {
                net_bridge::send(peer.id, &bytes);
            }
            steps += 1;
        }
        if steps == max_steps {
            self.online.tick_accumulator = 0.0;
        }
    }

    fn tick_client_match(&mut self, dt: f64) {
        let owned = self.local_match_slots();
        let mut inputs = Vec::with_capacity(owned.len());
        for &slot in &owned {
            let input = self.sample_online_buttons(slot);
            if input.pressed & BTN_FIRE != 0 {
                self.online.pred.pending_pressed[slot] = true;
            }
            inputs.push((slot as u8, input));
        }
        if self.online.last_sent_input != Some(inputs.clone()) {
            self.online.input_seq = self.online.input_seq.wrapping_add(1);
            let message = ClientMessage::Input {
                seq: self.online.input_seq,
                inputs: inputs.clone(),
            };
            net_bridge::send(0, &message.encode());
            self.online.last_sent_input = Some(inputs);
        }
        let now = macroquad::prelude::get_time();
        if let Some((_, sent)) = self.online.pred.ping_sent {
            if now - sent > crate::latency::LOSS_AFTER {
                // No answer: count a lost ping and probe again.
                self.online.pred.ping_sent = None;
                self.online.latency.record_local(now, None);
                self.online.pred.last_rtt_ms = crate::net::RTT_LOST;
            }
        }
        if self.online.pred.ping_sent.is_none() && now - self.online.pred.last_ping >= 0.5 {
            self.online.pred.ping_nonce = self.online.pred.ping_nonce.wrapping_add(1);
            let nonce = self.online.pred.ping_nonce;
            self.online.pred.ping_sent = Some((nonce, now));
            self.online.pred.last_ping = now;
            let rtt_ms = std::mem::replace(&mut self.online.pred.last_rtt_ms, crate::net::RTT_NONE);
            net_bridge::send(0, &ClientMessage::Ping { nonce, rtt_ms }.encode());
        }

        // The host's ticks advance the confirmed simulation, nothing else does.
        let Some(mut confirmed) = self.online.pred.confirmed.take() else {
            return;
        };
        let ticks = std::mem::take(&mut self.online.incoming_ticks);
        let queued = ticks.len();
        for (index, message) in ticks.into_iter().enumerate() {
            let Some(session) = self.online.client_session.as_mut() else {
                return;
            };
            if let Err(err) = session.receive_tick(&mut confirmed, &message) {
                self.online.error = Some(format!("online tick error: {err:?}"));
                self.fail_online("Lost sync with the host");
                return;
            }
            match &message {
                HostMessage::Tick { inputs, .. } => {
                    self.online.pred.on_confirmed_tick(inputs);
                    // The same rule as on the host: when only bots are left
                    // and several ticks arrive in one frame, only the last of
                    // them is heard.
                    if confirmed.bots_only() && index + 1 < queued {
                        confirmed.pending_sounds.clear();
                    }
                }
                HostMessage::Roster { settings, owners } => {
                    if let Ok(settings) = Settings::decode(settings) {
                        self.online.claims = Self::claims_from_wire(&settings, owners);
                        self.online.settings = settings;
                    }
                    self.online.match_owners = *owners;
                    self.online.prev_fire = [false; MAX_PLAYERS];
                    self.online.pred.forget_ahead();
                }
                _ => {}
            }
        }

        // Play this computer's own controls ahead of the confirmed state.
        let local: Vec<(usize, net::WireInput)> = self
            .online
            .last_sent_input
            .iter()
            .flatten()
            .map(|&(slot, input)| (slot as usize, input))
            .collect();
        self.online.pred.frozen = self.online.paused;
        self.game = self.online.pred.play_ahead(&mut confirmed, dt, &local);
        self.online.pred.confirmed = Some(confirmed);
    }

    /// The simulation that sets the pace of speech and music. A client shows
    /// a copy played ahead of the host, which must not trigger cues early (or
    /// wrongly, when a guess turns out different), so it follows the
    /// confirmed state, as the host does with its own.
    fn timeline(&self) -> &Game {
        if self.online.phase == OnlinePhase::ClientMatch {
            if let Some(confirmed) = self.online.pred.confirmed.as_deref() {
                return confirmed;
            }
        }
        &self.game
    }

    fn tick_match(&mut self, dt: f64) {
        // Countdown sounds are triggered on state transitions.
        if let Phase::Countdown { index } = self.timeline().phase {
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

        match self.online.phase {
            OnlinePhase::HostMatch => self.tick_host_match(dt),
            OnlinePhase::ClientMatch => self.tick_client_match(dt),
            _ => {
                self.sandbox_keys();
                let steps = self.bot_speedup();
                let began = macroquad::prelude::get_time();
                for step in 0..steps {
                    self.game.update(dt, &self.snap);
                    if steps > 1 {
                        // Bots playing at speed: no sound burst, and the
                        // frame keeps its time budget however slow they are.
                        if step + 1 < steps {
                            self.game.pending_sounds.clear();
                        }
                        if macroquad::prelude::get_time() - began > FAST_FORWARD_BUDGET {
                            break;
                        }
                    }
                }
            }
        }
        self.update_fire(dt as f32);
        let phase = self.timeline().phase;
        if phase == Phase::RoundOver {
            self.round_over_time += dt;
        }
        if phase != self.last_phase {
            if phase == Phase::RoundOver {
                self.round_over_time = 0.0;
            }
            match phase {
                // State 0 calls `play_game_music` at every round start, which
                // fades out whatever plays (`Unit1.pas` 3947).
                Phase::GetReady => {
                    self.view.reroll_background();
                    self.start_match_music();
                }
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
            self.last_phase = phase;
        }

        if phase == Phase::MatchOver {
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
            if self.online.in_match() {
                self.open_roster_editor();
            } else {
                self.open_setup_between_rounds();
            }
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
                if self.online.in_match() && self.game.phase == Phase::MatchOver {
                    if self.online.phase == OnlinePhase::HostMatch {
                        self.host_back_to_lobby();
                    } else {
                        self.client_to_lobby();
                    }
                    return;
                }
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
            Screen::Advanced => self.draw_advanced(),
            Screen::Online => self.draw_online(),
            Screen::About => {
                self.menu
                    .draw(&self.font, &self.sizes, &self.assets, &self.marquee, None);
                let gfx = |name: &str| self.gfx(name).map(|s| s.texture.clone());
                crate::about::draw(
                    &self.font,
                    self.about_page,
                    (self.mouse_x, self.mouse_y),
                    &gfx,
                );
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
        self.draw_command_palette();
    }

    /// Latency graph (palette command). The host sees every computer's round
    /// trip, as the computers report it; a client sees only its own.
    ///
    /// It is debug information, so the main loop draws it in window pixels
    /// after the letterboxed frame is on screen: in the margin beside the
    /// frame when there is room, else just over the frame's right edge.
    pub fn draw_latency_beside(&self) {
        if !self.online.latency.visible {
            return;
        }
        let place = crate::latency::placement();
        let k = place.scale;
        // World = panel units with (0,0) at the panel's corner. The display
        // rect camera is made for render targets; on the window itself its
        // y axis points the other way.
        let mut camera = Camera2D::from_display_rect(Rect::new(
            -place.x / k,
            -place.y / k,
            screen_width() / k,
            screen_height() / k,
        ));
        camera.zoom.y = -camera.zoom.y;
        set_camera(&camera);
        self.draw_latency_panel(0.0, 0.0);
        set_default_camera();
    }

    fn draw_latency_panel(&self, x: f32, y: f32) {
        use crate::latency::{self, Row};
        let monitor = &self.online.latency;
        let now = macroquad::prelude::get_time();
        let colors = |owner: Option<u8>| -> Vec<[u8; 3]> {
            (0..MAX_PLAYERS)
                .filter(|&slot| owner.is_some_and(|o| self.online.match_owners[slot] == o))
                .filter_map(|slot| self.game.worms.get(slot).map(|w| w.color))
                .collect()
        };
        let mut rows: Vec<Row> = Vec::new();
        let title;
        if self.online.is_host() {
            title = "Latency (host)";
            rows.push(Row {
                label: "This computer".to_string(),
                swatches: colors(Some(self.online.self_peer as u8)),
                series: None,
                note: "host: no latency".to_string(),
            });
            for (id, series) in &monitor.peers {
                rows.push(Row {
                    label: format!("Computer {id}"),
                    swatches: colors(Some(*id as u8)),
                    series: Some(series),
                    note: String::new(),
                });
            }
            if rows.len() == 1 && self.online.in_match() {
                rows[0].note = "no other computers".to_string();
            } else if rows.len() == 1 {
                rows[0].note = "measured during a match".to_string();
            }
        } else if matches!(self.online.phase, OnlinePhase::ClientMatch) {
            title = "Latency";
            rows.push(Row {
                label: "You -> host".to_string(),
                swatches: colors(Some(self.online.self_peer as u8)),
                series: Some(&monitor.local),
                note: format!("ahead {}", self.online.pred.lead_target),
            });
        } else {
            title = "Latency";
            rows.push(Row {
                label: "Not in an online match".to_string(),
                swatches: Vec::new(),
                series: None,
                note: "measured during a match".to_string(),
            });
        }
        latency::draw(&self.font, title, &rows, now, x, y);
    }

    fn draw_online_lobby(&self, host: bool) {
        let grey = Color::new(0.65, 0.65, 0.7, 1.0);
        let green = Color::new(0.55, 1.0, 0.6, 1.0);
        let roster = self.lobby_roster();
        let rules = self.lobby_rules();
        let (action, enabled) = if self.online.in_match() {
            ("resume", true)
        } else if host {
            ("start_match", self.host_can_start())
        } else if !self.online.client_connected {
            ("connecting", false)
        } else if self.online.local_ready {
            ("cancel_ready", true)
        } else {
            ("ready", true)
        };
        let mode = match self.online.mode {
            MatchMode::Deathmatch => "mode_dm",
            MatchMode::TeamDeathmatch => "mode_tdm",
        };
        // Computer opponents are not in the local setup; show them as such.
        let mut view = self.settings;
        for (slot, claim) in self.online.claims.iter().enumerate() {
            if let Some(style) = claim.and_then(|claim| claim.cpu) {
                view.players[slot].kind = PlayerKind::Cpu;
                view.players[slot].set_cpu_style(style);
                if let Some(claim) = claim {
                    view.players[slot].job = claim.job;
                    view.players[slot].team = claim.team;
                }
            }
        }
        self.setup.draw_online(
            &view,
            rules,
            &self.settings,
            &roster,
            &self.font,
            &self.sizes,
            &self.assets,
            &|vk| keymap::key_name(vk, &self.data.keys),
            &self.keyboards,
            (action, enabled),
            (mode, self.online.phase == OnlinePhase::HostLobby),
            self.online.is_host(),
        );

        // Room and readiness, top left; the computers in the room, top right.
        let code = self.online.room.clone().unwrap_or_default();
        self.font
            .draw_text_dyn(&format!("ROOM {code}"), 8.0, 4.0, 0.95, ui::YELLOW);
        let total = self.online.claims.iter().flatten().count();
        let (status, color) = if self.online.in_match() {
            ("Changes apply next round".to_string(), WHITE)
        } else if host {
            let ready = self
                .online
                .peers
                .iter()
                .filter(|p| p.connected && p.ready)
                .count();
            (
                format!("{} of {} computers ready", ready, self.online.peers.len()),
                if self.online.peers.is_empty() {
                    grey
                } else {
                    WHITE
                },
            )
        } else if !self.online.client_connected {
            ("Connecting to the host...".to_string(), grey)
        } else if self.online.in_match() {
            ("Changes apply from the next round".to_string(), WHITE)
        } else if self.online.local_ready {
            ("You are ready".to_string(), green)
        } else {
            ("Press ready when set".to_string(), WHITE)
        };
        if let Some(error) = &self.online.error {
            self.font
                .draw_text_dyn(error, 8.0, 28.0, 0.5, Color::new(1.0, 0.35, 0.35, 1.0));
        } else {
            self.font.draw_text_dyn(&status, 8.0, 28.0, 0.6, color);
        }
        self.font.draw_text_dyn(
            &format!("{total} players in the match"),
            8.0,
            44.0,
            0.52,
            grey,
        );

        #[cfg(not(target_arch = "wasm32"))]
        if let (true, Some(server)) = (host, self.online.local_server) {
            if let Some(ip) = crate::signal_server::lan_address() {
                self.font.draw_text_dyn(
                    &format!("Others: SERVER {ip}:{}", server.port()),
                    8.0,
                    58.0,
                    0.45,
                    ui::YELLOW,
                );
            }
        }

        let mut lines: Vec<(String, Color)> = Vec::new();
        if host {
            lines.push(("Host (you)".into(), WHITE));
            for peer in &self.online.peers {
                let state = if !peer.connected {
                    "connecting"
                } else if peer.ready {
                    "ready"
                } else {
                    "not ready"
                };
                lines.push((
                    format!("PC {}: {}", peer.id, state),
                    if peer.connected && peer.ready {
                        green
                    } else {
                        grey
                    },
                ));
            }
        } else {
            lines.push(("Host".into(), WHITE));
            lines.push((format!("You: PC {}", self.online.self_peer), WHITE));
        }
        let extra = lines.len().saturating_sub(5);
        for (row, (text, color)) in lines.iter().take(5).enumerate() {
            let text = if row == 4 && extra > 0 {
                format!("+{} more", extra + 1)
            } else {
                text.clone()
            };
            self.font
                .draw_text_dyn(&text, 470.0, 4.0 + 13.0 * row as f32, 0.5, *color);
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

    fn draw_online_menu(&self) {
        let busy = self.online.phase != OnlinePhase::Menu;
        let server_text = if self.online.focus == OnlineFocus::Server {
            // Editing: exactly what is typed.
            self.online.server_url.clone()
        } else {
            let url = if self.online.server_url.is_empty() {
                self.online.server_display.as_str()
            } else {
                self.online.server_url.as_str()
            };
            // localhost means nothing to other computers: show the LAN address.
            #[cfg(not(target_arch = "wasm32"))]
            let shown = crate::signal_server::shown_address(url);
            #[cfg(target_arch = "wasm32")]
            let shown = url.to_string();
            shown
        };
        let server = server_text.as_str();
        let message = if let Some(error) = &self.online.error {
            Some((error.as_str(), true))
        } else if self.online.phase == OnlinePhase::ConnectingHost {
            Some(("Creating a room...", false))
        } else if self.online.phase == OnlinePhase::ConnectingJoin {
            Some(("Joining the room...", false))
        } else {
            None
        };
        let empty_note = if self.online.browse_connected {
            "No open rooms yet."
        } else if self.online.status.is_empty() {
            "Connecting to the server..."
        } else {
            self.online.status.as_str()
        };
        let rooms: Vec<(String, u32)> = self
            .online
            .rooms
            .iter()
            .map(|room| (room.code.clone(), room.players))
            .collect();
        let view = ui::OnlineMenuView {
            server,
            editing_server: self.online.focus == OnlineFocus::Server,
            code: &self.online.code_input,
            editing_code: self.online.focus == OnlineFocus::Code,
            busy,
            message,
            rooms: &rooms,
            empty_note,
        };
        self.online_menu
            .draw(&view, &self.font, &self.sizes, &self.assets);
    }

    fn draw_online(&self) {
        match self.online.phase {
            OnlinePhase::Menu | OnlinePhase::ConnectingHost | OnlinePhase::ConnectingJoin => {
                self.draw_online_menu();
            }
            OnlinePhase::HostLobby | OnlinePhase::HostMatch => self.draw_online_lobby(true),
            OnlinePhase::ClientLobby | OnlinePhase::ClientMatch => self.draw_online_lobby(false),
        }
    }

    fn draw_command_palette(&self) {
        if !self.palette.is_open() {
            return;
        }
        let accent = ui::YELLOW;
        let dim = Color::new(0.0, 0.0, 0.0, 0.45);
        let items = self.palette_items();
        let results = self.palette_results();
        let rows = self.palette_rows(results.len());
        let palette_h = self.palette_height(rows);
        draw_rectangle(0.0, 0.0, 640.0, 480.0, dim);
        draw_rectangle(
            PALETTE_X,
            PALETTE_Y,
            PALETTE_W,
            palette_h,
            Color::new(0.045, 0.045, 0.06, 0.96),
        );
        draw_rectangle_lines(PALETTE_X, PALETTE_Y, PALETTE_W, palette_h, 1.0, accent);
        draw_rectangle(
            PALETTE_X + 1.0,
            PALETTE_Y + 1.0,
            PALETTE_W - 2.0,
            PALETTE_INPUT_H - 1.0,
            Color::new(0.0, 0.0, 0.0, 0.5),
        );
        self.font
            .draw_text_dyn(">", PALETTE_X + 10.0, PALETTE_Y + 7.0, 0.72, accent);
        let text_x = PALETTE_X + 30.0;
        let query = self.palette.query();
        if query.is_empty() {
            self.font.draw_text_dyn(
                "Search commands...",
                text_x,
                PALETTE_Y + 7.0,
                0.66,
                Color::new(0.55, 0.55, 0.6, 1.0),
            );
        } else {
            let w = self
                .font
                .draw_text_dyn(query, text_x, PALETTE_Y + 7.0, 0.66, WHITE);
            draw_line(
                text_x + w + 1.0,
                PALETTE_Y + 7.0,
                text_x + w + 1.0,
                PALETTE_Y + 25.0,
                1.2,
                accent,
            );
        }
        draw_line(
            PALETTE_X + 6.0,
            PALETTE_LIST_Y - 3.0,
            PALETTE_X + PALETTE_W - 6.0,
            PALETTE_LIST_Y - 3.0,
            1.0,
            Color::new(1.0, 0.85, 0.2, 0.3),
        );

        let selected = if results.is_empty() {
            0
        } else {
            self.palette.selected().min(results.len() - 1)
        };
        if results.is_empty() {
            self.font.draw_text_dyn(
                "No matching commands",
                PALETTE_X + 14.0,
                PALETTE_LIST_Y + 5.0,
                0.56,
                Color::new(0.7, 0.7, 0.7, 1.0),
            );
        } else {
            let first = palette_visible_start(selected, results.len(), rows);
            for (row, &index) in results.iter().skip(first).take(rows).enumerate() {
                let y = PALETTE_LIST_Y + row as f32 * PALETTE_ROW_H;
                let is_selected = first + row == selected;
                if is_selected {
                    draw_rectangle(
                        PALETTE_X + 5.0,
                        y,
                        PALETTE_W - 10.0,
                        PALETTE_ROW_H - 2.0,
                        Color::new(1.0, 0.85, 0.2, 0.16),
                    );
                    draw_rectangle(PALETTE_X + 5.0, y, 3.0, PALETTE_ROW_H - 2.0, accent);
                }
                let color = if is_selected { accent } else { WHITE };
                self.font
                    .draw_text_dyn(items[index].title, PALETTE_X + 16.0, y + 4.0, 0.62, color);
            }
        }

        let footer_y = PALETTE_Y + palette_h - 20.0;
        draw_line(
            PALETTE_X + 6.0,
            footer_y - 4.0,
            PALETTE_X + PALETTE_W - 6.0,
            footer_y - 4.0,
            1.0,
            Color::new(1.0, 0.85, 0.2, 0.18),
        );
        self.font.draw_text_dyn(
            "Up/Down select   Enter run   Esc close",
            PALETTE_X + 12.0,
            footer_y,
            0.4,
            Color::new(0.65, 0.65, 0.7, 1.0),
        );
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
        } else if self.screen == Screen::Advanced && self.modal.is_none() {
            for (i, row) in self.advanced_rows().iter().enumerate() {
                if row.enabled {
                    out.push(mk(
                        PortButton::Advanced(row.option),
                        &row.text,
                        320.0,
                        112.0 + 62.0 * i as f32,
                        0.9,
                        white,
                    ));
                }
            }
            out.push(mk(PortButton::AdvancedBack, "back", 598.0, 462.0, 1.1, white));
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
        if !self.abort_confirm && !self.online.paused {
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
        // Say PAUSED only when the match really stands still.
        let really_paused = !self.online.in_match() || self.online.paused;
        let line1 = if !really_paused {
            "MENU"
        } else if self.online.in_match() && !self.online.is_host() {
            "PAUSED BY HOST"
        } else {
            "PAUSED"
        };
        let scale = 0.75;
        let w1 = self.font.measure_text_dyn(line1, scale);
        self.font
            .draw_text_dyn(line1, (frame.w - w1) * 0.5, 222.0, scale, ui::YELLOW);
        if self.abort_confirm {
            self.draw_port_buttons();
        }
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
                    self.main_menu_label(),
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
            self.main_menu_label(),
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
        if self.online.in_match() {
            // Online every computer plays the same tracks at the same point
            // of the round: the choice comes from the match seed, the round
            // and how far into the round the simulation is, never from the
            // local clock.
            let game = self.timeline();
            let tracks: Vec<(&str, f64)> = self
                .data
                .music
                .iter()
                .filter(|m| is_random_rotation_track(&m.file))
                .map(|m| (m.file.as_str(), f64::from(m.duration_secs)))
                .collect();
            return online_music_pick(&tracks, game.seed0, game.remaining_games, game.game_time)
                .map(str::to_string);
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
            Screen::Match => self.timeline().phase == Phase::Playing,
            Screen::Setup | Screen::Join | Screen::About | Screen::Online | Screen::Advanced => false,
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
    /// The result screens' leave button: after an online match it goes back
    /// to the lobby instead of the main menu.
    fn main_menu_label(&self) -> &'static str {
        if self.online.in_match() && self.game.phase == Phase::MatchOver {
            "back_to_lobby"
        } else {
            "main_menu"
        }
    }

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
/// The track that is playing `game_time` seconds into a round: the round has
/// a fixed playlist drawn from the match seed, each track cut after its
/// duration like the original does. Pure, so every computer agrees.
fn online_music_pick<'a>(
    tracks: &[(&'a str, f64)],
    seed: u32,
    round: u32,
    game_time: f64,
) -> Option<&'a str> {
    if tracks.is_empty() {
        return None;
    }
    let mut start = 0.0;
    let mut pick = tracks[0].0;
    for k in 0..256u64 {
        // splitmix64 over (seed, round, k)
        let mut z = (u64::from(seed) << 32 | u64::from(round)).wrapping_add(k.wrapping_mul(0x9E37_79B9_7F4A_7C15));
        z = (z ^ (z >> 30)).wrapping_mul(0xBF58_476D_1CE4_E5B9);
        z = (z ^ (z >> 27)).wrapping_mul(0x94D0_49BB_1331_11EB);
        z ^= z >> 31;
        let (file, duration) = tracks[(z % tracks.len() as u64) as usize];
        pick = file;
        if game_time < start + duration.max(1.0) {
            break;
        }
        start += duration.max(1.0);
    }
    Some(pick)
}

fn is_random_rotation_track(file: &str) -> bool {
    !matches!(file, "dlz-i1rm.xm" | "antipa38.mod")
}

#[cfg(test)]
mod music_pool_tests {
    use super::{is_random_rotation_track, online_music_pick};

    #[test]
    fn online_music_is_the_same_everywhere_and_moves_on_by_game_time() {
        let tracks = [("a", 60.0), ("b", 90.0), ("c", 120.0), ("d", 75.0)];
        let at = |seed, round, t| online_music_pick(&tracks, seed, round, t);
        assert_eq!(at(7, 3, 5.0), at(7, 3, 5.0));
        assert_eq!(at(7, 3, 0.0), at(7, 3, 59.9), "first track lasts its duration");
        let picks: std::collections::HashSet<_> = (0..40).filter_map(|r| at(7, r, 0.0)).collect();
        assert!(picks.len() > 1, "rounds do not all start with the same track");
        let picks: std::collections::HashSet<_> = (0..20).filter_map(|k| at(7, 3, f64::from(k) * 70.0)).collect();
        assert!(picks.len() > 1, "the playlist moves on");
    }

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

fn palette_visible_start(selected: usize, count: usize, rows: usize) -> usize {
    if rows == 0 || count <= rows {
        0
    } else {
        selected.saturating_sub(rows - 1).min(count - rows)
    }
}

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
