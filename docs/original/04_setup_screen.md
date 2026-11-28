# Setup screen

Source: `analysis/decomp/decomp2/008a2b20_FUN_008a2b20.c`,
`008a60e0_FUN_008a60e0.c`, `008a5534_FUN_008a5534.c`,
`008a57a4_FUN_008a57a4.c`, `008a5a78_FUN_008a5a78.c`,
`008a5ed4_FUN_008a5ed4.c`, `008a4914_FUN_008a4914.c`,
`008a4a04_FUN_008a4a04.c`, `0089468c_FUN_0089468c.c`,
`008949d8_FUN_008949d8.c`, `00894a58_FUN_00894a58.c`,
`0089f130_FUN_0089f130.c`, `0089f05c_FUN_0089f05c.c`,
`008b9ae4_FUN_008b9ae4.c`, `008b9b5c_FUN_008b9b5c.c`.
Constants via `analysis/tools/pe.py`.

## Overview

The setup screen is a menu made of **pre-rendered material quads**, not runtime
text. `FUN_008a2b20` clears the menu (`FUN_0089496c`, line 112), then adds one
menu item per visible label with `FUN_008949d8`. The "text" argument is a
material name in the menu material library, and the position argument is the
**top-left** of the quad; `FUN_0089468c` later converts that to a GLScene centre
position (`+ size/2`). The popup builders `FUN_008a5534`, `FUN_008a57a4`,
`FUN_008a5a78`, `FUN_008a5ed4`, `FUN_008a4914` and `FUN_008a4a04` are **not**
called by `FUN_008a2b20`; they are called from the click handler in
`FUN_008a60e0` when a picker row is clicked.

The main setup state is `0x2a` in `FUN_008a60e0`; the modals are states
`0x2b..0x35`. `FUN_0089f130` is called first each frame to update hover and set
`DAT_009054b4` to the hovered item id
(`008a60e0_FUN_008a60e0.c:2180-2184`). A mouse-down sets
`DAT_009054c4 = 1` (`008b9954_FUN_008b9954.c:6`); the state handler consumes it
and dispatches on `DAT_009054b4`.

Entry: main-menu click id `7` (`set_up`) calls `FUN_008b9ae4` (load cfg), then
`FUN_008a2b20`, then switches to state `0x2a`
(`008a60e0_FUN_008a60e0.c:2156-2163`). Exit: setup click id `1` (`back`) clears
the menu, saves cfg and switches to state `0x28` (main menu)
(`008a60e0_FUN_008a60e0.c:2211-2217`).

## Data layout

### `wurmiemania.cfg` image: `DAT_009084cc`, 0xa4 bytes

`FUN_008b9ae4` reads `0xa4` bytes from `wurmiemania.cfg` into `DAT_009084cc`
(`008b9ae4_FUN_008b9ae4.c:8-13`); `FUN_008b9b5c` writes the same `0xa4` bytes
(`008b9b5c_FUN_008b9b5c.c:8-13`). Layout used by this screen:

| Range | Type | Meaning | Evidence |
|---|---|---|---|
| `DAT_009084cc + 0x00 .. +0x8f` | 12 × 12 bytes | one record per player | index is `i*3` dwords, i.e. `i*12` bytes: `(&DAT_009084cc)[uVar5*4]` with `uVar5 = i*3`, `008a2b20:206`, `008a60e0:475` |
| record `+0` | byte | player kind: `0` = no label, `1` = off, `2` = human, `3` = cpuiq0, `4` = cpuiq10 | `008a2b20:206-302`; `008a60e0:2585,2611` |
| record `+1` | byte | job: `0` = no label, `1..20`, `0xff` = w_random | `008a2b20:424-937`; `008a60e0:2674,2693,2720,2739` |
| record `+8` | byte | left key code | `008a2b20:331`; `008a60e0:2796` |
| record `+9` | byte | right key code | `008a2b20:362`; `008a60e0:2846` |
| record `+10` | byte | fire key code | `008a2b20:393`; `008a60e0:2896` |
| record `+11` | byte | team `1..4` | `008a2b20:168`; `008a60e0:3219` |
| record `+2..+7` | — | not referenced by the setup code | absence of accesses in the cited blocks |
| `DAT_0090855c` (`+0x90`) | byte | bonus on/off | `008a2b20:942-947`; `008a60e0:2199-2206` |
| `DAT_0090855d` (`+0x91`) | byte | `0` accelerating, `1` constant | `008a2b20:949-965`; `008a60e0:2394-2401` |
| `DAT_0090855e` (`+0x92`) | byte | starting position `0..5` | `008a2b20:967-985`; `008a60e0:2974` |
| `DAT_0090855f` (`+0x93`) | byte | game_number: `0` hide, `1` show | `008a2b20:1041-1046`; `008a60e0:2382-2389` |
| `DAT_00908560` (`+0x94`) | byte | game_time hide/show | `008a2b20:1048-1053`; `008a60e0:2412-2419` |
| `DAT_00908561` (`+0x95`) | byte | real_time hide/show | `008a2b20:1055-1060`; `008a60e0:2424-2431` |
| `DAT_00908562` (`+0x96`) | byte | score hide/show | `008a2b20:1062-1067`; `008a60e0:2186-2193` |
| `DAT_00908563` (`+0x97`) | byte | positions: `0` surprise, `1` show | `008a2b20:1069-1076`; `008a60e0:2453-2460` |
| `DAT_00908564` (`+0x98`) | byte | score limit index `0..5` | `008a2b20:987-1005`; `008a60e0:3024` |
| `DAT_00908565` (`+0x99`) | byte | constant speed index `0..9` | `008a2b20:963`; `008a60e0:3068` |
| `DAT_00908566` (`+0x9a`) | byte | accelerating "from" speed index `0..9` | `008a2b20:954`; `008a60e0:3112` |
| `DAT_00908567` (`+0x9b`) | byte | accelerating "to" speed index `0..9` | `008a2b20:957`; `008a60e0:3156` |
| `DAT_00908568` (`+0x9c`) | byte | sounds on/off | `008a2b20:1014-1019`; `008a60e0:2465-2472` |
| `DAT_00908569` (`+0x9d`) | byte | background effect on/off | `008a2b20:1007-1012`; `008a60e0:2477-2484` |
| `DAT_0090856a` (`+0x9e`) | byte | speech on/off | `008a2b20:1028-1033`; `008a60e0:2503-2510` |
| `DAT_0090856b` (`+0x9f`) | byte | music on/off | `008a2b20:1021-1026`; `008a60e0:2489-2497` |
| `DAT_0090856c` (`+0xa0`) | byte | `0` leftright, `1` rightleft | `008a2b20:1034-1039`; `008a60e0:2438-2445` |
| `+0xa1..+0xa3` | — | padding to 0xa4 | 0xa4 total from `008b9ae4:11` |

Data-file cross-check: `assets/original/wurmiemania.cfg` is 164 bytes. Its first
12-byte record is `02 06 00 00 00 00 00 00 25 27 28 01`, i.e. kind 2 (human),
job 6 (killer), `+2..+7` zero, keys `0x25`/`0x27`/`0x28` (VK_LEFT/VK_RIGHT/
VK_DOWN; first `keys.dat` names `kleft`/`kright`/`down`), team 1. The second
record is `02 06 00 00 00 00 00 00 51 5a 41 01`. This independently confirms the
12-byte record stride and the `+0/+1/+8/+9/+10/+11` field positions.

### Menu item record (`FUN_008949d8` → `FUN_0089468c`)

| Offset | Type | Meaning | Evidence |
|---|---|---|---|
| `+4` | pointer | next item (initialised 0, linked by `FUN_008949d8`) | `0089468c:39`; `008949d8:22-28` |
| `+8` | int | x, top-left | `0089468c:40` |
| `+0xc` | int | y, top-left | `0089468c:41` |
| `+0x10` | int | material width | `0089468c:70`, `75-78` |
| `+0x14` | int | material height | `0089468c:74`, `75-78` |
| `+0x18` | int | hit-test width | `0089f130:29-36` |
| `+0x1c` | int | hit-test height | `0089f130:29-36` |
| `+0x20` | int | item id | `0089468c:42` |
| `+0x28` | double | scale (low half at +0x28, high half at +0x2c) | `0089468c:44-45`; `0089f130:32` |
| `+0x30` | byte | clickable/hoverable flag | `0089468c:43`; `0089f130:27` |
| `+0x34` | int | layer: `2` = popup item, else normal | `0089468c:46`; `0089f130:37-38`; `0089498c:17` |
| `+0x38` | pointer | GLScene object | `0089468c:50` |

