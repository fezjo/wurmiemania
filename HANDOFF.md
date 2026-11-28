# Handoff — WurmieMania Rust port

**Project:** `/home/fezjo/Games/wurmiemania-rust` (crate `game/`)
**Original:** `/home/fezjo/Games/wurmiemania/WurmieMania.exe`

## Where things are

- **Behaviour reference:** `docs/original/` (built function by function from
  `analysis/decomp/decomp2/`, constants decoded with `analysis/tools/pe.py`).
  `analysis/specs/` is superseded; do not use it as evidence.
- **What changed and why:** `docs/original/PARITY_LOG.md` (every behaviour
  change with its evidence), `docs/original/15_deviations.md` (deliberate
  differences), `docs/original/14_known_original_bugs.md` (original quirks).
- **What the user has verified:** `TRACKING.md`. `[?]` means implemented and
  waiting for the user's look or listen; `[x]` is user-confirmed. Never flip a
  mark yourself.
- **Backlog:** `TASKS.md`. **Known approximations:** `CAVEATS.md`.

| Doc | Contents |
|---|---|
| `01_boot_and_frame.md` | FormCreate, frame hook, dt, state machine and its port mapping |
| `02_config_data_assets.md` | cfg, `.dat` files, asset pipeline |
| `03_ui_shell_and_menu.md`, `04_setup_screen.md` | menu model, hover, marquee, setup and pickers |
| `05_playfield_and_worms.md` | map, movement, probes, branches, death |
| `06_jobs.md`, `07_weapons_and_effects.md`, `08_bonuses.md`, `09_entities.md` | jobs, projectiles, bonuses, entities |
| `10_hud_and_rendering.md`, `11_round_and_match_flow.md` | HUD, scoring, spawn modes, round/match flow |
| `12_ai.md`, `13_audio_and_speech.md` | IQ0/IQ10, audio and music |
| `font_inventory.md`, `function_map.md` | label font identification; address to name map |

## Module map

`game/src/`: `main.rs` (window, letterbox, pacing), `app.rs` (frame tick,
screens, HUD, audio wiring), `ui.rs` / `marquee.rs` / `previews.rs` (menus),
`keymap.rs` / `keyboard.rs` (keys, per-keyboard evdev/XInput2, gamepads),
`font.rs` / `cooper.rs` / `label_text.rs` (labels), `assets.rs` / `dat.rs` /
`bmp.rs` / `bin/prepare_assets.rs` (data), `audio.rs` / `music.rs`,
`render.rs` / `firefx.rs`, and `sim/` (rules: `worm`, `grid`, `jobs`, `bonus`,
`entities`, `ai`, `settings`, `sandbox`, `rng`).

## Working rules

- The user is the authority. When the decompiler reading and the user disagree,
  re-read the disassembly; do not argue from the decompiler alone.
- A unit test or clean build is not a visual fix. Leave items `[?]` until the
  user confirms.
- Do not kill user processes; only PIDs you started. Do not overwrite configs:
  use `--config /tmp/...` or `WURMIEMANIA_CFG`, and never touch
  `assets/original/wurmiemania.cfg`.
- Record deviations in `15_deviations.md` and parity changes in `PARITY_LOG.md`.
- Normalize fonts by cap height, not full ink height (see `HANDOFF_FONT.md`).

## Open items

- Infernal visual (`firefx.rs`): checked against a software raster only;
  needs a look in the running game.
- A full multi-round, many-player match through match-over on a real display;
  human key input in a live round was never verified under Xvfb.
- Two-physical-keyboard test without keyd (evdev path).
- Positional pan law and the music sequencer are unit-tested but not heard
  (`TRACKING.md` section 3).
- The IQ10 bot is weak; stronger bots are post-completion work in `TASKS.md`.
- Open decompilation questions are at the end of each `docs/original/NN_*.md`.

## Debugging aids

- `--sandbox` (or F9 on the main menu): test level, see `game/README.md`.
- `WURMIEMANIA_SCREENSHOT=out.png`: opens Setup, saves the 640x480 frame after
  8 frames, exits.
- `WURMIEMANIA_PROF=1`: per-second frame timing. `WURMIEMANIA_FPS=N`: cap.
- `WURMIEMANIA_AUDIO=0` silences audio for tests.
- Tests: `cd game && cargo test`.

Headless run on a private display (never use the user's `:99`):

```bash
Xvfb :98 -screen 0 1280x960x24 -ac +extension GLX +render -noreset &
DISPLAY=:98 WURMIEMANIA_AUDIO=0 ./target/debug/wurmiemania --config /tmp/wm-test.cfg &
DISPLAY=:98 xdotool mousemove 600 335 click 1   # logical (300,167) = Deathmatch
DISPLAY=:98 import -window root /tmp/shot.png
```

Synthetic key presses do not reach macroquad under Xvfb; mouse works.

## Running 14 players

The port reads the legacy 164-byte 12-player cfg and writes a 188-byte
14-player cfg. To start with all 14 active, write a 188-byte file: 14 records
of `[kind, job, 0,0,0,0,0,0, left, right, fire, team]` (kind 2 human, 3 IQ0,
4 IQ10) followed by the 20-byte global block (`g[17]` = volume). Setup always
shows all 14 rows; the shipped cfg activates players 1 and 2 only.
