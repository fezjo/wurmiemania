# Handoff — WurmieMania Rust port

## What this is

A Rust reimplementation of WurmieMania v1.6 (2005, Delphi + GLScene), using
the original freeware assets. The game is playable end-to-end: menus, setup,
deathmatch/team, all jobs/bonuses/entities, AI, HUD, audio and tracker music.

Project root: `/home/fezjo/Games/wurmiemania-rust`
Crate: `game/`
Tracker (source of truth): **`TRACKING.md`**
Caveat details: `CAVEATS.md`
Specs: `analysis/specs/`
Decompiled code: `analysis/decomp/decomp2/`
Reference screenshots: `analysis/reference/`

## Build / test

```bash
cd game
cargo test --lib
cargo build --bin wurmiemania
cargo run --bin wurmiemania -- --config /tmp/wurmiemania-test.cfg
```

Audio/music are default features. `--no-default-features` gives a silent build.
`--config PATH` and `WURMIEMANIA_CFG` select the settings file.

## Critical work rules

- **Do not kill user processes.** Only kill PIDs you spawned. Never use broad
  `pkill`/name-based kills for `wurmiemania`, `WurmieMania.exe`, or `Xvfb`.
- **Do not overwrite configs.** Use `--config /tmp/wurmiemania-test.cfg` or
  `WURMIEMANIA_CFG=/tmp/...`. Never modify `assets/original/wurmiemania.cfg`.
- Keep `TRACKING.md` updated. Mark items `[x]`, `[~]`, `[!]` as appropriate.
- Compare against the original under Wine/Xvfb and the reference screenshots.

## Current highest-priority tasks

Work in this order, but keep each change compiling and tested.

1. **Extract exact sprite sizes/positions from decompiled code.**
   - Stop guessing native PNG sizes.
   - Search `FUN_00888cbc` (width) / `FUN_00888ce4` (height) in
     `analysis/decomp/decomp2/008b42cc_FUN_008b42cc.c`,
     `00897ea8_FUN_00897ea8.c`, `008bbfe8_FUN_008bbfe8.c`.
   - Also extract sprite world offsets and rotation formulas.
   - Write `analysis/specs/sprite_sizes.md`.
   - Apply to `src/app.rs` entity rendering and `src/render.rs`.
   - Specifically verify: rocket flight/explosion, atomic target/cloud size vs
     radius-50 carve, killer/bonus fireball, lasers, shooter bullets, bombs,
     diggers, viruses, death rip.
   - User says "ghosts" may also be too big; identify the white glowing
     head/afterimage in the original and derive its exact size.

2. **Fix laser rotation.**
   - Current renderer rotates beams 0/1 horizontally and 2/3 by 90°.
   - Verify `laserh`/`laserv` texture orientation and the original beam
     directions/rotation formula; fix drawing for all four beams.

3. **Setup UI.**
   - Hovered setup cells/items and modal choices should enlarge slightly.
   - Selection/modal panels need the original **cyan frame** (check decompiled
     menu code, not gray).
   - Spawn-position selector must show the 64×64 diagram preview:
     `into_the_middle_pic`, `away_from_the_middle_pic`, `circle_pic`,
     `proportional_random_pic`, `random_pic`, `race_pic`.
   - Validate all setup modal geometry (player type, job, key rebind, start
     position, games, speeds, team) against
     `analysis/reference/original_*_modal.png`.

4. **Bonuses not spawning.**
   - Code path exists; a bonus icon was seen in a 12-player long test.
   - Reproduce from a clean config with `--config`; check `settings.bonuses`,
     the 1500/speed cooldown, `BonusSystem::update`, and that the round lasts
     long enough. Add a deterministic test/forced-spawn debug hook if needed.
   - Verify beam/icon/lifecycle rendering.

5. **Reproducer/multiplier branch agents.**
   - Currently jobs emit `JobEvent::Branches` and nothing moves.
   - Implement up to five branch agents per worm: positions, angles, movement,
     2×2 trail painting, collision/death, branch selection/promotion, and
     re-use gates.
   - Use `worm_update.md` §7.2/§7.6/§8 and `jobs.rs` branch events.

6. **Infernal/flamethrower visual.**
   - Effects work, visuals absent.
   - Verify original behavior first (user suspects the original asset is broken).
   - If the original does show flames, add matching procedural/GL-style flames;
     otherwise document as an original bug.

7. **HUD polish.**
   - Real-time `HH:MM` clipping/overlap.
   - Score/rank offsets and 12-player crowding.
   - Setup/menu label scale vs original GLScene camera.

## Useful existing code

- `src/app.rs` — screen state machine, HUD, entity/bonus drawing, input, audio.
- `src/ui.rs` — main menu/setup/modal layout and hit testing.
- `src/sim/mod.rs` — match/round state, physics/effects call order, start positions.
- `src/sim/bonus.rs`, `entities.rs`, `jobs.rs`, `ai.rs`, `worm.rs`.
- `src/render.rs` — playfield texture and moving background grid.
- `src/config.rs` — 640×480 frame, playfield screen mapping.

## Verification

- `cargo test --lib` currently passes (90 tests).
- Run under Xvfb for screenshots; use PID tracking, never broad kills.
- Reference images:
  - `original_12p_game.png`, `original_12p_effects.png`
  - `original_roundover.png`
  - `original_player_type_modal.png`, `original_job_modal.png`
  - `port_current_game.png`, `port_current_job_modal.png`
