# Round and match flow

Source: `analysis/decomp/decomp2/008a60e0_FUN_008a60e0.c` (the whole state
machine, 3608 lines), `0089e368_FUN_0089e368.c` (round reset),
`008a2354_FUN_008a2354.c` (per-round worm init),
`0089d998_FUN_0089d998.c` (spawn), `008ba298/008ba1d0/008bd684/008bd6c4`
(survivor helpers), `0089f56c_FUN_0089f56c.c` (speed table).
Constants decoded with `analysis/tools/pe.py f32|ext80`; where Ghidra mistyped
a constant the x87 instruction is quoted (`fcomps`/`fadds`/`fldt`) because the
decompiled casts are wrong.

## Overview

`FUN_00896c10` (the GLScene frame hook) calls `FUN_008a60e0` once per rendered
frame (`00896c10:30`). `FUN_008a60e0` is a flat `switch(DAT_00905354)`
(`008a60e0:460-462`) that implements menu, setup, match start, countdown,
playing, round result and match result. All timers are wall-clock doubles
(`0x8c8a4c`/`0x8c8a50`) or countdowns in frames; there is no fixed physics
tick. `FUN_00896c10` then calls the input builder `FUN_008af568` (human keys
and the whole AI), so a frame is: state machine (jobs and movement, entities,
bonuses, survivor check), then input for the *next* frame's movement. The port
samples input at the start of its tick, which is the same instant.

`DAT_00905354` is a `byte` state. The initial value is 100
(`00895d90:185`); the switch has no case for 0x64, so nothing happens until
some code changes the state (see Open questions).

## Data layout

| Address | Type | Meaning | Evidence |
|---|---|---|---|
| `DAT_00905354` | byte | state number | `008a60e0:460` |
| `DAT_0092cf94` | int | 0 = deathmatch, 1 = team deathmatch | `008a60e0:2086,2124` |
| `DAT_0092cf28` | int | rounds left ("Game Number"); init 3/10/21/50/100/1000 | `008bbfe8:674-692` |
| `DAT_0092cf64[12]` | int | per-player round wins | `008a60e0:2100` |
| `DAT_0092cf98[4]` | int | per-team round wins | `008a60e0:2138` |
| `DAT_0092d0c8[12]` | byte | "fire pressed" latch on the result screen | `008a60e0:1418` |
| `_DAT_00905358/_5c` | double (`0x8c8a4c/50`) | state-entry timestamp | `008a60e0:834-837` |
| `_DAT_00905360/_64` | double | round-start timestamp (game time origin) | `008a60e0:836`, `008bb810` |
| `_DAT_00905368` | double | current game speed (30..150) | `008a60e0:855-884` |
| `DAT_00905370[12]` | `TCerv*` | worm objects | `00895d90:186-217` |
| `worm+0x04` | byte | participates in this round / alive | `008a60e0:665-695`, `0089e114:64` |
| `worm+0x08/0x0c` | double | x | `0089d998:33` |
| `worm+0x10/0x14` | double | y | `0089d998:38` |
| `worm+0x18/0x1c` | double | heading, degrees | `0089d998:40` |
| `worm+0x48` | byte | number of already-spawned worms to distance-check | `008a60e0:824` |
| `worm+0x58` | byte | fire virtual-key | `008a60e0:1538` |
| `worm+0x68/0x6c` | double | mana, initial 81.0 | `0089d998:25-26` |
| `worm+0x70` | byte | job id (0 = none, 0xFF -> random at match start) | `008a60e0:713` |
| `worm+0xf24` | int | shuffled spawn order slot (0-based) | `008a60e0:730,789-805` |

## Exact algorithm

### 1. State table

