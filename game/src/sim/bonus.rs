//! Bonus pickups (`FUN_008a1894`) and their effects (`FUN_0089f610`).
//!
//! This module owns the twelve per-player bonus slots, the spawn/lifecycle
//! state machine, and the gameplay effects that can be applied to a [`Worm`].
//!
//! Effect *entities* (fireballs, bombs, diggers and xonix walls) belong to the
//! caller. [`BonusSystem::update`] returns [`BonusEvent`] values that describe
//! exactly what should be spawned. This keeps the bonus code callable from
//! `Game` without borrowing `Game` twice:
//!
//! ```ignore
//! let events = game.bonus.update(
//!     &mut game.worms,
//!     &mut game.grid,
//!     &game.settings,
//!     &mut game.rng,
//!     game.game_time,
//!     dt,
//! );
//! ```
//!
//! # Original state numbers
//!
//! [`BonusPhase`] keeps the original numeric values from `FUN_008a1894`:
//!
//! | Code | Phase | Meaning |
//! |---:|---|---|
//! | 0 | [`BonusPhase::Waiting`] | idle; next update arms the cooldown |
//! | 1 | [`BonusPhase::Cooldown`] | subtract `dt`; spawn when the timer expires |
//! | 2 | [`BonusPhase::Beam`] | beam only; icon is not collectible yet |
//! | 3 | [`BonusPhase::BeamWithIcon`] | beam + icon; collectible |
//! | 4 | [`BonusPhase::Visible`] | long visible phase; collectible |
//! | 5..=9 | [`BonusPhase::Blinking0`]..[`BonusPhase::Blinking4`] | 0.4 s blink; collectible |
//! | 10 | [`BonusPhase::Final`] | icon visible but **not** collectible |
//!
//! The beam lasts 1.44 s (144 centiseconds) and the icon appears after 0.72 s
//! (72 centiseconds), independent of the speed setting. The spawn cooldown is
//! `Random(Round(speed))/10` (0..5 s at speed 50) and the long visible phase is
//! `750/speed + Random(Round(speed))/10` (15..20 s at speed 50).
//!
//! # Missing worm state
//!
//! [`Worm`] currently has no multiplier/reproducer body-segment state and no
//! per-segment angles. Pickup and effect targeting therefore use the first five
//! points of [`Worm::visual_trail`] as a stand-in for the five body segments.
//! When real `+0x200` segments are added, replace [`body_points`] only; the
//! pickup box and event API stay the same.
//!
//! The original increments the anti-rocket/anti-virus counters when a special
//! type is rolled *and again* when it is picked up; it only decrements them on a
//! natural despawn. That quirk is preserved (with a floor of zero) because it is
//! what makes a picked-up anti-bonus permanently consume a special-bonus slot.

use crate::sim::grid::{Grid, GRID_H};
use crate::sim::rng::DelphiRng;
use crate::sim::settings::Settings;
use crate::sim::worm::Worm;

/// Number of bonus slots / maximum players.
pub const MAX_BONUS_SLOTS: usize = crate::sim::MAX_PLAYERS;

/// Beam sprite size (`96x192`) from `FUN_008ba554`.
pub const BEAM_SPRITE_SIZE: (f32, f32) = (96.0, 192.0);
/// Icon sprite size (`16x16`).
pub const ICON_SPRITE_SIZE: (f32, f32) = (16.0, 16.0);

/// `0x8a2310`: the spawn cooldown has no fixed component.
///
/// The whole timer is `Random(Round(1500/speed))/10`, i.e. 0..2.9 s at speed
/// 50 (`008a1894`: `flds 1500.0; fdivl speed; fistp; call Random`).
pub const SPAWN_COOLDOWN_BASE: f64 = 0.0;
/// `0x8a2308`: numerator of the state-0 random range.
pub const SPAWN_COOLDOWN_RANGE: f64 = 1500.0;
/// `0x8a234c`: long-visible numerator, seconds × speed.
pub const VISIBLE_BASE: f64 = 750.0;
/// `0x8a2348`: numerator of the state-4 random range.
pub const VISIBLE_RANDOM: f64 = 2500.0;
/// `0x8a2350`: blink interval numerator, seconds × speed (`20/50 = 0.4 s`).
pub const BLINK_BASE: f64 = 20.0;
/// Duration of a speed-up/slow-down bonus, in seconds.
pub const SPEED_BONUS_DURATION: f64 = 5.0;

/// Centisecond at which the icon becomes visible (`0.72 s`).
pub const ICON_VISIBLE_AT: i32 = 72;
/// Centisecond at which the beam disappears (`1.44 s`).
pub const BEAM_END_AT: i32 = 144;
/// Number of beam frames (`myst00` … `myst47`).
pub const BEAM_FRAME_COUNT: u8 = 48;

