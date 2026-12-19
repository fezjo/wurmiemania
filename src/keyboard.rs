//! Per-device keyboard and gamepad input.
//!
//! Macroquad/miniquad key events carry no device id, so two USB keyboards that
//! both press the same key are indistinguishable. This module provides two
//! Linux backends with the same interface:
//!
//! 1. **evdev** (primary): reads `/dev/input/event*` directly and gives stable
//!    kernel device identities. It needs read permission, normally `input`
//!    group membership. It also reads gamepads (`EV_ABS`/`BTN_*`).
//! 2. **XInput2** (fallback): opens a second X display and selects raw key
//!    events on the root window. It needs no special permission on X11 (and
//!    usually works through XWayland), but device names are the only identity
//!    source and a compositor may merge physical keyboards into one device.
//!
//! The fallback is used automatically when evdev finds no readable keyboards.
//! Without either backend the game keeps the original merged macroquad input.
//!
//! A player's device fingerprint is stored in the first four reserved bytes of
//! their cfg record, so assignments survive restarts without changing the
//! 164/188-byte file size. The three key bytes store either VK codes (keyboard)
//! or logical gamepad control codes; the assigned device kind decides which.

use crate::clock::Instant;
#[cfg(not(target_arch = "wasm32"))]
use std::path::PathBuf;
use std::time::Duration;

use crate::sim::settings::Settings;
use crate::sim::{InputSnapshot, PadState, MAX_PLAYERS};

/// Colour palette used by the Setup keyboard list. Colours are assigned by
/// sorted device index, so the same set of keyboards keeps a stable order.
pub const KEYBOARD_COLORS: [[u8; 3]; 8] = [
    [80, 230, 120],
    [255, 90, 90],
    [90, 170, 255],
    [90, 230, 230],
    [240, 220, 80],
    [240, 120, 240],
    [255, 160, 70],
    [230, 230, 230],
];

pub fn color_for_index(index: usize) -> [u8; 3] {
    KEYBOARD_COLORS[index % KEYBOARD_COLORS.len()]
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum DeviceKind {
    Keyboard,
    Gamepad,
}

impl DeviceKind {
    pub fn is_gamepad(self) -> bool {
        matches!(self, Self::Gamepad)
    }
}

/// One input edge captured during Setup rebinding.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct CapturedInput {
    pub device: u32,
    pub kind: DeviceKind,
    /// VK code for keyboards; logical gamepad control for gamepads.
    pub code: u8,
}

/// Logical gamepad control codes stored in the player's key bytes.
///
/// * `0x80..=0x9e`: `BTN_JOYSTICK`/`BTN_GAMEPAD` buttons (`0x120..=0x13e`)
/// * `0xa0..=0xa3`: d-pad buttons (`0x220..=0x223`)
/// * `0xc0..=0xff`: axes 0..31, two directions per axis:
///   `0xc0` = axis 0 negative, `0xc1` = axis 0 positive, and so on
pub const PAD_SOUTH: u8 = 0x90; // BTN_SOUTH / BTN_A
pub const PAD_LEFT_STICK_LEFT: u8 = 0xc0; // ABS_X negative
pub const PAD_LEFT_STICK_RIGHT: u8 = 0xc1; // ABS_X positive

/// Default controls when a player is switched to a gamepad.
pub fn default_gamepad_controls() -> (u8, u8, u8) {
    (PAD_LEFT_STICK_LEFT, PAD_LEFT_STICK_RIGHT, PAD_SOUTH)
}

/// Default controls when a player is switched back to a keyboard.
pub fn default_keyboard_controls() -> (u8, u8, u8) {
    (37, 39, 40) // Left, Right, Down (the shipped player-1 defaults)
}

/// Human-readable name for a logical gamepad control code.
pub fn gamepad_control_name(code: u8) -> String {
    if let Some(button) = button_code(code) {
        return match button {
            0x120 => "TRIG".to_string(),
            0x121 => "THUMB".to_string(),
            0x122 => "THUMB2".to_string(),
            0x123 => "TOP".to_string(),
            0x124 => "TOP2".to_string(),
            0x130 => "A".to_string(),
            0x131 => "B".to_string(),
            0x132 => "C".to_string(),
            0x133 => "X".to_string(),
            0x134 => "Y".to_string(),
            0x135 => "Z".to_string(),
            0x136 => "LB".to_string(),
            0x137 => "RB".to_string(),
            0x138 => "LT".to_string(),
            0x139 => "RT".to_string(),
            0x13a => "SEL".to_string(),
            0x13b => "START".to_string(),
            0x13c => "GUIDE".to_string(),
            0x13d => "L3".to_string(),
            0x13e => "R3".to_string(),
            _ => format!("B{button:02X}"),
        };
    }
    if let Some(button) = dpad_code(code) {
        return match button {
            0x220 => "D-UP".to_string(),
            0x221 => "D-DN".to_string(),
            0x222 => "D-L".to_string(),
            _ => "D-R".to_string(),
        };
    }
    if let Some((axis, positive)) = axis_control(code) {
        let dir = if positive { "+" } else { "-" };
        let name = match axis {
            0x00 => "LSX",
            0x01 => "LSY",
            0x03 => "RSX",
            0x04 => "RSY",
            0x10 => "HX",
            0x11 => "HY",
            _ => return format!("AX{axis}{dir}"),
        };
        return format!("{name}{dir}");
    }
    "NONE".to_string()
}

fn button_code(control: u8) -> Option<u16> {
    if (0x80..=0x9e).contains(&control) {
        Some(0x120 + (control - 0x80) as u16)
    } else {
        None
    }
}

fn dpad_code(control: u8) -> Option<u16> {
    if (0xa0..=0xa3).contains(&control) {
        Some(0x220 + (control - 0xa0) as u16)
    } else {
        None
    }
}

fn axis_control(control: u8) -> Option<(u8, bool)> {
    if control >= 0xc0 {
        let index = control - 0xc0;
        Some((index / 2, index % 2 == 1))
    } else {
        None
    }
}

#[cfg(target_os = "linux")]
#[derive(Debug)]
enum DeviceSource {
    Evdev { fd: libc::c_int, path: PathBuf },
    Xi2 { xid: i32 },
}

/// One open input device.
#[derive(Debug)]
pub struct KeyboardDevice {
    /// Stable fingerprint (non-zero).
    pub id: u32,
    /// Kernel/XInput device name.
    pub name: String,
    pub kind: DeviceKind,
    /// Current VK state on a keyboard device.
    pub keys: [bool; 256],
    /// Rising VK edges since the last `poll`.
    pub pressed: [bool; 256],
    /// Gamepad state when `kind == Gamepad`.
    #[cfg(target_os = "linux")]
    gamepad: Option<GamepadState>,
    #[cfg(target_os = "linux")]
    source: DeviceSource,
}

impl Drop for KeyboardDevice {
    fn drop(&mut self) {
        #[cfg(target_os = "linux")]
        if let DeviceSource::Evdev { fd, .. } = self.source {
            unsafe {
                libc::close(fd);
            }
        }
    }
}

#[cfg(target_os = "linux")]
#[derive(Debug, Clone, Copy)]
struct AxisRange {
    min: i32,
    max: i32,
    flat: i32,
}

/// Raw evdev gamepad state plus the logical controls derived from it.
#[cfg(target_os = "linux")]
#[derive(Debug, Clone)]
struct GamepadState {
    axis_values: [i32; 32],
    axis_ranges: [Option<AxisRange>; 32],
    buttons: [bool; 0x300],
    /// Current logical control state, indexed by the codes stored in the cfg.
    controls: [bool; 256],
    /// Rising logical-control edges since the last `poll`.
    pressed: [bool; 256],
}

