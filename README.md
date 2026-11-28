# WurmieMania

A Rust remake of **WurmieMania v1.6** (Michael Farkas, 2005), a freeware 2D worm
deathmatch game. Steer your worm, leave a trail, and make everyone else crash.
Pick a job for special abilities, grab bonuses, be the last one alive.

It uses the original sprites, sounds and music and plays like the original.

## Run it

You need [Rust](https://rustup.rs).

```bash
cd game
cargo run --bin prepare_assets                              # first time only
cargo run --release --bin wurmiemania                       # play
```

Both build profiles are usable for play. The dev profile is compiled with
`opt-level = 2` so `cargo run` stays smooth; `--release` is still faster.

`--config PATH` keeps settings out of the XDG config dir; `--sandbox` (or F9 on
the main menu) opens a debug test level. `WURMIEMANIA_FPS=N` disables vsync and caps the frame rate at `N` (for example
`WURMIEMANIA_FPS=240`). `WURMIEMANIA_FPS=0` runs uncapped.

Sound and music are on by default. On Linux they need the ALSA development
libraries and `libopenmpt`; without those, build with `--no-default-features`.

## Controls

Menus and Setup use the mouse. Players can use a keyboard or, on Linux, a
gamepad through evdev. Default keys:

| Player | Left       | Right       | Fire       |
|--------|------------|-------------|------------|
| 1      | Left arrow | Right arrow | Down arrow |
| 2      | Q          | Z           | A          |

Gamepads default to left-stick left/right and the south (A/Cross) button. All
three controls are remappable in Setup: click a control cell and press the
keyboard key or gamepad stick/button you want. Pressing a gamepad control also
assigns that player to that gamepad.

More players and rebinding are in Setup.

Two players can share the same keys if each has their own keyboard (Linux), and
each player can use a separate gamepad. In Setup, switch `Devices:` to `MULTI`
for per-keyboard routing. If it says `No access`, run
`sudo usermod -aG input "$USER"` and log in again; gamepads also need evdev
access.

## Text rendering

All text is drawn with a runtime Cooper Black rasteriser
(`game/src/cooper.rs`, font at `game/assets/fonts/COOPBL.ttf`) that
reproduces the original pre-rendered labels. Set `WURMIEMANIA_DYNAMIC_FONT=0`
(or `DYNAMIC_FONT_DEFAULT = false` in `game/src/font.rs`) to use the original
bitmap sprites instead. `WURMIEMANIA_SCREENSHOT=out.png` saves the setup
screen to a PNG and exits (debugging aid).

## Known gaps

Worm heads are not drawn (only the trail), and a few visual quirks are
approximate. See [`CAVEATS.md`](CAVEATS.md).

## License

Source code: **AGPL-3.0-or-later** ([LICENSE](LICENSE)). The original game
is freeware and its assets belong to their authors; they are not relicensed.
Please don't sell the game or its assets.