/// Beam material frame count used by `zpad(n / 3, 2)`.
pub const BEAM_FRAMES_PER_SECOND: i32 = 300;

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

    /// The four-frame icon cycle used by `FUN_008a1028`.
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

    /// Sound played when the bonus is collected (`FUN_0089f610`).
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

    pub const fn beam_visible(self) -> bool {
        matches!(self, Self::Beam | Self::BeamWithIcon)
    }

    pub const fn icon_visible(self) -> bool {
        matches!(
            self,
            Self::BeamWithIcon | Self::Visible | Self::Blinking1 | Self::Blinking3 | Self::Final
        )
    }

    pub const fn is_blinking(self) -> bool {
        matches!(
            self,
            Self::Blinking0 | Self::Blinking1 | Self::Blinking2 | Self::Blinking3 | Self::Blinking4
        )
    }

    /// Next 0.4 s blink/final state, used by states 4..=10.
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
    /// Entity-space slot position (`0x908e60` / `0x908ec0`).
    pub x: i32,
    pub y: i32,
    /// Cooldown / animation timer (`0x908de8 + 8`).
    pub timer: f64,
    /// Current icon animation frame (`0..=3`), computed as
    /// `round((now - icon_reveal_time) * 4) mod 4` (`FUN_008a1028`).
    pub icon_frame: u8,
    /// `0x908de8`: time at which the icon became visible (state 2 -> 3).
    /// `FUN_008a1028` anchors the 4 Hz frame cycle to this timestamp.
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
    /// Beam material name in the original `glmlmyst` library (`"00"`…`"47"`).
    pub fn beam_material(&self) -> String {
        beam_material(self.beam_frame)
    }

    /// Prepared-asset name for the beam image (`"myst00"`…`"myst47"`).
    pub fn beam_asset(&self) -> String {
        beam_asset(self.beam_frame)
    }

    /// Current icon material (`cherry1`, `b_up_2`, …).
    pub fn icon_material(&self) -> &'static str {
        self.kind.icon_material(self.icon_frame)
    }

    /// Beam sprite position in GLScene/world coordinates.
    pub fn beam_sprite_pos(&self) -> (f64, f64) {
        // Original: (x + 15, y + 57), deliberately one pixel off from the icon.
        (self.x as f64 + 15.0, self.y as f64 + 57.0)
    }

    /// Icon sprite position in GLScene/world coordinates.
    pub fn icon_sprite_pos(&self) -> (f64, f64) {
        (self.x as f64 + 16.0, self.y as f64 + 56.0)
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

impl BonusPart {
    /// Original index: `0xFF` for the head, `0..=4` for a segment.
    pub const fn code(self) -> u8 {
        match self {
            Self::Head => 0xFF,
            Self::Segment(index) => index & 0x07,
        }
    }
}

/// Something the caller must render or spawn after a bonus update.
#[derive(Debug, Clone, PartialEq)]
pub enum BonusEvent {
    /// A slot spawned. `sound` is [`SPAWN_SOUND`].
    Spawn {
        slot: usize,
        kind: BonusType,
        x: i32,
        y: i32,
        sound: &'static str,
    },
    /// A worm collected a slot. Apply `kind`'s effects and play `sound`.
    Pickup {
        slot: usize,
        kind: BonusType,
        worm: usize,
        part: BonusPart,
        sound: &'static str,
    },
    /// Bonus fireball: spawn at `(x, y)` moving in the normalised direction
    /// `(dx, dy)`. The original moves it at `1.4 * speed` px/s.
    Fireball {
        owner: usize,
        x: f64,
        y: f64,
        dx: f64,
        dy: f64,
    },
    /// Bomb attack: place a bomb at entity position `(x, y)` in front of
    /// `target`. The original uses a 100 px offset and a short fuse.
    Bomb { target: usize, x: f64, y: f64 },
    /// Digger: spawn at `(x, y)`; the original uses `x = -10`, `y = Random(408)`.
    /// The caller owns the 30 px/s movement and map carving.
    Digger { owner: usize, x: f64, y: f64 },
    /// Xonix: spawn at `(x, y)`; the original uses `x = 0`, `y = Random(408)`.
    /// The caller owns the 30 px/s horizontal wall drawing.
    Xonix { x: f64, y: f64 },
}

/// The bonus system. Own a single instance in `Game`.
#[derive(Debug, Clone)]
pub struct BonusSystem {
    /// One slot per player index (0..=11), as in `0x908e48`…`0x908ec0`.
    pub slots: [BonusSlot; MAX_BONUS_SLOTS],
    /// `DAT_0092d394`: anti-rocket bonuses rolled or collected this round.
    pub anti_rocket_count: i32,
    /// `_DAT_0092d398`: anti-virus bonuses rolled or collected this round.
    pub anti_virus_count: i32,
    /// Current global speed used for cooldowns/animations. The caller should
    /// call [`BonusSystem::set_speed`] with `Game::speed` every frame when
    /// accelerating speed is enabled; the default is 50.
    pub speed: f64,
    /// Team mode (`DAT_0092cf94`). Fireball and bomb effects skip teammates.
    pub team_mode: bool,
    /// Debug sandbox: no random spawns, every slot is processed regardless of
    /// which players are active, bonuses only appear via `spawn_forced`.
    pub manual_only: bool,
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
        }
    }

    /// Reset for a new round: all slots idle, special counters zero. The speed
    /// and team-mode configuration are deliberately kept.
    pub fn reset(&mut self) {
        self.slots = std::array::from_fn(|_| BonusSlot::default());
        self.anti_rocket_count = 0;
        self.anti_virus_count = 0;
    }

    pub fn set_speed(&mut self, speed: f64) {
        if speed > 0.0 {
            self.speed = speed;
        }
    }

    pub fn set_team_mode(&mut self, team_mode: bool) {
        self.team_mode = team_mode;
    }

    /// `DAT_0092d39c = players / 2`: maximum simultaneous special bonuses.
    pub fn special_cap(&self, settings: &Settings) -> i32 {
        (settings.active_count() / 2) as i32
    }

    /// Advance every active player's bonus slot.
    ///
    /// The caller must handle the returned events: this method applies mana,
    /// speed, anti-bonus and anti-virus effects directly, but it does **not**
    /// create fireball/bomb/digger/xonix entities.
    ///
    /// `grid` is accepted for callers that later want direct map carving in
    /// this module; the current implementation only emits spawn events.
    pub fn update(
        &mut self,
        worms: &mut [Worm],
        _grid: &mut Grid,
        settings: &Settings,
        rng: &mut DelphiRng,
        now: f64,
        dt: f64,
    ) -> Vec<BonusEvent> {
        let mut events = Vec::new();

        // Worm movement checks the expiry itself in the original. The port's
        // Worm::update does not, so expire here (one frame later than move).
        Self::tick_speed_bonuses(worms, now);

        if !settings.bonuses {
            return events;
        }

        let speed = if self.speed > 0.0 { self.speed } else { 50.0 };

        for slot_index in 0..MAX_BONUS_SLOTS {
            if !self.manual_only && !settings.players[slot_index].kind.is_active() {
                continue;
            }

            // Work on a local copy so `self` can be borrowed for type rolls and
            // effect helpers while the slot is being updated.
            let mut slot = self.slots[slot_index].clone();

            match slot.phase {
                BonusPhase::Waiting if self.manual_only => {}
                BonusPhase::Waiting => {
                    // `FUN_008a1894` state 0:
                    //   timer = 0.0 + Random(round(1500/speed)) / 10.0
                    let base = SPAWN_COOLDOWN_BASE / speed;
                    let range = (SPAWN_COOLDOWN_RANGE / speed).round().max(1.0) as u32;
                    slot.timer = base + rng.range(range) as f64 / 10.0;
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
                    let n = (slot.timer * 100.0).round() as i32;

                    if slot.phase == BonusPhase::Beam && n > ICON_VISIBLE_AT {
                        slot.phase = BonusPhase::BeamWithIcon;
                        // `FUN_008a1894` stores `now` in `0x908de8` here.
                        slot.icon_reveal_time = now;
                    }
                    if slot.phase == BonusPhase::BeamWithIcon {
                        slot.icon_frame = icon_frame_at(now, slot.icon_reveal_time);
                    }

                    if n < BEAM_END_AT {
                        slot.beam_frame = ((n / 3).clamp(0, 47)) as u8;
                    } else {
                        slot.phase = BonusPhase::Visible;
                        slot.timer = visible_duration(speed, rng);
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
                    // `FUN_008a1028`: frame = round((now - reveal) * 4) % 4.
                    // Deterministic 4 Hz, continuing through hidden blinks.
                    slot.icon_frame = icon_frame_at(now, slot.icon_reveal_time);
                    if slot.timer < 0.0 {
                        let next = slot.phase.next();
                        slot.phase = next;
                        if next == BonusPhase::Waiting {
                            self.decrement_special(slot.kind);
                        } else {
                            slot.timer = BLINK_BASE / speed;
                        }
                    }
                }
            }

            // Pickup test (states 3..=9 only). The original does not break
            // after a hit: every overlapping head/segment/worm in the same
            // frame receives the bonus.
            if slot.phase.is_pickable() {
                let hits = find_pickups(&slot, worms);
                if !hits.is_empty() {
                    let kind = slot.kind;
                    for (worm_pos, part) in hits {
                        let worm_index = worms[worm_pos].index;
                        events.push(BonusEvent::Pickup {
                            slot: slot_index,
                            kind,
                            worm: worm_index,
                            part,
                            sound: kind.pickup_sound(),
                        });
                        let mut effect_events =
                            self.apply_kind(kind, worm_pos, part, worms, rng, now);
                        events.append(&mut effect_events);
                    }
                    slot.phase = BonusPhase::Waiting;
                    slot.timer = 0.0;
                }
            }

            self.slots[slot_index] = slot;
        }

        events
    }

    /// Force a specific bonus into a slot, starting with the normal beam phase.
    ///
    /// This is intended for debugging/tests. It bypasses the cooldown and the
    /// special-bonus roll (so it does not increment the anti counters); picking
    /// up an anti-bonus afterwards still performs the normal pickup increment.
    pub fn spawn_forced(
        &mut self,
        slot_index: usize,
        kind: BonusType,
        x: i32,
        y: i32,
    ) -> Option<BonusEvent> {
        let slot = self.slots.get_mut(slot_index)?;
        slot.kind = kind;
        slot.x = x;
        slot.y = y;
        slot.phase = BonusPhase::Beam;
        slot.timer = 0.0;
        slot.icon_frame = 0;
        slot.icon_reveal_time = 0.0;
        slot.beam_frame = 0;
        Some(BonusEvent::Spawn {
            slot: slot_index,
            kind,
            x,
            y,
            sound: SPAWN_SOUND,
        })
    }

    /// Expire a worm's ×2/×0.5 speed bonus after five seconds.
    ///
    /// Public so `Game` can call it before moving worms if it wants the
    /// original one-frame-earlier expiry. `update` calls it as well.
    pub fn tick_speed_bonuses(worms: &mut [Worm], now: f64) {
        for worm in worms.iter_mut() {
            if worm.speed_bonus_active && now >= worm.speed_bonus_until {
                worm.speed_bonus_active = false;
                worm.speed_bonus_factor = 1.0;
            }
        }
    }

    fn spawn_slot(
        &mut self,
        slot_index: usize,
        slot: &mut BonusSlot,
        settings: &Settings,
        rng: &mut DelphiRng,
    ) -> BonusEvent {
        let rolled = BonusType::from_code(rng.range(11) as u8).unwrap_or(BonusType::Cherry);
        let kind = self.resolve_special_type(rolled, rng, self.special_cap(settings));
        let x = 30 + rng.range(0x224) as i32;
        let y = 30 + rng.range(0x15C) as i32;

        slot.kind = kind;
        slot.x = x;
        slot.y = y;
        slot.phase = BonusPhase::Beam;
        slot.timer = 0.0;
        slot.icon_frame = 0;
        slot.icon_reveal_time = 0.0;
        slot.beam_frame = 0;

        BonusEvent::Spawn {
            slot: slot_index,
            kind,
            x,
            y,
            sound: SPAWN_SOUND,
        }
    }

    /// Apply the `players / 2` special cap exactly as `FUN_008a1894` does.
    ///
    /// The counter is incremented *before* the cap test, and a rejected special
    /// type is replaced by `Random(9)` (types 0..=8). The increment is not
    /// rolled back; this is the original leak documented in the spec.
    fn resolve_special_type(
        &mut self,
        mut kind: BonusType,
        rng: &mut DelphiRng,
        cap: i32,
    ) -> BonusType {
        match kind {
            BonusType::AntiRocket => {
                self.anti_rocket_count += 1;
                if self.anti_rocket_count + self.anti_virus_count >= cap {
                    kind = BonusType::from_code(rng.range(9) as u8).unwrap_or(BonusType::Cherry);
                }
            }
            BonusType::AntiVirus => {
                self.anti_virus_count += 1;
                if self.anti_rocket_count + self.anti_virus_count >= cap {
                    kind = BonusType::from_code(rng.range(9) as u8).unwrap_or(BonusType::Cherry);
                }
            }
            _ => {}
        }
        kind
    }

    fn decrement_special(&mut self, kind: BonusType) {
        match kind {
            BonusType::AntiRocket => {
                self.anti_rocket_count = (self.anti_rocket_count - 1).max(0);
            }
            BonusType::AntiVirus => {
                self.anti_virus_count = (self.anti_virus_count - 1).max(0);
            }
            _ => {}
        }
    }

    /// Apply a picked-up bonus to `worms[picker_pos]` and return entity events.
    ///
    /// `part` comes from the pickup test; the fireball effect uses it to pick
    /// the matching enemy body point.
    fn apply_kind(
        &mut self,
        kind: BonusType,
        picker_pos: usize,
        part: BonusPart,
        worms: &mut [Worm],
        rng: &mut DelphiRng,
        now: f64,
    ) -> Vec<BonusEvent> {
        match kind {
            BonusType::Cherry => {
                if let Some(worm) = worms.get_mut(picker_pos) {
                    worm.gain_mana(40.0);
                }
                Vec::new()
            }
            BonusType::Heart => {
                if let Some(worm) = worms.get_mut(picker_pos) {
                    worm.gain_mana(80.0);
                }
                Vec::new()
            }
            BonusType::Poison => {
                if let Some(worm) = worms.get_mut(picker_pos) {
                    // Worm::gain_mana clamps the lower bound to 1.0, matching
                    // the code (`mana < 1.0 -> 1.0`), not the manual's 0.
                    worm.gain_mana(-80.0);
                }
                Vec::new()
            }
            BonusType::SpeedUp | BonusType::SlowDown => {
                if let Some(worm) = worms.get_mut(picker_pos) {
                    worm.speed_bonus_active = true;
                    worm.speed_bonus_factor = if kind == BonusType::SpeedUp { 2.0 } else { 0.5 };
                    worm.speed_bonus_until = now + SPEED_BONUS_DURATION;
                }
                Vec::new()
            }
            BonusType::AntiRocket => {
                if let Some(worm) = worms.get_mut(picker_pos) {
                    worm.anti_rocket = true;
                }
                // Second increment: the spawn roll already counted it when the
                // bonus was spawned normally.
                self.anti_rocket_count += 1;
                Vec::new()
            }
            BonusType::AntiVirus => {
                if let Some(worm) = worms.get_mut(picker_pos) {
                    worm.anti_virus = true;
                }
                self.anti_virus_count += 1;
                Vec::new()
            }
            BonusType::Fireball => fireball_events(worms, picker_pos, part, self.team_mode),
            BonusType::Bomb => bomb_events(worms, picker_pos, self.team_mode),
            BonusType::Digger => {
                let owner = match worms.get(picker_pos) {
                    Some(worm) => worm.index,
                    None => return Vec::new(),
                };
                // Original spawn: sprite x = -10, sprite y = Random(408)+56.
                // Entity-space y is the random 0..407 value.
                vec![BonusEvent::Digger {
                    owner,
                    x: -10.0,
                    y: rng.range(GRID_H as u32) as f64,
                }]
            }
            BonusType::Xonix => {
                // Original spawn: sprite x = 0, y = Random(408) used raw.
                vec![BonusEvent::Xonix {
                    x: 0.0,
                    y: rng.range(GRID_H as u32) as f64,
                }]
            }
        }
    }
}

