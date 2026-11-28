# Playfield, worms, trails and branches

Source:

- `analysis/decomp/decomp2/00897ea8_FUN_00897ea8.c` — per-worm update (11 431 bytes)
- `analysis/decomp/decomp2/0089d998_FUN_0089d998.c` — round spawn placement
- `analysis/decomp/decomp2/0089e114_FUN_0089e114.c` — death / branch promotion
- `analysis/decomp/decomp2/0089e340_FUN_0089e340.c` — branch deactivation
- `analysis/decomp/decomp2/008a2354_FUN_008a2354.c` — per-round worm reset
- `analysis/decomp/decomp2/008af568_FUN_008af568.c` — input → control flags
- `analysis/decomp/decomp2/00897c84_FUN_00897c84.c` — AI “panic” assist

Constants were decoded with `python3 analysis/tools/pe.py ext80|f32|f64|i32`.
Where the C decompiler hides an x87 expression, the raw bytes were also
disassembled from the shipped `WurmieMania.exe`; the Ghidra VA is given in the
text. Line numbers are the current Ghidra export.

The 20 job cases inside `0x897ea8` are documented in `06_jobs.md`. This
document covers the *shared* code that runs for every worm and the two jobs
that create branch agents (8 and `0x0d`).

## Overview

`FUN_00897ea8(worm, unused, unused, dt_low, dt_high)` is called once per active
worm per game frame from `FUN_008a60e0`:

```c
// 008a60e0_FUN_008a60e0.c:903
iVar8 = FUN_00897ea8((&DAT_00905370)[uVar5],uVar3,iVar6,uVar15,uVar16);
```

`uVar15/uVar16` are `DAT_008c8a44/DAT_008c8a48`, the frame `dt` as an f64. The
function does, in this order:

1. clamp `dt`, load the global speed, apply the temporary speed bonus;
2. if the fire flag `+0x59` is set, run the job switch (`+0x70`);
3. run the three post-job blocks that must execute even when fire is released
   (job `0x10` reticle animation, job `0x11` repeller animation, job `0x12`
   radius);
4. apply remote-control suppression and the job `0x13` freeze;
5. turn the head, move the head one discrete step;
6. turn and move every active branch agent with the *same* speed and turn keys;
7. bounds test / teleport wrap;
8. five head collision probes;
9. paint the head trail from the previous head position to the new one;
10. for each active branch: bounds test, five collision probes, paint its trail.

The function body ends with the branch loop; there is no separate “move then
render” call inside it.

## Coordinate system and map

### Coordinates

- Worm positions are `double` world/pixel coordinates.
- The map is `608 x 408` cells: `0x260 x 0x198`.
- `x` grows to the right and `y` grows along `+sin(angle)`. The mapping from
  that pair to the 640x480 view is a rendering concern (`10_hud_and_rendering.md`);
  this document only proves `0° = +x` and `90° = +y`.
- Angles are stored in **degrees**. Movement converts with
  `π * angle / 180` (`_DAT_0089d5b0` is an 80-bit π, `_DAT_0089d5bc` is f32
  180.0). `0°` = `+x`, `90°` = `+y`.
- A cell index is `y * 0x260 + x`.
- Coordinate → cell conversion is `FUN_00802b54`, which is Delphi `Round`
  (`ROUND` / x87 round-to-nearest-even) to a signed 32-bit integer.

```c
// 00802b54_FUN_00802b54.c:5-9
local_8 = (undefined4)(longlong)ROUND(in_ST0);
return local_8;
```

The collision code clamps the rounded coordinate to `0..607` in x and `0..407`
in y before reading the map. The *bounds death* check is stricter: a head cell
must be in `1..606 x 1..406`.

### Map array

| Property | Value | Evidence |
|---|---|---|
| address | `0x008c8a54` | `(&DAT_008c8a54)[...]` everywhere |
| length | `0x3c900` bytes = 248 064 | `008a60e0_FUN_008a60e0.c:584-586` (`local_c != 0x3c900`) |
| width | `0x260` = 608 | index formula |
| height | `0x198` = 408 | index formula |
| index | `y * 0x260 + x` | `008be250_FUN_008be250.c:82-87`; `00897ea8_FUN_00897ea8.c:2619-2624` |
| empty | `0xFF` | `00897ea8_FUN_00897ea8.c:2689` (`!= -1`); `008a60e0_FUN_008a60e0.c:584` |
| player trail | `0x00..0x0B` = player index (`+0x48`) | trail writes cast `+0x48` to byte |
| xonix wall | `0x0C` | `008be250_FUN_008be250.c:94` |

Map clear at round start:

```c
// 008a60e0_FUN_008a60e0.c:579-586
do {
  uVar3 = local_c;
  if (0x3c8ff < local_c) {
    uVar3 = thunk_FUN_00802898(local_c);
  }
  (&DAT_008c8a54)[uVar3] = 0xff;
  local_c = local_c + 1;
} while (local_c != 0x3c900);
```

Xonix writes `0x0C`:

```c
// 008be250_FUN_008be250.c:94
(&DAT_008c8a54)[uVar4] = 0xc;
```

No other non-player value was found in the reviewed code. A port must treat
`12` as a solid wall, not as player 12.

## `TCerv` structure

`TCerv` is allocated as an array of 13 pointers in `FUN_00895d90`:

```c
// 00895d90_FUN_00895d90.c:186-194
uStack_c = 0;
do {
  piVar3 = FUN_00897058((int *)PTR_DAT_008950ac,'\x01',uVar4);
  uVar2 = uStack_c;
  if (0xc < uStack_c) { ... }
  (&DAT_00905370)[uVar2] = (int)piVar3;
  ...
} while (uStack_c != 0xd);
```

`0..11` are the player worms. `12` (`DAT_009053a0`) is allocated and given
white `0x00ffffff` together with the others:

```c
// 00895d90_FUN_00895d90.c:340-352
*(undefined4 *)(DAT_00905370 + 0x4c) = 0xff00;
...
*(undefined4 *)(DAT_009053a0 + 0x4c) = 0xffffff;
```

No gameplay loop in the reviewed code updates object 12; all loops use
`0..11`. Treat it as a dummy/unused slot unless later evidence appears.

### Instance size

`PTR_DAT_008950ac` points at `0x008950f8` (the Delphi VMT). The VMT’s
`vmtClassName` is at `-0x2c` and `vmtInstanceSize` at `-0x28`:

```
008950c8  00 00 00 00 0a 51 89 00 54 12 00 00 d0 10 80 00
                            ^ class name 0x89510a        ^ 0x1254
```

`0x89510a` points at the length-prefixed string `05 "TCerv"` at `0x89510c`.
Therefore:

**`sizeof(TCerv) = 0x1254` bytes (4692).**

The highest byte accessed in the reviewed code is `+0x1251`, which fits.

### Proven fields

All offsets are hexadecimal. “f64” means a pair of 4-byte halves that the
original loads/stores as a `double`; the two halves are contiguous.

#### Core / movement

| Offset | Type | Meaning | Evidence |
|---|---|---|---|
| `+0x00` | pointer | Delphi VMT | constructor `008972e8` |
| `+0x04` | byte | alive flag (`0` = dead) | `00897ea8:2941`, `0089e114:64` |
| `+0x08` | f64 | anchor/spawn x; also “previous head” after a reverser | `0089d998:261-262`; not updated by normal movement |
| `+0x10` | f64 | anchor/spawn y | `0089d998:263-264` |
| `+0x18` | f64 | secondary angle (degrees); spawn sets it to `+0x40 + 180`; job 5 swaps it with `+0x40` | `0089d998:265`; `00897ea8:383-403` |
| `+0x20` | f64 | previous head x (movement start, death sprite, trail sweep origin) | `00897ea8:2351-2358`, `3246-3249` |
| `+0x28` | f64 | previous head y | same |
| `+0x30` | f64 | new/current head x; collision and paint destination | `00897ea8:2465-2940` |
| `+0x38` | f64 | new/current head y | same |
| `+0x40` | f64 | movement heading (degrees) | `00897ea8:2333-2358` |
| `+0x48` | byte | player index `0..11`; also the byte value written into the map | `00897ea8:2496`, `2980` |
| `+0x4c` | dword | TColor / render colour | `00895d90:340-352` |
| `+0x54` | byte | turn-left key state | `008af568:180-187` |
| `+0x55` | byte | turn-right key state | `008af568:195-202` |
| `+0x56` | byte | human key code, left | `008af2a0` |
| `+0x57` | byte | human key code, right | `008af2a0` |
| `+0x58` | byte | human key code, fire | `008af2a0` |
| `+0x59` | byte | fire / job-active flag | `008af568:208-221` |
| `+0x60` | f64 | speed, pixels/second, reloaded from `DAT_00905368` every frame | `00897ea8:329-330` |
| `+0x68` | f64 | job charge/countdown, initialised to 81.0 | `0089d998:25-26`; decremented in job cases |
| `+0x70` | byte | job id `0..0x14` | `00897ea8:340` |
| `+0x71` | byte | controlling player id when remote-controlled | `008af568:279` |
| `+0x72` | byte | remote-controlled flag | `008af568:269`, `00897ea8:2319-2320` |

#### Branch agents (jobs 8 and 0x0d)

| Offset | Type | Meaning | Evidence |
|---|---|---|---|
| `+0x200..+0x204` | 5 × byte | branch active flags | `00897ea8:2365`, `3258`, `0089e340:9` |
| `+0x208 + i*8` | 5 × f64 | branch x | `00897ea8:2429-2442` |
| `+0x230 + i*8` | 5 × f64 | branch y | `00897ea8:2448-2461` |
| `+0x258 + i*8` | 5 × f64 | branch angle (degrees) | `00897ea8:2372-2390`, `0089e114:52` |
| `+0x280 + i*8` | 5 × f64 | branch previous x, used by the next paint sweep | `00897ea8:3696-3697` |
| `+0x2a8 + i*8` | 5 × f64 | branch previous y | `00897ea8:3707-3708` |
| `+0x2d0` | byte | “anchor branch (index 4) has already been created once”; reset at round start | `00897ea8:528`, `568`; `008a60e0:623` |

