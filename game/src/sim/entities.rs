//! World entities: projectiles, area effects, bombs and viruses.
//!
//! This module is the Rust counterpart of the per-worm effect sections of
//! `FUN_008b42cc` (atomic bomb, rocket, killer fireball, shooter, viruses,
//! lasers, death sprite) plus the four global effect lists updated after it:
//! bonus fireballs (`FUN_008bd87c`), diggers (`FUN_008bdd54`), xonix
//! (`FUN_008be250`) and bombs (`FUN_008be488`).
//!
//! It is deliberately self-contained: it does not know about `Game`, bonus
//! slots or the renderer. All state lives in [`Entities`]; one frame is
//! advanced with [`Entities::update`], which receives a mutable
//! [`EntityContext`] so the caller never needs two mutable borrows of `Game`.
//!
//! # Coordinate conventions
//!
//! * Entity positions are in *entity space* (the worm head coordinate space,
//!   x right, y down). The sprite transform is `sprite = entity + (16, 56)`.
//! * The only exception is [`Xonix::y`], which is the raw scanline (sprite Y
//!   without the `+56` offset), exactly like the original.
//! * `Worm.x/Worm.y` is the head after the worm's movement step for this
//!   frame, i.e. the original `+0x30/+0x38` "next head" while entities update.
//!
//! # Frame order
//!
//! [`Entities::update`] runs the sections in the original order:
//! atomic bombs → rockets → killer fireballs → shooter volleys/bullets →
//! viruses → lasers → death sprites → bonus fireballs → diggers → xonix →
//! bombs.
//!
//! # Known simplification
//!
//! The original worms have five movable body segments (`+0x200…`, jobs 8/13).
//! [`Worm`] in this port does not model them. Every projectile therefore only
//! tests/aims at the worm head; [`worm_points`] is the single place to add
//! them, and [`kill_worm`] is where a multiplier/reproducer would lose a
//! segment (`FUN_0089e340`) instead of dying. This is the only behavioural gap.
//!
//! # Sounds
//!
//! Spawns and one-shot events append [`SoundEvent`]s. The game should drain
//! them with [`Entities::take_sounds`] after each update and play them. The
//! event coordinates are entity coordinates; add `(16, 56)` if the audio
//! backend expects GLScene sprite coordinates.
//!
//! Mana is **not** deducted by this module. As in the original, the job code
//! pays first (with the `mana > 1.0` quirk) and then calls the matching
//! `spawn_*` method; query helpers such as
//! [`Entities::killer_fireball_active`] implement the "already active" gates.

use std::f64::consts::PI;

use crate::sim::grid::{Grid, EMPTY, GRID_H, GRID_W};
use crate::sim::rng::DelphiRng;
use crate::sim::worm::Worm;

/// Map value written by the xonix line (`0x0C` in the original). The renderer
/// uses worm slot 12's trail colour for this value.
/// Port extension: players now occupy `0..=13`, so the xonix wall moves from
/// the original value 12 to 15. `0xFF` remains empty.
pub const XONIX_CELL: u8 = 15;

/// Number of player worms supported by the per-worm flag arrays.
pub const MAX_ENTITY_WORMS: usize = crate::sim::MAX_PLAYERS;

// --- sound names -----------------------------------------------------------

pub const SOUND_FIREBALL: &str = "fireball.mp3";
pub const SOUND_LASER: &str = "laser.mp3";
pub const SOUND_ROCKET: &str = "rocket.mp3";
pub const SOUND_ROCKET_BOOM: &str = "rocketboom.mp3";
pub const SOUND_ATOM_ALARM: &str = "atomicalarm.mp3";
pub const SOUND_ATOM_BOOM: &str = "atomovka.mp3";
pub const SOUND_SHOOTER: &str = "gulomet.mp3";
pub const SOUND_DIGGER: &str = "digger.mp3";
pub const SOUND_XONIX: &str = "xonix.mp3";
pub const SOUND_BOMB: &str = "bomb.mp3";
pub const SOUND_DEATH: &str = "death.mp3";

// --- simulation constants --------------------------------------------------

/// Killer fireball: 150 px/s at speed 50 (`3 * speed`).
pub const KILLER_FIREBALL_PX_PER_S_AT_50: f64 = 150.0;
/// Killer fireball animation: one sprite frame per `5.0 / speed` seconds.
pub const KILLER_FIREBALL_FRAME_BASE: f64 = 5.0;
pub const KILLER_FIREBALL_KILL_RADIUS: f64 = 7.0;
/// Bonus fireball list: 70 px/s at speed 50.
pub const BONUS_FIREBALL_PX_PER_S_AT_50: f64 = 70.0;
pub const BONUS_FIREBALL_KILL_RADIUS: f64 = 7.0;

/// Shooter bullet: 110 px/s at speed 50 (`2.2 * speed`).
pub const BULLET_PX_PER_S_AT_50: f64 = 110.0;
pub const BULLET_KILL_RADIUS: f64 = 5.0;
/// Time between shots of one volley: `11.5 / speed` seconds.
pub const SHOOTER_VOLLEY_INTERVAL: f64 = 11.5;
pub const SHOOTER_VOLLEY_SHOTS: usize = 7;

/// Digger: 30 px/s at speed 50 (`0.6 * speed`).
pub const DIGGER_PX_PER_S_AT_50: f64 = 30.0;
pub const DIGGER_KILL_RADIUS: f64 = 8.0;
/// Digger sprite x starts at `-10`, i.e. entity x `-26`.
pub const DIGGER_SPAWN_X: f64 = -26.0;
/// Digger is deleted when sprite x > 660, i.e. entity x > 644.
pub const DIGGER_DELETE_X: f64 = 644.0;

/// Xonix: 30 px/s at speed 50 (`0.6 * speed`), deleted at sprite x > 640.
pub const XONIX_PX_PER_S_AT_50: f64 = 30.0;
pub const XONIX_DELETE_X: f64 = 640.0;

/// Virus kill radius and carve half-size (11x11).
pub const VIRUS_KILL_RADIUS: f64 = 6.0;
pub const ENTITY_CARVE_HALF: i32 = 5;

/// Laser: 100 px/s at speed 50 (`2 * speed`).
pub const LASER_PX_PER_S_AT_50: f64 = 100.0;
pub const LASER_FRAME_BASE: f64 = 5.0;
pub const LASER_KILL_HALF: f64 = 4.0;

/// Rocket: aim point 80 px/s, rocket 40 px/s at speed 50.
pub const ROCKET_AIM_PX_PER_S_AT_50: f64 = 80.0;
pub const ROCKET_PX_PER_S_AT_50: f64 = 40.0;
pub const ROCKET_KILL_RADIUS: f64 = 7.0;
pub const ROCKET_TARGET_RADIUS: f64 = 2.0;
pub const ROCKET_FRAME_BASE: f64 = 2.5;
/// Explosion frame time is *not* speed-scaled.
pub const ROCKET_EXPLOSION_FRAME_TIME: f64 = 0.03;
pub const ROCKET_EXPLOSION_LAST_FRAME: u8 = 24;

/// Atomic bomb: target animation 12/speed, cloud animation 2.5/speed.
pub const ATOMIC_TARGET_FRAME_BASE: f64 = 12.0;
pub const ATOMIC_CLOUD_FRAME_BASE: f64 = 2.5;
pub const ATOMIC_RADIUS: f64 = 50.0;
/// The cloud sprite is drawn 32 px higher; the damage position is unchanged.
pub const ATOMIC_CLOUD_SPRITE_DY: f64 = -32.0;
/// Port correction requested by the user: the cloud art sits slightly left
/// of the crater. Damage/carve still use the unshifted `Atomic::x`.
pub const ATOMIC_CLOUD_SPRITE_DX: f64 = 8.0;

/// Bomb: fuse `100 / speed` s, explosion 0.5 s, five 17x17 squares.
pub const BOMB_FUSE_BASE: f64 = 100.0;
pub const BOMB_EXPLOSION_TIME: f64 = 0.5;
pub const BOMB_BLAST_OFFSET: i32 = 16;
pub const BOMB_BLAST_HALF: i32 = 8;
pub const BOMB_KILL_RADIUS: f64 = 7.0;
pub const BOMB_SOUND_COOLDOWN: f64 = 0.3;

/// Death ("rip") sprite lifetime and motion (`3 px/s`, shrink `8 / s`).
pub const RIP_LIFETIME: f64 = 1.0;
pub const RIP_SPEED: f64 = 3.0;

const VIRUS_SLOTS: usize = 65;

/// A sound request produced by a spawn or a one-shot event.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct SoundEvent {
    pub name: &'static str,
    /// Entity-space x of the event (add 16 for GLScene sprite space).
    pub x: f64,
    /// Entity-space y of the event (add 56 for GLScene sprite space).
    pub y: f64,
}

impl SoundEvent {
    pub const fn new(name: &'static str, x: f64, y: f64) -> Self {
        Self { name, x, y }
    }
}

/// The simulation state an entity update needs.
///
/// Construct it per frame; it borrows the three `Game` fields mutably and
/// copies the frame time, so `Game` itself is never borrowed twice.
pub struct EntityContext<'a> {
    pub grid: &'a mut Grid,
    pub worms: &'a mut [Worm],
    pub rng: &'a mut DelphiRng,
    /// Absolute frame time in seconds. Used by the global bomb sound cooldown.
    pub now: f64,
}

impl EntityContext<'_> {
    /// Global speed in px/s. The game copies the speed setting into every
    /// active worm (`Worm::speed`); fall back to 50 when no worm is active.
    pub fn speed(&self) -> f64 {
        self.worms
            .iter()
            .find(|w| w.active || w.alive)
            .map(|w| w.speed)
            .unwrap_or(50.0)
    }
}

// ===========================================================================
// Entity states
// ===========================================================================

