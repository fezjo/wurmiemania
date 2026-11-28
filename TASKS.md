# WurmieMania Rust port — backlog

## Completed
- [x] Main menu / About / Setup with original label textures.
- [x] Setup modal pickers, cfg load/save, key rebinding UI.
- [x] 608×408 raster playfield and exact worm movement/trail brushes.
- [x] All 20 jobs and the 81-mana model.
- [x] All 11 bonuses, beams/icons and pickup effects.
- [x] Projectile/entity simulation and sprite rendering.
- [x] IQ0 / IQ10 controllers.
- [x] Deathmatch + team deathmatch, countdown, round/match flow.
- [x] HUD labels, timer, real time, scoreboard.
- [x] MP3 effects and libopenmpt tracker music (`--features music`).
- [x] Site mirror, manual extraction, reverse-engineering specs.
- [x] 116 unit tests passing; default and `music` feature builds check.

## Final verification pass
- [ ] Play a full multi-round match with two humans on a real display.
- [ ] Validate every setup modal once against the original.
- [ ] Validate bonus beam/icon against the original footage.
- [ ] Verify team mode and match-over screens.
- [x] Add a small deterministic replay/regression test (`Game::with_seed` plus
  `seeded_replay_is_deterministic` in `sim/mod.rs`).

## Deferred user feature requests

- [ ] **Per-keyboard USB input.** Treat each physical keyboard as a separate
  input device, with a Setup toggle, a colour-coded keyboard list, and key
  rebinding that records the keyboard and shows its colour. Two players could
  then both use arrow keys on different keyboards.
  - **Status:** deferred by the user on 2026-11-27.
  - **Constraint:** macroquad/miniquad `KeyDown` events carry no device id.
  - **Options:** Linux raw `evdev` (reliable; needs read access to
    `/dev/input`, e.g. `input` group or a udev rule) or XInput2 (no extra
    permissions; device separation under Wayland/XWayland is uncertain).

## Post-completion AI tasks (start only after final verification)

The current IQ10 controller follows the original plan-search AI, but in
practice it often traps or kills itself. These bots are a deliberate
improvement over the original, added only after parity work is done.

- [ ] **IQ Survival** — a bot that reliably survives when nobody is actively
  attacking it.
  - Goal: never self-collides or hits a wall, even on a map that already
    contains trails/lines/static obstacles. “No active attack” means nobody is
    shooting at it and nobody is deliberately trying to cut it off or enclose
    it. Existing lines are still real obstacles the bot must route around.
  - Required: look-ahead collision simulation, safe fallback/turn-around when
    all plans are bad, and an explicit "survive N seconds on a cluttered map"
    test harness.
- [ ] **IQ Aggressive** — survival plus opportunistic attacks.
  - Goal: survives, pursues nearby enemies, and uses its job at sensible
    ranges without suiciding.
  - Required: target selection, safe firing cones, retreat when boxed in.
- [ ] **IQ Beginner-Beater** — a bot that can beat casual/new players.
  - Goal: win against beginner-level humans with a mix of enclosure, trail
    denial, and job use.
  - Required: space control, cutoff/encirclement behavior, and bonus priority.
- [ ] Add a reproducible bot benchmark: headless matches between bot levels and
  a "survival alone on empty map" test that must never self-die.
