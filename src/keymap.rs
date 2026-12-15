//! Windows virtual-key mapping for macroquad's key codes.
//!
//! The original stores DirectInput/Windows VK codes in `wurmiemania.cfg`.
//! Macroquad/miniquad uses its own enum; this table translates between them so
//! the original config file remains valid.

use macroquad::prelude::{is_key_down, is_key_pressed, KeyCode};

use crate::sim::InputSnapshot;

pub fn vk_of(key: KeyCode) -> Option<u8> {
    use KeyCode::*;
    let vk = match key {
        Space => 32,
        // OEM punctuation uses the Windows VK_OEM_* codes, not ASCII. The
        // ASCII values collide with real keys (`46` = Delete, `96` = Numpad0,
        // `39` = Right, `44` = PrintScreen), which made `.` display DEL and
        // `` ` `` bind as NUM0. The cfg then stores a unique code.
        Apostrophe => 222,
        Comma => 188,
        Minus => 189,
        Period => 190,
        Slash => 191,
        Semicolon => 186,
        Equal => 187,
        LeftBracket => 219,
        Backslash => 220,
        RightBracket => 221,
        GraveAccent => 192,
        Escape => 27,
        Enter => 13,
        Tab => 9,
        Backspace => 8,
        Insert => 45,
        Delete => 46,
        Right => 39,
        Left => 37,
        Down => 40,
        Up => 38,
        PageUp => 33,
        PageDown => 34,
        Home => 36,
        End => 35,
        CapsLock => 20,
        ScrollLock => 145,
        NumLock => 144,
        PrintScreen => 44,
        Pause => 19,
        F1 => 112,
        F2 => 113,
        F3 => 114,
        F4 => 115,
        F5 => 116,
        F6 => 117,
        F7 => 118,
        F8 => 119,
        F9 => 120,
        F10 => 121,
        F11 => 122,
        F12 => 123,
        Kp0 => 96,
        Kp1 => 97,
        Kp2 => 98,
        Kp3 => 99,
        Kp4 => 100,
        Kp5 => 101,
        Kp6 => 102,
        Kp7 => 103,
        Kp8 => 104,
        Kp9 => 105,
        KpDecimal => 110,
        KpDivide => 111,
        // `keys.dat` names the keypad `*` as 42 (`numhv`), not VK_MULTIPLY 106.
        KpMultiply => 42,
        KpSubtract => 109,
        KpAdd => 107,
        KpEnter => 13,
        LeftShift | RightShift => 16,
        LeftControl | RightControl => 17,
        LeftAlt | RightAlt => 18,
        A => 65,
        B => 66,
        C => 67,
        D => 68,
        E => 69,
        F => 70,
        G => 71,
        H => 72,
        I => 73,
        J => 74,
        K => 75,
        L => 76,
        M => 77,
        N => 78,
        O => 79,
        P => 80,
        Q => 81,
        R => 82,
        S => 83,
        T => 84,
        U => 85,
        V => 86,
        W => 87,
        X => 88,
        Y => 89,
        Z => 90,
        Key0 => 48,
        Key1 => 49,
        Key2 => 50,
        Key3 => 51,
        Key4 => 52,
        Key5 => 53,
        Key6 => 54,
        Key7 => 55,
        Key8 => 56,
        Key9 => 57,
        _ => return None,
    };
    Some(vk)
}

