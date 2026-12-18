//! Minimal WebSocket signalling for WurmieMania online rooms.
//!
//! This service never carries simulation ticks or game state. A browser creates
//! a room, other browsers join by code, and the server forwards opaque
//! offer/answer/ICE messages between them. Gameplay then runs directly over
//! WebRTC data channels.

use std::collections::HashMap;
use std::net::SocketAddr;
use std::sync::{Arc, Mutex};

use axum::extract::ws::{Message, WebSocket, WebSocketUpgrade};
use axum::extract::State;
use axum::response::Response;
use axum::routing::get;
use axum::{Json, Router};
use serde_json::{json, Value};
use tokio::sync::mpsc::{self, UnboundedReceiver, UnboundedSender};

const MAX_ROOM_PEERS: u32 = 15; // host + 14 players
const CODE_ALPHABET: &[u8] = b"ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const CODE_LEN: usize = 4;

type Tx = UnboundedSender<String>;

#[derive(Clone, Default)]
struct Hub {
    rooms: Arc<Mutex<HashMap<String, Room>>>,
}

struct Room {
    peers: HashMap<u32, Tx>,
    next_peer: u32,
    locked: bool,
}

#[derive(Debug, PartialEq, Eq)]
enum HubError {
    AlreadyInRoom,
    RoomNotFound,
    RoomFull,
    RoomLocked,
    NotInRoom,
    PeerNotFound,
    BadRequest(&'static str),
}

impl HubError {
    fn message(&self) -> &'static str {
        match self {
            HubError::AlreadyInRoom => "already in a room",
            HubError::RoomNotFound => "room not found",
            HubError::RoomFull => "room is full",
            HubError::RoomLocked => "match already started",
            HubError::NotInRoom => "not in a room",
            HubError::PeerNotFound => "peer not found",
            HubError::BadRequest(text) => text,
        }
    }
}

fn send(tx: &Tx, message: Value) {
    let _ = tx.send(message.to_string());
}

fn normalize_code(code: &str) -> Result<String, HubError> {
    let code = code.trim().to_ascii_uppercase();
    if code.len() != CODE_LEN || !code.bytes().all(|b| CODE_ALPHABET.contains(&b)) {
        return Err(HubError::BadRequest("invalid room code"));
    }
    Ok(code)
}

impl Hub {
    fn create(&self, tx: Tx) -> Result<String, HubError> {
        let mut rooms = self.rooms.lock().unwrap_or_else(|err| err.into_inner());
        let mut code = String::with_capacity(CODE_LEN);
        for _ in 0..64 {
            code.clear();
            for _ in 0..CODE_LEN {
                code.push(CODE_ALPHABET[fastrand::usize(..CODE_ALPHABET.len())] as char);
            }
            if !rooms.contains_key(&code) {
                break;
            }
        }
        if rooms.contains_key(&code) {
            return Err(HubError::BadRequest("could not allocate room code"));
        }
        let host = tx.clone();
        rooms.insert(
            code.clone(),
            Room {
                peers: HashMap::from([(0, tx)]),
                next_peer: 1,
                locked: false,
            },
        );
        send(&host, json!({"type": "created", "room": code, "peer": 0}));
        Ok(code)
    }

    /// Join an existing room. The host is peer 0 and every joiner gets a new
    /// peer id. Returns `(peer, host)`.
    fn join(&self, code: &str, tx: Tx) -> Result<(u32, u32), HubError> {
        let code = normalize_code(code)?;
        let mut rooms = self.rooms.lock().unwrap_or_else(|err| err.into_inner());
        let room = rooms.get_mut(&code).ok_or(HubError::RoomNotFound)?;
        if room.locked {
            return Err(HubError::RoomLocked);
        }
        if room.peers.len() as u32 >= MAX_ROOM_PEERS {
            return Err(HubError::RoomFull);
        }
        let peer = room.next_peer;
        room.next_peer += 1;
        room.peers.insert(peer, tx.clone());
        if let Some(host) = room.peers.get(&0) {
            send(host, json!({"type": "peer_joined", "peer": peer}));
        }
        send(
            &tx,
            json!({"type": "joined", "room": code, "peer": peer, "host": 0}),
        );
        Ok((peer, 0))
    }