| state | meaning | exit condition | next | key actions |
|---:|---|---|---:|---|
| 0 | start/next round | always after one pass | 2 | load cfg, randomise jobs, `get_ready` text, reset worms, clear map, assign order, shuffle, spawn, refresh HUD |
| 1 | playing | `<2` survivors (or `<2` teams) | 6 | speed ramp, worm/entity/bonus tick, music |
| 2 | pre-countdown pause | `now - t0 > 0.5` (`_DAT_008aa89c`, f32) | 200 | forces game speed 15.0 (`:994`); worms are still ticked (`0x897ea8`) |
| 3 | watchdog | immediately after timestamps | 200 | unused re-entry |
| 4 | leave match | immediately | 0x28 | `FUN_008ba708` deletes panels, `FUN_008bd1b8` deletes HUD, delete text lists |
| 5 | dead code | – | 0 | decrements `DAT_0092cf28`; no code writes state 5 |
| 6 | round finished | `DAT_0092cf28--`; if 0 -> 7 else -> 8 | 7/8 | announce winner, add buttons/waiting texts |
| 7 | match over | main_menu click -> 4; exit -> quit | 4 | `s_winner`, crowd after 4 s, congratulations |
| 8 | round result / fire gate | all human players pressed fire | 0 | waiting/ready labels, "Hit the fire button" |
| 0x28 | main menu | player picks Deathmatch/Team | 0 | menu items, music, marquee |
| 0x65 | leave About | always | 0x28 | re-show logo/loading sprite |
| 0x2a..0x35 | About/credits item states | user clicks | varies | text pages (see doc 03) |

`case 0` ends with (`008a60e0:833-850`):
```c
DAT_00905354 = 2;
_DAT_00905358 = DAT_008c8a4c; _DAT_0090535c = DAT_008c8a50;
_DAT_00905360 = DAT_008c8a4c; _DAT_00905364 = DAT_008c8a50;
...
FUN_008ba7b0(); FUN_008baabc(); FUN_008bbc60(); FUN_008bb810();
```
State 2 (`008a60e0:991-1028`):
```c
FUN_008bbc60(); FUN_008bb810();
_DAT_00905368 = 15.0;
if (0.5 < now - t0) { DAT_00905354 = 200; t0 = now; }
for each active worm: FUN_00897ea8(...);
```
`0.5` is the f32 at `0x8aa89c` (`fcomps 0x8aa89c` at `0x8a699e`).

State 1 (`008a60e0:852-989`):
```c
FUN_008bb810(); FUN_008bbc60();
if (DAT_0090855d == 0) {
  if (now - round_start <= 10.0) {          // f32 0x8aa8a0 = 10.0
     speed = from + (to - from) * elapsed / 10.0;
  } else speed = to;
} else speed = constant;
...
FUN_008b42cc(...); ... bonuses ... entities ...
if (FUN_008ba298() < 2) { DAT_00905354 = 6; FUN_0089e368(); }
```
The survivor test is `call 0x8ba298; cmp $2,%eax; jge ...` for deathmatch
(`0x8a6c4b`) and `call 0x8ba1d0; cmp $2,%eax` for team
(`008a60e0:976-989`, `0x8a6c6f`).

`FUN_0089f56c` maps the speed option index to 30,40,50,60,70,80,90,100,120,150
(`0089f56c:9-40`). State 1 calls it every frame for the ramp
(`008a60e0:858-868`).

### 2. Countdown (states 200..204) and speech timing

```c
// 008a60e0:3401, state 200
FUN_008bb810(); FUN_008bbc60();
FUN_008949d8(DAT_009054b0,0x11f,0xdf,1,0,0x40140000,0,&DAT_008aa9f4,20000);
FUN_008c03fc((uint *)"s_3.mp3");
_DAT_00905358 = DAT_008c8a4c; ...
DAT_00905354 = 0xc9;
```
* text position `(0x11f, 0xdf)` = **(287,223)**, scale `0x4014…` = **5.0**;
* `DAT_008aa9f4` points at the string `"3"` (`0x8aa9f4`), then `"2"`,
  `"1"`, `"go"` (`0x8aaa1c`, `0x8aaa38`, `0x8aaa54`);
* the previous countdown item is removed by `FUN_00894bf4(list,20000)` before
  adding the next one.

Per-state dwell (`008a60e0:3442,3484,3526,3568`):

| from -> to | test | value | source |
|---|---|---:|---|
| 200 -> 201 | none | 0 | `008a60e0:3409` |
| 201 -> 202 | `now - t0 >= _DAT_008aaa08` | **0.6** | ext80 `0x8aaa08` |
| 202 -> 203 | same | **0.6** | ext80 `0x8aaa08` |
| 203 -> 204 | same | **0.6** | ext80 `0x8aaa08` |
| 204 -> 1 | `now - t0 >= _DAT_008aa89c` | **0.5** | f32 `0x8aa89c` |

