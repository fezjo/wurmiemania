//! Auto-join: everybody presses their three keys a few times on their own
//! keyboard (or gamepad) and the game deduces who plays with what, even when
//! several people share one keyboard.
//!
//! This module is pure bookkeeping: feed it `(device, code)` press edges and
//! read back one row per player. Per device, the keys that were pressed often
//! enough are split into groups of three that sit close together on a QWERTY
//! keyboard (a horizontal `A S D`, a vertical `Q A Z` or `NUM9 NUM6 NUM3`, a
//! diagonal `NUM1 NUM5 NUM9`, a bent `M , L`, ...). Within a group the middle
//! key is fire; left and right are the two ends. The row order is the player
//! order and can be rearranged, so the players who care about their colour can
//! be moved up and down.

use crate::keyboard::{default_gamepad_controls, DeviceKind};
use crate::sim::MAX_PLAYERS;

/// A key must be pressed at least this often to count. It filters out one
/// stray press.
pub const MIN_PRESSES: u32 = 2;

/// More distinct keys than this on one device are ignored (least pressed
/// first): every player has three.
const MAX_KEYS_PER_DEVICE: usize = MAX_PLAYERS * 3;

/// Up to this many keys the best partition into groups is found exactly;
/// beyond it (more than five people on one keyboard) a greedy search with
/// local improvement is used.
const EXACT_KEYS: usize = 15;

/// Keys left of this column are on the left half of the keyboard.
const KEYBOARD_MIDDLE: f32 = 7.0;

/// A group whose keys are further apart than this is not one finger cluster
/// (`A D SPACE`, `LEFT RIGHT SPACE`): the two closest keys are then left and
/// right and the remaining one is fire.
const COMPACT_SPAN: f32 = 4.5;

/// Keys that never take part: Escape leaves the screen, F1..F12 are shortcuts.
fn ignored(vk: u8) -> bool {
    vk == 27 || (112..=123).contains(&vk)
}

type Pt = (f32, f32);

/// Where a key sits on a QWERTY keyboard with a keypad: `(x, y)` in key
/// widths and rows. Enter, Shift, Ctrl and Alt have two places (left/right,
/// main block/keypad) because both report the same VK; the placement that fits
/// the other keys is used.
fn key_points(vk: u8) -> ([Pt; 2], usize) {
    const DIGITS: &str = "1234567890";
    const TOP: &str = "QWERTYUIOP";
    const HOME: &str = "ASDFGHJKL";
    const BOTTOM: &str = "ZXCVBNM";
    if vk.is_ascii_alphanumeric() {
        let ch = vk as char;
        let found = DIGITS
            .find(ch)
            .map(|i| (1.0 + i as f32, 1.0))
            .or_else(|| TOP.find(ch).map(|i| (1.5 + i as f32, 2.0)))
            .or_else(|| HOME.find(ch).map(|i| (1.75 + i as f32, 3.0)))
            .or_else(|| BOTTOM.find(ch).map(|i| (2.25 + i as f32, 4.0)));
        if let Some(p) = found {
            return ([p, p], 1);
        }
    }
    let one = |x: f32, y: f32| ([(x, y), (x, y)], 1);
    match vk {
        192 => one(0.0, 1.0),
        189 => one(11.0, 1.0),
        187 => one(12.0, 1.0),
        8 => one(13.5, 1.0),
        9 => one(0.5, 2.0),
        219 => one(11.5, 2.0),
        221 => one(12.5, 2.0),
        220 => one(13.5, 2.0),
        20 => one(0.75, 3.0),
        186 => one(10.75, 3.0),
        222 => one(11.75, 3.0),
        188 => one(9.25, 4.0),
        190 => one(10.25, 4.0),
        191 => one(11.25, 4.0),
        // Left and right Shift/Ctrl/Alt share one VK, like the two Enters.
        16 => ([(1.0, 4.0), (13.0, 4.0)], 2),
        17 => ([(0.5, 5.0), (13.9, 5.0)], 2),
        18 => ([(3.5, 5.0), (8.5, 5.0)], 2),
        32 => one(6.0, 5.0),
        // Enter: main block, or keypad Enter.
        13 => ([(13.2, 3.0), (21.5, 4.5)], 2),
        // Arrow keys and the six-key block above them.
        45 => one(15.0, 2.0),
        36 => one(16.0, 2.0),
        33 => one(17.0, 2.0),
        46 => one(15.0, 3.0),
        35 => one(16.0, 3.0),
        34 => one(17.0, 3.0),
        38 => one(16.0, 4.0),
        37 => one(15.0, 5.0),
        40 => one(16.0, 5.0),
        39 => one(17.0, 5.0),
        // Keypad.
        144 => one(18.5, 1.0),
        111 => one(19.5, 1.0),
        42 | 106 => one(20.5, 1.0),
        109 => one(21.5, 1.0),
        103 => one(18.5, 2.0),
        104 => one(19.5, 2.0),
        105 => one(20.5, 2.0),
        107 => one(21.5, 2.5),
        100 => one(18.5, 3.0),
        101 => one(19.5, 3.0),
        102 => one(20.5, 3.0),
        97 => one(18.5, 4.0),
        98 => one(19.5, 4.0),
        99 => one(20.5, 4.0),
        96 => one(19.0, 5.0),
        110 => one(20.5, 5.0),
        // Unknown keys: a far-away strip, so they only group with each other.
        _ => one(100.0 + vk as f32, 50.0),
    }
}