/// Beam material name in the original `glmlmyst` library (`"00"`…`"47"`).
pub fn beam_material(frame: u8) -> String {
    format!("{:02}", frame.min(BEAM_FRAME_COUNT - 1))
}

/// Prepared-asset name for a beam frame (`"myst00"`…`"myst47"`).
pub fn beam_asset(frame: u8) -> String {
    format!("myst{:02}", frame.min(BEAM_FRAME_COUNT - 1))
}

/// The asymmetric pickup AABB from `FUN_008a1894`: 16 pixels wide and 16 pixels
/// tall, centred at `(slot_x - 1, slot_y + 1)`. Both edges are exclusive.
pub fn pickup_box_contains(slot_x: i32, slot_y: i32, x: f64, y: f64) -> bool {
    let x0 = slot_x as f64;
    let y0 = slot_y as f64;
    x > x0 - 9.0 && x < x0 + 7.0 && y > y0 - 7.0 && y < y0 + 9.0
}

/// The five original body segments (`+0x200`/`+0x208`/`+0x230`).
///
/// In the original these are the multiplier/reproducer branch agents, not the
/// visual trail. An inactive branch has no segment point, exactly like
/// `+0x200+i == 0`.
pub fn body_points(worm: &Worm) -> [Option<(f64, f64)>; 5] {
    let mut points = [None; 5];
    for (index, point) in points.iter_mut().enumerate() {
        if worm.branch_active[index] {
            *point = Some((worm.branch_x[index], worm.branch_y[index]));
        }
    }
    points
}