#### Job / effect fields touched by the shared path

These are listed only because `0x897ea8` writes/reads them; their full meaning
belongs to `06_jobs.md`, `07_weapons_and_effects.md`, etc.

| Offset | Type | Observed use |
|---|---|---|
| `+0x74` | pointer | fireball GL object (job 6) |
| `+0x78/+0x80` | f64 | fireball target x/y |
| `+0x88/+0x8c` | f64 | fireball saved aim |
| `+0x90` | byte | fireball launched latch |
| `+0x98/+0x9c` | dword | fireball animation counters |
| `+0xa0` | byte | fireball animation state |
| `+0xa4..+0xbc` | 7 × pointer | teleport-reticle animation sprites |
| `+0xc0..+0xf7` | 7 × f64 | teleport target x |
| `+0xf8..+0x12f` | 7 × f64 | teleport target y |
| `+0x130..+0x167` | 7 × f64 | saved gun/reticle angles |
| `+0x168..+0x16e` | 7 × byte | reticle frame visible |
| `+0x170` | f64 | next reticle frame time |
| `+0x179/+0x17a` | bytes | gun active / animation frame |
| `+0x17c..+0x188` | 4 × pointer | laser sprites |
| `+0x1d0` | byte | laser fired latch |
| `+0x1d8/+0x1dc` | dword | laser animation counters |
| `+0x1e0` | byte | laser animation state |
| `+0x1e4` | pointer | death sprite |
| `+0x1f8/+0x1fc` | dword | death animation counters |
| `+0x2d4 + i*4` | 65 × pointer | virus sprites (job 9/20) |
| `+0x3d8/+0x5e0` | 65 × f64 | virus target x/y |
| `+0x7e8` | 65 × byte | virus active |
| `+0x830/+0x834` | 65 × f64 | virus velocity/offset x/y |
| `+0xa38` | 65 × f64 | virus spawn timer |
| `+0xc40` | 65 × byte | virus state |
| `+0xc84/+0xd88` | 65 × int | virus random dx/dy |
| `+0xe8c` | 65 × byte | virus flag |
| `+0xed0` | pointer | job icon/overlay sprite |
| `+0xed4` | byte | job icon overlay state |
| `+0xed8` | pointer | rocket target sprite |
| `+0xee0..+0xeec` | f64 | saved head position for rocket/atom |
| `+0xef0/+0xef4/+0xef8` | dword | rocket/target counters |
| `+0xefc/+0xefd` | bytes | rocket latches |
| `+0xf00..+0xf1c` | f64 | rocket target |
| `+0xf20` | byte | atomic latched |
| `+0xf24` | int | shuffled spawn index used by `0x89d998` |
| `+0xf28` | byte | temporary speed bonus active |
| `+0xf30` | f64 | temporary speed bonus start time |
| `+0xf38` | f64 | temporary speed bonus factor |
| `+0xf40..+0xf45` | 6 × byte | stored AI control flags |
| `+0xf48/+0xf4c` | f64 | random timer base time |
| `+0xf50` | f64 | random timer |
| `+0xf58/+0xf5c` | f64 | second random timer base time |
| `+0xf60` | f64 | second random timer |
| `+0xf68/+0xf69/+0xf6a` | bytes | job/bonus latches |
| `+0xf80` | byte | cleared every frame; set by job 0x0c |
| `+0xf81..+0xf84` | bytes | bonus latches |
| `+0xfa0/+0xfa1/+0xfb8/+0xfd0` | bytes | bonus/effect latches |
| `+0x11f0` | pointer | teleporter reticle sprite |
| `+0x11f4` | byte | reticle visible |
| `+0x1200` | f64 | reticle timer |
| `+0x120c/+0x1210` | pointer | two per-worm HUD/mana sprites |
| `+0x1214/+0x1218` | pointer | repeller sprites |
| `+0x121c/+0x1220` | pointer | repeller materials |
| `+0x1224/+0x1228` | pointer | repeller meshes |
| `+0x1230/+0x1238` | f64 | repeller orbit angles |
| `+0x1240` | int | repeller state |
| `+0x1248` | f64 | repeller radius |
| `+0x1250/+0x1251` | bytes | bonus flags, reset by `0x8a2354` |

## `FUN_00897ea8`: exact algorithm

### 1. `dt` clamp

The frame delta arrives as the two dwords `param_4` (low) and `param_5` (high)
of a `double`. The clamp is a **maximum**, with a surprising replacement value:

```c
// 00897ea8_FUN_00897ea8.c:325-328
if (_DAT_0089d56c < (float10)(double)CONCAT44(param_5,param_4)) {
  param_4 = 0x47ae147b;
  param_5 = 0x3f847ae1;
}
```

- `_DAT_0089d56c` is an 80-bit `0.1`.
- `0x3f847ae147ae147b` is `double 0.01`.

So **if `dt > 0.1`, `dt` becomes `0.01`**, not `0.1`. A long frame (window
drag, breakpoint) therefore moves worms *less* than a normal frame. This is an
original quirk and must be reproduced (`worm::physics_dt`, applied by
`sim/mod.rs` before the job and worm updates; `Worm::update` takes the result).

### 2. Speed and temporary speed bonus

```c
// 00897ea8_FUN_00897ea8.c:329-336
*(undefined4 *)(param_1 + 0x60) = DAT_00905368;
*(undefined4 *)(param_1 + 100) = DAT_0090536c;
if ((*(char *)(param_1 + 0xf28) != '\0') &&
   (*(double *)(param_1 + 0x60) = *(double *)(param_1 + 0x60) * *(double *)(param_1 + 0xf38),
   (double)_DAT_0089d578 <
   (double)CONCAT44(DAT_008c8a50,DAT_008c8a4c) - *(double *)(param_1 + 0xf30))) {
  *(undefined1 *)(param_1 + 0xf28) = 0;
}
```

- `DAT_00905368` is the global pixels/second speed (`f64`), set from the
  selected speed setting at game-state entry (`008a60e0:868-881`) and to 50.0
  at round start (`008a60e0:568`).
- The bonus multiplies by `+0xf38` and expires after 5.0 s
  (`_DAT_0089d578` f32 5.0).

### 3. Job gate and timer

```c
// 00897ea8_FUN_00897ea8.c:337-340
*(undefined1 *)(param_1 + 0xf80) = 0;
uVar17 = (undefined3)(param_1 >> 8);
if (*(char *)(param_1 + 0x59) != '\0') {
  switch(*(undefined1 *)(param_1 + 0x70)) {
```

The whole job switch — timer decrement, effect spawn, job sounds — runs only
while `+0x59` is non-zero. Releasing fire pauses the job charge. Movement,
collision and branch agents continue.

`+0x68` starts at **81.0** (`0x40544000` in the high dword) from `0x89d998`.
The job cases decrement it; bonuses 0 and 3 add charge and bonus 4 drains it:

```c
// 0089f610_FUN_0089f610.c:209-214   (bonus type 0)
fVar9 = (float10)*(double *)((&DAT_00905370)[uVar4] + 0x68) + (float10)_DAT_008a0ca8;
*(double *)((&DAT_00905370)[uVar4] + 0x68) = (double)fVar9;

// 0089f610_FUN_0089f610.c:1114-1119 (bonus type 3)
fVar9 = (float10)*(double *)((&DAT_00905370)[uVar4] + 0x68) + (float10)_DAT_008a0d3c;
*(double *)((&DAT_00905370)[uVar4] + 0x68) = (double)fVar9;

// 0089f610_FUN_0089f610.c:1130-1145 (bonus type 4)
fVar9 = (float10)*(double *)((&DAT_00905370)[uVar4] + 0x68) - (float10)_DAT_008a0d3c;
*(double *)((&DAT_00905370)[uVar4] + 0x68) = (double)fVar9;
if (*(double *)((&DAT_00905370)[uVar4] + 0x68) < (double)_DAT_008a0d54) {
  *(undefined4 *)(iVar3 + 0x68) = 0;
  *(undefined4 *)(iVar3 + 0x6c) = 0x3ff00000;
}
```

`_DAT_008a0ca8 = 40.0`, `_DAT_008a0d3c = 80.0`, `_DAT_008a0d54 = 1.0`. The AI
assist `0x897c84` also drains 50.0 * `dt`. A job is one-shot **per charge
cycle**, not strictly once per round.

Timer arithmetic is inconsistent (see *Original quirks*): some cases multiply
by `dt`, many subtract a constant per frame. Job 8/`0x0d` subtract 40 per job
block, so a full 81.0 charge reaches the 1.0 threshold after only **two**
frames of holding fire (`81 → 41 → 1`). The common “expired” test is
`_DAT_0089d580 <= timer`, i.e. `timer >= 1.0`; the `else` sets `timer = 0.0`.

Job 2 additionally doubles speed while the timer is above 1.0:

```c
// 00897ea8_FUN_00897ea8.c:358-360
if ((double)_DAT_0089d580 < *(double *)(param_1 + 0x68)) {
  *(double *)(param_1 + 0x60) = *(double *)(param_1 + 0x60) * (double)_DAT_0089d588;
}
```

### 4. Post-job blocks

Outside the `+0x59` gate, `0x897ea8` still runs:

- job `0x10` reticle animation (lines 1881-1950);
- job `0x11` repeller orbit/clear circle (lines 1951-2229);
- job `0x12` (thicker) radius and disc (lines 2230-2318).