/// Job 6 killer fireball (one per worm).
///
/// Sprite: material `"shot"`, size `16 + 2*frame` (16/18/20). Rotation is the
/// constant spawn angle.
#[derive(Debug, Clone)]
pub struct KillerFireball {
    pub owner: usize,
    pub x: f64,
    pub y: f64,
    /// Constant flight angle in degrees.
    pub angle: f64,
    pub timer: f64,
    /// Animation frame 0..=1 (`frame == 2` is reset to 0 in the same tick).
    pub frame: u8,
    pub finished: bool,
}

impl KillerFireball {
    pub fn size(&self) -> f64 {
        16.0 + 2.0 * self.frame as f64
    }

    pub fn material(&self) -> &'static str {
        "shot"
    }
}

/// Bonus fireball from the Fireball pickup (`FUN_008bd87c`).
///
/// `vx/vy` are direction components, not px/s: the original moves by
/// `vx * 70 * dt * speed / 50`.
#[derive(Debug, Clone)]
pub struct BonusFireball {
    pub owner: usize,
    pub x: f64,
    pub y: f64,
    pub vx: f64,
    pub vy: f64,
    /// Random 0..360, re-rolled every frame (`sprite.rotation = Random(360)`).
    pub rotation: f64,
    pub finished: bool,
}

impl BonusFireball {
    pub fn material(&self) -> &'static str {
        "fire_ball"
    }

    pub fn size(&self) -> f64 {
        16.0
    }
}

/// One shooter bullet. The original keeps 7 per worm and cannot start a new
/// volley while any is active.
#[derive(Debug, Clone)]
pub struct ShooterBullet {
    pub owner: usize,
    pub x: f64,
    pub y: f64,
    /// Flight angle in degrees (constant).
    pub angle: f64,
    pub finished: bool,
}

impl ShooterBullet {
    pub fn material(&self) -> &'static str {
        "tripple"
    }

    pub fn size(&self) -> f64 {
        10.0
    }
}

/// Pending shots of the current shooter volley. The first shot is created by
/// [`Entities::spawn_shooter_volley`]; the remaining six are released by
/// [`Entities::update`] using the worm's *current* heading.
#[derive(Debug, Clone)]
pub struct ShooterVolley {
    pub owner: usize,
    /// Shots still to be fired.
    pub remaining: usize,
    /// Accumulated `dt * speed`; one shot every 11.5 units.
    pub accumulator: f64,
}

/// One laser beam tip in entity coordinates.
#[derive(Debug, Clone, Copy)]
pub struct LaserBeam {
    pub x: f64,
    pub y: f64,
}

/// Job 7 laser: four beams in the order right, left, down, up.
///
/// The original stores sprite positions; converting to entity coordinates
/// makes the carve/kill equations much simpler (`sprite = entity + (16,56)`).
#[derive(Debug, Clone)]
pub struct Laser {
    pub owner: usize,
    pub beams: [LaserBeam; 4],
    pub timer: f64,
    /// Animation frame 0..=1; thickness is `12 + 2*frame` (never 16).
    pub frame: u8,
    pub finished: bool,
}

impl Laser {
    pub fn thickness(&self) -> f64 {
        12.0 + 2.0 * self.frame as f64
    }

    /// Beam 0/1 are horizontal (`laserh`), 2/3 vertical (`laserv`).
    pub fn material(index: usize) -> &'static str {
        if index < 2 {
            "laserh"
        } else {
            "laserv"
        }
    }
}

/// Job 11 rocket. `frame` is the flight frame 0..=3 while flying and the
/// explosion frame 0..=24 while exploding.
#[derive(Debug, Clone)]
pub struct Rocket {
    pub owner: usize,
    pub x: f64,
    pub y: f64,
    /// Aim point (moves toward the target at twice the rocket speed).
    pub aim_x: f64,
    pub aim_y: f64,
    /// Current nearest enemy point (head; segments are not modelled).
    pub target_x: f64,
    pub target_y: f64,
    /// GLScene rotation in degrees, recomputed every flight frame.
    pub rotation: f64,
    pub timer: f64,
    pub frame: u8,
    pub exploding: bool,
    pub finished: bool,
}

impl Rocket {
    pub fn material(&self) -> String {
        if self.exploding {
            format!("{:03}", self.frame)
        } else {
            ROCKET_FLIGHT_MATERIALS[(self.frame as usize) & 3].to_string()
        }
    }

    /// 24x24 while flying (reset in `0089e368`), 32x32 for the explosion
    /// (`008b42cc`).
    pub fn sprite_size(&self) -> f64 {
        if self.exploding {
            32.0
        } else {
            24.0
        }
    }
}

const ROCKET_FLIGHT_MATERIALS: [&str; 4] = ["rocket1", "rocket2", "rocket3", "rocket2"];

/// Job 12 atomic bomb. `frame >= 200` is the target/alarm phase; after the
/// single detonation tick it is a cloud frame 1..=99 (odd numbers).
#[derive(Debug, Clone)]
pub struct Atomic {
    pub owner: usize,
    /// Damage/carve centre. Never shifted by the visual cloud offset.
    pub x: f64,
    pub y: f64,
    pub frame: i32,
    pub timer: f64,
    /// Added to the drawn sprite Y (`-32` once the cloud starts).
    pub sprite_dy: f64,
    pub finished: bool,
}

impl Atomic {
    pub fn detonated(&self) -> bool {
        self.frame < 200
    }

    pub fn material(&self) -> String {
        if self.detonated() {
            format!("atomic{:03}", self.frame)
        } else {
            "target".to_string()
        }
    }

    /// Target sprite 48x48, cloud sprite 128x192.
    pub fn sprite_width(&self) -> f64 {
        if self.detonated() {
            128.0
        } else {
            48.0
        }
    }

    pub fn sprite_height(&self) -> f64 {
        if self.detonated() {
            192.0
        } else {
            48.0
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum BombState {
    /// Fuse burning; material `s_bomb_1..3`.
    Fuse,
    /// Blast; material `x_bomb_1..4`; damage/carve every frame.
    Blast,
}

/// Bomb planted by the Bomb attack bonus (`FUN_008be488`).
#[derive(Debug, Clone)]
pub struct Bomb {
    pub x: f64,
    pub y: f64,
    pub state: BombState,
    /// `round((now - start_time) * rate) mod 4`; rate is 8 Hz during the fuse
    /// and 7 Hz during the blast (`008be488` disassembly `0x8be5b4`,
    /// `0x8be834`). It is deterministic, not random.
    pub frame: u8,
    /// `+0x58`: creation time; reset to `now` when the blast starts.
    pub start_time: f64,
    pub timer: f64,
    /// The original compares absolute `now - start_time`; the spawn frame
    /// therefore contributes zero fuse time. The first update only marks the
    /// bomb as started, matching that.
    pub started: bool,
    pub finished: bool,
}

impl Bomb {
    pub fn material(&self) -> &'static str {
        match self.state {
            BombState::Fuse => {
                ["s_bomb_1", "s_bomb_2", "s_bomb_3", "s_bomb_2"][(self.frame as usize) & 3]
            }
            BombState::Blast => {
                ["x_bomb_1", "x_bomb_2", "x_bomb_3", "x_bomb_4"][(self.frame as usize) & 3]
            }
        }
    }

    pub fn sprite_size(&self) -> f64 {
        48.0
    }
}

/// Digger from the Digger bonus (`FUN_008bdd54`). Moves only in +x.
#[derive(Debug, Clone)]
pub struct Digger {
    /// Collector of the bonus; a digger cannot hurt its owner.
    pub owner: usize,
    pub x: f64,
    pub y: f64,
    /// `+0x58` creation time: set on the first update (same frame as spawn).
    pub start_time: Option<f64>,
    /// `round((now - start_time) * 8) mod 4`
    /// (material `digger1..3`, 2 repeats).
    pub frame: u8,
    pub finished: bool,
}

impl Digger {
    pub fn material(&self) -> &'static str {
        ["digger1", "digger2", "digger3", "digger2"][(self.frame as usize) & 3]
    }

    pub fn sprite_size(&self) -> f64 {
        30.0
    }
}

/// Xonix from the Xonix bonus (`FUN_008be250`).
///
/// `x` is the entity-space X; `y` is the **raw** sprite Y (0..407) drawn
/// without the usual `+56` offset. The entity paints a 1-px line of map value
/// [`XONIX_CELL`] from the previous to the new X.
#[derive(Debug, Clone)]
pub struct Xonix {
    pub x: f64,
    pub y: f64,
    pub finished: bool,
}

impl Xonix {
    pub fn material(&self) -> &'static str {
        // `FUN_0089f610` case 8 reuses the first bonus icon frame.
        "b_xonix_1"
    }

    pub fn sprite_size(&self) -> f64 {
        16.0
    }
}

/// One virus (jobs 9/20). Viruses are long-lived; they only deactivate when
/// the edge-circulation state-4 condition is met.
#[derive(Debug, Clone)]
pub struct Virus {
    pub owner: usize,
    /// Slot 0..=63 in the owner's virus array.
    pub slot: u8,
    pub x: f64,
    pub y: f64,
    /// Position-biased random-walk base velocities (`+0xc84/+0xd88`).
    pub base_vx: i32,
    pub base_vy: i32,
    /// 0 = free random walk, 1..=4 = edge circulation state.
    pub edge_state: u8,
    pub timer: f64,
    /// Animation interval, 0.02..=0.06 s at spawn.
    pub interval: f64,
    /// Animation frame 0..=15.
    pub frame: u8,
    pub finished: bool,
}

impl Virus {
    /// Material suffix letter for a worm index: 0 -> `a`, 1 -> `b`, …
    pub fn suffix(owner: usize) -> char {
        (b'a' + (owner % 12) as u8) as char
    }