So the sequence is: spawn, **0.5 s** of `get_ready` (state 2, text at
`(0xd7,0xeb)` = (215,235), scale 2.5, id 20000), then `3` for 0.6 s, `2` for
0.6 s, `1` for 0.6 s, `go` for 0.5 s, then playing.

Speech calls (`FUN_008c03fc`) pass through `FUN_008c0468` (BASS):
`FUN_008c03fc` only plays when `DAT_0090856a` ("speech") is on
(`008c03fc:27-33`); `FUN_008c0468` allocates a free channel, creates a stream
and plays it (`008c0468:80-115`). **No previous channel is stopped**, so clips
may overlap; there is no wait on clip length.

Shipped clip lengths (`assets/original/snd/*.mp3`, measured with
`mutagen.mp3.MP3`):

| clip | length | dwell before next |
|---|---:|---:|
| `s_3.mp3` | 0.650 s | 0.6 s -> last 50 ms overlap with `s_2` |
| `s_2.mp3` | 0.571 s | 0.6 s -> 29 ms silence |
| `s_1.mp3` | 0.641 s | 0.6 s -> last 41 ms overlap with `s_fight` |
| `s_fight.mp3` | 0.503 s | 0.5 s -> last 3 ms cut |

The original therefore uses **fixed timers, not clip lengths**.

Placement: the digits `3`, `2`, `1` are added at (287,223) (`0x11f`), but
`go` is added at **(247,223)** (`0xf7`, `008a60e0:3530`).

State 200..204 also call `FUN_00897ea8` for every active worm each frame
(`008a60e0:3429,3471,3513,3555`). Worm *input* is only applied in state 1
(`008af568:73,151`), and the game speed stays at the 15.0 that state 2 wrote
(only state 1 and the state-0 reset `:568` write `_DAT_00905368`). So during
`get_ready` and the countdown the worms already move along their spawn heading
at 15 px/s (about 42 px before "go") and can die. Positions are hidden in
these states when the "positions" option is off (`008b240c:1360-1362`).

### 3. Round end and scoring (state 6)

```c
// 008a60e0:1052-1063
FUN_0089496c(...);                       // remove d0dc,d0e0,d0d4,d0d8 texts
DAT_0092cf28 = DAT_0092cf28 - 1;
if (DAT_0092cf28 == 0) { DAT_00905354 = 7; ... }   // match over
```
The counter is decremented **once per round**, because the non-final branch
leaves state 6 in the same call (`008a60e0:1409`).  A match therefore lasts
exactly `DAT_0092cf28` rounds (the setup value 3/10/21/50/100/1000).

Non-final branch (`008a60e0:1112-1467`):
* plays `antipa38.mod` (`:1113`);
* deathmatch, exactly one survivor: `FUN_008bd684()` returns the last active
  player index and `DAT_0092cf64[i]++` (`:1084-1094, 1117-1127`);
* team, exactly one team: `FUN_008bd6c4()` returns that team and
  `DAT_0092cf98[t]++` (`:1099-1109, 1143-1153`);
* adds `won_this_round`; the winner's colour texture is added at
  `(0xe1,0x75)` = (225,117) and the text at `(0x104,0x78)` = (260,120)
  (`:1129-1133`), or `draw_game` at `(0x109,0x78)` = (265,120)
  (`:1136`);
* adds `main_menu` `(0x15e,0x15e)` = (350,350) and `exit_program`
  `(350,0x172)` = (350,370) (`:1172-1174`);
* for each player of type 2 (human) adds `waiting` at
  `(0x1e, 95+90*i)` = (30,95+90i) for i=0..3, `(0x21b, 95+90*(i-4))` =
  (539,…) for 4..7 and `(148+90*(i-8), 0x1b8)` = (…,440) for 8..11
  (`:1175-1290`);
* adds `hit_the_fire_button` at `(0xcd,200)` = (205,200) (`:1408`);
* sets state 8, resets `DAT_0092d0c8[]`, timestamps (`:1409-1420`).

