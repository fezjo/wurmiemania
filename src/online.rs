//! Lobby and match state for online play. Transport details live in
//! `net_bridge`; message encoding and tick sessions live in `net`.

use crate::net::{ClientSession, HostMessage, HostSession, WireInput};
use crate::net_bridge::RoomInfo;
use crate::sim::settings::{CpuStyle, PlayerKind, Settings, MAX_PLAYERS};
use crate::sim::{Game, MatchMode};
use std::collections::VecDeque;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum OnlinePhase {
    Menu,
    ConnectingHost,
    ConnectingJoin,
    HostLobby,
    ClientLobby,
    HostMatch,
    ClientMatch,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum OnlineFocus {
    None,
    Code,
    Server,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct LobbyClaim {
    pub owner: u32,
    pub job: u8,
    pub team: u8,
    /// A computer opponent added by the host (`owner` is the host).
    pub cpu: Option<CpuStyle>,
}

#[derive(Clone, Debug)]
pub struct Peer {
    pub id: u32,
    pub connected: bool,
    pub ready: bool,
    /// Frame clock when the room announced this peer (host-side timeout).
    pub since: f64,
}

/// Client-side prediction: the host's ticks drive `confirmed`; what is drawn
/// is a copy of it played on with this computer's own controls for as many
/// ticks as the host needs to hear them and answer (about one round trip).
pub struct Prediction {
    /// The simulation exactly as the host's ticks have advanced it.
    pub confirmed: Option<Box<Game>>,
    /// This computer's inputs for the ticks played ahead, oldest first; entry
    /// 0 is the first tick the host has not confirmed yet.
    pub local_hist: VecDeque<[WireInput; MAX_PLAYERS]>,
    /// The other computers' inputs as of the last confirmed tick, assumed to
    /// hold on.
    pub remote_guess: [WireInput; MAX_PLAYERS],
    /// A fire press waiting for the next predicted tick.
    pub pending_pressed: [bool; MAX_PLAYERS],
    /// The host paused: play nothing ahead.
    pub frozen: bool,
    pub clock: f64,
    pub frame: u32,
    pub rtt: VecDeque<f64>,
    /// Ticks to play ahead (one round trip plus one).
    pub lead_target: usize,
    pub ping_nonce: u32,
    pub ping_sent: Option<(u32, f64)>,
    pub last_ping: f64,
    /// The last measurement, reported to the host with the next ping.
    pub last_rtt_ms: u16,
}

impl Default for Prediction {
    fn default() -> Self {
        Self {
            confirmed: None,
            local_hist: VecDeque::new(),
            remote_guess: [WireInput::default(); MAX_PLAYERS],
            pending_pressed: [false; MAX_PLAYERS],
            frozen: false,
            clock: 0.0,
            frame: 0,
            rtt: VecDeque::new(),
            lead_target: 4,
            ping_nonce: 0,
            ping_sent: None,
            last_ping: 0.0,
            last_rtt_ms: crate::net::RTT_NONE,
        }
    }
}

impl Prediction {
    /// The host confirmed its next tick: that tick is no longer played ahead,
    /// and the other computers are assumed to keep holding what they held.
    pub fn on_confirmed_tick(&mut self, inputs: &[WireInput; MAX_PLAYERS]) {
        self.local_hist.pop_front();
        let mut guess = *inputs;
        for input in &mut guess {
            input.pressed = 0;
        }
        self.remote_guess = guess;
    }

    /// The roster changed: what was played ahead no longer applies.
    pub fn forget_ahead(&mut self) {
        self.pending_pressed = [false; MAX_PLAYERS];
        self.local_hist.clear();
    }

    /// Play `confirmed` ahead with this computer's current controls `local`
    /// (one entry per player it owns) and return the state to show.
    /// `confirmed` is only read, apart from its sound queue, which is handed
    /// to the returned game so sounds stay those of confirmed events.
    pub fn play_ahead(
        &mut self,
        confirmed: &mut Game,
        dt: f64,
        local: &[(usize, WireInput)],
    ) -> Game {
        self.frame = self.frame.wrapping_add(1);
        self.clock = (self.clock + dt).min(0.25);
        let mut fresh = 0usize;
        while self.clock >= crate::net::TICK_SECONDS {
            self.clock -= crate::net::TICK_SECONDS;
            fresh += 1;
        }
        let lead = self.local_hist.len();
        if lead + fresh < self.lead_target {
            // Build the lead up (a little faster than real time).
            fresh += 1;
        } else if lead + fresh > self.lead_target + 3 && fresh > 0 && self.frame % 6 == 0 {
            fresh -= 1;
        }
        fresh = fresh.min(Self::MAX_LEAD.saturating_sub(lead));
        if self.frozen {
            fresh = 0;
        }
        if confirmed.bots_only() {
            // Every human is dead: nothing of ours to play ahead.
            self.local_hist.clear();
            fresh = 0;
        }
        for _ in 0..fresh {
            let mut entry = [WireInput::default(); MAX_PLAYERS];
            for &(slot, input) in local {
                entry[slot].held = input.held;
                entry[slot].pressed = if self.pending_pressed[slot] {
                    crate::net::BTN_FIRE
                } else {
                    0
                };
                self.pending_pressed[slot] = false;
            }
            self.local_hist.push_back(entry);
        }
        let sounds = std::mem::take(&mut confirmed.pending_sounds);
        let mut ahead = confirmed.clone();
        ahead.predicting = true;
        for entry in &self.local_hist {
            let mut inputs = self.remote_guess;
            for &(slot, _) in local {
                inputs[slot] = entry[slot];
            }
            let snap = crate::net::input_snapshot(&ahead.settings, &inputs);
            ahead.update(crate::net::TICK_SECONDS, &snap);
        }
        ahead.predicting = false;
        ahead.pending_sounds = sounds;
        ahead
    }

    /// Longest stretch played ahead of the host (1.5 s); beyond it the local
    /// worm waits for the connection.
    pub const MAX_LEAD: usize = 90;

    /// Fold one measured round trip (seconds) into the lead.
    pub fn add_rtt(&mut self, seconds: f64) {
        self.rtt.push_back(seconds);
        while self.rtt.len() > 7 {
            self.rtt.pop_front();
        }
        let mut sorted: Vec<f64> = self.rtt.iter().copied().collect();
        sorted.sort_by(|a, b| a.total_cmp(b));
        let median = sorted[sorted.len() / 2];
        self.lead_target = ((median * 60.0).ceil() as usize + 1).clamp(1, 30);
    }
}

pub struct OnlineState {
    pub pred: Prediction,
    /// Round-trip history behind the latency overlay (palette command).
    pub latency: crate::latency::LatencyMonitor,
    pub phase: OnlinePhase,
    /// Empty means automatic (`?signal=` / saved / same host / localhost).
    pub server_url: String,
    pub server_display: String,
    /// Address of the signalling server this computer started for hosting.
    /// A CPU row whose difficulty popup is open: the slot and the local player
    /// record to restore afterwards (the popup edits the local record).
    pub cpu_edit: Option<(usize, crate::sim::settings::PlayerSetup)>,
    /// Local CPU records borrowed as humans while their colour is claimed
    /// here; given back on release or when the lobby ends.
    pub borrowed: [Option<crate::sim::settings::PlayerSetup>; MAX_PLAYERS],
    pub local_server: Option<std::net::SocketAddr>,
    pub code_input: String,
    pub focus: OnlineFocus,
    pub room: Option<String>,
    pub rooms: Vec<RoomInfo>,
    pub browse_connected: bool,
    /// Client lobby: direct data channel to the host is open.
    pub client_connected: bool,
    pub last_room_refresh: f64,
    pub self_peer: u32,
    pub peers: Vec<Peer>,
    pub error: Option<String>,
    pub status: String,
    pub mode: MatchMode,
    pub settings: Settings,
    pub host_session: Option<HostSession>,
    pub client_session: Option<ClientSession>,
    /// Lobby roster: owner computer + per-player job/team for every color.
    pub claims: [Option<LobbyClaim>; MAX_PLAYERS],
    /// Frozen ownership for the running match.
    pub match_owners: [u8; MAX_PLAYERS],
    pub local_ready: bool,
    pub lobby_dirty: bool,
    /// HostMessage::Tick values received from the host, applied in tick order.
    pub incoming_ticks: Vec<HostMessage>,
    pub tick_accumulator: f64,
    /// The host has paused the match (host: this computer did; client: told).
    pub paused: bool,
    pub input_seq: u32,
    pub last_sent_input: Option<Vec<(u8, WireInput)>>,
    pub prev_fire: [bool; MAX_PLAYERS],
    pub peer_input_seq: Vec<(u32, u32)>,
    /// Last lobby payload sent to each connected peer (host side).
    pub last_lobby_sent: Vec<(u32, Vec<u8>)>,
}

impl Default for OnlineState {
    fn default() -> Self {
        Self {
            pred: Prediction::default(),
            latency: Default::default(),
            phase: OnlinePhase::Menu,
            server_url: String::new(),
            server_display: "automatic".to_string(),
            cpu_edit: None,
            borrowed: [None; MAX_PLAYERS],
            local_server: None,
            code_input: String::new(),
            focus: OnlineFocus::None,
            room: None,
            rooms: Vec::new(),
            browse_connected: false,
            client_connected: false,
            last_room_refresh: 0.0,
            self_peer: 0,
            peers: Vec::new(),
            error: None,
            status: String::new(),
            mode: MatchMode::Deathmatch,
            settings: Settings::default(),
            host_session: None,
            client_session: None,
            claims: [None; MAX_PLAYERS],
            match_owners: [255; MAX_PLAYERS],
            local_ready: false,
            lobby_dirty: false,
            incoming_ticks: Vec::new(),
            tick_accumulator: 0.0,
            paused: false,
            input_seq: 0,
            last_sent_input: None,
            prev_fire: [false; MAX_PLAYERS],
            peer_input_seq: Vec::new(),
            last_lobby_sent: Vec::new(),
        }
    }
}

impl OnlineState {
    pub fn in_lobby(&self) -> bool {
        matches!(
            self.phase,
            OnlinePhase::HostLobby | OnlinePhase::ClientLobby
        )
    }

    pub fn in_match(&self) -> bool {
        matches!(
            self.phase,
            OnlinePhase::HostMatch | OnlinePhase::ClientMatch
        )
    }

    pub fn is_host(&self) -> bool {
        matches!(
            self.phase,
            OnlinePhase::ConnectingHost | OnlinePhase::HostLobby | OnlinePhase::HostMatch
        )
    }

    pub fn clear_lobby(&mut self) {
        self.phase = OnlinePhase::Menu;
        self.room = None;
        self.rooms.clear();
        self.browse_connected = false;
        self.client_connected = false;
        self.peers.clear();
        self.error = None;
        self.status.clear();
        self.focus = OnlineFocus::None;
        self.host_session = None;
        self.client_session = None;
        self.claims = [None; MAX_PLAYERS];
        self.match_owners = [255; MAX_PLAYERS];
        self.local_ready = false;
        self.lobby_dirty = false;
        self.incoming_ticks.clear();
        self.tick_accumulator = 0.0;
        self.input_seq = 0;
        self.last_sent_input = None;
        self.prev_fire = [false; MAX_PLAYERS];
        self.peer_input_seq.clear();
        self.last_lobby_sent.clear();
        self.latency.reset();
        self.paused = false;
        self.pred = Prediction::default();
    }
}

pub fn human_slots(settings: &Settings) -> Vec<usize> {
    (0..MAX_PLAYERS)
        .filter(|&i| settings.players[i].kind == PlayerKind::Human)
        .collect()
}

/// Assign the host to the first human slot and connected joiners, in peer-id
/// order, to the remaining human slots.
pub fn assignments(settings: &Settings, peers: &[Peer]) -> (Option<usize>, Vec<(u32, usize)>) {
    let humans = human_slots(settings);
    let host_slot = humans.first().copied();
    let mut remaining = humans.into_iter().skip(1);
    let mut joiners: Vec<&Peer> = peers.iter().filter(|peer| peer.connected).collect();
    joiners.sort_by_key(|peer| peer.id);
    let assigned = joiners
        .into_iter()
        .filter_map(|peer| remaining.next().map(|slot| (peer.id, slot)))
        .collect();
    (host_slot, assigned)
}

pub fn slot_for_peer(assignments: &[(u32, usize)], peer: u32) -> Option<usize> {
    assignments
        .iter()
        .find_map(|&(id, slot)| (id == peer).then_some(slot))
}

/// Match config as both peers will use it. The legacy binary encoding does not
/// carry every TOML-only option, so normalising through it keeps host and
/// clients on the exact same settings.
pub fn owned_slots(claims: &[Option<LobbyClaim>; MAX_PLAYERS], owner: u32) -> Vec<usize> {
    claims
        .iter()
        .enumerate()
        .filter_map(|(slot, claim)| (claim.map(|claim| claim.owner) == Some(owner)).then_some(slot))
        .collect()
}

/// Build the synced match config from the host's global rules and the lobby
/// rosters. Keys in this copy are fixed internal markers; actual controls stay
/// local to each computer.
pub fn compose_settings(base: Settings, claims: &[Option<LobbyClaim>; MAX_PLAYERS]) -> Settings {
    let mut settings = normalized(base);
    for slot in 0..MAX_PLAYERS {
        if let Some(claim) = claims[slot] {
            let mut player = settings.players[slot];
            player.kind = PlayerKind::Human;
            player.job = claim.job;
            player.team = claim.team;
            player.key_left = 0;
            player.key_right = 1;
            player.key_fire = 2;
            player.reserved = [0; 6];
            if let Some(style) = claim.cpu {
                player.kind = PlayerKind::Cpu;
                player.set_cpu_style(style);
            }
            settings.players[slot] = player;
        } else {
            settings.players[slot] = crate::sim::settings::PlayerSetup::new(
                PlayerKind::Off,
                0xff,
                0,
                0,
                0,
                (slot as u8 + 1).min(14),
            );
        }
    }
    normalized(settings)
}

/// `settings` with this computer's own options set to fixed values, so two
/// copies compare equal when they describe the same match.
pub fn match_relevant(mut settings: Settings) -> Settings {
    let fixed = Settings::default();
    settings.sounds = fixed.sounds;
    settings.background_effect = fixed.background_effect;
    settings.speech = fixed.speech;
    settings.music = fixed.music;
    settings.stereo_swap = fixed.stereo_swap;
    settings.volume = fixed.volume;
    settings.per_keyboard = fixed.per_keyboard;
    settings.bot_speedup = fixed.bot_speedup;
    settings
}

pub fn normalized(settings: Settings) -> Settings {
    Settings::decode(&settings.encode()).unwrap_or(settings)
}

#[cfg(test)]
mod tests {
    use super::*;

    fn peer(id: u32, connected: bool) -> Peer {
        Peer {
            id,
            connected,
            ready: true,
            since: 0.0,
        }
    }

    #[test]
    fn assignments_fill_host_then_connected_joiners_in_order() {
        let mut settings = Settings::default();
        settings.players[0].kind = PlayerKind::Human;
        settings.players[1].kind = PlayerKind::Human;
        settings.players[2].kind = PlayerKind::Human;
        for player in settings.players.iter_mut().skip(3) {
            player.kind = PlayerKind::Off;
        }
        let peers = vec![peer(2, true), peer(1, true), peer(3, false), peer(4, true)];
        let (host, assigned) = assignments(&settings, &peers);
        assert_eq!(host, Some(0));
        assert_eq!(assigned, vec![(1, 1), (2, 2)]);
        assert_eq!(slot_for_peer(&assigned, 1), Some(1));
        assert_eq!(slot_for_peer(&assigned, 3), None);
        assert_eq!(slot_for_peer(&assigned, 4), None);
    }

    #[test]
    fn the_hosts_simulation_rules_reach_the_match_settings() {
        let mut base = Settings::default();
        base.rockets_ignore_teammates = false;
        base.infernal_follows_heading = false;
        let composed = compose_settings(base, &[None; MAX_PLAYERS]);
        assert!(!composed.rockets_ignore_teammates);
        assert!(!composed.infernal_follows_heading);
        assert!(composed.symmetric_probe);
    }

    #[test]
    fn leaving_the_lobby_forgets_a_pause_and_the_prediction() {
        let mut state = OnlineState::default();
        state.paused = true;
        state.pred.local_hist.push_back([WireInput::default(); MAX_PLAYERS]);
        state.pred.confirmed = Some(Box::new(Game::new(Settings::default())));
        state.clear_lobby();
        assert!(!state.paused, "a stale pause shows PAUSED in the next offline match");
        assert!(state.pred.confirmed.is_none() && state.pred.local_hist.is_empty());
    }

    #[test]
    fn only_match_settings_count_as_a_rules_change() {
        let base = Settings::default();
        let mut louder = base;
        louder.volume = 90;
        louder.music = !base.music;
        louder.sounds = !base.sounds;
        assert_eq!(match_relevant(base), match_relevant(louder));
        let mut faster = base;
        faster.constant_speed_index = 9;
        assert_ne!(match_relevant(base), match_relevant(faster));
        let mut rule = base;
        rule.rockets_ignore_teammates = !base.rockets_ignore_teammates;
        assert_ne!(match_relevant(base), match_relevant(rule));
    }
}