Those are job details (see `06_jobs.md`); only their map writes matter here:
the repeller code writes `0xFF` with multi-cell circles/squares, and job `0x12`
writes the player id into a disc behind the head (`00897ea8:2305`).

### 5. Remote-control suppression

```c
// 00897ea8_FUN_00897ea8.c:2319-2325
if ((*(char *)(param_1 + 0x72) != '\0') &&
   (*(char *)(param_1 + 0x71) != *(char *)(param_1 + 0x48))) {
  *(undefined4 *)(param_1 + 0x60) = 0;
  *(undefined4 *)(param_1 + 100) = 0;
  *(undefined1 *)(param_1 + 0x54) = 0;
  *(undefined1 *)(param_1 + 0x55) = 0;
}
```

A remote-controlled target whose controller is not itself has speed 0 and no
turn input for that frame. Its branches use the same zero speed and stop too.
The controller is stored in the victim’s `+0x71`; see `008af568:269-279`.

### 6. Job `0x13` freeze

```c
// 00897ea8_FUN_00897ea8.c:2326-2332
if (((*(char *)(param_1 + 0x70) == '\x13') && (*(char *)(param_1 + 0x59) != '\0')) &&
   ((double)_DAT_0089d580 < *(double *)(param_1 + 0x68))) {
  *(undefined4 *)(param_1 + 0x60) = 0;
  ...
  *(undefined1 *)(param_1 + 0x54) = 0;
  *(undefined1 *)(param_1 + 0x55) = 0;
}
```

Job `0x13` (19) stops the worm while fire is held and the charge is above 1.0.

### 7. Turn

```c
// 00897ea8_FUN_00897ea8.c:2333-2342
if (*(char *)(param_1 + 0x54) != '\0') {
  *(double *)(param_1 + 0x40) =
       (double)((float)*(double *)(param_1 + 0x40) -
               _DAT_0089d7bc * (float)(double)CONCAT44(param_5,param_4));
}
if (*(char *)(param_1 + 0x55) != '\0') {
  *(double *)(param_1 + 0x40) =
       (double)(_DAT_0089d7bc * (float)(double)CONCAT44(param_5,param_4) +
               (float)*(double *)(param_1 + 0x40));
}
```

`_DAT_0089d7bc` is f32 **400.0 deg/s**. The `(float)` casts in the Ghidra
output are an artefact: the disassembly (`0x89b5ea-0x89b61e`) is
`fld dword 400.0; fmul qword dt; fsubr/fadd qword heading; fstp qword`, i.e. the
heading stays a full double and the product is an exact extended temporary.

Left (`+0x54`) subtracts, right (`+0x55`) adds. Since `+y` is down, decreasing
the angle turns toward `-y` (counter-clockwise on screen).

Wrap is a single add/subtract, not a modulo:

```c
// 00897ea8_FUN_00897ea8.c:2343-2348
if (*(double *)(param_1 + 0x40) < (double)_DAT_0089d600) {   // < 0.0
  *(double *)(param_1 + 0x40) = *(double *)(param_1 + 0x40) + (double)_DAT_0089d7a8;
}
if ((double)_DAT_0089d7a8 < *(double *)(param_1 + 0x40)) {   // > 360.0
  *(double *)(param_1 + 0x40) = *(double *)(param_1 + 0x40) - (double)_DAT_0089d7a8;
}
```

`_DAT_0089d7a8` is f32 **360.0**. A turn larger than 360°/frame would still be
wrong, but `dt` and the 400°/s rate prevent that.

### 8. Move the head (one step, no sub-stepping)

```c
// 00897ea8_FUN_00897ea8.c:2349-2358
fVar19 = (_DAT_0089d5b0 * (float10)*(double *)(param_1 + 0x40)) / (float10)_DAT_0089d5bc;
FUN_00802b1c();                              // fcos
*(double *)(param_1 + 0x30) =
     (double)((float10)(double)CONCAT44(param_5,param_4) * (float10)*(double *)(param_1 + 0x60) *
              fVar19 + (float10)*(double *)(param_1 + 0x20));
fVar19 = (_DAT_0089d5b0 * (float10)*(double *)(param_1 + 0x40)) / (float10)_DAT_0089d5bc;
FUN_00802b44();                              // fsin
*(double *)(param_1 + 0x38) =
     (double)((float10)(double)CONCAT44(param_5,param_4) * (float10)*(double *)(param_1 + 0x60) *
              fVar19 + (float10)*(double *)(param_1 + 0x28));
```

Equivalently:

```
x_new = x_prev + dt * speed * cos(heading)
y_new = y_prev + dt * speed * sin(heading)
```

`FUN_00802b1c` is `fcos`, `FUN_00802b44` is `fsin`. There is no swept collision
and no movement sub-stepping; a fast frame can tunnel between probes. The base
is the previous head `+0x20/+0x28`, not `+0x30/+0x38` (disassembly
`0x89b67e-0x89b6c1`); the branches likewise add to their *current* position
`+0x208/+0x230` (`0x89b85b`, `0x89b8bd`).

### 9. Move and turn every branch

```c
// 00897ea8_FUN_00897ea8.c:2360-2464
if (*(char *)(param_1 + 0x200 + uVar12) != '\0') {
  if (*(char *)(param_1 + 0x54) != '\0') {
    ... *(double *)(param_1 + 600 + uVar12 * 8) - fVar19 ...
  }
  if (*(char *)(param_1 + 0x55) != '\0') {
    ... *(double *)(param_1 + 600 + uVar12 * 8) + fVar19 ...
  }
  ...
  fVar19 = (fVar19 * (float10)*(double *)(param_1 + 600 + uVar12 * 8)) / (float10)_DAT_0089d5bc;
  ...
  *(double *)(param_1 + 0x208 + uVar12 * 8) = ... + *(double *)(param_1 + 0x208 + uVar12 * 8);
  ...
}
```

`param_1 + 600` is **decimal 600 = 0x258**, i.e. `+0x258 + i*8`.

Each active branch:

1. angle `+0x258+i*8` -= `400*dt` if left, += if right;
2. wrap once to `< 0` / `> 360`;
3. position `+0x208+i*8`, `+0x230+i*8` += `dt * speed * (cos,sin)(branch angle)`.

The branch integrator uses the branch’s *current* position, not `+0x280`.
It copies the **player’s** turn keys and the **player’s** speed, including the
speed bonus. Branches are not autonomous in the original; they fly straight
unless the player turns.

### 10. Bounds test / teleport wrap

The head is converted with `FUN_00802b54` and tested against `1..606` and
`1..406`:

```c
// 00897ea8_FUN_00897ea8.c:2465-2543 (structure)
iVar16 = FUN_00802b54();
if (extraout_EDX_70 == 0) { if (iVar16 == 0) goto LAB_0089ba03; ... }
...
LAB_0089ba03:
  if (((*(char *)(param_1 + 0x70) != '\x04') || (*(char *)(param_1 + 0x59) == '\0')) ||
     (*(double *)(param_1 + 0x68) <= (double)_DAT_0089d580)) {
    FUN_0089e114(param_1);
    goto LAB_0089c8e5;
  }
```

So:

- `round(x) < 1` or `round(x) >= 0x25f (607)` or `round(y) < 1` or
  `round(y) >= 0x197 (407)` → out of bounds.
- If job `4` (teleporter), `+0x59` set and timer `> 1.0`: do **not** die; wrap.
- Otherwise: `FUN_0089e114(param_1)` and jump directly to the branch loop,
  **skipping the head trail paint for that frame**.

Teleport wrap:

```c
// 00897ea8_FUN_00897ea8.c:2549-2553
*(undefined4 *)(param_1 + 0x20) = 0;
*(undefined4 *)(param_1 + 0x24) = 0x4082e800;   // x = 605.0
*(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x20);
*(undefined4 *)(param_1 + 0x34) = *(undefined4 *)(param_1 + 0x24);
```

The four destinations are:

| condition | new position |
|---|---|
| `round(x) < 2` | `x = 605.0` |
| `round(x) >= 606` | `x = 2.0` |
| `round(y) < 2` | `y = 405.0` |
| `round(y) >= 406` | `y = 2.0` |

Both `+0x20` and `+0x30` are set, so the trail sweep does not draw a line
across the map. `teleport.mp3` is played for each axis that wraps.

### 11. Five head collision probes

The probe positions are easiest to read from the raw code because the
decompiler hides the x87 offsets. The constants are `3.0` (stored as the f64
pair `[ebp-0x18]/[ebp-0x14]`, `0x40080000` high dword) and `1.0`
(`_DAT_0089d580`).

```asm
; head look-ahead probe, Ghidra VA 0x89bb9a
89bb9c  mov DWORD PTR [ebp-0x18],eax        ; 3.0 low
89bb9f  mov DWORD PTR [ebp-0x14],0x40080000 ; 3.0 high
...
89bbac  fmul QWORD PTR [eax+0x40]           ; 3 * heading
89bbb2  fdiv DWORD PTR ds:0x89d5bc          ; /180
89bbb8  call 0x802b1c                       ; cos
89bbbd  fmul QWORD PTR [ebp-0x18]           ; *3
89bbc3  fld  QWORD PTR [eax+0x30]           ; x
89bbc6  fsub DWORD PTR ds:0x89d580          ; x - 1
89bbcc  faddp
...
89bbf9  call 0x802b54                       ; round
```

The five probes, in exact order:

| # | Probe point (rounded, then clamped to 0..607 / 0..407) | Kills when |
|---|---|---|
| 1 | `(x - 1 + 3·cos(heading), y - 1 + 3·sin(heading))` | cell **== own player id** |
| 2 | `(x, y)` | cell `!= 0xFF` **and** `!= own id` |
| 3 | `(x - 1, y)` | cell `!= 0xFF` **and** `!= own id` |
| 4 | `(x, y - 1)` | cell `!= 0xFF` **and** `!= own id` |
| 5 | `(x - 1, y - 1)` | cell `!= 0xFF` **and** `!= own id` |

