# WurmieMania Rust port — caveats, explained

This port recreates the game that players actually see and play, using the
original freeware assets and the decompiled game logic. It is **not** a
byte-for-byte rebuild of the Delphi executable. Below is what that means in
practice, ordered from “cosmetic” to “changes how a match can play out”.

Severity labels:

- **Cosmetic** — looks slightly different, gameplay is unaffected.
- **Minor** — a small timing/visual difference you may notice in a recording.
- **Behavioural** — a feature works differently or is incomplete.
- **Environment** — depends on your machine/display/audio setup.
- **Verification** — tested automatically or headlessly rather than by a human
  on a real desktop.

---

## 1. Visual differences

### 1.1 Worm heads are not drawn — **Cosmetic**

The original draws each worm head as a runtime GLScene light/glow object. The
port shows only the coloured raster trail; the head graphic was removed at the
user's request.

- What you see: the trail ends at the head position, with no white glow.
- Why: the 3D light/glow graph is built inside GLScene and is not stored as a
  BMP in the pak files; the port's earlier 2D approximations were rejected.
- Impact: none on gameplay; movement, trails and collisions are unchanged.

### 1.2 The original camera/projection is approximated — **Cosmetic**

The original menu/game is a GLScene 3D scene viewed by a camera. The extracted
menu labels are drawn at sizes from `menu_items.dat`, and some original items
appear slightly scaled by the camera.

- What you see: menu text/HUD positions are very close, but not guaranteed to
  be pixel-identical. The playfield itself is exact: 608×408 at `(16,40)`.
- Why: matching the exact GLScene camera matrices would require reproducing
  GLScene rendering, not just the game rules.
- Impact: cosmetic; hit boxes follow the drawn menu items.

### 1.3 Background “movement effect” is simplified — **Cosmetic**

The option labelled “Background Effect” in the original draws animated dark
lines. This port draws the same dark grid and a single moving diagonal pulse.

- What you see: a similar moving background, but not the original line pattern.
- Impact: cosmetic. Turning the option off removes the moving line.

### 1.4 Sprite transparency can have tiny edge artefacts — **Cosmetic**

The 24-bit BMPs have no alpha channel. The original treats the **top-left
pixel colour** as transparent. Most sprites use black; a few deliberately use
red/cyan/etc.

- What you see: a 1-pixel fringe on a few images (notably `fire_ball.bmp`,
  where the top-left pixel is almost black).
- Why: the transparency convention was recovered empirically from all 541
  images; the edge case is documented in `game/ASSETS.md`.
- Impact: cosmetic only.

### 1.5 Some original HUD/scoreboard details are approximated — **Cosmetic/Minor**

The HUD labels, timer, real-time clock and per-player score squares are drawn
at the original coordinates, but a few details are hand-adjusted:

- The real-time `HH:MM` digits are shifted slightly so the last digit fits in
  640 pixels.
- The scoreboard rank marker is a coloured square, matching the original
  behaviour; smaller spacing/scaling details are approximate.
- With 12 active players the scoreboard is crowded, just like the original
  layout, but the exact overlap with the “Game Number” label is not polished.

Impact: readable and functional; not pixel-perfect.

### 1.6 Bonus beams are positioned by approximation — **Minor**

The bonus icon and beam lifecycle follow the original timings (beam, icon,
visible, blinking, final). The beam is a 96×192 sprite anchored around the
bonus; the original’s exact 3D anchor/scale may differ by a few pixels.

Impact: cosmetic; pickup and effect timing are correct.

---

## 2. Gameplay differences

### 2.1 Multiplier/reproducer branch worms — **Minor**

Jobs 8 (multiplier) and 13 (reproducer) create up to five extra worm
“branches”. Each branch moves, paints trail, can be cut, and can be promoted
back into the main worm. This port now simulates all of that in
`src/sim/worm.rs`.

One deliberate relaxation: a branch ignores cells painted by its own worm.
The original spawns branches directly on the parent trail; applying the literal
own-cell collision rule would deactivate them on their first frame. Enemy and
xonix cells still cut a branch.

- Impact: the multi-worm effect now works, with slightly more forgiving
  self-collision than the original.
### 2.2 Projectiles test the head and branches — **Minor**

