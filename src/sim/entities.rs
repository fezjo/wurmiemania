//! World entities: projectiles, area effects, bombs and viruses.
//!
//! This module is the Rust counterpart of the per-worm effect sections of
//! `processShots` (atomic bomb, rocket, killer fireball, shooter, viruses,
//! lasers, death sprite) plus the four global effect lists updated after it:
//! bonus fireballs (`processfires`), diggers (`processdiggers`), xonix
//! (`processxonix`) and bombs (`processbombs`).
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
//! [`Entities::update`] runs the passes of `processShots` in order: atomic
//! bombs, rockets, killer fireballs, shooter shots, viruses, lasers, death
//! sprites; then the global lists: bonus fireballs, diggers, xonix, bombs.
//! Per-owner arrays of the original (viruses, rockets) are visited in worm and
//! slot order so RNG draws and kills happen in the original sequence.
//!
//! # Sounds
//!
//! Spawns and one-shot events append [`SoundEvent`]s, drained with
//! [`Entities::take_sounds`]. Event coordinates are entity coordinates.
//!
//! Mana is not deducted here: the job code pays first and then calls the
//! matching `spawn_*`; the `*_active` queries implement the "already active"
//! gates.

use crate::sim::grid::{Grid, EMPTY};
use crate::sim::rng::DelphiRng;
use crate::sim::worm::{Worm, BRANCH_COUNT};

/// Map value written by the xonix line. The original uses 12 (worm slot 12's
/// colour, white); the port has 14 players, so the wall moves to 15.
pub const XONIX_CELL: u8 = 15;

/// Number of player worms supported by the per-worm flag arrays.
pub const MAX_ENTITY_WORMS: usize = crate::sim::MAX_PLAYERS;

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

// Speeds are given at the reference speed 50 and scale with `speed / 50`;
// frame periods are `base / speed` seconds.

pub const KILLER_FIREBALL_PX_PER_S_AT_50: f64 = 150.0;
pub const KILLER_FIREBALL_FRAME_BASE: f64 = 5.0;
pub const KILLER_FIREBALL_KILL_RADIUS: f64 = 7.0;
pub const BONUS_FIREBALL_PX_PER_S_AT_50: f64 = 70.0;
pub const BONUS_FIREBALL_KILL_RADIUS: f64 = 7.0;

pub const BULLET_PX_PER_S_AT_50: f64 = 110.0;
pub const BULLET_KILL_RADIUS: f64 = 5.0;
/// Carve half-size of a shooter bullet (9x9); every other 11x11 carve is 5.
pub const BULLET_CARVE_HALF: i32 = 4;
/// Time between shots of one volley: `11.5 / speed` seconds.
pub const SHOOTER_VOLLEY_INTERVAL: f64 = 11.5;
pub const SHOOTER_VOLLEY_SHOTS: usize = 7;

pub const DIGGER_PX_PER_S_AT_50: f64 = 30.0;
pub const DIGGER_KILL_RADIUS: f64 = 8.0;
/// Sprite x starts at -10, i.e. entity x -26.
pub const DIGGER_SPAWN_X: f64 = -26.0;
/// Deleted when sprite x > 660, i.e. entity x > 644.
pub const DIGGER_DELETE_X: f64 = 644.0;

pub const XONIX_PX_PER_S_AT_50: f64 = 30.0;
pub const XONIX_DELETE_X: f64 = 640.0;

pub const VIRUS_KILL_RADIUS: f64 = 6.0;
/// Carve half-size of an 11x11 square.
pub const ENTITY_CARVE_HALF: i32 = 5;
/// Perimeter crawl speed; unlike the drift it is not scaled by the game speed.
pub const VIRUS_CRAWL_PX_PER_S: f64 = 100.0;
pub const VIRUS_HOMING_PX_PER_S_AT_50: f64 = 10.0;

pub const LASER_PX_PER_S_AT_50: f64 = 100.0;
pub const LASER_FRAME_BASE: f64 = 5.0;
pub const LASER_KILL_HALF: f64 = 4.0;
/// Distance from the tips' centre at which the four laser tips appear (the
/// original uses 9). The caller centres them on the head probe's origin,
/// `(x - o, y - o)` with `o` from `Settings::probe_origin` (the original uses
/// `(x, y)`, 1 px off the probe), so all four directions behave alike. Closer
/// tips carve the ground next to the head on their first step, so a worm firing
/// at a wall right in front of it does not run into it. 7 px covers the probe
/// on all four axes from 60 fps up; 6 px from 30 fps up.
pub const LASER_SPAWN_DISTANCE: f64 = 7.0;

pub const ROCKET_AIM_PX_PER_S_AT_50: f64 = 80.0;
pub const ROCKET_PX_PER_S_AT_50: f64 = 40.0;
pub const ROCKET_KILL_RADIUS: f64 = 7.0;
pub const ROCKET_TARGET_RADIUS: f64 = 2.0;
pub const ROCKET_FRAME_BASE: f64 = 2.5;
/// Not speed-scaled.
pub const ROCKET_EXPLOSION_FRAME_TIME: f64 = 0.03;
pub const ROCKET_EXPLOSION_LAST_FRAME: u8 = 24;

pub const ATOMIC_TARGET_FRAME_BASE: f64 = 12.0;
pub const ATOMIC_CLOUD_FRAME_BASE: f64 = 2.5;
pub const ATOMIC_RADIUS: f64 = 50.0;
/// The cloud sprite is drawn 32 px higher; damage and crater stay put.
pub const ATOMIC_CLOUD_SPRITE_DY: f64 = -32.0;
/// Port correction (user-confirmed): the cloud art is drawn 8 px to the right.
pub const ATOMIC_CLOUD_SPRITE_DX: f64 = 8.0;

pub const BOMB_FUSE_BASE: f64 = 100.0;
pub const BOMB_EXPLOSION_TIME: f64 = 0.5;
pub const BOMB_BLAST_OFFSET: i32 = 16;
pub const BOMB_BLAST_HALF: i32 = 8;
pub const BOMB_KILL_RADIUS: f64 = 7.0;
pub const BOMB_SOUND_COOLDOWN: f64 = 0.3;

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
    /// Rockets ignore the owner's teammates (team deathmatch and the
    /// `rockets_ignore_teammates` setting; D59).
    pub team_mode: bool,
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