fn dist(a: Pt, b: Pt) -> f32 {
    ((a.0 - b.0).powi(2) + (a.1 - b.1).powi(2)).sqrt()
}

/// Best placement of three keys (Enter may sit in two places): the one with
/// the shortest chain.
fn best_points(keys: [u8; 3]) -> [Pt; 3] {
    let opts = keys.map(key_points);
    let mut best = ([(0.0, 0.0); 3], f32::MAX);
    for i in 0..opts[0].1 {
        for j in 0..opts[1].1 {
            for k in 0..opts[2].1 {
                let p = [opts[0].0[i], opts[1].0[j], opts[2].0[k]];
                let c = chain(p);
                if c < best.1 {
                    best = (p, c);
                }
            }
        }
    }
    best.0
}

/// Sum of the two shortest of the three pairwise distances: the length of the
/// shortest path through the keys. Small for a tight cluster, large for keys
/// scattered over the keyboard.
fn chain(p: [Pt; 3]) -> f32 {
    let mut d = [dist(p[0], p[1]), dist(p[0], p[2]), dist(p[1], p[2])];
    d.sort_by(f32::total_cmp);
    d[0] + d[1]
}

/// Decide which of three distinct keys is left, right and fire.
/// `trans[i][j]` counts how often key `j` was pressed right after key `i`
/// (among this group's keys, in the order they were pressed).
///
/// * Compact group: the key in the middle (smallest summed distance to the
///   other two) is fire, so `A S D`, `Q A Z`, `NUM1 NUM5 NUM9` and `M , L`
///   all have their centre key as fire.
/// * Spread group: the two closest keys are left and right, the third is fire.
/// * Left and right: people press their keys around in a circle, left, fire,
///   right, left, ... so when the presses clearly run one way round
///   (`W E Q W E Q W E` is `Q W E`; the other way round would read
///   `W Q E W Q E`), that decides. Without a clear order, a mostly horizontal
///   pair is left = leftmost. A vertical pair is turned differently on the
///   two halves of the keyboard: on the left half the top key is left
///   (`Q A Z`), on the right half the bottom key is left (`' [ -`).
pub fn assign_roles(keys: [u8; 3], trans: [[u32; 3]; 3]) -> (u8, u8, u8) {
    let p = best_points(keys);
    let d01 = dist(p[0], p[1]);
    let d02 = dist(p[0], p[2]);
    let d12 = dist(p[1], p[2]);
    let widest = d01.max(d02).max(d12);
    // `fire` is the index of the fire key, the other two are the ends.
    let fire = if widest <= COMPACT_SPAN {
        let sums = [d01 + d02, d01 + d12, d02 + d12];
        (0..3).min_by(|&a, &b| sums[a].total_cmp(&sums[b])).unwrap_or(1)
    } else if d01 <= d02 && d01 <= d12 {
        2
    } else if d02 <= d12 {
        1
    } else {
        0
    };
    let ends: Vec<usize> = (0..3).filter(|&i| i != fire).collect();
    let (a, b) = (ends[0], ends[1]);
    // The circle left -> fire -> right -> left, with `a` on the left, and the
    // same circle the other way round.
    let forward = trans[a][fire] + trans[fire][b] + trans[b][a];
    let backward = trans[b][fire] + trans[fire][a] + trans[a][b];
    let a_is_left = if forward >= 3 && forward > 2 * backward {
        true
    } else if backward >= 3 && backward > 2 * forward {
        false
    } else {
        let dx = (p[a].0 - p[b].0).abs();
        let dy = (p[a].1 - p[b].1).abs();
        if dx >= dy {
            p[a].0 <= p[b].0
        } else {
            let right_half = (p[0].0 + p[1].0 + p[2].0) / 3.0 > KEYBOARD_MIDDLE;
            let a_is_top = p[a].1 < p[b].1;
            a_is_top != right_half
        }
    };
    let (left, right) = if a_is_left { (a, b) } else { (b, a) };
    (keys[left], keys[right], keys[fire])
}