    /// Map an animation frame 0..=15 to the sprite frame 1..=9.
    pub fn sprite_frame(frame: u8) -> u8 {
        match frame & 0x0f {
            0 | 8 => 1,
            1 | 7 => 2,
            2 | 6 => 3,
            3 | 5 => 4,
            4 => 5,
            9 | 15 => 6,
            10 | 14 => 7,
            11 | 13 => 8,
            12 => 9,
            _ => 1,
        }
    }

    /// e.g. `"virus1a"`.
    pub fn material(&self) -> String {
        format!(
            "virus{}{}",
            Self::sprite_frame(self.frame),
            Self::suffix(self.owner)
        )
    }

    pub fn sprite_size(&self) -> f64 {
        12.0
    }
}

/// Death "rip" tombstone (`FUN_008b94dd`). Stored in entity coordinates; the
/// sprite is drawn at `(x + 16, y + 56)`, material `"rip"`.
#[derive(Debug, Clone)]
pub struct Rip {
    pub owner: usize,
    pub x: f64,
    pub y: f64,
    /// Worm heading at death, in degrees.
    pub heading: f64,
    pub timer: f64,
    pub visible: bool,
    pub width: f64,
    pub height: f64,
}

impl Rip {
    pub fn new(owner: usize, x: f64, y: f64, heading: f64) -> Self {
        Self {
            owner,
            x,
            y,
            heading,
            timer: 0.0,
            visible: true,
            width: 16.0,
            height: 16.0,
        }
    }

    pub fn material(&self) -> &'static str {
        "rip"
    }
}

// ===========================================================================
// Entities container
// ===========================================================================

/// All non-worm simulation state.
///
/// Every list is public so renderers can read it without a second API. Lists
/// only contain live entries between updates; entries that expire are removed
/// at the end of the update that expires them.
#[derive(Debug, Clone)]
pub struct Entities {
    /// Job 6 killer fireballs (at most one per owner).
    pub killer_fireballs: Vec<KillerFireball>,
    /// Fireball-bonus projectiles.
    pub fireballs: Vec<BonusFireball>,
    /// Shooter bullets.
    pub bullets: Vec<ShooterBullet>,
    /// Pending shooter volleys (the first shot is already in `bullets`).
    pub shooter_volleys: Vec<ShooterVolley>,
    /// Job 7 lasers (at most one set per owner).
    pub lasers: Vec<Laser>,
    /// Job 11 rockets (at most one per owner).
    pub rockets: Vec<Rocket>,
    /// Job 12 atomic bombs (at most one per owner).
    pub atomics: Vec<Atomic>,
    /// Bomb-bonus bombs.
    pub bombs: Vec<Bomb>,
    /// Digger-bonus diggers.
    pub diggers: Vec<Digger>,
    /// Xonix-bonus xonix walls.
    pub xonixes: Vec<Xonix>,
    /// Viruses of all owners (max 64 per owner).
    pub viruses: Vec<Virus>,
    /// Death sprites.
    pub rips: Vec<Rip>,

    /// `+0xed4` per worm: virus controller has spawned its swarm.
    pub virus_swarm: [bool; MAX_ENTITY_WORMS],
    /// `+0xed5` per worm: virus follow flag. Homing works when
    /// `virus_swarm && !virus_follow`.
    pub virus_follow: [bool; MAX_ENTITY_WORMS],

    sounds: Vec<SoundEvent>,
    bomb_sound_armed: bool,
    bomb_sound_end: f64,
}

impl Entities {
    pub fn new() -> Self {
        Self {
            killer_fireballs: Vec::new(),
            fireballs: Vec::new(),
            bullets: Vec::new(),
            shooter_volleys: Vec::new(),
            lasers: Vec::new(),
            rockets: Vec::new(),
            atomics: Vec::new(),
            bombs: Vec::new(),
            diggers: Vec::new(),
            xonixes: Vec::new(),
            viruses: Vec::new(),
            rips: Vec::new(),
            virus_swarm: [false; MAX_ENTITY_WORMS],
            virus_follow: [false; MAX_ENTITY_WORMS],
            sounds: Vec::new(),
            bomb_sound_armed: true,
            bomb_sound_end: 0.0,
        }
    }

    /// Round-start reset: clears every entity, virus flag and sound queue and
    /// re-arms the bomb sound cooldown (the original sets `DAT_0092d144 = 1`).
    pub fn reset(&mut self) {
        self.killer_fireballs.clear();
        self.fireballs.clear();
        self.bullets.clear();
        self.shooter_volleys.clear();
        self.lasers.clear();
        self.rockets.clear();
        self.atomics.clear();
        self.bombs.clear();
        self.diggers.clear();
        self.xonixes.clear();
        self.viruses.clear();
        self.rips.clear();
        self.virus_swarm = [false; MAX_ENTITY_WORMS];
        self.virus_follow = [false; MAX_ENTITY_WORMS];
        self.sounds.clear();
        self.bomb_sound_armed = true;
        self.bomb_sound_end = 0.0;
    }

    /// Take and clear all sound events accumulated since the last call.
    pub fn take_sounds(&mut self) -> Vec<SoundEvent> {
        std::mem::take(&mut self.sounds)
    }

    pub fn sounds(&self) -> &[SoundEvent] {
        &self.sounds
    }

    // -----------------------------------------------------------------------
    // Queries used by the ability/job code before paying mana
    // -----------------------------------------------------------------------

    pub fn killer_fireball_active(&self, owner: usize) -> bool {
        self.killer_fireballs.iter().any(|f| f.owner == owner)
    }

    pub fn laser_active(&self, owner: usize) -> bool {
        self.lasers.iter().any(|l| l.owner == owner)
    }

    pub fn rocket_active(&self, owner: usize) -> bool {
        self.rockets.iter().any(|r| r.owner == owner)
    }

    pub fn atomic_active(&self, owner: usize) -> bool {
        self.atomics.iter().any(|a| a.owner == owner)
    }

    /// True while the owner has a pending volley or any bullet in flight.
    pub fn shooter_active(&self, owner: usize) -> bool {
        self.bullets.iter().any(|b| b.owner == owner)
            || self.shooter_volleys.iter().any(|v| v.owner == owner)
    }

    /// `+0xed4 != 0 && +0xed5 == 0`: the swarm exists and follow mode is off,
    /// so the viruses home towards the owner's head.
    pub fn virus_homing_active(&self, owner: usize) -> bool {
        owner < MAX_ENTITY_WORMS && self.virus_swarm[owner] && !self.virus_follow[owner]
    }

    // -----------------------------------------------------------------------
    // Spawns
    // -----------------------------------------------------------------------

    /// Job 6 killer fireball at `(x, y)` flying towards `angle` (degrees).
    ///
    /// Returns `false` if this owner already has an active fireball
    /// (`worm + 0x90 != 0`), matching the original "one fireball at a time".
    pub fn spawn_fireball(&mut self, owner: usize, x: f64, y: f64, angle: f64) -> bool {
        if self.killer_fireballs.iter().any(|f| f.owner == owner) {
            return false;
        }
        self.sounds.push(SoundEvent::new(SOUND_FIREBALL, x, y));
        self.killer_fireballs.push(KillerFireball {
            owner,
            x,
            y,
            angle,
            timer: 0.0,
            frame: 0,
            finished: false,
        });
        true
    }

    /// One bonus fireball with direction components `(vx, vy)` (need not be
    /// normalised; the original stores a direction, not a speed).
    pub fn spawn_bonus_fireball(&mut self, owner: usize, x: f64, y: f64, vx: f64, vy: f64) {
        self.fireballs.push(BonusFireball {
            owner,
            x,
            y,
            vx,
            vy,
            rotation: 0.0,
            finished: false,
        });
    }

    /// Convenience for the bonus: fire from `from` towards `to`.
    pub fn spawn_bonus_fireball_towards(
        &mut self,
        owner: usize,
        from_x: f64,
        from_y: f64,
        to_x: f64,
        to_y: f64,
    ) {
        let dx = to_x - from_x;
        let dy = to_y - from_y;
        let len = (dx * dx + dy * dy).sqrt();
        let (vx, vy) = if len > 0.0 {
            (dx / len, dy / len)
        } else {
            (1.0, 0.0)
        };
        self.spawn_bonus_fireball(owner, from_x, from_y, vx, vy);
    }

    /// Job 7 laser. `(x, y)` is the worm head in entity space. Returns `false`
    /// if this owner already has an active laser.
    pub fn spawn_laser(&mut self, owner: usize, x: f64, y: f64) -> bool {
        if self.lasers.iter().any(|l| l.owner == owner) {
            return false;
        }
        self.sounds.push(SoundEvent::new(SOUND_LASER, x, y));
        self.lasers.push(Laser {
            owner,
            beams: [
                LaserBeam { x: x + 9.0, y },
                LaserBeam { x: x - 9.0, y },
                LaserBeam { x, y: y + 9.0 },
                LaserBeam { x, y: y - 9.0 },
            ],
            timer: 0.0,
            frame: 0,
            finished: false,
        });
        true
    }

    /// Job 16 shooter volley. Fires the first shot immediately from
    /// `head + 7*(cos, sin)`; the remaining six are released by `update`.
    /// Returns `false` if a volley or any bullet of this owner is still
    /// active (the original `FUN_00897ba0` check).
    pub fn spawn_shooter_volley(&mut self, owner: usize, x: f64, y: f64, heading: f64) -> bool {
        if self.bullets.iter().any(|b| b.owner == owner)
            || self.shooter_volleys.iter().any(|v| v.owner == owner)
        {
            return false;
        }
        let a = heading.to_radians();
        self.bullets.push(ShooterBullet {
            owner,
            x: x + 7.0 * a.cos(),
            y: y + 7.0 * a.sin(),
            angle: heading,
            finished: false,
        });
        self.shooter_volleys.push(ShooterVolley {
            owner,
            remaining: SHOOTER_VOLLEY_SHOTS - 1,
            accumulator: 0.0,
        });
        self.sounds.push(SoundEvent::new(SOUND_SHOOTER, x, y));
        true
    }