The `-1` is applied **before** rounding. So the four “brush” points are
independently rounded, not a rounded 2x2 block.

Probe 1 is the only self-trail check. Own colour on the current 2x2 cells is
ignored, which is why a worm can stand still without dying. Any other player’s
trail, and any xonix cell `0x0C`, kills on probes 2-5. Probe 1 ignores other
colours and walls; it only reacts to own trail.

Death is checked with the job-1 “traveller” exception:

```c
// 00897ea8_FUN_00897ea8.c:2648-2651
if (((*(char *)(param_1 + 0x70) != '\x01') || (*(char *)(param_1 + 0x59) == '\0')) ||
   (*(double *)(param_1 + 0x68) <= (double)_DAT_0089d580)) {
  FUN_0089e114(param_1);
}
```

The same guard exists in all five probe blocks. It suppresses death for job 1
while fire is held and the timer is above 1.0.

**There is no early exit between probes.** Every lethal probe calls
`FUN_0089e114` again (`00897ea8:2646-2937`), and each call that finds no branch
plays `death.mp3` again, so running into a wall of another colour stacks up to
four death sounds (probes 2-5). For jobs 8/`0x0d` a promotion changes
`+0x30/+0x38`, which the following probes re-read, so a promoted head that is
still lethal promotes the next branch within the same frame, and the head paint
below still runs for the promoted head (it only checks `+0x04`). The port
counts the calls in `Worm::death_events`.

The probes do not check the other worms’ heads. There is **no head-to-head
collision** in `0x897ea8`; worms pass through each other. (Job-specific code,
e.g. the atomic job, has its own distance checks.)

Because probe 1 is only 3 px ahead, a very fast worm can pass a thin trail
between frames; the `-1` bias makes the effective probe slightly left/up.

### 12. Head trail paint

Only if `+0x04 != 0` (the head did not die this frame):

```c
// 00897ea8_FUN_00897ea8.c:2941-2944
if (*(char *)(param_1 + 4) != '\0') {
  dVar2 = *(double *)(param_1 + 0x30) - *(double *)(param_1 + 0x20);
  dVar3 = *(double *)(param_1 + 0x38) - *(double *)(param_1 + 0x28);
  if (SQRT(dVar2 * dVar2 + dVar3 * dVar3) <= (double)_DAT_0089d580) {
```

- If the distance is `<= 1.0`: one 2x2 stamp at `(x, y)`.
- If `> 1.0`: `n = round(2·distance) + 1` samples, `i = 0..n-1`,
  `t = i / (2·distance)`, point = `prev + (cur - prev)·t`.
  This is a **0.5 px** sweep.
- Every sample writes four cells, each rounded after subtracting 1 where
  applicable:

```
(round(x),   round(y))
(round(x-1), round(y))
(round(x),   round(y-1))
(round(x-1), round(y-1))
```

Each write is clamped to `0..607 / 0..407` and stores `(char)+0x48`.

```c
// 00897ea8_FUN_00897ea8.c:2980
(&DAT_008c8a54)[uVar13] = (char)uVar12;
```

After painting:

```c
// 00897ea8_FUN_00897ea8.c:3246-3249
*(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_1 + 0x30);
*(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_1 + 0x34);
*(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x38);
*(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0x3c);
```

The head brush is always 2x2; the thicker job (`0x12`) paints a separate disc
behind the head earlier in the same function (`06_jobs.md`).

### 13. Branch loop (`LAB_0089c8e5`)

This loop runs after the head paint, even if the head died on a collision
probe. For each `i = 0..4`:

```c
// 00897ea8_FUN_00897ea8.c:3258-3301
if (*(char *)(param_1 + 0x200 + uVar12) != '\0') {
  ...
  if (out_of_bounds) {
    if (job != 4 || !fire || timer <= 1.0) {
      FUN_0089e340(param_1,local_28);
      goto LAB_0089d555;                 // next branch, no paint
    }
  }
  ...
}
```

Bounds for a branch are the same `round(x) in 1..606`, `round(y) in 1..406`.
An out-of-bounds branch is simply deactivated (no death effect, no sound) and
skips its paint. A job-4 teleporter does **not** wrap branches; the branch
survives the bounds test and is clamped for the probes.

Then the same five probes, using the branch position and branch angle:

| # | Probe point | Kills branch when |
|---|---|---|
| 1 | `(bx - 1 + 3·cos(ba), by - 1 + 3·sin(ba))` | cell **== own id** |
| 2 | `(bx, by)` | cell `!= 0xFF` **and** `!= own id` |
| 3 | `(bx - 1, by)` | cell `!= 0xFF` **and** `!= own id` |
| 4 | `(bx, by - 1)` | cell `!= 0xFF` **and** `!= own id` |
| 5 | `(bx - 1, by - 1)` | cell `!= 0xFF` **and** `!= own id` |

```c
// 00897ea8_FUN_00897ea8.c:3328-3331
if (((&DAT_008c8a54)[uVar13] == *(char *)(param_1 + 0x48)) &&
   (((*(char *)(param_1 + 0x70) != '\x01' || (*(char *)(param_1 + 0x59) == '\0')) ||
    (*(double *)(param_1 + 0x68) <= (double)_DAT_0089d580)))) {
  FUN_0089e340(param_1,local_28);
}
```

and four copies of:

```c
// 00897ea8_FUN_00897ea8.c:3349-3364
if ((&DAT_008c8a54)[uVar13] != -1) {
  ...
  if (((&DAT_008c8a54)[uVar13] != *(char *)(param_1 + 0x48)) && ...) {
    FUN_0089e340(param_1,local_28);
  }
}
```

Key branch quirks:

- Own colour on the 2x2 cells is **ignored**; own colour on probe 1 is lethal.
  This means branches are born on the parent’s trail without dying, but a
  branch that crosses *any* own trail (including another branch’s) at its
  +3 px look-ahead dies.
- Another player’s trail or a xonix cell kills through probes 2-5.
- A branch deactivated by a probe **still paints its trail in that same
  frame**, because the paint block does not re-check the flag. Only an
  out-of-bounds deactivation skips the paint.
- Branch death is only `FUN_0089e340` (clear the flag). No sound, sprite, score
  or map clear.

Then, if the head is still alive, the branch paints its trail with the exact
same 2x2 / 0.5 px algorithm as the head:

```c
// 00897ea8_FUN_00897ea8.c:3469-3489
fVar19 = (float10)*(double *)(param_1 + 0x208 + uVar12 * 8);
fVar19 = fVar19 - (float10)*(double *)(param_1 + 0x280 + uVar12 * 8);
...
if ((float)SQRT(fVar19 * fVar19 + fVar20 * fVar20) <= _DAT_0089d580) {
```

If `distance <= 1.0`, one 2x2 stamp. Otherwise `n = round(2·dist) + 1` samples
along `+0x280/+0x2a8` → `+0x208/+0x230`, 0.5 px apart. Every sample writes the
four cells described above with the player id. Finally:

```c
// 00897ea8_FUN_00897ea8.c:3696-3708
*(undefined4 *)(uVar11 + 0x280 + uVar12 * 8) = *(undefined4 *)(param_1 + 0x208 + uVar13 * 8);
...
*(undefined4 *)(uVar11 + 0x2a8 + uVar12 * 8) = *(undefined4 *)(param_1 + 0x230 + uVar13 * 8);
```

## Branch creation: jobs 8 and `0x0d`

Both jobs create five agents in the `+0x200` arrays. They do it in the job
switch, **before** the movement and collision code of the same frame. The
trigger is: fire held (`+0x59`), timer `>= 1.0`, and no branch currently
active. With a full 81.0 charge and 40 subtracted per job block, that is the
second frame of holding fire. The charge stops draining while any branch is
alive.

### Job 8 (`Multiplier`)

First activation (`+0x2d0 == 0`) sets five flags, then the second block
(`+0x2d0 != 0`) always runs and overwrites branches 2 and 3. The final result
of the first activation is:

| i | position | angle |
|---|---|---|
| 0 | `head - 5·(cos H, sin H)` | `H + 60°` |
| 1 | `head - 5·(cos H, sin H)` | `H - 60°` |
| 2 | `head - 5·(cos H, sin H)` | `H + 120°` |
| 3 | `head - 5·(cos H, sin H)` | `H - 120°` |
| 4 | `(+0x08, +0x10)` = anchor/spawn point | `+0x18` (secondary angle) |

Evidence:

```c
// 00897ea8_FUN_00897ea8.c:509-527
fVar19 = (_DAT_0089d5b0 * (float10)*(double *)(param_1 + 0x40)) / (float10)_DAT_0089d5bc;
FUN_00802b1c();
*(double *)(param_1 + 0x208) =
     (double)((float10)*(double *)(param_1 + 0x30) - fVar19 * (float10)_DAT_0089d578);
...
*(double *)(param_1 + 600) = *(double *)(param_1 + 0x40) + (double)_DAT_0089d5fc;
```

```c
// 00897ea8_FUN_00897ea8.c:568-593  (second block, overwrites i=2,3)
if (*(char *)(param_1 + 0x2d0) != '\0') {
  *(undefined1 *)(param_1 + 0x202) = 1;
  ...  // head - 5*dir(H)
  *(double *)(param_1 + 0x268) = *(double *)(param_1 + 0x40) + (double)_DAT_0089d604;
  ...
  *(double *)(param_1 + 0x270) = *(double *)(param_1 + 0x40) - (double)_DAT_0089d604;
}
```

