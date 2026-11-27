# WurmieMania port — difference tracker

Single source of truth for everything that is **broken**, **missing**, or
**deliberately different** from the original. Update the status and notes as
items are fixed.

Status legend:

- `[ ]` open / not yet fixed
- `[~]` changed on purpose, with a note on why the port's way is better or acceptable
- `[x]` fixed and verified against the original
- `[!]` currently broken / user-reported regression

Comparison sources:

- Original game running under Wine + Xvfb.
- Original screenshots in `analysis/reference/`.
- Decompiled code in `analysis/decomp/decomp2/`.
- Specs in `analysis/specs/`.
- User reports.

---

## 1. User-reported issues (highest priority)

### Asset scale / placement methodology

- [!] **Some sprite/ghost scales were guessed instead of taken from the decompiled code.**
  - Current entity renderer uses a mix of native PNG sizes and hand-chosen
    constants (e.g. rocket 16 px, atomic native 64×96). This is wrong.
  - Correct method: read every `FUN_00888cbc` (width) and `FUN_00888ce4`
    (height) call in `analysis/decomp/decomp2/008b42cc_FUN_008b42cc.c`,
    `00897ea8_FUN_00897ea8.c`, `008bbfe8_FUN_008bbfe8.c`, etc., and extract
    the exact constants. Account for the original GLScene camera projection
    where world size differs from final screen size.
  - Produce `analysis/specs/sprite_sizes.md` with: sprite/material, width,
    height, world position offset, rotation formula, source line/address.
  - Re-check "ghosts" (the white glowing head/afterimage in the original) —
    confirm whether the port should draw a glow and what exact size it is.
- [ ] **Lasers rotated incorrectly** — see weapons section.


### UI / setup

- [!] **Setup hover feedback is missing.**
  - Original: hovering a setup item enlarges it slightly, so the mouse target is visible.
  - Port: main menu has hover pulse, setup screen does not scale hovered cells or modal choices.
  - Target: add hover scale/pulse to setup rows, headers, toggles, Back, and modal choices.
- [!] **Selection boxes do not have the cyan frame.**
  - Original: selection/modal boxes use a cyan frame (verify exact color and geometry in decompiled menu code).
  - Port: modal panels use a gray border.
  - Target: match original cyan border and panel geometry.
- [!] **Spawn-position selector does not show its diagram preview.**
  - Original: `into_the_middle_pic`, `away_from_the_middle_pic`, `circle_pic`,
    `proportional_random_pic`, `random_pic`, `race_pic` (64×64) previews.
  - Port: only text values are drawn.
  - Target: draw the matching preview when the selector/modal is open (and confirm original placement).
- [ ] **Setup text can still collide/overflow.**
  - Example: long "CPU iq 10" touches the Left column; some key names may be missing/fallback text.
  - Target: compare column spacing/scale with `analysis/reference/original_player_type_modal.png` and setup screenshots.
- [ ] **Other setup modal pickers need geometry validation.**
  - Player-type and job panels were corrected; start-position, games, speed,
    team, and key-rebind panels need a screenshot/click check against the original.
- [x] **Comma/dot/semicolon/slash showed `VK190`.**
  - Key names now use the ASCII codes from `keys.dat` plus OEM fallbacks.
- [x] **Race mode spawned the last player below the field.**
  - Race rows now use `(slot + 0.5) * 408 / n`; added test.

### Rendering / HUD

- [x] **Playfield was too high/large, causing HUD overflow.**
  - Screen map now matches original: border at x=15..623, y=56..464; interior 607×407.
- [x] **Mana bars were missing.**
  - Added 7×83 outer bars at x=4 (players 0..5) and x=628 (players 6..11),
    stacked every 90 px, fill proportional to mana/81.
- [x] **Background was not faithful.**
  - Replaced with moving 83×53 olive grid, matching original line color/phase.
- [x] **In-game logo was cut off at the top.**
  - Shifted the HUD logo down from y=-18 to y=-10.
- [ ] **HUD score/rank details are still approximate.**
  - Rank squares and score digits are close; verify exact offsets/scale and 12-player crowding.
- [ ] **Real-time digits can be clipped/overlap at the right edge.**
  - Target: match original `HH:MM` positions without clipping.
- [ ] **Setup/menu label scaling may differ slightly from GLScene camera scale.**
  - Labels use `menu_items.dat` natural sizes; original camera may scale some items.
- [x] **Worms had a drawn head/eyes that the original does not have.**
  - Removed the head sprite; trails end at the raster brush.
- [ ] **Worm head glow/body thickness may differ.**
  - Original displays a bright leading glow; port currently only has the trail brush.
- [ ] **Menu marquee is composed glyphs, not the original 81-sprite marquee.**
  - Looks similar; speed/spacing may differ.

### Weapons / effects

- [!] **Rocket sprite size is wrong.**
  - Current: 16×16 flight sprite and rotation.
  - User reports it is smaller than the original after the size change.
  - Target: verify original screen size under Wine; likely flight 32–48 px, explosion 24–32 px; keep rotation.
- [!] **Atomic bomb does not visually fill its cleared radius.**
  - Current: cloud uses native 64×96 asset; carve radius is 50 world px.
  - Target: size cloud/effect to cover the radius-50 damage area; verify target/blink and cloud frame sequence.