`FUN_008949d8(menu, x, y, layer, scale_low, scale_high, clickable, material, id)`
forwards to `FUN_0089468c` as
`FUN_0089468c(..., layer, scale_low, scale_high, clickable, material, id, y, x)`
(`008949d8_FUN_008949d8.c:20-21`). The x/y are the **top-left**; `FUN_0089468c`
sets the GLScene object position to `size/2 + x/y`
(`0089468c:79-84`, divisor `_DAT_008948b8 = 2.0`).

The hit-test extents `+0x18/+0x1c` are filled from the material table by
`FUN_008945d0` immediately after the label is created (`0089468c:66`;
`008945d0_FUN_008945d0.c:37-44`). Hit testing is
`x < mouseX < x + hitWidth*scale` and
`y < mouseY < y + hitHeight*scale` (`0089f130_FUN_0089f130.c:29-36`), with
`DAT_009054bc` = mouse X and `DAT_009054c0` = mouse Y (set by
`008b992c_FUN_008b992c.c:9-10`; the X/Y order also follows from the hit test
comparing item `+8` with `DAT_009054bc` and item `+0xc` with `DAT_009054c0`).
The same test is repeated
for the preview in `FUN_0089f05c` (`0089f05c_FUN_0089f05c.c:10-22`). Only items
with `+0x30 != 0` and (menu mode 1, or menu mode 2 and `+0x34 == 2`) are
considered (`0089f130:27-38`).

## Exact algorithm

### 1. Setup renderer `FUN_008a2b20`

Called on entry and after every value change. It does **not** run every frame.

It first moves the sub-object of the `mania` scene object to Y = 106.0 and
clears the menu:

```c
// 008a2b20_FUN_008a2b20.c:111-112
FUN_0086cdb8(*(int **)(DAT_009054ac + 0x44),1,param_3,0x42d40000);
FUN_0089496c(DAT_009054b0);
```

`0x42d40000` is f32 `106.0`. `DAT_009054ac` is the object created for the
`mania` material at `00895d90_FUN_00895d90.c:373-377`; the menu state had set
its X to `320.0` and Y to `144.0` (`008a60e0:1948-1949`), so setup leaves X at
320 and moves Y to 106.

#### Header row (fixed)

| x | y | material | id | clickable | scale |
|---:|---:|---|---:|---|---:|
| 574 | 454 | `back` | 1 | yes | 1.1 |
| 7 | 78 | `player` | 0 | no | 1.1 |
| 84 | 78 | `team` | 1 | no | 1.1 |
| 158 | 78 | `active` | 99 | yes | 1.1 |
| 256 | 78 | `left` | 1 | no | 1.1 |
| 329 | 78 | `right` | 1 | no | 1.1 |
| 402 | 78 | `fire` | 1 | no | 1.1 |
| 476 | 78 | `job` | 199 | yes | 1.1 |

Evidence: `008a2b20:113-120`. The `team`, `left`, `right`, `fire` headers are
not clickable; their id `1` is never hit-tested. Only `active` (id 99) and `job`
(id 199) are clickable column headers.

Scale encoding: `0x9999999a` low + `0x3ff19999` high = double `1.1`
(`008a2b20:113`). A value row passes `0` + `0x3ff00000` = double `1.0`.
The colour-swatch rows pass `0xcccccccd` + `0x3feccccc` = double `0.9`
(`008a2b20:305`).

#### Per-player rows, i = 0..11

| Element | x | y | material | id | clickable | scale |
|---|---:|---:|---|---:|---|---:|
| player number | 26 | 101 + 16i | decimal string `i+1` | 0 | no | 1.0 |
| team | 84 | 98 + 16i | `inttostr(team) + "c"` → `1c`..`4c` | 2000 + i | yes | 1.0 |
| active/type | 158 | 98 + 16i | `off`, `human`, `cpuiq0`, `cpuiq10` | 100 + i | yes | 1.0 |
| colour swatch | 7 | 100 + 16i | `cRRGGBB` (table below) | 1 | no | 0.9 |
| left key | 256 | 98 + 16i | key name from `keys.dat` | 300 + i | yes | 1.0 |
| right key | 329 | 98 + 16i | key name from `keys.dat` | 400 + i | yes | 1.0 |
| fire key | 402 | 98 + 16i | key name from `keys.dat` | 500 + i | yes | 1.0 |
| job | 476 | 98 + 16i | job material | 200 + i | yes | 1.0 |

Evidence:

* player number: string built from `i+1` (`008a2b20:123-129`), y computed as
  `i*16 + 0x65` (`008a2b20:144-159`). The x is `0x1a` = 26.
* team: value is the byte at record `+11` (`008a2b20:168`), converted to a
  string and concatenated with `"c"` (`008a2b20:169-174`); x `0x54` = 84,
  y `i*16 + 0x62` = 98 + 16i (`008a2b20:187-197`), id `i+2000`
  (`008a2b20:170-197`).
* type: switch on record `+0` (`008a2b20:206`); only 1..4 add a label
  (`008a2b20:207-302`); x `0x9e` = 158, y 98 + 16i, id `i+100`
  (`008a2b20:224-229` etc.).
* colour swatches: 12 literal calls, x 7, y 100 + 16i, scale 0.9
  (`008a2b20:305-316`).
* keys: lookup with `FUN_0089f3e8` (`008a2b20:331`, `362`, `393`), x
  `0x100` = 256, `0x149` = 329, `0x192` = 402, y 98 + 16i, ids `i+300`,
  `i+400`, `i+500` (`008a2b20:344-349`, `375-380`, `406-411`).
* job: switch on record `+1` (`008a2b20:424`); x `0x1dc` = 476, y 98 + 16i,
  id `i+200` (`008a2b20:436-448`).

Job material mapping (from the switch in `008a2b20:425-938`):

| code | material | code | material |
|---:|---|---:|---|
| 1 | `traveller` | 12 | `atomic_bomber` |
| 2 | `speeder` | 13 | `reproducer` |
| 3 | `stopper` | 14 | `erector` |
| 4 | `warper` | 15 | `teleporter` |
| 5 | `reverser` | 16 | `shooter` |
| 6 | `killer` | 17 | `w_infernal` |
| 7 | `laser_shooter` | 18 | `w_thicker` |
| 8 | `multiplier` | 19 | `pauser` |
| 9 | `virus_infester` | 20 | `virus_controller` |
| 10 | `repeller` | `0xff` | `w_random` |
| 11 | `rocket_launcher` | 0 / 21 | no label |

Note: the job picker's last row stores `0xff`, not `21` (`008a60e0:2693`,
`2739`), so code 21 is never produced by the UI.

Player-kind mapping: `1` = material `off` (`&DAT_008a4400`), `2` = `human`,
`3` = `cpuiq0`, `4` = `cpuiq10` (`008a2b20:207-302`).

#### Player colour swatches

`008a2b20:305-316` (x = 7, y = 100 + 16i, id 1, not clickable, scale 0.9):

| i | material | RGB | i | material | RGB |
|---:|---|---|---:|---|---|
| 0 | `c00ff00` | `#00FF00` | 6 | `c00ff80` | `#00FF80` |
| 1 | `cff0000` | `#FF0000` | 7 | `c0080ff` | `#0080FF` |
| 2 | `c0000ff` | `#0000FF` | 8 | `c808080` | `#808080` |
| 3 | `c00ffff` | `#00FFFF` | 9 | `cff8000` | `#FF8000` |
| 4 | `cffff00` | `#FFFF00` | 10 | `cff0080` | `#FF0080` |
| 5 | `cff00ff` | `#FF00FF` | 11 | `c8000ff` | `#8000FF` |

These are the RGB forms of the 12 player colours assigned at
`00895d90_FUN_00895d90.c:340-351` (Delphi `TColor` is `$00BBGGRR`):
`0x0000ff00`, `0x000000ff`, `0x00ff0000`, `0x00ffff00`, `0x0000ffff`,
`0x00ff00ff`, `0x0080ff00`, `0x00ff8000`, `0x00808080`, `0x000080ff`,
`0x008000ff`, `0x00ff0080`. The next line, `00895d90:352`, sets a 13th
white (`0x00ffffff`) for `DAT_009053a0`; it is not one of the 12 setup
swatches.

The swatch is a **player-index** colour, not a team colour. It is not clickable.

#### Bottom controls (fixed)