`_DAT_0089d578 = 5.0`, `_DAT_0089d5fc = 60.0`, `_DAT_0089d604 = 120.0`.

**All four front branches share exactly the same spawn position.** They differ
only by angle. This is an original quirk, not a decompiler artifact: both
blocks compute `head - 5*dir(+0x40)`, and the second block is unconditional
after `+0x2d0` becomes 1.

Branch 4 uses the anchor (`+0x08/+0x10`), which is the round spawn point, not
the previous head position. `+0x08/+0x10` are only updated by the job-5
reverser, never by normal movement.

On later activations, branches 0-3 are re-created at the current head with the
same ±60/±120 angles. Branch 4 is only created when `+0x2d0 == 0`, i.e. once
per round.

### Job `0x0d` (`Reproducer`)

| i | position | angle |
|---|---|---|
| 0 | `head - 25·dir(H + 90°)` | `H` |
| 1 | `head - 50·dir(H + 90°)` | `H` |
| 2 | `head - 25·dir(H - 90°)` | `H` |
| 3 | `head - 50·dir(H - 90°)` | `H` |
| 4 | `(+0x08, +0x10)` = anchor | `+0x18` |

Evidence:

```c
// 00897ea8_FUN_00897ea8.c:1295-1304
fVar19 = (_DAT_0089d5b0 * ((float10)*(double *)(param_1 + 0x40) + (float10)_DAT_0089d620))
         / (float10)_DAT_0089d5bc;
FUN_00802b1c();
*(double *)(param_1 + 0x208) =
     (double)((float10)*(double *)(param_1 + 0x30) - fVar19 * (float10)_DAT_0089d624);
...
```

`_DAT_0089d620 = 90.0`, `_DAT_0089d624 = 25.0`, `_DAT_0089d57c = 50.0`.

Branches 0 and 2 are 25 px to each side; 1 and 3 are 50 px to each side. All
four point along the head heading. Branch 4 again uses the anchor, only on the
first activation.

## Which head position is used where

This matters when a port adds effects or pickups.

| Consumer | Position used | Evidence |
|---|---|---|
| movement start | previous head `+0x20/+0x28` | `00897ea8:2351-2358` |
| head bounds / collision probes / trail paint destination | new head `+0x30/+0x38`, heading `+0x40` | `00897ea8:2465-3250` |
| head trail sweep | from `+0x20` to `+0x30` | `00897ea8:2941-2944` |
| death sprite | previous head `+0x20/+0x28` (+16, +56) | `0089e114:69-72` |
| job 8 / `0x0d` branch creation, b0-b3 | head at the start of the frame `+0x30/+0x38` | `00897ea8:509-593`, `1295-1391` |
| job 8 / `0x0d` branch creation, b4 | anchor `+0x08/+0x10` | same |
| branch movement | branch position `+0x208/+0x230` | `00897ea8:2429-2461` |
| branch collision | branch position `+0x208/+0x230`, angle `+0x258` | `00897ea8:3251-3709` |
| branch paint | from `+0x280/+0x2a8` to `+0x208/+0x230` | `00897ea8:3469-3708` |
| bonus pickup | new head `+0x30/+0x38` and branch positions `+0x208` | `008a1894:352-419` |
| rocket / atomic target | previous head `+0x20` plus saved `+0xee0` | `008b42cc:992` |
| branch promotion | branch position becomes both `+0x20` and `+0x30` | `0089e114:28-46` |

So effects that must trigger where the worm visibly is should use `+0x30`;
weapons that lock a target at the moment of firing often use `+0x20`. The
death sprite is deliberately one frame behind.

## Death, branch promotion and branch deactivation

### `FUN_0089e114`

Only jobs 8 and `0x0d` promote a branch. The function scans the five branch
flags from index 0 upward and takes the first active one:

```c
// 0089e114_FUN_0089e114.c:15-58
if ((*(char *)(param_1 + 0x70) == '\b') || (*(char *)(param_1 + 0x70) == '\r')) {
  ...
  if ((*(char *)(param_1 + 0x200 + uVar2) != '\0') && (!bVar1)) {
    bVar1 = true;
    *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_1 + 0x208 + uVar2 * 8);
    *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_1 + 0x20c + uVar2 * 8);
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x208 + uVar2 * 8);
    *(undefined4 *)(param_1 + 0x34) = *(undefined4 *)(param_1 + 0x20c + uVar2 * 8);
    *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x230 + uVar2 * 8);
    ...
    *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 600 + uVar2 * 8);
    ...
    *(undefined1 *)(param_1 + 0x200 + uVar2) = 0;
  }
}
```

Both previous (`+0x20/+0x28`) and current (`+0x30/+0x38`) heads are set to the
branch position; heading becomes the branch angle; the branch flag is cleared.
There is **no collision re-check** and no map change. The worm stays alive and
keeps its speed, job and timer. If the promoted position is still lethal, the
worm can die again on the next frame.

If no branch is active (or the job is not 8/0x0d):

```c
// 0089e114_FUN_0089e114.c:63-76
if (!bVar1) {
  *(undefined1 *)(param_1 + 4) = 0;
  (**(code **)(**(int **)(param_1 + 0x11f0) + 0x3c))(*(int **)(param_1 + 0x11f0),0);
  *(undefined1 *)(param_1 + 0x11f4) = 0;
  *(undefined1 *)(*(int *)(param_1 + 0x120c) + 0x78) = 1;
  *(undefined1 *)(*(int *)(param_1 + 0x1210) + 0x78) = 1;
  FUN_0086cdb8(*(int **)(*(int *)(param_1 + 0x1e4) + 0x44),0,...
               (int)((float)*(double *)(param_1 + 0x20) + _DAT_0089e324));
  FUN_0086cdb8(*(int **)(*(int *)(param_1 + 0x1e4) + 0x44),1,...
               (int)((float)*(double *)(param_1 + 0x28) + _DAT_0089e324 + _DAT_0089e328));
  (**(code **)(**(int **)(param_1 + 0x1e4) + 0x3c))(*(int **)(param_1 + 0x1e4),1);
  *(undefined4 *)(param_1 + 0x1f8) = 0;
  *(undefined4 *)(param_1 + 0x1fc) = 0;
  FUN_008c0674((uint *)"death.mp3");
}
```

Full death effects:

- `+0x04 = 0`.
- hide the reticle `+0x11f0`, clear `+0x11f4`;
- set `+0x78 = 1` on the two HUD sprites `+0x120c/+0x1210`;
- position the death sprite `+0x1e4` at **previous head**
  `(+0x20 + 16.0, +0x28 + 16.0 + 40.0)`; `_DAT_0089e324 = 16.0`,
  `_DAT_0089e328 = 40.0`;
- show it, reset animation counters;
- play `death.mp3`.

No map clearing, no score change, no branch cleanup. The trail stays in the
map. Callers include the bounds/probe sites in `0x897ea8`, weapon/effect code
in `0x8b42cc`, fireballs `0x8bd87c`, diggers `0x8bdd54`, bombs `0x8be488`, etc.

### `FUN_0089e340`

```c
// 0089e340_FUN_0089e340.c:6-10
if (4 < param_2) {
  param_2 = thunk_FUN_00802898(param_2);
}
*(undefined1 *)(param_1 + 0x200 + param_2) = 0;
```

Only clears the branch flag. No sound, sprite, map write or score.

## Spawn placement: `FUN_0089d998`

Called once per active player at round start (`008a60e0:829`). It sets the job
charge to 81.0:

```c
// 0089d998_FUN_0089d998.c:25-27
*(undefined4 *)(param_1 + 0x68) = 0;
*(undefined4 *)(param_1 + 0x6c) = 0x40544000;   // 81.0
switch(DAT_0090855e) {
```

`+0xf24` is the player’s shuffled spawn index (0-based), assigned before this
call. `FUN_008b9bd4()` returns the number of **enabled** players (`DAT_009084cc
!= 1`, where 1 = “off” in the setup screen).

### Mode 0

```c
// 0089d998_FUN_0089d998.c:28-49
iVar2 = FUN_008b9bd4();
fVar8 = (_DAT_0089e098 * (float10)*(int *)(param_1 + 0xf24) * (float10)_DAT_0089e0a4) /
        (float10)iVar2;
FUN_00802b1c();  // cos
*(double *)(param_1 + 8) = (double)(_DAT_0089e0a8 * fVar8 + (float10)_DAT_0089e0b4);
...
*(double *)(param_1 + 0x10) = (double)(_DAT_0089e0b8 * fVar8 + (float10)_DAT_0089e0c4);
FUN_0089d7c0();
*(double *)(param_1 + 0x18) = (double)in_ST0;
```

- angle `θ = 2π · f24 / count` (radians, no `/180` here);
- `x = 273.6·cos θ + 304.0`;
- `y = 183.6·sin θ + 204.0`;
- heading = `ArcTan2(y - 204, x - 304)`, wrapped to `[0,360)`.

The heading reference point is the same `(304, 204)` as the ellipse centre.
The raw push order at `0x89da5b-0x89da7b` is `304.0, 204.0, x, y`, and
`0089d7c0` computes `(y - 204)/(x - 304)`. Mode 0 therefore faces radially
outward, mode 1 faces inward (`+180°`), and mode 2 faces 90° to the radius.

### Mode 1

- `x = 60.8·cos θ + 304.0`
- `y = 40.8·sin θ + 204.0`
- heading = `ArcTan2(y - 204, x - 304) + 180°`, wrapped.

### Mode 2

- `x = 243.2·cos θ + 304.0`
- `y = 163.2·sin θ + 204.0`
- heading = `ArcTan2(y - 204, x - 304) + 90°`, wrapped.

### Mode 3: line / grid