    /// Job 11 rocket. `(x, y)` must be the worm's *next* head (after this
    /// frame's movement); `heading` is its heading in degrees.
    ///
    /// Aim starts 5 px ahead of the head, the placeholder target 300 px ahead;
    /// the first update replaces the target with the nearest enemy head.
    /// Returns `false` if this owner already has a rocket.
    pub fn spawn_rocket(&mut self, owner: usize, x: f64, y: f64, heading: f64) -> bool {
        if self.rockets.iter().any(|r| r.owner == owner) {
            return false;
        }
        let a = heading.to_radians();
        let (cos, sin) = (a.cos(), a.sin());
        self.sounds.push(SoundEvent::new(SOUND_ROCKET, x, y));
        self.rockets.push(Rocket {
            owner,
            x,
            y,
            aim_x: x + 5.0 * cos,
            aim_y: y + 5.0 * sin,
            // Original placeholder: head + 300 * (cos, sin).
            target_x: x + 300.0 * cos,
            target_y: y + 300.0 * sin,
            rotation: gl_rotation(cos, sin),
            timer: 0.0,
            frame: 0,
            exploding: false,
            finished: false,
        });
        true
    }

    /// Job 12 atomic bomb at the worm's *next* head. Returns `false` if this
    /// owner already has an atomic bomb.
    pub fn spawn_atomic(&mut self, owner: usize, x: f64, y: f64) -> bool {
        if self.atomics.iter().any(|a| a.owner == owner) {
            return false;
        }
        self.sounds.push(SoundEvent::new(SOUND_ATOM_ALARM, x, y));
        self.atomics.push(Atomic {
            owner,
            x,
            y,
            frame: 200,
            timer: 0.0,
            sprite_dy: 0.0,
            finished: false,
        });
        true
    }

    /// Bomb-bonus bomb centred at entity position `(x, y)`.
    pub fn spawn_bomb(&mut self, x: f64, y: f64) {
        self.bombs.push(Bomb {
            x,
            y,
            state: BombState::Fuse,
            frame: 0,
            start_time: 0.0,
            timer: 0.0,
            started: false,
            finished: false,
        });
    }

    /// Bomb placed 100 px in front of a point, as the Bomb attack bonus does:
    /// `(x, y) + 100 * (cos(angle), sin(angle))`.
    pub fn spawn_bomb_ahead(&mut self, x: f64, y: f64, angle: f64) {
        let a = angle.to_radians();
        self.spawn_bomb(x + 100.0 * a.cos(), y + 100.0 * a.sin());
    }

    /// Digger-bonus digger owned by the collector `owner`: spawns at entity
    /// x `-26` with `y = Random(408)`.
    pub fn spawn_digger(&mut self, owner: usize, rng: &mut DelphiRng) {
        let y = rng.range(GRID_H as u32) as f64;
        self.diggers.push(Digger {
            owner,
            x: DIGGER_SPAWN_X,
            y,
            start_time: None,
            frame: 0,
            finished: false,
        });
        self.sounds
            .push(SoundEvent::new(SOUND_DIGGER, DIGGER_SPAWN_X, y));
    }

    /// Digger at an explicit position (tests / scripted setup).
    pub fn spawn_digger_at(&mut self, owner: usize, x: f64, y: f64) {
        self.diggers.push(Digger {
            owner,
            x,
            y,
            start_time: None,
            frame: 0,
            finished: false,
        });
    }

    /// Xonix-bonus wall: spawns at x 0 with `y = Random(408)` (raw scanline).
    pub fn spawn_xonix(&mut self, rng: &mut DelphiRng) {
        let y = rng.range(GRID_H as u32) as f64;
        self.xonixes.push(Xonix {
            x: 0.0,
            y,
            finished: false,
        });
        self.sounds.push(SoundEvent::new(SOUND_XONIX, 0.0, y));
    }

    /// Xonix at an explicit position (tests / scripted setup).
    pub fn spawn_xonix_at(&mut self, x: f64, y: f64) {
        self.xonixes.push(Xonix {
            x,
            y,
            finished: false,
        });
    }

    /// Number of free virus slots (of 65) for `owner`.
    pub fn free_virus_slots(&self, owner: usize) -> usize {
        VIRUS_SLOTS
            - self
                .viruses
                .iter()
                .filter(|v| v.owner == owner && !v.finished)
                .count()
    }

    /// The original job-20 quirk: a controller spawn needs *all 24* of the
    /// first slots free, not just 24 of the 64.
    pub fn virus_controller_slots_free(&self, owner: usize) -> bool {
        !self
            .viruses
            .iter()
            .any(|v| v.owner == owner && !v.finished && v.slot < 24)
    }

    /// Job 20 follow toggle (`+0xed5`). Only meaningful after the swarm was
    /// spawned. Returns the new follow flag.
    pub fn toggle_virus_follow(&mut self, owner: usize) -> bool {
        if owner >= MAX_ENTITY_WORMS {
            return false;
        }
        if self.virus_swarm[owner] {
            self.virus_follow[owner] = !self.virus_follow[owner];
        }
        self.virus_follow[owner]
    }

    /// Spawn a virus burst for job 9 (`controller == false`, 16 viruses on a
    /// radius-24 circle) or job 20 (`controller == true`, 24 viruses on a
    /// radius-32 circle).
    ///
    /// Applies the original slot checks: 16 free slots for job 9, all of the
    /// first 24 slots free for job 20. Returns `false` if the burst cannot be
    /// spawned. Mana is handled by the caller.
    pub fn spawn_viruses(
        &mut self,
        owner: usize,
        x: f64,
        y: f64,
        controller: bool,
        rng: &mut DelphiRng,
    ) -> bool {
        if owner >= MAX_ENTITY_WORMS {
            return false;
        }
        let count = if controller { 24 } else { 16 };
        if controller {
            if !self.virus_controller_slots_free(owner) {
                return false;
            }
        } else if self.free_virus_slots(owner) < count {
            return false;
        }

        let radius = if controller { 32.0 } else { 24.0 };

        let mut used = [false; VIRUS_SLOTS];
        for v in &self.viruses {
            if v.owner == owner && !v.finished {
                used[v.slot as usize] = true;
            }
        }

        for i in 0..count {
            let angle = (360.0 * i as f64 / count as f64).to_radians();
            let vx = x + radius * angle.cos();
            let vy = y + radius * angle.sin();
            let slot = used.iter().position(|&u| !u).expect("virus slot checked") as u8;
            used[slot as usize] = true;
            // `00897ea8:718-763` (job 9) and `:1067-1071` (job 20) call
            // `Random(200)` twice **inside** the per-virus loop, so every
            // virus gets its own drift bias. Drawing it once per batch made
            // the whole swarm move as a rigid group.
            let base_vx = rng.range(200) as i32 + (304.0 - x).round_ties_even() as i32 - 100;
            let base_vy = rng.range(200) as i32 + (204.0 - y).round_ties_even() as i32 - 100;
            let interval = 0.02 + rng.range(5) as f64 / 100.0;
            self.viruses.push(Virus {
                owner,
                slot,
                x: vx,
                y: vy,
                base_vx,
                base_vy,
                edge_state: 0,
                timer: 0.0,
                interval,
                frame: 0,
                finished: false,
            });
        }

        if controller {
            self.virus_swarm[owner] = true;
            self.virus_follow[owner] = true;
        }
        true
    }

    /// Spawn the death sprite for a dead worm. Entity-kill helpers already do
    /// this; call this manually when the worm dies from its own trail.
    pub fn spawn_rip(&mut self, owner: usize, x: f64, y: f64, heading: f64) {
        if self.rips.iter().any(|r| r.owner == owner && r.visible) {
            return;
        }
        self.rips.push(Rip::new(owner, x, y, heading));
    }

    // -----------------------------------------------------------------------
    // Update
    // -----------------------------------------------------------------------

