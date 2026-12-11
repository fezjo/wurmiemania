//! Bonus pickups (`processBonus`) and their effects (`spracuj_bonus`); see
//! `analysis/behaviour/08_bonuses.md`.
//!
//! [`BonusSystem::update`] runs the per-slot state machine and applies the
//! effects that only touch worms (mana, speed, anti flags). Effects that create
//! entities (fireballs, bombs, diggers, xonix walls) are returned as
//! [`BonusEvent`]s for `Game` to turn into entities, which keeps the call free
//! of a second `&mut Game` borrow.
//!
//! [`BonusPhase`] keeps the original state numbers 0..=10. The slots are not
//! owned by players: one slot per active player, any worm can collect any box.
//!
//! The original increments the anti-rocket/anti-virus counters when a special
//! type is rolled *and again* when it is picked up, and only decrements them on
//! a natural despawn, so a picked-up anti-bonus permanently uses up one of the
//! `players / 2` special slots.

use crate::sim::entities::DIGGER_SPAWN_X;
use crate::sim::grid::GRID_H;
use crate::sim::rng::DelphiRng;
use crate::sim::settings::Settings;
use crate::sim::worm::Worm;

/// Number of bonus slots / maximum players.
pub const MAX_BONUS_SLOTS: usize = crate::sim::MAX_PLAYERS;

/// Numerators of the `x / speed` timer terms (`0x8a2308`, `0x8a234c`,
/// `0x8a2348`, `0x8a2350`): state-0 range, state-4 base, state-4 range, blink.
const SPAWN_RANGE: f64 = 1500.0;
const VISIBLE_BASE: f64 = 750.0;
const VISIBLE_RANGE: f64 = 2500.0;
const BLINK_BASE: f64 = 20.0;
/// Duration of a speed-up/slow-down bonus, in seconds (`0x89d578`).
pub const SPEED_BONUS_DURATION: f64 = 5.0;
/// `0x8a166c`: icon animation steps per second.
const ICON_FPS: f64 = 4.0;
/// Centiseconds of the beam-phase timer at which the icon appears / the beam ends.
const ICON_VISIBLE_AT: i32 = 72;
const BEAM_END_AT: i32 = 144;
/// `fireball.mp3` re-arm delay (`0x8a0cf0`).
const FIREBALL_SOUND_GAP: f64 = 0.3;

/// Sound played when a bonus slot spawns.
pub const SPAWN_SOUND: &str = "bonus.mp3";

/// The eleven bonus types, in the original `Random(11)` order.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
#[repr(u8)]
pub enum BonusType {
    Cherry = 0,
    Fireball = 1,
    Bomb = 2,
    Heart = 3,
    Poison = 4,
    SpeedUp = 5,
    SlowDown = 6,
    Digger = 7,
    Xonix = 8,
    AntiRocket = 9,
    AntiVirus = 10,
}

impl BonusType {
    pub const ALL: [BonusType; 11] = [
        BonusType::Cherry,
        BonusType::Fireball,
        BonusType::Bomb,
        BonusType::Heart,
        BonusType::Poison,
        BonusType::SpeedUp,
        BonusType::SlowDown,
        BonusType::Digger,
        BonusType::Xonix,
        BonusType::AntiRocket,
        BonusType::AntiVirus,
    ];

    pub const fn code(self) -> u8 {
        self as u8
    }

    pub const fn from_code(code: u8) -> Option<Self> {
        match code {
            0 => Some(Self::Cherry),
            1 => Some(Self::Fireball),
            2 => Some(Self::Bomb),
            3 => Some(Self::Heart),
            4 => Some(Self::Poison),
            5 => Some(Self::SpeedUp),
            6 => Some(Self::SlowDown),
            7 => Some(Self::Digger),
            8 => Some(Self::Xonix),
            9 => Some(Self::AntiRocket),
            10 => Some(Self::AntiVirus),
            _ => None,
        }
    }

    pub const fn label(self) -> &'static str {
        match self {
            Self::Cherry => "cherry",
            Self::Fireball => "fireball",
            Self::Bomb => "bomb",
            Self::Heart => "heart",
            Self::Poison => "poison",
            Self::SpeedUp => "speed_up",
            Self::SlowDown => "slow_down",
            Self::Digger => "digger",
            Self::Xonix => "xonix",
            Self::AntiRocket => "anti_rocket",
            Self::AntiVirus => "anti_virus",
        }
    }

    /// The four-frame icon cycle used by `updateBonusTexture`.
    pub const fn icon_frames(self) -> [&'static str; 4] {
        match self {
            Self::Cherry => ["cherry1", "cherry2", "cherry1", "cherry2"],
            Self::Fireball => ["fire1", "fire2", "fire1", "fire3"],
            Self::Bomb => ["bomb1", "bomb2", "bomb1", "bomb3"],
            Self::Heart => ["heart1", "heart2", "heart1", "heart2"],
            Self::Poison => ["poison1", "poison2", "poison1", "poison2"],
            Self::SpeedUp => ["b_up_1", "b_up_2", "b_up_1", "b_up_2"],
            Self::SlowDown => ["b_down_1", "b_down_2", "b_down_1", "b_down_2"],
            Self::Digger => ["b_digger_1", "b_digger_2", "b_digger_3", "b_digger_2"],
            Self::Xonix => ["b_xonix_1", "b_xonix_2", "b_xonix_3", "b_xonix_4"],
            Self::AntiRocket => [
                "b_no_rocket_1",
                "b_no_rocket_2",
                "b_no_rocket_3",
                "b_no_rocket_2",
            ],
            Self::AntiVirus => [
                "b_no_virus_1",
                "b_no_virus_2",
                "b_no_virus_3",
                "b_no_virus_2",
            ],
        }
    }

    /// Material for one icon animation frame (`r` is `0..=3`).
    pub const fn icon_material(self, frame: u8) -> &'static str {
        self.icon_frames()[(frame & 3) as usize]
    }

    /// Sound played when the bonus is collected (`spracuj_bonus`).
    pub const fn pickup_sound(self) -> &'static str {
        match self {
            Self::Cherry => "ceresna.mp3",
            Self::Fireball => "fireball.mp3",
            Self::Bomb => "bombeaten.mp3",
            Self::Heart => "srdce.mp3",
            Self::Poison => "poison.mp3",
            Self::SpeedUp => "faster.mp3",
            Self::SlowDown => "slower.mp3",
            Self::Digger => "digger.mp3",
            Self::Xonix => "xonix.mp3",
            Self::AntiRocket => "rocket.mp3",
            Self::AntiVirus => "viruses.mp3",
        }
    }
}

