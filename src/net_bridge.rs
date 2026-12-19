//! Thin bridge between the online state machine and the browser's WebSocket /
//! WebRTC implementation in `web/wurmiemania.js`. Native builds expose the same
//! API but report that online play is browser-only.

#[cfg(not(target_arch = "wasm32"))]
use std::collections::HashMap;
use std::collections::VecDeque;
use std::sync::{Mutex, OnceLock};

#[derive(Debug, Clone)]
pub struct RoomInfo {
    pub code: String,
    pub players: u32,
}

#[derive(Debug)]
pub enum NetEvent {
    Open,
    Closed,
    Server(String),
    Room { code: String, peer: u32 },
    PeerJoined(u32),
    PeerReady(u32),
    PeerLeft(u32),
    RoomClosed,
    Rooms(Vec<RoomInfo>),
    Error(String),
    Message { peer: u32, bytes: Vec<u8> },
}

fn queue() -> &'static Mutex<VecDeque<NetEvent>> {
    static QUEUE: OnceLock<Mutex<VecDeque<NetEvent>>> = OnceLock::new();
    QUEUE.get_or_init(|| Mutex::new(VecDeque::new()))
}

fn push(event: NetEvent) {
    queue()
        .lock()
        .unwrap_or_else(|err| err.into_inner())
        .push_back(event);
}

pub fn poll() -> Vec<NetEvent> {
    let mut queue = queue().lock().unwrap_or_else(|err| err.into_inner());
    queue.drain(..).collect()
}

pub fn available() -> bool {
    true
}

#[cfg(target_arch = "wasm32")]
mod platform {
    use super::*;

    extern "C" {
        fn wm_net_connect(ptr: *const u8, len: usize);
        fn wm_net_create_room();
        fn wm_net_join_room(ptr: *const u8, len: usize);
        fn wm_net_send(peer: u32, ptr: *const u8, len: usize) -> i32;
        fn wm_net_list_rooms();
        fn wm_net_lock_room(locked: u32);
        fn wm_net_kick_peer(peer: u32);
        fn wm_net_disconnect();
    }

    pub fn connect(url: &str) {
        unsafe { wm_net_connect(url.as_ptr(), url.len()) }
    }

    pub fn create_room() {
        unsafe { wm_net_create_room() }
    }

    pub fn join_room(code: &str) {
        unsafe { wm_net_join_room(code.as_ptr(), code.len()) }
    }

    pub fn send(peer: u32, bytes: &[u8]) -> bool {
        unsafe { wm_net_send(peer, bytes.as_ptr(), bytes.len()) != 0 }
    }

    pub fn list_rooms() {
        unsafe { wm_net_list_rooms() }
    }

    pub fn lock_room(locked: bool) {
        unsafe { wm_net_lock_room(u32::from(locked)) }
    }

    pub fn kick_peer(peer: u32) {
        unsafe { wm_net_kick_peer(peer) }
    }

    pub fn disconnect() {
        unsafe { wm_net_disconnect() }
    }

    fn parse_event(text: &str) {
        let line = text.trim_end_matches(['\r', '\n', '\0']);
        let (kind, rest) = line.split_once(' ').unwrap_or((line, ""));
        let event = match kind {
            "open" => NetEvent::Open,
            "closed" => NetEvent::Closed,
            "server" => NetEvent::Server(rest.to_string()),
            "room" => {
                let mut parts = rest.split_whitespace();
                if let (Some(code), Some(peer)) = (parts.next(), parts.next()) {
                    match peer.parse() {
                        Ok(peer) => NetEvent::Room {
                            code: code.to_string(),
                            peer,
                        },
                        Err(_) => NetEvent::Error("bad room event".into()),
                    }
                } else {
                    NetEvent::Error("bad room event".into())
                }
            }
            "peer_joined" => rest
                .parse()
                .map(NetEvent::PeerJoined)
                .unwrap_or_else(|_| NetEvent::Error("bad peer id".into())),
            "peer_ready" => rest
                .parse()
                .map(NetEvent::PeerReady)
                .unwrap_or_else(|_| NetEvent::Error("bad peer id".into())),
            "peer_left" => rest
                .parse()
                .map(NetEvent::PeerLeft)
                .unwrap_or_else(|_| NetEvent::Error("bad peer id".into())),
            "room_closed" => NetEvent::RoomClosed,
            "rooms" => {
                let rooms = rest
                    .split(',')
                    .filter_map(|entry| {
                        let (code, players) = entry.split_once(':')?;
                        Some(RoomInfo {
                            code: code.to_string(),
                            players: players.parse().ok()?,
                        })
                    })
                    .collect();
                NetEvent::Rooms(rooms)
            }
            "error" => NetEvent::Error(rest.to_string()),
            _ => NetEvent::Error(format!("unknown network event: {line}")),
        };
        push(event);
    }