Final branch (`008a60e0:1062-1110`):
* state 7;
* stops the music if playing and schedules the crowd sound at
  `now + 4.0` (`008a60e0:0x8a6d70`, f32 `0x8aa8a4` = 4.0); if speech is
  **off** the delay becomes `now + 0.1` (ext80 `0x8aa8a8` = 0.1)
  (`0x8a6d83-0x8a6d9e`);
* plays `s_winner.mp3`;
* adds `congratulations` `(0xe6,100)` = (230,100) scale 1.3
  (`008a60e0:1079`), `main_menu` `(0x17c,0x172)` = (380,370) and
  `exit_program` `(380,0x186)` = (380,390);
* increments the score of the last survivor/team exactly as above
  (`008a60e0:1081-1110`).  There is **no comparison of scores** at match end:
  "congratulations" is unconditional, and the overall winner is only implied
  by the sorted scoreboard.

### 4. Round result / fire gate (state 8)

State 8 (`008a60e0:1502-1691`) checks each player of type 2:

```c
// 008a60e0:1537
bVar11 = FUN_0085dd8c(*(int *)(*(int *)(DAT_008c87b4 + 0x308) + 0x44),
                      (uint)*(byte *)((&DAT_00905370)[uVar3] + 0x58));
if (bVar11) { ... (&DAT_0092d0c8)[i] = 1; key.mp3; ... }
```
i.e. the DirectInput state of the player's fire VK (`worm+0x58`). On the first
press it plays `key.mp3` and replaces `waiting` with `ready`
(`008a60e0:1550-1636`).  CPU players (type != 2) are ignored.  When every
human player is ready (`local_10 == 0`, `008a60e0:1671`), all texts are deleted
and `DAT_00905354 = 0` — the next round starts.  The same state handles the
`main_menu` (20000 -> state 4) and `exit_program` (0x4e21 -> quit) buttons
(`008a60e0:1505-1516`).

### 5. Match over (state 7)

State 7 (`008a60e0:1469-1501`):
* updates clock, scoreboard, game number each frame;
* when `now >= _DAT_0092d38c` (set in state 6) plays `crowd.mp3` once and
  clears `DAT_0092d388` (`008a60e0:1481-1486`);
* main menu click -> state 4 (`:1491-1494`); exit -> quit (`:1495-1499`).

There is no animation of the crowd; only the sound.

### 6. Spawn — `FUN_0089d998`