/// Original numeric bonus-slot state (`0x908e48`).
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
#[repr(u8)]
pub enum BonusPhase {
    /// State 0: idle. The next update arms the spawn cooldown.
    Waiting = 0,
    /// State 1: cooldown counting down. Spawn when `timer < 0`.
    Cooldown = 1,
    /// State 2: beam visible, icon hidden, **not collectible**.
    Beam = 2,
    /// State 3: beam + icon visible, collectible.
    BeamWithIcon = 3,
    /// State 4: long visible phase, collectible.
    Visible = 4,
    /// State 5: blinking, icon hidden, collectible.
    Blinking0 = 5,
    /// State 6: blinking, icon visible, collectible.
    Blinking1 = 6,
    /// State 7: blinking, icon hidden, collectible.
    Blinking2 = 7,
    /// State 8: blinking, icon visible, collectible.
    Blinking3 = 8,
    /// State 9: blinking, icon hidden, collectible.
    Blinking4 = 9,
    /// State 10: final icon, visible but **not collectible**.
    Final = 10,
}

impl BonusPhase {
    pub const fn code(self) -> u8 {
        self as u8
    }

    pub const fn is_pickable(self) -> bool {
        matches!(
            self,
            Self::BeamWithIcon
                | Self::Visible
                | Self::Blinking0
                | Self::Blinking1
                | Self::Blinking2
                | Self::Blinking3
                | Self::Blinking4
        )
    }

    pub const fn icon_visible(self) -> bool {
        matches!(
            self,
            Self::BeamWithIcon | Self::Visible | Self::Blinking1 | Self::Blinking3 | Self::Final
        )
    }

    /// State after expiry for states 4..=10.
    const fn next(self) -> Self {
        match self {
            Self::Visible => Self::Blinking0,
            Self::Blinking0 => Self::Blinking1,
            Self::Blinking1 => Self::Blinking2,
            Self::Blinking2 => Self::Blinking3,
            Self::Blinking3 => Self::Blinking4,
            Self::Blinking4 => Self::Final,
            Self::Final => Self::Waiting,
            other => other,
        }
    }
}

/// One of the twelve `0x908de8` bonus slots.
#[derive(Debug, Clone, PartialEq)]
pub struct BonusSlot {
    pub phase: BonusPhase,
    pub kind: BonusType,
    /// Logical pickup centre (`0x908ec0` / `0x908ef0`).
    pub x: i32,
    pub y: i32,
    /// State timer (`0x908e60`): counts up in states 2/3, down otherwise.
    pub timer: f64,
    /// Icon animation frame `0..=3` (`updateBonusTexture`).
    pub icon_frame: u8,
    /// `0x908de8`: time the icon was first shown (state 2 -> 3); anchors the
    /// 4 Hz frame cycle through the hidden blink phases too.
    pub icon_reveal_time: f64,
    /// Current beam frame (`0..=47`).
    pub beam_frame: u8,
}

impl Default for BonusSlot {
    fn default() -> Self {
        Self {
            phase: BonusPhase::Waiting,
            kind: BonusType::Cherry,
            x: 0,
            y: 0,
            timer: 0.0,
            icon_frame: 0,
            icon_reveal_time: 0.0,
            beam_frame: 0,
        }
    }
}

impl BonusSlot {
    /// Prepared-asset name for the beam image (`"myst00"`…`"myst47"`).
    pub fn beam_asset(&self) -> String {
        format!("myst{:02}", self.beam_frame)
    }

    /// Current icon material (`cherry1`, `b_up_2`, …).
    pub fn icon_material(&self) -> &'static str {
        self.kind.icon_material(self.icon_frame)
    }
}

/// Which part of a worm touched a bonus.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum BonusPart {
    /// The pickup uses the worm head (`-5 == 0xFF` in the original).
    Head,
    /// One of the five body segments (`0..=4`).
    Segment(u8),
}

/// Something the caller must render or spawn after a bonus update.
#[derive(Debug, Clone, PartialEq)]
pub enum BonusEvent {
    /// A slot spawned.
    Spawn {
        slot: usize,
        kind: BonusType,
        x: i32,
        y: i32,
    },
    /// A worm collected a slot; `sound` is `None` when the fireball sound is
    /// throttled or has no target.
    Pickup {
        slot: usize,
        kind: BonusType,
        worm: usize,
        part: BonusPart,
        sound: Option<&'static str>,
    },
    /// Bonus fireball from `(x, y)` along the normalised direction `(dx, dy)`.
    Fireball {
        owner: usize,
        x: f64,
        y: f64,
        dx: f64,
        dy: f64,
    },
    /// Bomb at entity position `(x, y)`, 100 px ahead of a target part.
    Bomb { x: f64, y: f64 },
    /// Digger at entity position `(x, y)`.
    Digger { owner: usize, x: f64, y: f64 },
    /// Xonix wall at `(x, y)`; `y` is the raw scanline.
    Xonix { x: f64, y: f64 },
}

/// The bonus system. Own a single instance in `Game`.
#[derive(Debug, Clone)]
pub struct BonusSystem {
    /// Slot `i` is processed for `i < active players` (`DAT_0092d100`).
    pub slots: [BonusSlot; MAX_BONUS_SLOTS],
    /// `DAT_0092d394`: anti-rocket bonuses rolled or collected this round.
    pub anti_rocket_count: i32,
    /// `_DAT_0092d398`: anti-virus bonuses rolled or collected this round.
    pub anti_virus_count: i32,
    /// Global speed in px/s (`DAT_00905368`); set by the caller each frame.
    pub speed: f64,
    /// Team mode (`DAT_0092cf94`): fireball and bomb effects skip teammates.
    pub team_mode: bool,
    /// Debug sandbox: no random spawns, every slot is processed regardless of
    /// the player count, bonuses only appear via `spawn_forced`.
    pub manual_only: bool,
    /// `DAT_0092d150`: the fireball pickup sound is armed.
    fireball_sound_armed: bool,
    /// `DAT_0092d154`: time after which the sound re-arms. Not reset per round.
    fireball_sound_rearm: f64,
}