/// The five body-segment angles (`+0x258 + 8*i`), used by bombs.
pub fn body_angles(worm: &Worm) -> [Option<f64>; 5] {
    let mut angles = [None; 5];
    for (index, angle) in angles.iter_mut().enumerate() {
        if worm.branch_active[index] {
            *angle = Some(worm.branch_angle[index]);
        }
    }
    angles
}

fn visible_duration(speed: f64, rng: &mut DelphiRng) -> f64 {
    // `FUN_008a1894` states 2/3:
    //   750/speed + Random(round(2500/speed)) / 10
    let base = VISIBLE_BASE / speed;
    let range = (VISIBLE_RANDOM / speed).round().max(1.0) as u32;
    base + rng.range(range) as f64 / 10.0
}

/// `FUN_008a1028`: deterministic 4 Hz icon cycle, anchored at the reveal time.
fn icon_frame_at(now: f64, reveal_time: f64) -> u8 {
    (((now - reveal_time) * 4.0).round() as i64).rem_euclid(4) as u8
}

/// Every overlapping worm part, in the original order (worm, head, segments).
/// The original does not stop after the first hit.
fn find_pickups(slot: &BonusSlot, worms: &[Worm]) -> Vec<(usize, BonusPart)> {
    let mut hits = Vec::new();
    for (position, worm) in worms.iter().enumerate() {
        if !worm.active || !worm.alive {
            continue;
        }
        if pickup_box_contains(slot.x, slot.y, worm.x, worm.y) {
            hits.push((position, BonusPart::Head));
        }
        for (index, point) in body_points(worm).iter().enumerate() {
            if let Some((x, y)) = point {
                if pickup_box_contains(slot.x, slot.y, *x, *y) {
                    hits.push((position, BonusPart::Segment(index as u8)));
                }
            }
        }
    }
    hits
}