Projectiles, rockets and lasers test the head plus every active branch and cut
the touched branch instead of always killing the whole worm. Non-branch body
segments do not exist in the original; they are only created by jobs 8/13.

- What you see: near-misses against a branch now remove the branch.
- Impact: matches the intended original behaviour.

### 2.3 Stopper/pauser stop the whole worm update — **Minor**

The original zeroes the worm’s speed but still runs some collision/trail code.
This port marks the worm as paused and skips its movement update entirely.

- What you see: mostly identical (the worm stops). The difference is one frame
  of trail/collision bookkeeping.
- Impact: small timing difference in rare edge cases.

### 2.4 AI IQ10 follows the original plan search but has gaps — **Behavioural**

IQ10 evaluates the 21 fixed manoeuvres plus 200 random plans, like the
original. It is not a perfect re-creation:

- It does not model every projectile/virus hazard list; it uses simplified
  danger checks.
- It currently often traps or kills itself on its own trail/wall. This is a
  known weakness and exactly why the stronger-bot tasks are in `TASKS.md`.
- IQ0 is intentionally pure random, as in the original.

Impact: CPU matches are playable; IQ10 is not yet a strong opponent.

### 2.5 Random sequences are not identical to the original — **Minor**

The port uses the same Delphi LCG algorithm (multiply by `0x08088405`, add 1,
high-multiply for range), but the seed comes from the clock rather than the
original process’s exact startup seed.

- What you see: the same *statistical* behaviour and same algorithm, but not
  the same sequence of random jobs/bonus types as a particular original run.
- Impact: only matters for frame-exact replays/comparisons.

### 2.6 Floating point and frame timing differ slightly — **Minor**

The original uses 32-bit x87 80-bit floating point and a GLScene cadence.
The port uses Rust `f64` and a variable frame delta clamped like the original
movement code.

- What you see: tiny differences in turn angles/timings over long matches.
- Mitigation: the port uses round-to-nearest-even (`round_ties_even`) where the
  original uses Delphi `Round`.
- Impact: not visible in normal play; relevant for deterministic replay.

### 2.7 Team mode and match-over flow are implemented but lightly tested — **Verification**

Team scoring and team-alive checks are implemented and covered by unit tests.
The full human-driven team match and the match-over/crowd/winner sequence have
not been played end-to-end on a real display in this session.

- Impact: code paths exist and compile/test, but human UX validation is
  pending.

### 2.8 Legacy/network menu items are absent — **Intentional**

`network_deathmatch`, `create`, `join`, `start`, `replay`, etc. exist in the
original data files but were unused/unreachable in v1.6. They are not exposed
in the port.

---

## 3. Audio differences

### 3.1 Positional sound is stereo pan only — **Intentional**

Like the original (BASS, no 3D, no distance attenuation), effects are panned
by the source's world X: `pan = clamp(round(x*200/608) - 100, -100, 100)`,
negated by the `leftright/rightleft` setup toggle. UI sounds and speech are
centred. At most 20 effects play at once; unlike the original (which drops
the *new* sound), the port cuts the oldest voice so death/pickup cues are never
lost in a busy fight.

- Differences: pan is applied as a linear far-side attenuation in software
  (rodio has no pan), which approximates BASS 1.2's curve.
- Not yet verified by ear on a real device.

### 3.2 Music is rendered offline, not streamed live — **Minor**

With `--features music`, libopenmpt renders the whole tracker track to PCM and
queues it in rodio.

- What you hear: the original `.xm`/`.mod` music, sequenced like the original
  (`FUN_008c1010`): fade in (1 s) to volume 75 % of the effects level, cut
  after the `music.dat` duration with a 2 s fade-out, 1 s fade on a track
  change, then a random track from the 18-track rotation (menu and
  between-rounds tracks excluded). The match-over screen fades music out
  over 1 s.
- Differences: music is not streamed live like BASS. The whole module is
  rendered to PCM (5-minute safety cap per track) on a background thread, so
  the game never stalls but playback starts a moment after the request.
  Streaming remains an open item in `TRACKING.md`.
- Requirement: `libopenmpt` and ALSA must be present at build/runtime.

### 3.3 Speech/music event coverage is partial — **Minor**

Welcome, countdown, warning and winner speech are all wired; speech plays
even when sound effects are off, as in the original. Rare menu/music
transitions may still differ slightly from the original.