    fn relay(&self, code: &str, from: u32, to: u32, data: Value) -> Result<(), HubError> {
        let rooms = self.rooms.lock().unwrap_or_else(|err| err.into_inner());
        let room = rooms.get(code).ok_or(HubError::RoomNotFound)?;
        if !room.peers.contains_key(&from) {
            return Err(HubError::NotInRoom);
        }
        let target = room.peers.get(&to).ok_or(HubError::PeerNotFound)?;
        send(
            target,
            json!({"type": "signal", "from": from, "data": data}),
        );
        Ok(())
    }

    fn list_rooms(&self) -> Vec<(String, usize)> {
        let rooms = self.rooms.lock().unwrap_or_else(|err| err.into_inner());
        let mut open: Vec<(String, usize)> = rooms
            .iter()
            .filter(|(_, room)| !room.locked)
            .map(|(code, room)| (code.clone(), room.peers.len()))
            .collect();
        open.sort_by(|a, b| a.0.cmp(&b.0));
        open
    }

    fn lock_room(&self, code: &str, peer: u32, locked: bool) -> Result<(), HubError> {
        let mut rooms = self.rooms.lock().unwrap_or_else(|err| err.into_inner());
        let room = rooms.get_mut(code).ok_or(HubError::RoomNotFound)?;
        if peer != 0 || !room.peers.contains_key(&0) {
            return Err(HubError::BadRequest("only the host can lock the room"));
        }
        room.locked = locked;
        Ok(())
    }

    fn kick(&self, code: &str, from: u32, peer: u32) -> Result<(), HubError> {
        let mut rooms = self.rooms.lock().unwrap_or_else(|err| err.into_inner());
        let room = rooms.get_mut(code).ok_or(HubError::RoomNotFound)?;
        if from != 0 {
            return Err(HubError::BadRequest("only the host can remove a computer"));
        }
        if peer == 0 || !room.peers.contains_key(&peer) {
            return Err(HubError::PeerNotFound);
        }
        if let Some(target) = room.peers.remove(&peer) {
            send(&target, json!({"type": "room_closed"}));
        }
        for tx in room.peers.values() {
            send(tx, json!({"type": "peer_left", "peer": peer}));
        }
        Ok(())
    }

    fn leave(&self, code: &str, peer: u32) {
        let mut rooms = self.rooms.lock().unwrap_or_else(|err| err.into_inner());
        let Some(room) = rooms.get_mut(code) else {
            return;
        };
        if room.peers.remove(&peer).is_none() {
            return;
        }
        if peer == 0 {
            for tx in room.peers.values() {
                send(tx, json!({"type": "room_closed"}));
            }
            rooms.remove(code);
        } else {
            for tx in room.peers.values() {
                send(tx, json!({"type": "peer_left", "peer": peer}));
            }
        }
    }
}

struct Connection {
    hub: Hub,
    tx: Tx,
    membership: Option<(String, u32)>,
}

impl Connection {
    fn send_error(&self, message: &str) {
        send(&self.tx, json!({"type": "error", "message": message}));
    }

