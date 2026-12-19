//! Online match protocol and host/client tick sessions.
//!
//! Transport is deliberately absent here: a transport only carries encoded
//! [`ClientMessage`] and [`HostMessage`] values. The host owns the match seed,
//! settings and tick order; clients apply the same input frames to the same
//! fixed-step simulation.

use crate::sim::settings::{PlayerKind, Settings, CFG_SIZE, MAX_PLAYERS};
use crate::sim::{Game, InputSnapshot, MatchMode};

pub const PROTOCOL_VERSION: u16 = 8;

/// `Ping::rtt_ms` values that are not a measurement.
pub const RTT_NONE: u16 = u16::MAX;
pub const RTT_LOST: u16 = u16::MAX - 1;

/// Online matches run the simulation at a fixed 60 Hz on every peer.
pub const TICK_SECONDS: f64 = 1.0 / 60.0;
const MAGIC: [u8; 2] = *b"WM";

pub const BTN_LEFT: u8 = 1;
pub const BTN_RIGHT: u8 = 2;
pub const BTN_FIRE: u8 = 4;

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum NetError {
    Version(u16),
    Truncated,
    TrailingBytes,
    BadTag(u8),
    BadMessage(&'static str),
    BadSlot(usize),
    UnexpectedTick { expected: u32, got: u32 },
    NotStarted,
    Settings(String),
}

#[derive(Debug, Clone, Copy, Default, PartialEq, Eq)]
pub struct WireInput {
    pub held: u8,
    pub pressed: u8,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct SlotClaim {
    pub slot: u8,
    pub job: u8,
    pub team: u8,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum ClientMessage {
    Hello {
        protocol: u16,
    },
    /// All players controlled by one computer, sampled together.
    Input {
        seq: u32,
        inputs: Vec<(u8, WireInput)>,
    },
    Leave,
    Ready {
        ready: bool,
    },
    /// The complete desired local roster of one computer.
    Roster {
        claims: Vec<SlotClaim>,
    },
    /// Round-trip probe during a match; the host answers with `Pong`.
    /// `rtt_ms` is this computer's previous measurement (or `RTT_NONE` /
    /// `RTT_LOST`), so the host can show every computer's latency.
    Ping {
        nonce: u32,
        rtt_ms: u16,
    },
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum HostMessage {
    Welcome {
        protocol: u16,
        slot: u8,
    },
    StartMatch {
        settings: [u8; CFG_SIZE],
        mode: u8,
        seed: u32,
        owners: [u8; MAX_PLAYERS],
    },
    Tick {
        tick: u32,
        inputs: [WireInput; MAX_PLAYERS],
    },
    /// Host-to-client lobby update. `assigned_slot == 255` means no player
    /// slot is free for this peer yet.
    Lobby {
        settings: [u8; CFG_SIZE],
        mode: u8,
        /// Owner computer peer id for each color, or 255 when free.
        owners: [u8; MAX_PLAYERS],
    },
    /// Roster change during a match, sent between two ticks so that host and
    /// clients apply it at the same point of the tick stream. `settings`
    /// carries the new players; the rules never change mid-match.
    Roster {
        settings: [u8; CFG_SIZE],
        owners: [u8; MAX_PLAYERS],
    },
    /// The host ended the match: everybody goes back to the lobby.
    ToLobby,
    Pong {
        nonce: u32,
    },
    /// The host paused or resumed the match; no ticks come while paused.
    Pause {
        paused: bool,
    },
}

// ---------------------------------------------------------------------------
// Encoding
// ---------------------------------------------------------------------------

struct Writer(Vec<u8>);

impl Writer {
    fn header(tag: u8) -> Self {
        let mut out = Vec::with_capacity(64);
        out.extend_from_slice(&MAGIC);
        out.extend_from_slice(&PROTOCOL_VERSION.to_le_bytes());
        out.push(tag);
        Self(out)
    }

    fn u8(&mut self, value: u8) {
        self.0.push(value);
    }

    fn u16(&mut self, value: u16) {
        self.0.extend_from_slice(&value.to_le_bytes());
    }

    fn u32(&mut self, value: u32) {
        self.0.extend_from_slice(&value.to_le_bytes());
    }

    fn bytes(&mut self, value: &[u8]) {
        self.0.extend_from_slice(value);
    }

    fn finish(self) -> Vec<u8> {
        self.0
    }
}

struct Reader<'a> {
    data: &'a [u8],
    pos: usize,
}

impl<'a> Reader<'a> {
    fn new(data: &'a [u8]) -> Self {
        Self { data, pos: 0 }
    }

    fn take(&mut self, count: usize) -> Result<&'a [u8], NetError> {
        let end = self.pos.checked_add(count).ok_or(NetError::Truncated)?;
        if end > self.data.len() {
            return Err(NetError::Truncated);
        }
        let slice = &self.data[self.pos..end];
        self.pos = end;
        Ok(slice)
    }

    fn u8(&mut self) -> Result<u8, NetError> {
        Ok(self.take(1)?[0])
    }

    fn u16(&mut self) -> Result<u16, NetError> {
        let b = self.take(2)?;
        Ok(u16::from_le_bytes([b[0], b[1]]))
    }

    fn u32(&mut self) -> Result<u32, NetError> {
        let b = self.take(4)?;
        Ok(u32::from_le_bytes([b[0], b[1], b[2], b[3]]))
    }

    fn finish(self) -> Result<(), NetError> {
        if self.pos == self.data.len() {
            Ok(())
        } else {
            Err(NetError::TrailingBytes)
        }
    }
}

fn read_header<'a>(bytes: &'a [u8]) -> Result<(u8, Reader<'a>), NetError> {
    let mut r = Reader::new(bytes);
    if r.take(2)? != MAGIC {
        return Err(NetError::BadMessage("bad magic"));
    }
    let version = r.u16()?;
    if version != PROTOCOL_VERSION {
        return Err(NetError::Version(version));
    }
    Ok((r.u8()?, r))
}

pub(crate) fn mode_code(mode: MatchMode) -> u8 {
    match mode {
        MatchMode::Deathmatch => 0,
        MatchMode::TeamDeathmatch => 1,
    }
}

pub(crate) fn mode_from_code(code: u8) -> Result<MatchMode, NetError> {
    match code {
        0 => Ok(MatchMode::Deathmatch),
        1 => Ok(MatchMode::TeamDeathmatch),
        _ => Err(NetError::BadMessage("unknown match mode")),
    }
}

impl ClientMessage {
    pub fn encode(&self) -> Vec<u8> {
        match self {
            ClientMessage::Hello { protocol } => {
                let mut w = Writer::header(1);
                w.u16(*protocol);
                w.finish()
            }
            ClientMessage::Input { seq, inputs } => {
                let mut w = Writer::header(2);
                w.u32(*seq);
                w.u8(inputs.len() as u8);
                for &(slot, input) in inputs {
                    w.u8(slot);
                    w.u8(input.held);
                    w.u8(input.pressed);
                }
                w.finish()
            }
            ClientMessage::Leave => Writer::header(3).finish(),
            ClientMessage::Ready { ready } => {
                let mut w = Writer::header(4);
                w.u8(u8::from(*ready));
                w.finish()
            }
            ClientMessage::Roster { claims } => {
                let mut w = Writer::header(5);
                w.u8(claims.len() as u8);
                for claim in claims {
                    w.u8(claim.slot);
                    w.u8(claim.job);
                    w.u8(claim.team);
                }
                w.finish()
            }
            ClientMessage::Ping { nonce, rtt_ms } => {
                let mut w = Writer::header(6);
                w.u32(*nonce);
                w.u16(*rtt_ms);
                w.finish()
            }
        }
    }

    pub fn decode(bytes: &[u8]) -> Result<Self, NetError> {
        let (tag, mut r) = read_header(bytes)?;
        let message = match tag {
            1 => ClientMessage::Hello { protocol: r.u16()? },
            2 => {
                let seq = r.u32()?;
                let count = r.u8()? as usize;
                if count > MAX_PLAYERS {
                    return Err(NetError::BadMessage("too many inputs"));
                }
                let mut inputs = Vec::with_capacity(count);
                for _ in 0..count {
                    inputs.push((
                        r.u8()?,
                        WireInput {
                            held: r.u8()?,
                            pressed: r.u8()?,
                        },
                    ));
                }
                ClientMessage::Input { seq, inputs }
            }
            3 => ClientMessage::Leave,
            4 => ClientMessage::Ready {
                ready: r.u8()? != 0,
            },
            5 => {
                let count = r.u8()? as usize;
                if count > MAX_PLAYERS {
                    return Err(NetError::BadMessage("too many roster claims"));
                }
                let mut claims = Vec::with_capacity(count);
                for _ in 0..count {
                    claims.push(SlotClaim {
                        slot: r.u8()?,
                        job: r.u8()?,
                        team: r.u8()?,
                    });
                }
                ClientMessage::Roster { claims }
            }
            6 => ClientMessage::Ping {
                nonce: r.u32()?,
                rtt_ms: r.u16()?,
            },
            other => return Err(NetError::BadTag(other)),
        };
        r.finish()?;
        Ok(message)
    }
}

impl HostMessage {
    pub fn encode(&self) -> Vec<u8> {
        match self {
            HostMessage::Welcome { protocol, slot } => {
                let mut w = Writer::header(1);
                w.u16(*protocol);
                w.u8(*slot);
                w.finish()
            }
            HostMessage::StartMatch {
                settings,
                mode,
                seed,
                owners,
            } => {
                let mut w = Writer::header(2);
                w.bytes(settings);
                w.u8(*mode);
                w.u32(*seed);
                w.bytes(owners);
                w.finish()
            }
            HostMessage::Tick { tick, inputs } => {
                let mut w = Writer::header(3);
                w.u32(*tick);
                for input in inputs {
                    w.u8(input.held);
                    w.u8(input.pressed);
                }
                w.finish()
            }
            HostMessage::Lobby {
                settings,
                mode,
                owners,
            } => {
                let mut w = Writer::header(4);
                w.bytes(settings);
                w.u8(*mode);
                w.bytes(owners);
                w.finish()
            }
            HostMessage::ToLobby => Writer::header(6).finish(),
            HostMessage::Pause { paused } => {
                let mut w = Writer::header(8);
                w.u8(u8::from(*paused));
                w.finish()
            }
            HostMessage::Pong { nonce } => {
                let mut w = Writer::header(7);
                w.u32(*nonce);
                w.finish()
            }
            HostMessage::Roster { settings, owners } => {
                let mut w = Writer::header(5);
                w.bytes(settings);
                w.bytes(owners);
                w.finish()
            }
        }
    }

    pub fn decode(bytes: &[u8]) -> Result<Self, NetError> {
        let (tag, mut r) = read_header(bytes)?;
        let message = match tag {
            1 => HostMessage::Welcome {
                protocol: r.u16()?,
                slot: r.u8()?,
            },
            2 => {
                let mut settings = [0u8; CFG_SIZE];
                settings.copy_from_slice(r.take(CFG_SIZE)?);
                let mode = r.u8()?;
                let seed = r.u32()?;
                let mut owners = [255u8; MAX_PLAYERS];
                owners.copy_from_slice(r.take(MAX_PLAYERS)?);
                HostMessage::StartMatch {
                    settings,
                    mode,
                    seed,
                    owners,
                }
            }
            3 => {
                let tick = r.u32()?;
                let mut inputs = [WireInput::default(); MAX_PLAYERS];
                for input in &mut inputs {
                    input.held = r.u8()?;
                    input.pressed = r.u8()?;
                }
                HostMessage::Tick { tick, inputs }
            }
            4 => {
                let mut settings = [0u8; CFG_SIZE];
                settings.copy_from_slice(r.take(CFG_SIZE)?);
                let mode = r.u8()?;
                let mut owners = [255u8; MAX_PLAYERS];
                owners.copy_from_slice(r.take(MAX_PLAYERS)?);
                HostMessage::Lobby {
                    settings,
                    mode,
                    owners,
                }
            }
            5 => {
                let mut settings = [0u8; CFG_SIZE];
                settings.copy_from_slice(r.take(CFG_SIZE)?);
                let mut owners = [255u8; MAX_PLAYERS];
                owners.copy_from_slice(r.take(MAX_PLAYERS)?);
                HostMessage::Roster { settings, owners }
            }
            6 => HostMessage::ToLobby,
            7 => HostMessage::Pong { nonce: r.u32()? },
            8 => HostMessage::Pause {
                paused: r.u8()? != 0,
            },
            other => return Err(NetError::BadTag(other)),
        };
        r.finish()?;
        Ok(message)
    }
}

// ---------------------------------------------------------------------------
// Input mapping
// ---------------------------------------------------------------------------

/// Take over a changed roster: only the changed players are adopted, and
/// `Game::adopt_players` decides what applies at once (keys) and what waits
/// for the next round. The host and every client call this at the same point
/// of the tick stream.
pub fn apply_roster(game: &mut Game, new: &Settings) {
    let changed: Vec<(usize, crate::sim::settings::PlayerSetup)> = (0..MAX_PLAYERS)
        .filter(|&i| game.settings.players[i] != new.players[i])
        .map(|i| (i, new.players[i]))
        .collect();
    game.adopt_players(&changed);
    game.adopt_rules(new);
}

/// Host: play one tick and write what the computer players decided into the
/// tick, so the other computers do not run the bots (the search is the most
/// expensive part of the simulation). Their buttons ride in the `held` byte
/// of the computer players' slots, which nothing else uses.
pub fn host_tick(game: &mut Game, message: &mut HostMessage) {
    let HostMessage::Tick { inputs, .. } = message else {
        return;
    };
    let snap = input_snapshot(&game.settings, inputs);
    game.update(TICK_SECONDS, &snap);
    for slot in 0..MAX_PLAYERS {
        if game.settings.players[slot].kind.is_plan() {
            inputs[slot].held = match game.bot_keys[slot] {
                Some((left, right, fire)) => {
                    u8::from(left) * BTN_LEFT
                        | u8::from(right) * BTN_RIGHT
                        | u8::from(fire) * BTN_FIRE
                }
                None => 0,
            };
        }
    }
}

/// Client: the computer players press what the host's did in this tick.
fn follow_host_bots(game: &mut Game, inputs: &[WireInput; MAX_PLAYERS]) {
    let mut keys = [(false, false, false); MAX_PLAYERS];
    for (slot, key) in keys.iter_mut().enumerate() {
        if game.settings.players[slot].kind.is_plan() {
            let held = inputs[slot].held;
            *key = (held & BTN_LEFT != 0, held & BTN_RIGHT != 0, held & BTN_FIRE != 0);
        }
    }
    game.forced_bot_keys = Some(keys);
}

/// Convert abstract per-slot buttons into the key/gamepad snapshot the
/// simulation already consumes. Only human slots read input; CPU slots stay
/// controlled by the deterministic AI.
pub fn input_snapshot(settings: &Settings, inputs: &[WireInput; MAX_PLAYERS]) -> InputSnapshot {
    let mut snap = InputSnapshot::default();
    snap.per_player = true;
    for i in 0..MAX_PLAYERS {
        let setup = settings.players[i];
        if setup.kind != PlayerKind::Human {
            continue;
        }
        let held = inputs[i].held;
        let pressed = inputs[i].pressed;
        let left = held & BTN_LEFT != 0;
        let right = held & BTN_RIGHT != 0;
        let fire = held & BTN_FIRE != 0;
        if setup.key_left < 128 {
            snap.player_keys[i][setup.key_left as usize] = left;
        }
        if setup.key_right < 128 {
            snap.player_keys[i][setup.key_right as usize] = right;
        }
        if setup.key_fire < 128 {
            snap.player_keys[i][setup.key_fire as usize] = fire;
            snap.player_pressed[i][setup.key_fire as usize] = pressed & BTN_FIRE != 0;
        }
        snap.player_pad[i].left = left;
        snap.player_pad[i].right = right;
        snap.player_pad[i].fire = fire;
        snap.player_pad[i].fire_pressed = pressed & BTN_FIRE != 0;
    }
    snap
}

// ---------------------------------------------------------------------------
// Sessions
// ---------------------------------------------------------------------------

pub struct HostSession {
    occupied: u16,
    inputs: [WireInput; MAX_PLAYERS],
    next_tick: u32,
}

impl HostSession {
    pub fn new(occupied: u16) -> Self {
        Self {
            occupied: occupied & 0x3fff,
            inputs: [WireInput::default(); MAX_PLAYERS],
            next_tick: 0,
        }
    }

    pub fn welcome(&self, slot: usize) -> Result<HostMessage, NetError> {
        if slot >= MAX_PLAYERS || self.occupied & (1 << slot) == 0 {
            return Err(NetError::BadSlot(slot));
        }
        Ok(HostMessage::Welcome {
            protocol: PROTOCOL_VERSION,
            slot: slot as u8,
        })
    }

    /// Reset the frame counter and inputs for a new match.
    pub fn start_match(
        &mut self,
        settings: Settings,
        mode: MatchMode,
        seed: u32,
        owners: [u8; MAX_PLAYERS],
    ) -> HostMessage {
        self.inputs = [WireInput::default(); MAX_PLAYERS];
        self.next_tick = 0;
        HostMessage::StartMatch {
            settings: settings.encode(),
            mode: mode_code(mode),
            seed,
            owners,
        }
    }

    pub fn set_input(&mut self, slot: usize, input: WireInput) -> Result<(), NetError> {
        if slot >= MAX_PLAYERS || self.occupied & (1 << slot) == 0 {
            return Err(NetError::BadSlot(slot));
        }
        let current = &mut self.inputs[slot];
        current.held = input.held;
        current.pressed |= input.pressed;
        Ok(())
    }

    /// Change which slots take input (a roster change during the match).
    pub fn set_occupied(&mut self, occupied: u16) {
        self.occupied = occupied & 0x3fff;
        for slot in 0..MAX_PLAYERS {
            if self.occupied & (1 << slot) == 0 {
                self.inputs[slot] = WireInput::default();
            }
        }
    }

    pub fn clear_slot(&mut self, slot: usize) {
        if slot < MAX_PLAYERS {
            self.inputs[slot] = WireInput::default();
        }
    }

    pub fn next_tick(&mut self) -> HostMessage {
        let inputs = self.inputs;
        for input in &mut self.inputs {
            input.pressed = 0;
        }
        let tick = self.next_tick;
        self.next_tick = self.next_tick.wrapping_add(1);
        HostMessage::Tick { tick, inputs }
    }
}

pub struct ClientSession {
    slot: usize,
    next_tick: u32,
}

impl ClientSession {
    pub fn new(slot: usize) -> Self {
        Self { slot, next_tick: 0 }
    }

    /// Build the client's simulation from the host's start message.
    pub fn receive_start(&mut self, message: &HostMessage) -> Result<Game, NetError> {
        let HostMessage::StartMatch {
            settings,
            mode,
            seed,
            ..
        } = message
        else {
            return Err(NetError::BadMessage("expected StartMatch"));
        };
        let settings =
            Settings::decode(settings).map_err(|err| NetError::Settings(err.to_string()))?;
        let mode = mode_from_code(*mode)?;
        let mut game = Game::with_seed(settings, *seed);
        game.start_match(mode);
        self.next_tick = 0;
        Ok(game)
    }

    pub fn receive_tick(&mut self, game: &mut Game, message: &HostMessage) -> Result<(), NetError> {
        if let HostMessage::Roster { settings, .. } = message {
            let settings =
                Settings::decode(settings).map_err(|_| NetError::BadMessage("roster"))?;
            apply_roster(game, &settings);
            return Ok(());
        }
        let HostMessage::Tick { tick, inputs } = message else {
            return Err(NetError::BadMessage("expected Tick"));
        };
        if *tick != self.next_tick {
            return Err(NetError::UnexpectedTick {
                expected: self.next_tick,
                got: *tick,
            });
        }
        follow_host_bots(game, inputs);
        let snap = input_snapshot(&game.settings, inputs);
        game.update(TICK_SECONDS, &snap);
        self.next_tick = self.next_tick.wrapping_add(1);
        Ok(())
    }

    pub fn next_tick(&self) -> u32 {
        self.next_tick
    }

    pub fn slot(&self) -> usize {
        self.slot
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::settings::PlayerSetup;

    fn two_player_settings() -> Settings {
        let mut settings = Settings::default();
        settings.start_position = 5;
        settings.constant_speed = true;
        settings.game_count_index = 0;
        settings.players[0] = PlayerSetup::new(PlayerKind::Human, 6, 65, 68, 87, 1);
        settings.players[1] = PlayerSetup::new(PlayerKind::Human, 6, 37, 39, 38, 2);
        for player in &mut settings.players[2..] {
            player.kind = PlayerKind::Off;
        }
        settings
    }

    #[test]
    fn messages_round_trip_and_reject_bad_input() {
        let client = [
            ClientMessage::Hello {
                protocol: PROTOCOL_VERSION,
            },
            ClientMessage::Input {
                seq: 7,
                inputs: vec![
                    (
                        0,
                        WireInput {
                            held: BTN_LEFT | BTN_FIRE,
                            pressed: BTN_FIRE,
                        },
                    ),
                    (
                        3,
                        WireInput {
                            held: BTN_RIGHT,
                            pressed: 0,
                        },
                    ),
                ],
            },
            ClientMessage::Leave,
            ClientMessage::Ready { ready: true },
            ClientMessage::Roster {
                claims: vec![
                    SlotClaim {
                        slot: 0,
                        job: 6,
                        team: 1,
                    },
                    SlotClaim {
                        slot: 4,
                        job: 12,
                        team: 2,
                    },
                ],
            },
        ];
        for message in client {
            assert_eq!(ClientMessage::decode(&message.encode()).unwrap(), message);
        }

        let settings = two_player_settings().encode();
        let host = [
            HostMessage::Welcome {
                protocol: PROTOCOL_VERSION,
                slot: 2,
            },
            HostMessage::StartMatch {
                settings,
                mode: 0,
                seed: 42,
                owners: [255; MAX_PLAYERS],
            },
            HostMessage::Tick {
                tick: 99,
                inputs: [WireInput {
                    held: BTN_RIGHT,
                    pressed: 0,
                }; MAX_PLAYERS],
            },
            HostMessage::Lobby {
                settings,
                mode: 1,
                owners: [255; MAX_PLAYERS],
            },
        ];
        for message in host {
            assert_eq!(HostMessage::decode(&message.encode()).unwrap(), message);
        }

        let mut wrong_version = ClientMessage::Leave.encode();
        wrong_version[2] = 99;
        assert_eq!(
            ClientMessage::decode(&wrong_version),
            Err(NetError::Version(99))
        );
        let encoded = ClientMessage::Leave.encode();
        assert_eq!(
            ClientMessage::decode(&encoded[..encoded.len() - 1]),
            Err(NetError::Truncated)
        );
        let mut trailing = encoded.clone();
        trailing.push(0);
        assert_eq!(
            ClientMessage::decode(&trailing),
            Err(NetError::TrailingBytes)
        );
    }

    #[test]
    fn computer_opponents_stay_in_step_on_host_and_client() {
        use crate::sim::settings::{CpuStyle, Personality, PlayerKind, PlayerSetup};
        let mut settings = two_player_settings();
        for (slot, personality) in [(2, Personality::Balanced), (3, Personality::Attacker)] {
            let mut cpu = PlayerSetup::new(PlayerKind::Cpu, 6, 0, 0, 0, slot as u8 + 1);
            cpu.set_cpu_style(CpuStyle::new(personality, 4));
            settings.players[slot] = cpu;
        }
        let mode = MatchMode::Deathmatch;
        let mut host = HostSession::new(0b11);
        let start = host.start_match(settings, mode, 7, [255; MAX_PLAYERS]);
        let mut host_game = Game::with_seed(settings, 7);
        host_game.start_match(mode);
        let mut client = ClientSession::new(1);
        let mut client_game = client.receive_start(&start).unwrap();
        for tick in 0..900 {
            host.set_input(
                0,
                WireInput {
                    held: BTN_RIGHT,
                    pressed: 0,
                },
            )
            .unwrap();
            host.set_input(
                1,
                WireInput {
                    held: 0,
                    pressed: 0,
                },
            )
            .unwrap();
            let mut message = host.next_tick();
            host_tick(&mut host_game, &mut message);
            client.receive_tick(&mut client_game, &message).unwrap();
            assert_eq!(
                host_game.state_digest(),
                client_game.state_digest(),
                "diverged after tick {tick}"
            );
        }
    }

    #[test]
    fn roster_change_mid_match_keeps_host_and_client_identical() {
        use crate::sim::settings::{CpuStyle, Personality, PlayerKind, PlayerSetup};
        let mut settings = two_player_settings();
        settings.game_count_index = 5;
        let mode = MatchMode::Deathmatch;
        let mut host = HostSession::new(0b11);
        let start = host.start_match(settings, mode, 99, [255; MAX_PLAYERS]);
        let mut host_game = Game::with_seed(settings, 99);
        host_game.start_match(mode);
        let mut client = ClientSession::new(1);
        let mut client_game = client.receive_start(&start).unwrap();

        // Later: a third human and a computer opponent join, player 2 leaves.
        let mut changed = settings;
        changed.players[2] = PlayerSetup::new(PlayerKind::Human, 6, 0, 1, 2, 3);
        let mut cpu = PlayerSetup::new(PlayerKind::Cpu, 6, 0, 0, 0, 4);
        cpu.set_cpu_style(CpuStyle::new(Personality::Balanced, 3));
        changed.players[3] = cpu;
        changed.players[1] = PlayerSetup::new(PlayerKind::Off, 0xff, 0, 0, 0, 2);

        for tick in 0..3000 {
            if tick == 200 {
                host.set_occupied(0b101);
                let message = HostMessage::Roster {
                    settings: changed.encode(),
                    owners: [255; MAX_PLAYERS],
                };
                apply_roster(&mut host_game, &changed);
                client.receive_tick(&mut client_game, &message).unwrap();
            }
            host.set_input(
                0,
                WireInput {
                    held: BTN_RIGHT,
                    pressed: 0,
                },
            )
            .unwrap();
            if tick >= 200 {
                host.set_input(
                    2,
                    WireInput {
                        held: BTN_LEFT,
                        pressed: 0,
                    },
                )
                .unwrap();
            } else {
                host.set_input(
                    1,
                    WireInput {
                        held: 0,
                        pressed: 0,
                    },
                )
                .unwrap();
            }
            let mut message = host.next_tick();
            host_tick(&mut host_game, &mut message);
            client.receive_tick(&mut client_game, &message).unwrap();
            assert_eq!(
                host_game.state_digest(),
                client_game.state_digest(),
                "diverged after tick {tick}"
            );
        }
        assert!(host_game.settings.players[2].kind == PlayerKind::Human);
    }

    #[test]
    fn pause_and_ping_messages_round_trip() {
        for paused in [true, false] {
            let bytes = HostMessage::Pause { paused }.encode();
            assert_eq!(HostMessage::decode(&bytes), Ok(HostMessage::Pause { paused }));
        }
        let bytes = HostMessage::Pong { nonce: 77 }.encode();
        assert_eq!(HostMessage::decode(&bytes), Ok(HostMessage::Pong { nonce: 77 }));
        let ping = ClientMessage::Ping { nonce: 9, rtt_ms: 42 };
        assert_eq!(ClientMessage::decode(&ping.encode()), Ok(ping));
    }

    #[test]
    fn back_to_lobby_message_round_trips() {
        let bytes = HostMessage::ToLobby.encode();
        assert!(matches!(
            HostMessage::decode(&bytes),
            Ok(HostMessage::ToLobby)
        ));
    }

    #[test]
    fn host_and_client_apply_the_same_tick_stream() {
        let settings = two_player_settings();
        let mode = MatchMode::Deathmatch;
        let seed = 0x1234_abcd;
        let mut host = HostSession::new(0b11);
        let start = host.start_match(settings, mode, seed, [255; MAX_PLAYERS]);

        let mut host_game = Game::with_seed(settings, seed);
        host_game.start_match(mode);
        let mut client = ClientSession::new(1);
        let mut client_game = client.receive_start(&start).unwrap();

        for tick in 0..180 {
            let (p0, p1) = if tick < 120 {
                (0, BTN_RIGHT)
            } else {
                (BTN_LEFT, BTN_RIGHT | BTN_FIRE)
            };
            let pressed = if tick == 130 { BTN_FIRE } else { 0 };
            host.set_input(
                0,
                WireInput {
                    held: p0,
                    pressed: 0,
                },
            )
            .unwrap();
            host.set_input(1, WireInput { held: p1, pressed }).unwrap();
            let mut tick_message = host.next_tick();
            host_tick(&mut host_game, &mut tick_message);
            client
                .receive_tick(&mut client_game, &tick_message)
                .unwrap();
            assert_eq!(
                host_game.state_digest(),
                client_game.state_digest(),
                "diverged after tick {tick}"
            );
        }

        assert_eq!(client.next_tick(), 180);
    }

    #[test]
    fn tick_gap_is_rejected_and_unoccupied_slots_refused() {
        let settings = two_player_settings();
        let mut host = HostSession::new(0b11);
        let start = host.start_match(settings, MatchMode::Deathmatch, 7, [255; MAX_PLAYERS]);
        let mut client = ClientSession::new(1);
        let mut game = client.receive_start(&start).unwrap();
        host.set_input(0, WireInput::default()).unwrap();
        let first = host.next_tick();
        let _skipped = host.next_tick();
        let third = host.next_tick();
        client.receive_tick(&mut game, &first).unwrap();
        assert_eq!(
            client.receive_tick(&mut game, &third),
            Err(NetError::UnexpectedTick {
                expected: 1,
                got: 2
            })
        );
        assert_eq!(
            host.set_input(9, WireInput::default()),
            Err(NetError::BadSlot(9))
        );
    }

    #[test]
    fn three_human_slots_and_multiple_players_on_one_computer() {
        let mut settings = two_player_settings();
        settings.players[2] = PlayerSetup::new(PlayerKind::Human, 6, 74, 76, 75, 3);
        let seed = 0x55aa_1234;
        let mut host = HostSession::new(0b111);
        let start = host.start_match(settings, MatchMode::Deathmatch, seed, [255; MAX_PLAYERS]);
        let mut host_game = Game::with_seed(settings, seed);
        host_game.start_match(MatchMode::Deathmatch);
        let mut a = ClientSession::new(1);
        let mut b = ClientSession::new(2);
        let mut game_a = a.receive_start(&start).unwrap();
        let mut game_b = b.receive_start(&start).unwrap();

        for tick in 0..90u32 {
            host.set_input(
                0,
                WireInput {
                    held: if tick < 45 { BTN_LEFT } else { 0 },
                    pressed: 0,
                },
            )
            .unwrap();
            // One computer drives slots 1 and 2 together.
            host.set_input(
                1,
                WireInput {
                    held: BTN_RIGHT,
                    pressed: 0,
                },
            )
            .unwrap();
            host.set_input(
                2,
                WireInput {
                    held: BTN_FIRE,
                    pressed: if tick == 50 { BTN_FIRE } else { 0 },
                },
            )
            .unwrap();
            let mut message = host.next_tick();
            host_tick(&mut host_game, &mut message);
            a.receive_tick(&mut game_a, &message).unwrap();
            b.receive_tick(&mut game_b, &message).unwrap();
            assert_eq!(host_game.state_digest(), game_a.state_digest());
            assert_eq!(host_game.state_digest(), game_b.state_digest());
        }
    }

    /// A clone of a running game plays on exactly like the original; client
    /// prediction relies on this.
    #[test]
    fn a_cloned_game_plays_on_identically() {
        use crate::sim::settings::{CpuStyle, Personality, PlayerKind, PlayerSetup};
        let mut settings = two_player_settings();
        for slot in 2..8 {
            let mut cpu = PlayerSetup::new(PlayerKind::Cpu, 6, 0, 0, 0, slot as u8 + 1);
            cpu.set_cpu_style(CpuStyle::new(Personality::Balanced, 5));
            settings.players[slot] = cpu;
        }
        let mut original = Game::with_seed(settings, 7);
        original.start_match(MatchMode::Deathmatch);
        let input = |tick: u32| {
            let mut inputs = [WireInput::default(); MAX_PLAYERS];
            inputs[0].held = if tick % 90 < 30 { BTN_LEFT } else { BTN_RIGHT };
            inputs[1].held = BTN_RIGHT | if tick % 50 == 0 { BTN_FIRE } else { 0 };
            inputs[1].pressed = if tick % 50 == 0 { BTN_FIRE } else { 0 };
            inputs
        };
        let mut start = std::time::Instant::now();
        for tick in 0..500 {
            let snap = input_snapshot(&original.settings, &input(tick));
            original.update(TICK_SECONDS, &snap);
        }
        eprintln!("sim: {:?} per tick", start.elapsed() / 500);
        let mut copy = original.clone();
        start = std::time::Instant::now();
        for tick in 500..2500 {
            let snap = input_snapshot(&original.settings, &input(tick));
            original.update(TICK_SECONDS, &snap);
            copy.update(TICK_SECONDS, &snap);
            assert_eq!(original.state_digest(), copy.state_digest(), "tick {tick}");
        }
        assert_eq!(original.grid.cells(), copy.grid.cells());
        eprintln!("2 sims: {:?} per tick", start.elapsed() / 2000);
        let mut ahead = original.clone();
        ahead.predicting = true;
        start = std::time::Instant::now();
        for tick in 0..300 {
            ahead.update(TICK_SECONDS, &input_snapshot(&ahead.settings, &input(tick)));
        }
        eprintln!("predicted tick: {:?}", start.elapsed() / 300);
        start = std::time::Instant::now();
        for _ in 0..100 {
            std::hint::black_box(original.clone());
        }
        eprintln!("clone: {:?}", start.elapsed() / 100);
    }

    /// A client with 100 ms of latency each way never sees its own worm jump
    /// back: the predicted position moves smoothly and ends up where the host
    /// puts the worm.
    #[test]
    fn client_prediction_keeps_the_local_worm_smooth() {
        use crate::online::Prediction;
        use std::collections::VecDeque;
        let mut settings = two_player_settings();
        settings.players[2] = crate::sim::settings::PlayerSetup::new(PlayerKind::Human, 6, 0, 1, 2, 3);
        settings.players[2].kind = PlayerKind::Off;
        settings.game_count_index = 8;
        let mut host = HostSession::new(0b11);
        let start = host.start_match(settings, MatchMode::Deathmatch, 21, [255; MAX_PLAYERS]);
        let mut host_game = Game::with_seed(settings, 21);
        host_game.start_match(MatchMode::Deathmatch);
        let mut client = ClientSession::new(1);
        let mut confirmed = client.receive_start(&start).unwrap();
        let mut pred = Prediction::default();
        let delay = 6usize; // frames each way
        pred.lead_target = 2 * delay + 1;
        let mut to_host: VecDeque<(usize, WireInput)> = VecDeque::new();
        let mut to_client: VecDeque<(usize, HostMessage)> = VecDeque::new();
        let mut last = None;
        let mut worst = 0.0_f64;
        let mut samples = 0;
        let mut last_alive = 0;
        let mut sent = WireInput::default();
        // The wifi hiccups: nothing gets through for 40 frames, then everything at once.
        let stalled = |at: usize| if (300..340).contains(&(at % 400)) { at - at % 400 + 340 } else { at };
        for frame in 0..4000usize {
            // The client steers: new direction every 45 frames, fire now and then.
            let held = match (frame / 12) % 10 {
                0 => BTN_LEFT,
                5 => BTN_RIGHT,
                _ => 0,
            };
            let fire = frame % 97 == 0;
            let input = WireInput {
                held: held | if fire { BTN_FIRE } else { 0 },
                pressed: if fire { BTN_FIRE } else { 0 },
            };
            if input != sent {
                to_host.push_back((stalled(frame + delay), input));
                sent = input;
            }
            if fire {
                pred.pending_pressed[1] = true;
            }
            // Host side.
            while to_host.front().is_some_and(|(at, _)| *at <= frame) {
                let (_, input) = to_host.pop_front().unwrap();
                host.set_input(1, input).unwrap();
            }
            let host_fire = frame % 53 == 0;
            host.set_input(
                0,
                WireInput {
                    held: BTN_RIGHT | if host_fire { BTN_FIRE } else { 0 },
                    pressed: if host_fire { BTN_FIRE } else { 0 },
                },
            )
            .unwrap();
            let host_paused = (100..160).contains(&(frame % 400));
            if !host_paused {
                let mut message = host.next_tick();
                host_tick(&mut host_game, &mut message);
                to_client.push_back((stalled(frame + delay), message));
            }
            // Client side.
            while to_client.front().is_some_and(|(at, _)| *at <= frame) {
                let (_, message) = to_client.pop_front().unwrap();
                client.receive_tick(&mut confirmed, &message).unwrap();
                if let HostMessage::Tick { inputs, .. } = &message {
                    pred.on_confirmed_tick(inputs);
                }
            }
            let told = frame >= delay && (100..160).contains(&((frame - delay) % 400));
            pred.frozen = told;
            let shown = pred.play_ahead(&mut confirmed, TICK_SECONDS, &[(1, sent)]);
            if shown.phase == crate::sim::Phase::Playing && shown.worms[1].alive {
                let pos = (shown.worms[1].x, shown.worms[1].y);
                if let Some((lx, ly)) = last {
                    let jump = ((pos.0 - lx) as f64).hypot(pos.1 - ly);
                    // The end of a stall may correct the worm a little (the
                    // host got the controls late); nothing else may.
                    if jump > 3.0 {
                        eprintln!("jump {jump:.1} at {}", frame % 400);
                    }
                    if !(340..346).contains(&(frame % 400)) {
                        worst = worst.max(jump);
                    }
                }
                last = Some(pos);
                samples += 1;
                last_alive = frame;
            } else {
                last = None;
            }
        }
        eprintln!("largest step of the local worm: {worst:.2} px over {samples} frames, alive until {last_alive}");
        assert!(worst < 3.0, "the local worm jumped {worst} px in one frame");
    }

    /// While the host is paused no ticks flow and the client plays nothing
    /// ahead; after the resume both simulations are identical again.
    #[test]
    fn host_pause_keeps_client_in_sync_after_resume() {
        use crate::online::Prediction;
        let mut settings = two_player_settings();
        settings.game_count_index = 8;
        let mut host = HostSession::new(0b11);
        let start = host.start_match(settings, MatchMode::Deathmatch, 5, [255; MAX_PLAYERS]);
        let mut host_game = Game::with_seed(settings, 5);
        host_game.start_match(MatchMode::Deathmatch);
        let mut client = ClientSession::new(1);
        let mut confirmed = client.receive_start(&start).unwrap();
        let mut pred = Prediction::default();
        let mut shown_while_paused = None;
        let mut paused_digest = None;
        for frame in 0..600usize {
            let paused = (200..300).contains(&frame);
            let held = if (frame / 10) % 2 == 0 { BTN_LEFT } else { BTN_RIGHT };
            let input = WireInput { held, pressed: 0 };
            host.set_input(0, WireInput { held: BTN_RIGHT, pressed: 0 }).unwrap();
            host.set_input(1, input).unwrap();
            if !paused {
                let mut message = host.next_tick();
                host_tick(&mut host_game, &mut message);
                client.receive_tick(&mut confirmed, &message).unwrap();
                if let HostMessage::Tick { inputs, .. } = &message {
                    pred.on_confirmed_tick(inputs);
                }
            }
            pred.frozen = paused;
            let shown = pred.play_ahead(&mut confirmed, TICK_SECONDS, &[(1, input)]);
            if frame == 230 {
                shown_while_paused = Some(shown.state_digest());
                paused_digest = Some(confirmed.state_digest());
            }
            if frame == 290 {
                assert_eq!(shown_while_paused, Some(shown.state_digest()), "the client moved while paused");
                assert_eq!(paused_digest, Some(confirmed.state_digest()));
            }
        }
        assert_eq!(host_game.state_digest(), confirmed.state_digest());
    }
}