impl Default for BonusSystem {
    fn default() -> Self {
        Self::new()
    }
}

impl BonusSystem {
    pub fn new() -> Self {
        Self {
            slots: std::array::from_fn(|_| BonusSlot::default()),
            anti_rocket_count: 0,
            anti_virus_count: 0,
            speed: 50.0,
            team_mode: false,
            manual_only: false,
            fireball_sound_armed: true,
            fireball_sound_rearm: 0.0,
        }
    }

    /// Round start: all slots idle, special counters zero, fireball sound
    /// armed. Speed and team mode are kept.
    pub fn reset(&mut self) {
        self.slots = std::array::from_fn(|_| BonusSlot::default());
        self.anti_rocket_count = 0;
        self.anti_virus_count = 0;
        self.fireball_sound_armed = true;
    }

    pub fn set_team_mode(&mut self, team_mode: bool) {
        self.team_mode = team_mode;
    }

    /// `DAT_0092d39c = players / 2`: maximum simultaneous special bonuses.
    pub fn special_cap(&self, settings: &Settings) -> i32 {
        (settings.active_count() / 2) as i32
    }

    /// Advance the bonus slots one frame and apply pickups.
    pub fn update(
        &mut self,
        worms: &mut [Worm],
        settings: &Settings,
        rng: &mut DelphiRng,
        now: f64,
        dt: f64,
    ) -> Vec<BonusEvent> {
        let mut events = Vec::new();

        // The original expires this in the worm update; the port's `Worm::update`
        // does not, so expire here (after the move, like the original's order).
        Self::tick_speed_bonuses(worms, now);

        if !settings.bonuses {
            return events;
        }

        let slot_count = if self.manual_only {
            MAX_BONUS_SLOTS
        } else {
            settings.active_count()
        };
        let speed = self.speed;

        for slot_index in 0..slot_count {
            // Work on a copy so `self` stays borrowable for the RNG helpers
            // and effects.
            let mut slot = self.slots[slot_index].clone();

            match slot.phase {
                BonusPhase::Waiting if self.manual_only => {}
                BonusPhase::Waiting => {
                    slot.timer = rng.range(fistp(SPAWN_RANGE / speed) as u32) as f64 / 10.0;
                    slot.phase = BonusPhase::Cooldown;
                }
                BonusPhase::Cooldown => {
                    slot.timer -= dt;
                    if slot.timer < 0.0 {
                        let event = self.spawn_slot(slot_index, &mut slot, settings, rng);
                        events.push(event);
                    }
                }
                BonusPhase::Beam | BonusPhase::BeamWithIcon => {
                    slot.timer += dt;
                    let n = fistp(slot.timer * 100.0) as i32;

                    if slot.phase == BonusPhase::Beam && n > ICON_VISIBLE_AT {
                        slot.phase = BonusPhase::BeamWithIcon;
                        slot.icon_reveal_time = now;
                    }
                    if slot.phase == BonusPhase::BeamWithIcon {
                        slot.icon_frame = icon_frame_at(now, slot.icon_reveal_time);
                    }

                    if n < BEAM_END_AT {
                        slot.beam_frame = (n / 3) as u8;
                    } else {
                        slot.phase = BonusPhase::Visible;
                        slot.timer = VISIBLE_BASE / speed
                            + rng.range(fistp(VISIBLE_RANGE / speed) as u32) as f64 / 10.0;
                    }
                }
                BonusPhase::Visible
                | BonusPhase::Blinking0
                | BonusPhase::Blinking1
                | BonusPhase::Blinking2
                | BonusPhase::Blinking3
                | BonusPhase::Blinking4
                | BonusPhase::Final => {
                    slot.timer -= dt;
                    slot.icon_frame = icon_frame_at(now, slot.icon_reveal_time);
                    if slot.timer < 0.0 {
                        slot.phase = slot.phase.next();
                        if slot.phase == BonusPhase::Waiting {
                            self.release_special(slot.kind);
                        } else {
                            slot.timer = BLINK_BASE / speed;
                        }
                    }
                }
            }

            // The original does not stop after a hit: every overlapping
            // head/segment of every worm collects the box this frame.
            // B9: a box is pickable for its whole visible life, the last phase
            // included (the original leaves that one out).
            if slot.phase.is_pickable() || slot.phase == BonusPhase::Final {
                let hits = find_pickups(&slot, worms);
                if !hits.is_empty() {
                    slot.phase = BonusPhase::Waiting;
                }
                for (worm_pos, part) in hits {
                    let kind = slot.kind;
                    let mut effects = self.apply_kind(kind, worm_pos, part, worms, rng, now);
                    let sound = if kind == BonusType::Fireball {
                        self.fireball_sound(now, !effects.is_empty())
                    } else {
                        Some(kind.pickup_sound())
                    };
                    events.push(BonusEvent::Pickup {
                        slot: slot_index,
                        kind,
                        worm: worms[worm_pos].index,
                        part,
                        sound,
                    });
                    events.append(&mut effects);
                }
            }

            self.slots[slot_index] = slot;
        }

        events
    }

    /// Force a specific bonus into a slot, starting with the beam phase.
    ///
    /// For the sandbox and tests: it bypasses the cooldown and the special
    /// roll, so the anti counters are not incremented.
    pub fn spawn_forced(&mut self, slot_index: usize, kind: BonusType, x: i32, y: i32) {
        self.slots[slot_index] = BonusSlot {
            phase: BonusPhase::Beam,
            kind,
            x,
            y,
            ..BonusSlot::default()
        };
    }