    fn handle_text(&mut self, text: &str) {
        let message: Value = match serde_json::from_str(text) {
            Ok(value) => value,
            Err(_) => {
                self.send_error("invalid json");
                return;
            }
        };
        let kind = message.get("type").and_then(Value::as_str).unwrap_or("");
        match kind {
            "create" => {
                if self.membership.is_some() {
                    self.send_error(HubError::AlreadyInRoom.message());
                    return;
                }
                match self.hub.create(self.tx.clone()) {
                    Ok(code) => self.membership = Some((code, 0)),
                    Err(err) => self.send_error(err.message()),
                }
            }
            "join" => {
                if self.membership.is_some() {
                    self.send_error(HubError::AlreadyInRoom.message());
                    return;
                }
                let code = match message.get("room").and_then(Value::as_str) {
                    Some(code) => code,
                    None => {
                        self.send_error("missing room code");
                        return;
                    }
                };
                match self.hub.join(code, self.tx.clone()) {
                    Ok((peer, _host)) => {
                        let normalized = code.trim().to_ascii_uppercase();
                        self.membership = Some((normalized, peer));
                    }
                    Err(err) => self.send_error(err.message()),
                }
            }
            "signal" => {
                let Some((code, from)) = self.membership.clone() else {
                    self.send_error(HubError::NotInRoom.message());
                    return;
                };
                let Some(to) = message.get("to").and_then(Value::as_u64) else {
                    self.send_error("missing target peer");
                    return;
                };
                let Some(data) = message.get("data") else {
                    self.send_error("missing signal data");
                    return;
                };
                if let Err(err) = self.hub.relay(&code, from, to as u32, data.clone()) {
                    self.send_error(err.message());
                }
            }
            "list" => {
                let rooms: Vec<Value> = self
                    .hub
                    .list_rooms()
                    .into_iter()
                    .map(|(code, players)| json!({"room": code, "players": players}))
                    .collect();
                send(&self.tx, json!({"type": "rooms", "rooms": rooms}));
            }
            "kick" => {
                let Some((code, peer)) = self.membership.clone() else {
                    self.send_error(HubError::NotInRoom.message());
                    return;
                };
                let Some(target) = message.get("peer").and_then(Value::as_u64) else {
                    self.send_error("missing target peer");
                    return;
                };
                if let Err(err) = self.hub.kick(&code, peer, target as u32) {
                    self.send_error(err.message());
                }
            }
            "lock" => {
                let Some((code, peer)) = self.membership.clone() else {
                    self.send_error(HubError::NotInRoom.message());
                    return;
                };
                let locked = message
                    .get("locked")
                    .and_then(Value::as_bool)
                    .unwrap_or(true);
                if let Err(err) = self.hub.lock_room(&code, peer, locked) {
                    self.send_error(err.message());
                }
            }
            "leave" => {
                if let Some((code, peer)) = self.membership.take() {
                    self.hub.leave(&code, peer);
                }
            }
            _ => self.send_error("unknown message type"),
        }
    }
}

async fn ws_handler(ws: WebSocketUpgrade, State(hub): State<Hub>) -> Response {
    ws.on_upgrade(move |socket| handle_socket(socket, hub))
}

async fn handle_socket(mut socket: WebSocket, hub: Hub) {
    let (tx, mut rx): (Tx, UnboundedReceiver<String>) = mpsc::unbounded_channel();
    let mut connection = Connection {
        hub: hub.clone(),
        tx,
        membership: None,
    };

    loop {
        tokio::select! {
            outbound = rx.recv() => {
                let Some(text) = outbound else { break };
                if socket.send(Message::Text(text.into())).await.is_err() {
                    break;
                }
            }
            inbound = socket.recv() => {
                match inbound {
                    Some(Ok(Message::Text(text))) => connection.handle_text(text.as_str()),
                    Some(Ok(Message::Ping(payload))) => {
                        if socket.send(Message::Pong(payload)).await.is_err() {
                            break;
                        }
                    }
                    Some(Ok(Message::Close(_))) | None => break,
                    Some(Err(_)) => break,
                    Some(Ok(_)) => {}
                }
            }
        }
    }

    if let Some((code, peer)) = connection.membership.take() {
        hub.leave(&code, peer);
    }
}

async fn health(State(hub): State<Hub>) -> Json<Value> {
    let rooms = hub
        .rooms
        .lock()
        .unwrap_or_else(|err| err.into_inner())
        .len();
    Json(json!({"ok": true, "rooms": rooms}))
}