#[cfg(target_os = "linux")]
impl GamepadState {
    fn new(fd: libc::c_int) -> Self {
        let mut state = Self {
            axis_values: [0; 32],
            axis_ranges: [None; 32],
            buttons: [false; 0x300],
            controls: [false; 256],
            pressed: [false; 256],
        };
        for axis in 0..32usize {
            let mut info: libc::input_absinfo = unsafe { std::mem::zeroed() };
            let request = ioc(
                2,
                b'E',
                0x40 + axis as u8,
                std::mem::size_of::<libc::input_absinfo>(),
            );
            let result = unsafe { libc::ioctl(fd, request, &mut info) };
            if result >= 0 {
                state.axis_values[axis] = info.value;
                state.axis_ranges[axis] = Some(AxisRange {
                    min: info.minimum,
                    max: info.maximum,
                    flat: info.flat,
                });
            }
        }
        state.refresh_controls();
        state.pressed = [false; 256];
        state
    }

    fn apply_event(&mut self, event_type: u16, code: u16, value: i32) {
        if event_type == EV_KEY {
            if let Some(button) = self.buttons.get_mut(code as usize) {
                *button = value != 0;
            }
        } else if event_type == EV_ABS && (code as usize) < self.axis_values.len() {
            self.axis_values[code as usize] = value;
        }
    }

    fn control_active(&self, control: u8) -> bool {
        if let Some(button) = button_code(control) {
            return self.buttons.get(button as usize).copied().unwrap_or(false);
        }
        if let Some(button) = dpad_code(control) {
            return self.buttons.get(button as usize).copied().unwrap_or(false);
        }
        let Some((axis, positive)) = axis_control(control) else {
            return false;
        };
        let Some(range) = self.axis_ranges[axis as usize] else {
            return false;
        };
        if range.max <= range.min {
            return false;
        }
        let value = self.axis_values[axis as usize];
        let mid = range.min + (range.max - range.min) / 2;
        let threshold = if range.flat > 0 {
            range.flat
        } else {
            (range.max - range.min) / 8
        };
        if positive {
            value > mid.saturating_add(threshold)
        } else {
            value < mid.saturating_sub(threshold)
        }
    }

    fn refresh_controls(&mut self) {
        let mut next = [false; 256];
        for control in 0..=255u8 {
            next[control as usize] = self.control_active(control);
        }
        for control in 0..=255u8 {
            let index = control as usize;
            self.pressed[index] = next[index] && !self.controls[index];
        }
        self.controls = next;
    }