    #[no_mangle]
    pub extern "C" fn wm_net_event(ptr: *mut u8, len: usize) {
        let bytes = unsafe { Vec::from_raw_parts(ptr, len, len) };
        let text = String::from_utf8_lossy(&bytes);
        parse_event(&text);
    }

    #[no_mangle]
    pub extern "C" fn wm_net_data(peer: u32, ptr: *mut u8, len: usize) {
        let bytes = unsafe { Vec::from_raw_parts(ptr, len, len) };
        push(NetEvent::Message { peer, bytes });
    }
}

#[cfg(not(target_arch = "wasm32"))]
mod platform {
    use super::*;
    use std::sync::{Arc, Mutex};
    use std::time::Duration;

    use async_trait::async_trait;
    use bytes::BytesMut;
    use futures_util::{SinkExt, StreamExt};
    use serde_json::{json, Value};
    use tokio::sync::{mpsc as tmpsc, oneshot, Mutex as AsyncMutex};
    use tokio_tungstenite::connect_async;
    use tokio_tungstenite::tungstenite::Message as WsMessage;
    use webrtc::data_channel::{DataChannel, DataChannelEvent};
    use webrtc::peer_connection::RTCSdpType;
    use webrtc::peer_connection::{
        register_default_interceptors, MediaEngine, PeerConnection, PeerConnectionBuilder,
        PeerConnectionEventHandler, RTCConfigurationBuilder, RTCIceGatheringState, RTCIceServer,
        RTCPeerConnectionState, RTCSessionDescription, Registry,
    };
    use webrtc::runtime::{default_runtime, Runtime};

    type Channels = Arc<AsyncMutex<HashMap<u32, Arc<dyn DataChannel>>>>;

    enum Command {
        CreateRoom,
        JoinRoom(String),
        Send(u32, Vec<u8>),
        ListRooms,
        LockRoom(bool),
        KickPeer(u32),
        Disconnect,
    }

    enum BackendEvent {
        Ready(u32),
        Message(u32, Vec<u8>),
        Left(u32),
    }

    static HANDLE: OnceLock<Mutex<Option<tmpsc::UnboundedSender<Command>>>> = OnceLock::new();
    static THREAD: OnceLock<Mutex<Option<std::thread::JoinHandle<()>>>> = OnceLock::new();

