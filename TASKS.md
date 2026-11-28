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

- [x] **Per-keyboard USB input.** Each physical keyboard is a separate input
  device. Setup has a `Keyboards: SINGLE/MULTI` toggle and a colour-coded
  hover list; rebinding a key records the keyboard and marks the player's key
  column with its colour. Two players can use the same keys on different
  keyboards.
  - **Backends:** Linux raw `evdev` (`/dev/input/event*`) first; automatic
    **XInput2** raw-event fallback when evdev is unreadable. XInput2 needs no
    extra permission on X11 but cannot separate keyboards under Wayland
    (XWayland exposes one synthetic `xwayland-keyboard`). XTEST is filtered
    out. `WURMIEMANIA_EVDEV=0`, `WURMIEMANIA_XI2=0` and
    `WURMIEMANIA_MULTIKEYBOARD=0` control them.
  - **Identity:** an FNV-1a fingerprint of the kernel name/physical path/unique
    id (evdev) or the XInput2 device name, stored in the player record's
    reserved cfg bytes. The 164/188-byte file size is unchanged.
  - **keyd:** keyd grabs physical keyboards and emits one virtual device, so
    separation is impossible behind it. Exclude the game's keyboard(s) in
    `/etc/keyd/*.conf` or stop keyd. The Setup list warns when it sees keyd.
  - **Status:** implemented and unit-tested; the evdev path was live-tested
    by the user (with keyd interference), and the XInput2 fallback was
    live-tested on Xvfb. A two-physical-keyboard test without keyd is still
    needed.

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