/// Job 6 killer fireball (one per worm). Sprite `"shot"`, size `16 + 2*frame`,
/// never rotated.
#[derive(Debug, Clone)]
pub struct KillerFireball {
    pub owner: usize,
    pub x: f64,
    pub y: f64,
    /// Constant flight angle in degrees.
    pub angle: f64,
    pub timer: f64,
    /// Animation frame 0..=1 (frame 2 wraps to 0 in the same tick).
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

/// Bonus fireball from the Fireball pickup (`processfires`).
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
/// [`Entities::spawn_shooter_volley`]; the others by
/// [`Entities::release_volley_shot`] from the job phase.
#[derive(Debug, Clone)]
pub struct ShooterVolley {
    pub owner: usize,
    /// Shots still to be fired.
    pub remaining: usize,
    /// Absolute time (`+0x170`) after which the next shot is released.
    pub next_time: f64,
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
/// explosion counter while exploding; `shown` is the frame of the material
/// currently on the sprite (it only changes on animation ticks).
#[derive(Debug, Clone)]
pub struct Rocket {
    pub owner: usize,
    pub x: f64,
    pub y: f64,
    /// Aim point (moves toward the target at twice the rocket speed).
    pub aim_x: f64,
    pub aim_y: f64,
    /// Nearest enemy head or branch point, re-selected every frame.
    pub target_x: f64,
    pub target_y: f64,
    pub timer: f64,
    pub frame: u8,
    pub shown: u8,
    pub exploding: bool,
    pub finished: bool,
}

impl Rocket {
    pub fn material(&self) -> String {
        if self.exploding {
            format!("{:03}", self.shown)
        } else {
            ROCKET_FLIGHT_MATERIALS[(self.shown as usize) & 3].to_string()
        }
    }

    /// 24x24 while flying (reset in `TForm1.nastavSprity`), 32x32 for the explosion
    /// (`processShots`).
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
/// detonation tick it is a cloud frame 1..=99 (odd numbers).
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

/// Bomb planted by the Bomb attack bonus (`processbombs`).
#[derive(Debug, Clone)]
pub struct Bomb {
    pub x: f64,
    pub y: f64,
    pub state: BombState,
    /// `round((now - start_time) * rate) mod 4`, 8 Hz during the fuse and 7 Hz
    /// during the blast.
    pub frame: u8,
    /// `+0x58`: creation time; reset to `now` when the blast starts.
    pub start_time: f64,
    /// Seconds since `start_time`; the spawn frame contributes zero.
    pub timer: f64,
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

/// Digger from the Digger bonus (`processdiggers`). Moves only in +x.
#[derive(Debug, Clone)]
pub struct Digger {
    /// Collector of the bonus; a digger cannot hurt its owner.
    pub owner: usize,
    pub x: f64,
    pub y: f64,
    /// `+0x58` creation time: set on the first update (same frame as spawn).
    pub start_time: Option<f64>,
    /// `round((now - start_time) * 8) mod 4` over `digger1,2,3,2`.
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

/// Xonix from the Xonix bonus (`processxonix`). It has no visible sprite; it
/// paints a one-pixel line of [`XONIX_CELL`] into the map as it sweeps right.
/// `y` is the raw map row (the original sprite Y without the `+56` offset).
#[derive(Debug, Clone)]
pub struct Xonix {
    pub x: f64,
    pub y: f64,
    pub finished: bool,
}

/// One virus (jobs 9/20). It random-walks until it touches a map edge, then
/// circles the perimeter and is removed after the last edge.
#[derive(Debug, Clone)]
pub struct Virus {
    pub owner: usize,
    /// Slot 0..=63 in the owner's virus array.
    pub slot: u8,
    pub x: f64,
    pub y: f64,
    /// Per-virus walk bias (`+0xc84/+0xd88`).
    pub base_vx: i32,
    pub base_vy: i32,
    /// 0 = random walk, 1..=4 = perimeter crawl (left, top, right, bottom edge).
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

/// Death "rip" sprite (`TCerv.die`, aged in `processShots`).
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

    /// Job 7 laser. `(x, y)` is the centre of the four tips (the worm's probe
    /// origin, see `LASER_SPAWN_DISTANCE`). Returns `false`
    /// if this owner already has an active laser.
    pub fn spawn_laser(&mut self, owner: usize, x: f64, y: f64) -> bool {
        if self.lasers.iter().any(|l| l.owner == owner) {
            return false;
        }
        self.sounds.push(SoundEvent::new(SOUND_LASER, x, y));
        let (ox, oy) = (x, y);
        self.lasers.push(Laser {
            owner,
            beams: [
                LaserBeam {
                    x: ox + LASER_SPAWN_DISTANCE,
                    y: oy,
                },
                LaserBeam {
                    x: ox - LASER_SPAWN_DISTANCE,
                    y: oy,
                },
                LaserBeam {
                    x: ox,
                    y: oy + LASER_SPAWN_DISTANCE,
                },
                LaserBeam {
                    x: ox,
                    y: oy - LASER_SPAWN_DISTANCE,
                },
            ],
            timer: 0.0,
            frame: 0,
            finished: false,
        });
        true
    }

    /// Job 16 shooter volley. Fires the first shot immediately from
    /// `head + 7*(cos, sin)`; the other six follow via
    /// [`Self::release_volley_shot`]. Returns `false` while a volley or any
    /// bullet of this owner is active (`tripple_fires`).
    pub fn spawn_shooter_volley(
        &mut self,
        owner: usize,
        x: f64,
        y: f64,
        heading: f64,
        now: f64,
        speed: f64,
    ) -> bool {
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
            next_time: now + SHOOTER_VOLLEY_INTERVAL / speed,
        });
        self.sounds.push(SoundEvent::new(SOUND_SHOOTER, x, y));
        true
    }

    /// Job 11 rocket launched from head `(x, y)` with `heading` in degrees.
    ///
    /// The aim point starts 5 px ahead of the head and the placeholder target
    /// 300 px ahead; the first update replaces the target with the nearest
    /// enemy. Returns `false` if this owner already has a rocket.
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
            target_x: x + 300.0 * cos,
            target_y: y + 300.0 * sin,
            timer: 0.0,
            frame: 0,
            shown: 0,
            exploding: false,
            finished: false,
        });
        true
    }

    /// Job 12 atomic bomb armed at the worm's head. Returns `false` if this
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

    /// Digger at an explicit position (bonus spawn).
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

    /// Xonix at an explicit position (bonus spawn).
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
            // Per virus: `Random(5)` interval, then `Random(200)` for x and y
            // (`TCerv.posun, Unit1.pas 1788-1840` job 9, `1050-1071` job 20).
            let interval = 0.02 + rng.range(5) as f64 / 100.0;
            let base_vx = rng.range(200) as i32 + (304.0 - x).round_ties_even() as i32 - 100;
            let base_vy = rng.range(200) as i32 + (204.0 - y).round_ties_even() as i32 - 100;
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

    /// Spawn the death sprite for a worm that died outside an effect (trail
    /// collision); effect kills create theirs in [`kill_worm`].
    pub fn spawn_rip(&mut self, owner: usize, x: f64, y: f64, heading: f64) {
        if self.rips.iter().any(|r| r.owner == owner && r.visible) {
            return;
        }
        self.rips.push(Rip::new(owner, x, y, heading));
    }