/// Bind the signalling listener on `addr` and serve it on a background
/// thread. Returns the bound address (useful with port 0).
pub fn spawn(addr: SocketAddr) -> std::io::Result<SocketAddr> {
    let listener = std::net::TcpListener::bind(addr)?;
    listener.set_nonblocking(true)?;
    let bound = listener.local_addr()?;
    std::thread::Builder::new()
        .name("wm-signal-server".into())
        .spawn(move || {
            let runtime = match tokio::runtime::Builder::new_multi_thread()
                .worker_threads(1)
                .enable_all()
                .build()
            {
                Ok(runtime) => runtime,
                Err(_) => return,
            };
            runtime.block_on(async move {
                let Ok(listener) = tokio::net::TcpListener::from_std(listener) else {
                    return;
                };
                let _ = axum::serve(listener, router()).await;
            });
        })?;
    Ok(bound)
}

fn router() -> Router {
    Router::new()
        .route("/", get(health))
        .route("/ws", get(ws_handler))
        .with_state(Hub::default())
}

/// Run a dedicated signalling server until the process is killed.
pub fn run_dedicated(addr: SocketAddr) -> std::io::Result<()> {
    let bound = spawn(addr)?;
    eprintln!("wurmiemania signalling listening on ws://{bound}/ws");
    loop {
        std::thread::park();
    }
}

/// [`lan_address`], looked up once (the answer does not change while playing).
pub fn lan_address_cached() -> Option<std::net::IpAddr> {
    static ADDRESS: std::sync::OnceLock<Option<std::net::IpAddr>> = std::sync::OnceLock::new();
    *ADDRESS.get_or_init(lan_address)
}

/// `ws://localhost:8787/ws` shown with this computer's network address, which
/// is what other computers have to type. Anything else is returned as is.
pub fn shown_address(url: &str) -> String {
    let local = ["localhost", "127.0.0.1", "[::1]"];
    for name in local {
        if let Some(rest) = url.strip_prefix("ws://").and_then(|r| r.strip_prefix(name)) {
            if let Some(ip) = lan_address_cached() {
                return format!("ws://{ip}{rest}");
            }
        }
    }
    url.to_string()
}

/// Best guess of this computer's address on the local network.
pub fn lan_address() -> Option<std::net::IpAddr> {
    let socket = std::net::UdpSocket::bind("0.0.0.0:0").ok()?;
    // No packet is sent: connecting a UDP socket only picks the outgoing interface.
    socket.connect("192.0.2.1:9").ok()?;
    Some(socket.local_addr().ok()?.ip())
}

#[cfg(test)]
mod tests {
    use super::*;

    fn take_json(rx: &mut UnboundedReceiver<String>) -> Value {
        serde_json::from_str(&rx.try_recv().expect("expected a message")).unwrap()
    }

    #[test]
    fn create_join_relay_and_close() {
        let hub = Hub::default();
        let (host_tx, mut host_rx) = mpsc::unbounded_channel();
        let code = hub.create(host_tx).unwrap();
        assert_eq!(take_json(&mut host_rx)["type"], "created");

        let (joiner_tx, mut joiner_rx) = mpsc::unbounded_channel();
        let (peer, host) = hub.join(&code.to_lowercase(), joiner_tx).unwrap();
        assert_eq!((peer, host), (1, 0));
        assert_eq!(take_json(&mut host_rx)["peer"], 1);
        let joined = take_json(&mut joiner_rx);
        assert_eq!(joined["type"], "joined");
        assert_eq!(joined["peer"], 1);

        let data = json!({"sdp": "opaque"});
        hub.relay(&code, 1, 0, data.clone()).unwrap();
        let signal = take_json(&mut host_rx);
        assert_eq!(signal["type"], "signal");
        assert_eq!(signal["from"], 1);
        assert_eq!(signal["data"], data);
        hub.relay(&code, 0, 1, data.clone()).unwrap();
        assert_eq!(take_json(&mut joiner_rx)["data"], data);

        hub.leave(&code, 0);
        assert_eq!(take_json(&mut joiner_rx)["type"], "room_closed");
        let (other_tx, _other_rx) = mpsc::unbounded_channel();
        assert_eq!(hub.join(&code, other_tx), Err(HubError::RoomNotFound));
    }