    /// Expire a worm's x2 / x0.5 speed bonus once it is older than 5 s
    /// (`TCerv.posun`: `5.0 < now - start`).
    pub fn tick_speed_bonuses(worms: &mut [Worm], now: f64) {
        for worm in worms.iter_mut() {
            if worm.speed_bonus_active && now - worm.speed_bonus_start > SPEED_BONUS_DURATION {
                worm.speed_bonus_active = false;
                worm.speed_bonus_factor = 1.0;
            }
        }
    }

    /// State 1 expiry: roll type and position (RNG order: type, re-roll, X, Y).
    fn spawn_slot(
        &mut self,
        slot_index: usize,
        slot: &mut BonusSlot,
        settings: &Settings,
        rng: &mut DelphiRng,
    ) -> BonusEvent {
        let rolled = BonusType::ALL[rng.range(11) as usize];
        let kind = self.resolve_special_type(rolled, rng, self.special_cap(settings));
        let x = 30 + rng.range(0x224) as i32;
        let y = 30 + rng.range(0x15C) as i32;

        *slot = BonusSlot {
            phase: BonusPhase::Beam,
            kind,
            x,
            y,
            ..BonusSlot::default()
        };

        BonusEvent::Spawn {
            slot: slot_index,
            kind,
            x,
            y,
        }
    }

    /// Apply the `players / 2` special cap exactly as `processBonus` does.
    ///
    /// The counter is incremented *before* the cap test, and a rejected special
    /// type is replaced by `Random(9)` (types 0..=8). The increment is not
    /// rolled back.
    fn resolve_special_type(
        &mut self,
        kind: BonusType,
        rng: &mut DelphiRng,
        cap: i32,
    ) -> BonusType {
        match kind {
            BonusType::AntiRocket => self.anti_rocket_count += 1,
            BonusType::AntiVirus => self.anti_virus_count += 1,
            _ => return kind,
        }
        // The test runs after counting itself, so the cap allows one fewer
        // than its value (kept: it stops an immune worm from leaving the
        // others' weapon without targets).
        if self.anti_rocket_count + self.anti_virus_count >= cap {
            // B10: a rejected roll gives its count back.
            match kind {
                BonusType::AntiRocket => self.anti_rocket_count -= 1,
                _ => self.anti_virus_count -= 1,
            }
            BonusType::ALL[rng.range(9) as usize]
        } else {
            kind
        }
    }

    /// State 10 expiry: a natural despawn gives the special slot back.
    fn release_special(&mut self, kind: BonusType) {
        match kind {
            BonusType::AntiRocket => self.anti_rocket_count -= 1,
            BonusType::AntiVirus => self.anti_virus_count -= 1,
            _ => {}
        }
    }

    /// `fireball.mp3` is played at most once per 0.3 s, and only when the
    /// pickup creates at least one fireball (`spracuj_bonus` case 1).
    fn fireball_sound(&mut self, now: f64, has_target: bool) -> Option<&'static str> {
        if !has_target {
            return None;
        }
        if !self.fireball_sound_armed && self.fireball_sound_rearm < now {
            self.fireball_sound_armed = true;
        }
        if !self.fireball_sound_armed {
            return None;
        }
        self.fireball_sound_armed = false;
        self.fireball_sound_rearm = now + FIREBALL_SOUND_GAP;
        Some(BonusType::Fireball.pickup_sound())
    }

    /// Apply a picked-up bonus to `worms[picker_pos]` and return entity events.
    fn apply_kind(
        &mut self,
        kind: BonusType,
        picker_pos: usize,
        part: BonusPart,
        worms: &mut [Worm],
        rng: &mut DelphiRng,
        now: f64,
    ) -> Vec<BonusEvent> {
        let picker = &mut worms[picker_pos];
        match kind {
            BonusType::Cherry => picker.mana += 40.0,
            BonusType::Heart => picker.mana += 80.0,
            BonusType::Poison => {
                picker.mana -= 80.0;
                if picker.mana < 1.0 {
                    picker.mana = 1.0;
                }
            }
            BonusType::SpeedUp | BonusType::SlowDown => {
                picker.speed_bonus_active = true;
                picker.speed_bonus_start = now;
                picker.speed_bonus_factor = if kind == BonusType::SpeedUp { 2.0 } else { 0.5 };
            }
            // The spawn roll already counted these; a pickup does not count again (B10).
            BonusType::AntiRocket => {
                picker.anti_rocket = true;
            }
            BonusType::AntiVirus => {
                picker.anti_virus = true;
            }
            BonusType::Fireball => return fireball_events(worms, picker_pos, part, self.team_mode),
            BonusType::Bomb => return bomb_events(worms, picker_pos, self.team_mode),
            BonusType::Digger => {
                return vec![BonusEvent::Digger {
                    owner: picker.index,
                    x: DIGGER_SPAWN_X,
                    y: rng.range(GRID_H as u32) as f64,
                }];
            }
            BonusType::Xonix => {
                return vec![BonusEvent::Xonix {
                    x: 0.0,
                    y: rng.range(GRID_H as u32) as f64,
                }];
            }
        }
        Vec::new()
    }
}

/// x87 `FISTP` with the default round-to-nearest-even mode (`Round`).
fn fistp(value: f64) -> i64 {
    value.round_ties_even() as i64
}

/// The asymmetric pickup box from `processBonus`: exclusive on all edges, 16x16
/// around `(slot_x - 1, slot_y + 1)`.
pub fn pickup_box_contains(slot_x: i32, slot_y: i32, x: f64, y: f64) -> bool {
    let x0 = slot_x as f64;
    let y0 = slot_y as f64;
    x > x0 - 9.0 && x < x0 + 7.0 && y > y0 - 7.0 && y < y0 + 9.0
}

/// The five body segments (`+0x200`, `+0x208`, `+0x230`) are the
/// multiplier/reproducer branches; an inactive branch has no point.
fn body_points(worm: &Worm) -> impl Iterator<Item = (usize, f64, f64)> + '_ {
    (0..5)
        .filter(|&j| worm.branch_active[j])
        .map(|j| (j, worm.branch_x[j], worm.branch_y[j]))
}