    fn handle() -> &'static Mutex<Option<tmpsc::UnboundedSender<Command>>> {
        HANDLE.get_or_init(|| Mutex::new(None))
    }

    fn thread_handle() -> &'static Mutex<Option<std::thread::JoinHandle<()>>> {
        THREAD.get_or_init(|| Mutex::new(None))
    }

    pub fn connect(url: &str) {
        disconnect();
        // Finish the previous backend before starting a new one, so stale
        // connect/room events cannot leak into the new session.
        if let Some(old) = thread_handle()
            .lock()
            .unwrap_or_else(|err| err.into_inner())
            .take()
        {
            let _ = old.join();
        }
        queue()
            .lock()
            .unwrap_or_else(|err| err.into_inner())
            .clear();
        let (tx, rx) = tmpsc::unbounded_channel();
        *handle().lock().unwrap_or_else(|err| err.into_inner()) = Some(tx);
        let url = if url.trim().is_empty() {
            std::env::var("WURMIEMANIA_SIGNAL").unwrap_or_else(|_| "ws://localhost:8787/ws".into())
        } else {
            normalize_signal_url(url)
        };
        push(NetEvent::Server(url.clone()));
        let spawned = std::thread::Builder::new()
            .name("wm-online".into())
            .spawn(move || {
                let rt = tokio::runtime::Builder::new_multi_thread()
                    .worker_threads(2)
                    .enable_all()
                    .build();
                match rt {
                    Ok(rt) => rt.block_on(run_backend(url, rx)),
                    Err(err) => push(NetEvent::Error(format!("network runtime failed: {err}"))),
                }
            });
        if let Ok(handle) = spawned {
            *thread_handle()
                .lock()
                .unwrap_or_else(|err| err.into_inner()) = Some(handle);
        }
    }

    pub fn create_room() {
        send_command(Command::CreateRoom);
    }

    pub fn join_room(code: &str) {
        send_command(Command::JoinRoom(code.to_string()));
    }

    fn send_command(command: Command) {
        if let Some(tx) = handle()
            .lock()
            .unwrap_or_else(|err| err.into_inner())
            .as_ref()
        {
            let _ = tx.send(command);
        }
    }

    pub fn list_rooms() {
        send_command(Command::ListRooms);
    }

    pub fn lock_room(locked: bool) {
        send_command(Command::LockRoom(locked));
    }

    pub fn kick_peer(peer: u32) {
        send_command(Command::KickPeer(peer));
    }

    pub fn send(peer: u32, bytes: &[u8]) -> bool {
        let ok = handle()
            .lock()
            .unwrap_or_else(|err| err.into_inner())
            .as_ref()
            .map(|tx| tx.send(Command::Send(peer, bytes.to_vec())).is_ok())
            .unwrap_or(false);
        ok
    }

    pub fn disconnect() {
        if let Some(tx) = handle()
            .lock()
            .unwrap_or_else(|err| err.into_inner())
            .take()
        {
            let _ = tx.send(Command::Disconnect);
        }
    }

    struct PeerHandler {
        peer: u32,
        gather: Mutex<Option<oneshot::Sender<()>>>,
        evt_tx: tmpsc::UnboundedSender<BackendEvent>,
        runtime: Arc<dyn Runtime>,
        channels: Channels,
    }

    fn spawn_channel_task(
        peer: u32,
        channel: Arc<dyn DataChannel>,
        channels: &Channels,
        evt_tx: &tmpsc::UnboundedSender<BackendEvent>,
        runtime: &Arc<dyn Runtime>,
    ) {
        let channels = Arc::clone(channels);
        let evt_tx = evt_tx.clone();
        runtime.spawn(Box::pin(async move {
            channels.lock().await.insert(peer, Arc::clone(&channel));
            let mut opened = false;
            while let Some(event) = channel.poll().await {
                match event {
                    DataChannelEvent::OnOpen => {
                        if !opened {
                            opened = true;
                            let _ = evt_tx.send(BackendEvent::Ready(peer));
                        }
                    }
                    DataChannelEvent::OnMessage(message) => {
                        let _ = evt_tx.send(BackendEvent::Message(peer, message.data.to_vec()));
                    }
                    DataChannelEvent::OnClose => break,
                    _ => {}
                }
            }
            let _ = evt_tx.send(BackendEvent::Left(peer));
        }));
    }

    #[async_trait]
    impl PeerConnectionEventHandler for PeerHandler {
        async fn on_ice_gathering_state_change(&self, state: RTCIceGatheringState) {
            if state == RTCIceGatheringState::Complete {
                if let Some(tx) = self.gather.lock().unwrap_or_else(|e| e.into_inner()).take() {
                    let _ = tx.send(());
                }
            }
        }

        async fn on_connection_state_change(&self, state: RTCPeerConnectionState) {
            if state == RTCPeerConnectionState::Failed {
                let _ = self.evt_tx.send(BackendEvent::Left(self.peer));
            }
        }

        async fn on_data_channel(&self, channel: Arc<dyn DataChannel>) {
            spawn_channel_task(
                self.peer,
                channel,
                &self.channels,
                &self.evt_tx,
                &self.runtime,
            );
        }
    }

    async fn build_peer(
        peer: u32,
        runtime: &Arc<dyn Runtime>,
        evt_tx: &tmpsc::UnboundedSender<BackendEvent>,
        channels: &Channels,
    ) -> Result<(Arc<dyn PeerConnection>, oneshot::Receiver<()>), String> {
        let (gather_tx, gather_rx) = oneshot::channel();
        let mut media = MediaEngine::default();
        media
            .register_default_codecs()
            .map_err(|err| format!("media engine: {err}"))?;
        let registry = register_default_interceptors(Registry::new(), &mut media)
            .map_err(|err| format!("interceptors: {err}"))?;
        let config = RTCConfigurationBuilder::new()
            .with_ice_servers(vec![RTCIceServer {
                urls: vec![
                    "stun:stun.l.google.com:19302".to_string(),
                    "stun:stun1.l.google.com:19302".to_string(),
                ],
                ..Default::default()
            }])
            .build();
        let handler = Arc::new(PeerHandler {
            peer,
            gather: Mutex::new(Some(gather_tx)),
            evt_tx: evt_tx.clone(),
            runtime: Arc::clone(runtime),
            channels: Arc::clone(channels),
        });
        let pc = PeerConnectionBuilder::new()
            .with_configuration(config)
            .with_media_engine(media)
            .with_interceptor_registry(registry)
            .with_handler(handler)
            .with_runtime(Arc::clone(runtime))
            .with_udp_addrs(vec!["0.0.0.0:0".to_string()])
            .build()
            .await
            .map_err(|err| format!("peer connection: {err}"))?;
        let pc: Arc<dyn PeerConnection> = Arc::new(pc);
        Ok((pc, gather_rx))
    }

    async fn wait_for_ice(gather: oneshot::Receiver<()>) {
        let _ = tokio::time::timeout(Duration::from_millis(2000), gather).await;
    }

    fn send_json(out: &tmpsc::UnboundedSender<Value>, value: Value) {
        let _ = out.send(value);
    }

    async fn send_sdp(out: &tmpsc::UnboundedSender<Value>, to: u32, pc: &Arc<dyn PeerConnection>) {
        let Some(local) = pc.local_description().await else {
            return;
        };
        let Ok(sdp) = serde_json::to_value(local) else {
            return;
        };
        send_json(
            out,
            json!({"type": "signal", "to": to, "data": {"sdp": sdp}}),
        );
    }

    async fn start_offer(
        peer: u32,
        out: &tmpsc::UnboundedSender<Value>,
        runtime: &Arc<dyn Runtime>,
        evt_tx: &tmpsc::UnboundedSender<BackendEvent>,
        channels: &Channels,
        pcs: &mut HashMap<u32, Arc<dyn PeerConnection>>,
    ) {
        match build_peer(peer, runtime, evt_tx, channels).await {
            Ok((pc, gather)) => {
                if let Ok(channel) = pc.create_data_channel("wm", None).await {
                    spawn_channel_task(peer, channel, channels, evt_tx, runtime);
                    match pc.create_offer(None).await {
                        Ok(offer) => {
                            if let Err(err) = pc.set_local_description(offer).await {
                                push(NetEvent::Error(format!("offer failed: {err}")));
                            } else {
                                let pc = Arc::clone(&pc);
                                let out = out.clone();
                                let runtime = Arc::clone(runtime);
                                runtime.spawn(Box::pin(async move {
                                    wait_for_ice(gather).await;
                                    send_sdp(&out, peer, &pc).await;
                                }));
                            }
                        }
                        Err(err) => push(NetEvent::Error(format!("offer failed: {err}"))),
                    }
                }
                pcs.insert(peer, pc);
            }
            Err(err) => push(NetEvent::Error(err)),
        }
    }

    async fn handle_offer(
        peer: u32,
        sdp: RTCSessionDescription,
        out: &tmpsc::UnboundedSender<Value>,
        runtime: &Arc<dyn Runtime>,
        evt_tx: &tmpsc::UnboundedSender<BackendEvent>,
        channels: &Channels,
        pcs: &mut HashMap<u32, Arc<dyn PeerConnection>>,
    ) {
        match build_peer(peer, runtime, evt_tx, channels).await {
            Ok((pc, gather)) => {
                if let Err(err) = pc.set_remote_description(sdp).await {
                    push(NetEvent::Error(format!("remote offer: {err}")));
                    return;
                }
                match pc.create_answer(None).await {
                    Ok(answer) => {
                        if let Err(err) = pc.set_local_description(answer).await {
                            push(NetEvent::Error(format!("answer failed: {err}")));
                        } else {
                            let pc = Arc::clone(&pc);
                            let out = out.clone();
                            let runtime = Arc::clone(runtime);
                            runtime.spawn(Box::pin(async move {
                                wait_for_ice(gather).await;
                                send_sdp(&out, peer, &pc).await;
                            }));
                        }
                    }
                    Err(err) => push(NetEvent::Error(format!("answer failed: {err}"))),
                }
                pcs.insert(peer, pc);
            }
            Err(err) => push(NetEvent::Error(err)),
        }
    }

    async fn close_peer(
        peer: u32,
        pcs: &mut HashMap<u32, Arc<dyn PeerConnection>>,
        channels: &Channels,
    ) {
        channels.lock().await.remove(&peer);
        if let Some(pc) = pcs.remove(&peer) {
            let _ = pc.close().await;
        }
    }

    async fn handle_ws_message(
        message: Value,
        out: &tmpsc::UnboundedSender<Value>,
        runtime: &Arc<dyn Runtime>,
        evt_tx: &tmpsc::UnboundedSender<BackendEvent>,
        channels: &Channels,
        pcs: &mut HashMap<u32, Arc<dyn PeerConnection>>,
        gone: &mut std::collections::HashSet<u32>,
    ) {
        match message.get("type").and_then(Value::as_str).unwrap_or("") {
            "created" | "joined" => {
                let room = message["room"].as_str().unwrap_or("").to_string();
                let peer = message["peer"].as_u64().unwrap_or(0) as u32;
                push(NetEvent::Room { code: room, peer });
            }
            "peer_joined" => {
                let peer = message["peer"].as_u64().unwrap_or(0) as u32;
                start_offer(peer, out, runtime, evt_tx, channels, pcs).await;
                push(NetEvent::PeerJoined(peer));
            }
            "peer_left" => {
                let peer = message["peer"].as_u64().unwrap_or(0) as u32;
                if gone.insert(peer) {
                    close_peer(peer, pcs, channels).await;
                    push(NetEvent::PeerLeft(peer));
                }
            }
            "signal" => {
                let from = message["from"].as_u64().unwrap_or(0) as u32;
                let Some(sdp) = message.get("data").and_then(|d| d.get("sdp")).cloned() else {
                    return;
                };
                let Ok(desc) = serde_json::from_value::<RTCSessionDescription>(sdp) else {
                    return;
                };
                match desc.sdp_type {
                    RTCSdpType::Offer => {
                        gone.remove(&from);
                        handle_offer(from, desc, out, runtime, evt_tx, channels, pcs).await;
                    }
                    RTCSdpType::Answer => {
                        if let Some(pc) = pcs.get(&from) {
                            let _ = pc.set_remote_description(desc).await;
                        }
                    }
                    _ => {}
                }
            }
            "rooms" => {
                let rooms = message["rooms"]
                    .as_array()
                    .map(|list| {
                        list.iter()
                            .filter_map(|entry| {
                                Some(RoomInfo {
                                    code: entry["room"].as_str()?.to_string(),
                                    players: entry["players"].as_u64()? as u32,
                                })
                            })
                            .collect()
                    })
                    .unwrap_or_default();
                push(NetEvent::Rooms(rooms));
            }
            "room_closed" => {
                for (_, pc) in pcs.drain() {
                    let _ = pc.close().await;
                }
                channels.lock().await.clear();
                push(NetEvent::RoomClosed);
            }
            "error" => {
                let text = message["message"].as_str().unwrap_or("signalling error");
                push(NetEvent::Error(text.to_string()));
            }
            _ => {}
        }
    }

    async fn run_backend(url: String, mut commands: tmpsc::UnboundedReceiver<Command>) {
        // Allow Cancel/Disconnect while DNS/WebSocket connects are pending.
        let connect = connect_async(&url);
        tokio::pin!(connect);
        let ws = loop {
            tokio::select! {
                command = commands.recv() => {
                    match command {
                        Some(Command::Disconnect) | None => return,
                        _ => {}
                    }
                }
                result = &mut connect => {
                    break match result {
                        Ok((ws, _)) => ws,
                        Err(_) => {
                            push(NetEvent::Error(format!(
                                "No signalling server at {url} (click SERVER to change)"
                            )));
                            push(NetEvent::Closed);
                            return;
                        }
                    };
                }
            }
        };
        push(NetEvent::Open);

        let runtime = default_runtime().expect("webrtc tokio runtime");
        let (evt_tx, mut evt_rx) = tmpsc::unbounded_channel();
        let channels: Channels = Arc::new(AsyncMutex::new(HashMap::new()));
        let mut pcs: HashMap<u32, Arc<dyn PeerConnection>> = HashMap::new();
        let mut gone = std::collections::HashSet::new();
        let mut signaling_closed = false;

        let (mut sink, mut stream) = ws.split();
        let (out_tx, mut out_rx) = tmpsc::unbounded_channel::<Value>();
        let _writer = runtime.spawn(Box::pin(async move {
            while let Some(value) = out_rx.recv().await {
                if sink
                    .send(WsMessage::Text(value.to_string().into()))
                    .await
                    .is_err()
                {
                    break;
                }
            }
        }));
        let (ws_tx, mut ws_rx) = tmpsc::unbounded_channel::<Option<Value>>();
        runtime.spawn(Box::pin(async move {
            while let Some(message) = stream.next().await {
                match message {
                    Ok(WsMessage::Text(text)) => {
                        if let Ok(value) = serde_json::from_str::<Value>(&text) {
                            let _ = ws_tx.send(Some(value));
                        }
                    }
                    Ok(WsMessage::Close(_)) | Err(_) => break,
                    _ => {}
                }
            }
            let _ = ws_tx.send(None);
        }));

        loop {
            tokio::select! {
                command = commands.recv() => {
                    let Some(command) = command else { break };
                    match command {
                        Command::CreateRoom => send_json(&out_tx, json!({"type": "create"})),
                        Command::JoinRoom(code) => send_json(&out_tx, json!({"type": "join", "room": code})),
                        Command::ListRooms => send_json(&out_tx, json!({"type": "list"})),
                        Command::LockRoom(locked) => {
                            send_json(&out_tx, json!({"type": "lock", "locked": locked}))
                        }
                        Command::KickPeer(peer) => send_json(&out_tx, json!({"type": "kick", "peer": peer})),
                        Command::Send(peer, bytes) => {
                            let channel = channels.lock().await.get(&peer).cloned();
                            if let Some(channel) = channel {
                                let _ = channel.send(BytesMut::from(bytes.as_slice())).await;
                            }
                        }
                        Command::Disconnect => break,
                    }
                }
                incoming = ws_rx.recv(), if !signaling_closed => {
                    match incoming {
                        Some(Some(message)) => {
                            handle_ws_message(message, &out_tx, &runtime, &evt_tx, &channels, &mut pcs, &mut gone).await;
                        }
                        // Signalling ended. Keep existing data channels alive;
                        // the app treats this as fatal only outside a match.
                        Some(None) | None => {
                            signaling_closed = true;
                            push(NetEvent::Closed);
                        }
                    }
                }
                event = evt_rx.recv() => {
                    let Some(event) = event else { continue };
                    match event {
                        BackendEvent::Ready(peer) => push(NetEvent::PeerReady(peer)),
                        BackendEvent::Message(peer, bytes) => push(NetEvent::Message { peer, bytes }),
                        BackendEvent::Left(peer) => {
                            if gone.insert(peer) {
                                close_peer(peer, &mut pcs, &channels).await;
                                push(NetEvent::PeerLeft(peer));
                            }
                        }
                    }
                }
            }
        }

        drop(out_tx);
        for (_, pc) in pcs.drain() {
            let _ = pc.close().await;
        }
    }
}

pub use platform::{
    connect, create_room, disconnect, join_room, kick_peer, list_rooms, lock_room, send,
};

/// Accept what people type for a server: a full `ws://host:port/ws` URL, or
/// just `host` / `host:port` (for example a LAN address shown by the host).
pub fn normalize_signal_url(input: &str) -> String {
    let input = input.trim();
    if input.contains("://") {
        return input.to_string();
    }
    let host = input.trim_end_matches('/');
    let (host, path) = match host.split_once('/') {
        Some((host, path)) => (host, format!("/{path}")),
        None => (host, "/ws".to_string()),
    };
    let host = if host.contains(':') {
        host.to_string()
    } else {
        format!("{host}:8787")
    };
    format!("ws://{host}{path}")
}

#[cfg(test)]
mod url_tests {
    use super::normalize_signal_url;

    #[test]
    fn typed_servers_become_websocket_urls() {
        assert_eq!(
            normalize_signal_url("192.168.1.5"),
            "ws://192.168.1.5:8787/ws"
        );
        assert_eq!(normalize_signal_url(" pc:9000 "), "ws://pc:9000/ws");
        assert_eq!(normalize_signal_url("wss://x.org/ws"), "wss://x.org/ws");
    }
}
