//! Auto-join: everybody presses their three keys a few times on their own
//! keyboard (or gamepad) and the game deduces who plays with what.
//!
//! This module is pure bookkeeping: feed it `(device, code)` press edges and
//! read back one row per device with the inferred left/right/fire controls.
//! The row order is the player order and can be rearranged, so the players who
//! care about their colour can be moved up and down.

use crate::keyboard::{default_gamepad_controls, DeviceKind};
use crate::sim::MAX_PLAYERS;

/// A key must be pressed at least this often to count as one of the three.
/// It filters out one stray press.
pub const MIN_PRESSES: u32 = 2;

/// Keys that never take part: Escape leaves the screen, F1..F12 are shortcuts.
fn ignored(vk: u8) -> bool {
    vk == 27 || (112..=123).contains(&vk)
}

/// Approximate horizontal position of a key on a QWERTY keyboard, in key
/// widths. Only used to tell left from right when the three keys are not the
/// arrow keys.
fn key_x(vk: u8) -> Option<f32> {
    const DIGITS: &str = "1234567890";
    const TOP: &str = "QWERTYUIOP";
    const HOME: &str = "ASDFGHJKL";
    const BOTTOM: &str = "ZXCVBNM";
    let ch = if vk.is_ascii_alphanumeric() { Some(vk as char) } else { None };
    if let Some(ch) = ch {
        if let Some(i) = DIGITS.find(ch) {
            return Some(1.0 + i as f32);
        }
        if let Some(i) = TOP.find(ch) {
            return Some(1.5 + i as f32);
        }
        if let Some(i) = HOME.find(ch) {
            return Some(1.75 + i as f32);
        }
        if let Some(i) = BOTTOM.find(ch) {
            return Some(2.25 + i as f32);
        }
    }
    Some(match vk {
        186 => 10.75,
        222 => 11.75,
        188 => 9.25,
        190 => 10.25,
        191 => 11.25,
        219 => 11.5,
        221 => 12.5,
        220 => 13.5,
        189 => 11.0,
        187 => 12.0,
        192 => 0.0,
        32 => 6.0,
        9 => 0.5,
        20 => 0.75,
        13 => 13.6,
        16 => 1.0,
        17 => 0.5,
        18 => 3.5,
        // Arrow cluster and keypad sit to the right of the main block.
        37 => 14.5,
        38 | 40 => 15.5,
        39 => 16.5,
        96 | 97 | 100 | 103 => 18.0,
        98 | 101 | 104 => 19.0,
        99 | 102 | 105 => 20.0,
        _ => return None,
    })
}

/// Decide which of three distinct keys is left, right and fire. `keys` is in
/// first-press order.
///
/// * Both arrow keys, or both keypad 4 and 6, are left and right.
/// * Otherwise the keys are ordered by position on the keyboard: leftmost is
///   left, rightmost is right and the one between is fire (`A S D`, `J K L`).
/// * Unknown keys fall back to the order they were first pressed in, which
///   matches the quick bind order: left, fire, right.
pub fn assign_roles(keys: [u8; 3]) -> (u8, u8, u8) {
    for (l, r) in [(37, 39), (100, 102)] {
        if keys.contains(&l) && keys.contains(&r) {
            let fire = keys.iter().copied().find(|&k| k != l && k != r).unwrap_or(l);
            return (l, r, fire);
        }
    }
    let xs = keys.map(key_x);
    if let [Some(a), Some(b), Some(c)] = xs {
        let mut order = [(a, keys[0]), (b, keys[1]), (c, keys[2])];
        order.sort_by(|p, q| p.0.total_cmp(&q.0));
        return (order[0].1, order[2].1, order[1].1);
    }
    (keys[0], keys[2], keys[1])
}

/// What one device has been seen doing.
#[derive(Debug, Clone)]
pub struct Trace {
    pub id: u32,
    pub name: String,
    pub kind: DeviceKind,
    /// `(code, presses)` in first-press order.
    counts: Vec<(u8, u32)>,
}

impl Trace {
    fn record(&mut self, code: u8) {
        match self.counts.iter_mut().find(|(c, _)| *c == code) {
            Some((_, n)) => *n += 1,
            None => self.counts.push((code, 1)),
        }
    }

    /// Distinct keys that are pressed often enough, most pressed first.
    fn solid_keys(&self) -> Vec<u8> {
        let mut keys: Vec<(u8, u32)> = self
            .counts
            .iter()
            .copied()
            .filter(|&(_, n)| n >= MIN_PRESSES)
            .collect();
        keys.sort_by_key(|&(_, n)| std::cmp::Reverse(n)); // stable
        keys.into_iter().map(|(c, _)| c).collect()
    }

    /// `(left, right, fire)` once the evidence is enough.
    pub fn controls(&self) -> Option<(u8, u8, u8)> {
        match self.kind {
            DeviceKind::Gamepad => {
                let presses: u32 = self.counts.iter().map(|&(_, n)| n).sum();
                (presses >= MIN_PRESSES).then(default_gamepad_controls)
            }
            DeviceKind::Keyboard => {
                let solid = self.solid_keys();
                if solid.len() < 3 {
                    return None;
                }
                // Back to first-press order among the three picked keys.
                let mut picked: Vec<u8> = solid[..3].to_vec();
                picked.sort_by_key(|k| self.counts.iter().position(|(c, _)| c == k));
                Some(assign_roles([picked[0], picked[1], picked[2]]))
            }
        }
    }

    /// How many of the three keys are known so far, for the progress text.
    pub fn progress(&self) -> usize {
        match self.kind {
            DeviceKind::Gamepad => usize::from(self.controls().is_some()) * 3,
            DeviceKind::Keyboard => self.solid_keys().len().min(3),
        }
    }
}