    /// Advance all entities by `dt` seconds.
    ///
    /// `dt` is used raw (only worm movement clamps it in the original). A
    /// non-positive `dt` or a non-positive global speed is ignored.
    pub fn update(&mut self, ctx: &mut EntityContext<'_>, dt: f64) {
        if !dt.is_finite() || dt <= 0.0 {
            return;
        }
        let speed = ctx.speed();
        if !speed.is_finite() || speed <= 0.0 {
            return;
        }
        let now = ctx.now;
        let grid = &mut *ctx.grid;
        let worms = &mut *ctx.worms;
        let rng = &mut *ctx.rng;

        let mut rips = std::mem::take(&mut self.rips);
        let mut sounds = std::mem::take(&mut self.sounds);

        // A. Atomic bombs.
        for atomic in &mut self.atomics {
            update_atomic(atomic, grid, worms, speed, dt, &mut rips, &mut sounds);
        }
        self.atomics.retain(|a| !a.finished);

        // B. Rockets.
        for rocket in &mut self.rockets {
            update_rocket(rocket, worms, speed, dt, &mut rips, &mut sounds);
        }
        self.rockets.retain(|r| !r.finished);

        // C. Killer fireballs.
        for fireball in &mut self.killer_fireballs {
            update_killer_fireball(fireball, grid, worms, speed, dt, &mut rips, &mut sounds);
        }
        self.killer_fireballs.retain(|f| !f.finished);

        // D. Shooter: schedule the rest of each volley before moving bullets,
        //    mirroring the ability running before the global effect pass.
        self.update_shooter_volleys(worms, speed, dt);
        let mut bullets = std::mem::take(&mut self.bullets);
        for bullet in &mut bullets {
            let a = bullet.angle.to_radians();
            let step = BULLET_PX_PER_S_AT_50 * speed * dt / 50.0;
            bullet.x += a.cos() * step;
            bullet.y += a.sin() * step;
            if bullet.x < -26.0 || bullet.x > 634.0 || bullet.y < -66.0 || bullet.y > 434.0 {
                bullet.finished = true;
            }
        }
        bullets.retain(|b| !b.finished);
        for bullet in &bullets {
            carve_square(grid, bullet.x, bullet.y, ENTITY_CARVE_HALF);
            hit_worms(
                worms,
                // No owner exclusion in the original shot update.
                None,
                false,
                bullet.x,
                bullet.y,
                BULLET_KILL_RADIUS,
                &mut rips,
                &mut sounds,
            );
        }
        self.bullets = bullets;

        // E. Viruses.
        let mut viruses = std::mem::take(&mut self.viruses);
        for virus in &mut viruses {
            update_virus(
                virus,
                grid,
                worms,
                rng,
                speed,
                dt,
                &self.virus_swarm,
                &self.virus_follow,
                &mut rips,
                &mut sounds,
            );
        }
        viruses.retain(|v| !v.finished);
        self.viruses = viruses;

        // F. Lasers.
        for laser in &mut self.lasers {
            update_laser(laser, grid, worms, speed, dt, &mut rips, &mut sounds);
        }
        self.lasers.retain(|l| !l.finished);

        // G. Death sprites.
        for rip in &mut rips {
            update_rip(rip, grid, dt);
        }
        rips.retain(|r| r.visible);

        // Bonus fireball list.
        for fireball in &mut self.fireballs {
            let step = BONUS_FIREBALL_PX_PER_S_AT_50 * dt * speed / 50.0;
            fireball.x += fireball.vx * step;
            fireball.y += fireball.vy * step;
            fireball.rotation = rng.range(360) as f64;
            carve_square(grid, fireball.x, fireball.y, ENTITY_CARVE_HALF);
            hit_worms(
                worms,
                Some(fireball.owner),
                false,
                fireball.x,
                fireball.y,
                BONUS_FIREBALL_KILL_RADIUS,
                &mut rips,
                &mut sounds,
            );
            if fireball.x < -32.0 || fireball.x > 640.0 || fireball.y < -72.0 || fireball.y > 440.0
            {
                fireball.finished = true;
            }
        }
        self.fireballs.retain(|f| !f.finished);

        // Diggers.
        for digger in &mut self.diggers {
            let step = DIGGER_PX_PER_S_AT_50 * dt * speed / 50.0;
            digger.x += step;
            // `008bdd54` disassembly `0x8be104-0x8be11a`: deterministic
            // `round((now - +0x58) * 8) mod 4`, not `Random(4)`.
            let start = *digger.start_time.get_or_insert(now);
            digger.frame = animation_frame(now, start, 8.0);
            // `FUN_008bdd54`: sprite-space hole [x-26,x-11] x [y-67,y-50]
            // = entity-space [x-10,x+5] x [y-11,y+6].
            carve_box(
                grid,
                digger.x - 10.0,
                digger.y - 11.0,
                digger.x + 5.0,
                digger.y + 6.0,
            );
            hit_worms(
                worms,
                Some(digger.owner),
                false,
                digger.x,
                digger.y,
                DIGGER_KILL_RADIUS,
                &mut rips,
                &mut sounds,
            );
            if digger.x > DIGGER_DELETE_X {
                digger.finished = true;
            }
        }
        self.diggers.retain(|d| !d.finished);

        // Xonix walls.
        for xonix in &mut self.xonixes {
            let old_x = xonix.x.round_ties_even() as i32;
            xonix.x += XONIX_PX_PER_S_AT_50 * dt * speed / 50.0;
            let new_x = xonix.x.round_ties_even() as i32;
            let y = xonix.y.round_ties_even() as i32;
            // `FUN_008be250` writes exactly one map byte per frame at
            // round(sprite.y)*608 + round(sprite.x), not the whole interval.
            let _ = old_x;
            if (0..GRID_H as i32).contains(&y) && (0..GRID_W as i32).contains(&new_x) {
                grid.set(new_x, y, XONIX_CELL);
            }
            if xonix.x > XONIX_DELETE_X {
                xonix.finished = true;
            }
        }
        self.xonixes.retain(|x| !x.finished);

        // Bombs.
        let mut bomb_armed = self.bomb_sound_armed;
        let mut bomb_end = self.bomb_sound_end;
        for bomb in &mut self.bombs {
            update_bomb(
                bomb,
                grid,
                worms,
                now,
                speed,
                dt,
                &mut bomb_armed,
                &mut bomb_end,
                &mut rips,
                &mut sounds,
            );
        }
        self.bomb_sound_armed = bomb_armed;
        self.bomb_sound_end = bomb_end;
        self.bombs.retain(|b| !b.finished);

        self.rips = rips;
        self.sounds = sounds;
    }

    fn update_shooter_volleys(&mut self, worms: &[Worm], speed: f64, dt: f64) {
        let mut volleys = std::mem::take(&mut self.shooter_volleys);
        volleys.retain_mut(|volley| {
            if volley.remaining == 0 {
                return false;
            }
            let Some(worm) = worms.get(volley.owner) else {
                return false;
            };
            if !worm.alive {
                return false;
            }
            volley.accumulator += dt * speed;
            while volley.accumulator >= SHOOTER_VOLLEY_INTERVAL && volley.remaining > 0 {
                volley.accumulator -= SHOOTER_VOLLEY_INTERVAL;
                let a = worm.heading.to_radians();
                self.bullets.push(ShooterBullet {
                    owner: volley.owner,
                    x: worm.x + 7.0 * a.cos(),
                    y: worm.y + 7.0 * a.sin(),
                    angle: worm.heading,
                    finished: false,
                });
                volley.remaining -= 1;
            }
            volley.remaining > 0
        });
        self.shooter_volleys = volleys;
    }
}

impl Default for Entities {
    fn default() -> Self {
        Self::new()
    }
}

// ===========================================================================
// Per-entity update helpers
// ===========================================================================

fn update_killer_fireball(
    fireball: &mut KillerFireball,
    grid: &mut Grid,
    worms: &mut [Worm],
    speed: f64,
    dt: f64,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    fireball.timer += dt;
    let frame_time = KILLER_FIREBALL_FRAME_BASE / speed;
    while fireball.timer > frame_time {
        fireball.timer -= frame_time;
        fireball.frame = (fireball.frame + 1) & 1;
    }

    let a = fireball.angle.to_radians();
    let step = KILLER_FIREBALL_PX_PER_S_AT_50 * speed * dt / 50.0;
    fireball.x += a.cos() * step;
    fireball.y += a.sin() * step;

    carve_square(grid, fireball.x, fireball.y, ENTITY_CARVE_HALF);
    hit_worms(
        worms,
        // `FUN_008b42cc` has no owner exclusion for the job-6 fireball.
        None,
        false,
        fireball.x,
        fireball.y,
        KILLER_FIREBALL_KILL_RADIUS,
        rips,
        sounds,
    );

    // Sprite bounds: x < -10 or x > 650 or y < -10 or y > 490.
    if fireball.x < -26.0 || fireball.x > 634.0 || fireball.y < -66.0 || fireball.y > 434.0 {
        fireball.finished = true;
    }
}

fn update_rocket(
    rocket: &mut Rocket,
    worms: &mut [Worm],
    speed: f64,
    dt: f64,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    rocket.timer += dt;

    if rocket.exploding {
        while rocket.timer > ROCKET_EXPLOSION_FRAME_TIME && !rocket.finished {
            rocket.timer -= ROCKET_EXPLOSION_FRAME_TIME;
            if rocket.frame >= ROCKET_EXPLOSION_LAST_FRAME {
                rocket.finished = true;
            } else {
                rocket.frame += 1;
            }
        }
        return;
    }

    let frame_time = ROCKET_FRAME_BASE / speed;
    while rocket.timer > frame_time {
        rocket.timer -= frame_time;
        rocket.frame = (rocket.frame + 1) & 3;
    }

    // Nearest enemy head; anti-rocket worms are invisible to the seeker.
    if let Some((tx, ty)) = nearest_rocket_target(worms, rocket.owner, rocket.x, rocket.y) {
        rocket.target_x = tx;
        rocket.target_y = ty;
    }

    // Aim point moves towards the target at 1.6*speed, the rocket towards the
    // aim point at 0.8*speed.
    let aim_step = ROCKET_AIM_PX_PER_S_AT_50 * speed * dt / 50.0;
    move_towards(
        &mut rocket.aim_x,
        &mut rocket.aim_y,
        rocket.target_x,
        rocket.target_y,
        aim_step,
    );
    let rocket_step = ROCKET_PX_PER_S_AT_50 * speed * dt / 50.0;
    move_towards(
        &mut rocket.x,
        &mut rocket.y,
        rocket.aim_x,
        rocket.aim_y,
        rocket_step,
    );
    rocket.rotation = gl_rotation(rocket.aim_x - rocket.x, rocket.aim_y - rocket.y);

    let mut explode = dist2(rocket.x, rocket.y, rocket.target_x, rocket.target_y)
        < ROCKET_TARGET_RADIUS * ROCKET_TARGET_RADIUS;

    let r2 = ROCKET_KILL_RADIUS * ROCKET_KILL_RADIUS;
    for worm in worms.iter_mut() {
        // `008b42cc:2130-2205`: the impact loop starts with
        // `if (victim != rocket_owner)`, so a rocket that curves back cannot
        // kill the worm that fired it.
        if !worm.alive || worm.index == rocket.owner {
            continue;
        }
        let points = worm_points(worm);
        for (index, (px, py)) in points.iter().enumerate() {
            if dist2(*px, *py, rocket.x, rocket.y) < r2 {
                hit_worm_point(worm, index, rocket.x, rocket.y, ROCKET_KILL_RADIUS, rips, sounds);
                explode = true;
                break;
            }
        }
    }

    if explode {
        rocket.exploding = true;
        rocket.frame = 0;
        rocket.timer = 0.0;
        sounds.push(SoundEvent::new(SOUND_ROCKET_BOOM, rocket.x, rocket.y));
    } else if rocket.x < -26.0 || rocket.x > 634.0 || rocket.y < -66.0 || rocket.y > 434.0 {
        rocket.finished = true;
    }
}