```c
// 0089d998_FUN_0089d998.c:93-172
if (FUN_008b9bd4() == 3) {
  x = (f24 + 1) * 608 / 4.0;
  y = 204.0;
} else if (FUN_008b9bd4() == 2) {
  x = (f24 + 1) * 608 / 3.0;
  y = 204.0;
} else {
  cols = round(sqrt(count));
  rows = round(count / cols);
  if (count != cols*cols) rows += 1;
  x = ((f24 % rows) + 1) * 608 / (rows + 1);
  y = ((f24 / rows) + 1) * 408 / (cols + 1);
}
heading = rand(0x168);        // 0..359
```

Note the transpose: x uses `f24 % rows` and divides by `rows+1`, y uses
`f24 / rows` and divides by `cols+1`. With 3 players: x = 152, 304, 456,
y = 204. With 2: x = 202.67, 405.33, y = 204.

### Mode 4: random rejection

```c
// 0089d998_FUN_0089d998.c:184-226
do {
  x = rand(0x1fc) + 0x32;   // 50..557
  y = rand(0x134) + 0x32;   // 50..357
  ok = true;
  if (player_id != 0) {
    for (i = 0; i < player_id; i++) {
      if (worm[i].alive &&
          dist((x,y), (worm[i].+0x08, worm[i].+0x10)) < 100.0)
        ok = false;
    }
  }
} while (!ok);
heading = rand(0x168);
```

Only players with a lower index are checked, and the check uses their
`+0x08/+0x10` anchor, not their current position. `_DAT_0089e110 = 100.0`.

### Mode 5: left column

- `x = 16.0`
- `y = (f24 + 1) · 408 / (count + 1)`
- heading = 0.

All six modes place the anchor inside the map: mode 0-2 by the ellipse radii,
mode 3 by the grid divisors, mode 4 by rejection in `50..557 / 50..357`, and
mode 5 at `x = 16`. There is no explicit clamp after the switch.

### All modes: final step

```c
// 0089d998_FUN_0089d998.c:261-265
*(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_1 + 8);
*(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_1 + 0xc);
*(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x10);
*(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0x14);
*(double *)(param_1 + 0x18) = *(double *)(param_1 + 0x18) + (double)_DAT_0089e0e8;
```

`+0x40` already holds the computed heading (each case copies `+0x18` into
`+0x40` before the switch ends). Then `+0x18 += 180.0`. So after spawn:

- `+0x40` = movement heading;
- `+0x18` = heading + 180° (secondary/render/branch-anchor angle).

Spawn does **not** clear `+0x200..+0x204`, `+0x258..`, `+0x2d0` or `+0x70`.
It does set the job charge `+0x68` to 81.0. At round start the branch arrays and
job flags are cleared separately by `0x8a60e0`. If `DAT_0090855e` is outside
`0..5`, the switch has no default and the positions/angles are left untouched
(stale values).

## Per-round worm reset: `FUN_008a2354`

Called for each `0..11` at round start, *before* the map is cleared and before
`0x89d998` (`008a60e0:571`).

It resets:

```c
// 008a2354_FUN_008a2354.c:21-31
+0x1251 = 0;
+0x1250 = 0;
+0x11f4 = 0;
hide sprite +0x11f0;
```

```c
// 008a2354_FUN_008a2354.c:44-61
for (i = 0; i < 7; i++) {
  hide sprite (+0xa4 + i*4);
  +0x168 + i = 0;
}
+0x179 = 0;
```

```c
// 008a2354_FUN_008a2354.c:72-101
+0xf43 = 0; +0xf40 = 0; +0xf44 = 0;
+0xf41 = 0; +0xf45 = 0; +0xf42 = 0;
```

```c
// 008a2354_FUN_008a2354.c:103-127
+0xf48/+0xf4c = now;
+r1 = FUN_0080317c(FUN_00802b54());
+0xf50 = 5.0 / speed + r1 / 100.0;
+0xf58/+0xf5c = now;
+r2 = FUN_0080317c(FUN_00802b54());
+0xf60 = 5.0 / speed + r2 / 100.0;
```

(Constants `0x8a2730 = 5.0`, `0x8a272c = 100.0`; the exact value on the x87
stack when `FUN_00802b54` runs is not visible in the decompiler — see open
questions.)

```c
// 008a2354_FUN_008a2354.c:132-186
+0xf68 = 0; +0xf69 = 0; +0xf80 = 0;
+0xf6a = 0; +0xf81 = 0; +0xf82 = 0;
+0xf83 = 0; +0xf84 = 0;
+0xfa0 = 0; +0xfa1 = 0; +0xfb8 = 0; +0xfd0 = 0;
```

It does **not** reset `+0x200` branch flags, `+0x208/+0x230/+0x258/+0x280`,
`+0x2d0`, `+0x70`, or the core positions/angles. The map clear + branch clear
is the separate loop in `0x8a60e0:588-644`:

```c
// 008a60e0_FUN_008a60e0.c:588-644 (abridged)
+0x59 = 0; +0x90 = 0; +0x1d0 = 0; +0xefc = 0;
+0xf20 = 0; +0xf28 = 0; +0x2d0 = 0;
for (i = 0; i < 5; i++) +0x200 + i = 0;
```

## Input flags (`FUN_008af568`) and AI assist (`FUN_00897c84`)

`008af568` writes the three control flags:

```c
// 008af568_FUN_008af568.c:180-202
if (left key pressed and not consumed) +0x54 = 1; else +0x54 = 0;
if (right key pressed and not consumed) +0x55 = 1; else +0x55 = 0;
// 008af568_FUN_008af568.c:208-221
+0x59 = 0;
if (fire pressed and not consumed) {
  switch (+0x70) { ... case 1: +0x59 = 1; ... }
}
```

The remote-control fields are set at `008af568:269-279`:

```c
*(undefined1 *)((&DAT_00905370)[uVar4] + 0x72) = 1;   // target is controlled
*(char *)((&DAT_00905370)[uVar3] + 0x71) = (char)uVar4; // controller id
```

`FUN_00897c84(player, type)` is the AI panic assist. For type 1 or 4 it sets
`+0x59 = 1` and subtracts `50.0 * dt` from the charge; for type 5 it subtracts
10.0 without `dt`:

```c
// 00897c84_FUN_00897c84.c:12-38
*(undefined1 *)((&DAT_00905370)[param_1] + 0x59) = 1;
*(double *)(*(int *)(param_4 + -0xc) + 0x68) =
     (double)((float)*(double *)(*(int *)(param_4 + -0xc) + 0x68) -
             _DAT_00897e9c * (float)*(double *)(param_4 + 8));
if (... < _DAT_00897ea0) { timer = 0; }
```

`_DAT_00897e9c = 50.0`, `_DAT_00897ea0 = 1.0`, `_DAT_00897ea4 = 10.0`.

`0x897ea8` calls it only when the player type byte
`(&DAT_009084cc)[id*3*4] == 4`, for job 4 when out of bounds and for job 1
when the look-ahead hits own trail, and only when `+0x59` is currently 0. The
assist then raises `+0x59`, so the subsequent death check can be suppressed by
the job’s invulnerability window. If the charge is already at 1.0, the assist
does nothing and the worm dies.

## Constants

All addresses are Ghidra VAs. `f32` constants are loaded with `fld DWORD`
(and cast to `float10`); `ext80` are 10-byte x87 constants; `f64` are runtime
doubles.

| Address | Type | Value | Meaning / use |
|---|---|---|---|
| `0x0089d56c` | ext80 | 0.1 | `dt` clamp threshold |
| `0x0089d578` | f32 | 5.0 | speed-bonus lifetime; branch spawn distance; rocket offset |
| `0x0089d57c` | f32 | 50.0 | several job timers; reproducer wing distance |
| `0x0089d580` | f32 | 1.0 | “expired” threshold; 1 px paint threshold; probe `-1` |
| `0x0089d584` | f32 | 35.0 | job 2 timer |
| `0x0089d588` | f32 | 2.0 | job 2 speed multiplier; paint substep factor |
| `0x0089d58c` | f32 | 70.0 | job 3 timer |
| `0x0089d590` | f32 | 10.0 | job 5 timer; job 0x12 radius speed |
| `0x0089d5ac` | f32 | 20.0 | fireball/laser timers |
| `0x0089d5b0` | ext80 | π | degree→radian conversion |
| `0x0089d5bc` | f32 | 180.0 | degree→radian conversion |
| `0x0089d5c0` | f32 | 7.0 | muzzle offsets |
| `0x0089d5c4` | f32 | 16.0 | sprite/muzzle offset |
| `0x0089d5c8` | f32 | 40.0 | many timers / offsets; multiplier timer |
| `0x0089d5e4` | f32 | 9.0 | laser offsets |
| `0x0089d5fc` | f32 | 60.0 | multiplier branch ±angle offset |
| `0x0089d600` | f32 | 0.0 | angle lower bound; zero multiplier |
| `0x0089d604` | f32 | 120.0 | multiplier branch ±angle offset |
| `0x0089d620` | f32 | 90.0 | reproducer wing angle |
| `0x0089d624` | f32 | 25.0 | reproducer inner wing distance |
| `0x0089d628` | f32 | 80.0 | virus timer |
| `0x0089d62c` | f32 | 22.5 | virus ring angle step |
| `0x0089d630` | f32 | 24.0 | virus ring radius |
| `0x0089d634` | f32 | 100.0 | virus random timer divisor |
| `0x0089d638` | ext80 | 0.02 | virus random timer base |
| `0x0089d700` | f32 | 1000.0 | atomic pull strength |
| `0x0089d718` | f32 | 300.0 | rocket/repeller speed |
| `0x0089d758` | ext80 | 0.3 | erekcja repeat delay |
| `0x0089d78c` | f32 | 11.5 | gulomet cooldown |
| `0x0089d7a4` | f32 | 32.0 | virus ring radius |
| `0x0089d7a8` | f32 | 360.0 | angle wrap |
| `0x0089d7ac` | f32 | 320.0 | repeller orbit x radius |
| `0x0089d7b0` | f32 | 240.0 | repeller orbit y radius |
| `0x0089d7b4` | f32 | 4.0 | dissolve/clear half-size |
| `0x0089d7b8` | f32 | 6.0 | atomic kill radius |
| `0x0089d7bc` | f32 | 400.0 | turn rate, deg/s |
| `0x0089e098` | ext80 | π | spawn ring angle |
| `0x0089e0a4` | f32 | 2.0 | spawn ring `2π` factor |
| `0x0089e0a8` | ext80 | 273.6 | mode 0 x radius |
| `0x0089e0b4` | f32 | 304.0 | spawn x centre |
| `0x0089e0b8` | ext80 | 183.6 | mode 0 y radius |
| `0x0089e0c4` | f32 | 204.0 | spawn y centre |
| `0x0089e0c8` | f32 | 360.0 | spawn heading wrap |
| `0x0089e0cc` | f32 | 0.0 | spawn heading lower bound |
| `0x0089e0d0` | ext80 | 60.8 | mode 1 x radius |
| `0x0089e0dc` | ext80 | 40.8 | mode 1 y radius |
| `0x0089e0e8` | f32 | 180.0 | mode 1 heading offset; final `+0x18` flip |
| `0x0089e0ec` | ext80 | 243.2 | mode 2 x radius |
| `0x0089e0f8` | ext80 | 163.2 | mode 2 y radius |
| `0x0089e104` | f32 | 90.0 | mode 2 heading offset |
| `0x0089e108` | f32 | 4.0 | mode 3 3-player x divisor |
| `0x0089e10c` | f32 | 3.0 | mode 3 2-player x divisor |
| `0x0089e110` | f32 | 100.0 | mode 4 minimum distance |
| `0x0089e324` | f32 | 16.0 | death sprite x/y offset |
| `0x0089e328` | f32 | 40.0 | death sprite extra y offset |
| `0x00897e9c` | f32 | 50.0 | AI assist charge drain |
| `0x00897ea0` | f32 | 1.0 | AI assist threshold |
| `0x00897ea4` | f32 | 10.0 | AI assist type-5 drain |

