//! Per-physical-keyboard input.
//!
//! Macroquad/miniquad key events carry no device id, so two USB keyboards that
//! both press the same key are indistinguishable. This module provides two
//! Linux backends with the same interface:
//!
//! 1. **evdev** (primary): reads `/dev/input/event*` directly and gives stable
//!    kernel device identities. It needs read permission, normally `input`
//!    group membership.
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
//! 164/188-byte file size.

use std::path::PathBuf;
use std::time::{Duration, Instant};

use crate::sim::settings::Settings;
use crate::sim::{InputSnapshot, MAX_PLAYERS};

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

#[cfg(target_os = "linux")]
#[derive(Debug)]
enum DeviceSource {
    Evdev { fd: libc::c_int, path: PathBuf },
    Xi2 { xid: i32 },
}

/// One open keyboard.
#[derive(Debug)]
pub struct KeyboardDevice {
    /// Stable fingerprint (non-zero).
    pub id: u32,
    /// Kernel/XInput device name.
    pub name: String,
    /// Current VK state on this device.
    pub keys: [bool; 256],
    /// Rising edges since the last `poll`.
    pub pressed: [bool; 256],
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
        }
    }

    pub fn status(&self) -> &str {
        &self.status
    }

    /// Short, user-facing text for the Setup hover panel.
    pub fn short_status(&self) -> String {
        if !self.devices.is_empty() {
            if self.xwayland_merged() {
                return format!("{} keyboard(s); XWayland merges them", self.devices.len());
            }
            if self.keyd_detected() {
                return format!("{} keyboard(s); keyd merges devices", self.devices.len());
            }
            return format!(
                "{} keyboard(s) via {}",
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
        "No keyboards found; merged input is used".to_string()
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

    /// Fingerprint of the first device with a rising edge this frame, in the
    /// sorted device order. Used by Setup key rebinding.
    pub fn first_pressed(&self) -> Option<(u32, u8)> {
        for device in &self.devices {
            if let Some(vk) = (0..256u16).find(|&vk| device.pressed[vk as usize]) {
                return Some((device.id, vk as u8));
            }
        }
        None
    }

    /// Drain every device, merge into the global snapshot and, when enabled,
    /// build the per-player arrays from each player's assigned fingerprint.
    pub fn poll(&mut self, snap: &mut InputSnapshot, settings: &Settings) {
        if self.last_scan.elapsed() >= Duration::from_secs(2) {
            self.rescan();
        }

        #[cfg(target_os = "linux")]
        {
            for device in &mut self.devices {
                device.pressed = [false; 256];
            }
            match self.backend {
                BackendKind::Evdev => {
                    let mut dead = Vec::new();
                    for device in &mut self.devices {
                        if let DeviceSource::Evdev { fd, path } = &device.source {
                            if !read_evdev(*fd, &mut device.keys, &mut device.pressed) {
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
            for vk in 0..256 {
                snap.keys[vk] |= device.keys[vk];
                snap.pressed[vk] |= device.pressed[vk];
            }
        }

        snap.player_keys = [[false; 256]; MAX_PLAYERS];
        snap.player_pressed = [[false; 256]; MAX_PLAYERS];
        snap.per_player = settings.per_keyboard;
        if !settings.per_keyboard {
            return;
        }
        for (index, player) in settings.players.iter().enumerate() {
            let id = player.keyboard_id();
            match self.device(id) {
                Some(device) if id != 0 => {
                    snap.player_keys[index] = device.keys;
                    snap.player_pressed[index] = device.pressed;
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
            // device and exposes its KEY capability bitmap. Open only nodes
            // that actually claim A and Left, instead of probing every
            // `/dev/input/event*` node. Closing an evdev descriptor is far from
            // free (4..20 ms here), so the old probe-everything scan stalled the
            // main thread for ~200 ms every two seconds.
            let mut candidates = keyboard_event_paths().unwrap_or_else(|| {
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
            self.status =
                self.keyd_aware(format!("{} evdev keyboard(s) detected", self.devices.len()));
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
                        keys,
                        pressed,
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
            "no readable keyboards: add your user to the input group".to_string()
        } else if self.xi2.is_none() && self.xi2_enabled {
            "no keyboards found; XInput2 unavailable".to_string()
        } else {
            "no keyboards found; merged input is used".to_string()
        };
    }

    fn sort_devices(&mut self) {
        self.devices
            .sort_by(|a, b| a.name.cmp(&b.name).then(a.id.cmp(&b.id)));
    }

    fn update_status(&mut self) {
        self.status = if self.devices.is_empty() {
            "no keyboards found; merged input is used".to_string()
        } else {
            self.keyd_aware(format!(
                "{} keyboard(s) detected via {}",
                self.devices.len(),
                self.backend.label()
            ))
        };
    }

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
const KEY_A: u16 = 30;
#[cfg(target_os = "linux")]
const KEY_LEFT: u16 = 105;
#[cfg(target_os = "linux")]
const KEY_MAX: u16 = 0x2ff;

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
fn is_keyboard(fd: libc::c_int) -> bool {
    let mut bits = [0u8; (KEY_MAX as usize + 8) / 8];
    let request = ioc(2, b'E', 0x20 + EV_KEY as u8, bits.len());
    let result = unsafe { libc::ioctl(fd, request, bits.as_mut_ptr()) };
    if result < 0 {
        return false;
    }
    let has = |code: u16| bits[(code / 8) as usize] & (1 << (code % 8)) != 0;
    has(KEY_A) && has(KEY_LEFT)
}

/// Event nodes that advertise both `KEY_A` and `KEY_LEFT` in the kernel's
/// capability list. Returns `None` when `/proc/bus/input/devices` is not
/// readable, so the caller can fall back to probing `/dev/input`.
#[cfg(target_os = "linux")]
fn keyboard_event_paths() -> Option<Vec<PathBuf>> {
    let text = std::fs::read_to_string("/proc/bus/input/devices").ok()?;
    Some(parse_keyboard_event_paths(&text))
}

/// Parse the `H: Handlers=` and `B: KEY=` lines of `/proc/bus/input/devices`.
/// The kernel prints bitmap words highest-first, so key bit `n` lives in
/// `words[words.len() - 1 - n / 64]`.
#[cfg(target_os = "linux")]
fn parse_keyboard_event_paths(text: &str) -> Vec<PathBuf> {
    let mut out = Vec::new();
    for block in text.trim().split("\n\n") {
        let mut handlers = "";
        let mut key_words: Vec<u64> = Vec::new();
        for line in block.lines() {
            if let Some(value) = line.strip_prefix("H: Handlers=") {
                handlers = value;
            } else if let Some(value) = line.strip_prefix("B: KEY=") {
                key_words = value
                    .split_whitespace()
                    .map(|word| u64::from_str_radix(word, 16))
                    .collect::<Result<Vec<_>, _>>()
                    .unwrap_or_default();
            }
        }
        if key_words.is_empty()
            || !key_bit(&key_words, KEY_A)
            || !key_bit(&key_words, KEY_LEFT)
        {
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
fn key_bit(words: &[u64], code: u16) -> bool {
    let Some(index) = words.len().checked_sub(code as usize / 64 + 1) else {
        return false;
    };
    words[index] & (1 << (code % 64)) != 0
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
    if !is_keyboard(fd) {
        unsafe { libc::close(fd) };
        return Ok(None);
    }
    let name = ioctl_string(fd, 0x06);
    let phys = ioctl_string(fd, 0x07);
    let uniq = ioctl_string(fd, 0x08);
    let id = fingerprint(&name, &phys, &uniq);
    Ok(Some(KeyboardDevice {
        id,
        name: if name.is_empty() {
            path.file_name()
                .map(|name| name.to_string_lossy().into_owned())
                .unwrap_or_else(|| "keyboard".to_string())
        } else {
            name
        },
        keys: [false; 256],
        pressed: [false; 256],
        source: DeviceSource::Evdev {
            fd,
            path: path.to_path_buf(),
        },
    }))
}

fn fingerprint(name: &str, phys: &str, uniq: &str) -> u32 {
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
        assert!(key_bit(&words, 30));
        assert!(!key_bit(&words, 105));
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
            parse_keyboard_event_paths(text),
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
    #[test]
    fn per_player_routing_separates_two_keyboards() {
        fn fake(id: u32, vk: u8) -> KeyboardDevice {
            let mut keys = [false; 256];
            keys[vk as usize] = true;
            KeyboardDevice {
                id,
                name: format!("fake-{id}"),
                keys,
                pressed: [false; 256],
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
        let mut snap = InputSnapshot::default();
        manager.poll(&mut snap, &settings);

        assert!(snap.key(37) && snap.key(39), "global union still works");
        assert!(snap.key_for(0, 37));
        assert!(!snap.key_for(0, 39));
        assert!(!snap.key_for(1, 37));
        assert!(snap.key_for(1, 39));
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
