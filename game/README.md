# WurmieMania — Rust port scaffold

A clean-room Rust scaffold for **WurmieMania**, the 2005 Delphi/GLScene
2D worm deathmatch game by Michal Farkas. This crate provides the window,
fixed-resolution renderer, asset pipeline, bitmap-font loader, audio boundary,
and demo playfield. Game rules are intentionally **not** implemented yet; see
`../analysis/specs/` for the logic specifications being written by the other
agents.

## Requirements

* Rust 1.85+ (edition 2021; built and checked with 1.95)
* Linux, macOS, or Windows with OpenGL. On Linux the usual X11/GL development
  packages are needed by `macroquad`/`miniquad`.
* Optional audio build: ALSA headers on Linux (`libasound2-dev`).

## Quick start

From this `game/` directory:

```bash
# 1. Convert the extracted BMPs and build the asset manifest (once)
cargo run --bin prepare_assets

# 2. Run the scaffold
cargo run --bin wurmiemania

# Release build
cargo run --release --bin wurmiemania

# Optional: MP3 sound-effect playback
cargo run --features audio --bin wurmiemania
```

`prepare_assets` defaults to `../assets/original` and writes to `assets/`.
Both can be overridden:

```bash
cargo run --bin prepare_assets -- \
  --source ../assets/original \
  --out assets
```

If the manifest is missing, the game exits with a message telling you to run
the preparation tool.

## Controls

| Key | Action |
|---|---|
| `Esc` | quit |
| `F1` | toggle the asset browser |
| `←` / `PgUp` | previous asset-browser page |
| `→` / `PgDn` / `Tab` | next asset-browser page |
| `F2` | mute/unmute demo audio |

## Fixed frame and playfield

The original game is a fixed **640×480** frame. All rendering happens in a
640×480 render target that is letterboxed into the OS window (initial window
size 1280×960). The playfield is a **608×408** rectangle at offset **(16, 40)**
with a 1-pixel border:

```
(0,0)                        (640,0)
  +--------------------------------+
  | title bar / HUD      40 px     |
  +--------------------------------+
  |  (16,40)                       |
  |   +------------------------+   |
  |   |   608 x 408 playfield  |   |
  |   |   CPU RGBA buffer      |   |
  |   +------------------------+   |
  |                                |
  +--------------------------------+
(0,480)                      (640,480)
```

The demo renderer draws five coloured worm trails into the CPU buffer, uploads
the whole 608×408 buffer as one texture per frame, and overlays one real
colour-keyed `gfx/digger1` sprite on a head. This exercises the full path that
future game logic will use.

## Asset pipeline

`src/bmp.rs` is a tolerant BMP reader for the original files. Key findings:

* `gfx/*.bmp` are all 24-bit BI_RGB. Their transparency is a **top-left colour
  key**, usually black but sometimes red or cyan so internal black outlines
  survive. Fully solid images are left opaque.
* `items/*.bmp` are 24-bit or 32-bit. The 32-bit item files really do store
  non-premultiplied alpha in the fourth byte; standard BMP decoders ignore it.
  The solid `cRRGGBB_sa` colour swatches stay opaque.
* All 32-bit item BMPs have stale `bfSize` header fields, so the reader ignores
  that field and validates dimensions/pixel offset instead.

`prepare_assets` preserves the original 24-bit RGB exactly and writes separate
RGBA PNGs only for sources with real alpha. `manifest.ron` records the colour
key, source bit depth, glyph bounding boxes, statistics, and notes. The runtime
applies colour keys when creating GPU textures, so the PNGs remain lossless RGB
copies of the original art.

The full investigation — atlas convention, glyph names, uncertainty — is in
[`ASSETS.md`](ASSETS.md).

### Font loader

There is no packed font atlas in the original distribution. `items/*_sa.bmp`
are individual pre-rendered text images. Single-character files are uppercase
glyphs (`a_sa` contains `A`); multi-character files are labels such as
`press_a_key_sa`. `src/font.rs` composes text from the 46 glyphs and exposes the
164 pre-rendered labels by stem (`press_a_key` for `press_a_key_sa`). Missing characters fall back to macroquad's built-in font.

## Modules

| File | Responsibility |
|---|---|
| `src/config.rs` | frame/playfield constants, asset path discovery |
| `src/assets.rs` | manifest types, PNG/colour-key texture loading, cache |
| `src/bmp.rs` | tolerant 24/32-bpp BMP decoder (used by the tool) |
| `src/dat.rs` | CRLF DAT parsers → typed structs |
| `src/font.rs` | glyph atlas-as-individual-textures loader + label index |
| `src/audio.rs` | optional rodio MP3 backend; failures are non-fatal |
| `src/playfield.rs` | 608×408 CPU RGBA buffer + demo trail renderer |
| `src/input.rs` | keyboard edge detection |
| `src/app.rs` | title bar, playfield presentation, asset browser |
| `src/main.rs` | window/letterbox loop |
| `src/bin/prepare_assets.rs` | BMP→PNG conversion + manifest/DAT validation |

No game rules live in these modules.

## Audio notes

Audio is behind the optional `audio` feature so the project checks and builds
without a sound device or ALSA development package. When enabled:

* MP3 sound effects are decoded with rodio/symphonia and played through the
  default output device.
* If no device is available, initialization records a status and the game keeps
  running silently.
* The original music is tracker format (`.mod`/`.xm`), which rodio does not
  decode. Music playback is not implemented in this scaffold.
* Set `WURMIEMANIA_AUDIO=0` to force silence at runtime.

## Asset licensing

WurmieMania is **freeware**, and the original distribution states:

> This game is freeware. You can copy it and use it freely. You are not allowed
> to charge for the software.

The assets under `assets/original/` come from that distribution and remain the
work of their original authors. This repository does not relicense them. The
original About screen credits GLScene, BASS, Unrar, and music from
chiptunes.org. Keep the original notice with any redistribution, and do not
sell the game or its assets.

This Rust scaffold is an independent porting effort; it does not contain or
claim ownership of the original source code.