/// Split distinct keys (a multiple of three, in any order) into groups of
/// three with the least total chain length.
fn partition(keys: &[u8]) -> Vec<[u8; 3]> {
    let keys: Vec<u8> = keys.to_vec();
    let n = keys.len() / 3 * 3;
    let keys = &keys[..n];
    if n < 3 {
        return Vec::new();
    }
    if n > EXACT_KEYS {
        return partition_greedy(keys);
    }
    let idx = |i: usize, j: usize, k: usize| (i * n + j) * n + k;
    let mut cost = vec![0.0f32; n * n * n];
    for i in 0..n {
        for j in i + 1..n {
            for k in j + 1..n {
                cost[idx(i, j, k)] = chain(best_points([keys[i], keys[j], keys[k]]));
            }
        }
    }
    let full = (1usize << n) - 1;
    let mut best = vec![f32::INFINITY; full + 1];
    let mut choice = vec![(0usize, 0usize); full + 1];
    best[0] = 0.0;
    for mask in 1..=full {
        if mask.count_ones() % 3 != 0 {
            continue;
        }
        let i = mask.trailing_zeros() as usize;
        let rest = mask & !(1 << i);
        for j in i + 1..n {
            if rest & (1 << j) == 0 {
                continue;
            }
            for k in j + 1..n {
                if rest & (1 << k) == 0 {
                    continue;
                }
                let prev = rest & !(1 << j) & !(1 << k);
                let c = best[prev] + cost[idx(i, j, k)];
                if c < best[mask] {
                    best[mask] = c;
                    choice[mask] = (j, k);
                }
            }
        }
    }
    let mut groups = Vec::new();
    let mut mask = full;
    while mask != 0 {
        let i = mask.trailing_zeros() as usize;
        let (j, k) = choice[mask];
        groups.push([keys[i], keys[j], keys[k]]);
        mask &= !(1 << i) & !(1 << j) & !(1 << k);
    }
    groups
}

