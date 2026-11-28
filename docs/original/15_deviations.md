# Deliberate deviations from the original

The port must first reproduce the original. Anything in this file is a
**conscious** difference: it has a reason, and it must not be confused with a
bug or a guess.

## Approved / defensible deviations

| Area | Original | Port | Why |
|---|---|---|---|
| Infernal flame rendering | two `TGLFireFXManager` emitters (48 particles each) drawn as additive 7-vertex fans | the same particle algorithm (`firefx.rs`) drawn as additive triangle fans | None intended: update, spawn and render rules are ported from the decompilation (`06_jobs.md`). Only the hexagon's vertex order and the 2-D (orthographic) projection are assumed. |
| Worm head rendering | two `TGLLightSource` objects plus attached glow sprites created at runtime | no head graphic; only the raster trail | User request after both the coloured-circle and white-glow approximations were rejected. The 3D light/glow graph is GLScene-internal (`10_hud_and_rendering.md`). |
| Global frame dt | raw GLCadencer delta; only worm movement clamps `>0.1` to `0.01` | `App::tick` clamps the frame delta to 0.05 s | Prevents multi-second jumps after a window stall. Gameplay timers therefore never see the original's huge deltas. |
| Positional audio | BASS 3D pan/attenuation from the effect position | plain stereo playback (no panning) | Audio backend limitation; see `13_audio_and_speech.md`. |
| Music playback | live BASS module playback | offline libopenmpt render looped through rodio | Simpler dependency; track and loop length preserved. |
| RNG seed | process startup seed | clock-derived seed | Replays cannot be bit-identical; the LCG itself is exact (`01_boot_and_frame.md`). |
| 64-bit floats | x87 80-bit extended for some intermediates | Rust `f64` with `round_ties_even` where Dijkstra/Delphi rounds | Tiny long-run drift; documented in the old caveats. |
| In-match Escape | aborts immediately to the main menu (state 4) | first Escape pauses and asks for a second Escape; any other key or a click resumes; the pause never times out | User request: a single accidental key press must not throw away a long match. |
| AI state lifetime | AI timers/latches/plan are reset once per match (`FUN_008a2354`, 24 draws for 12 slots); the clock runs on | `Worm`s (and their `CpuAi`) are rebuilt every round, the scene clock restarts, IQ0 timers are seeded in `start_round` | Carrying absolute timers across rounds would need the original's never-resetting clock; the effect is a few frames of stale CPU state per round. |
| AI input timing | `FUN_008af568` runs after movement, so all inputs (human and CPU) act one frame late | inputs are collected at the start of the tick and used in the same tick | One frame (about 16 ms) of latency; moving the whole input pass is a frame-loop change. |
| x87 precision in the planner | extended-precision sums for plan time, position and score | `f64` | Only exact-tie comparisons (a step boundary equal to the simulated time) can differ. |
| Player count | 12 worm slots plus a 13th object | up to 14 players and 14 bonus slots | User request; the HUD has room for two more bottom mana bars. The loader still accepts the legacy 164-byte 12-player cfg and writes a 188-byte 14-player cfg. |
| Team count | team ids `1..4` | team ids `1..14`; the team popup is top-aligned so all rows fit | User request. The cfg byte is unchanged. Team mode's HUD compresses above five teams (drops the `team` word) so every active team stays on screen. |
| Team headers | `team` header is not clickable; each row opens the picker | `Team` header opens the same picker and writes the chosen team to every active player | User request; same pattern as the `Active` and `Job` headers. Individual rows still open the single-player picker. |
| Team scoreboard | team score only | also shows one colour swatch per player on the team | User request: people forget which colour they are teamed with. |
| Xonix map value | `12` (the 13th palette entry) | `15`, because 12/13 are now player indices | Consequence of the 14-player extension. `0xFF` remains empty. |
| Master volume | no volume setting in the original cfg | Setup `Volume:` 0..100 at `(295,430)`, stored in the cfg's first padding byte (`g[17]`) | User request; the game was too loud. The byte is otherwise unused. The title-case label is a port-only asset rendered in the label font (Cooper Black 22 px at the reference cap height; the exact Cooper Antique face is commercial) and embedded in the binary. |
| Settings layout | 12 player rows at 16-px pitch | 14 player rows at 14-px pitch with a 0.9 label scale | Needed to fit 14 rows above the unchanged bottom section. |
| Text rendering (optional) | pre-rendered `*_sa` bitmap labels; single-letter glyph sprites for dynamic text | when `assets/fonts/COOPBL.ttf` exists, all text is re-rendered at runtime from its string with `game/src/cooper.rs` (Cooper Black 18 px, unhinted sub-pixel, fitted shadow); label text/colour come from `game/src/label_text.rs`. Toggle: `DYNAMIC_FONT_DEFAULT` in `font.rs` or `WURMIEMANIA_DYNAMIC_FONT=0|1` | Gives consistent text for new strings (`13`/`14`, key names, volume values, `Volume:`). Mean coverage error vs the shipped labels is ~0.11; labels that fit 17 px, the `(c)` line and per-label baseline quirks differ by a pixel or two. With the toggle off the original sprites are used. |
| Player numbers 13/14 | no such labels (12-player original) | composed, horizontally condensed, and height-normalized to the 15-px pre-rendered two-digit labels | Keeps the 14-player extension visually consistent with `1`..`12`. |
| Ability menu order | original order (Traveller first) | Killer, Shooter, Laser Shooter, Infernal, Rocket Launcher, Atomic Bomber, Repeller, Reverser, Warper, Traveller, Teleporter, Speeder, Stopper, Pauser, Virus Infester, Virus Controller, Multiplier, Reproducer, Thicker, Erector, Random | User-requested grouping by role; job ids/cfg encoding are unchanged. |
| OEM key codes | `keys.dat` uses ASCII codes for punctuation, so `.`/`Del`, `` ` ``/Numpad0, `'`/Right and `,`/PrintScreen collide | Windows `VK_OEM_*` codes (`190`, `192`, `222`, `188`, ...) and port fallback names | Makes each physical key bindable and displayable; the original's first-match lookup mislabels period as DEL. |
| Ability preview | the job popup only lists names | a port-only 182×188 preview pane left of the popup with the web-site screenshot, or `NO PREVIEW` where the site has no art | User feature request; the screenshots are embedded in the binary. It does not affect the picker geometry or hit testing. |
| Per-keyboard input | one merged DirectInput keyboard; key events have no device id | Setup `Keyboards: SINGLE/MULTI`, Linux `evdev` device state with XInput2 fallback, per-player device fingerprints, colour-coded list/squares | User request: two players must be able to use the same keys on different keyboards. The default is SINGLE, so parity behaviour is unchanged. evdev needs `/dev/input` read access; XInput2 needs none on X11 but cannot separate devices under Wayland (XWayland exposes one synthetic keyboard). keyd merges physical keyboards behind one virtual device, so the UI warns and the user must exclude devices in `/etc/keyd`. Fingerprints live in the player record's reserved bytes, so the cfg size is unchanged. |
| Job and movement order | `FUN_00897ea8` runs each worm's job case and then its movement, worm after worm | all job cases run first, then all worms move | Cross-worm job effects (repeller, infernal, rocket launch) see other worms one step earlier or later than the original for worms with lower indices. At most one frame of displacement; interleaving would need `jobs::update` split per worm. |

