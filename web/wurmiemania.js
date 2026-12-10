// WurmieMania browser glue: a miniquad plugin that provides
//   * settings storage (localStorage), used by src/source.rs
//   * sound effects (Web Audio, with stereo pan) and music (<audio>), used by src/web.rs
// Load it after mq_js_bundle.js and before load("wurmiemania.wasm").
(function () {
    "use strict";

    const decoder = new TextDecoder();
    const str = (ptr, len) => decoder.decode(new Uint8Array(wasm_memory.buffer, ptr, len));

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
        },
    });

    // Debug hook for tests.
    window.wurmiemania = { audioState: () => (ctx ? ctx.state : "none"), unlocked: () => unlocked };
})();