| x | y | material shown | id | clickable | scale |
|---:|---:|---|---:|---|---:|
| 26 | 302 | `bonus` | 1 | no | 1.1 |
| 100 | 302 | `off` if `DAT_0090855c == 0`, else `on` | 700 | yes | 1.0 |
| 26 | 326 | `speed` | 1 | no | 1.1 |
| 100 | 327 | `accelerating` if `DAT_0090855d == 0`, else `constant` | 800 | yes | 1.0 |
| 240 | 327 | `from` (only accelerating) | 1 | no | 1.0 |
| 400 | 327 | `to` (only accelerating) | 1 | no | 1.0 |
| 320 | 329 | speed material for `DAT_00908566` (from) | 1300 | yes | 1.0 |
| 448 | 329 | speed material for `DAT_00908567` (to) | 1400 | yes | 1.0 |
| 222 | 329 | speed material for `DAT_00908565` (constant mode) | 1200 | yes | 1.0 |
| 26 | 350 | `starting_position` | 1 | no | 1.1 |
| 222 | 351 | position material for `DAT_0090855e` | 900 | yes | 1.0 |
| 26 | 374 | `score_limit` | 1 | no | 1.1 |
| 200 | 377 | score-limit material for `DAT_00908564` | 1100 | yes | 1.0 |
| 340 | 374 | `game_number` | 1 | no | 1.1 |
| 520 | 375 | `hide` / `show` for `DAT_0090855f` | 1000 | yes | 1.0 |
| 26 | 390 | `game_time` | 1 | no | 1.1 |
| 200 | 391 | `hide` / `show` for `DAT_00908560` | 1001 | yes | 1.0 |
| 340 | 390 | `real_time` | 1 | no | 1.1 |
| 520 | 391 | `hide` / `show` for `DAT_00908561` | 1002 | yes | 1.0 |
| 26 | 406 | `score` | 1 | no | 1.1 |
| 200 | 407 | `hide` / `show` for `DAT_00908562` | 1003 | yes | 1.0 |
| 340 | 406 | `positions` | 1 | no | 1.1 |
| 520 | 407 | `surprise` / `show` for `DAT_00908563` | 1004 | yes | 1.0 |
| 26 | 430 | `background_effect` | 1 | no | 1.1 |
| 230 | 431 | `off` / `on` for `DAT_00908569` | 1006 | yes | 1.0 |
| 26 | 454 | `sounds` | 1 | no | 1.1 |
| 114 | 455 | `off` / `on` for `DAT_00908568` | 1005 | yes | 1.0 |
| 170 | 454 | `speech` | 1 | no | 1.1 |
| 256 | 455 | `off` / `on` for `DAT_0090856a` | 1008 | yes | 1.0 |
| 314 | 454 | `music` | 1 | no | 1.1 |
| 387 | 455 | `off` / `on` for `DAT_0090856b` | 1007 | yes | 1.0 |
| 450 | 439 | `leftright` / `rightleft` for `DAT_0090856c` | 1009 | yes | 1.1 |

Evidence: `008a2b20:941-1076`. The speed material is chosen by
`FUN_008a29b8`, which maps index `0..9` to the materials
`30b,40b,50b,60b,70b,80b,90b,100b,120b,150b`
(`008a29b8_FUN_008a29b8.c:6-36`, strings at `0x8a2aa4..0x8a2b18`).
Score-limit materials are `3b,10b,21b,50b,100b,1000b`
(`008a2b20:989-1004`, strings at `0x8a47c4..0x8a47f4` and `"1000b"`).
Starting-position materials are `into_the_middle`, `away_from_the_middle`,
`circle`, `proportional_random`, `random`, `race` (`008a2b20:967-985`).

`off` is at `0x8a4400`, `on` at `0x8a46ac`, `hide` at `0x8a48ac`, `show` at
`0x8a489c`, `race` at `0x8a47a0` (verified with `pe.py str`).

### 1b. Hover animation (all menu items)

`FUN_0089f130` is called every frame in state `0x2a` and also rescales the
hovered item's GLScene object. It does **not** change the stored menu-item
scale used by the hit test (`+0x28`), so the clickable area stays at the
un-animated size.

```c
// 0089f130_FUN_0089f130.c:42-48 (hovered)
if (local_c == 1) {
  FUN_00888cbc(*(int **)(iVar1 + 0x38),iVar1,param_3,
               (float)((_DAT_0089f3cc * (float10)_DAT_008c8a44 +
                        (float10)_DAT_0089f3d8) *
                       (float10)*(float *)(*(int *)(iVar1 + 0x38) + 0x98)));
  FUN_00888ce4(*(int **)(iVar1 + 0x38),extraout_EDX,extraout_ECX,
               (float)((_DAT_0089f3cc * (float10)_DAT_008c8a44 +
                        (float10)_DAT_0089f3d8) *
                       (float10)*(float *)(*(int *)(iVar1 + 0x38) + 0x9c)));
```

For a hovered item the scale is multiplied by `(0.3*dt + 1.0)` and clamped to
at most `1.05 * materialSize * itemScale`; for a non-hovered item it is
multiplied by `(1.0 - 0.3*dt)` and clamped to at least
`materialSize * itemScale` (`0089f130:42-79`). `_DAT_0089f3cc` is ext80 `0.3`,
`_DAT_0089f3d8` is f32 `1.0`, `_DAT_0089f3dc` is ext80 `1.05`, and
`_DAT_008c8a44` is the frame delta computed at `00896c10:27`.

The animation is centred: the object's position remains the centre set at
creation, so the quad grows/shrinks around its centre while the top-left used
by the hit test does not move.

### 2. Setup click handling (state `0x2a`)

`FUN_008a60e0` state `0x2a` (`008a60e0:2180-2545`):

```c
// 008a60e0_FUN_008a60e0.c:2180-2184
case 0x2a:
  FUN_0089f130(uVar3,param_2,param_3);
  if (DAT_009054c4 != '\0') {
    DAT_009054c4 = '\0';
    if (DAT_009054b4 < 0x3ec) {
```

`FUN_0089f130` recomputes `DAT_009054b4` from the current mouse position each
frame. A click with no hit gives `DAT_009054b4 == 0`, which most popup states
treat as "cancel".

| id / range | Action | Evidence |
|---|---|---|
| `1` | clear menu, `FUN_008b9b5c()` save, state `0x28`, `DAT_0092d198=1`, `menuclick.mp3` | `008a60e0:2211-2217` |
| `99..111` | open player-kind popup; `99` sets `DAT_0092d180=1` to apply to all rows | `008a60e0:2218-2347` |
| `199..211` | `FUN_008a4a04()` job popup, state `0x2c`; `199` sets `DAT_0092d180=1` | `008a60e0:2348-2356` |
| `300..311` | `FUN_008a4914()` key-rebind popup, state `0x2d` | `008a60e0:2358-2364` |
| `400..411` | `FUN_008a4914()`, state `0x2e` | `008a60e0:2365-2371` |
| `500..511` | `FUN_008a4914()`, state `0x2f` | `008a60e0:2372-2378` |
| `700` | toggle `DAT_0090855c`, rebuild setup | `008a60e0:2198-2209` |
| `800` | toggle `DAT_0090855d`, rebuild setup, `menuclick.mp3` | `008a60e0:2393-2404` |
| `900` | `FUN_008a5534()`, state `0x30`, `menuclick.mp3` | `008a60e0:2405-2409` |
| `1000` | toggle `DAT_0090855f`, rebuild setup | `008a60e0:2381-2392` |
| `1001` | toggle `DAT_00908560`, rebuild setup | `008a60e0:2411-2422` |
| `1002` | toggle `DAT_00908561`, rebuild setup | `008a60e0:2423-2434` |
| `1003` | toggle `DAT_00908562`, rebuild setup | `008a60e0:2185-2196` |
| `1004` | toggle `DAT_00908563`, rebuild setup | `008a60e0:2452-2463` |
| `1005` | toggle `DAT_00908568`, rebuild setup | `008a60e0:2464-2475` |
| `1006` | toggle `DAT_00908569`, rebuild setup | `008a60e0:2476-2487` |
| `1007` | toggle `DAT_0090856b`, rebuild setup, stop music channel when turning off | `008a60e0:2488-2501` |
| `1008` | toggle `DAT_0090856a`, rebuild setup | `008a60e0:2502-2514` |
| `1009` | toggle `DAT_0090856c`, rebuild setup, `menuclick.mp3` | `008a60e0:2436-2449` |
| `1100` (0x44c) | `FUN_008a57a4()` score-limit popup, state `0x31` | `008a60e0:2523-2527` |
| `1200` (0x4b0) | `FUN_008a5a78()` speed popup, state `0x32` | `008a60e0:2528-2532` |
| `1300` (0x514) | `FUN_008a5a78()`, state `0x33` | `008a60e0:2517-2522` |
| `1400` (0x578) | `FUN_008a5a78()`, state `0x34` | `008a60e0:2534-2538` |
| `2000..2011` | `FUN_008a5ed4()` team popup, state `0x35` | `008a60e0:2539-2543` |

No other ids are handled in state `0x2a`; in particular there is no "start"
button on this screen (the match is started from the main menu's
`deathmatch`/`team_deathmatch` items).

Toggle pattern: `bVar11 = DAT_x == 0; DAT_x = bVar11;` then rebuild. Example:

```c
// 008a60e0_FUN_008a60e0.c:2186-2195
bVar11 = DAT_00908562 == '\0';
if (bVar11) {
  FUN_008c0468((uint *)"off.mp3",0);
}
else {
  FUN_008c0468((uint *)"on.mp3",0);
}
DAT_00908562 = bVar11;
uVar15 = FUN_008b9b5c();
FUN_008a2b20(uVar15,extraout_EDX_96,extraout_ECX_x00132,(int)register0x00000010 + -4);
```

The `off.mp3`/`on.mp3` choice is inverted relative to the new state: turning a
flag **on** plays `off.mp3`, turning it **off** plays `on.mp3`. The same ordering
is at `008a60e0:2198-2208` (bonus), `2382-2391` (game_number), `2412-2421`
(game_time), `2423-2433` (real_time), `2453-2462` (positions), `2477-2486`
(background), `2489-2499` (music), `2503-2513` (speech). Sounds at
`2465-2474` is explicit: old `0` → set `1` and play `off.mp3`; otherwise set
`0` and play `on.mp3`. Speed mode (`800`) and leftright (`1009`) always play
`menuclick.mp3` (`008a60e0:2393-2404`, `2437-2448`).

### 3. Popup geometry

All popup panels are `"empty"` material, layer `2`, not clickable, id `60000`.
Each builder uses this call shape (symbolic `height, width`, not a verbatim
decomp line):

```c
FUN_00894a58(menu, x, y, 2, 0, 0x3ff00000, 0, "empty", 60000, height, width);
```

`FUN_00894a58` maps `param_10` to Y size and `param_11` to X size
(`00894a58_FUN_00894a58.c:30-31`; compare `0089468c:75-78` where `FUN_00888ce4`
gets the height and `FUN_00888cbc` the width). So in the tables below
`height = param_10`, `width = param_11`.

Panel top-left is the `x,y` passed to `FUN_00894a58`; rows are top-left too.
Every panel's row x is 16 px right of the panel x. There is **no** clamping to
the screen in any popup builder.

| Popup | State | Panel top-left | Panel W×H | Row x | Row y | Row stride | Option ids |
|---|---|---:|---:|---:|---|---:|---|
| starting position | `0x30` | `206, 341` | 260×128 | 222 | 357, 373, 389, 405, 421, **438** | 16 (last gap 17) | `0x2a94..0x2a99` |
| player kind | `0x2b` | `132, 58 + 16p` | 122×94 | 148 | `74+16p` (human, `0x2776`), `90+16p` (off, `0x2775`), `106+16p` (cpuiq0, `0x2777`), `122+16p` (cpuiq10, `0x2778`) | 16 | `0x2775..0x2778` |
| job | `0x2c` | `440, -(mouseY/2) + 58 + 16p` | 188×368 | 456 | `-(mouseY/2) + 74 + 16p + 16k`, k=0..20 | 16 | `0x27d9..0x27ed` |
| score limit | `0x31` | `mouseX-38, mouseY-46` | 76×124 | `mouseX-22` | `mouseY-32 + 16k`, k=0..5 | 16 | `0x2b5c..0x2b61` |
| speed | `0x32/0x33/0x34` | `mouseX-34, mouseY-62` | 68×188 | `mouseX-18` | `mouseY-48 + 16k`, k=0..9 | 16 | `0x2bc0..0x2bc9` |
| team | `0x35` | `mouseX-24, mouseY-62` | 48×92 | `mouseX-8` | `mouseY-24 + 16k`, k=0..3 | 16 | `12000..12003` |
| key rebind | `0x2d/0x2e/0x2f` | `mouseX-69, mouseY+18` | 138×48 | `mouseX-53` (label) | `mouseY+32` (label) | — | label id 70000 |

`p` is the row anchor: `p = trigger_id - 100` for player kind (`-1` for the
header id 99) and `p = trigger_id - 200` for job (`-1` for header 199). The job
builder divides mouse Y by 2 with a signed shift: `iVar5 = -((int)mouseY >> 1)`
(`008a4a04_FUN_008a4a04.c:154-158`), then adds `0x3a` for the panel and `0x4a`
for the first row.

Evidence:

* starting position: `008a5534_FUN_008a5534.c:16-22`; panel
  `0xce,0x155` = 206,341; height `0x80`=128, width `0x104`=260; rows
  `0xde`=222, y `0x165,0x175,0x185,0x195,0x1a5,0x1b6`.
* player kind: `008a60e0:2218-2346`; panel `0x84`=132, y `16p+0x3a`;
  `uVar20 = 0x7a0000005e` gives height `0x5e`=94, width `0x7a`=122
  (`008a60e0:2221`, `2248-2249`); rows at `+0x4a`, `+0x5a`, `+0x6a`, `+0x7a`
  (`008a60e0:2266`, `2288`, `2311`, `2334`). The visual order is human, off,
  cpuiq0, cpuiq10 — off and human are swapped relative to the value order.
* job: `008a4a04:154-1009`; panel x `0x1b8`=440, height `0x170`=368, width
  `0xbc`=188 (`008a4a04:166-167`, `210-211`); rows x `0x1c8`=456, y as above
  (`008a4a04:200-249` etc.).
* score: `008a57a4:65-281`; panel x `mouseX-38`, y `mouseY-46`, height
  `0x7c`=124, width `0x4c`=76; rows x `mouseX-22`, y `mouseY-32+16k`.
* speed: `008a5a78:89-425`; panel x `mouseX-34`, y `mouseY-62`, height
  `0xbc`=188, width `0x44`=68; rows x `mouseX-18`, y `mouseY-48+16k`.
* team: `008a5ed4:53-209`; panel x `mouseX-24`, y `mouseY-62`, height
  `0x5c`=92, width `0x30`=48; rows x `mouseX-8`, y `mouseY-24+16k`.
* key: `008a4914:32-98`; panel x `mouseX-69`, y `mouseY+18`, height
  `0x30`=48, width `0x8a`=138; `press_a_key` label at `mouseX-53, mouseY+32`,
  id 70000.

Popup option materials and values:

| Popup | ids | values written | materials / display |
|---|---|---|---|
| player kind | `0x2775..0x2778` (10101..10104) | `id-0x2774` = 1..4 into record `+0` | `off`, `human`, `cpuiq0`, `cpuiq10` (`008a2b20:207-302`; `008a60e0:2556-2619`) |
| job | `0x27d9..0x27ed` (10201..10221) | `id-0x27d8` = 1..21, but `0x27ed` writes `0xff` | job materials above (`008a4a04:213-1009`; `008a60e0:2645-2749`) |

In the original job popup the **`Random` row is green** while every other job
name is cyan (confirmed in `/tmp/wm/orig_job_modal2.png`). This is a property
of that option, not the current-value highlight.
| starting position | `0x2a94..0x2a99` (10900..10905) | `id-0x2a94` = 0..5 into `DAT_0090855e` | `into_the_middle`..`race` (`008a5534:17-22`; `008a60e0:2962-2983`) |
| score limit | `0x2b5c..0x2b61` (11100..11105) | `id-0x2b5c` = 0..5 into `DAT_00908564` | `3b`..`1000b` (`008a57a4:17-22`; `008a60e0:3010-3030`) |
| speed | `0x2bc0..0x2bc9` (11200..11209) | `id-0x2bc0` = 0..9 into `DAT_00908565/66/67` | `30b`..`150b` (`008a5a78:131-425`; `008a60e0:3054-3162`) |
| team | `12000..12003` | `id-12000+1` = 1..4 into record `+11` | `1c`, `2c`, `3c`, `4c` (`008a5ed4:95-209`; `008a60e0:3186-3225`) |
| key rebind | 70000 label only | no value id | `press_a_key` (`008a4914:74-98`) |

All option rows are layer `2`, clickable (`+0x30 = 1`), scale `1.0`
(`008a5534:17-22`, `008a57a4:107-281`, `008a5a78:131-425`,
`008a5ed4:95-209`, `008a4a04:212-1009`, `008a60e0:2248-2340`). The
`press_a_key` label is layer `2`, scale `1.0`, but **not** clickable
(`008a4914:74-98`).

### 4. Modal open/close

Opening any popup sets menu mode `2` and stores the trigger id in
`*(DAT_009054b0+0x14)`:

```c
// 008a5534_FUN_008a5534.c:14-15 (same in the other builders)
*(undefined4 *)(DAT_009054b0 + 0x10) = 2;
*(undefined4 *)(DAT_009054b0 + 0x14) = DAT_009054b4;
```

In mode `2`, `FUN_0089f130` only hit-tests items with `+0x34 == 2`, so the
normal setup rows are inert while a popup is open
(`0089f130:37-38`).

Closing a popup:

* cancel (click on empty space, id `0`): `FUN_0089498c(menu)` removes every
  layer-2 item (`0089498c_FUN_0089498c.c:17-20`), then mode `1`, state `0x2a`
  (`008a60e0:2550-2555`, `2639-2644`, `3048-3053`, etc.).
* choose a value: write cfg, rebuild the whole setup with `FUN_008a2b20`
  (which clears the menu first), mode `1`, state `0x2a`, save, click sound
  (`008a60e0:2616-2621`, `2745-2750`, `3025-3030`, etc.).
* The start-position popup additionally frees its preview scene on both cancel
  and choose (`008a60e0:2958-2961`, `2979-2981`).

The non-key popups (states `0x2b`, `0x2c`, `0x30..0x35`) have one more close
path: if `DAT_009053bf == 1` and VK `0x1b` is not currently held, they rebuild
the setup, set mode 1 and state `0x2a`, without saving. Example from `0x2c`:

```c
// 008a60e0_FUN_008a60e0.c:2753-2761
if (DAT_009053bf == '\x01') {
  bVar11 = FUN_0085dd8c(*(int *)(*(int *)(DAT_008c87b4 + 0x308) + 0x44),0x1b);
  if (!bVar11) {
    FUN_008a2b20(CONCAT31(extraout_var_00,bVar11),extraout_EDX_x00119,extraout_ECX_x00165,
                 (int)register0x00000010 + -4);
    *(undefined4 *)(DAT_009054b0 + 0x10) = 1;
    DAT_00908d80 = 0;
    DAT_00905354 = 0x2a;
  }
}
```

The same read is at `008a60e0:2624`, `2986`, `3033`, `3077`, `3121`, `3165`,
`3228`. The state `0x30` version also frees the preview scene
(`008a60e0:2994-2996`). The key-rebind states `0x2d/0x2e/0x2f` do **not** have
this check (§5). No write to `DAT_009053bf` appears in the decompiled export;
see *Open questions*.

### 5. Key rebinding (`0x2d`, `0x2e`, `0x2f`)

The modal is `FUN_008a4914`: an `"empty"` panel at `(mouseX-69, mouseY+18)`,
138×48, plus a `press_a_key` label at `(mouseX-53, mouseY+32)` with id 70000
(`008a4914:32-98`). The label is not clickable.

Every frame, before the key check, the label's scale is driven by elapsed time:

```c
// 008a60e0_FUN_008a60e0.c:2765-2769
fVar12 = ((float10)(double)CONCAT44(_DAT_0090535c,_DAT_00905358) -
         (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) * (float10)_DAT_008aa8a4;
FUN_00802b44();
FUN_00894c2c(DAT_009054b0,70000,extraout_ECX_x00166,
             (double)(_DAT_008aa9c8 * fVar12 + (float10)_DAT_008aa9d4));
```

`_DAT_008aa8a4` is f32 `4.0`, `_DAT_008aa9c8` is ext80 `0.03`,
`_DAT_008aa9d4` is f32 `1.0` (decoded below). The saved time is the time the
popup opened (`008a60e0:2361-2362`), so `fVar12` is negative and the label
shrinks as `1 - 0.12*t`. This is the literal original formula; see *Original
quirks*.

Key reading:

```c
// 008a60e0_FUN_008a60e0.c:2770-2777
bVar11 = FUN_0089f470();
uVar4 = CONCAT31(extraout_var_01,bVar11);
uVar15 = extraout_ECX_x00167;
uVar16 = extraout_EDX_x00120;
if ((bVar11) &&
   (uVar4 = FUN_0089f4c8(), uVar15 = extraout_ECX_x00168, uVar16 = extraout_EDX_x00121,
   (char)uVar4 != '\0')) {
  uVar5 = FUN_0089f518();
```

* `FUN_0089f470` counts the entries of `DAT_009053a4` that are non-zero and
  returns true only when exactly one is non-zero
  (`0089f470_FUN_0089f470.c:11-24`).
* `FUN_0089f4c8` returns true only when no key is currently down
  (`0089f4c8_FUN_0089f4c8.c:11-20`).
* `FUN_0089f518` returns the last non-zero index of `DAT_009053a4`
  (`0089f518_FUN_0089f518.c:10-25`).

`DAT_009053a4` is the previous frame's keyboard snapshot: `FUN_008af568`
refreshes it *after* `FUN_008a60e0` in the frame
(`00896c10_FUN_00896c10.c:30-32`; `008af568:46-57`). So the accepted key is
"exactly one key was down last frame, and nothing is down now" — a
press-then-release edge, not a key-down event. Holding a key does not bind it;
pressing two keys at once does not bind.

On accept:

```c
// 008a60e0_FUN_008a60e0.c:2796-2802
(&DAT_009084d4)[iVar6 * 4] = (char)uVar5;
FUN_008a2b20(uVar5,iVar6,uVar15,(int)register0x00000010 + -4);
*(undefined4 *)(DAT_009054b0 + 0x10) = 1;
DAT_00908d80 = 0;
DAT_00905354 = 0x2a;
FUN_008b9b5c();
uVar4 = FUN_008c0468((uint *)"key.mp3",0);
```

The slot is record `+8` for state `0x2d` (left), `+9` for `0x2e` (right),
`+10` for `0x2f` (fire) (`008a60e0:2796`, `2846`, `2896`).

Cancel: a click with id `0` closes without changing or saving
(`008a60e0:2807-2812`, `2857-2862`, `2907-2912`). The key check runs before the
click check, so a key press+release wins over a simultaneous click.

Escape in the key states: unlike the non-key popups described in §4, the
key-rebind states `0x2d/0x2e/0x2f` do **not** check `DAT_009053bf` at all. Their
only non-binding close is a click with id `0`. Escape is treated like any other
key: pressing and releasing VK `0x1b` binds it and closes the modal through the
normal accept path (`008a60e0:2770-2802`, `2840-2852`, `2890-2902`).

Key name rendering: `FUN_0089f3e8` searches the `keys.dat` table
(`DAT_00908570` byte code, `DAT_00908574` name pointer, stride 8) and copies the
name; if not found it uses `"f12"` (`0089f3e8_FUN_0089f3e8.c:14-36`; fallback
string at `0x89f46c`). The lookup returns the **first** matching code in file
order. The shipped `keys.dat` contains duplicate code 39: `kright` (entry 60)
comes before `apostrof` (entry 67), so a cfg right key of `0x27` displays
`kright` (`assets/original/dat/keys.dat`; `0089f3e8:14-26`). The resulting name
is passed as the menu material name in `FUN_008a2b20:331/362/393`. `keys.dat`
itself is loaded once at startup by `FUN_008b996c`
(`008b996c_FUN_008b996c.c:23-56`); rebinding does not rewrite `keys.dat`, it
only writes the key code into `wurmiemania.cfg`.

### 6. Start-position selector and its 64×64 preview

The popup is created by `FUN_008a5534` (`008a5534:14-29`):

* panel `"empty"` at `(206,341)`, 260×128, id 60000, layer 2
  (`008a5534:16`).
* six rows at x 222, y 357/373/389/405/421/438, ids
  `0x2a94..0x2a99`, materials `into_the_middle`, `away_from_the_middle`,
  `circle`, `proportional_random`, `random`, `race` (`008a5534:17-22`).
* a separate 64×64 GLScene object `DAT_00908d84`:
  * created via the same scene-object factory used for menu labels
    (`008a5534:23`; compare `0089468c:48-50`),
  * material library = `*(DAT_008c87b4 + 0x32c)`, the form's material-library
    pointer at the same `+0x32c` offset used by the menu-label path
    (`008a5534:24`; compare `0089468c:52`),
  * X scale = Y scale = `64.0` (`008a5534:25-26`),
  * position index 0 = `0x43f80000` = **496.0**, index 1 = `0x43a50000` =
    **330.0** (`008a5534:27-28`),
  * visible = `1` (`008a5534:29`).

`FUN_0086cdb8` writes `param_1[index+6]`; index 0 is X and index 1 is Y
(`0086cdb8_FUN_0086cdb8.c:6`). `FUN_00888cbc` sets the X scale and
`FUN_00888ce4` the Y scale (`00888cbc_FUN_00888cbc.c:6-8`;
`00888ce4_FUN_00888ce4.c:6-8`; the mapping is proved by `FUN_0089f130:50-58`,
which clamps X with item width and Y with item height). So the preview is a
64×64 quad centred at `(496,330)`, top-left `(464,298)`.

State `0x30` decides what is shown (`008a60e0:2914-2950`):