/// The whole join screen state. `order` is the player order.
#[derive(Debug, Default)]
pub struct JoinSession {
    traces: Vec<Trace>,
}

impl JoinSession {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn record(&mut self, id: u32, name: &str, kind: DeviceKind, code: u8) {
        if kind == DeviceKind::Keyboard && ignored(code) {
            return;
        }
        if let Some(trace) = self.traces.iter_mut().find(|t| t.id == id) {
            trace.record(code);
            return;
        }
        if self.traces.len() >= MAX_PLAYERS {
            return;
        }
        let mut trace = Trace { id, name: name.to_string(), kind, counts: Vec::new() };
        trace.record(code);
        self.traces.push(trace);
    }

    /// Rows in player order.
    pub fn rows(&self) -> &[Trace] {
        &self.traces
    }

    pub fn move_up(&mut self, row: usize) {
        if row > 0 && row < self.traces.len() {
            self.traces.swap(row - 1, row);
        }
    }

    pub fn move_down(&mut self, row: usize) {
        if row + 1 < self.traces.len() {
            self.traces.swap(row, row + 1);
        }
    }

    /// Drop a row, e.g. a stray device that is not a player.
    pub fn remove(&mut self, row: usize) {
        if row < self.traces.len() {
            self.traces.remove(row);
        }
    }

    /// Rows that are ready to become players.
    pub fn ready_count(&self) -> usize {
        self.traces.iter().filter(|t| t.controls().is_some()).count()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn press(session: &mut JoinSession, id: u32, keys: &[u8], times: usize) {
        for _ in 0..times {
            for &k in keys {
                session.record(id, "kbd", DeviceKind::Keyboard, k);
            }
        }
    }

    #[test]
    fn wasd_cluster_is_left_right_fire_by_position() {
        // Pressed in the order D, A, S: still A left, D right, S fire.
        assert_eq!(assign_roles([68, 65, 83]), (65, 68, 83));
    }

    #[test]
    fn arrows_beat_position() {
        // Space is left of the arrows on the keyboard but is the fire key.
        assert_eq!(assign_roles([32, 37, 39]), (37, 39, 32));
        assert_eq!(assign_roles([39, 40, 37]), (37, 39, 40));
    }

    #[test]
    fn unknown_keys_use_the_quick_bind_order() {
        assert_eq!(assign_roles([200, 201, 202]), (200, 202, 201));
    }

    #[test]
    fn needs_three_keys_pressed_repeatedly() {
        let mut s = JoinSession::new();
        press(&mut s, 1, &[65, 83], 3);
        assert!(s.rows()[0].controls().is_none(), "two keys are not enough");
        s.record(1, "kbd", DeviceKind::Keyboard, 68);
        assert!(s.rows()[0].controls().is_none(), "a single press is noise");
        s.record(1, "kbd", DeviceKind::Keyboard, 68);
        assert_eq!(s.rows()[0].controls(), Some((65, 68, 83)));
    }

    #[test]
    fn stray_key_does_not_displace_the_real_three() {
        let mut s = JoinSession::new();
        press(&mut s, 1, &[74, 75, 76], 4);
        s.record(1, "kbd", DeviceKind::Keyboard, 81); // once: ignored
        assert_eq!(s.rows()[0].controls(), Some((74, 76, 75)));
        // Mashing a fourth key twice must not beat three keys pressed 4x.
        press(&mut s, 1, &[81], 2);
        assert_eq!(s.rows()[0].controls(), Some((74, 76, 75)));
    }

    #[test]
    fn escape_and_function_keys_are_ignored() {
        let mut s = JoinSession::new();
        press(&mut s, 1, &[27, 114], 5);
        assert!(s.rows().is_empty());
    }

    #[test]
    fn devices_are_separate_rows_that_can_be_reordered() {
        let mut s = JoinSession::new();
        press(&mut s, 1, &[65, 83, 68], 2);
        press(&mut s, 2, &[37, 40, 39], 2);
        assert_eq!(s.ready_count(), 2);
        assert_eq!(s.rows()[0].id, 1);
        s.move_down(0);
        assert_eq!(s.rows()[0].id, 2);
        s.move_up(0); // already on top: no-op
        assert_eq!(s.rows()[0].id, 2);
        s.remove(0);
        assert_eq!(s.rows().len(), 1);
    }

    #[test]
    fn gamepad_gets_default_controls_after_a_couple_of_presses() {
        let mut s = JoinSession::new();
        s.record(9, "pad", DeviceKind::Gamepad, 0x90);
        assert!(s.rows()[0].controls().is_none());
        s.record(9, "pad", DeviceKind::Gamepad, 0x90);
        assert_eq!(s.rows()[0].controls(), Some(default_gamepad_controls()));
    }
}

/// Short on-screen name of a keyboard VK code, or a gamepad control.
pub fn control_name(kind: DeviceKind, code: u8) -> String {
    if kind == DeviceKind::Gamepad {
        return crate::keyboard::gamepad_control_name(code);
    }
    match code {
        48..=57 | 65..=90 => (code as char).to_string(),
        32 => "Space".into(),
        13 => "Enter".into(),
        37 => "Left".into(),
        38 => "Up".into(),
        39 => "Right".into(),
        40 => "Down".into(),
        96..=105 => format!("Num{}", code - 96),
        188 => ",".into(),
        190 => ".".into(),
        191 => "/".into(),
        186 => ";".into(),
        222 => "'".into(),
        219 => "[".into(),
        221 => "]".into(),
        220 => "\\".into(),
        189 => "-".into(),
        187 => "=".into(),
        192 => "`".into(),
        _ => format!("key{code}"),
    }
}