Called once per active player from state 0 (`008a60e0:829`), after the order
shuffle.  Common preamble (`0089d998:25-26`):
```c
*(undefined4 *)(param_1 + 0x68) = 0;
*(undefined4 *)(param_1 + 0x6c) = 0x40544000;   // double mana = 81.0
```
`DAT_0090855e` selects the mode (setup "starting_position",
`008a2b20:966-985`).  Let `i = worm+0xf24`, `N = FUN_008b9bd4()` (configured
player count), `f = pi * i * 2 / N` (ext80 `0x89e098` = π, f32 `0x89e0a4`
= 2.0), and `b` = the atan2 bearing from the playfield centre (304,204) to the
spawn point (`FUN_0089d7c0`, called with the doubles 304.0 and 204.0 and the
worm's x,y; `0x89da5b-0x89da7b`).  Every mode writes the movement heading to
`+0x40` (and `+0x18`) and the function ends with `+0x18 += 180`
(`0089d998:265`): `+0x18` is the secondary angle (branch seed / tail
direction), the worm moves along `+0x40`. The table lists the `+0x40` heading.

| mode | name | x | y | heading (`+0x40`) |
|---:|---|---|---|---|
| 0 | into_the_middle | `304.0 + 273.6*cos(f)` | `204.0 + 183.6*sin(f)` | `b` (0..360 normalised) |
| 1 | away_from_the_middle | `304.0 + 60.8*cos(f)` | `204.0 + 40.8*sin(f)` | `b + 180` |
| 2 | circle | `304.0 + 243.2*cos(f)` | `204.0 + 163.2*sin(f)` | `b + 90` |
| 3 | proportional_random | see below | see below | `random(360)` |
| 4 | random | `random(508) + 50` | `random(308) + 50` | `random(360)` |
| 5 | race | `16.0` | `(i+1) * 408 / (N+1)` | `0` |

`b` is the bearing of the spawn point seen from the centre, so mode 0 faces
outward despite its name (see `05_playfield_and_worms.md`).

Mode 3 (`0089d998:94-181`):
* `N == 3`: x = `(i+1) * 608 / 4` (152, 304, 456), y = 204.0
  (high dword `0x40698000` = 204.0);
* `N == 2`: x = `(i+1) * 608 / 3` (202.67, 405.33), y = 204.0;
* otherwise: `A = round(sqrt(N))`, `B = round(N/A)`, and if `N != A*A` then
  `B = B + 1`; `x = (i % B + 1) * 608 / (B + 1)`,
  `y = (i / B + 1) * 408 / (A + 1)` (integer division).
  The intermediate f64 values are rounded to integer with `FUN_00802b60`
  (`0x89ddaf`, `0x89ddd5`).

Mode 4 rejects a candidate position if it is closer than **100.0**
(`0x89e110`) to any already-spawned active worm; the check loop bounds are
`worm+0x48`, which state 0 sets to the player's own index
(`008a60e0:824`), so player `i` checks players `0..i-1`.

The angle normalisation used in modes 0..2 is `> 360 -> -360` and
`< 0 -> +360` (`0089d998:41-46`).

### 7. Round reset and per-round worm init

`FUN_0089e368` (round reset / hide everything, called from state 0 at
`008a60e0:716` and from state 1 when the round ends, `:980/987`):
* clears `DAT_0092d394`, `_DAT_0092d398`;
* hides the teleport reticle, head lights and two glow sprites for all 12
  worms, resets their job-effect sprites (`0089e368:144-217`);
* hides all 12 result panels and all cherry icons (`:227-246`);
* resets head/`rip`/`tripple`/`laserh`/`laserv`/`virus1a` sprite materials,
  sizes (16x16, 10x10, 12x12, 12x12) and positions to 0 (`:247-856`).
It does **not** change positions, scores or the map.

`FUN_008a2354(p)` (per-round state reset for one worm, called for all 12 in
state 0 at `008a60e0:569-573`) clears job/effect flags and timers at
`+0x1250,+0x1251,+0x11f4,+0x179,+0xf40..+0xf45,+0xf68..+0xf84,+0xfa0,+0xfa1,
+0xfb8,+0xfd0`, stores `now` at `+0xf48`/`+0xf58`, and sets the next
job/attack deadlines `+0xf50`/`+0xf60` to
`5.0 / speed + random(100) / 100.0` (`008a2354:105-127`; f32 `0x8a2730` = 5.0,
`0x8a272c` = 100.0).  It does not change positions.

### 8. Survivor helpers

| Function | Returns | Evidence |
|---|---|---|
| `FUN_008ba298` | number of worms with `+4 != 0` | `008ba298:9-24` |
| `FUN_008ba1d0` | number of distinct teams among `+4 != 0` worms (`cfg[+0xd7]-1`) | `008ba1d0:20-62` |
| `FUN_008bd684` | index of the **last** active worm (0..11), 0 if none | `008bd684:9-20` |
| `FUN_008bd6c4` | team (0..3) of the **last** active worm | `008bd6c4:9-30` |
| `FUN_008b9bd4` | configured player count (cfg type != 1) | `008b9bd4:11-23` |
| `FUN_008b9e20` | configured team count | `008b9e20:24-62` |

"Last active" is used as the winner, so if two players somehow survived the
frame that ends the round the higher index wins.

### 9. Result screen buttons

| screen | item | position | id | action |
|---|---|---|---|---|
| round result (state 8) | `main_menu` | (350,350) | 20000 | state 4 (leave match) |
| round result (state 8) | `exit_program` | (350,370) | 0x4e21 | quit |
| match over (state 7) | `main_menu` | (380,370) | 20000 | state 4 |
| match over (state 7) | `exit_program` | (380,390) | 0x4e21 | quit |

Hover is handled by `FUN_0089f130` (`008a60e0:1488,1504`); the selected id
lands in `DAT_009054b4`, the click flag in `DAT_009054c4`.  Details of the
menu item/hover model are in `03_ui_shell_and_menu.md`.

## Constants

| Address | Type | Value | Meaning |
|---|---|---|---|
| `0x8aaa08` | ext80 | 0.6 | countdown 3->2, 2->1, 1->go |
| `0x8aa89c` | f32 | 0.5 | pre-countdown pause and go->playing |
| `0x8aa8a0` | f32 | 10.0 | length of the speed ramp |
| `0x8aa8a4` | f32 | 4.0 | crowd delay after `s_winner` |
| `0x8aa8a8` | ext80 | 0.1 | crowd delay when speech is off |
| `0x89e098` | ext80 | π | spawn angle |
| `0x89e0a4` | f32 | 2.0 | spawn angle factor |
| `0x89e0a8` | ext80 | 273.6 | "into the middle" x radius |
| `0x89e0b8` | ext80 | 183.6 | "into the middle" y radius |
| `0x89e0b4` | f32 | 304.0 | playfield centre x |
| `0x89e0c4` | f32 | 204.0 | playfield centre y |
| `0x89e0d0` | ext80 | 60.8 | "away" x radius |
| `0x89e0dc` | ext80 | 40.8 | "away" y radius |
| `0x89e0ec` | ext80 | 243.2 | "circle" x radius |
| `0x89e0f8` | ext80 | 163.2 | "circle" y radius |
| `0x89e0e8` | f32 | 180.0 | heading flip added to every spawn |
| `0x89e104` | f32 | 90.0 | "circle" extra turn |
| `0x89e108` | f32 | 4.0 | mode 3 `N==3` divisor |
| `0x89e10c` | f32 | 3.0 | mode 3 `N==2` divisor |
| `0x89e110` | f32 | 100.0 | "random" minimum spacing |
| `0x40698000` | f64 high dword | 204.0 | mode 3 y (N = 2, 3) |
| `0x40544000` (high dword) | double | 81.0 | starting mana |
| `0x8a2730` | f32 | 5.0 | job deadline base |
| `0x8a272c` | f32 | 100.0 | job deadline jitter |

## Original quirks

* The setup dropdown labelled `score_limit` is used as the number of **rounds**
  in the match and is displayed in the HUD as "Game Number"
  (`008bbfe8:674-692`, `008a60e0:1058`).
* Every round increments the winner's score exactly once, in state 6.  The
  final round increments it in the match-over branch instead, so the score is
  still once per round.
* The match-over screen never compares scores; `congratulations` is added
  unconditionally (`008a60e0:1079`).
* A "draw" round (0 survivors) is possible and shows `draw_game`; nobody
  scores, but the round still consumes one game from the counter.
* `state 5` is unreachable: no code writes 5.
* The countdown starts with a 0.5 s pause and the `get_ready` label, but the
  worms are already ticked: they drift at speed 15 and can die before "go".
* The speed ramp and the HUD game time both count from state 0, not from
  "go": the 10-s ramp is already ~28 % done when play starts and the game
  clock starts at about 3.
* The countdown speech clips are not stopped before the next one starts; with
  the shipped clips the first/last ~40-50 ms overlap.
* The `waiting` and `ready` labels use different x for the right-hand column
  (539 vs 553), so the text shifts slightly when a player readies up.

## Round start order and what persists

State 0 runs for every round (match start and after every state 8):
random jobs, background grid (`FUN_008bf610`, only with the background
option), `FUN_008a2354` for all 12 slots, spawn-slot shuffle, spawn.

* A setup job of `0xff` is rolled with `random(20)+1` and **written back into
  the setup record** (`008a60e0:475-494`), so it is fixed for the rest of the
  match and for later matches until the user changes it. The port writes it
  back to `Settings.players[i].job` the same way.
* `FUN_008a2354` runs every round: AI timers, planner state `+0xfd0` and the
  job latches restart. It draws two `Random` values per slot regardless of
  the slot's kind (the IQ0 turn and fire timers, `5.0/50.0 + random/100`,
  speed being 50.0 at that point, `008a60e0:568`).
  Fields it does not touch (`+0xf70/+0xf78`, `+0xf88`, `+0xfa8`, `+0xfc0`,
  `+0xfd8`, the plan buffers) keep stale values, but each is written before
  it is read, so the port rebuilding the whole `Worm` is equivalent.