```c
// 008a60e0_FUN_008a60e0.c:2915-2921
FUN_0089f130(uVar3,param_2,param_3);
(**(code **)(*DAT_00908d84 + 0x3c))(DAT_00908d84,0);
cVar2 = FUN_0089f05c(0x2a94);
if (cVar2 != '\0') {
  FUN_0087783c(DAT_00908d84[0x24],(uint *)"into_the_middle_pic");
  (**(code **)(*DAT_00908d84 + 0x3c))(DAT_00908d84,1);
}
```

The same block repeats for `0x2a95` → `away_from_the_middle_pic`, `0x2a96` →
`circle_pic`, `0x2a97` → `proportional_random_pic`, `0x2a98` → `random_pic`,
`0x2a99` → `race_pic` (`008a60e0:2922-2950`). `FUN_0089f05c(id)` tests whether
the mouse is inside the hit box of that specific row, using the same
`x < mouseX < x + w*scale` test (`0089f05c:10-22`).

**The preview follows hover, not selection and not the current value.** The
object is hidden at the start of every frame, and shown only while one of the
six row hit boxes contains the mouse, with that row's `_pic` material. There is
no read of `DAT_0090855e` in state `0x30`; the current value is read only to
choose the value label in `FUN_008a2b20:967-985` and by the spawn algorithm in
`FUN_0089d998:27`. If the mouse is not over a row, the preview stays hidden.
If the mouse moves from one row to another, the preview switches to the newly
hovered row's picture; it does not wait for a click.

On close, the original calls `FUN_00803d80(..., DAT_00908d84, 1)` and then a
virtual call through the vtable slot at `*DAT_00908d84 - 4`, i.e. its
object-removal/free path (`008a60e0:2958-2961` cancel; `2979-2981` choose;
`2994-2996` Escape).

Original one-frame quirk: `FUN_008a5534` sets the newly created object visible
before state `0x30` runs (`008a5534:29`), so a frame could render it before the
first hover test hides it. The material name is not set in `FUN_008a5534`, so
that frame's appearance depends on the material library default. See *Open
questions*.

### 7. Entry, exit and cfg persistence

* Entry from the main menu: click `set_up` id `7` → `FUN_008b9ae4()` (load
  `wurmiemania.cfg`, 0xa4 bytes into `DAT_009084cc`), then `FUN_008a2b20`, then
  state `0x2a`, `FUN_008a295c` destroys the 81 main-menu scene objects, and
  `menuclick.mp3` (`008a60e0:2156-2163`; `008a295c_FUN_008a295c.c:9-21`).
* The load is unconditional, so any in-memory edits not already written are
  discarded on entry. In normal use every change is written immediately, so
  there are no unsaved edits. The same load also runs at FormCreate
  (`00895d90:379`) and at every round start (`008a60e0:464`), outside the setup
  screen.
* Every accepted change saves `wurmiemania.cfg` via `FUN_008b9b5c`
  (`008a60e0:2194`, `2207`, `2390`, `2402`, `2420`, `2432`, `2446`, `2461`,
  `2473`, `2485`, `2498`, `2511`, `2620`, `2749`, `2801`, `2851`, `2901`,
  `2982`, `3029`, `3073`, `3117`, `3161`, `3224`). There is no separate
  "apply" step.
* Back (`id 1`) saves again and switches to state `0x28`
  (`008a60e0:2211-2217`). It also sets `DAT_0092d198=1`; state `0x28` uses that
  to avoid restarting the menu music (`008a60e0:1965-1969`).
* Cancel in a popup does **not** save and does not reload; it only removes the
  popup items. Escape-close of a **non-key** popup likewise rebuilds/returns
  without a save (`008a60e0:2624-2633`, `2753-2762`, `2986-2997`, etc.); the
  key-rebind states have no `DAT_009053bf` check.
* Escape in the main setup state `0x2a` is not handled at all; only the non-key
  popup states check `DAT_009053bf`. There is no Escape-to-main-menu path in the
  decompiled state `0x2a`.

## Constants

### Memory constants used here

| Address | Type | Value | Use |
|---|---|---|---|
| `0x8948b8` | f32 | `2.0` | menu label centre divisor (`0089468c:80`) |
| `0x894b84` | f32 | `2.0` | panel centre divisor (`00894a58:33-35`) |
| `0x42d40000` | f32 immediate | `106.0` | mania sub-object Y in setup (`008a2b20:111`) |
| `0x43a00000` | f32 immediate | `320.0` | mania sub-object X set by the main menu (`008a60e0:1948`) |
| `0x43100000` | f32 immediate | `144.0` | mania sub-object Y set by the main menu (`008a60e0:1949`) |
| `0x43f80000` | f32 immediate | `496.0` | preview X (`008a5534:27`) |
| `0x43a50000` | f32 immediate | `330.0` | preview Y (`008a5534:28`) |
| `0x89f3cc` | ext80 | `0.3` | hover scale rate (`0089f130:44`) |
| `0x89f3d8` | f32 | `1.0` | hover scale base (`0089f130:44`) |
| `0x89f3dc` | ext80 | `1.05` | hover max factor (`0089f130:50`) |
| `0x8aa8a4` | f32 | `4.0` | key-label time factor (`008a60e0:2766`) |
| `0x8aa9c8` | ext80 | `0.03` | key-label scale rate (`008a60e0:2769`) |
| `0x8aa9d4` | f32 | `1.0` | key-label base scale (`008a60e0:2769`) |
| `0x8a4400` | string | `off` | off material |
| `0x8a46ac` | string | `on` | on material |
| `0x8a43f4` | string | `c` | team material suffix (`008a2b20:174`) |
| `0x8a48ac` | string | `hide` | hide material |
| `0x8a489c` | string | `show` | show material |
| `0x8a47a0` | string | `race` | position 5 material |
| `0x8a47c4..0x8a47f4` | strings | `3b`, `10b`, `21b`, `50b`, `100b` | score-limit materials |
| `0x8a2aa4..0x8a2b18` | strings | `30b`..`150b` | speed materials (`FUN_008a29b8`) |
| `0x8a5a30..0x8a5a60` | strings | `3b`, `10b`, `21b`, `50b`, `100b` | score popup rows |
| `0x8a5e58..0x8a5ecc` | strings | `30b`..`150b` | speed popup rows |
| `0x8a60b8..0x8a60dc` | strings | `1c`, `2c`, `3c`, `4c` | team popup rows |
| `0x89f46c` | string | `f12` | missing-key-name fallback (`0089f3e8:35`) |

### Double scale immediates

| Bits | Value | Use |
|---|---|---|
| `0x3ff199999999999a` | `1.1` | headers, `back`, `leftright` |
| `0x3ff0000000000000` | `1.0` | value rows, popup rows, panels |
| `0x3feccccccccccccd` | `0.9` | colour swatches |

Little-endian halves are passed as `(low, high)`; e.g. `0x9999999a` +
`0x3ff19999` = `1.1` (`008a2b20:113`).

## Original quirks

1. **Player-kind popup row order.** `human` is drawn at `+0x4a` and `off` at
   `+0x5a`, i.e. `human` is 16 px above `off`, while the stored values are
   off=1, human=2 (`008a60e0:2266`, `2288`; `008a2b20:207-230`). The popup is
   not in value order.
2. **Inverted on/off sounds.** Turning a flag on plays `off.mp3`; turning it off
   plays `on.mp3` (`008a60e0:2186-2193`, `2465-2472`). This is the literal
   code, not a naming assumption.
3. **`positions` off is labelled `surprise`.** The other four flags show
   `hide` when 0; `positions` shows `surprise` (`008a2b20:1069-1076`).
4. **Key accept requires press+release.** It combines last frame's snapshot
   (`FUN_0089f470`) with the current keyboard state (`FUN_0089f4c8`), so a held
   key never binds (`008a60e0:2770-2777`).
5. **Missing key name shows `f12`.** If a key code is absent from `keys.dat`,
   `FUN_0089f3e8` copies `f12` (`0089f3e8:34-36`).
6. **`press_a_key` label shrinks.** The scale is `1 + 0.03*((t_open - t)*4)` =
   `1 - 0.12*(t - t_open)`, not a pulse; it reaches 0 after about 8.3 time
   units on the `DAT_008c8a4c`/`DAT_008c8a50` clock and then goes negative
   (`008a60e0:2765-2769`).
7. **Job code 21 is not produced by the UI.** The last picker row writes
   `0xff` for `w_random` (`008a60e0:2675-2694`, `2724-2742`), while the
   renderer's switch has no case 21 (`008a2b20:424-937`). A hand-edited cfg
   could still contain 21, which would render blank.
8. **Type 0 and job 0 render nothing — and have no hit box.** `FUN_008a2b20`
   only adds labels for kinds 1..4 and jobs 1..20/0xff; a zeroed record shows
   blank cells (`008a2b20:206-302`, `424-937`). Because no item is created,
   those cells are not clickable: a player with job 0 cannot open the job
   picker by clicking the blank job cell (the bulk `job` header, id 199, still
   works).
