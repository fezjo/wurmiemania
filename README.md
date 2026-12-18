# WurmieMania

A modern remake of **WurmieMania v1.6** (Michael Farkas, 2005), the freeware 2D
worm deathmatch game. Steer your worm, leave a trail, make everyone else crash.
Pick a job for special abilities, grab bonuses, be the last one alive. It uses
the original sprites, sounds and music.

![A six-player match](screenshot.png)

## Download and play

Get the zip for your system from the
[Releases](../../releases) page, unpack it and run `wurmiemania`, or
[play in the browser](https://fezjo.github.io/wurmiemania/).

- **Windows:** if SmartScreen warns, choose *More info → Run anyway*.
- **macOS:** the app is unsigned. Run `xattr -dr com.apple.quarantine <folder>` once, then start it.
- **Linux:** needs ALSA (`libasound2`), which almost every desktop has.

## Controls

Every player needs just three keys: **left**, **right** and **fire**. Your worm
turns while you hold left or right, and fire uses your job's special ability.
Pick three keys that sit next to each other on the keyboard, for example
**J K L** (left, fire, right) or **A S X**.

Menus and Setup use the mouse. In **Setup** (**F2** from anywhere) click a
player's *Left* cell and press left, fire, right in one go to bind all three.
Single cells can be rebound by clicking them.

**Auto-join (F3):** everybody presses their three keys a few times, also when
several people share one keyboard. The game works out who is who. Check the
list, then Apply.

On Linux, gamepads and one-keyboard-per-player work too. If Setup says
`No access`, run `sudo usermod -aG input "$USER"` and log in again.

**Online play:** open **Online** to host a room or click an open room to join.
Each computer picks any number of local players, free colors, jobs, teams and
controls in the lobby; the host sets the match rules. Browser and desktop
players can play together.

## Build from source

Install [Rust](https://rustup.rs) (on Linux also `libasound2-dev` and
`pkg-config`), then:

```bash
cargo run --release
```

## License

Source code: **AGPL-3.0-or-later** ([LICENSE](LICENSE)). The original game is
freeware and its assets belong to their authors; they are not relicensed.
Please don't sell the game or its assets.