## Decisions still to make

| Area | Port | Question |
|---|---|---|
| Countdown worm movement | worms frozen until gameplay | the original moves worms during 3/2/1/go (`01_boot_and_frame.md`); implement or document as a change? |
| Network menu entries | absent | unreachable in v1.6; keep absent. |
| Multiplayer gamepad input | evdev gamepads, remappable axes/buttons | original DXInput force feedback and joystick effects are not ported. |
| Teleporter reticle | 24-frame `tele00..23`, 24×48, `50/speed` lifetime | same; lifetime progress is advanced with the current speed instead of fixed at cast time | the reticle is no longer hidden when the worm dies. |
| Rocket sprite rotation | GLScene rotation from `atan(slope)` (sign convention depends on the camera, unverified) | sprite aligned to the aim−body vector with `atan2` | the original formula was not verified against a capture. |
| Infernal flame particles | `Random` draws (5 per particle) from the game RNG | private xorshift in `firefx.rs` | unobservable except for the game RNG stream. |
| Sprite positions | float32 sprite coordinates | `f64` | sub-pixel; only changes a carve edge at exact `.5` boundaries. |
| Atomic cloud x | centred on the blast | drawn 8 px right | user-requested; damage and crater unchanged. |
| Atomic of worm 1 after the slot-1 rocket bug | target sprite stays | the frame becomes a missing cloud material, so nothing is drawn | the damage/no-crater behaviour is reproduced. |
| Worm spawn paint | `Worm::spawn` stamps the 2x2 brush at the spawn point | nothing is painted until the first update sweep | the sweep stamps the same cell on the first frame; only a worm that dies or is frozen before moving differs. |
| Start position mode 4 | at most 200 random tries per worm, then the last try is kept | retries until no lower-numbered player is within 100 px | the original would hang on an impossible layout. |