fn update_atomic(
    atomic: &mut Atomic,
    grid: &mut Grid,
    worms: &mut [Worm],
    speed: f64,
    dt: f64,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    atomic.timer += dt;

    if atomic.frame > 199 {
        // Target/alarm phase: frame 200 -> 205 over 1.2 s at speed 50.
        let frame_time = ATOMIC_TARGET_FRAME_BASE / speed;
        while atomic.timer > frame_time {
            atomic.timer -= frame_time;
            atomic.frame += 1;
        }
        if atomic.frame <= 204 {
            return;
        }

        // Detonate exactly once.
        atomic.frame = 1;
        atomic.timer = 0.0;
        atomic.sprite_dy = ATOMIC_CLOUD_SPRITE_DY;
        sounds.push(SoundEvent::new(SOUND_ATOM_BOOM, atomic.x, atomic.y));

        carve_disc(grid, atomic.x, atomic.y, ATOMIC_RADIUS);
        hit_worms(
            worms,
            None,
            false,
            atomic.x,
            atomic.y,
            ATOMIC_RADIUS,
            rips,
            sounds,
        );
        return;
    }

    if atomic.frame < 100 {
        // Expanding cloud: frame 1, 3, 5, … 99 over 2.45 s at speed 50.
        let frame_time = ATOMIC_CLOUD_FRAME_BASE / speed;
        while atomic.timer > frame_time {
            atomic.timer -= frame_time;
            atomic.frame += 2;
        }
        // `008b42cc:978-1090`: the crater and the 50 px kill test repeat on
        // every cloud frame, not only on detonation. Owner is included.
        carve_disc(grid, atomic.x, atomic.y, ATOMIC_RADIUS);
        hit_worms(
            worms,
            None,
            false,
            atomic.x,
            atomic.y,
            ATOMIC_RADIUS,
            rips,
            sounds,
        );
        if atomic.frame >= 100 {
            atomic.finished = true;
        }
    } else {
        // Unreachable in the original (100..=199 has no animation rule).
        atomic.finished = true;
    }
}

fn update_laser(
    laser: &mut Laser,
    grid: &mut Grid,
    worms: &mut [Worm],
    speed: f64,
    dt: f64,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    laser.timer += dt;
    let frame_time = LASER_FRAME_BASE / speed;
    while laser.timer > frame_time {
        laser.timer -= frame_time;
        laser.frame = (laser.frame + 1) & 1;
    }

    let step = LASER_PX_PER_S_AT_50 * speed * dt / 50.0;
    laser.beams[0].x += step; // right
    laser.beams[1].x -= step; // left
    laser.beams[2].y += step; // down
    laser.beams[3].y -= step; // up

    // Sprite bounds: right > 650, left < -10, down > 490, up < -10.
    if laser.beams[0].x > 634.0
        || laser.beams[1].x < -26.0
        || laser.beams[2].y > 434.0
        || laser.beams[3].y < -66.0
    {
        laser.finished = true;
        return;
    }

    // Horizontal tips carve 11x5, vertical tips 5x11.
    for (index, beam) in laser.beams.iter().enumerate() {
        if index < 2 {
            carve_rect(grid, beam.x, beam.y, 5, 2);
        } else {
            carve_rect(grid, beam.x, beam.y, 2, 5);
        }
    }

    for worm in worms.iter_mut() {
        if !worm.alive || worm.index == laser.owner {
            continue;
        }
        let points = worm_points(worm);
        'points: for (index, (px, py)) in points.iter().enumerate() {
            for beam in &laser.beams {
                if (px - beam.x).abs() < LASER_KILL_HALF && (py - beam.y).abs() < LASER_KILL_HALF {
                    hit_worm_point(worm, index, *px, *py, LASER_KILL_HALF, rips, sounds);
                    break 'points;
                }
            }
        }
    }
}

#[allow(clippy::too_many_arguments)]
fn update_virus(
    virus: &mut Virus,
    grid: &mut Grid,
    worms: &mut [Worm],
    rng: &mut DelphiRng,
    speed: f64,
    dt: f64,
    swarm: &[bool; MAX_ENTITY_WORMS],
    follow: &[bool; MAX_ENTITY_WORMS],
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    // Animation is always active.
    virus.timer += dt;
    if virus.interval > 0.0 {
        while virus.timer >= virus.interval {
            virus.timer -= virus.interval;
            virus.frame = (virus.frame + 1) & 0x0f;
        }
    }

    if virus.edge_state == 0 {
        // Free random walk. Random(3648) + base - 1824, Random(2448) + base - 1224.
        let vx = rng.range(0x0e40) as f64 + virus.base_vx as f64 - 0x720 as f64;
        let vy = rng.range(0x0990) as f64 + virus.base_vy as f64 - 0x4c8 as f64;
        let scale = (speed / 50.0) * 2.0 * dt / 80.0;
        virus.x += vx * scale;
        virus.y += vy * scale;
    } else {
        // Edge circulation at a fixed 100 px/s (not speed-scaled).
        match virus.edge_state {
            1 => {
                virus.y -= 100.0 * dt;
                if virus.y < -8.0 {
                    virus.edge_state = 2;
                }
            }
            3 => {
                virus.y += 100.0 * dt;
                if virus.y > 416.0 {
                    virus.edge_state = 4;
                }
            }
            2 => {
                virus.x += 100.0 * dt;
                if virus.x > 616.0 {
                    virus.edge_state = 3;
                }
            }
            4 => {
                virus.x -= 100.0 * dt;
                if virus.x + 16.0 < -10.0 {
                    virus.finished = true;
                    return;
                }
            }
            _ => {}
        }

        // Re-evaluate in the original order; later assignments win.
        if virus.x < -8.0 {
            virus.edge_state = 1;
        }
        if virus.x > 616.0 {
            virus.edge_state = 3;
        }
        if virus.y < -8.0 {
            virus.edge_state = 2;
        }
        if virus.y > 416.0 {
            virus.edge_state = 4;
        }
    }

    // Virus-controller homing: only after the swarm exists and follow is OFF.
    if virus.owner < MAX_ENTITY_WORMS && swarm[virus.owner] && !follow[virus.owner] {
        if let Some(worm) = worms.get(virus.owner) {
            let dx = worm.x - virus.x;
            let dy = worm.y - virus.y;
            let d = (dx * dx + dy * dy).sqrt();
            if d > 0.0 {
                let factor = 10.0 * speed / 50.0 * dt / d;
                virus.x += dx * factor;
                virus.y += dy * factor;
            }
        }
    }

    carve_square(grid, virus.x, virus.y, ENTITY_CARVE_HALF);
    hit_worms(
        worms,
        Some(virus.owner),
        true,
        virus.x,
        virus.y,
        VIRUS_KILL_RADIUS,
        rips,
        sounds,
    );
}

#[allow(clippy::too_many_arguments)]
fn update_bomb(
    bomb: &mut Bomb,
    grid: &mut Grid,
    worms: &mut [Worm],
    now: f64,
    speed: f64,
    dt: f64,
    sound_armed: &mut bool,
    sound_end: &mut f64,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    let first_frame = !bomb.started;
    if first_frame {
        // Spawn frame: `now - start_time == 0` in the original. The bomb still
        // runs its fuse damage on this frame; only the timer advance is zero.
        bomb.started = true;
        bomb.start_time = now;
    } else {
        bomb.timer += dt;
    }

    match bomb.state {
        BombState::Fuse => {
            // `008be488` disassembly `0x8be5b4`: deterministic 8 Hz.
            bomb.frame = animation_frame(now, bomb.start_time, 8.0);
            // `008be488:108-192`: the fuse is a lethal 7 px mine. The head and
            // every branch point are tested **every frame**, and the owner is
            // not excluded. The fuse does not carve the map
            // (all `DAT_008c8a54` writes are in the phase-1 block).
            bomb_hit_worms(
                worms,
                bomb.x,
                bomb.y,
                &[(0.0, 0.0)],
                BOMB_KILL_RADIUS,
                rips,
                sounds,
            );
            if bomb.timer <= BOMB_FUSE_BASE / speed {
                return;
            }
            bomb.state = BombState::Blast;
            bomb.timer = 0.0;
            // `008be488` writes `+0x58 = now` on the phase change.
            bomb.start_time = now;
            // Global 0.3 s bomb sound cooldown (`DAT_0092d144/_148`).
            if !*sound_armed && *sound_end < now {
                *sound_armed = true;
            }
            if *sound_armed {
                sounds.push(SoundEvent::new(SOUND_BOMB, bomb.x, bomb.y));
                *sound_armed = false;
                *sound_end = now + BOMB_SOUND_COOLDOWN;
            }
        }
        BombState::Blast => {
            // `008be488` disassembly `0x8be834`: deterministic 7 Hz. The timer
            // starts at the phase change above.
            bomb.frame = animation_frame(now, bomb.start_time, 7.0);
            if bomb.timer > BOMB_EXPLOSION_TIME {
                bomb.finished = true;
                return;
            }
            // `008be488:246-494`: five sample points (centre and ±16 px on
            // each axis), radius 7, head and every branch point.
            let centres = [
                (0, 0),
                (-BOMB_BLAST_OFFSET, 0),
                (BOMB_BLAST_OFFSET, 0),
                (0, -BOMB_BLAST_OFFSET),
                (0, BOMB_BLAST_OFFSET),
            ];
            let samples: Vec<(f64, f64)> =
                centres.iter().map(|(x, y)| (*x as f64, *y as f64)).collect();
            bomb_hit_worms(
                worms,
                bomb.x,
                bomb.y,
                &samples,
                BOMB_KILL_RADIUS,
                rips,
                sounds,
            );

            // Plus-shaped blast: five 17x17 squares.
            for (ox, oy) in centres {
                carve_rect(
                    grid,
                    bomb.x + ox as f64,
                    bomb.y + oy as f64,
                    BOMB_BLAST_HALF,
                    BOMB_BLAST_HALF,
                );
            }
        }
    }
}