    #[test]
    fn join_errors_and_peer_leave() {
        let hub = Hub::default();
        let (other_tx, _other_rx) = mpsc::unbounded_channel();
        assert_eq!(
            hub.join("ABCD", other_tx.clone()),
            Err(HubError::RoomNotFound)
        );
        assert_eq!(
            hub.join("AB1D", other_tx.clone()),
            Err(HubError::BadRequest("invalid room code"))
        );

        let (host_tx, mut host_rx) = mpsc::unbounded_channel();
        let code = hub.create(host_tx).unwrap();
        let _ = take_json(&mut host_rx);
        let (a_tx, mut a_rx) = mpsc::unbounded_channel();
        let (b_tx, _b_rx) = mpsc::unbounded_channel();
        hub.join(&code, a_tx).unwrap();
        hub.join(&code, b_tx).unwrap();
        let _ = take_json(&mut host_rx);
        let _ = take_json(&mut a_rx);
        let _ = take_json(&mut host_rx);
        hub.leave(&code, 1);
        assert_eq!(take_json(&mut host_rx)["type"], "peer_left");
        // The signal from a departed peer is refused.
        assert_eq!(hub.relay(&code, 1, 0, json!({})), Err(HubError::NotInRoom));
    }
    #[test]
    fn host_can_unlock_a_room_after_the_match() {
        let hub = Hub::default();
        let (host_tx, _host_rx) = mpsc::unbounded_channel();
        let code = hub.create(host_tx).unwrap();
        hub.lock_room(&code, 0, true).unwrap();
        hub.lock_room(&code, 0, false).unwrap();
        let (other_tx, _other_rx) = mpsc::unbounded_channel();
        assert!(hub.join(&code, other_tx).is_ok());
    }

    #[test]
    fn locked_room_rejects_new_joiners() {
        let hub = Hub::default();
        let (host_tx, _host_rx) = mpsc::unbounded_channel();
        let code = hub.create(host_tx).unwrap();
        hub.lock_room(&code, 0, true).unwrap();
        let (other_tx, _other_rx) = mpsc::unbounded_channel();
        assert_eq!(hub.join(&code, other_tx), Err(HubError::RoomLocked));
        assert_eq!(
            hub.lock_room(&code, 1, true),
            Err(HubError::BadRequest("only the host can lock the room"))
        );
    }
    #[test]
    fn room_list_shows_only_open_lobbies() {
        let hub = Hub::default();
        let (host_tx, _host_rx) = mpsc::unbounded_channel();
        let code = hub.create(host_tx).unwrap();
        assert_eq!(code.len(), 4);
        let list = hub.list_rooms();
        assert_eq!(list.len(), 1);
        assert_eq!(list[0].0, code);
        assert_eq!(list[0].1, 1);
        hub.lock_room(&code, 0, true).unwrap();
        assert!(hub.list_rooms().is_empty());
    }

    #[test]
    fn spawned_server_answers_the_health_check() {
        use std::io::{Read, Write};
        let addr = spawn("127.0.0.1:0".parse().unwrap()).unwrap();
        let mut stream = std::net::TcpStream::connect(addr).unwrap();
        stream
            .write_all(b"GET / HTTP/1.0\r\nHost: x\r\n\r\n")
            .unwrap();
        let mut reply = String::new();
        stream.read_to_string(&mut reply).unwrap();
        assert!(reply.contains("\"ok\":true"), "{reply}");
    }

    #[test]
    fn only_local_addresses_are_replaced_for_display() {
        assert_eq!(
            shown_address("wss://wurmiemania.koniky.xyz/ws"),
            "wss://wurmiemania.koniky.xyz/ws"
        );
        assert_eq!(
            shown_address("ws://10.1.2.3:9000/ws"),
            "ws://10.1.2.3:9000/ws"
        );
        let shown = shown_address("ws://localhost:8787/ws");
        assert!(shown.ends_with(":8787/ws"));
    }
}
