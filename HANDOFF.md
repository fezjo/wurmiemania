# Handoff — WurmieMania Rust port

**Date:** 2026-11-28 (latest state; the history below is 2026-11-27)
**Project:** `/home/fezjo/Games/wurmiemania-rust`
**Crate:** `game/`
**Original:** `/home/fezjo/Games/wurmiemania/WurmieMania.exe`

## LATEST STATE — 2026-11-28 — read this first

### Other parity work in this session (not font related)

A second pass fixed these from `docs/original/06_jobs.md` / `05_playfield_and_worms.md`:

- **Frame order:** input pass → job switch → movement/collision/paint. This is
  the original order, so jobs see the start-of-frame head, activation still
  works on the death frame, branches move/probe/paint on their creation frame,
  the thicker disc is painted before movement, and stopper flags apply the same
  frame.
- **Stopper** requires its own mana > 1 before freezing others.
- **Viruses:** each virus gets its own `Random(200)` drift bias; slots are 65.
- **Rocket** impact now truly excludes the owner (`worm.index == rocket.owner`).
- **Infernal/thicker** activation is latched on the press edge; a mana refill
  while fire stays held does not re-show/resume.
- **Repeller** only skips stopper-paused targets, not a pauser's self-freeze.
- **Infernal/projectile** branch damage cuts every branch in the radius.
- **Erector** y-major brush writes the same three cells as the x-major branch;
  ties choose y-major.
- **Job sounds:** added traveller, speeder, pause, reverser, multiplier (8/13),
  viruses (9/20), repeller, infernal, thick, erekcia, including the shared
  0.3 s debounce for the last three.
- **Menu/match narration:** added the once-only `s_welcome.mp3` (0.35 s after
  the first menu frame), hover-triggered `s_neplayers`/`s_neteams` warnings
  with the red `select_more_*` label, and `crowd.mp3` 4 s after match over
  (0.1 s when Speech is off). All await an audible check.
- **Ability preview:** port-only job-picker pane with embedded web-site
  screenshots; left of the popup, follows the hovered job, `NO PREVIEW` for
  jobs without site art.
- **Per-keyboard input:** Linux `evdev` backend with an automatic XInput2
  raw-event fallback, Setup `Keyboards: SINGLE/MULTI`, a colour-coded hover
  list, and rebinding that records the fingerprint in the cfg's reserved
  bytes. evdev needs `/dev/input` access; XInput2 needs none but is name-based.
  keyd is detected and warned about because it merges physical keyboards into
  one virtual device — exclude the game's keyboard(s) in `/etc/keyd` or stop
  keyd. Unit-tested; XInput2 capture/rebinding was live-tested on Xvfb. A real
  two-keyboard test without keyd is still needed.

Tests: **144 pass**. Live-verified with private Xvfb: 12 mana bars and the
12-player round, round-over/main-menu/exit behaviour, hover growth from the
centre, and a 12-player round after the frame-order change. Nothing here is
user-confirmed yet; `TRACKING.md` keeps the `[!]` flags.

### What the user has confirmed

- The four earlier visual items are good: `Atomic Bomber` label, fireball glow,
  volume row frame, modal geometry.
- Key-code collisions are good (backquote/period fixed).
- Ability menu is good: green `Random` and the requested order.
- Earlier confirmed: digger/tractor animation, Escape pause menu, team score,
  14 players, waiting text.

### The one unresolved issue: the `Volume:` label font

The user says the original font is **Cooper**. They are right that the earlier
Times New Roman identification was wrong. The mistake was comparing the
**full ink bounding box**. The reference `Bonus:` is 66×17 including the
shadow, but its **cap height is ~15 px**. Normalizing by **cap height** makes
Cooper Black at 22 px match; the T.26 **Cooper Antique** sample is even closer.

The user downloaded an antique font:

- Zip: `/home/fezjo/Downloads/cooper-becker-antique-cond-regular.zip`
- Extracted:
  `/tmp/fonts/user_antique/Cooper Becker Antique Cond Regular/Cooper Becker Antique Cond Regular.ttf`
- Metadata: family `Cooper Becker Antique Cond`, style `Regular`.

**NEXT ACTION:** render `Bonus:` with that TTF, normalize by **cap height
15 px**, and compare with `game/assets/items/bonus_sa.png` and the T.26
Cooper Antique sample. If it matches:

1. Render `Volume:` with it at cap height 15, add the 1-px dark shadow, and
   save it as `game/assets/custom/volume_sa.png`.