fn update_rip(rip: &mut Rip, _grid: &mut Grid, dt: f64) {
    rip.timer += dt;
    if rip.timer <= RIP_LIFETIME {
        let a = rip.heading.to_radians();
        rip.x += a.cos() * RIP_SPEED * dt;
        rip.y += a.sin() * RIP_SPEED * dt;
        let size = (16.0 - 8.0 * rip.timer).max(0.0);
        rip.width = size;
        rip.height = size;
    } else {
        rip.visible = false;
    }
}

// ===========================================================================
// Shared helpers
// ===========================================================================

/// Head followed by every active multiplier/reproducer branch.
fn worm_points(worm: &Worm) -> Vec<(f64, f64)> {
    let mut points = Vec::with_capacity(1 + crate::sim::worm::BRANCH_COUNT);
    // Effect collision uses the previous head (`+0x20/+0x28`), one frame
    // behind movement (`008b42cc` throughout).
    points.push((worm.prev_x, worm.prev_y));
    for i in 0..crate::sim::worm::BRANCH_COUNT {
        if worm.branch_active[i] {
            points.push((worm.branch_x[i], worm.branch_y[i]));
        }
    }
    points
}

/// Kill on a head hit, otherwise cut the branch nearest the effect.
fn hit_worm_point(
    worm: &mut Worm,
    point_index: usize,
    x: f64,
    y: f64,
    radius: f64,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    if point_index == 0 {
        kill_worm(worm, rips, sounds);
    } else {
        // The point ordered after the head corresponds to the nth active
        // branch; `cut_branch_near` uses the effect position and is enough to
        // remove that branch without tracking the exact index.
        worm.cut_branch_near(x, y, radius);
    }
}

fn nearest_rocket_target(worms: &[Worm], owner: usize, x: f64, y: f64) -> Option<(f64, f64)> {
    let mut best: Option<(f64, f64, f64)> = None;
    for worm in worms {
        if !worm.alive || worm.index == owner || worm.anti_rocket {
            continue;
        }
        for (px, py) in worm_points(worm) {
            let d2 = dist2(px, py, x, y);
            if best.is_none_or(|(_, _, bd2)| d2 < bd2) {
                best = Some((px, py, d2));
            }
        }
    }
    best.map(|(px, py, _)| (px, py))
}

/// Deterministic sprite frame used by the digger and bomb animations:
/// `round((now - start) * rate) mod 4` with x87 round-to-nearest-even.
#[inline]
fn animation_frame(now: f64, start: f64, rate: f64) -> u8 {
    (((now - start) * rate).round_ties_even() as i64).rem_euclid(4) as u8
}

#[inline]
fn dist2(ax: f64, ay: f64, bx: f64, by: f64) -> f64 {
    let dx = ax - bx;
    let dy = ay - by;
    dx * dx + dy * dy
}

fn move_towards(x: &mut f64, y: &mut f64, tx: f64, ty: f64, step: f64) {
    let dx = tx - *x;
    let dy = ty - *y;
    let d = (dx * dx + dy * dy).sqrt();
    if d <= 0.0 {
        return;
    }
    if step >= d {
        *x = tx;
        *y = ty;
    } else {
        *x += dx / d * step;
        *y += dy / d * step;
    }
}

/// Original GLScene rotation formula from `FUN_008b42cc` §4.B.
fn gl_rotation(dx: f64, dy: f64) -> f64 {
    let mut dx = dx;
    if dx == 0.0 {
        dx = 0.001;
    }
    let slope = dy / dx;
    if dx <= 0.0 {
        slope.atan() * 180.0 / PI + 180.0
    } else {
        slope.atan() * (-180.0) / PI
    }
}

/// Kill one worm and create its death sprite. No-op if already dead.
fn kill_worm(worm: &mut Worm, rips: &mut Vec<Rip>, sounds: &mut Vec<SoundEvent>) {
    if !worm.alive {
        return;
    }
    let (x, y, heading) = (worm.prev_x, worm.prev_y, worm.heading);
    // Multiplier/reproducer heads are replaced by their first active branch
    // (`FUN_0089e114`); only a real death produces a rip and sound.
    if !worm.kill_or_promote() {
        return;
    }
    if !rips.iter().any(|r| r.owner == worm.index && r.visible) {
        rips.push(Rip::new(worm.index, x, y, heading));
    }
    sounds.push(SoundEvent::new(SOUND_DEATH, x, y));
}

/// Apply a circular hit test to every alive worm except `exclude`.
/// `respect_anti_virus` is true only for viruses (`+0x1250`).
#[allow(clippy::too_many_arguments)]
fn hit_worms(
    worms: &mut [Worm],
    exclude: Option<usize>,
    respect_anti_virus: bool,
    x: f64,
    y: f64,
    radius: f64,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    let r2 = radius * radius;
    for worm in worms.iter_mut() {
        if !worm.alive {
            continue;
        }
        if exclude == Some(worm.index) {
            continue;
        }
        if respect_anti_virus && worm.anti_virus {
            continue;
        }
        let points = worm_points(worm);
        for (index, (px, py)) in points.iter().enumerate() {
            if dist2(*px, *py, x, y) < r2 {
                hit_worm_point(worm, index, x, y, radius, rips, sounds);
                break;
            }
        }
    }
}

/// Bomb damage: test the bomb's sample points against every worm head and
/// branch. `008be488` does not exclude the owner. A head hit kills/promotes;
/// each branch whose point is inside the radius is deactivated.
fn bomb_hit_worms(
    worms: &mut [Worm],
    x: f64,
    y: f64,
    offsets: &[(f64, f64)],
    radius: f64,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    let r2 = radius * radius;
    for worm in worms.iter_mut() {
        if !worm.alive {
            continue;
        }
        let head_hit = offsets.iter().any(|(ox, oy)| {
            dist2(worm.prev_x, worm.prev_y, x + ox, y + oy) < r2
        });
        if head_hit {
            kill_worm(worm, rips, sounds);
        }
        // The branch loop still runs after a head hit in the original.
        for i in 0..crate::sim::worm::BRANCH_COUNT {
            if !worm.branch_active[i] {
                continue;
            }
            let hit = offsets.iter().any(|(ox, oy)| {
                dist2(worm.branch_x[i], worm.branch_y[i], x + ox, y + oy) < r2
            });
            if hit {
                worm.branch_active[i] = false;
            }
        }
    }
}

/// Clear an `(2*half+1)` square centred on the rounded entity position.
fn carve_square(grid: &mut Grid, cx: f64, cy: f64, half: i32) {
    carve_rect(grid, cx, cy, half, half);
}

fn carve_rect(grid: &mut Grid, cx: f64, cy: f64, half_x: i32, half_y: i32) {
    let x = cx.round_ties_even() as i32;
    let y = cy.round_ties_even() as i32;
    grid.rect(x - half_x, y - half_y, x + half_x, y + half_y, EMPTY);
}

fn carve_box(grid: &mut Grid, x1: f64, y1: f64, x2: f64, y2: f64) {
    let x1 = x1.round_ties_even() as i32;
    let y1 = y1.round_ties_even() as i32;
    let x2 = x2.round_ties_even() as i32;
    let y2 = y2.round_ties_even() as i32;
    grid.rect(x1, y1, x2, y2, EMPTY);
}

/// Atomic blast: every cell whose centre is strictly closer than `radius`.
fn carve_disc(grid: &mut Grid, cx: f64, cy: f64, radius: f64) {
    let x0 = (cx - radius).floor() as i32;
    let x1 = (cx + radius).ceil() as i32;
    let y0 = (cy - radius).floor() as i32;
    let y1 = (cy + radius).ceil() as i32;
    let r2 = radius * radius;
    for y in y0..=y1 {
        for x in x0..=x1 {
            let dx = x as f64 - cx;
            let dy = y as f64 - cy;
            if dx * dx + dy * dy < r2 {
                grid.set(x, y, EMPTY);
            }
        }
    }
}

