# WurmieMania — Rust port (game crate)

The full project overview, controls and feature list are in
[`../README.md`](../README.md).

Quick start:

```bash
cargo run --bin prepare_assets
cargo run --release --bin wurmiemania
cargo run --release --features music --bin wurmiemania   # MP3 + tracker music
```

`prepare_assets` converts the 541 BMPs from `../assets/original` into
`assets/*.png` and writes `assets/manifest.ron`. The original 24-bit sprites
use a top-left colour key; 32-bit item BMPs carry real alpha.

Module map:

| Module | Responsibility |
|---|---|
| `src/sim/` | raster physics, jobs, bonuses, projectiles, AI, settings, match state |
| `src/ui.rs` | original label-based menus, setup, modal pickers |
| `src/app.rs` | screen state machine, HUD, audio/music wiring |
| `src/render.rs` | playfield texture, trails, heads |
| `src/assets.rs`, `src/font.rs`, `src/dat.rs` | asset/label/DAT loading |
| `src/audio.rs`, `src/music.rs` | MP3 sound effects; libopenmpt music |
| `src/bin/prepare_assets.rs` | BMP conversion + manifest |

The reverse-engineering notes are under `../analysis/specs/`.