/// Partition for many keys: take the tightest triples first, then keep
/// swapping single keys between two groups while that shortens the total.
fn partition_greedy(keys: &[u8]) -> Vec<[u8; 3]> {
    let n = keys.len();
    let mut triples: Vec<(f32, [usize; 3])> = Vec::new();
    for i in 0..n {
        for j in i + 1..n {
            for k in j + 1..n {
                triples.push((chain(best_points([keys[i], keys[j], keys[k]])), [i, j, k]));
            }
        }
    }
    triples.sort_by(|a, b| a.0.total_cmp(&b.0));
    let mut used = vec![false; n];
    let mut groups: Vec<[usize; 3]> = Vec::new();
    for (_, t) in &triples {
        if t.iter().all(|&i| !used[i]) {
            t.iter().for_each(|&i| used[i] = true);
            groups.push(*t);
        }
    }
    let cost = |g: &[usize; 3]| chain(best_points([keys[g[0]], keys[g[1]], keys[g[2]]]));
    loop {
        let mut improved = false;
        for x in 0..groups.len() {
            for y in x + 1..groups.len() {
                for i in 0..3 {
                    for j in 0..3 {
                        let before = cost(&groups[x]) + cost(&groups[y]);
                        let (mut gx, mut gy) = (groups[x], groups[y]);
                        std::mem::swap(&mut gx[i], &mut gy[j]);
                        if cost(&gx) + cost(&gy) + 1e-4 < before {
                            groups[x] = gx;
                            groups[y] = gy;
                            improved = true;
                        }
                    }
                }
            }
        }
        if !improved {
            break;
        }
    }
    groups
        .into_iter()
        .map(|g| [keys[g[0]], keys[g[1]], keys[g[2]]])
        .collect()
}

/// What one device has been seen doing.
#[derive(Debug, Clone)]
pub struct Trace {
    pub id: u32,
    pub name: String,
    pub kind: DeviceKind,
    /// `(code, presses)` in first-press order.
    counts: Vec<(u8, u32)>,
    /// The most recent presses, oldest first.
    seq: Vec<u8>,
    /// Groups found for a set of solid keys (sorted), reused until it changes.
    cache: Option<(Vec<u8>, Vec<[u8; 3]>)>,
}

/// How many presses a device remembers for the press-order evidence.
const SEQ_LEN: usize = 1200;

impl Trace {
    fn new(id: u32, name: &str, kind: DeviceKind) -> Self {
        Self {
            id,
            name: name.to_string(),
            kind,
            counts: Vec::new(),
            seq: Vec::new(),
            cache: None,
        }
    }

    /// Forget everything about these keys (all of them for a gamepad), so the
    /// player can be added again by pressing them afresh.
    fn forget(&mut self, keys: [u8; 3]) {
        if self.kind == DeviceKind::Gamepad {
            self.counts.clear();
            self.seq.clear();
        } else {
            self.counts.retain(|(c, _)| !keys.contains(c));
            self.seq.retain(|c| !keys.contains(c));
        }
        self.cache = None;
    }

    fn record(&mut self, code: u8) {
        if self.seq.len() >= SEQ_LEN {
            self.seq.drain(..SEQ_LEN / 2);
        }
        self.seq.push(code);
        match self.counts.iter_mut().find(|(c, _)| *c == code) {
            Some((_, n)) => *n += 1,
            None => self.counts.push((code, 1)),
        }
    }

    /// Distinct keys that are pressed often enough, most relevant first.
    ///
    /// Relevance is a recency-weighted press count: a press loses half its
    /// weight every few rounds of pressing, so somebody who changes their
    /// mind (`1 2 3`, then `2 3 4`) replaces the old key instead of being
    /// outvoted by it.
    fn solid_keys(&self) -> Vec<u8> {
        let eligible: Vec<(u8, u32)> = self
            .counts
            .iter()
            .copied()
            .filter(|&(_, n)| n >= MIN_PRESSES)
            .collect();
        let half_life = (2.0 * eligible.len() as f32).max(6.0);
        let decay = 0.5f32.powf(1.0 / half_life);
        let mut weights = vec![0.0f32; 256];
        let mut w = 1.0f32;
        for &code in self.seq.iter().rev() {
            weights[code as usize] += w;
            w *= decay;
        }
        let mut keys: Vec<(u8, u32)> = eligible;
        keys.sort_by(|a, b| {
            weights[b.0 as usize]
                .total_cmp(&weights[a.0 as usize])
                .then(b.1.cmp(&a.1))
        });
        keys.truncate(MAX_KEYS_PER_DEVICE);
        keys.into_iter().map(|(c, _)| c).collect()
    }