- [ ] **Atomic launch blinking/explosion animation needs visual verification.**
  - Added a blinking target crosshair and `atomic001..099` cloud frames; test in game.
- [x] **Rocket did not rotate.**
  - Rotation now follows `atan2(aim - position)`.
- [x] **Teleport effect was missing.**
  - Added expanding cyan ring + `teleport.mp3` event.
- [!] **Reproducer/multiplier branches do not exist.**
  - Jobs emit `JobEvent::Branches`, but there are no moving branch agents, no branch
    trail/collision/death/promotion. This is the largest gameplay gap.
  - Target: implement 5 branch agents with positions/angles, movement, 2×2 trail,
    collision, death/promotion, and re-use gates.
- [!] **Infernal/flamethrower visual is missing.**
  - Jobs apply clearing/kill effects; renderer does not draw flame visuals.
  - User notes the original may also not show it (possibly missing asset). Verify
    original behavior, then either add a procedural flame or document as original bug.
- [!] **Lasers are rotated incorrectly.**
  - Current renderer uses horizontal for beams 0/1 and vertical (90°) for 2/3.
  - Verify the original texture orientation and beam direction/rotation; likely
    right/left/down/up need distinct angles, and `laserh`/`laserv` may already be
    pre-rotated.
- [ ] **Other weapon sizes may be off.**
  - Killer fireball/bonus fireball/shooter bullets/lasers/bombs/diggers/viruses
    now use native/approximate sizes; verify against original footage.
- [ ] **Projectile collision tests only the worm head, not five body segments.**
  - Original checks head + five segments; branch/body state is missing.

### Bonuses

- [!] **User reports no bonuses spawning.**
  - Code path exists and a bonus icon was observed in a 12-player long test.
  - Suspects: round ends before the 30–32.9 s cooldown, bonuses toggled off in the
    loaded config, or an interaction bug.
  - Target: reproduce from a clean config; add a debug/test spawn; verify beam/icon/
    pickup timings; make sure the first bonus is actually reachable in normal matches.
- [ ] **Bonus beam/icon visual anchoring/size needs verification.**
  - Beam now uses native 48×96 `mystNN`; icon 16×16.

---

## 2. Gameplay behavior differences

- [ ] **Multiplier/reproducer branch agents** — see above; biggest gap.
- [ ] **Stopper/pauser**: port skips the worm update entirely; original zeroes speed
  but still runs some trail/collision bookkeeping.
- [ ] **Projectile/body-segment collisions** — head-only.
- [ ] **Team mode and match-over flow** are implemented/unit-tested but not played
  end-to-end by a human.
- [ ] **AI IQ10** follows original plan search but often self-dies; original also
  weak. Stronger bots are intentionally postponed in `TASKS.md`.
- [ ] **RNG seed** differs (clock vs original startup seed); sequences are not
  frame-identical.
- [ ] **x87 80-bit vs Rust f64** can drift slightly over long matches.
- [ ] **Original 13th worm / xonix color quirks** are approximated.
- [~] **Network menu items absent** — they were unused/unreachable in v1.6; intentional.

---

## 3. Audio

- [x] **Sound/music were disabled by default.**
  - `music` is now a default feature; `--no-default-features` gives a silent build.
- [x] **MP3 effects and tracker music initialize successfully.**
  - Verified status: `audio: ready`, `music: ready`.
- [ ] **No positional panning/attenuation**; original pans by screen position.
- [ ] **Tracker music rendered offline** (whole track to PCM) rather than live module
  playback; loop points/decode pause differ.
- [ ] **Speech/music event coverage is partial** (e.g. first-entry welcome speech).
- [ ] **Stereo swap option** is stored but not applied to playback.

---

## 4. Environment / packaging

- [x] **Config is no longer overwritten in the project/original tree.**
  - Defaults to XDG config; `--config PATH` and `WURMIEMANIA_CFG` supported.
  - Legacy `./wurmiemania.cfg` is read-only for compatibility.
- [ ] **Release binary is not self-contained**; needs `game/assets` and
  `../assets/original`.
- [ ] **AW/ALSA/libopenmpt required for audio/music**; silent fallback otherwise.
- [ ] **Window is 1280×960 letterboxed**; original ran 640×480. Logical frame is exact.

---

## 5. Verification / test gaps

- [ ] Human keyboard input in a live round has not been tested on a real desktop
  (Xvfb synthetic keys do not reach macroquad).
- [ ] Every setup modal needs one click-through comparison.
- [ ] Full multi-round human match and match-over/crowd sequence need a real test.
- [x] 90 unit tests pass (`cargo test --lib`).
- [ ] Add screenshot/deterministic regression tests for HUD, modal geometry, weapon sizes.

---

## 6. Work rules for the next agent

- **Do not kill user processes.** Only kill PIDs you started yourself. Never use
  broad `pkill`/name-based kills for `wurmiemania`, `WurmieMania.exe`, or `Xvfb`.
- **Do not overwrite configs.** Run tests with
  `--config /tmp/wurmiemania-test.cfg` or `WURMIEMANIA_CFG=/tmp/...`.
  Never modify `assets/original/wurmiemania.cfg`.
- Use the reference images in `analysis/reference/` and the original game under
  Wine/Xvfb for visual comparison.
- Update this file when an item is fixed or deliberately changed.
