//! Lobby and match state for online play. Transport details live in
//! `net_bridge`; message encoding and tick sessions live in `net`.

use crate::net::{ClientSession, HostMessage, HostSession, WireInput};
use crate::net_bridge::RoomInfo;
use crate::sim::settings::{CpuStyle, PlayerKind, Settings, MAX_PLAYERS};
use crate::sim::MatchMode;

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

pub struct OnlineState {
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
}