* Scores, remaining games and the setup persist per match; everything else is
  rebuilt per round.

## Clocks

* `DAT_008c8a4c` (scene clock, real seconds) is the "now" of every timer: AI
  timers, speed-bonus expiry, bonus icon animation, pickup-sound debounce.
  The port's `Game::game_time` is `now - DAT_00905360`, advanced by the
  unclamped frame delta in GetReady, Countdown and Playing. All timers are
  stamped relative to it, so the offset does not matter.
* Only worm movement uses the clamped delta (`> 0.1 s -> 0.01 s`,
  `00897ea8:325-328`); `physics_dt` applies it to the movement step.
* HUD game time is `round(now - round_start)` (`FUN_00802b54` rounds half to
  even), updated in states 0..3 and 200..204 and frozen afterwards.

## Open questions

* **State 3**: it simply sets state 200. No writer of state 3 was found; it
  may be a leftover "restart countdown" path.
* **State 100**: FormCreate sets `DAT_00905354 = 100` (`00895d90:185`); no
  case exists. How the state leaves 100 was not traced here.
* **Team colour/panel material** `form+0x330`: used for the 192x96 result
  panels (`FUN_008ba554`), not chased.

## Port status

All sections above are implemented in `game/src/sim/mod.rs` (`start_round`,
`place_worms`, `update`, `finish_round`) and `game/src/app.rs` (HUD, result
screens, speech and music on phase changes). Deliberate differences are in
`15_deviations.md`; behaviour changes are in `PARITY_LOG.md`.