pub const ALL_KEYS: &[KeyCode] = &[
    KeyCode::Space,
    KeyCode::Apostrophe,
    KeyCode::Comma,
    KeyCode::Minus,
    KeyCode::Period,
    KeyCode::Slash,
    KeyCode::Semicolon,
    KeyCode::Equal,
    KeyCode::LeftBracket,
    KeyCode::Backslash,
    KeyCode::RightBracket,
    KeyCode::GraveAccent,
    KeyCode::Escape,
    KeyCode::Enter,
    KeyCode::Tab,
    KeyCode::Backspace,
    KeyCode::Insert,
    KeyCode::Delete,
    KeyCode::Right,
    KeyCode::Left,
    KeyCode::Down,
    KeyCode::Up,
    KeyCode::PageUp,
    KeyCode::PageDown,
    KeyCode::Home,
    KeyCode::End,
    KeyCode::CapsLock,
    KeyCode::ScrollLock,
    KeyCode::NumLock,
    KeyCode::F1,
    KeyCode::F2,
    KeyCode::F3,
    KeyCode::F4,
    KeyCode::F5,
    KeyCode::F6,
    KeyCode::F7,
    KeyCode::F8,
    KeyCode::F9,
    KeyCode::F10,
    KeyCode::F11,
    KeyCode::F12,
    KeyCode::Kp0,
    KeyCode::Kp1,
    KeyCode::Kp2,
    KeyCode::Kp3,
    KeyCode::Kp4,
    KeyCode::Kp5,
    KeyCode::Kp6,
    KeyCode::Kp7,
    KeyCode::Kp8,
    KeyCode::Kp9,
    KeyCode::KpDecimal,
    KeyCode::KpDivide,
    KeyCode::KpMultiply,
    KeyCode::KpSubtract,
    KeyCode::KpAdd,
    KeyCode::KpEnter,
    KeyCode::LeftShift,
    KeyCode::RightShift,
    KeyCode::LeftControl,
    KeyCode::RightControl,
    KeyCode::LeftAlt,
    KeyCode::RightAlt,
    KeyCode::A,
    KeyCode::B,
    KeyCode::C,
    KeyCode::D,
    KeyCode::E,
    KeyCode::F,
    KeyCode::G,
    KeyCode::H,
    KeyCode::I,
    KeyCode::J,
    KeyCode::K,
    KeyCode::L,
    KeyCode::M,
    KeyCode::N,
    KeyCode::O,
    KeyCode::P,
    KeyCode::Q,
    KeyCode::R,
    KeyCode::S,
    KeyCode::T,
    KeyCode::U,
    KeyCode::V,
    KeyCode::W,
    KeyCode::X,
    KeyCode::Y,
    KeyCode::Z,
    KeyCode::Key0,
    KeyCode::Key1,
    KeyCode::Key2,
    KeyCode::Key3,
    KeyCode::Key4,
    KeyCode::Key5,
    KeyCode::Key6,
    KeyCode::Key7,
    KeyCode::Key8,
    KeyCode::Key9,
];

/// Read the merged macroquad keyboard state. The evdev backend layers each
/// physical keyboard on top of this result in `KeyboardManager::poll`.
pub fn poll_macroquad_snapshot() -> InputSnapshot {
    let mut snap = InputSnapshot::default();
    for &key in ALL_KEYS {
        if let Some(vk) = vk_of(key) {
            snap.keys[vk as usize] |= is_key_down(key);
            snap.pressed[vk as usize] |= is_key_pressed(key);
        }
    }
    snap
}

pub fn first_pressed(snap: &InputSnapshot) -> Option<u8> {
    (0..256u16)
        .find(|&vk| snap.pressed[vk as usize])
        .map(|vk| vk as u8)
}

/// Find the key name in `keys.dat` for a VK code, else a numeric fallback.
pub fn key_name(vk: u8, keys: &[crate::dat::KeyBinding]) -> String {
    keys.iter()
        .find(|binding| binding.code == vk as u32)
        .map(|binding| binding.name.clone())
        .unwrap_or_else(|| match vk {
            188 => "ciarka".to_string(),
            190 => "bodka".to_string(),
            191 => "lomnitko".to_string(),
            186 => "bodkociarka".to_string(),
            187 => "rovnasa".to_string(),
            219 => "zatvorkaleft".to_string(),
            221 => "zatvorkaright".to_string(),
            220 => "lomnitkoopacne".to_string(),
            222 => "apostrof".to_string(),
            189 => "minus".to_string(),
            16 => "shift".to_string(),
            17 => "ctrl".to_string(),
            18 => "alt".to_string(),
            9 => "tab".to_string(),
            20 => "caps".to_string(),
            // The original keys.dat has no backquote entry and uses code 96
            // for Numpad0, so use a distinct OEM code and name.
            192 => "grave".to_string(),
            _ => format!("vk{vk}"),
        })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn oem_punctuation_has_unique_vk_codes() {
        // User reports: backquote bound as NUM0 (96) and period displayed as
        // DEL (46). Both were ASCII codes colliding with real VK codes.
        assert_eq!(vk_of(KeyCode::GraveAccent), Some(192));
        assert_eq!(vk_of(KeyCode::Period), Some(190));
        assert_eq!(vk_of(KeyCode::Comma), Some(188));
        assert_eq!(vk_of(KeyCode::Apostrophe), Some(222));
        assert_ne!(vk_of(KeyCode::GraveAccent), vk_of(KeyCode::Kp0));
        assert_ne!(vk_of(KeyCode::Period), vk_of(KeyCode::Delete));
        assert_ne!(vk_of(KeyCode::Apostrophe), vk_of(KeyCode::Right));
        assert_ne!(vk_of(KeyCode::Comma), vk_of(KeyCode::PrintScreen));
        // `keys.dat` uses ASCII 42 for the keypad multiply name.
        assert_eq!(vk_of(KeyCode::KpMultiply), Some(42));
    }

    #[test]
    fn punctuation_names_do_not_fall_back_to_special_keys() {
        assert_eq!(key_name(190, &[]), "bodka");
        assert_eq!(key_name(192, &[]), "grave");
        assert_eq!(key_name(188, &[]), "ciarka");
        assert_eq!(key_name(186, &[]), "bodkociarka");
        assert_eq!(key_name(16, &[]), "shift");
    }
}
