//! Per-physical-keyboard input on Linux.
//!
//! Macroquad/miniquad key events carry no device id, so two USB keyboards that
//! both press the same key are indistinguishable. This module reads the Linux
//! `evdev` event nodes directly (the same nodes X/Wayland read) and keeps a
//! separate key state per device. It is optional: without read access to
//! `/dev/input/event*`, the manager reports a status string and the game keeps
//! using the merged macroquad input.
//!
//! Device identity is a stable FNV-1a fingerprint of the kernel name, physical
//! path and unique id. A player's fingerprint is stored in the first four
//! reserved bytes of their cfg record, so assignments survive restarts without
//! changing the 164/188-byte file size.
//!
//! The backend is deliberately allocation-light and polling-based: `poll`
//! drains each non-blocking fd, then merges the device states into the
//! `InputSnapshot` (global union plus optional per-player arrays).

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

/// One open keyboard.
#[derive(Debug)]
pub struct KeyboardDevice {
    /// Stable fingerprint (non-zero).
    pub id: u32,
    /// Kernel device name, e.g. "AT Translated Set 2 keyboard".
    pub name: String,
    /// Current VK state on this device.
    pub keys: [bool; 256],
    /// Rising edges since the last `poll`.
    pub pressed: [bool; 256],
    #[cfg(target_os = "linux")]
    fd: libc::c_int,
    path: PathBuf,
}

impl Drop for KeyboardDevice {
    fn drop(&mut self) {
        #[cfg(target_os = "linux")]
        unsafe {
            libc::close(self.fd);
        }
    }
}

impl KeyboardDevice {
    #[cfg(target_os = "linux")]
    fn read_events(&mut self) -> bool {
        if self.fd < 0 {
            return true;
        }
        let event_size = std::mem::size_of::<libc::input_event>();
        let mut buf = [0u8; 24 * 64];
        // Bound the work per frame if a device is flooding; anything left is
        // picked up next poll.
        for _ in 0..16 {
            let n =
                unsafe { libc::read(self.fd, buf.as_mut_ptr() as *mut libc::c_void, buf.len()) };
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
                apply_event(
                    &mut self.keys,
                    &mut self.pressed,
                    event.type_,
                    event.code,
                    event.value,
                );
            }
            if (n as usize) < buf.len() {
                return true;
            }
        }
        true
    }
}

pub struct KeyboardManager {
    devices: Vec<KeyboardDevice>,
    last_scan: Instant,
    enabled: bool,
    status: String,
}

impl KeyboardManager {
    pub fn new() -> Self {
        let enabled = std::env::var("WURMIEMANIA_EVDEV")
            .map(|value| value != "0" && !value.eq_ignore_ascii_case("false"))
            .unwrap_or(true);
        let mut manager = Self {
            devices: Vec::new(),
            last_scan: Instant::now(),
            enabled,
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
            status: String::new(),
        }
    }

    pub fn status(&self) -> &str {
        &self.status
    }