9. **Preview is hover-only.** Unlike a normal "selected value" preview, it is
   hidden whenever the mouse leaves the six rows and does not show the current
   `DAT_0090855e` value (`008a60e0:2916-2950`).
10. **Popups are not clamped.** All cursor-relative panels use raw
    `mouseX/mouseY` offsets; there is no clamp call in the builders (e.g.
    `008a57a4:105-106`, `008a5a78:129-130`).
11. **Duplicate key code 39.** The shipped `keys.dat` has `kright` before
    `apostrof` for code 39 (`0x27`). `FUN_0089f3e8` returns the first match, so
    the setup screen displays `kright` for a right key of `0x27`, not
    `apostrof`.

## Open questions

1. **How is `DAT_009053bf` set?** It is read by the non-key popup states
   (`008a60e0:2624`, `2753`, `2986`, `3033`, `3077`, `3121`, `3165`, `3228`;
   not by the key states `0x2d/0x2e/0x2f`) but no write appears in the
   decompiled export. A live capture or the missing keyboard-event handler is
   needed to know whether Escape sets it on key-down or key-up.
2. **Exact material pixel sizes.** The hit box uses `+0x18/+0x1c`, filled from
   the material table by `FUN_008945d0`; the table itself is runtime data
   (`PTR_DAT_008c3f48`). The exact pixel widths/heights of every label cannot be
   recovered from the executable alone; they need `menu_items.dat`/the live
   material library.
3. **Initial preview frame.** `FUN_008a5534` sets the preview visible without
   assigning a material name (`008a5534:29`). What material is displayed for
   the one frame before state `0x30` hides it depends on the material library's
   default; a live capture is needed.
4. **Player record bytes `+2..+7`.** The setup code never reads or writes them;
   their meaning (score/flags/etc.) belongs to `05_playfield_and_worms.md` or
   `11_round_and_match_flow.md`.
5. **`empty` panel appearance.** The code only names the material `empty`; it
   contains no border/colour constants. A cyan border is plausible (the port
   comment at `game/src/ui.rs:1001` claims live verification) but is not
   evidenced by this decompilation.
6. **Team materials `1c..4c`.** The code proves the names and the 1..4 values,
   but not what the textures depict (team colours, numbers, or icons).
7. **Coordinate space.** `FUN_0089f130` compares the stored integer x/y directly
   with `DAT_009054bc`/`DAT_009054c0`; there is no scaling or conversion in the
   hit test (`0089f130:29-36`). The exact client/viewer size and whether it is
   1:1 with this 2-D layout need the DFM or a live capture. The port's
   640×480 logical frame and mouse scaling (`game/src/app.rs:1175-1181`) are a
   port-level assumption, not something this function proves.

## Port impact

Current implementation: `game/src/ui.rs` (`SetupScreen`, `Modal`,
`label_scaled_from_centre`) and `game/src/app.rs` (`tick_setup`). Do **not**
edit as part of this document; the following are the places where the current
port is a guess or contradicts the decompiled code. Accepted deviations should
be recorded in `15_deviations.md` with a reason and owner.

Confirmed-correct geometry in the port:

* `START_PANEL = (206,341,260,128)` and the six row Y values
  (`game/src/ui.rs:974-977`) match `008a5534:16-22`.
* `GAMES_PANEL_W/H = 76/124`, `SPEED_PANEL_W/H = 68/188`,
  `TEAM_PANEL_W/H = 48/92`, `JOB_PANEL_W/H = 188/368`
  (`game/src/ui.rs:960-992`) match the original panel sizes.
* Cursor anchors for score (`mouse_x-38, mouse_y-46`) and speed
  (`mouse_x-34, mouse_y-62`) match (`game/src/ui.rs:1060`, `1090`).
* Key-rebind panel `138×48` at `(mouseX-69, mouseY+18)` and label at
  `(mouseX-53, mouseY+32)` (`game/src/ui.rs:969-972`, `1036-1042`) match
  `008a4914:35-98` (width is the `0x8a` argument, height the `0x30` argument).
* Player-kind panel `122×94` at `(132, 58+16p)` with rows at `+16` and the
  original human/off/cpuiq0/cpuiq10 order (`008a60e0:2221-2334`).
* Team panel `(mouseX-24, mouseY-62)` with rows at `(mouseX-8, mouseY-24+16k)`
  (`008a5ed4:75-119`).
* Job panel `x=440`, `y=-(mouseY/2)+58+16p`, first row `+16`
  (`008a4a04:154-249`).
* Popups use the raw cursor-relative position, without screen clamping, as in
  the original.
* The job popup's **content order** is a user-requested port deviation:
  `Job::MENU_ORDER` starts with Killer and ends with Random. The original order
  is in the table above; job ids/cfg encoding are unchanged
  (`15_deviations.md`).
* The port-only `Volume:` control sits at `(295,430)`, right of
  `Background Effect` and above `Music`, left of the original `LEFT RIGHT`
  glyphs.
* The cyan frame is inset to `(x+3, y+4, w-7, h-7)` of the panel quad,
  matching the visible frame measured in original captures. For example the
  player-kind quad `(132,58,122,94)` shows its frame at `(135,62,115,87)`, and
  the job quad `(440,6,188,368)` at `(443,10,181,361)`.

Fixed in the port (previously listed here):

1. **Preview fallback to the current value.** The start-position preview is now
   hidden when no row is hovered, matching `008a60e0:2916-2950`.
2. **Selection highlighting.** The yellow current-value tint was removed; only
   the hover scale changes (`0089f130:42-79`).
3. **Player-kind popup geometry/order.** Panel is `122×94` at
   `(132, 58+16p)`; rows start at `+16` and are ordered `human`, `off`,
   `cpuiq0`, `cpuiq10` (`008a60e0:2221`, `2266`, `2288`, `2311`, `2334`).
4. **Team popup X/Y.** Panel is `(mouseX-24, mouseY-62)`, rows are
   `(mouseX-8, mouseY-24+16k)` (`008a5ed4:75-119`).
5. **Job popup placement.** Panel x is 440 and y is
   `-(mouseY/2) + 58 + 16p`, using the original signed shift of the integer
   mouse Y (`008a4a04:154-211`).
6. **Job row top.** First row is 16 px below the panel top
   (`008a4a04:180-249`).
7. **Popup row top is not uniform.** Score/speed use 14, team uses 38, and
   player-kind/job/start use 16 (`008a5ed4:75-119`, `008a5534:16-22`,
   `008a4a04:180-205`, `008a60e0:2248`).
8. **Panels clamped.** Popups are no longer clamped to the 640×480 frame; the
   original places them at the raw cursor-relative coordinates.

Guesses / contradictions to fix later:

9. **Hit boxes and scales.** `game/src/ui.rs` uses guessed widths/heights
   and applies `1.1` to headers; the original uses material extents at `+0x18/
   +0x1c` and the per-item scale (`1.1` headers/`back`/`leftright`, `1.0`
   values and popup rows, `0.9` swatches) (`0089f130:29-36`,
   `008a2b20:113-316`, `008a2b20:941-1076`). The 14-player rows deliberately
   use `0.9` to fit the compressed pitch.
10. **Modal background/border/colour.** `game/src/ui.rs:1326-1327` draws a
    black rectangle and cyan border, and `game/src/ui.rs:1395` draws
    `press_a_key` in yellow. More generally the port tints label textures with
    `MENU_COLOR`/`WHITE`/`YELLOW`; the original sets a **material name** and
    lets the material supply the pixels (`0089468c:51-53`, `0087783c`). The
    decompiled original only sets the `empty` material and the `press_a_key`
    material (`008a5534:16`, `008a4914:75`); any border/colour must come from
    those materials.
11. **Rebind acceptance and Escape.** `game/src/app.rs:270-317` accepts the
    first pressed key and closes on Escape. The original requires press+release
    and exactly one key (`008a60e0:2770-2777`). The original key states have
    **no** `DAT_009053bf` Escape-cancel path; Escape is bindable like any other
    key, and the only non-binding cancel is a click with id `0`
    (`008a60e0:2807-2812`, `2857-2862`, `2907-2912`).
12. **Escape closes the whole setup screen.** `game/src/app.rs:319-323` saves
    and returns to the main menu. State `0x2a` has no `DAT_009053bf` check, so
    the original has no such path (`008a60e0:2180-2545`).
13. **Dead bulk arms filter active players.** `game/src/app.rs:346-360` filters
    `player.kind.is_active()`. `Modal::from_setup_hit` intercepts those hits
    first, and the reachable modal `All` path at `game/src/ui.rs:900-921`
    applies to all twelve records, which matches the original
    (`008a60e0:2588-2613`, `2697-2723`). The dead arms are a misleading guess,
    not a reachable difference.