fn push_fireball(
    out: &mut Vec<BonusEvent>,
    owner: usize,
    origin: (f64, f64),
    target: (f64, f64),
    fallback_heading: f64,
) {
    let dx = target.0 - origin.0;
    let dy = target.1 - origin.1;
    let distance = (dx * dx + dy * dy).sqrt();
    let (dx, dy) = if distance > f64::EPSILON {
        (dx / distance, dy / distance)
    } else {
        let angle = fallback_heading.to_radians();
        (angle.cos(), angle.sin())
    };
    out.push(BonusEvent::Fireball {
        owner,
        x: origin.0,
        y: origin.1,
        dx,
        dy,
    });
}

fn picker_point(worm: &Worm, part: BonusPart) -> (f64, f64) {
    match part {
        BonusPart::Head => (worm.x, worm.y),
        BonusPart::Segment(index) => {
            let index = index as usize;
            if worm.branch_active.get(index).copied().unwrap_or(false) {
                (worm.branch_x[index], worm.branch_y[index])
            } else {
                (worm.x, worm.y)
            }
        }
    }
}

fn fireball_events(
    worms: &[Worm],
    picker_pos: usize,
    part: BonusPart,
    team_mode: bool,
) -> Vec<BonusEvent> {
    let Some(picker) = worms.get(picker_pos) else {
        return Vec::new();
    };
    let origin = picker_point(picker, part);
    let mut out = Vec::new();

    // `FUN_0089f610` type 1: one fireball per target head and per active
    // target segment, all fired from the collector's head/segment.
    for (enemy_pos, enemy) in worms.iter().enumerate() {
        if enemy_pos == picker_pos || !enemy.active || !enemy.alive {
            continue;
        }
        if team_mode && enemy.team == picker.team {
            continue;
        }
        push_fireball(&mut out, picker.index, origin, (enemy.x, enemy.y), picker.heading);
        for point in body_points(enemy).iter().flatten() {
            push_fireball(&mut out, picker.index, origin, *point, picker.heading);
        }
    }
    out
}