    /// Short, user-facing text for the Setup hover panel.
    pub fn short_status(&self) -> String {
        if !self.devices.is_empty() {
            return format!("{} keyboard(s) detected", self.devices.len());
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
            let mut dead = Vec::new();
            for device in &mut self.devices {
                if !device.read_events() {
                    dead.push(device.path.clone());
                }
            }
            if !dead.is_empty() {
                self.devices.retain(|device| !dead.contains(&device.path));
                self.update_status();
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
            self.status = "per-keyboard input disabled".to_string();
            return;
        }
        #[cfg(not(target_os = "linux"))]
        {
            self.status = "per-keyboard input needs Linux evdev".to_string();
        }
        #[cfg(target_os = "linux")]
        {
            self.scan_linux();
        }
    }

    #[cfg(target_os = "linux")]
    fn scan_linux(&mut self) {
        use std::fs;

        let Ok(entries) = fs::read_dir("/dev/input") else {
            self.status = "cannot read /dev/input".to_string();
            return;
        };
        let mut paths = Vec::new();
        for entry in entries.flatten() {
            let name = entry.file_name();
            let name = name.to_string_lossy();
            if name.starts_with("event") && name[5..].bytes().all(|b| b.is_ascii_digit()) {
                paths.push(entry.path());
            }
        }
        paths.sort();

        let mut open_paths: Vec<PathBuf> = self
            .devices
            .iter()
            .map(|device| device.path.clone())
            .collect();
        let mut denied = 0usize;
        for path in paths {
            if open_paths.contains(&path) {
                continue;
            }
            match open_device(&path) {
                Ok(Some(device)) => {
                    if self.devices.iter().any(|other| other.id == device.id) {
                        // Same physical keyboard exposed twice; keep one.
                        continue;
                    }
                    open_paths.push(path);
                    self.devices.push(device);
                }
                Ok(None) => {}
                Err(_) => denied += 1,
            }
        }
        // Drop nodes that disappeared from /dev/input.
        self.devices
            .retain(|device| std::path::Path::new(&device.path).exists());
        self.devices
            .sort_by(|a, b| a.name.cmp(&b.name).then(a.id.cmp(&b.id)));
        self.update_status_with(denied);
    }

    fn update_status(&mut self) {
        self.update_status_with(0);
    }

    fn update_status_with(&mut self, denied: usize) {
        self.status = if self.devices.is_empty() {
            if denied > 0 {
                "no readable keyboards: add your user to the input group".to_string()
            } else {
                "no keyboards found; merged input is used".to_string()
            }
        } else {
            format!("{} keyboard(s) detected", self.devices.len())
        };
    }
}

impl Default for KeyboardManager {
    fn default() -> Self {
        Self::new()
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
        1 => {
            keys[vk as usize] = true;
            pressed[vk as usize] = true;
        }
        // 2 = autorepeat: still down, but not a new press.
        _ => keys[vk as usize] = true,
    }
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

#[cfg(target_os = "linux")]
fn open_device(path: &std::path::Path) -> std::io::Result<Option<KeyboardDevice>> {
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
        fd,
        path: path.to_path_buf(),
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
        1 => 27, // Esc
        2 => 49, // 1
        3 => 50,
        4 => 51,
        5 => 52,
        6 => 53,
        7 => 54,
        8 => 55,
        9 => 56,
        10 => 57,  // 9
        11 => 48,  // 0
        12 => 189, // minus
        13 => 187, // equal
        14 => 8,   // backspace
        15 => 9,   // tab
        16 => 81,  // Q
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
        28 => 13, // enter
        29 => 17, // left ctrl
        30 => 65, // A
        31 => 83,
        32 => 68,
        33 => 70,
        34 => 71,
        35 => 72,
        36 => 74,
        37 => 75,
        38 => 76,
        39 => 186, // semicolon
        40 => 222, // apostrophe
        41 => 192, // grave
        42 => 16,  // left shift
        43 => 220,
        44 => 90, // Z
        45 => 88,
        46 => 67,
        47 => 86,
        48 => 66,
        49 => 78,
        50 => 77,
        51 => 188,                          // comma
        52 => 190,                          // period
        53 => 191,                          // slash
        54 => 16,                           // right shift
        55 => 42,                           // keypad *
        56 => 18,                           // left alt
        57 => 32,                           // space
        58 => 20,                           // caps lock
        59..=68 => 112 + (code - 59) as u8, // F1..F10
        69 => 144,                          // num lock
        70 => 145,                          // scroll lock
        71 => 103,                          // KP7
        72 => 104,                          // KP8
        73 => 105,                          // KP9
        74 => 109,                          // KP-
        75 => 100,                          // KP4
        76 => 101,                          // KP5
        77 => 102,                          // KP6
        78 => 107,                          // KP+
        79 => 97,                           // KP1
        80 => 98,                           // KP2
        81 => 99,                           // KP3
        82 => 96,                           // KP0
        83 => 110,                          // KP.
        87 => 122,                          // F11
        88 => 123,                          // F12
        96 => 13,                           // KP enter
        97 => 17,                           // right ctrl
        98 => 111,                          // KP/
        99 => 44,                           // print screen
        100 => 18,                          // right alt
        102 => 36,                          // home
        103 => 38,                          // up
        104 => 33,                          // page up
        105 => 37,                          // left
        106 => 39,                          // right
        107 => 35,                          // end
        108 => 40,                          // down
        109 => 34,                          // page down
        110 => 45,                          // insert
        111 => 46,                          // delete
        119 => 19,                          // pause
        _ => return None,
    })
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
    fn fingerprint_is_stable_and_nonzero() {
        let id = fingerprint("Keyboard", "usb-1/input0", "");
        assert_ne!(id, 0);
        assert_eq!(id, fingerprint("Keyboard", "usb-1/input0", ""));
        assert_ne!(id, fingerprint("Keyboard", "usb-2/input0", ""));
        assert_ne!(fingerprint("", "", ""), 0);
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
                fd: -1,
                path: PathBuf::from(format!("/dev/input/fake-{id}")),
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