    fn pads(&self, left: u8, right: u8, fire: u8) -> PadState {
        PadState {
            left: self.controls[left as usize],
            right: self.controls[right as usize],
            fire: self.controls[fire as usize],
            fire_pressed: self.pressed[fire as usize],
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum BackendKind {
    None,
    #[cfg(target_os = "linux")]
    Evdev,
    #[cfg(target_os = "linux")]
    Xi2,
}

impl BackendKind {
    fn label(self) -> &'static str {
        match self {
            Self::None => "none",
            #[cfg(target_os = "linux")]
            Self::Evdev => "evdev",
            #[cfg(target_os = "linux")]
            Self::Xi2 => "XInput2",
        }
    }
}

#[cfg_attr(target_arch = "wasm32", allow(dead_code))]
pub struct KeyboardManager {
    devices: Vec<KeyboardDevice>,
    last_scan: Instant,
    /// `WURMIEMANIA_MULTIKEYBOARD=0` disables every backend.
    enabled: bool,
    /// `WURMIEMANIA_EVDEV=0` skips the primary backend.
    evdev_enabled: bool,
    /// `WURMIEMANIA_XI2=0` skips the fallback.
    xi2_enabled: bool,
    backend: BackendKind,
    #[cfg(target_os = "linux")]
    xi2: Option<Xi2Backend>,
    status: String,
    /// Keys the window system delivered to this window in the last `poll`.
    /// It only delivers to the focused window, so a raw-device key counts
    /// only when it is in here too: another window's typing never reaches
    /// the game, whichever device it came from.
    focus_keys: [bool; 256],
    focus_pressed: [bool; 256],
}

impl KeyboardManager {
    pub fn new() -> Self {
        let enabled = env_flag("WURMIEMANIA_MULTIKEYBOARD", true);
        let evdev_enabled = env_flag("WURMIEMANIA_EVDEV", true);
        let xi2_enabled = env_flag("WURMIEMANIA_XI2", true);
        let mut manager = Self {
            devices: Vec::new(),
            last_scan: Instant::now(),
            enabled,
            evdev_enabled,
            xi2_enabled,
            backend: BackendKind::None,
            #[cfg(target_os = "linux")]
            xi2: None,
            status: String::new(),
            focus_keys: [false; 256],
            focus_pressed: [false; 256],
        };
        manager.rescan();
        manager
    }

    #[cfg(test)]
    fn empty(enabled: bool) -> Self {
        Self {
            devices: Vec::new(),
            last_scan: Instant::now(),
            enabled,
            evdev_enabled: enabled,
            xi2_enabled: enabled,
            backend: BackendKind::None,
            #[cfg(target_os = "linux")]
            xi2: None,
            status: String::new(),
            focus_keys: [false; 256],
            focus_pressed: [false; 256],
        }
    }

    pub fn status(&self) -> &str {
        &self.status
    }

    /// Short, user-facing text for the Setup hover panel.
    pub fn short_status(&self) -> String {
        if !self.devices.is_empty() {
            if self.xwayland_merged() {
                return format!(
                    "{} input device(s); XWayland merges them",
                    self.devices.len()
                );
            }
            if self.keyd_detected() {
                return format!(
                    "{} input device(s); keyd merges devices",
                    self.devices.len()
                );
            }
            return format!(
                "{} input device(s) via {}",
                self.devices.len(),
                self.backend.label()
            );
        }
        if !self.enabled {
            return "Disabled by configuration".to_string();
        }
        if self.status.contains("input group") {
            return "No access: add user to the 'input' group".to_string();
        }
        "No input devices found; merged input is used".to_string()
    }

    /// Whether this platform can separate physical keyboards at all (Linux
    /// only). On other systems the `Devices:` row is not shown.
    pub const fn per_device_supported() -> bool {
        cfg!(target_os = "linux")
    }

    pub fn available(&self) -> bool {
        !self.devices.is_empty()
    }

    /// True when a keyd virtual keyboard is among the devices. keyd grabs the
    /// physical keyboards and re-emits all of them through one device, so the
    /// port cannot separate them until the user excludes a keyboard in
    /// `/etc/keyd/*.conf`.
    pub fn keyd_detected(&self) -> bool {
        self.devices.iter().any(|device| is_keyd_name(&device.name))
    }

    /// XWayland exposes one virtual keyboard for every physical keyboard the
    /// Wayland compositor owns, so XInput2 cannot separate them there. evdev
    /// (or a pure X11 session) is required.
    pub fn xwayland_merged(&self) -> bool {
        self.devices
            .iter()
            .any(|device| is_xwayland_name(&device.name))
    }

    pub fn devices(&self) -> &[KeyboardDevice] {
        &self.devices
    }

    pub fn device(&self, id: u32) -> Option<&KeyboardDevice> {
        self.devices.iter().find(|device| device.id == id)
    }

    pub fn index_of(&self, id: u32) -> Option<usize> {
        self.devices.iter().position(|device| device.id == id)
    }

    /// Fingerprint of the first keyboard with a rising VK edge this frame, in
    /// the sorted device order.
    pub fn first_pressed(&self) -> Option<(u32, u8)> {
        for device in &self.devices {
            if device.kind != DeviceKind::Keyboard {
                continue;
            }
            if let Some(vk) = (0..256u16).find(|&vk| device.pressed[vk as usize]) {
                return Some((device.id, vk as u8));
            }
        }
        None
    }

    /// Every rising edge this frame from any keyboard or gamepad, in device
    /// order. Used by Setup rebinding, where pressing a gamepad button
    /// switches that player to the gamepad, and by the auto-join screen.
    pub fn captured_edges(&self) -> Vec<CapturedInput> {
        let mut edges = Vec::new();
        for device in &self.devices {
            match device.kind {
                DeviceKind::Keyboard => {
                    for vk in (0..256u16).filter(|&vk| {
                        device.pressed[vk as usize] && self.focus_pressed[vk as usize]
                    }) {
                        edges.push(CapturedInput {
                            device: device.id,
                            kind: DeviceKind::Keyboard,
                            code: vk as u8,
                        });
                    }
                }
                DeviceKind::Gamepad =>
                {
                    #[cfg(target_os = "linux")]
                    if let Some(gamepad) = &device.gamepad {
                        for control in (0..256u16).filter(|&code| gamepad.pressed[code as usize]) {
                            edges.push(CapturedInput {
                                device: device.id,
                                kind: DeviceKind::Gamepad,
                                code: control as u8,
                            });
                        }
                    }
                }
            }
        }
        edges
    }

    /// First rising edge from any keyboard or gamepad.
    pub fn first_captured(&self) -> Option<CapturedInput> {
        self.captured_edges().into_iter().next()
    }

    /// Drain every device, merge into the global snapshot and, when enabled,
    /// build the per-player arrays from each player's assigned fingerprint.
    pub fn poll(&mut self, snap: &mut InputSnapshot, settings: &Settings) {
        // `snap` holds only what the window itself received at this point.
        self.focus_keys = snap.keys;
        for vk in 0..256 {
            self.focus_pressed[vk] = snap.keys[vk] || snap.pressed[vk];
        }
        if self.last_scan.elapsed() >= Duration::from_secs(2) {
            self.rescan();
        }

        #[cfg(target_os = "linux")]
        {
            for device in &mut self.devices {
                if device.kind == DeviceKind::Keyboard {
                    device.pressed = [false; 256];
                }
            }
            match self.backend {
                BackendKind::Evdev => {
                    let mut dead = Vec::new();
                    for device in &mut self.devices {
                        let DeviceSource::Evdev { fd, .. } = &device.source else {
                            continue;
                        };
                        let alive = match device.kind {
                            DeviceKind::Keyboard => {
                                read_evdev(*fd, &mut device.keys, &mut device.pressed)
                            }
                            DeviceKind::Gamepad => match &mut device.gamepad {
                                Some(gamepad) => {
                                    let alive = read_gamepad(*fd, gamepad);
                                    gamepad.refresh_controls();
                                    alive
                                }
                                None => true,
                            },
                        };
                        if !alive {
                            if let DeviceSource::Evdev { path, .. } = &device.source {
                                dead.push(path.clone());
                            }
                        }
                    }
                    if !dead.is_empty() {
                        self.devices.retain(|device| match &device.source {
                            DeviceSource::Evdev { path, .. } => !dead.contains(path),
                            _ => true,
                        });
                        self.update_status();
                    }
                }
                BackendKind::Xi2 => {
                    if let Some(xi2) = self.xi2.as_mut() {
                        xi2.poll(&mut self.devices);
                    }
                }
                BackendKind::None => {}
            }
        }

        for device in &self.devices {
            if device.kind != DeviceKind::Keyboard {
                continue;
            }
            for vk in 0..256 {
                snap.keys[vk] |= device.keys[vk] && self.focus_keys[vk];
                snap.pressed[vk] |= device.pressed[vk] && self.focus_pressed[vk];
            }
        }

        snap.player_keys = [[false; 256]; MAX_PLAYERS];
        snap.player_pressed = [[false; 256]; MAX_PLAYERS];
        snap.player_pad = [PadState::default(); MAX_PLAYERS];
        snap.per_player = settings.per_keyboard;

        // Gamepads are always per-player, so their actions are filled even in
        // the legacy single-keyboard mode.
        for (index, player) in settings.players.iter().enumerate() {
            #[cfg(target_arch = "wasm32")]
            let _ = index;
            let id = player.keyboard_id();
            if id == 0 {
                continue;
            }
            if let Some(device) = self.device(id) {
                if device.kind == DeviceKind::Gamepad {
                    #[cfg(target_os = "linux")]
                    if let Some(gamepad) = &device.gamepad {
                        snap.player_pad[index] =
                            gamepad.pads(player.key_left, player.key_right, player.key_fire);
                    }
                }
            }
        }

        if !settings.per_keyboard {
            return;
        }
        for (index, player) in settings.players.iter().enumerate() {
            let id = player.keyboard_id();
            match self.device(id) {
                Some(device) if id != 0 => {
                    if device.kind == DeviceKind::Keyboard {
                        for vk in 0..256 {
                            snap.player_keys[index][vk] = device.keys[vk] && self.focus_keys[vk];
                            snap.player_pressed[index][vk] =
                                device.pressed[vk] && self.focus_pressed[vk];
                        }
                    }
                    // Gamepad players keep empty keyboard arrays so another
                    // keyboard cannot leak into their controls.
                }
                // Unassigned players, and assigned devices that are currently
                // unplugged, keep the merged input so a match never locks out.
                _ => {
                    snap.player_keys[index] = snap.keys;
                    snap.player_pressed[index] = snap.pressed;
                }
            }
        }
    }

    /// Re-attach players whose device went away to a lookalike that appeared
    /// in its place, typically the same keyboard replugged into another USB
    /// port. A player is moved only when exactly one unassigned device of the
    /// same kind and name tag is present, so identical spare keyboards are
    /// never guessed between. Returns whether any assignment changed.
    pub fn reclaim(&self, settings: &mut Settings) -> bool {
        let mut used: Vec<u32> = settings
            .players
            .iter()
            .map(|player| player.keyboard_id())
            .filter(|&id| id != 0)
            .collect();
        let mut changed = false;
        for player in settings.players.iter_mut() {
            let id = player.keyboard_id();
            let tag = player.device_name_tag();
            if id == 0 || tag == 0 || self.device(id).is_some() {
                continue;
            }
            let kind = if player.input_is_gamepad() {
                DeviceKind::Gamepad
            } else {
                DeviceKind::Keyboard
            };
            let mut candidates = self.devices.iter().filter(|device| {
                device.kind == kind && !used.contains(&device.id) && name_tag(&device.name) == tag
            });
            if let (Some(device), None) = (candidates.next(), candidates.next()) {
                used.push(device.id);
                player.set_keyboard_id(device.id);
                changed = true;
            }
        }
        changed
    }

    pub fn rescan(&mut self) {
        self.last_scan = Instant::now();
        if !self.enabled {
            self.devices.clear();
            #[cfg(target_os = "linux")]
            {
                self.xi2 = None;
            }
            self.backend = BackendKind::None;
            self.status = "per-keyboard input disabled".to_string();
            return;
        }
        #[cfg(not(target_os = "linux"))]
        {
            self.status = "per-keyboard input needs Linux".to_string();
        }
        #[cfg(target_os = "linux")]
        {
            self.scan_linux();
        }
    }

    #[cfg(target_os = "linux")]
    fn scan_linux(&mut self) {
        use std::collections::HashMap;
        use std::fs;

        let old = std::mem::take(&mut self.devices);
        let mut state: HashMap<u32, ([bool; 256], [bool; 256])> = HashMap::new();
        let mut evdev_devices = Vec::new();
        for device in old {
            match &device.source {
                DeviceSource::Evdev { path, .. }
                    if self.evdev_enabled && std::path::Path::new(path).exists() =>
                {
                    evdev_devices.push(device);
                }
                _ => {
                    state.insert(device.id, (device.keys, device.pressed));
                }
            }
        }

        let mut denied = 0usize;
        if self.evdev_enabled {
            let mut open_paths: Vec<PathBuf> = evdev_devices
                .iter()
                .filter_map(|device| match &device.source {
                    DeviceSource::Evdev { path, .. } => Some(path.clone()),
                    _ => None,
                })
                .collect();
            // `/proc/bus/input/devices` names the event node of every input
            // device and exposes its KEY/ABS capability bitmaps. Open only
            // keyboards and gamepads, instead of probing every
            // `/dev/input/event*` node. Closing an evdev descriptor is far from
            // free (4..20 ms here), so the old probe-everything scan stalled the
            // main thread for ~200 ms every two seconds.
            let mut candidates = input_event_paths().unwrap_or_else(|| {
                let mut paths = Vec::new();
                if let Ok(entries) = fs::read_dir("/dev/input") {
                    for entry in entries.flatten() {
                        let name = entry.file_name();
                        let name = name.to_string_lossy();
                        if name.starts_with("event")
                            && name[5..].bytes().all(|b| b.is_ascii_digit())
                        {
                            paths.push(entry.path());
                        }
                    }
                }
                paths
            });
            candidates.sort();
            for path in candidates {
                if open_paths.contains(&path) {
                    continue;
                }
                match open_evdev(&path) {
                    Ok(Some(device)) => {
                        if evdev_devices.iter().any(|other| other.id == device.id) {
                            continue;
                        }
                        open_paths.push(path);
                        evdev_devices.push(device);
                    }
                    Ok(None) => {}
                    Err(_) => denied += 1,
                }
            }
        }

        if !evdev_devices.is_empty() {
            for device in &mut evdev_devices {
                if let Some((keys, pressed)) = state.remove(&device.id) {
                    device.keys = keys;
                    device.pressed = pressed;
                }
            }
            self.devices = evdev_devices;
            self.xi2 = None;
            self.backend = BackendKind::Evdev;
            self.sort_devices();
            self.status = self.keyd_aware(format!(
                "{} evdev input device(s) detected",
                self.devices.len()
            ));
            return;
        }

        if self.xi2_enabled {
            if self.xi2.is_none() {
                self.xi2 = Xi2Backend::open();
            }
            let list = self.xi2.as_ref().map(Xi2Backend::query_keyboards);
            if let Some(list) = list.filter(|list| !list.is_empty()) {
                let mut devices = Vec::new();
                for (index, (xid, name)) in list.into_iter().enumerate() {
                    let id = fingerprint(&name, "", "");
                    if devices
                        .iter()
                        .any(|device: &KeyboardDevice| device.id == id)
                    {
                        continue;
                    }
                    let (keys, pressed) = state
                        .get(&id)
                        .copied()
                        .unwrap_or(([false; 256], [false; 256]));
                    devices.push(KeyboardDevice {
                        id,
                        name,
                        kind: DeviceKind::Keyboard,
                        keys,
                        pressed,
                        gamepad: None,
                        source: DeviceSource::Xi2 { xid },
                    });
                    let _ = index;
                }
                self.devices = devices;
                self.backend = BackendKind::Xi2;
                self.sort_devices();
                self.status = self.keyd_aware(format!(
                    "{} XInput2 keyboard(s) detected (fallback)",
                    self.devices.len()
                ));
                return;
            }
        }

        self.devices.clear();
        self.backend = BackendKind::None;
        self.status = if denied > 0 {
            "no readable input devices: add your user to the input group".to_string()
        } else if self.xi2.is_none() && self.xi2_enabled {
            "no input devices found; XInput2 unavailable".to_string()
        } else {
            "no input devices found; merged input is used".to_string()
        };
    }

    #[cfg_attr(target_arch = "wasm32", allow(dead_code))]
    fn sort_devices(&mut self) {
        self.devices
            .sort_by(|a, b| a.name.cmp(&b.name).then(a.id.cmp(&b.id)));
    }

    #[cfg_attr(target_arch = "wasm32", allow(dead_code))]
    fn update_status(&mut self) {
        self.status = if self.devices.is_empty() {
            "no input devices found; merged input is used".to_string()
        } else {
            self.keyd_aware(format!(
                "{} input device(s) detected via {}",
                self.devices.len(),
                self.backend.label()
            ))
        };
    }

    #[cfg_attr(target_arch = "wasm32", allow(dead_code))]
    fn keyd_aware(&self, detail: String) -> String {
        let mut status = detail;
        if self.keyd_detected() {
            status.push_str("; keyd virtual keyboard merges physical devices");
        }
        if self.xwayland_merged() {
            status.push_str("; XWayland merges physical keyboards");
        }
        status
    }
}

impl Default for KeyboardManager {
    fn default() -> Self {
        Self::new()
    }
}

/// keyd grabs physical keyboards and re-emits every one of them through a
/// single uinput device with this name, so device separation stops there.
fn is_keyd_name(name: &str) -> bool {
    name.to_ascii_lowercase().contains("keyd virtual keyboard")
}

/// The XTEST slave is a test/automation device, not a physical keyboard.
#[cfg_attr(target_arch = "wasm32", allow(dead_code))]
fn is_xtest_name(name: &str) -> bool {
    name.to_ascii_lowercase().contains("xtest")
}

/// XWayland gives X11 clients a single synthetic keyboard for every physical
/// device owned by the Wayland compositor.
fn is_xwayland_name(name: &str) -> bool {
    name.to_ascii_lowercase().contains("xwayland")
}

fn env_flag(name: &str, default: bool) -> bool {
    match std::env::var(name) {
        Ok(value) => value != "0" && !value.eq_ignore_ascii_case("false"),
        Err(_) => default,
    }
}

#[cfg(target_os = "linux")]
const EV_KEY: u16 = 0x01;
#[cfg(target_os = "linux")]
const EV_ABS: u16 = 0x03;
#[cfg(target_os = "linux")]
const KEY_A: u16 = 30;
#[cfg(target_os = "linux")]
const KEY_LEFT: u16 = 105;
#[cfg(target_os = "linux")]
const KEY_MAX: u16 = 0x2ff;
#[cfg(target_os = "linux")]
const ABS_X: u16 = 0x00;
#[cfg(target_os = "linux")]
const ABS_HAT0X: u16 = 0x10;
#[cfg(target_os = "linux")]
const ABS_MAX: u16 = 0x3f;
#[cfg(target_os = "linux")]
const BTN_JOYSTICK: u16 = 0x120;
#[cfg(target_os = "linux")]
const BTN_THUMBR: u16 = 0x13e;
#[cfg(target_os = "linux")]
const BTN_DPAD_UP: u16 = 0x220;
#[cfg(target_os = "linux")]
const BTN_DPAD_RIGHT: u16 = 0x223;

/// Apply one kernel key event to a device's state. Kept separate from the fd
/// read so it can be unit-tested without `/dev/input`.
#[cfg(target_os = "linux")]
fn apply_event(
    keys: &mut [bool; 256],
    pressed: &mut [bool; 256],
    event_type: u16,
    code: u16,
    value: i32,
) {
    if event_type != EV_KEY || code == 0 {
        return;
    }
    let Some(vk) = linux_to_vk(code) else {
        return;
    };
    match value {
        0 => keys[vk as usize] = false,
        1 => set_key_down(keys, pressed, vk),
        // 2 = autorepeat: still down, but not a new press.
        _ => keys[vk as usize] = true,
    }
}

#[cfg_attr(target_arch = "wasm32", allow(dead_code))]
fn set_key_down(keys: &mut [bool; 256], pressed: &mut [bool; 256], vk: u8) {
    if !keys[vk as usize] {
        pressed[vk as usize] = true;
    }
    keys[vk as usize] = true;
}

#[cfg(target_os = "linux")]
fn read_evdev(fd: libc::c_int, keys: &mut [bool; 256], pressed: &mut [bool; 256]) -> bool {
    if fd < 0 {
        return true;
    }
    let event_size = std::mem::size_of::<libc::input_event>();
    let mut buf = [0u8; 24 * 64];
    // Bound the work per frame if a device is flooding; anything left is
    // picked up next poll.
    for _ in 0..16 {
        let n = unsafe { libc::read(fd, buf.as_mut_ptr() as *mut libc::c_void, buf.len()) };
        if n < 0 {
            let err = std::io::Error::last_os_error();
            if err.raw_os_error() == Some(libc::EAGAIN) {
                return true;
            }
            return false;
        }
        if n == 0 {
            return false;
        }
        let mut offset = 0usize;
        while offset + event_size <= n as usize {
            let event = unsafe {
                std::ptr::read_unaligned(buf.as_ptr().add(offset) as *const libc::input_event)
            };
            offset += event_size;
            apply_event(keys, pressed, event.type_, event.code, event.value);
        }
        if (n as usize) < buf.len() {
            return true;
        }
    }
    true
}

#[cfg(target_os = "linux")]
fn read_gamepad(fd: libc::c_int, state: &mut GamepadState) -> bool {
    if fd < 0 {
        return true;
    }
    let event_size = std::mem::size_of::<libc::input_event>();
    let mut buf = [0u8; 24 * 64];
    for _ in 0..16 {
        let n = unsafe { libc::read(fd, buf.as_mut_ptr() as *mut libc::c_void, buf.len()) };
        if n < 0 {
            let err = std::io::Error::last_os_error();
            if err.raw_os_error() == Some(libc::EAGAIN) {
                return true;
            }
            return false;
        }
        if n == 0 {
            return false;
        }
        let mut offset = 0usize;
        while offset + event_size <= n as usize {
            let event = unsafe {
                std::ptr::read_unaligned(buf.as_ptr().add(offset) as *const libc::input_event)
            };
            offset += event_size;
            state.apply_event(event.type_, event.code, event.value);
        }
        if (n as usize) < buf.len() {
            return true;
        }
    }
    true
}

#[cfg(target_os = "linux")]
fn ioc(dir: u64, type_: u8, nr: u8, size: usize) -> libc::c_ulong {
    ((dir << 30) | ((type_ as u64) << 8) | nr as u64 | ((size as u64) << 16)) as libc::c_ulong
}

#[cfg(target_os = "linux")]
fn ioctl_string(fd: libc::c_int, nr: u8) -> String {
    let mut buf = [0u8; 256];
    let request = ioc(2, b'E', nr, buf.len());
    let result = unsafe { libc::ioctl(fd, request, buf.as_mut_ptr()) };
    if result < 0 {
        return String::new();
    }
    let len = buf.iter().position(|&byte| byte == 0).unwrap_or(buf.len());
    String::from_utf8_lossy(&buf[..len]).trim().to_string()
}

#[cfg(target_os = "linux")]
fn capability_bits(fd: libc::c_int, event_type: u16, max_code: u16) -> Option<Vec<u8>> {
    let len = (max_code as usize + 8) / 8;
    let mut bits = vec![0u8; len];
    let request = ioc(2, b'E', 0x20 + event_type as u8, len);
    let result = unsafe { libc::ioctl(fd, request, bits.as_mut_ptr()) };
    (result >= 0).then_some(bits)
}

#[cfg(target_os = "linux")]
fn has_code(bits: &[u8], code: u16) -> bool {
    bits.get((code / 8) as usize)
        .is_some_and(|byte| byte & (1 << (code % 8)) != 0)
}

#[cfg(target_os = "linux")]
fn is_keyboard(fd: libc::c_int) -> bool {
    let Some(bits) = capability_bits(fd, EV_KEY, KEY_MAX) else {
        return false;
    };
    has_code(&bits, KEY_A) && has_code(&bits, KEY_LEFT)
}

#[cfg(target_os = "linux")]
fn is_gamepad(fd: libc::c_int) -> bool {
    let Some(abs) = capability_bits(fd, EV_ABS, ABS_MAX) else {
        return false;
    };
    if !has_code(&abs, ABS_X) && !has_code(&abs, ABS_HAT0X) {
        return false;
    }
    let Some(keys) = capability_bits(fd, EV_KEY, KEY_MAX) else {
        return false;
    };
    (BTN_JOYSTICK..=BTN_THUMBR).any(|code| has_code(&keys, code))
        || (BTN_DPAD_UP..=BTN_DPAD_RIGHT).any(|code| has_code(&keys, code))
}

/// Event nodes that look like a keyboard or a gamepad according to the
/// kernel's capability lists. Returns `None` when `/proc/bus/input/devices` is
/// not readable, so the caller can fall back to probing `/dev/input`.
#[cfg(target_os = "linux")]
fn input_event_paths() -> Option<Vec<PathBuf>> {
    let text = std::fs::read_to_string("/proc/bus/input/devices").ok()?;
    Some(parse_input_event_paths(&text))
}

/// Parse the `H: Handlers=`, `B: KEY=` and `B: ABS=` lines of
/// `/proc/bus/input/devices`. The kernel prints bitmap words highest-first, so
/// bit `n` lives in `words[words.len() - 1 - n / 64]`.
#[cfg(target_os = "linux")]
fn parse_input_event_paths(text: &str) -> Vec<PathBuf> {
    let mut out = Vec::new();
    for block in text.trim().split("\n\n") {
        let mut handlers = "";
        let mut key_words: Vec<u64> = Vec::new();
        let mut abs_words: Vec<u64> = Vec::new();
        for line in block.lines() {
            if let Some(value) = line.strip_prefix("H: Handlers=") {
                handlers = value;
            } else if let Some(value) = line.strip_prefix("B: KEY=") {
                key_words = parse_bitmap(value);
            } else if let Some(value) = line.strip_prefix("B: ABS=") {
                abs_words = parse_bitmap(value);
            }
        }
        let keyboard = bitmap_bit(&key_words, KEY_A) && bitmap_bit(&key_words, KEY_LEFT);
        let gamepad = !keyboard && caps_gamepad(&key_words, &abs_words);
        if !keyboard && !gamepad {
            continue;
        }
        for handler in handlers.split_whitespace() {
            if let Some(number) = handler.strip_prefix("event") {
                if !number.is_empty() && number.bytes().all(|b| b.is_ascii_digit()) {
                    out.push(PathBuf::from("/dev/input").join(handler));
                }
            }
        }
    }
    out
}

#[cfg(target_os = "linux")]
fn parse_bitmap(value: &str) -> Vec<u64> {
    value
        .split_whitespace()
        .map(|word| u64::from_str_radix(word, 16))
        .collect::<Result<Vec<_>, _>>()
        .unwrap_or_default()
}

#[cfg(target_os = "linux")]
fn bitmap_bit(words: &[u64], code: u16) -> bool {
    let Some(index) = words.len().checked_sub(code as usize / 64 + 1) else {
        return false;
    };
    words[index] & (1 << (code % 64)) != 0
}

/// A gamepad needs at least one analog axis and one standard gamepad button;
/// this filters out mice/touchpads (relative or absolute X/Y but no buttons in
/// the joystick/gamepad ranges) and keyboards with media axes.
#[cfg(target_os = "linux")]
fn caps_gamepad(key_words: &[u64], abs_words: &[u64]) -> bool {
    let has_axis = bitmap_bit(abs_words, ABS_X) || bitmap_bit(abs_words, ABS_HAT0X);
    if !has_axis {
        return false;
    }
    (BTN_JOYSTICK..=BTN_THUMBR).any(|code| bitmap_bit(key_words, code))
        || (BTN_DPAD_UP..=BTN_DPAD_RIGHT).any(|code| bitmap_bit(key_words, code))
}

#[cfg(target_os = "linux")]
fn open_evdev(path: &std::path::Path) -> std::io::Result<Option<KeyboardDevice>> {
    use std::os::unix::ffi::OsStrExt;

    let c_path = std::ffi::CString::new(path.as_os_str().as_bytes())
        .map_err(|_| std::io::Error::from(std::io::ErrorKind::InvalidInput))?;
    let fd = unsafe {
        libc::open(
            c_path.as_ptr(),
            libc::O_RDONLY | libc::O_NONBLOCK | libc::O_CLOEXEC,
        )
    };
    if fd < 0 {
        return Err(std::io::Error::last_os_error());
    }
    let kind = if is_keyboard(fd) {
        DeviceKind::Keyboard
    } else if is_gamepad(fd) {
        DeviceKind::Gamepad
    } else {
        unsafe { libc::close(fd) };
        return Ok(None);
    };
    let name = ioctl_string(fd, 0x06);
    let phys = ioctl_string(fd, 0x07);
    let uniq = ioctl_string(fd, 0x08);
    let id = fingerprint(&name, &phys, &uniq);
    let gamepad = (kind == DeviceKind::Gamepad).then(|| GamepadState::new(fd));
    Ok(Some(KeyboardDevice {
        id,
        name: if name.is_empty() {
            path.file_name()
                .map(|name| name.to_string_lossy().into_owned())
                .unwrap_or_else(|| {
                    if kind == DeviceKind::Gamepad {
                        "gamepad".to_string()
                    } else {
                        "keyboard".to_string()
                    }
                })
        } else {
            name
        },
        kind,
        keys: [false; 256],
        pressed: [false; 256],
        gamepad,
        source: DeviceSource::Evdev {
            fd,
            path: path.to_path_buf(),
        },
    }))
}

/// One-byte tag of a device name, never zero. See
/// [`crate::sim::settings::PlayerSetup::device_name_tag`].
pub fn name_tag(name: &str) -> u8 {
    let hash = fingerprint(name, "", "");
    let tag = (hash ^ (hash >> 8) ^ (hash >> 16) ^ (hash >> 24)) as u8;
    if tag == 0 {
        1
    } else {
        tag
    }
}

fn fingerprint(name: &str, phys: &str, uniq: &str) -> u32 {
    // A serial number identifies the unit wherever it is plugged in, so the
    // USB port path would only make the id change on replug.
    let phys = if uniq.is_empty() { phys } else { "" };
    let mut hash = 0x811c_9dc5_u32;
    for byte in name
        .bytes()
        .chain(std::iter::once(0))
        .chain(phys.bytes())
        .chain(std::iter::once(0))
        .chain(uniq.bytes())
    {
        hash ^= byte as u32;
        hash = hash.wrapping_mul(0x0100_0193);
    }
    if hash == 0 {
        1
    } else {
        hash
    }
}

/// Linux input-event key codes to the Windows VK codes stored in the cfg.
/// Only keys the game can bind are mapped; mouse buttons and media keys are
/// ignored.
pub fn linux_to_vk(code: u16) -> Option<u8> {
    Some(match code {
        1 => 27,
        2 => 49,
        3 => 50,
        4 => 51,
        5 => 52,
        6 => 53,
        7 => 54,
        8 => 55,
        9 => 56,
        10 => 57,
        11 => 48,
        12 => 189,
        13 => 187,
        14 => 8,
        15 => 9,
        16 => 81,
        17 => 87,
        18 => 69,
        19 => 82,
        20 => 84,
        21 => 89,
        22 => 85,
        23 => 73,
        24 => 79,
        25 => 80,
        26 => 219,
        27 => 221,
        28 => 13,
        29 => 17,
        30 => 65,
        31 => 83,
        32 => 68,
        33 => 70,
        34 => 71,
        35 => 72,
        36 => 74,
        37 => 75,
        38 => 76,
        39 => 186,
        40 => 222,
        41 => 192,
        42 => 16,
        43 => 220,
        44 => 90,
        45 => 88,
        46 => 67,
        47 => 86,
        48 => 66,
        49 => 78,
        50 => 77,
        51 => 188,
        52 => 190,
        53 => 191,
        54 => 16,
        55 => 42,
        56 => 18,
        57 => 32,
        58 => 20,
        59..=68 => 112 + (code - 59) as u8,
        69 => 144,
        70 => 145,
        71 => 103,
        72 => 104,
        73 => 105,
        74 => 109,
        75 => 100,
        76 => 101,
        77 => 102,
        78 => 107,
        79 => 97,
        80 => 98,
        81 => 99,
        82 => 96,
        83 => 110,
        87 => 122,
        88 => 123,
        96 => 13,
        97 => 17,
        98 => 111,
        99 => 44,
        100 => 18,
        102 => 36,
        103 => 38,
        104 => 33,
        105 => 37,
        106 => 39,
        107 => 35,
        108 => 40,
        109 => 34,
        110 => 45,
        111 => 46,
        119 => 19,
        _ => return None,
    })
}

// ---------------------------------------------------------------------------
// XInput2 fallback
// ---------------------------------------------------------------------------

#[cfg(target_os = "linux")]
struct Xi2Backend {
    xlib: x11_dl::xlib::Xlib,
    xinput2: x11_dl::xinput2::XInput2,
    display: *mut x11_dl::xlib::Display,
    opcode: std::os::raw::c_int,
}

#[cfg(target_os = "linux")]
impl Xi2Backend {
    fn open() -> Option<Self> {
        use std::ffi::CString;
        use x11_dl::xinput2::{
            XIAllDevices, XIEventMask, XISetMask, XI_RawKeyPress, XI_RawKeyRelease, XInput2,
        };
        use x11_dl::xlib::Xlib;

        let xlib = Xlib::open().ok()?;
        let xinput2 = XInput2::open().ok()?;
        let display = unsafe { (xlib.XOpenDisplay)(std::ptr::null()) };
        if display.is_null() {
            return None;
        }
        let extension = CString::new("XInputExtension").ok()?;
        let (mut opcode, mut event_base, mut error_base) = (0, 0, 0);
        let available = unsafe {
            (xlib.XQueryExtension)(
                display,
                extension.as_ptr(),
                &mut opcode,
                &mut event_base,
                &mut error_base,
            )
        };
        if available == 0 {
            unsafe { (xlib.XCloseDisplay)(display) };
            return None;
        }
        let (mut major, mut minor) = (2, 3);
        let version = unsafe { (xinput2.XIQueryVersion)(display, &mut major, &mut minor) };
        if version != 0 {
            unsafe { (xlib.XCloseDisplay)(display) };
            return None;
        }

        let root = unsafe { (xlib.XDefaultRootWindow)(display) };
        let mut mask_bits = [0u8; 4];
        XISetMask(&mut mask_bits, XI_RawKeyPress);
        XISetMask(&mut mask_bits, XI_RawKeyRelease);
        let mut mask = XIEventMask {
            deviceid: XIAllDevices,
            mask_len: mask_bits.len() as std::os::raw::c_int,
            mask: mask_bits.as_mut_ptr(),
        };
        unsafe {
            (xinput2.XISelectEvents)(display, root, &mut mask, 1);
            (xlib.XFlush)(display);
        }

        Some(Self {
            xlib,
            xinput2,
            display,
            opcode,
        })
    }

    /// Physical keyboards exposed by XInput2. Prefer slave keyboards (the
    /// physical devices); fall back to master keyboards on servers that do not
    /// expose slaves.
    fn query_keyboards(&self) -> Vec<(i32, String)> {
        use std::ffi::CStr;
        use x11_dl::xinput2::{XIAllDevices, XIMasterKeyboard, XISlaveKeyboard};

        let mut count = 0;
        let info = unsafe { (self.xinput2.XIQueryDevice)(self.display, XIAllDevices, &mut count) };
        if info.is_null() || count <= 0 {
            return Vec::new();
        }
        let mut slaves = Vec::new();
        let mut masters = Vec::new();
        for index in 0..count {
            let device = unsafe { &*info.add(index as usize) };
            if device.name.is_null() || device.enabled == 0 {
                continue;
            }
            let name = unsafe { CStr::from_ptr(device.name) }
                .to_string_lossy()
                .trim()
                .to_string();
            if name.is_empty() || is_xtest_name(&name) {
                continue;
            }
            if device._use == XISlaveKeyboard {
                slaves.push((device.deviceid, name));
            } else if device._use == XIMasterKeyboard {
                masters.push((device.deviceid, name));
            }
        }
        unsafe { (self.xinput2.XIFreeDeviceInfo)(info) };

        let mut list = if slaves.is_empty() { masters } else { slaves };
        list.sort_by_key(|(xid, _)| *xid);
        // Identical keyboards can share a name. Add a stable-enough ordinal so
        // each gets a distinct fingerprint and appears once in the list.
        let mut counts = std::collections::HashMap::<String, usize>::new();
        for (_, name) in &mut list {
            let count = counts.entry(name.clone()).or_insert(0);
            *count += 1;
            if *count > 1 {
                *name = format!("{name} #{}", *count);
            }
        }
        list
    }

    fn poll(&mut self, devices: &mut [KeyboardDevice]) {
        use x11_dl::xinput2::{XIRawEvent, XI_RawKeyPress, XI_RawKeyRelease};
        use x11_dl::xlib::{GenericEvent, XEvent};

        unsafe {
            while (self.xlib.XPending)(self.display) > 0 {
                let mut event: XEvent = std::mem::zeroed();
                (self.xlib.XNextEvent)(self.display, &mut event);
                if event.type_ != GenericEvent {
                    continue;
                }
                let cookie = &mut event.generic_event_cookie;
                if cookie.extension != self.opcode {
                    continue;
                }
                if (self.xlib.XGetEventData)(self.display, cookie) == 0 {
                    continue;
                }
                if cookie.evtype == XI_RawKeyPress || cookie.evtype == XI_RawKeyRelease {
                    let raw = &*(cookie.data as *const XIRawEvent);
                    let source = if raw.sourceid != 0 {
                        raw.sourceid
                    } else {
                        raw.deviceid
                    };
                    let keycode = raw.detail;
                    if (8..=255).contains(&keycode) {
                        if let Some(vk) = linux_to_vk((keycode - 8) as u16) {
                            let down = cookie.evtype == XI_RawKeyPress;
                            if let Some(device) = devices.iter_mut().find(|device| {
                                matches!(
                                    device.source,
                                    DeviceSource::Xi2 { xid } if xid == source || xid == raw.deviceid
                                )
                            }) {
                                if down {
                                    set_key_down(
                                        &mut device.keys,
                                        &mut device.pressed,
                                        vk,
                                    );
                                } else {
                                    device.keys[vk as usize] = false;
                                }
                            }
                        }
                    }
                }
                (self.xlib.XFreeEventData)(self.display, cookie);
            }
        }
    }
}

#[cfg(target_os = "linux")]
impl Drop for Xi2Backend {
    fn drop(&mut self) {
        unsafe {
            (self.xlib.XCloseDisplay)(self.display);
        }
    }
}

#[cfg(test)]
mod tests {
    #![allow(clippy::field_reassign_with_default)]
    use super::*;

    #[test]
    fn linux_key_codes_map_to_the_cfg_vks() {
        assert_eq!(linux_to_vk(30), Some(65)); // A
        assert_eq!(linux_to_vk(105), Some(37)); // Left
        assert_eq!(linux_to_vk(106), Some(39)); // Right
        assert_eq!(linux_to_vk(103), Some(38)); // Up
        assert_eq!(linux_to_vk(108), Some(40)); // Down
        assert_eq!(linux_to_vk(57), Some(32)); // Space
        assert_eq!(linux_to_vk(55), Some(42)); // keypad * uses keys.dat code 42
        assert_eq!(linux_to_vk(110), Some(45)); // Insert
        assert_eq!(linux_to_vk(111), Some(46)); // Delete
        assert_eq!(linux_to_vk(0x110), None, "mouse buttons are ignored");
    }

    #[test]
    fn keyd_virtual_keyboard_is_recognised() {
        assert!(is_keyd_name("keyd virtual keyboard"));
        assert!(is_keyd_name("keyd virtual keyboard #2"));
        assert!(!is_keyd_name("AT Translated Set 2 keyboard"));
        assert!(!is_keyd_name("Xvfb keyboard"));
    }

    #[test]
    fn xtest_and_xwayland_virtual_devices_are_recognised() {
        assert!(is_xtest_name("Virtual core XTEST keyboard"));
        assert!(!is_xtest_name("AT Translated Set 2 keyboard"));
        assert!(is_xwayland_name("xwayland-keyboard:94"));
        assert!(is_xwayland_name("xwayland-keyboard:49"));
        assert!(!is_xwayland_name("Xvfb keyboard"));
    }

    #[test]
    fn fingerprint_is_stable_and_nonzero() {
        let id = fingerprint("Keyboard", "usb-1/input0", "");
        assert_ne!(id, 0);
        assert_eq!(id, fingerprint("Keyboard", "usb-1/input0", ""));
        assert_ne!(id, fingerprint("Keyboard", "usb-2/input0", ""));
        assert_ne!(fingerprint("", "", ""), 0);
    }

    #[cfg(target_os = "linux")]
    #[test]
    fn key_bitmap_uses_kernel_word_order() {
        // Highest word first: bit 30 is in the second (last) word, bit 105
        // would be in the first word.
        let words = [0u64, 1 << 30];
        assert!(bitmap_bit(&words, 30));
        assert!(!bitmap_bit(&words, 105));
    }

    #[test]
    fn gamepad_control_codes_round_trip_to_physical_inputs() {
        assert_eq!(button_code(PAD_SOUTH), Some(0x130));
        assert_eq!(dpad_code(0xa0), Some(0x220)); // D-pad Up
        assert_eq!(axis_control(PAD_LEFT_STICK_LEFT), Some((0, false)));
        assert_eq!(axis_control(PAD_LEFT_STICK_RIGHT), Some((0, true)));
        assert_eq!(gamepad_control_name(PAD_SOUTH), "A");
        assert_eq!(gamepad_control_name(PAD_LEFT_STICK_LEFT), "LSX-");
    }

    #[cfg(target_os = "linux")]
    #[test]
    fn gamepad_axis_and_button_controls_use_deadzone() {
        let mut pad = GamepadState {
            axis_values: [0; 32],
            axis_ranges: [None; 32],
            buttons: [false; 0x300],
            controls: [false; 256],
            pressed: [false; 256],
        };
        pad.axis_ranges[0] = Some(AxisRange {
            min: -1000,
            max: 1000,
            flat: 200,
        });
        pad.axis_values[0] = 0;
        assert!(!pad.control_active(PAD_LEFT_STICK_LEFT));
        assert!(!pad.control_active(PAD_LEFT_STICK_RIGHT));

        pad.axis_values[0] = -1000;
        assert!(pad.control_active(PAD_LEFT_STICK_LEFT));
        assert!(!pad.control_active(PAD_LEFT_STICK_RIGHT));

        pad.axis_values[0] = 150; // inside the 200-unit deadzone
        assert!(!pad.control_active(PAD_LEFT_STICK_RIGHT));
        pad.axis_values[0] = 1000;
        assert!(pad.control_active(PAD_LEFT_STICK_RIGHT));

        // Small digital hat ranges (-1..1) must still register both directions.
        pad.axis_ranges[1] = Some(AxisRange {
            min: -1,
            max: 1,
            flat: 0,
        });
        pad.axis_values[1] = -1;
        assert!(pad.control_active(0xc2)); // axis 1 negative
        pad.axis_values[1] = 1;
        assert!(pad.control_active(0xc3)); // axis 1 positive

        pad.buttons[0x130] = true;
        assert!(pad.control_active(PAD_SOUTH));
    }

    #[cfg(target_os = "linux")]
    #[test]
    fn proc_input_scan_finds_gamepads_but_not_mice() {
        let text = "\
I: Bus=0003 Vendor=045e Product=028e Version=0110
N: Name=\"Fake Gamepad\"
P: Phys=usb-1/input0
S: Sysfs=/devices/virtual/input/input20
U: Uniq=
H: Handlers=js0 event20
B: PROP=0
B: EV=20000b
B: KEY=1000000000000 0 0 0 0
B: ABS=1

I: Bus=0018 Vendor=06cb Product=ce07 Version=0100
N: Name=\"Mouse\"
P: Phys=i2c-mouse/input0
U: Uniq=
H: Handlers=event9 mouse0
B: PROP=0
B: EV=17
B: KEY=30000 0 0 0 0
B: ABS=3
";
        assert_eq!(
            parse_input_event_paths(text),
            vec![PathBuf::from("/dev/input/event20")]
        );
    }

    #[cfg(target_os = "linux")]
    #[test]
    fn proc_input_scan_keeps_only_keyboard_event_nodes() {
        let text = "\
I: Bus=0011 Vendor=0001 Product=0001 Version=ab83
N: Name=\"AT Translated Set 2 keyboard\"
P: Phys=isa0060/serio0/input0
S: Sysfs=/devices/platform/i8042/serio0/input/input4
U: Uniq=
H: Handlers=sysrq kbd leds event4 rfkill
B: PROP=0
B: EV=120013
B: KEY=6000000000000020 0 0 110500f02100007 ff803078f900d401 feffffdfffcfffff fffffffffffffffe

I: Bus=0018 Vendor=06cb Product=ce07 Version=0100
N: Name=\"SYNA30AF:00 06CB:CE07 Mouse\"
P: Phys=i2c-SYNA30AF:00
S: Sysfs=/devices/platform/AMDI0010:00/i2c-0/i2c-SYNA30AF:00/0018:06CB:CE07.0001/input/input12
U: Uniq=
H: Handlers=event9 mouse0
B: PROP=0
B: EV=17
B: KEY=30000 0 0 0 0
B: REL=3
";
        assert_eq!(
            parse_input_event_paths(text),
            vec![PathBuf::from("/dev/input/event4")]
        );
    }

    #[cfg(target_os = "linux")]
    #[test]
    fn key_events_keep_pressed_edges_and_ignore_repeat() {
        let mut keys = [false; 256];
        let mut pressed = [false; 256];
        apply_event(&mut keys, &mut pressed, EV_KEY, 30, 1); // A down
        assert!(keys[65] && pressed[65]);
        pressed = [false; 256];
        apply_event(&mut keys, &mut pressed, EV_KEY, 30, 2); // repeat
        assert!(keys[65]);
        assert!(!pressed[65]);
        apply_event(&mut keys, &mut pressed, EV_KEY, 30, 0); // up
        assert!(!keys[65]);
        apply_event(&mut keys, &mut pressed, 0x02, 30, 1); // EV_REL
        assert!(!keys[65]);
    }

    #[cfg(target_os = "linux")]
    fn named(id: u32, name: &str) -> KeyboardDevice {
        KeyboardDevice {
            id,
            name: name.to_string(),
            kind: DeviceKind::Keyboard,
            keys: [false; 256],
            pressed: [false; 256],
            gamepad: None,
            source: DeviceSource::Xi2 { xid: -1 },
        }
    }

    #[cfg(target_os = "linux")]
    #[test]
    fn serial_makes_the_id_port_independent() {
        assert_eq!(
            fingerprint("Kbd", "usb-1/input0", "SN1"),
            fingerprint("Kbd", "usb-2/input0", "SN1")
        );
        assert_ne!(
            fingerprint("Kbd", "usb-1/input0", "SN1"),
            fingerprint("Kbd", "usb-1/input0", "SN2")
        );
    }

    #[cfg(target_os = "linux")]
    #[test]
    fn replugged_keyboard_reclaims_its_player() {
        let mut manager = KeyboardManager::empty(true);
        manager.devices.push(named(20, "Acme Keyboard")); // new id after replug
        manager.devices.push(named(30, "Other Pad"));
        let mut settings = Settings::default();
        settings.players[0].set_keyboard_id(10); // gone
        settings.players[0].set_device_name_tag(name_tag("Acme Keyboard"));
        assert!(manager.reclaim(&mut settings));
        assert_eq!(settings.players[0].keyboard_id(), 20);
        assert!(!manager.reclaim(&mut settings), "second pass is a no-op");
    }

    #[cfg(target_os = "linux")]
    #[test]
    fn reclaim_does_not_guess_between_identical_spares() {
        let mut manager = KeyboardManager::empty(true);
        manager.devices.push(named(20, "Acme Keyboard"));
        manager.devices.push(named(21, "Acme Keyboard"));
        let mut settings = Settings::default();
        settings.players[0].set_keyboard_id(10);
        settings.players[0].set_device_name_tag(name_tag("Acme Keyboard"));
        assert!(!manager.reclaim(&mut settings));
        assert_eq!(settings.players[0].keyboard_id(), 10);
        // A device another player already owns is not a candidate either.
        manager.devices.pop();
        settings.players[1].set_keyboard_id(20);
        assert!(!manager.reclaim(&mut settings));
    }

    #[cfg(target_os = "linux")]
    #[test]
    fn per_player_routing_separates_two_keyboards() {
        fn fake(id: u32, vk: u8) -> KeyboardDevice {
            let mut keys = [false; 256];
            keys[vk as usize] = true;
            KeyboardDevice {
                id,
                name: format!("fake-{id}"),
                kind: DeviceKind::Keyboard,
                keys,
                pressed: [false; 256],
                gamepad: None,
                source: DeviceSource::Xi2 { xid: -1 },
            }
        }

        let mut manager = KeyboardManager::empty(true);
        manager.devices.push(fake(7, 37)); // Left
        manager.devices.push(fake(8, 39)); // Right

        let mut settings = Settings::default();
        settings.per_keyboard = true;
        settings.players[0].set_keyboard_id(7);
        settings.players[1].set_keyboard_id(8);
        // The focused window receives both keys.
        let mut snap = InputSnapshot::default();
        snap.keys[37] = true;
        snap.keys[39] = true;
        manager.poll(&mut snap, &settings);

        assert!(snap.key(37) && snap.key(39), "global union still works");
        assert!(snap.key_for(0, 37));
        assert!(!snap.key_for(0, 39));
        assert!(!snap.key_for(1, 37));
        assert!(snap.key_for(1, 39));
    }

    #[cfg(target_os = "linux")]
    #[test]
    fn keys_typed_into_another_window_are_ignored() {
        let mut manager = KeyboardManager::empty(true);
        let mut fake = |id: u32, vk: usize| {
            let mut keys = [false; 256];
            keys[vk] = true;
            KeyboardDevice {
                id,
                name: format!("kbd{id}"),
                kind: DeviceKind::Keyboard,
                keys,
                pressed: keys,
                gamepad: None,
                source: DeviceSource::Xi2 { xid: -1 },
            }
        };
        manager.devices.push(fake(7, 37));
        let mut settings = Settings::default();
        settings.per_keyboard = true;
        settings.players[0].set_keyboard_id(7);
        // The device sees the key, the game window (not focused) does not.
        let mut snap = InputSnapshot::default();
        manager.poll(&mut snap, &settings);
        assert!(!snap.key(37));
        assert!(!snap.key_for(0, 37));
        assert!(manager.first_captured().is_none());
    }

    #[test]
    fn unavailable_manager_keeps_merged_input() {
        let mut manager = KeyboardManager::empty(false);
        manager.status = "test".to_string();
        let mut snap = InputSnapshot::default();
        snap.keys[37] = true;
        let mut settings = Settings::default();
        settings.per_keyboard = false;
        manager.poll(&mut snap, &settings);
        assert!(!snap.per_player);
        assert!(snap.key(37));
    }

    #[test]
    fn enabled_mode_without_devices_falls_back_per_player() {
        let mut manager = KeyboardManager::empty(true);
        let mut snap = InputSnapshot::default();
        snap.keys[65] = true;
        let mut settings = Settings::default();
        settings.per_keyboard = true;
        settings.players[0].set_keyboard_id(12345);
        manager.poll(&mut snap, &settings);
        assert!(snap.per_player);
        // Missing devices and unassigned players still see the merged state.
        assert!(snap.key_for(0, 65));
        assert!(snap.key_for(1, 65));
    }
}
