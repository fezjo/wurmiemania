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
tick.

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
| 2 | pre-countdown pause | `now - t0 > 0.5` (`_DAT_008aa89c`, f32) | 200 | worms are still ticked (`0x897ea8`) |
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

State 201/202/203/204 also call `FUN_00897ea8` for every active worm each
frame (`008a60e0:3429,3471,3513,3555`). Worm *input* is only applied in state 1
(`008af568:73,151`), so whether the worms drift during the countdown depends
on the movement code; see Open questions.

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
worm's x,y; `0x89da5b-0x89da7b`).  The final heading always has **+180°**
added at the end of the function (f32 `0x89e0e8` = 180.0, `0089d998:265`).

| mode | name | x | y | heading |
|---:|---|---|---|---|
| 0 | into_the_middle | `304.0 + 273.6*cos(f)` | `204.0 + 183.6*sin(f)` | `b + 180` (0..360 normalised first) |
| 1 | away_from_the_middle | `304.0 + 60.8*cos(f)` | `204.0 + 40.8*sin(f)` | `b + 180 + 180` |
| 2 | circle | `304.0 + 243.2*cos(f)` | `204.0 + 163.2*sin(f)` | `b + 90 + 180` |
| 3 | proportional_random | see below | see below | `random(360) + 180` |
| 4 | random | `random(508) + 50` | `random(308) + 50` | `random(360) + 180` |
| 5 | race | `16.0` | `(i+1) * 408 / (N+1)` | `180` |

Mode 3 (`0089d998:94-181`):
* `N == 3`: x = `(i+1) * 608 / 4` (152, 304, 456), y = 210.0
  (`0x40698000` = 210.0);
* `N == 2`: x = `(i+1) * 608 / 3` (202.67, 405.33), y = 210.0;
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
| `0x40698000` | f64 immediate | 210.0 | mode 3 y |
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
  worms are already ticked (and may be movable if the movement code does not
  require input).
* The countdown speech clips are not stopped before the next one starts; with
  the shipped clips the first/last ~40-50 ms overlap.
* The `waiting` and `ready` labels use different x for the right-hand column
  (539 vs 553), so the text shifts slightly when a player readies up.

## Open questions

* **Worm movement during the countdown**: `FUN_00897ea8` is called in states
  2 and 200..204, but control input is only applied in state 1
  (`008af568:73,151`).  Whether the worm advances along its heading during the
  countdown (and hence changes position before "go") was not settled.  A live
  capture with `positions` on would settle it.
* **State 3**: it simply sets state 200.  No writer of state 3 was found; it
  may be a leftover "restart countdown" path.
* **State 100**: FormCreate sets `DAT_00905354 = 100` (`00895d90:185`); no
  case exists.  How the state leaves 100 was not traced here.
* **Team colour/panel material** `form+0x330`: used for the 192x96 result
  panels (`FUN_008ba554`), not chased.

## Port impact

* `game/src/sim/mod.rs::place_worms` differs from §6 in several places and
  must be corrected before parity:
  * it computes the bearing with `atan2(y - 204.0, x - 288.0)` — the original
    centre is (304,204) (`0x89da5b`), so all headings are wrong;
  * it does not add the final `+180` that the original applies to **every**
    mode (`0089d998:265`); it only adds 180/90 inside modes 1/2, so modes
    0/3/4/5 are 180° off and modes 1/2 are 180/90° off;
  * mode 3 uses `y = 204.0`; the original uses `210.0`
    (`0x40698000`, `0089d998:107`);
  * mode 3's non-2/3 grid is `cols=round(sqrt)+1`, `rows=round(sqrt)`; the
    original is `rows=round(sqrt(N))`, `cols=round(N/rows)`, plus one when
    `N != rows*rows` (`0089d998:125-174`);
  * mode 5 uses `y=(slot+0.5)*408/n`; the original is
    `y=(slot+1)*408/(n+1)` (`0089d998:238-255`).