Global values:

- `DAT_00905368` (f64): global speed in px/s, read into `+0x60` each frame.
- `DAT_008c8a54`: map bytes.
- `DAT_00905370`: 13-entry worm pointer array.
- `DAT_009084cc`: per-player 12-byte setup record; byte 0 is the player type
  (`1` = off, `2` = human, other = CPU). `FUN_008b9bd4` counts types != 1.
- `DAT_0090855e`: spawn-placement mode `0..5`.
- `DAT_008c8a4c/DAT_008c8a50`: current time as f64.

## Legacy-matching complexity in the port

Code that is more involved than a from-scratch design because the original's
behaviour forces it:

| Where | Why it is complicated | Simpler equivalent? |
|---|---|---|
| `Worm::update` probe loop, `Worm::hit`, `death_events` | The original calls the death routine once per lethal probe with no exit, re-reading the head after a promotion; the count drives stacked `death.mp3` plays. | No: breaking after the first hit changes the sound and the promotion chain. |
| `turned`, `step.mul_add(..)` in `Worm::update` | x87 keeps products in extended precision before one store to a double. A fused multiply-add is the closest f64 form. | Plain `a + b * c` is within 1 ulp and visually identical, but not bit-stable against the original. |
| `Worm::spawn_branches`, parallel `branch_*` arrays | Five fixed `TCerv` slots with the anchor branch created once per round, no clamping or reflection of seeds. | An array of `Branch` structs would be neater; it touches `ai`, `bonus`, `entities`, `jobs` and rendering, so it was left. |
| `sweep` / `stamp` | The trail is a 2x2 brush of four independently rounded cells (`-1` applied before rounding), stepped at 0.5 px with `n = round(2d) + 1`. | No: other brush/line algorithms light different cells on diagonals. |
| `probe_point` / `probe_lethal` | One probe reacts to own colour, four ignore it, each with its own rounding and the `0..607 / 0..407` clamp. | No. |
| `Worm::update` warper block | The wrap checks run every frame while fire is held, with destinations 605/2 and 405/2 and both position fields set. | No. |
| `physics_dt` | A long frame gets 0.01 s, not 0.1 s, in the worm/job update only. | No. |
| `BonusSystem::tick_speed_bonuses` | The original expires the speed bonus inside the worm update after applying the factor; the port does it right after. | Moving it into `Worm::update` needs the scene clock passed in. |
| `DelphiRng::range` | `Random(n)` always advances, even for `n == 0`, and multiplies unsigned. | No. |
| `Worm::auto_press`, `Worm::drain` | IQ10 travellers/warpers press fire on their own at the moment of death and pay a frame of cost with an extended-precision product. | No. |

## Original quirks

1. **Inverted `dt` clamp.** `dt > 0.1` becomes `0.01`, not `0.1`.
2. **No head-to-head collision.** Worms pass through each other; only map cells
   and job-specific distance checks kill.
3. **Own trail is safe on the head’s 2x2 cells.** Only the 3 px look-ahead
   probe reacts to own colour.
4. **Probe `-1` is applied before rounding.** The “2x2 brush” is four
   independently rounded points, not a rounded block.
5. **Branch 2x2 ignores own colour, but branch look-ahead kills on own
   colour.** A branch can be born on the parent’s trail, but dies if it later
   looks 3 px into any own trail.
6. **Job 8 branches 0-3 are stacked at the same position**
   (`head - 5·dir(heading)`), with angles `H+60, H-60, H+120, H-120`.
7. **Job 8/0x0d branch 4 spawns at the round anchor** `(+0x08,+0x10)`, not at
   the previous head. `+0x08/+0x10` are not updated by normal movement.
8. **Branch 4 is created only once per round** (`+0x2d0` latches).
9. **A branch killed by a collision probe still paints its trail that frame.**
   Only an out-of-bounds deactivation skips the paint.
10. **Out-of-bounds branch death is silent** (`0x89e340`), while head death has
    a sprite and sound.
11. **Branch promotion does not re-check collision.** A branch can promote the
    head into the same lethal spot and die again next frame.
12. **No movement sub-stepping.** Only trail painting interpolates. Collision
    probes are discrete.
13. **Job timers are mostly frame-based.** Cases 5-9, 11-16 and 20 subtract a
    constant per frame, not `constant*dt`; cases 1-4, 10, 17-19 use `dt`.
    Several timer updates also round through `float`.
14. **Job 5 (reverser) toggles every frame while the charge is above 1.0**:
    it swaps head/anchor and plays `reverser.mp3` each time the job block runs
    (8 frames from a full 81.0 charge, at 10 per frame), rather than once.
15. **Teleport wrap targets are 605/405, not 607/407**, and both `+0x20` and
    `+0x30` are set to the wrapped point to avoid a cross-map paint line.
16. **`+0x18` is `heading + 180°` at spawn**, while `+0x40` is the movement
    heading. Job 5 swaps them.
17. **Branches copy the player’s turn keys and speed.** They are not autonomous.
18. **`+0x59` gates all job timers.** Releasing fire freezes the charge.
19. **Death can be invoked several times in one frame** across the five probes
    (the code does not test `+0x04` before each probe and does not stop after a
    hit). For a non-branch job this can play `death.mp3` and reposition the
    death sprite up to five times. For job 8/0x0d the later probes are
    recomputed from the new `+0x30/+0x40`, so probe 1 can promote the first
    branch and probe 2 can promote the second if the promoted point/heading is
    still lethal, and so on. The port reproduces this (`Worm::death_events`,
    one `death.mp3` per call).

## Open questions

1. **`+0x18` vs `+0x40`.** `+0x40` is definitely movement heading. `+0x18` is
   set to the opposite at spawn and used by job 5 and by branch 4. Whether the
   renderer uses `+0x18` as a model-facing angle or as a second physics angle
   needs `10_hud_and_rendering.md` / a live capture.
2. **Object 12.** Allocated, given white colour, never updated in the reviewed
   loops. Its purpose (dummy, effect slot, or leftover) is unproven.
3. **Grid-mode `round(sqrt(n))` at `.5`.** `FUN_00802b54` is `fistp` under
   the default x87 control word, i.e. ties-to-even (the port uses
   `round_ties_even` everywhere). `sqrt(n)` is never exactly `k + 0.5` for
   integer `n`, so the grid is unaffected.
4. **`+0xf28/+0xf30/+0xf38`** (5 s speed factor) are written by the speed-bonus
   pickup (`08_bonuses.md`); the port expires the bonus in
   `BonusSystem::update` right after the worm update, the same frame the
   original clears it.
6. **Random timers in `0x8a2354`.** The decompiler does not show the value
   rounded by `FUN_00802b54` before `FUN_0080317c`; the `rand()/100` range is
   therefore not fully proven.
7. **`+0x2d0` name.** “Anchor branch already created” fits every use, but no
   symbol or string names it.

## Port impact

Relevant Rust modules:

- `game/src/sim/worm.rs`
  - `Worm::update` — speed, turn, move, bounds, head probes, paint;
    `physics_dt` is the `dt` replacement.
  - `Worm::update_branches` — branch bounds/probes/paint.
  - `Worm::spawn_branches`, `kill_or_promote`; free functions `turned`,
    `probe_point`, `probe_lethal`, `sweep`, `stamp`.
- `game/src/sim/jobs.rs`
  - `multiplier_branches`, `reproducer_branches`, branch seed creation.