/// `updateBonusTexture`: 4 Hz icon cycle anchored at the reveal time.
fn icon_frame_at(now: f64, reveal_time: f64) -> u8 {
    fistp((now - reveal_time) * ICON_FPS).rem_euclid(4) as u8
}

/// Every overlapping worm part, in the original order (worm, head, segments).
fn find_pickups(slot: &BonusSlot, worms: &[Worm]) -> Vec<(usize, BonusPart)> {
    let mut hits = Vec::new();
    for (position, worm) in worms.iter().enumerate() {
        if !worm.active || !worm.alive {
            continue;
        }
        if pickup_box_contains(slot.x, slot.y, worm.x, worm.y) {
            hits.push((position, BonusPart::Head));
        }
        for (j, x, y) in body_points(worm) {
            if pickup_box_contains(slot.x, slot.y, x, y) {
                hits.push((position, BonusPart::Segment(j as u8)));
            }
        }
    }
    hits
}

/// Fireballs fly from the collecting part towards every part of every other
/// eligible worm. A fireball at zero distance is not created (B11: the
/// original computed a NaN direction).
fn fireball_events(
    worms: &[Worm],
    picker_pos: usize,
    part: BonusPart,
    team_mode: bool,
) -> Vec<BonusEvent> {
    let picker = &worms[picker_pos];
    let origin = match part {
        BonusPart::Head => (picker.x, picker.y),
        BonusPart::Segment(j) => (picker.branch_x[j as usize], picker.branch_y[j as usize]),
    };
    let mut out = Vec::new();
    let mut push = |target: (f64, f64)| {
        let (dx, dy) = (target.0 - origin.0, target.1 - origin.1);
        let distance = (dx * dx + dy * dy).sqrt();
        if distance == 0.0 {
            return;
        }
        out.push(BonusEvent::Fireball {
            owner: picker.index,
            x: origin.0,
            y: origin.1,
            dx: dx / distance,
            dy: dy / distance,
        });
    };
    for enemy in targets(worms, picker_pos, team_mode) {
        push((enemy.x, enemy.y));
        for (_, x, y) in body_points(enemy) {
            push((x, y));
        }
    }
    out
}

/// Bombs 100 px ahead of every part of every other eligible worm, along that
/// part's own angle (`+0x40` head, `+0x258 + 8j` segment).
fn bomb_events(worms: &[Worm], picker_pos: usize, team_mode: bool) -> Vec<BonusEvent> {
    let mut out = Vec::new();
    let mut push = |x: f64, y: f64, angle: f64| {
        let radians = angle.to_radians();
        out.push(BonusEvent::Bomb {
            x: x + radians.cos() * 100.0,
            y: y + radians.sin() * 100.0,
        });
    };
    for enemy in targets(worms, picker_pos, team_mode) {
        push(enemy.x, enemy.y, enemy.heading);
        for (j, x, y) in body_points(enemy) {
            push(x, y, enemy.branch_angle[j]);
        }
    }
    out
}