    /// Press-after-press counts among the three keys of a group.
    fn transitions(&self, keys: [u8; 3]) -> [[u32; 3]; 3] {
        let mut t = [[0u32; 3]; 3];
        let mut previous: Option<usize> = None;
        for &code in &self.seq {
            let Some(at) = keys.iter().position(|&k| k == code) else {
                continue;
            };
            if let Some(prev) = previous {
                if prev != at {
                    t[prev][at] += 1;
                }
            }
            previous = Some(at);
        }
        t
    }

    /// Players on this device: `(sorted keys, (left, right, fire))`.
    fn players(&mut self) -> Vec<([u8; 3], (u8, u8, u8))> {
        match self.kind {
            DeviceKind::Gamepad => {
                let presses: u32 = self.counts.iter().map(|&(_, n)| n).sum();
                if presses >= MIN_PRESSES {
                    vec![([0; 3], default_gamepad_controls())]
                } else {
                    Vec::new()
                }
            }
            DeviceKind::Keyboard => {
                // The least relevant keys beyond a multiple of three are strays.
                let mut kept = self.solid_keys();
                kept.truncate(kept.len() / 3 * 3);
                let mut set = kept.clone();
                set.sort_unstable();
                let groups = match &self.cache {
                    Some((cached, groups)) if *cached == set => groups.clone(),
                    _ => {
                        let groups = partition(&kept);
                        self.cache = Some((set, groups.clone()));
                        groups
                    }
                };
                groups
                    .into_iter()
                    .map(|mut group| {
                        group.sort_unstable();
                        (group, assign_roles(group, self.transitions(group)))
                    })
                    .collect()
            }
        }
    }

    /// Keys known so far, for the "keep pressing" text.
    pub fn progress(&self) -> usize {
        match self.kind {
            DeviceKind::Gamepad => 0,
            DeviceKind::Keyboard => self.solid_keys().len().min(3),
        }
    }
}

/// One player the screen will create.
#[derive(Debug, Clone)]
pub struct JoinRow {
    pub device: u32,
    pub name: String,
    pub kind: DeviceKind,
    /// Sorted keys: the identity of the row while it is being rearranged.
    keys: [u8; 3],
    inferred: (u8, u8, u8),
    /// The user swapped left and right.
    pub flipped: bool,
}

impl JoinRow {
    /// `(left, right, fire)`.
    pub fn controls(&self) -> (u8, u8, u8) {
        let (left, right, fire) = self.inferred;
        if self.flipped {
            (right, left, fire)
        } else {
            (left, right, fire)
        }
    }
}