    /// Release the next shot of the owner's volley once its timer has passed
    /// (`TCerv.posun`). Runs in the job phase, before the worm moves, so
    /// `worm` is at its start-of-frame head and heading.
    pub fn release_volley_shot(&mut self, worm: &Worm, now: f64, speed: f64) {
        let Some(at) = self
            .shooter_volleys
            .iter()
            .position(|v| v.owner == worm.index)
        else {
            return;
        };
        let volley = &mut self.shooter_volleys[at];
        if volley.next_time >= now {
            return;
        }
        let a = worm.heading.to_radians();
        self.bullets.push(ShooterBullet {
            owner: worm.index,
            x: worm.x + 7.0 * a.cos(),
            y: worm.y + 7.0 * a.sin(),
            angle: worm.heading,
            finished: false,
        });
        volley.remaining -= 1;
        volley.next_time = now + SHOOTER_VOLLEY_INTERVAL / speed;
        if volley.remaining == 0 {
            self.shooter_volleys.remove(at);
        }
    }

    // -----------------------------------------------------------------------
    // Update
    // -----------------------------------------------------------------------

    /// Advance all entities by `dt` seconds. `dt` is used raw: only worm
    /// movement clamps it in the original. The game calls the two halves
    /// separately with the bonuses in between (D47).
    pub fn update(&mut self, ctx: &mut EntityContext<'_>, dt: f64) {
        self.update_shots(ctx, dt);
        self.update_field(ctx, dt);
    }

    /// `processShots`: atomics, rockets, killer fireballs, shooter bullets,
    /// viruses, lasers and the death sprites.
    pub fn update_shots(&mut self, ctx: &mut EntityContext<'_>, dt: f64) {
        let speed = ctx.speed();
        let grid = &mut *ctx.grid;
        let worms = &mut *ctx.worms;
        let rng = &mut *ctx.rng;
        let team_mode = ctx.team_mode;

        let mut rips = std::mem::take(&mut self.rips);
        let mut sounds = std::mem::take(&mut self.sounds);

        for atomic in &mut self.atomics {
            update_atomic(atomic, grid, worms, speed, dt, &mut rips, &mut sounds);
        }
        self.atomics.retain(|a| !a.finished);

        self.rockets.sort_by_key(|r| r.owner);
        for i in 0..self.rockets.len() {
            let exploded = update_rocket(
                &mut self.rockets[i],
                worms,
                team_mode,
                speed,
                dt,
                &mut rips,
                &mut sounds,
            );
            if exploded {
                // B7: the exploding rocket restarts its own counter (the
                // original reset worm 1's).
                self.rockets[i].frame = 0;
            }
        }
        self.rockets.retain(|r| !r.finished);

        for fireball in &mut self.killer_fireballs {
            update_killer_fireball(fireball, grid, worms, speed, dt, &mut rips, &mut sounds);
        }
        self.killer_fireballs.retain(|f| !f.finished);

        let step = BULLET_PX_PER_S_AT_50 * speed * dt / 50.0;
        for bullet in &mut self.bullets {
            let a = bullet.angle.to_radians();
            bullet.x += a.cos() * step;
            bullet.y += a.sin() * step;
            bullet.finished = is_outside(bullet.x, bullet.y);
        }
        self.bullets.retain(|b| !b.finished);
        for bullet in &self.bullets {
            carve_square(grid, bullet.x, bullet.y, BULLET_CARVE_HALF);
            hit_worms(
                worms,
                Some(bullet.owner),
                false,
                bullet.x,
                bullet.y,
                BULLET_KILL_RADIUS,
                &mut rips,
                &mut sounds,
            );
        }

        self.viruses.sort_by_key(|v| (v.owner, v.slot));
        for virus in &mut self.viruses {
            let homing = self.virus_swarm[virus.owner] && !self.virus_follow[virus.owner];
            update_virus(
                virus,
                grid,
                worms,
                rng,
                speed,
                dt,
                homing,
                &mut rips,
                &mut sounds,
            );
        }
        self.viruses.retain(|v| !v.finished);

        for laser in &mut self.lasers {
            update_laser(laser, grid, worms, speed, dt, &mut rips, &mut sounds);
        }
        self.lasers.retain(|l| !l.finished);

        for rip in &mut rips {
            update_rip(rip, dt);
        }
        rips.retain(|r| r.visible);

        self.rips = rips;
        self.sounds = sounds;
    }

    /// `processFires`, `processDiggers`, `processXonix` and `processBombs`:
    /// the bonus-spawned entities, run after `processBonus`.
    pub fn update_field(&mut self, ctx: &mut EntityContext<'_>, dt: f64) {
        let speed = ctx.speed();
        let now = ctx.now;
        let grid = &mut *ctx.grid;
        let worms = &mut *ctx.worms;
        let rng = &mut *ctx.rng;
        let mut rips = std::mem::take(&mut self.rips);
        let mut sounds = std::mem::take(&mut self.sounds);

        for fireball in &mut self.fireballs {
            let step = BONUS_FIREBALL_PX_PER_S_AT_50 * dt * speed / 50.0;
            fireball.x += fireball.vx * step;
            fireball.y += fireball.vy * step;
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
            fireball.rotation = rng.range(360) as f64;
            // Sprite bounds -16..656 x -16..496.
            fireball.finished = fireball.x < -32.0
                || fireball.x > 640.0
                || fireball.y < -72.0
                || fireball.y > 440.0;
        }
        self.fireballs.retain(|f| !f.finished);

        for digger in &mut self.diggers {
            digger.x += DIGGER_PX_PER_S_AT_50 * dt * speed / 50.0;
            // Hole [x-10,x+5] x [y-11,y+6] in entity space.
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
            let start = *digger.start_time.get_or_insert(now);
            digger.frame = animation_frame(now, start, 8.0);
            digger.finished = digger.x > DIGGER_DELETE_X;
        }
        self.diggers.retain(|d| !d.finished);

        for xonix in &mut self.xonixes {
            // Paints every column from the old to the new rounded x, so a long
            // frame leaves no gaps.
            let from = xonix.x.round_ties_even() as i32;
            xonix.x += XONIX_PX_PER_S_AT_50 * dt * speed / 50.0;
            let to = xonix.x.round_ties_even() as i32;
            let y = xonix.y.round_ties_even() as i32;
            for x in from..=to {
                grid.set(x, y, XONIX_CELL);
            }
            xonix.finished = xonix.x > XONIX_DELETE_X;
        }
        self.xonixes.retain(|x| !x.finished);

        let mut bomb_sound = BombSound {
            armed: self.bomb_sound_armed,
            end: self.bomb_sound_end,
        };
        for bomb in &mut self.bombs {
            update_bomb(
                bomb,
                grid,
                worms,
                now,
                speed,
                dt,
                &mut bomb_sound,
                &mut rips,
                &mut sounds,
            );
        }
        self.bomb_sound_armed = bomb_sound.armed;
        self.bomb_sound_end = bomb_sound.end;
        self.bombs.retain(|b| !b.finished);

        self.rips = rips;
        self.sounds = sounds;
    }
}

impl Default for Entities {
    fn default() -> Self {
        Self::new()
    }
}

// ===========================================================================
// Per-entity updates
// ===========================================================================

