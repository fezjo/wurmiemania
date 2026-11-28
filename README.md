# WurmieMania — Rust port

A Rust reimplementation of **WurmieMania v1.6** (Michael Farkas, 2005), the
freeware 2D worm deathmatch game built with Delphi and GLScene.

The port uses the original freeware assets (menu labels, sprites, sounds and
tracker music) and reproduces the original 640×480 frame, menu/setup layout,
608×408 raster playfield at (16,56), jobs, bonuses, AI and round flow.

## Build and run

```bash
cd game

# First time only: convert the extracted BMPs and build the asset manifest.
cargo run --bin prepare_assets

# Default build: window, gameplay, menus, silent audio.
cargo run --release --bin wurmiemania

# MP3 sound effects
cargo run --release --features audio --bin wurmiemania

# MP3 effects + tracker music through libopenmpt
cargo run --release --features music --bin wurmiemania
```

On Linux, the audio features need ALSA development libraries and a working
output device. `libopenmpt` is used for `.xm`/`.mod` music. If audio
initialization fails the game runs silently; it never panics.

The default window is 1280×960 and letterboxes the fixed 640×480 frame. All
gameplay coordinates match the original.

Settings are read from `$XDG_CONFIG_HOME/wurmiemania/wurmiemania.cfg` by
default and are only written after an explicit Setup change. Use
`--config PATH` to keep a separate config (the original distribution files are
never overwritten).

## Controls

Menus and setup are mouse-driven, like the original. Default player keys come
from the shipped `wurmiemania.cfg`:

| Player | Left | Right | Fire |
|---|---|---|---|
| 1 | Left arrow | Right arrow | Down arrow |
| 2 | Q | Z | A |
| 3+ | configured in Setup | | |

Setup supports rebinding by clicking the Left/Right/Fire cell for a player.
Click the header “Active”/“Job” cells to apply a value to every player.

### Multiple keyboards (Linux)

The port can treat each physical keyboard as a separate device. Click the
port-only `Keyboards:` row in Setup to switch between `SINGLE` (the original
merged input) and `MULTI`. In `MULTI`, rebinding a key records the keyboard it
came from; the player's key column gets a colour-coded square that matches the
keyboard in the hover list. Two players can then use the same keys (for
example both arrow keys) on different keyboards.

The primary backend is Linux `evdev`, which needs read access to
`/dev/input/event*`. If Setup says `No access`, add your user to the `input`
group and log in again:

```bash
sudo usermod -aG input "$USER"
```

Alternatively install a udev rule that grants your seat user access.

When evdev is not readable, the port automatically falls back to **XInput2**
raw key events. That needs no extra permission on a real X11 session, but it
does **not** separate keyboards on Wayland: XWayland exposes one synthetic
`xwayland-keyboard` for every device the compositor owns. Use evdev (or a pure
X11 session) there. Without either backend the game keeps the original merged
input and never fails to start. Set `WURMIEMANIA_EVDEV=0` to force the XInput2
fallback, `WURMIEMANIA_XI2=0` to skip it, and
`WURMIEMANIA_MULTIKEYBOARD=0` to disable the feature entirely.

**keyd:** keyd grabs every physical keyboard and re-emits all of them through a
single `keyd virtual keyboard` device. Neither evdev nor XInput2 can separate
them after that. To use two keyboards with the game, exclude the keyboard(s)
you want the game to read directly from keyd:

```ini
# /etc/keyd/default.conf
[ids]
*
-0123:4567          # ID of the keyboard the game should read directly
```

Find the ID with `sudo keyd monitor` (the `device added` lines), then run
`sudo keyd reload`. The excluded keyboard loses keyd remapping but stays fully
usable. Alternatively stop keyd while playing; the game will then see the raw
devices. The Setup keyboard hover list warns when it detects keyd.

## What is implemented

- Original 640×480 frame, playfield `(16,56)` size `608×408`, scanline grid.
- Exact raster worm movement: 400°/s turn rate, 2×2 trail brush, 5-probe
  collision, traveller ghosting, warper wrap, reverser anchor swap.
- Mana model from the original: initial **81**, floor 1, subtract-before-check.
- All 20 jobs: traveller, speeder, stopper, warper, reverser, killer, laser,
  multiplier, virus infester, repeller, rocket, atomic bomber, reproducer,
  erector, teleporter, shooter, infernal, thicker, pauser, virus controller.
- All 11 bonuses with beam/icon spawn lifecycle, pickup boxes, mana/speed
  effects, fireballs, bombs, diggers, xonix, anti-rocket and anti-virus.
- Projectile/entity simulation: killer fireballs, lasers, rockets (homing +
  explosion), atomic bombs, shooter volleys, 64-slot viruses, bombs, diggers,
  xonix walls and death sprites.
- Deathmatch and team deathmatch, round wins, remaining-games counter,
  countdown 3/2/1/GO, round-over and match-over screens.
- Main menu, About, full Setup screen with modal pickers and cfg persistence.
- Original bitmap label font and all menu textures.
- MP3 sound effects and tracker music (optional features).
- CPU IQ0 (pure random) and IQ10 (221-plan simulation/selection) controllers.

Known simplifications: worm heads are drawn procedurally instead of the
original 3D GLScene model; multiplier/reproducer branch agents are
event-level only; some original visual quirks are approximated. A detailed,
plain-language list is in [`CAVEATS.md`](CAVEATS.md). See `TASKS.md` for
post-parity work, including stronger AI bots.

## Layout

- `game/` — Rust crate, prepared assets and manifest.
- `assets/original/` — extracted original `dat`, `gfx`, `items`, `music`, `snd`.
- `site/` — mirrored WurmieMania website.
- `docs/manual_html/` — extracted CHM manual.
- `docs/original/` — authoritative, citation-backed behaviour reference
  (supersedes `analysis/specs/`).
- `analysis/specs/` — older notes; superseded, may contain unverified claims.
- `analysis/decomp/` — Ghidra decompilation used for the port.

## License

The Rust port source is licensed under the **GNU Affero General Public License,
version 3 or later**. See [LICENSE](LICENSE).

The original game is freeware and its assets remain the work of their original
authors. They are not relicensed by this project. Do not sell the game or its
assets.