fn bomb_events(worms: &[Worm], picker_pos: usize, team_mode: bool) -> Vec<BonusEvent> {
    let Some(picker) = worms.get(picker_pos) else {
        return Vec::new();
    };
    let mut out = Vec::new();

    // `FUN_0089f610` type 2: head + each active segment, each advanced 100 px
    // along that part's own angle (`+0x40` for the head, `+0x258+j*8`).
    for (enemy_pos, enemy) in worms.iter().enumerate() {
        if enemy_pos == picker_pos || !enemy.active || !enemy.alive {
            continue;
        }
        if team_mode && enemy.team == picker.team {
            continue;
        }
        for (point, angle) in std::iter::once((Some((enemy.x, enemy.y)), Some(enemy.heading)))
            .chain(body_points(enemy).into_iter().zip(body_angles(enemy)))
        {
            let (Some((x, y)), Some(angle)) = (point, angle) else {
                continue;
            };
            let radians = angle.to_radians();
            out.push(BonusEvent::Bomb {
                target: enemy.index,
                x: x + radians.cos() * 100.0,
                y: y + radians.sin() * 100.0,
            });
        }
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::settings::{PlayerKind, PlayerSetup};

    fn test_worm(index: usize, x: f64, y: f64) -> Worm {
        let setup = PlayerSetup::new(PlayerKind::Human, 6, 0, 0, 0, 1);
        let mut worm = Worm::from_setup(index, &setup, 0);
        let mut grid = Grid::new();
        worm.spawn(&mut grid, x, y, 0.0);
        worm
    }

    fn visible_slot(system: &mut BonusSystem, kind: BonusType, x: i32, y: i32) {
        system.spawn_forced(0, kind, x, y).unwrap();
        system.slots[0].phase = BonusPhase::Visible;
        system.slots[0].timer = 10.0;
    }

    fn pickup(kind: BonusType, mana: f64) -> (BonusSystem, Worm, Vec<BonusEvent>) {
        let mut system = BonusSystem::new();
        let settings = Settings::default();
        let mut rng = DelphiRng::new(1);
        let mut grid = Grid::new();
        let mut worms = vec![test_worm(0, 100.0, 100.0)];
        worms[0].mana = mana;

        visible_slot(&mut system, kind, 100, 100);
        let events = system.update(&mut worms, &mut grid, &settings, &mut rng, 0.0, 0.0);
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
    }

    #[test]
    fn pickup_box_is_asymmetric_and_exclusive() {
        let (x0, y0) = (100, 100);

        assert!(pickup_box_contains(x0, y0, 100.0, 100.0));
        // x range is (91, 107); y range is (93, 109).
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
        let mut grid = Grid::new();

        // Head pickup: worm 1 at the slot centre, worm 0 is the slot owner.
        let mut system = BonusSystem::new();
        let mut worms = vec![test_worm(0, 500.0, 500.0), test_worm(1, 100.0, 100.0)];
        visible_slot(&mut system, BonusType::Cherry, 100, 100);
        let events = system.update(&mut worms, &mut grid, &settings, &mut rng, 0.0, 0.0);
        assert!(events.iter().any(|event| matches!(
            event,
            BonusEvent::Pickup {
                worm: 1,
                part: BonusPart::Head,
                ..
            }
        )));

        // Segment pickup: head is far away, active branch 2 is in the box.
        let mut system = BonusSystem::new();
        let mut worms = vec![test_worm(0, 500.0, 500.0), test_worm(1, 500.0, 500.0)];
        worms[1].branch_active[2] = true;
        worms[1].branch_x[2] = 100.0;
        worms[1].branch_y[2] = 100.0;
        visible_slot(&mut system, BonusType::Cherry, 100, 100);
        let events = system.update(&mut worms, &mut grid, &settings, &mut rng, 0.0, 0.0);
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
    fn mana_bonuses_add_and_poison_clamps_to_one() {
        let (_, worm, _) = pickup(BonusType::Cherry, 10.0);
        assert_eq!(worm.mana, 50.0);

        let (_, worm, _) = pickup(BonusType::Heart, 10.0);
        assert_eq!(worm.mana, 90.0);

        let (_, worm, _) = pickup(BonusType::Poison, 100.0);
        assert_eq!(worm.mana, 20.0);

        let (_, worm, _) = pickup(BonusType::Poison, 10.0);
        assert_eq!(worm.mana, 1.0);
    }

    #[test]
    fn speed_bonus_sets_factor_and_expires_after_five_seconds() {
        let (mut system, worm, _) = pickup(BonusType::SpeedUp, 50.0);
        assert!(worm.speed_bonus_active);
        assert_eq!(worm.speed_bonus_factor, 2.0);
        assert_eq!(worm.speed_bonus_until, 5.0);

        let mut worms = vec![worm];
        BonusSystem::tick_speed_bonuses(&mut worms, 4.9);
        assert!(worms[0].speed_bonus_active);
        BonusSystem::tick_speed_bonuses(&mut worms, 5.0);
        assert!(!worms[0].speed_bonus_active);
        assert_eq!(worms[0].speed_bonus_factor, 1.0);

        let (_, worm, _) = pickup(BonusType::SlowDown, 50.0);
        assert!(worm.speed_bonus_active);
        assert_eq!(worm.speed_bonus_factor, 0.5);

        // Keep the system alive to make the intent explicit: pickup() owns the
        // system, so this test also covers that the bonus does not leak state.
        system.reset();
        assert_eq!(system.slots[0].phase, BonusPhase::Waiting);
    }

    #[test]
    fn anti_bonus_cap_rejects_specials_after_the_limit() {
        let mut system = BonusSystem::new();
        let mut rng = DelphiRng::new(7);

        // players / 2 = 2.
        let first = system.resolve_special_type(BonusType::AntiRocket, &mut rng, 2);
        assert_eq!(first, BonusType::AntiRocket);
        assert_eq!(system.anti_rocket_count, 1);
        assert_eq!(system.anti_virus_count, 0);

        // The increment happens before the cap check, so the second special is
        // rerolled to 0..=8 and its counter still increases.
        let second = system.resolve_special_type(BonusType::AntiVirus, &mut rng, 2);
        assert!(second.code() < 9);
        assert_eq!(system.anti_rocket_count, 1);
        assert_eq!(system.anti_virus_count, 1);

        let third = system.resolve_special_type(BonusType::AntiRocket, &mut rng, 2);
        assert!(third.code() < 9);
        assert_eq!(system.anti_rocket_count, 2);
        assert_eq!(system.anti_virus_count, 1);
    }

    #[test]
    fn natural_despawn_releases_a_special_slot() {
        let settings = Settings::default();
        let mut rng = DelphiRng::new(9);
        let mut grid = Grid::new();
        let mut worms = vec![test_worm(0, 500.0, 500.0)];

        let mut system = BonusSystem::new();
        system.anti_rocket_count = 1;
        system.slots[0].kind = BonusType::AntiRocket;
        system.slots[0].phase = BonusPhase::Final;
        system.slots[0].timer = 0.0;

        system.update(&mut worms, &mut grid, &settings, &mut rng, 0.0, 0.016);
        assert_eq!(system.slots[0].phase, BonusPhase::Waiting);
        assert_eq!(system.anti_rocket_count, 0);
    }

    #[test]
    fn spawn_cooldown_is_armed_then_spawns_after_expiry() {
        let settings = Settings::default();
        let mut system = BonusSystem::new();
        system.set_speed(50.0);
        let mut rng = DelphiRng::new(11);
        let mut grid = Grid::new();
        let mut worms = vec![test_worm(0, 500.0, 500.0), test_worm(1, 100.0, 100.0)];

        // State 0 arms the cooldown but must not spawn in the same frame.
        let events = system.update(&mut worms, &mut grid, &settings, &mut rng, 0.0, 0.016);
        assert!(events.is_empty());
        assert_eq!(system.slots[0].phase, BonusPhase::Cooldown);
        assert!((0.0..3.0).contains(&system.slots[0].timer));

        // A small tick below the rolled timer keeps the slot in cooldown.
        let small = (system.slots[0].timer * 0.5).min(0.01);
        let events = system.update(&mut worms, &mut grid, &settings, &mut rng, 0.0, small);
        assert!(events.is_empty());
        assert_eq!(system.slots[0].phase, BonusPhase::Cooldown);

        // Expire the remaining timer in one update.
        let remaining = system.slots[0].timer;
        let events = system.update(
            &mut worms,
            &mut grid,
            &settings,
            &mut rng,
            0.0,
            remaining + 0.01,
        );
        let spawn = events
            .iter()
            .find(|event| matches!(event, BonusEvent::Spawn { slot: 0, .. }))
            .expect("slot 0 should spawn after its cooldown");
        if let BonusEvent::Spawn { kind, x, y, .. } = spawn {
            assert!((0..=10).contains(&kind.code()));
            assert!((30..=577).contains(x));
            assert!((30..=377).contains(y));
        }
    }

    #[test]
    fn every_bonus_type_can_be_picked_up_without_panicking() {
        for kind in BonusType::ALL {
            let settings = Settings::default();
            let mut system = BonusSystem::new();
            let mut rng = DelphiRng::new(17);
            let mut grid = Grid::new();
            let mut worms = vec![
                test_worm(0, 100.0, 100.0),
                test_worm(1, 300.0, 300.0),
            ];
            visible_slot(&mut system, kind, 100, 100);
            let events = system.update(&mut worms, &mut grid, &settings, &mut rng, 0.0, 0.0);
            assert!(
                events.iter().any(|event| matches!(
                    event,
                    BonusEvent::Pickup { kind: picked, .. } if *picked == kind
                )),
                "bonus {kind:?} did not produce a Pickup event"
            );
            assert!((1.0..=200.0).contains(&worms[0].mana));
        }
    }

    #[test]
    fn fireball_and_bomb_events_target_every_enemy() {
        let settings = Settings::default();
        let mut rng = DelphiRng::new(13);
        let mut grid = Grid::new();
        let mut worms = vec![
            test_worm(0, 10.0, 10.0),
            test_worm(1, 100.0, 10.0),
            test_worm(2, 10.0, 100.0),
        ];
        // Make the second enemy face down so the bomb offset is unambiguous.
        worms[2].heading = 90.0;

        let mut system = BonusSystem::new();
        visible_slot(&mut system, BonusType::Fireball, 10, 10);
        let events = system.update(&mut worms, &mut grid, &settings, &mut rng, 0.0, 0.0);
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
        let events = system.update(&mut worms, &mut grid, &settings, &mut rng, 0.0, 0.0);
        let bombs: Vec<_> = events
            .iter()
            .filter_map(|event| match event {
                BonusEvent::Bomb { target, x, y } => Some((*target, *x, *y)),
                _ => None,
            })
            .collect();
        assert_eq!(bombs.len(), 2);
        assert!(bombs.iter().any(|(target, x, y)| *target == 1
            && (*x - 200.0).abs() < 1e-9
            && (*y - 10.0).abs() < 1e-9));
        assert!(bombs.iter().any(|(target, x, y)| *target == 2
            && (*x - 10.0).abs() < 1e-9
            && (*y - 200.0).abs() < 1e-9));
    }
}