2. Adjust `VOLUME_LABEL_X`, `VOLUME_VALUE_X`, `VOLUME_ROW_W` in
   `game/src/ui.rs` (currently 295 / 400 / 140).
3. Build, screenshot, and ask the user.

Do **not** normalize by the full ink height; that is what made Cooper look
wrong and led to the false Times identification.

### Current placeholder (not user-confirmed)

`game/assets/custom/volume_sa.png` is currently **Cooper Black 22 px** at cap
height 15. It is drawn at:

- `VOLUME_LABEL_X = 295`, `VOLUME_Y = 430`
- `VOLUME_VALUE_X = 400`
- `VOLUME_ROW_W = 140` (hit box ends before the `LEFT RIGHT` glyphs)
- reads `Volume: 50`; screenshot `/tmp/wm-volume-cooper-final2.png`.

The label is embedded via `include_bytes!` in `game/src/font.rs` and inserted
as the `volume` label; `prepare_assets` does not touch `game/assets/custom/`.

### Font files and comparison artifacts

- `/tmp/fonts/COOPBL.ttf` — Cooper Black
- `/tmp/fonts/cooper_std/CooperBlackStd.otf` — Cooper Std Black
- `/tmp/fonts/CooperStar-Black.ttf`, `CooperStar-ExtraBold.ttf` — open-source
  Cooper revival
- `/tmp/fonts/user_antique/...` — user's Cooper Becker Antique Cond
- `/tmp/fonts/Timesbd.TTF` — Times New Roman Bold (no longer preferred)
- `/tmp/fonts/antique_preview.png` — T.26 “Antique Regular” sample
  (black text on transparency; composite on dark and use white)
- `/tmp/cooper_cap_normalized.png` — cap-height-normalized comparison
- `/tmp/cooper_antique_normalized.png` — Cooper Antique vs Cooper Black
- `/tmp/fontcmp_cooper/index.html` — browser comparison
- `/tmp/fontcmp_sizes/index.html` — Times/Cooper size sweep
- `/tmp/fontwords/index.html` — all pre-rendered words + single-line sample

### Build / test

- `WURMIEMANIA_AUDIO=0 cargo test --lib` → **144 passed**
- `WURMIEMANIA_AUDIO=0 cargo build --bin wurmiemania` → clean
- No user processes were touched. Use only PIDs you start.

### Work rules

- Do not kill user processes; only PIDs you started.
- Do not overwrite configs; use `--config /tmp/...`.
- Read `docs/original/`, not `analysis/specs/`.
- Do not claim something is fixed; leave `[!]` until the user confirms.
- Record deviations in `15_deviations.md`; log changes in `PARITY_LOG.md`.
- **Normalize fonts by cap height, not full ink height.**

## Read this first

The authoritative behaviour reference is now **`docs/original/`**. It is built
function-by-function from `analysis/decomp/decomp2/` with code snippets and
constants decoded from the EXE. `analysis/specs/` is **superseded** and must not
be used as evidence.

The user is the final authority. When the decompiler and the user disagree, the
user is right and the decompiler reading is wrong. Two examples from this
session:

- `hit_the_fire_button` is **not static**. It is animated by a sine in state 8.
- The rocket impact **does exclude its owner**.

Do not claim anything is fixed. Leave items `[!]` in `TRACKING.md` until the
user confirms visually.

## The user's latest corrections

1. **`hit_the_fire_button` is not static.** State 8 computes
   `scale = 0.03*sin(elapsed*4.0) + 1.0` and passes it to `FUN_00894c2c` for id
   `0x4e2a`. The item's base scale is `1.5`, so the drawn scale is
   `1.5 * (1 + 0.03*sin(4t))` around its centre. Implemented in
   `App::draw_round_over` using `round_over_time`.
2. **Mana bars must stay visible when everyone is dead.** At round end
   (`008a60e0:1430-1462`, state 6) the original sets `+4 = 1` and mana `= 81.0`
   for every configured player. The bars therefore reappear full on the result
   screen, showing who has not pressed fire. Implemented in `finish_round`.
3. **Bonus icons are still not drawn correctly.** Original evidence
   `/tmp/wm/orig12_game.png` shows that the icons are opaque bordered tiles, so
   keep the `is_bonus_icon` opaque path. Two concrete bugs were fixed:
   - Hidden/visible blink phases were inverted in `draw_bonuses`; now uses
     `BonusPhase::icon_visible()`.
   - Bonus icon PNGs were being colour-keyed from their top-left pixel, but
     their top-left pixel is part of the coloured border. Keying it erased the
     frame and left the black interior. `texture_from_entry` now treats the
     bonus icon set (`cherry*`, `fire*`, `bomb*`, `heart*`, `poison*`,
     `b_up_*`, `b_down_*`, `b_digger_*`, `b_xonix_*`, `b_no_*`) as opaque.
   The user still needs to say what remains wrong visually.