14. **Dead direct-cycle arms.** `game/src/app.rs:362-370` cycles type/team/job.
    `Modal::from_setup_hit` intercepts those hits first, so the reachable path
    opens the modal, matching the original (`008a60e0:2218-2356`). The cycle
    arms are unreachable dead code, not a reachable difference.
15. **Logo placement.** `game/src/ui.rs:520-531` draws a 230×230 logo at
    `(205,-22)`. The original only sets the `mania` sub-object to Y 106.0, X
    remaining 320 from the menu (`008a2b20:111`; `008a60e0:1948-1949`), so the
    port's logo geometry is a guess.
16. **Toggle sounds are not inverted like the original.**
    `game/src/app.rs:1166-1168` plays `on.mp3` when a flag turns on and
    `off.mp3` when it turns off. The original's `off.mp3`/`on.mp3` choice is
    inverted (`008a60e0:2186-2193`, `2465-2472`). The five hide/show flags
    (`GameNumberFlag`, `GameTimeFlag`, `RealTimeFlag`, `ScoreFlag`,
    `PositionsFlag`) use `menuclick.mp3` in the port (`game/src/app.rs:400-419`)
    but `off.mp3`/`on.mp3` in the original (`008a60e0:2382-2389`,
    `2412-2419`, `2424-2431`, `2186-2193`, `2453-2460`).
17. **Zero values draw placeholder labels.** `PlayerKind::Empty` and `Job::None`
    both have a `label()` (`game/src/sim/settings.rs:42-49`, `130-132`), so the
    port draws `off` for kind 0 and `empty` for job 0. The original adds **no
    item at all** for kind 0 or job 0 (`008a2b20:206-302`, `424-937`), and also
    for kind >4. This only shows up with a zeroed or hand-edited cfg, but it is
    a real difference from the decompiled renderer.
18. **Missing key-name fallback.** The original uses `f12` for any key code
    absent from `keys.dat` (`0089f3e8:34-36`, string at `0x89f46c`). The port's
    `key_name` (`game/src/keymap.rs:235-253`) returns `vk{code}` or a
    punctuation name instead. The first-match behaviour itself matches
    (including `kright` for 39).

## Implementation checklist

### Screen construction

- [ ] Clear the menu list first (`FUN_0089496c`, `008a2b20:112`).
- [ ] Set the `mania` sub-object Y to `106.0`, X stays `320.0`
      (`008a2b20:111`, `008a60e0:1948-1949`).
- [ ] Add the fixed header row exactly as listed above (`008a2b20:113-120`):
      `back (574,454)`, `player (7,78)`, `team (84,78)`, `active (158,78)`,
      `left (256,78)`, `right (329,78)`, `fire (402,78)`, `job (476,78)`.
- [ ] Scale headers/back/leftright by `1.1`; values and popup rows by `1.0`;
      player swatches by `0.9`.
- [ ] Hover animation: hovered item grows by `(0.3*dt+1.0)` per frame, clamped
      to `1.05×` its base size; unhovered shrinks by `(1-0.3*dt)`, clamped to
      its base size. The hit box stays at the un-animated size
      (`0089f130:42-79`).

### Player rows (i = 0..11)

- [ ] number: `(26, 101+16i)`, id 0, not clickable, scale 1.0.
- [ ] team: `(84, 98+16i)`, material `format!("{}c", team)`, id `2000+i`,
      clickable, scale 1.0.
- [ ] kind: `(158, 98+16i)`, material one of `off/human/cpuiq0/cpuiq10`,
      id `100+i`, clickable, scale 1.0; for kind 0 omit the item entirely (no
      label, no hit box).
- [ ] swatch: `(7, 100+16i)`, material `cRRGGBB` from the 12-entry table,
      id 1 (not clickable), scale 0.9.
- [ ] left key: `(256, 98+16i)`, material = `keys.dat` name for record `+8`,
      id `300+i`, clickable.
- [ ] right key: `(329, 98+16i)`, record `+9`, id `400+i`, clickable.
- [ ] fire key: `(402, 98+16i)`, record `+10`, id `500+i`, clickable.
- [ ] job: `(476, 98+16i)`, material from the job table, id `200+i`,
      clickable; for job 0 omit the item entirely (no label, no hit box).

### Bottom controls

- [ ] Use the exact coordinates and ids from the bottom-controls table.
- [ ] `bonus`, `background_effect`, `sounds`, `music`, `speech`: 0=`off`,
      1=`on`.
- [ ] `speed`: 0=`accelerating`, 1=`constant`; accelerating shows
      `from`/`to` and ids 1300/1400 at `(320,329)`/`(448,329)`; constant shows
      id 1200 at `(222,329)`.
- [ ] `game_number`, `game_time`, `real_time`, `score`: 0=`hide`, 1=`show`.
- [ ] `positions`: 0=`surprise`, 1=`show`.
- [ ] `leftright`: 0=`leftright`, 1=`rightleft`.
- [ ] `starting_position` value at `(222,351)`, id 900.
- [ ] `score_limit` value at `(200,377)`, id 1100.

### Click handling

- [ ] `back` id 1: clear menu, save cfg, return to main menu, set the music
      restart-suppression flag.
- [ ] ids `99..111`: open player-kind popup; `99` targets all twelve records.
- [ ] ids `199..211`: open job popup; `199` targets all twelve records.
- [ ] ids `300..311`, `400..411`, `500..511`: open the key-rebind popup for
      left/right/fire.
- [ ] ids `700,800,900,1000..1009,1100,1200,1300,1400,2000..2011`: as in the
      click table.
- [ ] Every accepted value/flag change: rebuild the setup and save cfg
      immediately.
- [ ] No start button; return to the main menu to start a match.

### Popups

- [ ] Panel `empty`, layer 2, not clickable, id 60000.
- [ ] Starting position: panel `(206,341,260,128)`; rows `x=222`,
      `y=357,373,389,405,421,438`.
- [ ] Player kind: panel `(132, 58+16p, 122, 94)`; rows `x=148`, human
      `74+16p`, off `90+16p`, cpuiq0 `106+16p`, cpuiq10 `122+16p` (note the
      human/off swap; ids `0x2776/0x2775/0x2777/0x2778`).
- [ ] Job: panel `(440, -(mouseY/2)+58+16p, 188, 368)`; rows `x=456`,
      `y=-(mouseY/2)+74+16p+16k`, k=0..20.
- [ ] Score limit: panel `(mouseX-38, mouseY-46, 76, 124)`; rows
      `x=mouseX-22`, `y=mouseY-32+16k`, k=0..5.
- [ ] Speed: panel `(mouseX-34, mouseY-62, 68, 188)`; rows `x=mouseX-18`,
      `y=mouseY-48+16k`, k=0..9.
- [ ] Team: panel `(mouseX-24, mouseY-62, 48, 92)`; rows `x=mouseX-8`,
      `y=mouseY-24+16k`, k=0..3.
- [ ] Key rebind: panel `(mouseX-69, mouseY+18, 138, 48)`; label at
      `(mouseX-53, mouseY+32)`, id 70000.
- [ ] In mode 2 only layer-2 items are hit-testable.
- [ ] Click with id 0 = cancel; close by `FUN_0089498c` (remove layer-2 items)
      and mode 1.
- [ ] Choosing a value writes the cfg field, rebuilds, saves, returns to state
      `0x2a`.
- [ ] Start-position popup additionally creates a 64×64 preview at centre
      `(496,330)`; hide it every frame; show it only for the hovered row with
      the matching `_pic` material; free it on close.

### Key rebinding

- [ ] Panel `(mouseX-69, mouseY+18)`, 138×48; label `press_a_key` at
      `(mouseX-53, mouseY+32)`, id 70000, not clickable.
- [ ] Accept only when exactly one key was down last frame and none is down
      now; use the keycode from last frame.
- [ ] Store in record `+8/+9/+10` for left/right/fire.
- [ ] Rebuild, return to state `0x2a`, save cfg, play `key.mp3`.
- [ ] Click with id 0 cancels without saving.
- [ ] No `DAT_009053bf` Escape-cancel in the key states; Escape can be bound as
      the new key (press+release).
- [ ] Key name from `keys.dat`; fallback `f12`.

### Preview correctness (disputed point)

- [ ] Preview object: 64×64, centre `(496,330)`, top-left `(464,298)`.
- [ ] Materials: `into_the_middle_pic`, `away_from_the_middle_pic`,
      `circle_pic`, `proportional_random_pic`, `random_pic`, `race_pic`.
- [ ] Follow **hover only** over ids `0x2a94..0x2a99`; hide when no row is
      hovered; never use `DAT_0090855e` for the preview.
- [ ] Free the object on cancel, choose and Escape-close.