/// The whole join screen state.
#[derive(Debug, Default)]
pub struct JoinSession {
    traces: Vec<Trace>,
    rows: Vec<JoinRow>,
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
        } else if self.traces.len() < MAX_PLAYERS {
            let mut trace = Trace::new(id, name, kind);
            trace.record(code);
            self.traces.push(trace);
        } else {
            return;
        }
        self.refresh();
    }

    /// Recompute the rows from the evidence. Rows that still exist keep their
    /// place and their flip; new ones go to the end.
    fn refresh(&mut self) {
        let mut fresh: Vec<JoinRow> = Vec::new();
        for trace in &mut self.traces {
            for (keys, inferred) in trace.players() {
                fresh.push(JoinRow {
                    device: trace.id,
                    name: trace.name.clone(),
                    kind: trace.kind,
                    keys,
                    inferred,
                    flipped: false,
                });
            }
        }
        let mut rows = Vec::new();
        for old in &self.rows {
            if let Some(at) = fresh.iter().position(|r| r.device == old.device && r.keys == old.keys) {
                let mut row = fresh.remove(at);
                row.flipped = old.flipped;
                rows.push(row);
            }
        }
        rows.extend(fresh);
        rows.truncate(MAX_PLAYERS);
        self.rows = rows;
    }

    /// Rows in player order.
    pub fn rows(&self) -> &[JoinRow] {
        &self.rows
    }

    /// Devices that were used but do not have a full group of keys yet.
    pub fn pending(&self) -> Vec<&Trace> {
        self.traces
            .iter()
            .filter(|t| !t.counts.is_empty())
            .filter(|t| !self.rows.iter().any(|r| r.device == t.id))
            .collect()
    }

    pub fn move_up(&mut self, row: usize) {
        if row > 0 && row < self.rows.len() {
            self.rows.swap(row - 1, row);
        }
    }

    pub fn move_down(&mut self, row: usize) {
        if row + 1 < self.rows.len() {
            self.rows.swap(row, row + 1);
        }
    }

    /// Swap left and right of a row (a vertical or diagonal group can be
    /// meant either way).
    pub fn flip(&mut self, row: usize) {
        if let Some(row) = self.rows.get_mut(row) {
            row.flipped = !row.flipped;
        }
    }

    /// Drop a row, e.g. a stray device that is not a player. Its keys are
    /// forgotten, so pressing them again adds the player back.
    pub fn remove(&mut self, row: usize) {
        if row < self.rows.len() {
            let gone = self.rows.remove(row);
            if let Some(trace) = self.traces.iter_mut().find(|t| t.id == gone.device) {
                trace.forget(gone.keys);
            }
            self.refresh();
        }
    }

    /// Rows that will become players.
    pub fn ready_count(&self) -> usize {
        self.rows.len()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    const KB: DeviceKind = DeviceKind::Keyboard;

    /// Press the keys in order, `times` rounds.
    fn press(session: &mut JoinSession, id: u32, keys: &[u8], times: usize) {
        for _ in 0..times {
            for &k in keys {
                session.record(id, "kbd", KB, k);
            }
        }
    }

    /// Roles from the geometry alone, without any press order.
    fn roles(keys: [u8; 3]) -> (u8, u8, u8) {
        assign_roles(keys, [[0; 3]; 3])
    }

    #[test]
    fn horizontal_cluster_is_left_right_fire_by_position() {
        assert_eq!(roles([68, 65, 83]), (65, 68, 83));
    }

    #[test]
    fn arrows_with_space_keep_left_right_on_the_arrows() {
        assert_eq!(roles([32, 37, 39]), (37, 39, 32));
        assert_eq!(roles([39, 40, 37]), (37, 39, 40)); // right, down, left
    }

    #[test]
    fn vertical_groups_turn_differently_on_the_two_halves() {
        // Left half: Q A Z, top is left.
        assert_eq!(roles([81, 65, 90]), (81, 90, 65));
        // Right half: ' [ - , bottom is left, so not the other way round.
        assert_eq!(roles([222, 219, 189]), (222, 189, 219));
        // Keypad column 9 6 3 is on the right half too.
        assert_eq!(roles([105, 102, 99]), (99, 105, 102));
    }

    #[test]
    fn diagonal_and_bent_groups() {
        // NUM1 NUM5 NUM9: left to right, NUM5 fire.
        assert_eq!(roles([97, 101, 105]), (97, 105, 101));
        // M , L: comma is the middle of the bend; M is the left end.
        assert_eq!(roles([77, 188, 76]), (77, 76, 188));
    }

    #[test]
    fn press_order_decides_left_and_right() {
        // W E Q W E Q W E: the circle Q -> W -> E, so Q W E.
        let mut s = JoinSession::new();
        press(&mut s, 1, &[87, 69, 81, 87, 69, 81, 87, 69], 1);
        assert_eq!(s.rows()[0].controls(), (81, 69, 87));
        // Pressed the other way round (E W Q E W Q): E left, Q right.
        let mut s = JoinSession::new();
        press(&mut s, 1, &[69, 87, 81, 69, 87, 81, 69, 87], 1);
        assert_eq!(s.rows()[0].controls(), (69, 81, 87));
        // A vertical group follows the order too: Z A Q on the left half.
        let mut s = JoinSession::new();
        press(&mut s, 1, &[90, 65, 81], 3);
        assert_eq!(s.rows()[0].controls(), (90, 81, 65));
        // Ping-pong L F R F L F R has no clear circle: geometry (Q left).
        let mut s = JoinSession::new();
        press(&mut s, 1, &[81, 87, 69, 87, 81, 87, 69, 87], 1);
        assert_eq!(s.rows()[0].controls(), (81, 69, 87));
    }

    #[test]
    fn keypad_bottom_row_with_enter_uses_the_keypad_enter() {
        // NUM0 NUM. ENTER (VK 13 is shared with the main Enter key).
        assert_eq!(roles([96, 110, 13]), (96, 13, 110));
    }

    #[test]
    fn right_shift_groups_with_the_arrows_and_leaves_other_groups_alone() {
        let mut s = JoinSession::new();
        // Down, Up, Right Shift next to a normal A S D player.
        press(&mut s, 1, &[40, 38, 16], 3);
        press(&mut s, 1, &[65, 83, 68], 3);
        assert_eq!(s.rows().len(), 2);
        let mut rows: Vec<_> = s.rows().iter().map(JoinRow::controls).collect();
        rows.sort();
        // Down, Up, Shift in that circle: left Down, fire Up, right Shift.
        assert_eq!(rows, vec![(40, 16, 38), (65, 68, 83)]);
    }

    #[test]
    fn two_people_on_one_keyboard_become_two_rows() {
        let mut s = JoinSession::new();
        // WASD-ish left hand (Z X C) and right hand (arrows).
        press(&mut s, 1, &[90, 88, 67], 3);
        press(&mut s, 1, &[37, 40, 39], 3);
        assert_eq!(s.rows().len(), 2);
        let mut controls: Vec<_> = s.rows().iter().map(JoinRow::controls).collect();
        controls.sort();
        assert_eq!(controls, vec![(37, 39, 40), (90, 67, 88)]);
    }

    #[test]
    fn three_people_with_vertical_and_horizontal_clusters() {
        let mut s = JoinSession::new();
        press(&mut s, 1, &[81, 65, 90], 3); // Q A Z, vertical
        press(&mut s, 1, &[74, 75, 76], 3); // J K L
        press(&mut s, 1, &[103, 104, 105], 3); // NUM7 8 9
        assert_eq!(s.rows().len(), 3);
        let mut keys: Vec<_> = s.rows().iter().map(|r| r.controls().2).collect();
        keys.sort();
        assert_eq!(keys, vec![65, 75, 104]);
    }

    #[test]
    fn many_people_on_one_keyboard() {
        let mut s = JoinSession::new();
        // Nine separate clusters (27 keys): beyond the exact search.
        let groups: [[u8; 3]; 9] = [
            [81, 87, 69],    // Q W E
            [90, 88, 67],    // Z X C
            [85, 73, 79],    // U I O
            [77, 188, 190],  // M , .
            [49, 50, 51],    // 1 2 3
            [56, 57, 48],    // 8 9 0
            [100, 101, 102], // NUM4 5 6
            [96, 110, 13],   // NUM0 NUM. NUMENTER
            [37, 40, 39],    // arrows
        ];
        for round in 0..3 {
            for g in groups {
                for k in g {
                    s.record(1, "kbd", KB, k);
                }
            }
            let _ = round;
        }
        assert_eq!(s.rows().len(), 9);
        let mut fires: Vec<u8> = s.rows().iter().map(|r| r.controls().2).collect();
        fires.sort_unstable();
        let mut expect: Vec<u8> = groups.iter().map(|g| g[1]).collect();
        expect.sort_unstable();
        assert_eq!(fires, expect);
    }

    #[test]
    fn stray_key_does_not_displace_a_group() {
        let mut s = JoinSession::new();
        press(&mut s, 1, &[74, 75, 76], 4);
        press(&mut s, 1, &[81], 2); // a fourth key twice: dropped as stray
        assert_eq!(s.rows().len(), 1);
        assert_eq!(s.rows()[0].controls(), (74, 76, 75));
        s.record(1, "kbd", KB, 69); // once: not counted at all
        assert_eq!(s.rows().len(), 1);
    }

    #[test]
    fn changing_your_mind_replaces_the_old_key() {
        // 1 2 3, then 2 3 4: the new key wins over the abandoned one.
        for rounds in [2, 3] {
            let mut s = JoinSession::new();
            press(&mut s, 1, &[49, 50, 51], 6);
            press(&mut s, 1, &[50, 51, 52], rounds);
            assert_eq!(s.rows().len(), 1, "after {rounds} rounds");
            let (l, r, f) = s.rows()[0].controls();
            let mut keys = [l, r, f];
            keys.sort_unstable();
            assert_eq!(keys, [50, 51, 52], "after {rounds} rounds");
        }
    }

    #[test]
    fn needs_three_keys_pressed_repeatedly() {
        let mut s = JoinSession::new();
        press(&mut s, 1, &[65, 83], 3);
        assert!(s.rows().is_empty());
        assert_eq!(s.pending().len(), 1);
        s.record(1, "kbd", KB, 68);
        assert!(s.rows().is_empty(), "a single press is noise");
        s.record(1, "kbd", KB, 68);
        assert_eq!(s.rows()[0].controls(), (65, 68, 83));
        assert!(s.pending().is_empty());
    }

    #[test]
    fn escape_and_function_keys_are_ignored() {
        let mut s = JoinSession::new();
        press(&mut s, 1, &[27, 114], 5);
        assert!(s.rows().is_empty() && s.pending().is_empty());
    }

    #[test]
    fn rows_can_be_reordered_flipped_and_removed() {
        let mut s = JoinSession::new();
        press(&mut s, 1, &[65, 83, 68], 2);
        press(&mut s, 2, &[37, 40, 39], 2);
        assert_eq!(s.rows()[0].device, 1);
        s.move_down(0);
        assert_eq!(s.rows()[0].device, 2);
        s.move_up(0); // already on top
        assert_eq!(s.rows()[0].device, 2);
        s.flip(0);
        assert_eq!(s.rows()[0].controls(), (39, 37, 40));
        // More presses keep the order and the flip.
        press(&mut s, 1, &[65, 83, 68], 1);
        assert_eq!(s.rows()[0].device, 2);
        assert!(s.rows()[0].flipped);
        s.remove(0);
        assert_eq!(s.rows().len(), 1);
        press(&mut s, 2, &[37, 40, 39], 1);
        assert_eq!(s.rows().len(), 1, "one press each is not enough yet");
        press(&mut s, 2, &[37, 40, 39], 1);
        assert_eq!(s.rows().len(), 2, "pressing the keys again adds them back");
    }

    #[test]
    fn gamepad_gets_default_controls_after_a_couple_of_presses() {
        let mut s = JoinSession::new();
        s.record(9, "pad", DeviceKind::Gamepad, 0x90);
        assert!(s.rows().is_empty());
        s.record(9, "pad", DeviceKind::Gamepad, 0x90);
        assert_eq!(s.rows()[0].controls(), default_gamepad_controls());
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