// ===========================================================================
// Tests
// ===========================================================================

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::grid::WORM_COLORS;
    use crate::sim::settings::{PlayerKind, PlayerSetup};

    fn make_worm(index: usize, x: f64, y: f64, heading: f64, grid: &mut Grid) -> Worm {
        let setup = PlayerSetup::new(PlayerKind::Human, 6, 0, 0, 0, 1);
        let mut worm = Worm::from_setup(
            index,
            &setup,
            WORM_COLORS[index.min(crate::sim::MAX_PLAYERS - 1)],
        );
        worm.spawn(grid, x, y, heading);
        worm
    }

    fn ctx<'a>(
        grid: &'a mut Grid,
        worms: &'a mut [Worm],
        rng: &'a mut DelphiRng,
        now: f64,
    ) -> EntityContext<'a> {
        EntityContext {
            grid,
            worms,
            rng,
            now,
        }
    }

    #[test]
    fn killer_fireball_carves_and_kills_other_worm() {
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 50.0, 300.0, 0.0, &mut grid),
            make_worm(1, 115.0, 100.0, 0.0, &mut grid),
        ];
        let mut rng = DelphiRng::new(7);
        let mut entities = Entities::new();

        assert!(entities.spawn_fireball(0, 100.0, 100.0, 0.0));
        // One per owner only.
        assert!(!entities.spawn_fireball(0, 100.0, 100.0, 0.0));

        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, 1.0);
            // 150 px/s at speed 50 -> 15 px in 0.1 s.
            entities.update(&mut c, 0.1);
        }

        assert!(worms[0].alive, "owner is immune");
        assert!(!worms[1].alive, "worm inside the 7 px radius dies");
        assert_eq!(
            grid.get(115, 100),
            EMPTY,
            "11x11 carve clears the head cell"
        );
        assert_eq!(grid.get(110, 95), EMPTY, "carve corner is cleared");
        assert_eq!(grid.get(120, 105), EMPTY, "carve corner is cleared");
        assert!(entities.take_sounds().iter().any(|s| s.name == SOUND_DEATH));
        assert!(entities.rips.iter().any(|r| r.owner == 1));
    }

    #[test]
    fn rocket_homes_towards_nearest_enemy_head() {
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 50.0, 50.0, 0.0, &mut grid),
            make_worm(1, 300.0, 200.0, 0.0, &mut grid),
        ];
        let mut rng = DelphiRng::new(11);
        let mut entities = Entities::new();

        assert!(entities.spawn_rocket(0, 100.0, 100.0, 0.0));
        let before = dist2(100.0, 100.0, 300.0, 200.0).sqrt();

        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, 0.0);
            entities.update(&mut c, 0.01);
        }

        let r = &entities.rockets[0];
        assert_eq!((r.target_x, r.target_y), (300.0, 200.0));
        assert!(dist2(r.x, r.y, r.target_x, r.target_y).sqrt() < before);
        assert!(!r.exploding);
        assert!(entities
            .take_sounds()
            .iter()
            .any(|s| s.name == SOUND_ROCKET));
    }

    #[test]
    fn rocket_impact_never_kills_its_owner() {
        // `008b42cc:2130-2205`: `if (victim != rocket_owner)`.
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 100.0, 100.0, 0.0, &mut grid),
            make_worm(1, 100.0, 100.0, 0.0, &mut grid),
        ];
        let mut rng = DelphiRng::new(5);
        let mut entities = Entities::new();
        assert!(entities.spawn_rocket(0, 100.0, 100.0, 0.0));

        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, 0.0);
            entities.update(&mut c, 0.01);
        }

        assert!(worms[0].alive, "rocket killed its owner");
        assert!(!worms[1].alive, "rocket skipped the enemy at the impact");
    }

    #[test]
    fn every_virus_in_a_burst_gets_its_own_drift_bias() {
        // `Random(200)` is drawn twice per virus inside the spawn loop.
        let mut rng = DelphiRng::new(7);
        let mut entities = Entities::new();
        assert!(entities.spawn_viruses(0, 300.0, 200.0, false, &mut rng));
        assert_eq!(entities.viruses.len(), 16);
        let mut pairs: Vec<(i32, i32)> = entities
            .viruses
            .iter()
            .map(|v| (v.base_vx, v.base_vy))
            .collect();
        pairs.sort_unstable();
        pairs.dedup();
        assert!(
            pairs.len() > 1,
            "the whole batch shared one random drift velocity"
        );
    }

    #[test]
    fn atomic_bomb_detonates_after_target_phase_and_clears_radius() {
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 100.0, 100.0, 0.0, &mut grid),
            make_worm(1, 300.0, 300.0, 0.0, &mut grid),
        ];
        grid.set(90, 90, 5);
        grid.set(149, 100, 6);
        grid.set(150, 100, 6);
        grid.set(151, 100, 6);

        let mut rng = DelphiRng::new(31);
        let mut entities = Entities::new();
        assert!(entities.spawn_atomic(0, 100.0, 100.0));

        // 5 target frames at 12/50 s each = 1.2 s, then detonate.
        let mut now = 0.0;
        for _ in 0..5 {
            now += 0.25;
            let mut c = ctx(&mut grid, &mut worms, &mut rng, now);
            entities.update(&mut c, 0.25);
        }

        assert!(!worms[0].alive, "atomic has no owner immunity");
        assert!(worms[1].alive, "worm outside radius 50 survives");
        assert!(entities.atomics[0].detonated());
        assert_eq!(grid.get(90, 90), EMPTY);
        assert_eq!(grid.get(149, 100), EMPTY, "inside the radius-50 disc");
        assert_eq!(grid.get(150, 100), 6, "distance == 50 is not carved");
        assert_eq!(grid.get(151, 100), 6, "outside the disc is untouched");
        let sounds = entities.take_sounds();
        assert!(sounds.iter().any(|s| s.name == SOUND_ATOM_BOOM));
    }

    #[test]
    fn bomb_fuse_then_five_square_17x17_explosion() {
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 100.0, 100.0, 0.0, &mut grid),
            make_worm(1, 300.0, 300.0, 0.0, &mut grid),
        ];
        for (x, y) in [(100, 100), (116, 100), (100, 116), (116, 116), (140, 140)] {
            grid.set(x, y, 5);
        }

        let mut rng = DelphiRng::new(3);
        let mut entities = Entities::new();
        entities.spawn_bomb(100.0, 100.0);

        // The spawn frame is the original's `now - start_time == 0` frame.
        let mut now = 0.0;
        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, now);
            entities.update(&mut c, 0.5);
        }
        // Fuse = 100/50 = 2.0 s; the transition frame does not damage yet.
        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, now);
            entities.update(&mut c, 1.99);
        }
        assert_eq!(grid.get(100, 100), 5, "fuse does not carve the map");
        // The fuse itself is a lethal 7 px mine (`008be488:108-192`).
        assert!(!worms[0].alive, "fuse did not kill the worm standing on it");
        now += 0.02;
        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, now);
            entities.update(&mut c, 0.02);
        }
        assert_eq!(entities.bombs[0].state, BombState::Blast);
        assert_eq!(grid.get(100, 100), 5, "transition frame does not carve");

        now += 0.01;
        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, now);
            entities.update(&mut c, 0.01);
        }

        assert!(!worms[0].alive);
        assert!(worms[1].alive);
        assert_eq!(grid.get(100, 100), EMPTY, "centre square");
        assert_eq!(grid.get(116, 100), EMPTY, "right square");
        assert_eq!(grid.get(100, 116), EMPTY, "down square");
        assert_eq!(grid.get(116, 116), 5, "diagonal is outside the plus");
        assert_eq!(grid.get(140, 140), 5, "outside the plus is untouched");
        assert!(entities.take_sounds().iter().any(|s| s.name == SOUND_BOMB));
    }

    #[test]
    fn digger_and_bomb_animations_are_time_based_not_random() {
        assert_eq!(animation_frame(10.00, 10.0, 8.0), 0);
        assert_eq!(animation_frame(10.06, 10.0, 8.0), 0); // 0.48 -> 0
        assert_eq!(animation_frame(10.07, 10.0, 8.0), 1); // 0.56 -> 1
        assert_eq!(animation_frame(10.20, 10.0, 8.0), 2); // 1.60 -> 2
        assert_eq!(animation_frame(10.32, 10.0, 8.0), 3); // 2.56 -> 3
        assert_eq!(animation_frame(10.45, 10.0, 8.0), 0); // 3.60 -> 0

        // Repeatable and independent of the RNG: the same time always gives
        // the same frame.
        for frame in 0..100 {
            let t = 5.0 + frame as f64 * 0.013;
            assert_eq!(
                animation_frame(t, 5.0, 8.0),
                animation_frame(t, 5.0, 8.0)
            );
        }
    }

    #[test]
    fn bomb_fuse_kills_a_fast_worm_crossing_it() {
        // A 100 px/s worm (base 50 plus the x2 speed boost) still has to pass
        // through the fuse's 14 px diameter; the fuse test runs every frame.
        let mut grid = Grid::new();
        let mut worms = vec![make_worm(0, 100.0, 100.0, 0.0, &mut grid)];
        worms[0].speed = 50.0;
        worms[0].speed_bonus_active = true;
        worms[0].speed_bonus_factor = 2.0;

        let mut rng = DelphiRng::new(3);
        let mut entities = Entities::new();
        entities.spawn_bomb(150.0, 100.0);
        let mut now = 0.0;

        // Spawn frame (marks `started`), then run at 0.1 s steps.
        for step in 0..10 {
            if step > 0 {
                worms[0].update(&mut grid, 0.1);
            }
            now += 0.1;
            let mut c = ctx(&mut grid, &mut worms, &mut rng, now);
            entities.update(&mut c, 0.1);
            if !worms[0].alive {
                break;
            }
        }

        assert!(
            !worms[0].alive,
            "speed-boosted worm ran through the bomb fuse"
        );
    }

    #[test]
    fn xonix_paints_the_wall_cell_and_deactivates() {
        let mut grid = Grid::new();
        let mut worms = vec![make_worm(0, 50.0, 300.0, 0.0, &mut grid)];
        let mut rng = DelphiRng::new(5);
        let mut entities = Entities::new();
        entities.spawn_xonix_at(0.0, 100.0);

        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, 0.0);
            entities.update(&mut c, 0.1); // 30 px/s * 0.1 = 3 px
        }

        // `FUN_008be250` paints exactly one cell per frame, at round(x).
        assert_eq!(grid.get(3, 100), XONIX_CELL);
        assert_eq!(grid.get(0, 100), EMPTY);
        assert_eq!(grid.get(2, 100), EMPTY);
        assert_eq!(grid.get(4, 100), EMPTY);
    }

    #[test]
    fn anti_virus_worm_is_immune_to_virus_but_map_is_still_carved() {
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 50.0, 300.0, 0.0, &mut grid),
            make_worm(1, 100.0, 100.0, 0.0, &mut grid),
        ];
        worms[1].anti_virus = true;
        grid.set(100, 100, 5);

        let mut rng = DelphiRng::new(9);
        let mut entities = Entities::new();
        // Put a virus exactly on the immune worm's head.
        entities.viruses.push(Virus {
            owner: 0,
            slot: 0,
            x: 100.0,
            y: 100.0,
            base_vx: 0,
            base_vy: 0,
            edge_state: 0,
            timer: 0.0,
            interval: 10.0,
            frame: 0,
            finished: false,
        });

        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, 0.0);
            entities.update(&mut c, 0.01);
        }

        assert!(worms[1].alive, "anti-virus gives collision immunity");
        assert_eq!(grid.get(100, 100), EMPTY, "virus still carves the map");
    }
}
