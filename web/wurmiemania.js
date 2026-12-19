// WurmieMania browser glue: a miniquad plugin that provides
//   * settings storage (localStorage), used by src/source.rs
//   * sound effects (Web Audio, with stereo pan) and music (<audio>), used by src/web.rs
// Load it after mq_js_bundle.js and before load("wurmiemania.wasm").
(function () {
    "use strict";

    const decoder = new TextDecoder();
    const str = (ptr, len) => decoder.decode(new Uint8Array(wasm_memory.buffer, ptr, len));
    const mutedForTests = new URLSearchParams(location.search).get("mute") === "1";

    // ---- storage --------------------------------------------------------
    const PREFIX = "wurmiemania:";

    function storageGet(kp, kl, out, cap) {
        try {
            const v = localStorage.getItem(PREFIX + str(kp, kl));
            if (v === null) return -1;
            const bytes = Uint8Array.from(atob(v), (c) => c.charCodeAt(0));
            if (bytes.length <= cap) new Uint8Array(wasm_memory.buffer, out, bytes.length).set(bytes);
            return bytes.length;
        } catch (e) {
            return -1;
        }
    }

    function storageSet(kp, kl, vp, vl) {
        try {
            const bytes = new Uint8Array(wasm_memory.buffer, vp, vl);
            let bin = "";
            for (let i = 0; i < bytes.length; i++) bin += String.fromCharCode(bytes[i]);
            localStorage.setItem(PREFIX + str(kp, kl), btoa(bin));
        } catch (e) {
            console.warn("settings not saved:", e);
        }
    }

    // ---- audio ----------------------------------------------------------
    const MAX_VOICES = 20; // BASS stream slots in the original
    let ctx = null;
    let unlocked = false;
    const buffers = new Map(); // url -> AudioBuffer | "loading" | "failed"
    let voices = []; // { src, gain }

    function context() {
        if (!ctx) {
            const AC = window.AudioContext || window.webkitAudioContext;
            if (!AC) return null;
            ctx = new AC();
        }
        return ctx;
    }

    // Browsers only start audio after a user gesture.
    function unlock() {
        if (mutedForTests) return;
        const c = context();
        if (c && c.state !== "running") c.resume();
        unlocked = true;
        if (music.wanted && music.el && music.el.paused) {
            music.el.play().catch(() => {});
        }
    }
    for (const ev of ["pointerdown", "mousedown", "touchend", "keydown"]) {
        window.addEventListener(ev, unlock, { capture: true });
    }

    function sfxLoad(pp, pl) {
        const url = str(pp, pl);
        if (buffers.has(url)) return;
        const c = context();
        if (!c) return;
        buffers.set(url, "loading");
        fetch(url)
            .then((r) => {
                if (!r.ok) throw new Error(r.status);
                return r.arrayBuffer();
            })
            .then((data) => c.decodeAudioData(data))
            .then((buf) => buffers.set(url, buf))
            .catch((e) => {
                console.warn("sound", url, "failed:", e);
                buffers.set(url, "failed");
            });
    }

    function sfxPlay(pp, pl, volume, pan) {
        if (mutedForTests) return 0;
        const url = str(pp, pl);
        const c = context();
        const buf = buffers.get(url);
        if (!c) return 0;
        if (buf === undefined) {
            sfxLoad(pp, pl);
            return 0;
        }
        if (typeof buf === "string" || c.state !== "running") return 0;
        // Steal the oldest voice when all slots are busy (as the native build does).
        while (voices.length >= MAX_VOICES) {
            const old = voices.shift();
            try { old.src.stop(); } catch (e) {}
        }
        const src = c.createBufferSource();
        src.buffer = buf;
        const gain = c.createGain();
        gain.gain.value = volume;
        let tail = gain;
        src.connect(gain);
        if (c.createStereoPanner) {
            const p = c.createStereoPanner();
            p.pan.value = Math.max(-1, Math.min(1, pan));
            gain.connect(p);
            tail = p;
        }
        tail.connect(c.destination);
        const voice = { src, gain };
        voices.push(voice);
        src.onended = () => {
            voices = voices.filter((v) => v !== voice);
        };
        src.start();
        return 1;
    }

    const music = { el: null, wanted: false, volume: 0 };

    function musicPlay(pp, pl, volume) {
        musicStop();
        if (mutedForTests) return;
        const el = new Audio(str(pp, pl));
        el.volume = Math.max(0, Math.min(1, volume));
        el.preload = "auto";
        music.el = el;
        music.volume = volume;
        music.wanted = true;
        el.addEventListener("error", () => {
            console.warn("music failed:", el.src);
            if (music.el === el) music.wanted = false;
        });
        el.addEventListener("ended", () => {
            if (music.el === el) music.wanted = false;
        });
        el.play().catch(() => {}); // blocked until the first gesture; unlock() retries
    }

    function musicVolume(v) {
        music.volume = v;
        if (music.el) music.el.volume = Math.max(0, Math.min(1, v));
    }

    function musicStop() {
        if (music.el) {
            music.el.pause();
            music.el.removeAttribute("src");
            music.el.load();
        }
        music.el = null;
        music.wanted = false;
    }

    // ---- online: signalling + WebRTC data channels ---------------------
    const encoder = new TextEncoder();
    let ws = null;
    let netRole = null;
    let netGeneration = 0;
    let selfPeer = 0;
    let hostPeer = 0;
    const pcs = new Map(); // peer id -> RTCPeerConnection
    const channels = new Map(); // peer id -> RTCDataChannel
    const pendingCandidates = new Map();
    const remoteSet = new Set();
    const peerGone = new Set();

    function netEmit(line) {
        const bytes = encoder.encode(line);
        const ptr = wasm_exports.allocate_vec_u8(bytes.length);
        new Uint8Array(wasm_memory.buffer, ptr, bytes.length).set(bytes);
        wasm_exports.wm_net_event(ptr, bytes.length);
    }

    function defaultSignalUrl() {
        const query = new URLSearchParams(location.search).get("signal");
        if (query) return query;
        try {
            const saved = localStorage.getItem("wurmiemania:signal");
            if (saved) return saved;
        } catch (e) {}
        const host = location.hostname;
        if (!host || host === "localhost" || host === "127.0.0.1") {
            return "ws://localhost:8787/ws";
        }
        return (location.protocol === "https:" ? "wss://" : "ws://") + host + "/ws";
    }

    function closePeer(peer, notify) {
        const channel = channels.get(peer);
        if (channel) {
            channel.onopen = channel.onmessage = channel.onclose = null;
            try { channel.close(); } catch (e) {}
            channels.delete(peer);
        }
        const pc = pcs.get(peer);
        if (pc) {
            pc.onicecandidate = pc.ondatachannel = pc.onconnectionstatechange = null;
            try { pc.close(); } catch (e) {}
            pcs.delete(peer);
        }
        pendingCandidates.delete(peer);
        remoteSet.delete(peer);
        if (notify && !peerGone.has(peer)) {
            peerGone.add(peer);
            netEmit("peer_left " + peer);
        }
    }

    function closeAllPeers() {
        for (const peer of new Set([...pcs.keys(), ...channels.keys()])) closePeer(peer, false);
        peerGone.clear();
    }

    function signalSend(message) {
        if (ws && ws.readyState === WebSocket.OPEN) {
            ws.send(JSON.stringify(message));
        }
    }

    function deliverData(peer, buffer) {
        const bytes = new Uint8Array(buffer);
        const ptr = wasm_exports.allocate_vec_u8(bytes.length);
        new Uint8Array(wasm_memory.buffer, ptr, bytes.length).set(bytes);
        wasm_exports.wm_net_data(peer, ptr, bytes.length);
    }

    function bindChannel(peer, channel) {
        channel.binaryType = "arraybuffer";
        channels.set(peer, channel);
        channel.onopen = () => netEmit("peer_ready " + peer);
        channel.onmessage = (event) => {
            if (event.data instanceof ArrayBuffer) deliverData(peer, event.data);
            else if (event.data && event.data.arrayBuffer) event.data.arrayBuffer().then((b) => deliverData(peer, b));
        };
        channel.onclose = () => {
            if (channels.get(peer) === channel) closePeer(peer, true);
        };
    }

    function flushCandidates(peer, pc) {
        const list = pendingCandidates.get(peer) || [];
        pendingCandidates.delete(peer);
        for (const candidate of list) pc.addIceCandidate(candidate).catch(() => {});
    }

    function waitForIce(pc) {
        return new Promise((resolve) => {
            if (pc.iceGatheringState === "complete") return resolve();
            let done = false;
            const finish = () => {
                if (done) return;
                done = true;
                pc.removeEventListener("icegatheringstatechange", changed);
                resolve();
            };
            const changed = () => {
                if (pc.iceGatheringState === "complete") finish();
            };
            pc.addEventListener("icegatheringstatechange", changed);
            pc.addEventListener("icecandidate", (event) => {
                if (!event.candidate) finish();
            });
            // Do not wait forever when no STUN server is reachable.
            setTimeout(finish, 2000);
        });
    }

    function makePeer(peer, initiator) {
        closePeer(peer, false);
        peerGone.delete(peer);
        const gen = netGeneration;
        const pc = new RTCPeerConnection({
            iceServers: [{ urls: ["stun:stun.l.google.com:19302", "stun:stun1.l.google.com:19302"] }],
        });
        pcs.set(peer, pc);
        pendingCandidates.set(peer, []);
        pc.ondatachannel = (event) => bindChannel(peer, event.channel);
        pc.onconnectionstatechange = () => {
            if (pc.connectionState === "failed" || pc.connectionState === "closed") closePeer(peer, true);
        };
        if (initiator) {
            bindChannel(peer, pc.createDataChannel("wm", { ordered: true }));
            pc.createOffer()
                .then((offer) => pc.setLocalDescription(offer))
                .then(() => waitForIce(pc))
                .then(() => {
                    if (gen !== netGeneration || pcs.get(peer) !== pc) return;
                    signalSend({ type: "signal", to: peer, data: { sdp: pc.localDescription } });
                })
                .catch((e) => netEmit("error offer failed: " + e));
        }
        return pc;
    }

    async function handlePeerSignal(from, data) {
        if (!data) return;
        const gen = netGeneration;
        let pc = pcs.get(from);
        if (data.sdp) {
            if (data.sdp.type === "offer") {
                if (!pc) pc = makePeer(from, false);
                try {
                    await pc.setRemoteDescription(data.sdp);
                    remoteSet.add(from);
                    flushCandidates(from, pc);
                    const answer = await pc.createAnswer();
                    await pc.setLocalDescription(answer);
                    await waitForIce(pc);
                    if (gen !== netGeneration || pcs.get(from) !== pc) return;
                    signalSend({ type: "signal", to: from, data: { sdp: pc.localDescription } });
                } catch (e) { netEmit("error answer failed: " + e); }
            } else if (data.sdp.type === "answer" && pc) {
                try {
                    await pc.setRemoteDescription(data.sdp);
                    remoteSet.add(from);
                    flushCandidates(from, pc);
                } catch (e) { netEmit("error answer failed: " + e); }
            }
        } else if (data.candidate && pc) {
            if (remoteSet.has(from)) pc.addIceCandidate(data.candidate).catch(() => {});
            else {
                const list = pendingCandidates.get(from) || [];
                list.push(data.candidate);
                pendingCandidates.set(from, list);
            }
        }
    }

    function handleSignalling(raw) {
        let message;
        try { message = JSON.parse(raw); } catch (e) { return; }
        switch (message.type) {
            case "created":
                netRole = "host";
                selfPeer = message.peer;
                netEmit("room " + message.room + " " + message.peer);
                break;
            case "joined":
                netRole = "client";
                selfPeer = message.peer;
                hostPeer = message.host;
                netEmit("room " + message.room + " " + message.peer);
                break;
            case "peer_joined":
                if (netRole === "host") makePeer(message.peer, true);
                netEmit("peer_joined " + message.peer);
                break;
            case "signal":
                handlePeerSignal(message.from, message.data);
                break;
            case "peer_left":
                closePeer(message.peer, true);
                break;
            case "rooms": {
                const list = (message.rooms || []).map((room) => room.room + ":" + room.players).join(",");
                netEmit("rooms " + list);
                break;
            }
            case "room_closed":
                closeAllPeers();
                netEmit("room_closed");
                break;
            case "error":
                netEmit("error " + (message.message || "signalling error"));
                break;
        }
    }

    function netConnect(pp, pl) {
        netDisconnect();
        netGeneration += 1;
        const custom = str(pp, pl).trim();
        const target = custom || defaultSignalUrl();
        if (custom) {
            try { localStorage.setItem("wurmiemania:signal", target); } catch (e) {}
        }
        netEmit("server " + target);
        let socket;
        try { socket = new WebSocket(target); } catch (e) {
            netEmit("error bad signalling address");
            return;
        }
        ws = socket;
        socket.onopen = () => { if (ws === socket) netEmit("open"); };
        socket.onmessage = (event) => { if (ws === socket) handleSignalling(event.data); };
        socket.onerror = () => { if (ws === socket) netEmit("error signalling connection failed"); };
        socket.onclose = () => {
            if (ws !== socket) return;
            ws = null;
            // Data channels are peer-to-peer and survive a signalling outage.
            // The app decides whether losing the lobby connection is fatal.
            netEmit("closed");
        };
    }

    function netCreateRoom() {
        signalSend({ type: "create" });
    }

    function netListRooms() {
        signalSend({ type: "list" });
    }

    function netLockRoom(locked) {
        signalSend({ type: "lock", locked: locked !== 0 });
    }

    function netKickPeer(peer) {
        signalSend({ type: "kick", peer });
    }

    function netJoinRoom(pp, pl) {
        signalSend({ type: "join", room: str(pp, pl) });
    }

    function netDisconnect() {
        netGeneration += 1;
        for (const peer of new Set([...pcs.keys(), ...channels.keys()])) closePeer(peer, false);
        peerGone.clear();
        if (ws) {
            const socket = ws;
            ws = null;
            try { socket.close(); } catch (e) {}
        }
        netRole = null;
    }

    function netSend(peer, ptr, len) {
        const channel = channels.get(peer);
        if (!channel || channel.readyState !== "open") return 0;
        try {
            const bytes = new Uint8Array(wasm_memory.buffer, ptr, len).slice();
            channel.send(bytes);
            return 1;
        } catch (e) { return 0; }
    }

    window.addEventListener("beforeunload", netDisconnect);

    miniquad_add_plugin({
        name: "wurmiemania",
        version: 1,
        register_plugin(imports) {
            const env = imports.env;
            env.wm_storage_get = storageGet;
            env.wm_storage_set = storageSet;
            env.wm_sfx_load = sfxLoad;
            env.wm_sfx_play = sfxPlay;
            env.wm_music_play = musicPlay;
            env.wm_music_volume = musicVolume;
            env.wm_music_stop = musicStop;
            env.wm_local_minutes = () => {
                const d = new Date();
                return d.getHours() * 60 + d.getMinutes();
            };
            env.wm_music_playing = () => (music.wanted ? 1 : 0);
            env.wm_net_connect = netConnect;
            env.wm_net_create_room = netCreateRoom;
            env.wm_net_join_room = netJoinRoom;
            env.wm_net_send = netSend;
            env.wm_net_list_rooms = netListRooms;
            env.wm_net_lock_room = netLockRoom;
            env.wm_net_kick_peer = netKickPeer;
            env.wm_net_disconnect = netDisconnect;
        },
    });

    // Debug hook for tests.
    window.wurmiemania = { audioState: () => (ctx ? ctx.state : "none"), unlocked: () => unlocked };
})();