/// Worms hit by the fireball/bomb bonuses: alive, not the picker, and in team
/// mode on another team.
fn targets(worms: &[Worm], picker_pos: usize, team_mode: bool) -> impl Iterator<Item = &Worm> {
    let picker_team = worms[picker_pos].team;
    worms.iter().enumerate().filter_map(move |(pos, worm)| {
        let eligible = pos != picker_pos
            && worm.active
            && worm.alive
            && !(team_mode && worm.team == picker_team);
        eligible.then_some(worm)
    })
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::grid::Grid;
    use crate::sim::settings::{PlayerKind, PlayerSetup};

    fn test_worm(index: usize, x: f64, y: f64) -> Worm {
        let setup = PlayerSetup::new(PlayerKind::Human, 6, 0, 0, 0, 1);
        let mut worm = Worm::from_setup(index, &setup, 0);
        let mut grid = Grid::new();
        worm.spawn(&mut grid, x, y, 0.0);
        worm
    }

    fn visible_slot(system: &mut BonusSystem, kind: BonusType, x: i32, y: i32) {
        system.spawn_forced(0, kind, x, y);
        system.slots[0].phase = BonusPhase::Visible;
        system.slots[0].timer = 10.0;
    }

    fn pickup(kind: BonusType, mana: f64) -> (BonusSystem, Worm, Vec<BonusEvent>) {
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(1);
        let mut worms = vec![test_worm(0, 100.0, 100.0)];
        worms[0].mana = mana;
        visible_slot(&mut system, kind, 100, 100);
        let events = system.update(&mut worms, &Settings::default(), &mut rng, 0.0, 0.0);
        (system, worms.remove(0), events)
    }

    #[test]
    fn icon_frame_is_a_deterministic_four_hertz_cycle() {
        assert_eq!(icon_frame_at(10.0, 10.0), 0);
        assert_eq!(icon_frame_at(10.1, 10.0), 0);
        assert_eq!(icon_frame_at(10.13, 10.0), 1);
        assert_eq!(icon_frame_at(10.38, 10.0), 2);
        assert_eq!(icon_frame_at(10.63, 10.0), 3);
        assert_eq!(icon_frame_at(10.88, 10.0), 0);
        // FISTP rounds exact halves to even: 0.125 s -> 0.5 -> 0, 0.375 s -> 1.5 -> 2.
        assert_eq!(icon_frame_at(10.125, 10.0), 0);
        assert_eq!(icon_frame_at(10.375, 10.0), 2);
    }

    #[test]
    fn pickup_box_is_asymmetric_and_exclusive() {
        let (x0, y0) = (100, 100);
        assert!(pickup_box_contains(x0, y0, 100.0, 100.0));
        assert!(pickup_box_contains(x0, y0, 91.5, 100.0));
        assert!(!pickup_box_contains(x0, y0, 91.0, 100.0));
        assert!(pickup_box_contains(x0, y0, 106.9, 100.0));
        assert!(!pickup_box_contains(x0, y0, 107.0, 100.0));
        assert!(pickup_box_contains(x0, y0, 100.0, 93.5));
        assert!(!pickup_box_contains(x0, y0, 100.0, 93.0));
        assert!(pickup_box_contains(x0, y0, 100.0, 108.9));
        assert!(!pickup_box_contains(x0, y0, 100.0, 109.0));
    }

    #[test]
    fn picks_up_by_head_and_by_body_segment() {
        let settings = Settings::default();
        let mut rng = DelphiRng::new(4);

        let mut system = BonusSystem::new();
        let mut worms = vec![test_worm(0, 500.0, 500.0), test_worm(1, 100.0, 100.0)];
        visible_slot(&mut system, BonusType::Cherry, 100, 100);
        let events = system.update(&mut worms, &settings, &mut rng, 0.0, 0.0);
        assert!(events.iter().any(|event| matches!(
            event,
            BonusEvent::Pickup {
                worm: 1,
                part: BonusPart::Head,
                ..
            }
        )));

        let mut system = BonusSystem::new();
        let mut worms = vec![test_worm(0, 500.0, 500.0), test_worm(1, 500.0, 500.0)];
        worms[1].branch_active[2] = true;
        worms[1].branch_x[2] = 100.0;
        worms[1].branch_y[2] = 100.0;
        visible_slot(&mut system, BonusType::Cherry, 100, 100);
        let events = system.update(&mut worms, &settings, &mut rng, 0.0, 0.0);
        assert!(events.iter().any(|event| matches!(
            event,
            BonusEvent::Pickup {
                worm: 1,
                part: BonusPart::Segment(2),
                ..
            }
        )));
    }

    #[test]
    fn every_overlapping_worm_collects_the_same_box() {
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(4);
        let mut worms = vec![test_worm(0, 100.0, 100.0), test_worm(1, 101.0, 100.0)];
        worms[0].mana = 10.0;
        worms[1].mana = 10.0;
        visible_slot(&mut system, BonusType::Cherry, 100, 100);
        system.update(&mut worms, &Settings::default(), &mut rng, 0.0, 0.0);
        assert_eq!((worms[0].mana, worms[1].mana), (50.0, 50.0));
        assert_eq!(system.slots[0].phase, BonusPhase::Waiting);
    }

    #[test]
    fn pickable_phases_match_the_original() {
        for (phase, pickable) in [
            (BonusPhase::Beam, false),
            (BonusPhase::BeamWithIcon, true),
            (BonusPhase::Blinking0, true),
            (BonusPhase::Blinking4, true),
            (BonusPhase::Final, false),
        ] {
            assert_eq!(phase.is_pickable(), pickable, "{phase:?}");
        }
    }

    #[test]
    fn mana_bonuses_add_and_poison_clamps_to_one() {
        assert_eq!(pickup(BonusType::Cherry, 10.0).1.mana, 50.0);
        assert_eq!(pickup(BonusType::Heart, 10.0).1.mana, 90.0);
        assert_eq!(pickup(BonusType::Poison, 100.0).1.mana, 20.0);
        assert_eq!(pickup(BonusType::Poison, 10.0).1.mana, 1.0);
    }

    #[test]
    fn speed_bonus_sets_factor_and_expires_after_more_than_five_seconds() {
        let (_, worm, _) = pickup(BonusType::SpeedUp, 50.0);
        assert!(worm.speed_bonus_active);
        assert_eq!(worm.speed_bonus_factor, 2.0);
        assert_eq!(worm.speed_bonus_start, 0.0);

        let mut worms = vec![worm];
        BonusSystem::tick_speed_bonuses(&mut worms, 4.9);
        assert!(worms[0].speed_bonus_active);
        // `5.0 < now - start` is strict.
        BonusSystem::tick_speed_bonuses(&mut worms, 5.0);
        assert!(worms[0].speed_bonus_active);
        BonusSystem::tick_speed_bonuses(&mut worms, 5.01);
        assert!(!worms[0].speed_bonus_active);
        assert_eq!(worms[0].speed_bonus_factor, 1.0);

        let (_, worm, _) = pickup(BonusType::SlowDown, 50.0);
        assert_eq!(worm.speed_bonus_factor, 0.5);
    }

    #[test]
    fn a_pickup_sets_the_flag_and_does_not_count_again() {
        let (system, worm, _) = pickup(BonusType::AntiRocket, 50.0);
        assert!(worm.anti_rocket);
        assert_eq!(system.anti_rocket_count, 0);
        let (system, worm, _) = pickup(BonusType::AntiVirus, 50.0);
        assert!(worm.anti_virus);
        assert_eq!(system.anti_virus_count, 0);
    }

    #[test]
    fn rejected_anti_rolls_give_their_count_back() {
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(7);
        // Cap 2 allows one: the first roll is accepted and the counter stays at 1.
        let first = system.resolve_special_type(BonusType::AntiRocket, &mut rng, 2);
        assert_eq!(first, BonusType::AntiRocket);
        assert_eq!(system.anti_rocket_count, 1);
        // The second is rejected and gives its count back.
        let second = system.resolve_special_type(BonusType::AntiVirus, &mut rng, 2);
        assert_ne!(second, BonusType::AntiVirus);
        assert_eq!(system.anti_virus_count, 0);
        assert_eq!(system.anti_rocket_count, 1);
        // Cap 1 allows none and leaves the counters at zero.
        let mut system = BonusSystem::new();
        assert_ne!(
            system.resolve_special_type(BonusType::AntiRocket, &mut rng, 1),
            BonusType::AntiRocket
        );
        assert_eq!(system.anti_rocket_count, 0);
    }

    #[test]
    fn box_is_pickable_in_its_final_phase_too() {
        let mut worms = vec![test_worm(0, 100.0, 100.0)];
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(7);
        let settings = Settings::default();
        visible_slot(&mut system, BonusType::Cherry, 100, 100);
        system.slots[0].phase = BonusPhase::Final;
        system.slots[0].timer = 10.0;
        system.update(&mut worms, &settings, &mut rng, 0.0, 0.0);
        assert_eq!(system.slots[0].phase, BonusPhase::Waiting, "picked up");
    }

    #[test]
    fn fireball_skips_a_zero_distance_target() {
        let worms = vec![test_worm(0, 100.0, 100.0), test_worm(1, 100.0, 100.0)];
        assert_eq!(fireball_events(&worms, 0, BonusPart::Head, false).len(), 0);
    }

    #[test]
    fn anti_bonus_cap_rejects_specials_after_the_limit() {
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(7);

        let first = system.resolve_special_type(BonusType::AntiRocket, &mut rng, 2);
        assert_eq!(first, BonusType::AntiRocket);
        assert_eq!((system.anti_rocket_count, system.anti_virus_count), (1, 0));

        // Rejected rolls are re-rolled and do not keep their count (B10).
        let second = system.resolve_special_type(BonusType::AntiVirus, &mut rng, 2);
        assert!(second.code() < 9);
        assert_eq!((system.anti_rocket_count, system.anti_virus_count), (1, 0));

        let third = system.resolve_special_type(BonusType::AntiRocket, &mut rng, 2);
        assert!(third.code() < 9);
        assert_eq!((system.anti_rocket_count, system.anti_virus_count), (1, 0));
    }

    #[test]
    fn two_players_re_roll_every_special_type() {
        // Cap is 1 at two players: the first special already meets it.
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(3);
        let kind = system.resolve_special_type(BonusType::AntiVirus, &mut rng, 1);
        assert!(kind.code() < 9);
        assert_eq!(system.anti_virus_count, 0);
    }

    #[test]
    fn natural_despawn_releases_a_special_slot() {
        let mut rng = DelphiRng::new(9);
        let mut worms = vec![test_worm(0, 500.0, 500.0)];
        let mut system = BonusSystem::new();
        system.anti_rocket_count = 1;
        system.slots[0].kind = BonusType::AntiRocket;
        system.slots[0].phase = BonusPhase::Final;
        system.slots[0].timer = 0.0;

        system.update(&mut worms, &Settings::default(), &mut rng, 0.0, 0.016);
        assert_eq!(system.slots[0].phase, BonusPhase::Waiting);
        assert_eq!(system.anti_rocket_count, 0);
    }

    #[test]
    fn only_slots_below_the_active_player_count_run() {
        let settings = Settings::default();
        assert_eq!(settings.active_count(), 2);
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(5);
        let mut worms = vec![test_worm(0, 500.0, 500.0)];
        system.update(&mut worms, &settings, &mut rng, 0.0, 0.016);
        let cooling: Vec<_> = system
            .slots
            .iter()
            .map(|slot| slot.phase == BonusPhase::Cooldown)
            .collect();
        assert_eq!(&cooling[..3], &[true, true, false]);
        assert!(cooling[3..].iter().all(|armed| !armed));
    }

    #[test]
    fn manual_only_runs_every_slot_without_random_spawns() {
        let mut system = BonusSystem::new();
        system.manual_only = true;
        let mut rng = DelphiRng::new(5);
        let before = rng.clone();
        let mut worms = vec![test_worm(0, 500.0, 500.0)];
        system.spawn_forced(7, BonusType::Cherry, 100, 100);
        system.update(&mut worms, &Settings::default(), &mut rng, 0.0, 0.016);
        assert_eq!(system.slots[7].phase, BonusPhase::Beam);
        assert_eq!(system.slots[0].phase, BonusPhase::Waiting);
        assert_eq!(rng.range(1 << 20), before.clone().range(1 << 20));
    }

    #[test]
    fn spawn_draws_type_then_x_then_y_and_arms_with_the_scaled_range() {
        let settings = Settings::default();
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(11);
        let mut shadow = rng.clone();
        let mut worms = vec![test_worm(0, 500.0, 500.0)];

        // State 0: Random(round(1500 / 50)) / 10.
        system.update(&mut worms, &settings, &mut rng, 0.0, 0.016);
        assert_eq!(system.slots[0].timer, shadow.range(30) as f64 / 10.0);
        let _ = shadow.range(30); // slot 1 arms too

        // Expire slot 0: type, X, Y (types 9/10 are re-rolled at two players).
        system.slots[0].timer = 0.0;
        let events = system.update(&mut worms, &settings, &mut rng, 0.0, 0.016);
        let mut kind = shadow.range(11);
        if kind >= 9 {
            kind = shadow.range(9);
        }
        let x = 30 + shadow.range(548) as i32;
        let y = 30 + shadow.range(348) as i32;
        assert!(events.contains(&BonusEvent::Spawn {
            slot: 0,
            kind: BonusType::ALL[kind as usize],
            x,
            y
        }));
        assert_eq!(system.slots[0].phase, BonusPhase::Beam);
    }

    #[test]
    fn exact_half_ranges_round_to_even() {
        // 2500 / 40 = 62.5: FISTP gives 62, `f64::round` would give 63.
        let mut system = BonusSystem::new();
        system.speed = 40.0;
        system.slots[0].phase = BonusPhase::Beam;
        system.slots[0].timer = 1.43;
        let mut rng = DelphiRng::new(21);
        let mut shadow = rng.clone();
        let mut worms = vec![test_worm(0, 500.0, 500.0)];
        system.update(&mut worms, &Settings::default(), &mut rng, 0.0, 0.01);
        assert_eq!(system.slots[0].phase, BonusPhase::Visible);
        assert_eq!(
            system.slots[0].timer,
            750.0 / 40.0 + shadow.range(62) as f64 / 10.0
        );
    }

    #[test]
    fn beam_reveals_icon_at_72_and_ends_at_144_centiseconds() {
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(2);
        let mut worms = vec![test_worm(0, 500.0, 500.0)];
        let settings = Settings::default();
        system.spawn_forced(0, BonusType::Cherry, 100, 100);

        system.update(&mut worms, &settings, &mut rng, 0.0, 0.72);
        assert_eq!(system.slots[0].phase, BonusPhase::Beam);
        system.update(&mut worms, &settings, &mut rng, 0.73, 0.01);
        assert_eq!(system.slots[0].phase, BonusPhase::BeamWithIcon);
        assert_eq!(system.slots[0].icon_reveal_time, 0.73);
        assert_eq!(system.slots[0].beam_frame, 24);
        system.update(&mut worms, &settings, &mut rng, 1.0, 0.72);
        assert_eq!(system.slots[0].phase, BonusPhase::Visible);
    }

    #[test]
    fn blink_chain_reaches_final_then_waiting() {
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(2);
        let mut worms = vec![test_worm(0, 500.0, 500.0)];
        let settings = Settings::default();
        system.spawn_forced(0, BonusType::Cherry, 100, 100);
        system.slots[0].phase = BonusPhase::Visible;
        system.slots[0].timer = 0.0;
        let mut seen = Vec::new();
        for _ in 0..7 {
            system.update(&mut worms, &settings, &mut rng, 0.0, 1.0);
            seen.push(system.slots[0].phase.code());
        }
        assert_eq!(seen, [5, 6, 7, 8, 9, 10, 0]);
    }

    #[test]
    fn every_bonus_type_can_be_picked_up() {
        for kind in BonusType::ALL {
            let (_, _, events) = pickup(kind, 50.0);
            assert!(
                events.iter().any(|event| matches!(
                    event,
                    BonusEvent::Pickup { kind: picked, .. } if *picked == kind
                )),
                "bonus {kind:?} did not produce a Pickup event"
            );
        }
    }

    #[test]
    fn digger_and_xonix_events_use_entity_space_spawn_points() {
        let (_, _, events) = pickup(BonusType::Digger, 50.0);
        assert!(events.iter().any(|event| matches!(
            event,
            BonusEvent::Digger { owner: 0, x, y } if *x == DIGGER_SPAWN_X && (0.0..408.0).contains(y)
        )));
        let (_, _, events) = pickup(BonusType::Xonix, 50.0);
        assert!(events.iter().any(|event| matches!(
            event,
            BonusEvent::Xonix { x, y } if *x == 0.0 && (0.0..408.0).contains(y)
        )));
    }

    #[test]
    fn fireball_and_bomb_events_target_every_enemy() {
        let settings = Settings::default();
        let mut rng = DelphiRng::new(13);
        let mut worms = vec![
            test_worm(0, 10.0, 10.0),
            test_worm(1, 100.0, 10.0),
            test_worm(2, 10.0, 100.0),
        ];
        worms[2].heading = 90.0;

        let mut system = BonusSystem::new();
        visible_slot(&mut system, BonusType::Fireball, 10, 10);
        let events = system.update(&mut worms, &settings, &mut rng, 0.0, 0.0);
        let fireballs: Vec<_> = events
            .iter()
            .filter_map(|event| match event {
                BonusEvent::Fireball { owner, dx, dy, .. } => Some((*owner, *dx, *dy)),
                _ => None,
            })
            .collect();
        assert_eq!(fireballs.len(), 2);
        assert!(fireballs
            .iter()
            .any(|(owner, dx, dy)| *owner == 0 && *dx > 0.99 && dy.abs() < 1e-9));
        assert!(fireballs
            .iter()
            .any(|(owner, dx, dy)| *owner == 0 && dx.abs() < 1e-9 && *dy > 0.99));

        let mut system = BonusSystem::new();
        visible_slot(&mut system, BonusType::Bomb, 10, 10);
        let events = system.update(&mut worms, &settings, &mut rng, 0.0, 0.0);
        let bombs: Vec<_> = events
            .iter()
            .filter_map(|event| match event {
                BonusEvent::Bomb { x, y } => Some((*x, *y)),
                _ => None,
            })
            .collect();
        assert_eq!(bombs.len(), 2);
        assert!(bombs
            .iter()
            .any(|(x, y)| (x - 200.0).abs() < 1e-9 && (y - 10.0).abs() < 1e-9));
        assert!(bombs
            .iter()
            .any(|(x, y)| (x - 10.0).abs() < 1e-9 && (y - 200.0).abs() < 1e-9));
    }

    #[test]
    fn segment_collector_fires_from_its_segment_at_every_enemy_part() {
        let mut worms = vec![test_worm(0, 500.0, 500.0), test_worm(1, 200.0, 100.0)];
        worms[0].branch_active[3] = true;
        worms[0].branch_x[3] = 100.0;
        worms[0].branch_y[3] = 100.0;
        worms[1].branch_active[0] = true;
        worms[1].branch_x[0] = 100.0;
        worms[1].branch_y[0] = 300.0;
        let events = fireball_events(&worms, 0, BonusPart::Segment(3), false);
        assert_eq!(events.len(), 2);
        match &events[0] {
            BonusEvent::Fireball { x, y, dx, dy, .. } => {
                assert_eq!((*x, *y), (100.0, 100.0));
                assert_eq!((*dx, *dy), (1.0, 0.0));
            }
            other => panic!("{other:?}"),
        }
        match &events[1] {
            BonusEvent::Fireball { dx, dy, .. } => assert_eq!((*dx, *dy), (0.0, 1.0)),
            other => panic!("{other:?}"),
        }
    }

    #[test]
    fn team_mode_skips_teammates() {
        let mut worms = vec![
            test_worm(0, 10.0, 10.0),
            test_worm(1, 100.0, 10.0),
            test_worm(2, 10.0, 100.0),
        ];
        worms[0].team = 1;
        worms[1].team = 1;
        worms[2].team = 2;
        assert_eq!(fireball_events(&worms, 0, BonusPart::Head, false).len(), 2);
        assert_eq!(fireball_events(&worms, 0, BonusPart::Head, true).len(), 1);
        assert_eq!(bomb_events(&worms, 0, true).len(), 1);
    }

    #[test]
    fn fireball_sound_is_throttled_and_needs_a_target() {
        let mut system = BonusSystem::new();
        assert_eq!(system.fireball_sound(1.0, false), None);
        assert_eq!(system.fireball_sound(1.0, true), Some("fireball.mp3"));
        assert_eq!(system.fireball_sound(1.1, true), None);
        assert_eq!(system.fireball_sound(1.4, true), Some("fireball.mp3"));
        system.reset();
        assert_eq!(system.fireball_sound(1.41, true), Some("fireball.mp3"));
    }
}