* `game/src/sim/mod.rs` round flow: the port's `RoundOver` phase (wait for
  fire keys) and `remaining_games` counter match the original's state 8 and
  `DAT_0092cf28` decrement, including routing the final round straight to
  `MatchOver` (`game/src/sim/mod.rs:616-623`).  The remaining differences are
  the countdown timing (below); the HUD already shows `remaining_games`, which
  matches the original, though the port also keeps an unused incrementing
  `game_number` field.
* Countdown: the port has no 0.5 s `get_ready` pre-state and uses 0.6 s for
  `go` (should be 0.5 s).
* The port triggers `s_3` immediately on entering `Countdown{0}`; the
  original enters state 2 first and plays `s_3` after 0.5 s.

## Implementation checklist

* [ ] State sequence: 0 -> 2 (0.5 s) -> 200 (3) -> 201 (2, +0.6 s) ->
      202 (1, +0.6 s) -> 203 (go, +0.6 s) -> 204 (+0.5 s) -> 1.
* [ ] `get_ready` label at (215,235), scale 2.5, 0.5 s before the "3".
* [ ] Countdown labels "3"/"2"/"1"/"go" at (287,223), scale 5.0; one at a
      time, same id 20000.
* [ ] Speech: s_3 at state 200 entry, s_2 +0.6, s_1 +0.6, s_fight +0.6; play
      at +0.5; do not wait for clip lengths; do not stop the previous clip.
* [ ] Round ends when active players < 2 (deathmatch) or active teams < 2
      (team); winner = **last** active player (`0x8bd684`) or its team
      (`0x8bd6c4`); draw if none.
* [ ] Winner score +1 once per round; `DAT_0092cf98[t]` in team mode.
* [ ] `DAT_0092cf28` decremented once per round; 0 -> match-over screen
      (state 7), else round-result screen (state 8).
* [ ] Match-over: `s_winner.mp3`, `crowd.mp3` at +4.0 s (or +0.1 s with
      speech off), `congratulations`, main menu (380,370) / exit (380,390).
* [ ] Round-result: `antipa38.mod`, "won this round"/"draw game", waiting
      labels next to the bars, "Hit the fire button" at (205,200), main menu
      (350,350) / exit (350,370); each human's fire key latches ready.
* [ ] Spawn: mode 0/1/2 radii and centre (304,204); heading =
      bearing-from-centre + 180, plus an extra +180 for mode 1 and an extra
      +90 for mode 2; mode 3 grid formulas; mode 4 random 50..557 / 50..357
      with 100-px separation; mode 5 x=16, y=(i+1)*408/(N+1); mana=81.0.
* [ ] 101 random swaps of the spawn order before spawning.
* [ ] Speed: constant or 10-s ramp from `from` to `to`, table
      30,40,50,60,70,80,90,100,120,150.

## User-reported issue: uneven countdown spacing

**Symptom:** the port's "3, 2, 1, go" speech is not evenly spaced, while the
original is.

**What the original does:** the spacing is a fixed per-state timer, not a clip
length:
* 0.5 s of `get_ready` after spawn;
* `s_3.mp3` starts at t=0.5 s;
* `s_2.mp3` starts exactly 0.6 s later;
* `s_1.mp3` exactly 0.6 s after that;
* `s_fight.mp3` exactly 0.6 s after that;
* playing starts 0.5 s after `s_fight.mp3` starts.

`FUN_008c03fc` does not stop or wait for the previous stream, so the audible
result is four starts at 0.6 s intervals with small tail overlaps
(`s_3` 0.650 s, `s_2` 0.571 s, `s_1` 0.641 s, `s_fight` 0.503 s).

**What to change in the port:** drive the countdown from `dt` with a fixed
`0.6` s per number and `0.5` s for the final "go" dwell, not from
`Sound::is_playing` or clip length; add the initial 0.5 s `get_ready` state
(the port currently starts `Countdown{0}` and `s_3` immediately).  Check
`game/src/app.rs:467-479` (speech is fired on `Countdown{index}` change) and
`game/src/sim/mod.rs:371-381` (0.6 s for every index, including go).