4. **Rocket launcher must not kill its owner.** `008b42cc:2130-2205` starts the
   impact loop with `if (victim != rocket_owner)`. The owner exclusion was
   restored in `update_rocket`.
5. **Warper and repeller** — the user reports the warper now seems to work.
   - Repeller: the original shoves `+0x20` (movement base) and branch current
     points. The port applies movement from `x`/`branch_prev` on the next
     frame, so pushing only `prev` was overwritten. `apply_repeller` now shoves
     the current head position and both branch current/previous points.
     **Still awaiting a live confirmation.**
   - Warper: root cause found. The port only checked the wrap after a death
     test and placed the worm at the guessed `612` destination, so a left-edge
     exit wrapped to 612 and then straight back to 2. The original checks
     every warper frame and uses inside destinations `605/2` and `405/2`.
     User: “warper seems to work”.
   - “Some others probably also” means every job still needs a live click/hold
     test, not just unit tests. See the checklist below.

## Latest continuation (after the user's follow-up reports)

Implemented, all awaiting user confirmation unless noted:

- **Deterministic digger/bomb animation.** The tractor/digger and bomb
  animations were misread as `Random(4)` per frame. The disassembly shows
  `round((now − +0x58) * 8) mod 4` for the digger (`008bdd54:0x8be104`) and
  the bomb fuse (`008be488:0x8be5b4`), and `* 7` for the blast
  (`:0x8be834`). This removes the visible jitter. `09_entities.md` corrected.
- **In-match Escape confirmation.** First Escape pauses and asks for a second;
  any other key/click cancels. Deliberate deviation from the original's
  immediate abort (`15_deviations.md`).
- **Team score HUD.** Rebuilt from `008bbfe8:498-663` and a live original team
  round: `team` at `(184.4+87t,22.2)` size 51.2×25.6, plain digit at
  `(230+87t,22)`, score digits at `y=36` starting at `x=186+87t`. No more
  overlap or intrusion into the playfield.
- **Master volume + speech hit boxes.** Setup now has `Volume: 0..100`
  (persisted in cfg byte `g[17]`, so the 164-byte format is unchanged; effects
  and music use the same master gain, no hidden half factor). The
  sounds/speech/music hit boxes were misaligned with the drawn labels (speech
  was drawn at x=170 but only clickable at x=256); they now cover the label and
  value. This is the likely cause of “speech is still on when launching”.
- **Volume styling and modal frames.** The composed `VOLUME` label now uses
  white glyph masks (the source letter glyphs are cyan, so a white tint could
  not work). Only the cyan core is recoloured; dark shadow pixels keep their
  colour, avoiding a white halo. Modals use explicit 1-px cyan edge rectangles
  because `draw_rectangle_lines` left the left edge invisible; the player-type
  panel is 94→118 px so `CPU iq 10` fits. User confirms the frames look better
  but wants the next agent to compare the exact modal geometry with the
  original.
- **Bottom waiting/ready labels** are centred over their mana bars; the
  right-hand column shifts 539→553 between `waiting` and `ready`.
- The user confirmed: digger animation, Escape pause menu, team score, 14
  players and waiting text are good.
- **14-player extension.** `MAX_PLAYERS=14`, 14 config records (legacy 164-byte
  cfg still loads), 14 bonus slots, 14 colours, 14 setup rows at 14-px pitch
  with 0.9 label scale, six bottom mana bars (`x=16+105k`, width 83), 14-rank
  scoreboard at 30-px pitch, xonix map cell moved from 12 to 15. Verified live:
  a 14-player deathmatch and a 4-team match start and show all 14 mana bars.
  Default config still has only players 1/2 active; use the Setup rows or a
  188-byte config to enable more.

New in this continuation (2026-11-27, after the handoff):