### 3.4 No audio device means silence, not failure — **Environment**

Both audio and music engines treat “no device” as a non-fatal condition. The
game runs silently.

---

## 4. Environment / packaging caveats

### 4.1 Assets and music are runtime data — **Environment**

The binary expects:

- `game/assets/manifest.ron` and the prepared PNGs,
- `../assets/original/{dat,snd,music,wurmiemania.cfg}`.

Run from the `game/` directory, or set `WURMIEMANIA_ASSETS` and
`WURMIEMANIA_ORIGINAL`. The release binary is not a single self-contained file.

### 4.2 Config is saved in the user config directory — **Environment**

The original writes `wurmiemania.cfg` beside the EXE. This port never writes
into the original distribution. It reads, in order:

1. `--config PATH` on the command line, or `WURMIEMANIA_CFG`;
2. `$XDG_CONFIG_HOME/wurmiemania/wurmiemania.cfg` (or
   `~/.config/wurmiemania/wurmiemania.cfg`);
3. a legacy `./wurmiemania.cfg` for compatibility (read-only);
4. the shipped `assets/original/wurmiemania.cfg`.

Saving happens only after an explicit Setup change, and always to the XDG
location (or `WURMIEMANIA_CFG`).

### 4.3 Optional features require system libraries — **Environment**

- `--features audio`: ALSA + MP3 decoding (rodio/symphonia).
- `--features music`: also libopenmpt.

Default build has no audio dependencies.

### 4.4 Per-keyboard and gamepad input need `/dev/input` access — **Environment**

The port-only `Devices: MULTI` mode first tries Linux `evdev`, so the process
must be able to open `/dev/input/event*`. On most distributions that means
membership in the `input` group (or a udev rule for the seat user). Without
permission it falls back to XInput2 raw key events, which needs no extra
permission on a pure X11 session. Under Wayland, XWayland gives X11 clients a
single synthetic keyboard, so that fallback cannot separate physical keyboards;
evdev or a pure X11 session is required. XTEST is not listed as a physical
keyboard. Without either backend the Setup hover list says `No access` and the
game keeps the original merged keyboard input. The game never fails to start. Set
`WURMIEMANIA_EVDEV=0`, `WURMIEMANIA_XI2=0` or `WURMIEMANIA_MULTIKEYBOARD=0` to
skip a backend.

Gamepads are evdev-only: XInput2 is keyboard-only. A gamepad is identified by
its `EV_ABS` axes plus standard `BTN_*` buttons, and the same `/dev/input`
permission rules apply. Left/right/fire can be rebound to any supported
gamepad button or axis direction in Setup.

**keyd** grabs every physical keyboard and re-emits through one virtual device,
so neither backend can separate keyboards behind it. Exclude the device(s) the
game should read directly in `/etc/keyd/*.conf` (or stop keyd). The Setup hover
list shows a warning when it detects a keyd virtual keyboard.

---

## 5. Verification caveats

### 5.1 Xvfb validation could not deliver synthetic keyboard events — **Verification**

The game was run under a virtual X server for screenshots and mouse-driven
menu/setup/AI tests. `xdotool` mouse clicks worked, but synthetic key presses
did not reach the macroquad window. Therefore:

- menus, setup, countdown, gameplay, AI and round-over were verified visually;
- **human key input in a live round was not verified in this environment**;
- the round-advance “press fire” flow is unit-tested and code-reviewed but
  needs one real-desktop play test.

### 5.2 Unit tests and a seeded replay, but not a frame-exact oracle — **Verification**

The tests cover settings round-trips, RNG, grid/physics, jobs, bonuses,
entities, AI plans, modal hit boxes, match flow, per-keyboard routing and a
fixed seeded replay. They do not prove the port is bit-identical to the
original; that would require a frame-by-frame oracle and the original's exact
startup seed.

---

## Bottom line

The port is a complete, playable implementation of WurmieMania’s rules and
assets. It is closest to the original in movement, trails, jobs, bonuses,
projectiles, menus and round flow. The largest remaining cosmetic gaps are the
true 3D worm mesh and the exact GLScene camera/particle effects; the largest
verification gap is a human-driven multi-round test. The AI is faithful to the
original’s *design* but still weak
in practice, which is why the stronger-bot work is tracked separately in
`TASKS.md`.