## Legacy-matching complexity

* `Game::update` per-worm loop: job switch then movement for one worm before
  the next worm's job (`00897ea8` is one function doing both). A
  "jobs for all, then movement for all" split would be simpler but shifts
  cross-worm effects by a frame.
* `tick_playing` input stage before the loop: reproduces `FUN_008af568`
  running after the state machine. The simpler "input first" order is the
  same instant, so no extra state is needed.
* `place_worms` mode 3: transposed `slot % rows` / `slot / rows` grid and the
  `N == 2/3` special cases are the original's arithmetic; a plain grid would
  look different.
* `Phase::GetReady` plus `Countdown { 0..=3 }` with 0.5 / 0.6 / 0.5 s dwells
  are the original states 2, 200..204 (the 200 state is a single frame and is
  folded into "3").
* Result screen restore (`finish_round`): every configured worm is made
  alive again with full mana because the original's state 6 does, and the
  mana bars double as "who has not pressed fire" indicators.

## Implementation checklist

* [x] State sequence: 0 -> 2 (0.5 s) -> 200 ("3") -> 201 (+0.6 s, "2") ->
      202 (+0.6 s, "1") -> 203 (+0.6 s, "go") -> 204 (+0.5 s) -> 1.
* [x] `get_ready` label at (215,235), scale 2.5.
* [x] Labels at scale 5.0, y=223: digits x=287, `go` x=247.
* [x] Speech: s_3 at state 200, s_2 +0.6, s_1 +0.6, s_fight +0.6; fixed
      timers, previous clip not stopped.
* [x] Worms tick at speed 15 during the countdown without input.
* [x] Round ends when active players < 2 (deathmatch) or active teams < 2
      (team); winner = last active player or team; draw if none.
* [x] Winner score +1 once per round; `DAT_0092cf28` decremented once per
      round; 0 -> match-over (state 7), else round result (state 8).
* [x] Match-over: `s_winner.mp3`, `crowd.mp3` at +4.0 s (+0.1 s with speech
      off), `congratulations`, main menu (380,370) / exit (380,390).
* [x] Round result: `antipa38.mod`, "won this round"/"draw game", waiting
      labels, "Hit the fire button" at (205,200), main menu (350,350) / exit
      (350,370); each human's fire key latches ready.
* [x] Spawn: see §6; 101 random swaps of the spawn order.
* [x] Speed: constant or 10-s ramp from round start, table
      30,40,50,60,70,80,90,100,120,150.