- **Modal geometry pass.** The cyan frame is now inset to
  `(x+3, y+4, w-7, h-7)` inside the panel quad, matching the visible frame in
  original captures (the `empty` material's margin). The player-kind popup now
  uses the original `122×94` panel at `(132, 58+16p)`, rows at `+16`, and the
  original human/off/cpuiq0/cpuiq10 order. The team popup uses
  `(mouseX-24, mouseY-62)` with rows `(mouseX-8, mouseY-24+16k)`. The job popup
  is mouse-relative at `(440, -(mouseY/2)+58+16p)` with its first row at `+16`.
  Popups are no longer clamped to the 640×480 frame. Verified with live port
  screenshots on a private Xvfb display and compared with original captures
  `/tmp/wm/orig_setup_modal2.png` and `/tmp/wm/orig_job_modal2.png`.
- **Fireball black square fixed.** `shot` and `fire_ball` now derive alpha from
  brightness, like `myst*`/`atomic*`. Their near-black gradient surrounds are
  transparent; the cores stay opaque.
- **`Atomic Bomber` boldness root cause found.** The additive-alpha rule used
  `entry.name.starts_with("atomic")`, which also matched `atomic_bomber_sa`.
  It replaced the label's real alpha on 30.5% of its pixels, eroding the glyph
  edges. The rule now matches only numbered `atomicNNN`/`mystNN` frames plus
  `shot`/`fire_ball`. A live screenshot shows normal stroke weight.
- **Confirmed by the user:** the four previous items (Atomic Bomber label,
  fireball background, volume row style, modal frame/text fit) are good.

Further user reports fixed in this continuation:

- **Volume row.** Moved to `(295,430)`, right of `Background Effect` and above
  `Music`, left of the original `LEFT RIGHT` glyphs. It now reads title-case
  `Volume:` with a colon. **User correction: the label font is Cooper.** The
  earlier Times New Roman identification was based on full ink height; at
  equal **cap height** Cooper Black 22 px matches. The T.26/URW Cooper Antique
  sample is even closer, but the exact commercial file is blocked. The
  embedded `volume_sa.png` uses Cooper Black 22 px at the reference cap height
  with the same dark shadow. Every value (`off`, `10`..`100`) uses the same
  scale and tight tracking.
- **Composed fallback labels.** All composed text (player `13`/`14`, key names
  such as `MINUS`, volume `20`..`100`) now uses natural glyph width plus `-4`
  px tracking. `13`/`14` also normalize their tallest digit to the pre-rendered
  15-px two-digit height, so they match `1`..`12` in size and spacing.
- **Key-code collisions.** OEM punctuation now maps to Windows `VK_OEM_*`
  codes instead of ASCII: backquote (192) no longer binds as `NUM0`, period
  (190) no longer displays as `DEL`, apostrophe (222) no longer collides with
  Right, and comma (188) no longer collides with PrintScreen. `grave` is the
  fallback name for backquote.
- **Ability menu.** The `Random` row is green like the original; the list now
  uses the user's requested order (Killer first, Random last). Job ids and cfg
  encoding are unchanged.

Confirmed in the latest user reply:

- **Key-code collisions** are good (` backquote`/period fixed).
- **Ability menu** is good (green `Random` and the requested order).

Still open (2026-11-27 snapshot; superseded by the 2026-11-28 section at the
top — do not use this list as the current state):

- The volume title-case/font/spacing and composed-label spacing await the
  user's visual confirmation. The label font is now known to be Cooper; see
  the top section and the user-downloaded Cooper Becker Antique Cond font.
- **Per-keyboard USB input** was requested but explicitly deferred by the user.
  macroquad/miniquad key events have no device id; the viable Linux backends
  are raw `evdev` (needs `/dev/input` read access) or XInput2 (uncertain under
  Wayland). See `TASKS.md`.
- The user asked whether there are tests for **all abilities and bonuses**.
  There is now a smoke test for every job id 1..20 (`every_job_can_be_activated`)
  and every bonus type 0..10 (`every_bonus_type_can_be_picked_up`), plus the
  existing cost/targeting/effect tests. Still missing: a fully explicit
  per-job/per-bonus assertion matrix for every branch (blocked, denied,
  teammate, edge, 14-player), so this remains an open task in
  `TRACKING.md` §5.

## Work done in the earlier continuation

These are new, from the decompiled source, and still await user confirmation:

- **Warper** (`src/sim/worm.rs`): the wrap checks now run every frame while
  fire is held with mana > 1, not only after the death test. Destinations are
  `x<2 → 605`, `x>=606 → 2`, `y<2 → 405`, `y>=406 → 2` (read from the encoded
  doubles `0x4082e800` and `0x40795000`). Both current and previous positions
  are set, so no cross-map trail is drawn. Branches survive out-of-bounds while
  the warper is active but are not wrapped (`00897ea8:3258-3301`).
  `teleport.mp3` plays once per wrapped axis.
- **Bomb fuse** (`src/sim/entities.rs`): the fuse was not harmful in the port.
  `008be488:108-192` tests every worm head and branch within 7 px on **every**
  fuse frame, owner included. This was the reported “ran through a bomb with
  speed boost”. Blast damage now also uses the original five sample points
  (centre and ±16 px on each axis, `:246-494`). The fuse does not carve the
  map; all map writes are in the blast phase. The docs in `09_entities.md` were
  corrected (they previously claimed a fuse carve).
- **`Atomic Bomber` setup label** (`src/assets.rs`, `src/font.rs`,
  `src/ui.rs`): label sprites now carry tight alpha bounds. `ui::label` draws
  those bounds instead of cropping the fixed `menu_items.dat` box, which cut
  the bottom/right of long labels (`atomic_bomber_sa` ink is 148×18 on a
  160×32 canvas).
- Tests at the end of the latest continuation: **116 pass**, including warper
  edge/axis/branch cases, a speed-boosted worm crossing a live bomb fuse,
  deterministic animation timing, volume persistence, audio hit-box alignment,
  and a 14-player start.

## Documentation completed

`docs/original/` now contains:

| File | Contents |
|---|---|
| `01_boot_and_frame.md` | FormCreate, frame hook, dt, complete state machine |
| `02_config_data_assets.md` | cfg, `menu_items.dat`, `keys.dat`, sounds/music tables |
| `03_ui_shell_and_menu.md` | menu model, hover, main menu, About, marquee, result screens |
| `04_setup_screen.md` | setup layout, every modal, key rebinding, start-position preview |
| `05_playfield_and_worms.md` | map, worm struct, movement, probes, branches, death |
| `06_jobs.md` | all 20 jobs, mana, costs, infernal, branches |
| `07_weapons_and_effects.md` | rockets, atomic, lasers, fireballs, shots, viruses |
| `08_bonuses.md` | spawn/idle/pickup state machine, 4 Hz icon animation, effects |
| `09_entities.md` | fireballs, diggers, xonix, bombs, viruses, death, reticle |
| `10_hud_and_rendering.md` | HUD, scoreboard, 12 mana bars, map, grid, head/glow |
| `11_round_and_match_flow.md` | spawn modes, countdown, scoring, match end |
| `12_ai.md` | IQ0/IQ10, planner, job overlay, input pipeline |
| `13_audio_and_speech.md` | BASS usage, panning, music, speech, countdown clips |
| `14_known_original_bugs.md` | quirks that are part of observed behaviour |
| `15_deviations.md` | deliberate port differences |
| `font_inventory.md` | label font ID (Times New Roman Bold ~22 px) and glyph coverage |
| `PARITY_LOG.md` | every change made this session, with evidence |

Helper: `analysis/tools/pe.py` decodes data from the EXE
(`ext80|f32|f64|i32|str|dump|secs`). x87 constants must use `ext80`.

## What was changed this session (all awaiting user verification)

See `docs/original/PARITY_LOG.md` for the full table. Highlights:

- Hover: real `FUN_0089f130` multiplicative grow/shrink, 1.05 cap, centre
  anchored; result buttons and modals included.
- `hit_the_fire_button`: sine pulse above.
- Countdown: `get_ready` 0.5 s, `3/2/1/go` at `(287,223)` scale 5.0, 0.6 s
  steps, 0.5 s after `go`, worms moving during the countdown without input.
- Mana bars: all 12, exact anchors, `min(mana,81)` fill, 3-px bright + 2-px
  dark, and restored at round end.
- Playfield: 1:1 mapping `(16+x,56+y)`, border `(16,56)-(624,464)`.
- Background grid: random spacing/speed/colour per round.
- Bonus cooldown `Random(round(1500/speed))/10`; visible random part
  `Random(round(2500/speed))/10`; icon animation 4 Hz deterministic.
- Branch probes: own colour kills only at the +3 px look-ahead; 2x2 own cells
  ignored; removed grace/clamp/reflection; multiplier `b0` angle fixed to
  `H+60`; `b4` only once per round.
- Xonix: no sprite, one map cell per frame, rendered white.
- Fireball/laser max sizes 18/14; owner rules; atomic per-frame crush/damage;
  digger random frames and asymmetric carve; effects use previous head.
- Stopper/pauser run the normal update with speed 0.
- Spawn modes: mode-3 transposed grid, mode-5 race, heading centre `(304,204)`.
- HUD positions: logo `(-8,-8)`, swatches `(184+37r,22)`, real-time digits
  `580/592/611/623`.
- Start-position preview: hover-only, hidden when no row is hovered; removed
  non-original yellow selection highlighting.

## Known still-open / suspect areas

- **`Atomic Bomber` label** — confirmed good by the user.
- **Killer/bonus fireball background** — confirmed good by the user.
- **Volume label/spacing** — now title-case `Volume:` with a colon and one
  consistent value style; awaiting confirmation.
- **Player numbers 13/14** — condensed and height-normalized; awaiting
  confirmation.
- **OEM key codes** — confirmed good by the user.
- **Ability menu** — confirmed good by the user (`Random` green, requested
  order).
- **Bonus icon appearance** — opacity/blink fixed; the user still reports
  tractor/xonix issues. Original screenshot `/tmp/wm/orig12_game.png` confirms
  that bonus icons really are opaque 16×16 tiles with a 1-px coloured border
  and black interior, so the opaque treatment is correct — do **not**
  colour-key them (the border colour is reused inside the art). The remaining
  difference is likely the 4 Hz frame cycle or the beam; compare a frame
  sequence with a live original. The **entity** digger animation is now
  deterministic 8 Hz.
- **Repeller** — implemented and unit-tested, but no live human confirmation.
- **Other jobs** — test every job live: press, hold, release, edge of field,
  mana exhausted, with/without a target. Add a one-test-per-job matrix (see
  `TRACKING.md` §5).
- **14-player polish** — the 14-row Setup is tight (14-px pitch, 0.9 scale);
  the team-number column for teams 3/4 and the 14-rank scoreboard pitch still
  need a visual pass. The default config only activates players 1/2.
- **Worm head/glow** — procedural circles; original is two `TGLLightSource`
  objects plus glow sprites. Documented deviation.
- **Infernal visual** — two small particle clusters; original uses
  `TGLFireFXManager`. Gameplay geometry exact, appearance approximated.
- **Positional audio** — not implemented; volume is now a master level only.
- **IQ10 AI** — simplified hazard model vs `12_ai.md`.
- **Countdown speech overlap** — fixed timers with slight clip overlap are
  original; verify audibly, including with Speech OFF.

## Running 14 players

The port accepts the legacy 164-byte 12-player cfg and writes a 188-byte
14-player cfg. To make all 14 active without clicking every Setup row, write a
188-byte file: 14 records of `[kind, job, 0,0,0,0,0,0, left, right, fire, team]`
(kind 2 = human, 3 = IQ0, 4 = IQ10) followed by the 20-byte global block
(`g[0]=bonuses`, ..., `g[17]=volume`). The Setup screen always shows all 14
rows.

## Verification process for the next agent

1. Run the original under Wine/Xvfb and the port side by side.
2. Reproduce one complaint at a time. Capture screenshot/frame pairs.
3. Read the cited function end-to-end before editing.
4. Make the smallest change; re-run the same comparison.
5. Leave the item `[!]` until the user confirms.

For headless port screenshots, start your own Xvfb and game; never kill the
user's existing `:99`/Proton processes. Example private display:

```bash
/tmp/wm/xvfb/usr/bin/Xvfb :98 -screen 0 1280x960x24 -ac +extension GLX +render -noreset &
DISPLAY=:98 WURMIEMANIA_AUDIO=0 ./target/debug/wurmiemania --config /tmp/wm-test.cfg &
DISPLAY=:98 xdotool mousemove 600 335 click 1   # logical (300,167) = Deathmatch
DISPLAY=:98 import -window root /tmp/shot.png
```

## Build / test status

- `WURMIEMANIA_AUDIO=0 cargo test --lib` → **144 passed**
- `WURMIEMANIA_AUDIO=0 cargo build --bin wurmiemania` → succeeds
- Passing tests are not evidence for the visual complaints.

## Work rules

- **Do not kill user processes.** Only PIDs you started. Never broad
  `pkill`/name kills for `wurmiemania`, `WurmieMania.exe`, or `Xvfb`.
- **Do not overwrite configs.** Use `--config /tmp/...` or `WURMIEMANIA_CFG`.
  Never modify `assets/original/wurmiemania.cfg`.
- Read `docs/original/`, not `analysis/specs/`.
- A unit test or a successful build is not a fix.
- Record any deliberate deviation in `docs/original/15_deviations.md`.
- Log every parity change in `docs/original/PARITY_LOG.md`.