/// Sprite bounds of projectiles: sprite x/y outside -10..650 / -10..490.
fn is_outside(x: f64, y: f64) -> bool {
    !(-26.0..=634.0).contains(&x) || !(-66.0..=434.0).contains(&y)
}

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
    if is_outside(fireball.x, fireball.y) {
        fireball.finished = true;
        return;
    }

    carve_square(grid, fireball.x, fireball.y, ENTITY_CARVE_HALF);
    hit_worms(
        worms,
        Some(fireball.owner),
        false,
        fireball.x,
        fireball.y,
        KILLER_FIREBALL_KILL_RADIUS,
        rips,
        sounds,
    );
}

/// Returns true when the rocket started an explosion this frame.
fn update_rocket(
    rocket: &mut Rocket,
    worms: &mut [Worm],
    team_mode: bool,
    speed: f64,
    dt: f64,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) -> bool {
    rocket.timer += dt;

    if rocket.exploding {
        if rocket.timer > ROCKET_EXPLOSION_FRAME_TIME {
            while rocket.timer > ROCKET_EXPLOSION_FRAME_TIME {
                rocket.timer -= ROCKET_EXPLOSION_FRAME_TIME;
                rocket.frame += 1;
            }
            if rocket.frame <= ROCKET_EXPLOSION_LAST_FRAME {
                rocket.shown = rocket.frame;
            } else {
                rocket.finished = true;
            }
        }
        return false;
    }

    let frame_time = ROCKET_FRAME_BASE / speed;
    if rocket.timer > frame_time {
        while rocket.timer > frame_time {
            rocket.timer -= frame_time;
            rocket.frame = (rocket.frame + 1) & 3;
        }
        rocket.shown = rocket.frame;
    }

    let owner_team = team_mode
        .then(|| worms.get(rocket.owner).map(|w| w.team))
        .flatten();
    if let Some((tx, ty)) =
        nearest_rocket_target(worms, rocket.owner, owner_team, rocket.x, rocket.y)
    {
        rocket.target_x = tx;
        rocket.target_y = ty;
    }

    pull(
        &mut rocket.aim_x,
        &mut rocket.aim_y,
        rocket.target_x,
        rocket.target_y,
        ROCKET_AIM_PX_PER_S_AT_50 * speed * dt / 50.0,
    );
    pull(
        &mut rocket.x,
        &mut rocket.y,
        rocket.aim_x,
        rocket.aim_y,
        ROCKET_PX_PER_S_AT_50 * speed * dt / 50.0,
    );

    // Every hit restarts the explosion and plays its sound again.
    let mut booms = 0;
    for worm in worms.iter_mut() {
        if !worm.alive || worm.index == rocket.owner || Some(worm.team) == owner_team {
            continue;
        }
        booms += strike(
            worm,
            |x, y| dist2(x, y, rocket.x, rocket.y) < ROCKET_KILL_RADIUS * ROCKET_KILL_RADIUS,
            rips,
            sounds,
        );
    }
    if dist2(rocket.x, rocket.y, rocket.target_x, rocket.target_y)
        < ROCKET_TARGET_RADIUS * ROCKET_TARGET_RADIUS
    {
        booms += 1;
    }
    for _ in 0..booms {
        sounds.push(SoundEvent::new(SOUND_ROCKET_BOOM, rocket.x, rocket.y));
    }
    if booms > 0 {
        rocket.exploding = true;
        rocket.timer = 0.0;
        rocket.shown = 0;
    }
    if is_outside(rocket.x, rocket.y) {
        rocket.finished = true;
    }
    booms > 0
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

    if atomic.frame >= 200 {
        let frame_time = ATOMIC_TARGET_FRAME_BASE / speed;
        while atomic.timer > frame_time {
            atomic.timer -= frame_time;
            atomic.frame += 1;
        }
        if atomic.frame > 204 {
            // Only the crater is made now; the first kill test is next frame.
            atomic.frame = 1;
            atomic.timer = 0.0;
            atomic.sprite_dy = ATOMIC_CLOUD_SPRITE_DY;
            sounds.push(SoundEvent::new(SOUND_ATOM_BOOM, atomic.x, atomic.y));
            carve_disc(grid, atomic.x, atomic.y, ATOMIC_RADIUS);
        }
        return;
    }

    if atomic.frame < 100 {
        let frame_time = ATOMIC_CLOUD_FRAME_BASE / speed;
        while atomic.timer > frame_time {
            atomic.timer -= frame_time;
            atomic.frame += 2;
        }
        // The caster is not excluded.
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
        atomic.finished = atomic.frame >= 100;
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
    laser.beams[0].x += step;
    laser.beams[1].x -= step;
    laser.beams[2].y += step;
    laser.beams[3].y -= step;

    // The laser lives until the last tip has left the screen.
    if laser.beams[0].x > 634.0
        && laser.beams[1].x < -26.0
        && laser.beams[2].y > 434.0
        && laser.beams[3].y < -66.0
    {
        laser.finished = true;
        return;
    }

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
        strike(
            worm,
            |x, y| {
                laser
                    .beams
                    .iter()
                    .any(|b| (x - b.x).abs() < LASER_KILL_HALF && (y - b.y).abs() < LASER_KILL_HALF)
            },
            rips,
            sounds,
        );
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
    homing: bool,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    // Walking, homing, carving, the kill test and the edge test only run while
    // the virus is not crawling round the edge (`8308-8362`).
    if virus.edge_state == 0 {
        // The y draw follows the x draw.
        let vx = rng.range(0x0e40) as f64 + virus.base_vx as f64 - 0x720 as f64;
        let vy = rng.range(0x0990) as f64 + virus.base_vy as f64 - 0x4c8 as f64;
        let scale = (speed / 50.0) * 2.0 * dt / 80.0;
        virus.x += vx * scale;
        virus.y += vy * scale;

        if homing {
            let owner = &worms[virus.owner];
            let (dx, dy) = (owner.x - virus.x, owner.y - virus.y);
            let d = (dx * dx + dy * dy).sqrt();
            if d > 0.0 {
                let step = VIRUS_HOMING_PX_PER_S_AT_50 * speed / 50.0 * dt;
                virus.x += dx * step / d;
                virus.y += dy * step / d;
            }
        }

        carve_square(grid, virus.x, virus.y, ENTITY_CARVE_HALF);
        hit_with_virus(worms, virus, rips, sounds);

        // Edge detection and the four crawl states are separate sequential
        // tests: a later one wins, and a state change can crawl again this
        // frame.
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
    let crawl = VIRUS_CRAWL_PX_PER_S * dt;
    if virus.edge_state == 1 {
        virus.y -= crawl;
        if virus.y < -8.0 {
            virus.edge_state = 2;
        }
    }
    if virus.edge_state == 3 {
        virus.y += crawl;
        if virus.y > 416.0 {
            virus.edge_state = 4;
        }
    }
    if virus.edge_state == 2 {
        virus.x += crawl;
        if virus.x > 616.0 {
            virus.edge_state = 3;
        }
    }
    if virus.edge_state == 4 {
        virus.x -= crawl;
        if virus.x + 16.0 < -10.0 {
            virus.finished = true;
        }
    }

    virus.timer += dt;
    while virus.timer > virus.interval {
        virus.timer -= virus.interval;
        virus.frame = (virus.frame + 1) & 0x0f;
    }
}

/// The global bomb-sound lockout (`DAT_0092d144` / `DAT_0092d148`).
struct BombSound {
    armed: bool,
    end: f64,
}

#[allow(clippy::too_many_arguments)]
fn update_bomb(
    bomb: &mut Bomb,
    grid: &mut Grid,
    worms: &mut [Worm],
    now: f64,
    speed: f64,
    dt: f64,
    sound: &mut BombSound,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    if bomb.started {
        bomb.timer += dt;
    } else {
        bomb.started = true;
        bomb.start_time = now;
    }

    match bomb.state {
        BombState::Fuse => {
            // The expiry frame does no damage.
            if bomb.timer > BOMB_FUSE_BASE / speed {
                bomb.state = BombState::Blast;
                bomb.timer = 0.0;
                bomb.start_time = now;
                if !sound.armed && sound.end < now {
                    sound.armed = true;
                }
                if sound.armed {
                    sounds.push(SoundEvent::new(SOUND_BOMB, bomb.x, bomb.y));
                    sound.armed = false;
                    sound.end = now + BOMB_SOUND_COOLDOWN;
                }
                return;
            }
            bomb.frame = animation_frame(now, bomb.start_time, 8.0);
            // A lethal 7 px mine that does not dig; the owner is not excluded.
            for worm in worms.iter_mut().filter(|w| w.alive) {
                strike(
                    worm,
                    |x, y| dist2(x, y, bomb.x, bomb.y) < BOMB_KILL_RADIUS * BOMB_KILL_RADIUS,
                    rips,
                    sounds,
                );
            }
        }
        BombState::Blast => {
            if bomb.timer > BOMB_EXPLOSION_TIME {
                bomb.finished = true;
                return;
            }
            bomb.frame = animation_frame(now, bomb.start_time, 7.0);
            // Centre and +-16 px on each axis: a plus shape, not a disc.
            let o = BOMB_BLAST_OFFSET as f64;
            let centres = [(0.0, 0.0), (-o, 0.0), (o, 0.0), (0.0, -o), (0.0, o)];
            for worm in worms.iter_mut().filter(|w| w.alive) {
                strike(
                    worm,
                    |x, y| {
                        centres.iter().any(|(ox, oy)| {
                            dist2(x, y, bomb.x + ox, bomb.y + oy)
                                < BOMB_KILL_RADIUS * BOMB_KILL_RADIUS
                        })
                    },
                    rips,
                    sounds,
                );
            }
            for (ox, oy) in centres {
                carve_rect(
                    grid,
                    bomb.x + ox,
                    bomb.y + oy,
                    BOMB_BLAST_HALF,
                    BOMB_BLAST_HALF,
                );
            }
        }
    }
}

fn update_rip(rip: &mut Rip, dt: f64) {
    rip.timer += dt;
    if rip.timer <= RIP_LIFETIME {
        let a = rip.heading.to_radians();
        rip.x += a.cos() * RIP_SPEED * dt;
        rip.y += a.sin() * RIP_SPEED * dt;
        let size = 16.0 - 8.0 * rip.timer;
        rip.width = size;
        rip.height = size;
    } else {
        rip.visible = false;
    }
}

// ===========================================================================
// Shared helpers
// ===========================================================================

/// Head followed by every active multiplier/reproducer branch. Effects test the
/// previous head (`+0x20/+0x28`).
fn worm_points(worm: &Worm) -> Vec<(f64, f64)> {
    let mut points = vec![(worm.prev_x, worm.prev_y)];
    for i in 0..BRANCH_COUNT {
        if worm.branch_active[i] {
            points.push((worm.branch_x[i], worm.branch_y[i]));
        }
    }
    points
}

/// The hit test every effect applies to a live worm: the head first
/// (`TCerv.die`: death, or promotion of a branch), then each active branch
/// independently (`TCerv.die_multi`). Returns the number of hits.
fn strike(
    worm: &mut Worm,
    inside: impl Fn(f64, f64) -> bool,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) -> u32 {
    let mut hits = 0;
    if inside(worm.prev_x, worm.prev_y) {
        kill_worm(worm, rips, sounds);
        hits += 1;
    }
    for i in 0..BRANCH_COUNT {
        if worm.branch_active[i] && inside(worm.branch_x[i], worm.branch_y[i]) {
            worm.branch_active[i] = false;
            hits += 1;
        }
    }
    hits
}

/// Circular hit test against every live worm except `exclude`.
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
    for worm in worms.iter_mut() {
        if !worm.alive || exclude == Some(worm.index) || (respect_anti_virus && worm.anti_virus) {
            continue;
        }
        strike(
            worm,
            |px, py| dist2(px, py, x, y) < radius * radius,
            rips,
            sounds,
        );
    }
}

/// Virus kill test (`Unit1.pas` 8338-8353). Heads and branches exclude the
/// owner's own worm (B8: the original compared the owner with the virus slot
/// for branches).
fn hit_with_virus(
    worms: &mut [Worm],
    virus: &Virus,
    rips: &mut Vec<Rip>,
    sounds: &mut Vec<SoundEvent>,
) {
    let (x, y) = (virus.x, virus.y);
    let inside = |px: f64, py: f64| dist2(px, py, x, y) < VIRUS_KILL_RADIUS * VIRUS_KILL_RADIUS;
    for worm in worms.iter_mut() {
        if !worm.alive || worm.anti_virus {
            continue;
        }
        if worm.index != virus.owner && inside(worm.prev_x, worm.prev_y) {
            kill_worm(worm, rips, sounds);
        }
        if worm.index != virus.owner {
            for i in 0..BRANCH_COUNT {
                if worm.branch_active[i] && inside(worm.branch_x[i], worm.branch_y[i]) {
                    worm.branch_active[i] = false;
                }
            }
        }
    }
}

/// Nearest enemy head or branch to the rocket; anti-rocket worms are skipped,
/// and so are teammates when `owner_team` is set (team mode).
fn nearest_rocket_target(
    worms: &[Worm],
    owner: usize,
    owner_team: Option<u8>,
    x: f64,
    y: f64,
) -> Option<(f64, f64)> {
    let mut best: Option<(f64, f64, f64)> = None;
    for worm in worms {
        if !worm.alive || worm.index == owner || worm.anti_rocket || Some(worm.team) == owner_team {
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

/// Deterministic animation frame `round((now - start) * rate) mod 4` with x87
/// round-to-nearest-even.
fn animation_frame(now: f64, start: f64, rate: f64) -> u8 {
    (((now - start) * rate).round_ties_even() as i64).rem_euclid(4) as u8
}

fn dist2(ax: f64, ay: f64, bx: f64, by: f64) -> f64 {
    let dx = ax - bx;
    let dy = ay - by;
    dx * dx + dy * dy
}

/// Move `(x, y)` towards `(tx, ty)` by `step / distance` of the offset without
/// clamping. Like the original it overshoots a nearer target and swings back
/// next frame.
fn pull(x: &mut f64, y: &mut f64, tx: f64, ty: f64, step: f64) {
    let (dx, dy) = (tx - *x, ty - *y);
    let d = (dx * dx + dy * dy).sqrt();
    if d == 0.0 {
        return;
    }
    *x += dx * step / d;
    *y += dy * step / d;
}

/// Kill one worm and create its death sprite. A multiplier/reproducer head is
/// replaced by its first branch instead and leaves no sprite or sound.
fn kill_worm(worm: &mut Worm, rips: &mut Vec<Rip>, sounds: &mut Vec<SoundEvent>) {
    let (x, y, heading) = (worm.prev_x, worm.prev_y, worm.heading);
    if !worm.kill_or_promote() {
        return;
    }
    if !rips.iter().any(|r| r.owner == worm.index && r.visible) {
        rips.push(Rip::new(worm.index, x, y, heading));
    }
    sounds.push(SoundEvent::new(SOUND_DEATH, x, y));
}

/// Clear the `(2*half+1)` square around the entity position. The bounds are
/// rounded separately, as the original does (it differs from rounding the
/// centre at x.5).
/// Clear the ground in front of a freshly fired projectile (killer fireball,
/// shooter bullet) at once: one box centred 5 px ahead. The projectile itself
/// only carves around its spawn point `7` px ahead after its first step, which
/// leaves the 2-4 px directly in front of the worm uncovered, so a worm firing
/// at point blank ran into the wall. Only cells ahead of the head are cleared,
/// never the head or the trail behind.
pub fn carve_muzzle(grid: &mut Grid, x: f64, y: f64, angle: f64) {
    let a = angle.to_radians();
    let (cx, cy) = (x + 5.0 * a.cos(), y + 5.0 * a.sin());
    carve_ahead(
        grid,
        cx,
        cy,
        ENTITY_CARVE_HALF,
        ENTITY_CARVE_HALF,
        (x, y),
        a,
    );
}

/// `carve_rect`, but only the cells strictly ahead of the worm's 2x2 head
/// (centre `(x - 0.5, y - 0.5)`): the muzzle boxes reach back over the head
/// and the trail whenever the heading differs from the direction the trail
/// runs (diagonals, a fresh turn), which punched a gap into the shooter.
fn carve_ahead(
    grid: &mut Grid,
    cx: f64,
    cy: f64,
    half_x: i32,
    half_y: i32,
    head: (f64, f64),
    angle: f64,
) {
    let (c, s) = (angle.cos(), angle.sin());
    let x0 = (cx - half_x as f64).round_ties_even() as i32;
    let x1 = (cx + half_x as f64).round_ties_even() as i32;
    let y0 = (cy - half_y as f64).round_ties_even() as i32;
    let y1 = (cy + half_y as f64).round_ties_even() as i32;
    for py in y0..=y1 {
        for px in x0..=x1 {
            let along = (px as f64 - (head.0 - 0.5)) * c + (py as f64 - (head.1 - 0.5)) * s;
            if along >= 1.0 {
                grid.set(px, py, EMPTY);
            }
        }
    }
}

fn carve_square(grid: &mut Grid, cx: f64, cy: f64, half: i32) {
    carve_rect(grid, cx, cy, half, half);
}

fn carve_rect(grid: &mut Grid, cx: f64, cy: f64, half_x: i32, half_y: i32) {
    carve_box(
        grid,
        cx - half_x as f64,
        cy - half_y as f64,
        cx + half_x as f64,
        cy + half_y as f64,
    );
}

fn carve_box(grid: &mut Grid, x1: f64, y1: f64, x2: f64, y2: f64) {
    grid.rect(
        x1.round_ties_even() as i32,
        y1.round_ties_even() as i32,
        x2.round_ties_even() as i32,
        y2.round_ties_even() as i32,
        EMPTY,
    );
}

/// Atomic blast: every cell strictly closer than `radius` to the centre.
fn carve_disc(grid: &mut Grid, cx: f64, cy: f64, radius: f64) {
    let x0 = (cx - radius).floor() as i32;
    let x1 = (cx + radius).ceil() as i32;
    let y0 = (cy - radius).floor() as i32;
    let y1 = (cy + radius).ceil() as i32;
    for y in y0..=y1 {
        for x in x0..=x1 {
            if dist2(x as f64, y as f64, cx, cy) < radius * radius {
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
            team_mode: false,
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
    fn rocket_ignores_teammates_in_team_mode() {
        let mut grid = Grid::new();
        // Worm 1 is a teammate right next to the rocket, worm 2 an enemy far away.
        let mut worms = vec![
            make_worm(0, 50.0, 50.0, 0.0, &mut grid),
            make_worm(1, 105.0, 100.0, 0.0, &mut grid),
            make_worm(2, 300.0, 200.0, 0.0, &mut grid),
        ];
        worms[2].team = 2;
        let mut rng = DelphiRng::new(11);
        let mut entities = Entities::new();
        assert!(entities.spawn_rocket(0, 100.0, 100.0, 0.0));
        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, 0.0);
            c.team_mode = true;
            entities.update(&mut c, 0.01);
        }
        let r = &entities.rockets[0];
        assert_eq!((r.target_x, r.target_y), (300.0, 200.0));
        assert!(worms[1].alive, "teammate survives");
        assert!(!r.exploding);
    }

    #[test]
    fn rocket_impact_never_kills_its_owner() {
        // `processShots`: `if (victim != rocket_owner)`.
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

        assert!(worms[0].alive, "the detonation tick only carves");
        assert!(entities.atomics[0].detonated());
        {
            let mut c = ctx(&mut grid, &mut worms, &mut rng, now + 0.02);
            entities.update(&mut c, 0.02);
        }
        assert!(!worms[0].alive, "atomic has no owner immunity");
        assert!(worms[1].alive, "worm outside radius 50 survives");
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
        // The fuse itself is a lethal 7 px mine (`processbombs`).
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
            assert_eq!(animation_frame(t, 5.0, 8.0), animation_frame(t, 5.0, 8.0));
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

        // Every column from the old to the new rounded x is painted.
        for x in 0..=3 {
            assert_eq!(grid.get(x, 100), XONIX_CELL);
        }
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

    fn plain_update(grid: &mut Grid, worms: &mut [Worm], e: &mut Entities, now: f64, dt: f64) {
        let mut rng = DelphiRng::new(1);
        let mut c = ctx(grid, worms, &mut rng, now);
        e.update(&mut c, dt);
    }

    #[test]
    fn killer_fireball_and_shooter_bullet_spare_their_owner() {
        // `processShots` and `processShots` both test `owner != victim`.
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 100.0, 100.0, 0.0, &mut grid),
            make_worm(1, 300.0, 300.0, 0.0, &mut grid),
        ];
        let mut e = Entities::new();
        e.spawn_fireball(0, 100.0, 100.0, 0.0);
        e.bullets.push(ShooterBullet {
            owner: 0,
            x: 100.0,
            y: 100.0,
            angle: 0.0,
            finished: false,
        });
        plain_update(&mut grid, &mut worms, &mut e, 0.0, 0.001);
        assert!(worms[0].alive);
    }

    #[test]
    fn shooter_bullet_carves_9x9() {
        let mut grid = Grid::new();
        let mut worms = vec![make_worm(0, 500.0, 300.0, 0.0, &mut grid)];
        for (x, y) in [(96, 100), (104, 100), (95, 100), (105, 100), (100, 105)] {
            grid.set(x, y, 5);
        }
        let mut e = Entities::new();
        e.bullets.push(ShooterBullet {
            owner: 0,
            x: 100.0,
            y: 100.0,
            angle: 0.0,
            finished: false,
        });
        plain_update(&mut grid, &mut worms, &mut e, 0.0, 0.0);
        assert_eq!(grid.get(96, 100), EMPTY);
        assert_eq!(grid.get(104, 100), EMPTY);
        assert_eq!(grid.get(95, 100), 5);
        assert_eq!(grid.get(105, 100), 5);
        assert_eq!(grid.get(100, 105), 5);
    }

    #[test]
    fn laser_lives_until_the_last_tip_leaves() {
        let mut grid = Grid::new();
        let mut worms = vec![make_worm(0, 20.0, 300.0, 0.0, &mut grid)];
        let mut e = Entities::new();
        assert!(e.spawn_laser(0, 20.0, 200.0));
        // West tip leaves after ~0.5 s, the east tip needs ~6 s.
        for i in 0..100 {
            plain_update(&mut grid, &mut worms, &mut e, i as f64 * 0.01, 0.01);
        }
        assert_eq!(e.lasers.len(), 1, "alive after the first tip left");
        for i in 0..800 {
            plain_update(&mut grid, &mut worms, &mut e, 1.0 + i as f64 * 0.01, 0.01);
        }
        assert!(e.lasers.is_empty());
    }

    #[test]
    fn atomic_carves_only_on_detonation() {
        let mut grid = Grid::new();
        let mut worms = vec![make_worm(0, 400.0, 300.0, 0.0, &mut grid)];
        let mut e = Entities::new();
        e.spawn_atomic(0, 100.0, 100.0);
        for i in 0..5 {
            plain_update(&mut grid, &mut worms, &mut e, i as f64 * 0.25, 0.25);
        }
        assert!(e.atomics[0].detonated());
        grid.set(100, 100, 7);
        plain_update(&mut grid, &mut worms, &mut e, 2.0, 0.02);
        assert_eq!(grid.get(100, 100), 7, "cloud frames do not carve");
    }

    #[test]
    fn rocket_explosion_restarts_its_own_counter() {
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 50.0, 50.0, 0.0, &mut grid),
            make_worm(1, 104.0, 100.0, 0.0, &mut grid),
            make_worm(2, 400.0, 400.0, 0.0, &mut grid),
        ];
        let mut e = Entities::new();
        e.spawn_rocket(2, 100.0, 100.0, 0.0);
        e.rockets[0].frame = 2;
        plain_update(&mut grid, &mut worms, &mut e, 0.0, 0.001);
        assert!(e.rockets[0].exploding);
        assert_eq!(e.rockets[0].frame, 0, "own counter restarts");
    }

    #[test]
    fn virus_never_cuts_its_owners_branches() {
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 300.0, 300.0, 0.0, &mut grid),
            make_worm(1, 500.0, 300.0, 0.0, &mut grid),
        ];
        for w in &mut worms {
            w.branch_active[0] = true;
            w.branch_x[0] = 100.0;
            w.branch_y[0] = 100.0;
        }
        let virus = Virus {
            owner: 0,
            slot: 3,
            x: 100.0,
            y: 100.0,
            base_vx: 0,
            base_vy: 0,
            edge_state: 0,
            timer: 0.0,
            interval: 10.0,
            frame: 0,
            finished: false,
        };
        let (mut rips, mut sounds) = (Vec::new(), Vec::new());
        hit_with_virus(&mut worms, &virus, &mut rips, &mut sounds);
        assert!(worms[0].branch_active[0], "owner's branch survives");
        assert!(!worms[1].branch_active[0], "enemy branch is cut");
    }

    #[test]
    fn rocket_aim_overshoots_a_close_target() {
        let mut aim = (0.0, 0.0);
        pull(&mut aim.0, &mut aim.1, 1.0, 0.0, 3.0);
        assert_eq!(aim, (3.0, 0.0));
    }

    #[test]
    fn virus_leaves_the_random_walk_at_an_edge() {
        let mut grid = Grid::new();
        let mut worms = vec![make_worm(0, 300.0, 300.0, 0.0, &mut grid)];
        let mut e = Entities::new();
        e.viruses.push(Virus {
            owner: 0,
            slot: 0,
            x: -9.0,
            y: 200.0,
            base_vx: 0,
            base_vy: 0,
            edge_state: 0,
            timer: 0.0,
            interval: 10.0,
            frame: 0,
            finished: false,
        });
        plain_update(&mut grid, &mut worms, &mut e, 0.0, 0.02);
        assert_eq!(e.viruses[0].edge_state, 1);
    }

    #[test]
    fn viruses_draw_random_numbers_in_owner_then_slot_order() {
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 300.0, 300.0, 0.0, &mut grid),
            make_worm(1, 500.0, 300.0, 0.0, &mut grid),
        ];
        let mk = |owner, slot| Virus {
            owner,
            slot,
            x: 100.0,
            y: 100.0,
            base_vx: 0,
            base_vy: 0,
            edge_state: 0,
            timer: 0.0,
            interval: 10.0,
            frame: 0,
            finished: false,
        };
        let mut e = Entities::new();
        e.viruses = vec![mk(1, 0), mk(0, 5), mk(0, 2)];
        plain_update(&mut grid, &mut worms, &mut e, 0.0, 0.02);
        assert_eq!(
            e.viruses
                .iter()
                .map(|v| (v.owner, v.slot))
                .collect::<Vec<_>>(),
            vec![(0, 2), (0, 5), (1, 0)]
        );
    }

    #[test]
    fn bomb_expiry_frame_does_no_damage() {
        let mut grid = Grid::new();
        let mut worms = vec![make_worm(0, 400.0, 300.0, 0.0, &mut grid)];
        let mut e = Entities::new();
        e.spawn_bomb(100.0, 100.0);
        plain_update(&mut grid, &mut worms, &mut e, 0.0, 0.5);
        plain_update(&mut grid, &mut worms, &mut e, 2.0, 2.01);
        assert_eq!(e.bombs[0].state, BombState::Blast);
        worms[0].prev_x = 100.0;
        worms[0].prev_y = 100.0;
        // Re-run a blast frame: now it kills.
        plain_update(&mut grid, &mut worms, &mut e, 2.02, 0.01);
        assert!(!worms[0].alive);
    }

    #[test]
    fn every_branch_in_range_is_cut_even_when_the_head_dies() {
        let mut grid = Grid::new();
        let mut worms = vec![
            make_worm(0, 400.0, 300.0, 0.0, &mut grid),
            make_worm(1, 100.0, 100.0, 0.0, &mut grid),
        ];
        for i in 0..2 {
            worms[1].branch_active[i] = true;
            worms[1].branch_x[i] = 102.0 + i as f64;
            worms[1].branch_y[i] = 100.0;
        }
        let mut e = Entities::new();
        e.spawn_bonus_fireball(0, 100.0, 100.0, 1.0, 0.0);
        plain_update(&mut grid, &mut worms, &mut e, 0.0, 0.001);
        assert!(!worms[1].alive);
        assert_eq!(worms[1].branch_active, [false; BRANCH_COUNT]);
    }

    #[test]
    fn volley_shots_follow_the_frame_after_each_interval() {
        let mut grid = Grid::new();
        let worm = make_worm(0, 100.0, 100.0, 0.0, &mut grid);
        let mut e = Entities::new();
        assert!(e.spawn_shooter_volley(0, 100.0, 100.0, 0.0, 0.0, 50.0));
        e.release_volley_shot(&worm, 0.23, 50.0);
        assert_eq!(e.bullets.len(), 1, "0.23 s is not yet past the timer");
        e.release_volley_shot(&worm, 0.24, 50.0);
        assert_eq!(e.bullets.len(), 2);
        e.release_volley_shot(&worm, 0.46, 50.0);
        assert_eq!(e.bullets.len(), 2, "timer restarts from the release time");
    }

    #[test]
    fn carve_bounds_round_separately() {
        let mut grid = Grid::new();
        for x in 0..12 {
            grid.set(x, 5, 3);
        }
        // centre 2.5: bounds -2.5 -> -2 and 7.5 -> 8, not round(2.5)+-5 = -3..7.
        carve_square(&mut grid, 2.5, 5.0, 5);
        assert_eq!(grid.get(8, 5), EMPTY);
        assert_eq!(grid.get(9, 5), 3);
    }

    #[test]
    fn muzzle_carve_clears_the_wall_right_in_front_but_not_behind() {
        let mut grid = Grid::new();
        for y in 90..110 {
            grid.set(104, y, 3); // wall 4 px ahead
            grid.set(96, y, 3); // trail 4 px behind
        }
        carve_muzzle(&mut grid, 100.0, 100.0, 0.0);
        assert_eq!(grid.get(104, 100), EMPTY);
        assert_eq!(grid.get(96, 100), 3);
    }

    #[test]
    fn muzzle_carve_never_erases_the_shooters_own_head_or_trail() {
        // Worm 2 at (100,100), heading 0 after a sharp turn: its trail runs
        // straight up from the head (own colour 2), and heading 135 degrees
        // has the trail behind to the upper right.
        for heading in [0.0_f64, 45.0, 90.0, 135.0, 180.0, 270.0] {
            let mut grid = Grid::new();
            let a = heading.to_radians();
            let (hx, hy) = (100.0, 100.0);
            // Head 2x2 plus trail cells behind the head, opposite to the
            // heading and perpendicular to it (the worm just turned).
            let mut own = vec![];
            for k in 0..8 {
                for (dx, dy) in [(0, 0), (-1, 0), (0, -1), (-1, -1)] {
                    let back = k as f64;
                    let bx = (hx - back * a.cos()).round() as i32 + dx;
                    let by = (hy - back * a.sin()).round() as i32 + dy;
                    own.push((bx, by));
                    let px = (hx + back * a.sin()).round() as i32 + dx;
                    let py = (hy - back * a.cos()).round() as i32 + dy;
                    own.push((px, py));
                }
            }
            for &(x, y) in &own {
                grid.set(x, y, 2);
            }
            carve_muzzle(&mut grid, hx, hy, heading);
            for &(x, y) in &own {
                let along = (x as f64 - (hx - 0.5)) * a.cos() + (y as f64 - (hy - 0.5)) * a.sin();
                if along < 1.0 {
                    assert_eq!(
                        grid.get(x, y),
                        2,
                        "heading {heading}: cell ({x},{y}) erased"
                    );
                }
            }
        }
    }

    #[test]
    fn muzzle_carve_clears_the_probe_cells_at_every_heading() {
        for deg in (0..360).step_by(15) {
            let heading = deg as f64;
            let a = heading.to_radians();
            let mut grid = Grid::new();
            for y in 80..120 {
                for x in 80..120 {
                    grid.set(x, y, 3);
                }
            }
            carve_muzzle(&mut grid, 100.0, 100.0, heading);
            // Head probe: 3 px ahead of (x-1, y-1), shifted by up to a frame's
            // travel (~1 px).
            for travel in [0.0, 0.5, 1.0] {
                let d = 3.0 + travel;
                let px = (100.0 - 1.0 + d * a.cos()).round_ties_even() as i32;
                let py = (100.0 - 1.0 + d * a.sin()).round_ties_even() as i32;
                assert_eq!(grid.get(px, py), EMPTY, "heading {deg} travel {travel}");
            }
        }
    }

    #[test]
    fn laser_first_step_clears_the_probe_cells_on_the_axes() {
        // Heads at fractional positions too: the probe rounds each point.
        for origin in [0.5, 1.0] {
            for fps in [60.0, 90.0, 144.0, 240.0] {
                for deg in [0.0, 90.0, 180.0, 270.0] {
                    for frac in [0.0, 0.25, 0.5, 0.75] {
                        let a = f64::to_radians(deg);
                        let (hx, hy) = (100.0 + frac, 100.0 + frac);
                        let mut grid = Grid::new();
                        for y in 80..120 {
                            for x in 80..120 {
                                grid.set(x, y, 3);
                            }
                        }
                        let mut entities = Entities::new();
                        entities.spawn_laser(0, hx - origin, hy - origin);
                        let mut laser = entities.lasers.remove(0);
                        update_laser(
                            &mut laser,
                            &mut grid,
                            &mut [],
                            50.0,
                            1.0 / fps,
                            &mut vec![],
                            &mut vec![],
                        );
                        // The worm moves ~50/fps px before the next probe.
                        let t = 50.0 / fps;
                        let px =
                            (hx + t * a.cos() - origin + 3.0 * a.cos()).round_ties_even() as i32;
                        let py =
                            (hy + t * a.sin() - origin + 3.0 * a.sin()).round_ties_even() as i32;
                        assert_eq!(
                            grid.get(px, py),
                            EMPTY,
                            "origin {origin} fps {fps} heading {deg} frac {frac}"
                        );
                    }
                }
            }
        }
    }
}
