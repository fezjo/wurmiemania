# WurmieMania — Rust port (game crate)

The full project overview, controls and feature list are in
[`../README.md`](../README.md).

Quick start:

```bash
cargo run --bin prepare_assets
cargo run --release --bin wurmiemania
cargo run --release --no-default-features --bin wurmiemania   # silent build
```

`prepare_assets` converts the 541 BMPs from `../assets/original` into
`assets/*.png` and writes `assets/manifest.ron`. The original 24-bit sprites
use a top-left colour key; 32-bit item BMPs carry real alpha.

Module map:

| Module | Responsibility |
|---|---|
| `src/sim/` | raster physics, jobs, bonuses, projectiles, AI, settings, match state |
| `src/ui.rs` | original label-based menus, setup, modal pickers |
| `src/app.rs`, `src/main.rs` | frame loop, screen state, HUD, audio/music wiring |
| `src/marquee.rs`, `src/keymap.rs`, `src/keyboard.rs` | welcome marquee; key/gamepad input |
| `src/render.rs`, `src/firefx.rs` | playfield texture, trails, infernal fire |
| `src/assets.rs`, `src/font.rs`, `src/dat.rs` | asset/label/DAT loading |
| `src/audio.rs`, `src/music.rs` | MP3 sound effects; libopenmpt music |
| `src/bin/prepare_assets.rs` | BMP conversion + manifest |

Behaviour references are in `../docs/original/`.

## Debug sandbox (testing sounds, jobs, bonuses)

```bash
cargo run -- --sandbox      # or press F9 on the main menu
```

Four worms on a walled field (walls kill, so the Warper can be tested by holding fire at an edge); only the controlled one moves (steer with
player 1's keys). All eleven bonuses sit on the field and respawn a second
after pickup. Hotkeys: `Tab` next worm, `Q`/`E` previous/next job of the
controlled worm, `M` infinite mana on/off, `F` let the other worms move,
`R` wipe the field and respawn, `Esc` pauses (click ABORT MATCH to leave). Dead worms respawn and
the round never ends (no win condition).