- `game/src/sim/grid.rs` — map bytes, `EMPTY`, xonix value.
- `game/src/sim/bonus.rs` / `entities.rs` — code that reads `+0x30` for pickup
  or `+0x20` for weapon targeting.

The port follows the original in all of these; deliberate differences are in
`15_deviations.md`.

If the port reports “branch dies immediately”, compare it against the
*Original branch survival analysis* below. The most common original causes are
an out-of-bounds spawn (head within 5 px of an edge for job 8) or a 2x2 probe
landing on another player’s trail/xonix. The original does **not** die merely
because the branch spawns on the parent’s own 2x2 trail. A port that still has
`branch_grace > 0` cannot use the original to explain a first-frame death;
that is a separate port bug or a deliberate deviation.

## Implementation checklist

Exact order and constants for a parity implementation:

1. `dt = raw_dt; if dt > 0.1 { dt = 0.01; }`
2. `speed = global_speed; if speed_bonus_active { speed *= bonus_factor; }`
   and clear the bonus when `now - start > 5.0`.
3. If `fire` (`+0x59`): run the job switch, charge timer `+0x68` (initial 81.0),
   and job effects. Use the original `dt` vs per-frame split per job.
4. Run the post-job reticle/repeller/dissolve blocks.
5. If remote-controlled and controller != self: speed = 0, left = right = false.
6. If job == 0x13 and fire and timer > 1.0: speed = 0, left = right = false.
7. Turn: `heading ∓= 400.0 * dt`; wrap once by adding/subtracting 360.0.
8. Move head: `x = prev_x + dt*speed*cos(heading)`,
   `y = prev_y + dt*speed*sin(heading)`.
9. For each active branch: turn its angle by the same `±400*dt`, wrap once,
   then `branch_x += dt*speed*cos(branch_angle)` and same for y.
10. Bounds: `rx = Round(x)`, `ry = Round(y)`. Out if `rx < 1 || rx >= 607 ||
    ry < 1 || ry >= 407`. Job 4 + fire + timer > 1.0 wraps:
    `rx < 2 → x = 605`, `rx >= 606 → x = 2`, `ry < 2 → y = 405`,
    `ry >= 406 → y = 2`, and sets both prev and current. Otherwise call death
    and skip the head paint.
11. Five head probes in order, **without stopping after a hit**:
    `P0 = Round(x-1+3cos(H)), Round(y-1+3sin(H))` — own id kills.
    `P1..P4 = Round(x,y), Round(x-1,y), Round(x,y-1), Round(x-1,y-1)` —
    `cell != 0xFF && cell != own id` kills.
    Apply the job-1 invulnerability guard to every probe.
12. If alive (also right after a probe promotion; an out-of-bounds death or
    promotion skips steps 11-12): paint the head trail from `prev` to current with a 2x2 brush,
    0.5 px samples, then set `prev = current`.
13. For each active branch:
    - bounds: `Round(bx)` in `1..606`, `Round(by)` in `1..406`; on failure
      deactivate and skip paint (unless job-4 warp, which does not wrap
      branches);
    - five probes with the same formulas using branch angle;
    - deactivate on own id (P0) or other/wall (P1..P4);
    - paint the branch trail even if a probe just deactivated it, using
      `branch_prev → branch` and the same 2x2/0.5 px sweep;
    - set `branch_prev = branch`.
14. Return. The state machine calls this for each active worm, then runs the
    effects (`0x8b42cc`).

Map writes must use `(char)player_id` (0..11), `0xFF` for empty, `0x0C` for
xonix. Round with Delphi `Round` semantics.

## Original branch survival analysis

This section is a test oracle for the port.

### Definitions

- `H` = `+0x40` movement heading, degrees.
- `d(H) = (cos H, sin H)`.
- `head` = `(+0x30,+0x38)`. For branch *creation* this is the head at the
  start of the frame, before this frame’s turn/move; for collision it is the
  head after movement.
- `anchor` = `(+0x08,+0x10)`; normally the round spawn point.
- `branch_prev` = `(+0x280,+0x2a8)`.
- `probe0(b) = Round(bx - 1 + 3cos(ba), by - 1 + 3sin(ba))`.
- `probe1..4(b)` = the four independently rounded points
  `(bx,by), (bx-1,by), (bx,by-1), (bx-1,by-1)`.
- Own colour = `player_id` (0..11). Empty = `0xFF`. Xonix = `0x0C`.

### Exact spawn state

**Job 8, first activation:**

```
b0..b3.pos = head - 5*d(H)          // all four identical
b0.angle = H + 60
b1.angle = H - 60
b2.angle = H + 120
b3.angle = H - 120
b4.pos   = anchor
b4.angle = +0x18  (= H_spawn + 180 at round start)
```

`+0x2d0` becomes 1. On later activations b0..b3 are re-created the same way;
b4 is not re-created.

**Job 0x0d, first activation:**

```
b0.pos = head - 25*d(H+90),  angle H
b1.pos = head - 50*d(H+90),  angle H
b2.pos = head - 25*d(H-90),  angle H
b3.pos = head - 50*d(H-90),  angle H
b4.pos = anchor,             angle +0x18
```

`+0x2d0` becomes 1. On later activations b0..b3 are re-created; b4 is not.

### First-frame evaluation order

1. Spawn branches (positions/angles above, `prev = pos`).
2. Turn the head and move it one step.
3. Turn and move every active branch one step with the same speed/turn keys.
4. Head bounds, head probes, head paint.
5. Branch bounds, branch probes, branch paint.

The head trail is painted in step 4, **before** the branch probes in step 5.
So the current frame’s head segment *is* in the map when branches are tested.
It runs from the old head to the new head; job-8 branches spawn 5 px behind
the old head, so that fresh segment normally does not reach them unless the
worm moved backwards or more than 5 px in one frame. If the head died on a
probe, step 4 is skipped and the head does not paint at all.

### When a branch survives the first frame

A branch survives iff all of:

1. `Round(bx) in 1..606` and `Round(by) in 1..406`;
2. `map[probe0] != own_id`;
3. `map[probe1..4]` is `0xFF` or `own_id` at every point.

For job 8 b0..b3 in open field, straight motion, `v*dt` small:

- `b0..b3` sit ~5 px behind the head, i.e. on or just behind the parent’s
  previous trail.
- probes 1-4 see own colour and are ignored;
- probe0 is displaced by `3*d(H±60)` or `3*d(H±120)`, giving about 2.6 px of
  lateral clearance from a straight trail. With the 2x2 brush half-width of
  ~1 px (and the `-1` bias), this normally clears. They survive.
- b4 sits at the anchor. If the worm has moved away in a straight line, the
  anchor’s 2x2 is own colour (ignored) and probe0 looks 3 px in the
  *opposite* spawn direction, normally empty. It survives.

### When a branch dies immediately

- **Out of bounds:** head within 5 px of the left edge while heading right
  (`cos H > 0`), or within 5 px of the right edge while heading left, etc.
  For job 8, `head - 5*d(H)` can round to 0 or 607; the branch is deactivated
  before any probe and does not paint. b4 at the anchor may still survive.
- **2x2 on another colour/wall:** if `head - 5*d(H)` (job 8) or the ±90 wing
  point (job 0x0d) lands on another player’s trail or `0x0C` xonix, probes 1-4
  deactivate the branch at once.
- **Probe0 on own colour:** a sharp turn, a nearby own trail, or a branch whose
  angle was rotated by the player’s turn key can put the +3 px look-ahead on
  own colour. This is the only own-trail death. The anchor branch b4 is
  particularly exposed when the worm later crosses its own spawn area: its
  probe0 can land on the old trail.
- **Anchor branch b4 points backwards at spawn.** Its angle is `+0x18`, which
  is the round spawn heading + 180°. If the anchor is near an edge, b4 can
  immediately move out of the 1..606/1..406 area and be deactivated.
- **Stacked job-8 branches:** because b0..b3 share a position, they do not
  collide with each other via the 2x2 (own colour ignored). They can kill each
  other only through probe0 if their divergent +3 px points cross another
  branch’s freshly painted trail.

### Port test matrix

| Scenario | Original expected |
|---|---|
| Job 8, head at (300,200), H=0, open field, dt normal | b0..b3 same position (295,200), all active; b4 at anchor; none dies from own trail |
| Job 8, head at (4,200), H=0 (against the left edge, heading into it) | spawn x = -1 → b0..b3 out of bounds, deactivated; b4 at anchor survives |
| Job 8, head at (4,200), H=180 (against the left edge, heading away) | spawn x = 9 → in bounds; b0..b3 survive if no other trail |
| Job 8, head at (10,10), H=225 | spawn ≈ (13.5,13.5), in bounds; b0..b3 survive if no other trail |
| Job 8, head one cell from an enemy trail behind it | b0..b3 2x2 hits enemy colour → all four deactivate first frame |
| Job 13, head at (300,200), H=0 | b0=(300,175), b1=(300,150), b2=(300,225), b3=(300,250), all active, angles 0 |
| Job 13, head at (20,200), H=0 | b0/b1 at y=175/150, b2/b3 at y=225/250, all in bounds; no edge death |
| Any job, branch spawned on own trail | original survives the 2x2; a port that kills on own 2x2 is wrong |
| Head dies with an active branch | branch 0 (lowest index) becomes head; no death sound/sprite; collision not re-checked |
| Head dies with no branch | `+0x04=0`, death sprite at `(prev+16, prev+56)`, `death.mp3` |

A literal branch therefore “survives or dies” entirely by the **map cells under
its 2x2 and at its +3 px look-ahead**, plus the 1..606/1..406 bounds. It does
not die merely because it is near the head, and it does not die because it
touches its own trail with the 2x2. Any port behaviour that kills on own 2x2,
or that requires a grace period, is not reproducing the original.
