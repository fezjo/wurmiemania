# Entities: fireballs, diggers, xonix, bombs, viruses, death, reticle

Source: `analysis/decomp/decomp2/008bd87c_FUN_008bd87c.c` (bonus fireballs),
`008bdd54_FUN_008bdd54.c` (diggers), `008be250_FUN_008be250.c` (xonix),
`008be488_FUN_008be488.c` (bombs), `008b42cc_FUN_008b42cc.c` (viruses, death),
`008a2734_FUN_008a2734.c` (teleporter reticle),
`0089f610_FUN_0089f610.c` (bonus spawn side), `00895d90_FUN_00895d90.c`
(list creation), `008b240c_FUN_008b240c.c` (playfield map rendering).
Constants decoded with `analysis/tools/pe.py`; decompiler gaps checked with
`objdump -d`.

## Overview

Four of these are real Delphi `TList`s created once in `FormCreate`:

```c
// 00895d90_FUN_00895d90.c:150-153
DAT_0092d0d4 = FUN_00894904(...,'\x01',...);  // bonus fireballs
DAT_0092d0d8 = FUN_00894904(...,'\x01',...);  // bombs
DAT_0092d0dc = FUN_00894904(...,'\x01',...);  // diggers
DAT_0092d0e0 = FUN_00894904(...,'\x01',...);  // xonix
```

They are updated once per frame in that order (actually fireballs, diggers,
xonix, bombs: `008a60e0_FUN_008a60e0.c:967-971`). Each list node has the same
head layout:

| Node offset | Type | Meaning |
|---|---|---|
| `+0x00` | pointer | list owner/back link |
| `+0x04` | pointer | next node |
| `+0x38` | object* | sprite component |
| `+0x50` | uint | owner worm index (fireballs, diggers) |
| `+0x58` | double | timestamp low dword / seconds (`DAT_008c8a4c`) |
| `+0x5c` | double | timestamp high dword (`DAT_008c8a50`) |
| `+0x60` | uint | random animation frame |
| `+0x64` | byte | per-frame visit guard |
| `+0x68` | int | bomb phase (bombs only) |

Every updater first clears `+0x64` on all nodes, then processes only nodes
with `+0x64 == 0`, setting it to 1. This is a re-entrancy guard only; it has
no gameplay meaning.

The other entities are per-worm fields inside `DAT_00905370[i]`:

* viruses: `+0x2d4[65]` sprites, positions, flags (see §5),
* death sprite: `+0x1e4`,
* teleporter reticle: `+0x11f0`.

## Coordinate spaces

Three spaces appear in the code:

1. **Map space** – byte grid `DAT_008c8a54[y*608 + x]`, 608×408.
2. **Entity space** – worm position `+0x20/+0x28`, branch points `+0x208/+0x230`.
3. **Sprite space** – GLScene `Position` of a sprite object.

The projectiles and effects use the constant offset:

```
sprite = entity + (16, 56)        // _DAT_008b9798, _DAT_008b9798 + _DAT_008b9814
```

Exceptions, all verified below:

| Object | Sprite → entity offset |
|---|---|
| atomic cloud | `(16, 56 − 32)` = `(16, 24)` |
| xonix | `sprite.y` **is** the raw map row; x is raw map column |
| digger carve | uses `sprite − (16,56)` as entity |
| death rip | `(16,56)` |
| reticle | `(16,56)` |

Wherever a distance test is written as
`(worm.x − sprite.x) + 16` and `(worm.y − sprite.y) + 16 + 40`, it is a test
in entity space. Do not add the offsets twice.

## 1. Bonus fireballs (`FUN_008bd87c`, list `DAT_0092d0d4`)

### Struct

| Offset | Type | Meaning |
|---|---|---|
| `+0x38` | object* | sprite |
| `+0x40` | double | velocity x (unit vector component) |
| `+0x48` | double | velocity y (unit vector component) |
| `+0x50` | uint | owner worm index |
| `+0x58`/`+0x5c` | double | spawn time (not read by the updater) |

### Spawn

Bonus type 1 ("fire", `0089f610_FUN_0089f610.c:220-509` and `:594-875`)
creates fireballs at the caster's branch points. For each branch point it
picks another worm's branch point and stores a unit vector:

```c
// 0089f610_FUN_0089f610.c:750-753
*(double *)(node + 0x40) =
  (double)((fVar8 - branch_x_of_other) / distance);
...
// 0089f610_FUN_0089f610.c:828-831
*(double *)(node + 0x48) =
  (double)((fVar8 - branch_y_of_other) / distance);
```

The sprite is 16×16, material `fire_ball`, placed at
`(branch.x + 16, branch.y + 56)`, visible; owner is stored at `+0x50`
(`0089f610_FUN_0089f610.c:866-875`). The asset is 16×16, so no scaling.

### Per-frame update (`008bd87c_FUN_008bd87c.c:44-209`)

1. Move the sprite by the stored unit vector × **70 px/s**:

```c
// 008bd87c_FUN_008bd87c.c:47-54
FUN_0086cdb8(sprite, 0, ..., (int)(
  (node->dx * _DAT_008bdd30 * dt * FPS) / _DAT_008bdd34
  + sprite_x));
FUN_0086cdb8(sprite, 1, ..., (int)(
  (node->dy * _DAT_008bdd30 * dt * FPS) / _DAT_008bdd34
  + sprite_y));
```

   `_DAT_008bdd30 = 70.0`, `_DAT_008bdd34 = 50.0` → `70*dt` px per second.

2. Carve an 11×11 square in entity space:

```c
// disassembly of 008bd87c (x bounds; y analogous with +40)
flds 0x18(sprite_pos); fsubs 0x8bdd38 (16); fsubs 0x8bdd3c (5)   // entity.x - 5
flds 0x18(sprite_pos); fsubs 0x8bdd38 (16); fadds 0x8bdd3c (5)   // entity.x + 5
```

   i.e. map cells `[entity.x−5, entity.x+5] × [entity.y−5, entity.y+5]` are set
   to `0xff` (`008bd87c_FUN_008bd87c.c:77-98`); both bounds are rounded
   separately. (`0x8bdd3c` is 5.0, not 16.0.)

3. Kill worms within **7 px** of the entity (`_DAT_008bdd44 = 7.0`),
   excluding the owner (`+0x50 != worm index`), body and every branch point
   (`008bd87c_FUN_008bd87c.c:100-178`).

4. Set rotation to a **new random angle 0..359 every frame**:

```c
// 008bd87c_FUN_008bd87c.c:179-180
iVar6 = FUN_0080317c(0x168);            // random(360)
FUN_00888d0c(sprite, ..., (float)iVar6);
```

   `FUN_00888d0c` writes the sprite rotation slot at `+0x28`
   (`00888d0c_FUN_00888d0c.c`). This is a continuously spinning fireball.

5. Delete the node when the sprite leaves the extended screen:

```c
// 008bd87c_FUN_008bd87c.c:181-200
if (sprite.x < -16 || sprite.x > 656 ||
    sprite.y < -16 || sprite.y > 496) remove;
```

   `_DAT_008bdd48 = −16.0`, `_DAT_008bdd4c = 656.0`,
   `_DAT_008bdd50 = 496.0`.

There is no lifetime counter and no owner-damage.

## 2. Diggers (`FUN_008bdd54`, list `DAT_0092d0dc`)

### Struct

| Offset | Type | Meaning |
|---|---|---|
| `+0x38` | object* | sprite |
| `+0x50` | uint | owner worm index |
| `+0x60` | uint | random animation frame |

### Spawn

Bonus type 7 (`0089f610_FUN_0089f610.c:1204-1240`):

```c
// 0089f610_FUN_0089f610.c:1205-1234
FUN_008949d8(DAT_0092d0dc,0,0,0,0,0,0,0,0);
FUN_0086cdb8(sprite, 0, ..., -10);              // x = -10
iVar3 = FUN_0080317c(0x198);                    // 0..408
FUN_0086cdb8(sprite, 1, ..., (int)(iVar3 + 16 + 40)); // y = random + 56
FUN_00888cbc(sprite, ..., 30.0);
FUN_00888ce4(sprite, ..., 30.0);
FUN_008777fc(sprite_lib, shots_lib);
FUN_0087783c(sprite_lib, "digger1");
... visible = 1
+0x60 = 0
+0x50 = caster index
FUN_008c0674("digger.mp3");
```

* Sprite: **30×30** (`digger1.bmp` is 40×40, so the original scales it
  down).
* Spawn position `(−10, random(0..408)+56)`; therefore entity position is
  `(−26, random(0..408))`.
* Owner stored at `+0x50`.

### Per-frame update (`008bdd54_FUN_008bdd54.c:52-236`)

1. Move only in x:

```c
// 008bdd54_FUN_008bdd54.c:55-58
FUN_0086cdb8(sprite, 0, ..., (int)(
  (_DAT_008be1f8 * dt * FPS) / _DAT_008be1fc + sprite_x));
```

   `_DAT_008be1f8 = 30.0`, `_DAT_008be1fc = 50.0` → **30 px/s**.
   y never changes.

2. Carve a 16×18 rectangle. From the machine code:

```
x1 = round(sprite.x − 26)     // entity.x − 10
x2 = round(sprite.x − 11)     // entity.x +  5
y1 = round(sprite.y − 67)     // entity.y − 11
y2 = round(sprite.y − 50)     // entity.y +  6
```

   (`008bdd54_FUN_008bdd54.c:55-103`; constants +16, +10, −5, +40, +1, −4
   at `0x8be200`…`0x8be214`). The hole is slightly up/left of the digger
   body, which is consistent with a drill eating the wall ahead.

3. Kill worms within **8 px** of the entity (`_DAT_008be218 = 8.0`),
   excluding the owner (`+0x50`), body and all branch points
   (`008bdd54_FUN_008bdd54.c:104-183`).

4. Deterministic time-based animation (`008bdd54`, machine code
   `0x8be104-0x8be11a`):

```asm
8be108  fldl   0x8c8a4c        ; now
8be10e  mov    -0x4(%ebp),%eax
8be111  fsubl  0x58(%eax)       ; now - spawn_time
8be114  fmuls  0x8be218        ; * 8.0
8be11a  call   0x802b54        ; FISTP -> round
8be11f  call   0x8057f8        ; signed remainder
```

```
frame = round((now - +0x58) * 8.0) mod 4
```

   `+0x58` is the entity creation time. The frame changes **8 times per
   second**, deterministically: `digger1 → digger2 → digger3 → digger2`.
   It is **not** `Random(4)`. The three BMPs deliberately bob by one pixel,
   so the 8 Hz cycle is the original animation.

5. Delete when `sprite.x > _DAT_008be24c = 660.0`
   (`008bdd54_FUN_008bdd54.c:215-236`). With spawn x = −10 and speed
   30 px/s this is a **22.33 s** lifetime.

## 3. Xonix (`FUN_008be250`, list `DAT_0092d0e0`)

This is the disputed one.

### Struct

| Offset | Type | Meaning |
|---|---|---|
| `+0x38` | object* | sprite (created, sized, then **hidden**) |
| no owner field used | — | — |

### Spawn

Bonus type 8 (`0089f610_FUN_0089f610.c:1241-1258`):

```c
// 0089f610_FUN_0089f610.c:1242-1253
FUN_008949d8(DAT_0092d0e0,0,0,0,0,0,0,0,0);
FUN_0086cdb8(sprite, 0, ..., 0);                  // x = 0
iVar3 = FUN_0080317c(0x198);                      // 0..408
FUN_0086cdb8(sprite, 1, ..., (int)iVar3);         // y = random row
FUN_00888cbc(sprite, ..., 16.0);
FUN_00888ce4(sprite, ..., 16.0);
... visible = 0                                   // <-- hidden
FUN_008c0674("xonix.mp3");
```

* The sprite is 16×16 but **explicitly hidden at spawn and never shown
  again**. There is no material assignment and no rotation assignment in
  this function.
* Its `y` is a raw map row (0..408), unlike every other sprite which uses
  `+56`. This is the documented xonix exception.

### Per-frame update (`008be250_FUN_008be250.c:42-133`)

1. `sprite.x += 30 * dt` (`_DAT_008be47c/0x8be480` = 30/50), i.e.
   **30 px/s**:

```c
// 008be250_FUN_008be250.c:51-54
FUN_0086cdb8(sprite, 0, ..., (int)(
  (_DAT_008be47c * dt * FPS) / _DAT_008be480 + sprite_x));
```

2. Draw the wall. The machine code is unambiguous:

```
8be2c7: flds 0x18(sprite_pos)
8be2d0: call round              -> x
8be2e6: flds 30.0 ; *dt ; *FPS ; /50 ; fadds 0x18(sprite_pos)
8be31c: SetPosition.X
8be321: fildl x ; round
8be338: flds 0x1c(sprite_pos)   -> y
8be344: round
8be35a: loop x from x to x      (one column)
8be387: flds 0x1c(sprite_pos) ; round  -> row y
8be3c5: flds 0x1c(sprite_pos) ; round  -> row y
8be3d6: call 0x805758           -> y * 608
8be3fa: map[y*608 + x] = 0x0c
```

So each frame it writes map value 12 (`0x0c`) at
`map[round(sprite.y) * 608 + x]` for every `x` from the rounded **old**
`sprite.x` (read before the move, `0x8be2d0`) to the rounded new `sprite.x`
inclusive (`for x := old to new`, `0x8be35a-0x8be417`;
`008be250_FUN_008be250.c:63-102`). The span is one or two columns at 50 fps
and closes any gap after a long frame.

3. Delete when `sprite.x > _DAT_008be484 = 640.0`
   (`008be250_FUN_008be250.c:104-115`). At 30 px/s the sweep takes
   **21.33 s**.

### What the "xonix front" really is

There is **no front sprite, no material, no rotation, no size animation**.
The visible object is the leading edge of a one-pixel-high horizontal line of
map value 12 sweeping left to right at a random row. The playfield renderer
turns map byte values into colours through the worm palette:

```c
// 008b240c_FUN_008b240c.c:1326-1340
bVar1 = (&DAT_008c8a54)[uVar6];
if (bVar1 != 0xff) {
  uVar6 = (uint)bVar1;
  if (0xc < uVar6) error;                  // 0..12 are valid
  uVar6 = FUN_0088c858(bitmap, *(&DAT_00905370)[uVar6] + 0x50, ...);
  ...
}
```

The colour table is built in `FormCreate`; entry 12 (the 13th pointer,
`DAT_009053a0`) is `0x00ffffff`:

```c
// 00895d90_FUN_00895d90.c:340-352
*(undefined4 *)(DAT_00905370 + 0x4c) = 0xff00;
...
*(undefined4 *)(DAT_009053a0 + 0x4c) = 0xffffff;   // slot 12 = white
```

Therefore a live capture must show a **1-pixel-high white horizontal line**
at a random y, growing left-to-right from x=0 to x=640, with no square, no
icon, and no rotation. The port's "broken square" is a port invention; the
original draws no sprite for xonix.

(The renderer has a second path for game states 7/8 that reads `+0x50`
instead of `+0x4c`; actual play is state 200, so the `+0x4c` path is the one
that matters. See open questions.)

## 4. Bombs (`FUN_008be488`, list `DAT_0092d0d8`)

### Struct

| Offset | Type | Meaning |
|---|---|---|
| `+0x38` | object* | sprite |
| `+0x58`/`+0x5c` | double | phase start time |
| `+0x60` | uint | random animation frame |
| `+0x68` | int | phase: 0 = fuse, 1 = explosion |

### Spawn

Bonus type 2 (`0089f610_FUN_0089f610.c:912-1239`) drops bombs on **every
other active player**, at the body and at every active branch point:

```c
// 0089f610_FUN_0089f610.c:925-930
if (worm->player != caster && worm->alive) {
  ...
  FUN_008949d8(DAT_0092d0d8,...);
  // body position
  FUN_00888cbc(sprite, ..., 48.0);
  FUN_00888ce4(sprite, ..., 48.0);
  FUN_008777fc(sprite_lib, shots_lib);
  FUN_0087783c(sprite_lib, "s_bomb_1");
  sprite.visible = 1;
  +0x58 = now; +0x60 = 0; +0x68 = 0;
  ... for each of 5 branch flags: another bomb at that branch point
}
FUN_008c0674("bombeaten.mp3");
```

* Size: **48×48** (`s_bomb_*.bmp` / `x_bomb_*.bmp` are native 48×48).
* Position: branch point + `(16,56)` plus a scatter of up to ±100 px along
  the branch angle (`0089f610_FUN_0089f610.c:935-971`; the 100 comes from
  `_DAT_0092d124 (2.0) * FPS`).
* There is no owner field and no team filter.

### Phase 0 — fuse (`008be488_FUN_008be488.c:77-215`)

* Duration: `_DAT_008bf54c / FPS` = 100/50 = **2.0 s**, compared as
  `now - +0x58 > duration` *before* the animation and damage; on expiry the
  frame only switches phase (`0x8be525-0x8be5af`).
* Animation: deterministic `round((now - +0x58) * 8.0) mod 4` → `s_bomb_1`,
  `s_bomb_2`, `s_bomb_3`, `s_bomb_2` (3 aliases 1). Machine code
  `0x8be5b4-0x8be5cf`; rate `0x8bf570 = 8.0`. `+0x58` is the creation time.
* Damage: one test per worm within **7 px** of the bomb entity
  (`_DAT_008bf5b8`), using the worm's **previous** head `+0x20/+0x28` and
  every active branch point; **owner not excluded** (lines 108-192).
* Map clear: **none during the fuse**. Every `DAT_008c8a54` write in
  `FUN_008be488` is in the phase-1 block (lines 498-725); the fuse branch
  contains only animation, damage and the phase transition.
* When 2.0 s expires: phase = 1, timestamp = now, play `bomb.mp3`
  (lines 194-214). The transition frame does not run the phase-1 damage or
  carve.

During the fuse the bomb is therefore a lethal 7 px mine on top of the map,
but it does not dig until it explodes. It re-applies the damage every frame.

### Phase 1 — explosion (`008be488_FUN_008be488.c:217-732`)

* Duration: `_DAT_008bf5bc = 0.5 s` (line 218-219).
* Animation: deterministic `round((now - +0x58) * 7.0) mod 4` →
  `x_bomb_1` … `x_bomb_4`. Machine code `0x8be834-0x8be84a`; rate
  `0x8bf5b8 = 7.0`. `+0x58` is reset to `now` on the phase change.
* Damage: for the worm body and each of its 5 branch points, the code tests
  **five sample points** with radius 7:

```text
(entity + (0,0)), (entity + (-16,0)), (entity + (+16,0)),
(entity + (0,-16)), (entity + (0,+16))
```

  In sprite arithmetic that is
  `(+16,+56)`, `(0,+56)`, `(+32,+56)`, `(+16,+40)`, `(+16,+72)`
  (`008be488_FUN_008be488.c:257-339` for the body and `:341-494` for each
  branch point). The first hit kills; the remaining tests are skipped for
  that worm.
* Map clear: five **17×17** squares (half-size 8) centred on the bomb entity
  and at ±16 px in x and y (blocks at `0x8beefe`, `0x8bf031`, `0x8bf170`,
  `0x8bf2af`, `0x8bf3ee`); the footprint is a plus of 49×49 extent. Each
  square is clipped to the 608×408 map
  (`008be488_FUN_008be488.c:498-725`).
* When 0.5 s expires the node is deleted (lines 727-732).

The bomb does **not** check the owner. Because it is spawned on opponents
and on their branch points, it is a heavily offensive bonus; the original
has no friendly-fire exception.

## 5. Viruses (jobs 9 and 20)

Viruses are **per-worm arrays of 65 slots**, not one of the four TLists.

### Struct (`008b42cc_FUN_008b42cc.c:3460-4740`)

| Worm offset | Type | Meaning |
|---|---|---|
| `+0x2d4[65]` | object* | sprites |
| `+0x3d8[65]` | double | x |
| `+0x5e0[65]` | double | y |
| `+0x7e8[65]` | byte | active |
| `+0x830[65]` | double | animation timer |
| `+0xa38[65]` | double | per-virus frame duration |
| `+0xc40[65]` | byte | frame 0..15 |
| `+0xe8c[65]` | byte | crawl direction 1..4 |
| `+0xed0` | object* | per-worm virus material library |
| `+0xed4` | byte | homing enabled (job 20) |
| `+0xed5` | byte | homing toggle |

### Spawn

Job 9 (`00897ea8_FUN_00897ea8.c:632-849`):

* only if at least 16 free slots (`0xf < iStack_20`);
* 16 viruses (`local_2c != 0x10`) on a circle of radius **24 px**
  (`_DAT_0089d630`), angle `k*22.5°`, around the caster's current branch
  point (`00897ea8_FUN_00897ea8.c:672-689`);
* a separate random value −100..+100 is stored per virus in `+0xc84` (x) and
  `+0xd88` (y) (`00897ea8_FUN_00897ea8.c:713-762`); its role is not fully
  resolved, see open questions;
* active, frame 0, timer 0, duration `0.02 + rand(5)/100` s
  (`_DAT_0089d638 = 0.02`, lines 701-707);
* material `"virus1"`, visible, direction 0; `+0xed4 = 0`;
  `viruses.mp3`.

Job 20 (`00897ea8_FUN_00897ea8.c:1657-1864`) is the same but spawns **24**
viruses on a radius of **32 px** (`_DAT_0089d7a4`), sets `+0xed4 = 1`, and
toggles `+0xed5` while fewer than 24 are alive (lines 1862-1871).

### Sprite and animation

Reset size 12×12, initial material `virus1a`
(`0089e368_FUN_0089e368.c:661-757`). Native `virus1a.bmp` is 16×16, so the
original scales to 12×12.

Each virus has its own duration; when its timer exceeds the duration it
advances the frame and wraps at 16 (`008b42cc_FUN_008b42cc.c:4361-4508`).
Material table (`008b42cc_FUN_008b42cc.c:4521-4735`):

| frame | material | frame | material |
|---:|---|---:|---|
| 0, 8 | `virus1` | 9, 15 | `virus6` |
| 1, 7 | `virus2` | 10, 14 | `virus7` |
| 2, 6 | `virus3` | 11, 13 | `virus8` |
| 3, 5 | `virus4` | 12 | `virus9` |
| 4 | `virus5` | | |

The 16-frame ping-pong runs at 0.02..0.06 s per frame, i.e. 0.32..0.96 s per
full cycle.

### Movement

`+0xe8c` is set from the map edge the virus has reached
(`008b42cc_FUN_008b42cc.c:3944-4032`):

| State | Assigned when | Motion at 100 px/s | Next |
|---:|---|---|---:|
| 1 | x < −8 (left edge) | y −= 100·dt (up) | 2 when y < −8 |
| 2 | y < −8 (top edge) | x += 100·dt (right) | 3 when x > 616 |
| 3 | x > 616 (right edge) | y += 100·dt (down) | 4 when y > 416 |
| 4 | y > 416 (bottom edge) | x −= 100·dt (left) | deleted when x + 16 < −10 |

Evidence: `008b42cc_FUN_008b42cc.c:4045-4096` (state 1), `:4171-4222`
(state 2), `:4108-4159` (state 3), `:4234-4296` (state 4).

State 0 (the spawn state) has no edge motion. Instead it random-walks:

```c
// 008b42cc_FUN_008b42cc.c:3511-3533
fVar10 = ((FPS/50) * 2.0 * dt * (int)((+0xc84 - 0x720) + rnd)) / 80.0;
+0x3d8 += fVar10;                       // noise +-0.5 px/frame plus a weak bias
...
// 008b42cc_FUN_008b42cc.c:3556-3578
fVar10 = ((FPS/50) * 2.0 * dt * (int)((+0xd88 - 0x4c8) + rnd)) / 80.0;
+0x5e0 += fVar10;                       // y drift, about -30 px/s
```

The bias `+0xc84/+0xd88` is `Random(200) + round(304 - caster.x) - 100` (y:
`204`), so the mean drift is a few px/s towards the screen centre and the
noise dominates: a swarm hovers around the caster for a long time. Every frame
(in any state) the position is tested against the edges (−8, 616, −8, 416);
touching one assigns the crawl state and the virus then circles the border.

Sprite position is `(x+16, y+56)` and size stays 12×12
(`008b42cc_FUN_008b42cc.c:4308-4348`).

### Damage and carve

* Any worm within **6 px** of a virus is killed
  (`_DAT_008b9870`, lines 3843-3849); branch points are tested too
  (3917-3923). The virus owner is excluded (`local_8 != local_10`, line 3844).
* Each active virus clears an **11×11** square around itself
  (`x ± 5`, `y ± 5`, `_DAT_008b9858`) every frame
  (`008b42cc_FUN_008b42cc.c:3764-3789`).

### Job-20 homing

When `+0xed4 != 0` and `+0xed5 == 0`, every virus moves toward the caster's
current branch point at **10 px/s** (`_DAT_008b986c`,
`008b42cc_FUN_008b42cc.c:3593-3705`). This is the only difference from job 9.

## 6. Death sprite (`FUN_0089e114`, per-worm `+0x1e4`)

There is no death list; each worm owns exactly one "rip" sprite.

### Spawn (`0089e114_FUN_0089e114.c:63-76`)

Called by every damage source (`FUN_0089e114(worm)`) when the worm loses its
last branch point.

```c
// 0089e114_FUN_0089e114.c:69-76
FUN_0086cdb8(sprite, 0, ..., (int)(worm.x + 16));
FUN_0086cdb8(sprite, 1, ..., (int)(worm.y + 16 + 40));
... visible = 1
*(undefined4 *)(worm + 0x1f8) = 0;   // age
*(undefined4 *)(worm + 0x1fc) = 0;
FUN_008c0674("death.mp3");
```

* Position: entity + `(16,56)`.
* Reset size 16×16, material `rip` (`0089e368_FUN_0089e368.c:306-354`).
  `rip.bmp` is native 24×24; the original draws it at 16×16.

### Update (`008b42cc_FUN_008b42cc.c:5489-5608`)

* `age += dt`.
* While `age <= 1.0` (`_DAT_008b9920`):
  * drift at **3 px/s** in the death direction `+0x40`
    (`_DAT_008b9924 = 3.0`):

```c
// 008b42cc_FUN_008b42cc.c:5516-5534
fVar10 = (pi * worm->angle) / 180;   FUN_00802b1c();  // cos
fVar12 = (float)(dt * 3.0 * cos + sprite.x);
FUN_0086cdb8(sprite, 0, ..., (int)fVar12);
```

  * size `16 − 8*age` → **16×16 down to 8×8**
    (`_DAT_008b9928 = 8.0`, lines 5561-5596).
* At `age > 1.0` hide the sprite (lines 5598-5605).

There is no "poof" list or secondary death effect.

## 7. Teleporter reticle (`FUN_008a2734`, per-worm `+0x11f0`)

### Spawn (`00897ea8_FUN_00897ea8.c:1451-1572`)

Job 15 picks a random destination and creates the reticle:

```c
// 00897ea8_FUN_00897ea8.c:1457-1468
iVar16 = FUN_0080317c(0x224);  x = iVar16 + 0x1e;   // 30..578
iVar16 = FUN_0080317c(0x15c);  y = iVar16 + 0x1e;   // 30..378
```

It immediately clears a **radius-40** circle of map around the destination
(`00897ea8_FUN_00897ea8.c:1527-1555`, `_DAT_0089d5c8 = 40.0`), then:

```c
// 00897ea8_FUN_00897ea8.c:1556-1572
FUN_0086cdb8(reticle, 0, ..., (int)(x + 16));
FUN_0086cdb8(reticle, 1, ..., (int)(y + 16 + 40));
FUN_00888cbc(reticle, ..., 24.0);
FUN_00888ce4(reticle, ..., 48.0);
... visible = 1; material library +0x334; material "tele00"
*(byte *)(worm + 0x11f4) = 1;
*(double *)(worm + 0x1200) = now + 50.0/FPS;   // 1.0 s
FUN_008c0674("teleport.mp3");
```

* Size **24×48** (`tele00.bmp` is native 24×48).
* Lifetime **1.0 s**.
* Position destination + `(16,56)`.

### Update (`008a2734_FUN_008a2734.c:31-99`)

Every frame while `now <= +0x1200` (the frame is deterministic):

```c
// 008a2734_FUN_008a2734.c:57-81
uVar1 = FUN_00802b54();                 // round(24*(now-start)/(end-start))
local_c = clamp(uVar1, 0, 0x17);        // 0..23
IntToStr(local_c, buf);
if (len < 2) prepend "0";
FUN_00804c40(&local_10, "tele", local_10);
FUN_0087783c(reticle, local_10);        // "tele00".."tele23"
```

The 24 frames play in order over the lifetime (`0x8a2800-0x8a285c`: `(now -
+0x11f8) * 24.0 / (+0x1200 - +0x11f8)`, rounded, clamped 0..23). At the end
time the reticle is hidden and `+0x11f4 = 0`.

## Bounds summary

| Object | Test | Source |
|---|---|---|
| bonus fireball | sprite x < −16, x > 656, y < −16, y ≥ 496 → remove | `008bd87c:181-200` |
| digger | sprite x ≥ 660 → remove | `008bdd54:215-236` |
| xonix | sprite x ≥ 640 → remove | `008be250:104-115` |
| bomb | phase 1 age > 0.5 → remove | `008be488:218-732` |
| killer fireball | sprite outside [−10,650]×[−10,490] → hide | `008b42cc:2758-2802` |
| rocket | sprite outside [−10,650]×[−10,490] → hide | `008b42cc:2459-2540` |
| shooter shot | sprite outside [−10,650]×[−10,490] → hide | `008b42cc:3147-3216` |
| laser | all four tips: x > 650, x < −10, y > 490, y < −10 | `008b42cc:4961-5014` |
| virus | perimeter bounce; delete at x + 16 < −10 | `008b42cc:3944-4032`, `4234-4296` |
| death rip | age > 1.0 s → hide | `008b42cc:5494-5605` |
| reticle | now > end time → hide | `008a2734:42-95` |

## Material / size summary

| Object | Native BMP | Drawn size | Frames | Source |
|---|---:|---:|---:|---|
| bonus fireball | 16×16 | 16×16 | 1 (`fire_ball`) | `0089f610:866-875` |
| digger | 40×40 | 30×30 | 3 time-based at 8 Hz (`digger1..3`) | `0089f610:1222-1228`, `008bdd54:0x8be104` |
| xonix | — (sprite hidden) | 16×16, unused | none | `0089f610:1248-1253` |
| bomb fuse | 48×48 | 48×48 | 3 time-based at 8 Hz (`s_bomb_1..3`) | `0089f610:972-979`, `008be488:0x8be5b4` |
| bomb blast | 48×48 | 48×48 | 4 time-based at 7 Hz (`x_bomb_1..4`) | `008be488:0x8be834` |
| virus | 16×16 | 12×12 | 9 ping-pong (`virus1..9`) | `0089e368:674-744` |
| death rip | 24×24 | 16×16 → 8×8 | 1 (`rip`) | `0089e368:306-354`, `008b42cc:5570-5596` |
| reticle | 24×48 | 24×48 | 24 in order (`tele00..23`) | `00897ea8:1560-1565`, `008a2734:68-81` |

## Constants

| Address | Type | Value | Meaning |
|---|---|---:|---|
| `0x8bdd30` | f32 | 70.0 | bonus fireball speed |
| `0x8bdd34` | f32 | 50.0 | frame-rate base |
| `0x8bdd38` | f32 | 16.0 | sprite x anchor / fireball carve offset |
| `0x8bdd3c` | f32 | 5.0 | fireball carve half-size |
| `0x8bdd40` | f32 | 40.0 | playfield top margin |
| `0x8bdd44` | f32 | 7.0 | bonus fireball kill radius |
| `0x8bdd48` | f32 | −16.0 | left/top delete bound |
| `0x8bdd4c` | f32 | 656.0 | right delete bound |
| `0x8bdd50` | f32 | 496.0 | bottom delete bound (strict `>`) |
| `0x8be1f8` | f32 | 30.0 | digger speed |
| `0x8be1fc` | f32 | 50.0 | frame-rate base |
| `0x8be200` | f32 | 16.0 | sprite anchor |
| `0x8be204` | f32 | 10.0 | digger carve x margin |
| `0x8be208` | f32 | 5.0 | digger carve x ahead |
| `0x8be20c` | f32 | 40.0 | playfield top margin |
| `0x8be210` | f32 | 1.0 | digger carve y top extra |
| `0x8be214` | f32 | 4.0 | digger carve y bottom trim |
| `0x8be218` | f32 | 8.0 | digger kill radius |
| `0x8be24c` | f32 | 660.0 | digger right delete bound |
| `0x8be47c` | f32 | 30.0 | xonix speed |
| `0x8be480` | f32 | 50.0 | frame-rate base |
| `0x8be484` | f32 | 640.0 | xonix right end |
| `0x8bf54c` | f32 | 100.0 | bomb fuse 100/50 = 2.0 s |
| `0x8bf564` | **ext80** | 0.3 | bomb.mp3 repeat lockout seconds |
| `0x8bf5b0` | f32 | 16.0 | sprite anchor / sample offset |
| `0x8bf5b4` | f32 | 40.0 | playfield top margin |
| `0x8bf5b8` | f32 | 7.0 | bomb kill radius |
| `0x8bf5bc` | f32 | 0.5 | bomb blast duration |
| `0x8bf570` | f32 | 8.0 | bomb carve half-size |
| `0x89d5c4` | f32 | 16.0 | sprite anchor |
| `0x89d5c8` | f32 | 40.0 | playfield top margin / teleport carve radius |
| `0x89d630` | f32 | 24.0 | job-9 virus spawn radius |
| `0x89d7a4` | f32 | 32.0 | job-20 virus spawn radius |
| `0x89d638` | **ext80** | 0.02 | virus frame base |
| `0x89d57c` | f32 | 50.0 | reticle 1.0 s numerator |

## Original quirks

1. **Xonix has no sprite.** The `b_xonix_*` materials are the bonus icon
   (`008a0df4_FUN_008a0df4.c:34`), not the wall. The wall is map value 12,
   rendered white. A port that draws a 16×16 square at the wall front is
   wrong.
2. **Xonix draws one pixel row**, a few columns per frame (old..new rounded x).
   At 30 px/s the rounded x advances by one every other frame, producing a
   continuous one-pixel line.
3. **Digger sprite bobs** over `digger1,2,3,2` at 8 Hz, deterministically
   from the creation time (not random).
4. **Bomb fuse is lethal but does not dig** for 2 s, then the blast lasts
   0.5 s. Total 2.5 s. The expiry frame does no damage.
5. **Bomb blast samples a plus shape** (centre and ±16 x/y), not a filled
   circle; a worm can survive in the corners of the 48×48 cell.
6. **Bonus fireball spins randomly every frame**; its rotation is not
   related to its velocity.
7. **Virus frame durations are random per virus**, so a swarm is not in
   sync.
8. **Death rip shrinks instead of expanding** and drifts only 3 px/s.

## Open questions

1. **GLScene sprite origin.** All positions above are `FUN_0086cdb8` values.
   If GLScene treats `Position` as a centre, the screen boxes are centred on
   those points; if top-left, they extend right/down. The relative offsets
   and sizes are unaffected. Evidence needed: one frame with a rocket over a
   known map cell.
2. **Xonix colour under states 7/8.** The renderer uses `+0x50` instead of
   `+0x4c` when `DAT_00905354` is 0, 7 or 8. Normal play is state 200 and
   uses the white `+0x4c` entry. If the port wants the exact attract-mode
   tint, capture a state-7 frame.
3. **Bomb `+0x50` owner field.** The bomb spawn code never stores an owner,
   so all bombs damage every worm including the layer. Confirm there is no
   hidden owner write in `FUN_008949d8`; the updater never reads one.
4. **Virus corner behaviour.** The four transition tests are exact, but the
   first/last corner ordering (top-left after state 4) needs a live capture;
   the code allows a virus to sit at x < −8 until `x+16 < −10`.
5. **Reticle map clear timing.** The 40 px hole is carved when the job is
   cast, before the 1 s reticle animation. If the port asks "when does the
   hole appear", the answer is immediately; confirm with a capture.
6. **Bomb.mp3 cadence.** `DAT_0092d144`/`_DAT_0092d148` gate the sound with
   a 0.3 s interval (`_DAT_008bf564` ext80 = 0.3). Confirm whether the
   original plays it once per frame while any bomb changes phase.
7. (resolved) `+0xc84/+0xd88` is the per-virus walk bias described above.

## Port impact

* Remove any xonix front sprite. Replace it with the map-value-12 sweep.
* Digger carve must be the asymmetric 16×18 hole, not a centred circle.
* Bomb fuse must apply damage (no carve) every frame for 2 s and then run the
  0.5 s plus-shaped blast.
* Bonus fireball must spin randomly (one `Random(360)` per frame, after the
  kill test), not align to velocity.
* Virus animation must be per-virus random duration and the 16-frame material
  table; the crawl must use the four direction states.
* Death "rip" must shrink 16→8 and drift 3 px/s.

## Implementation checklist

* [ ] Fireball list node: `+0x38` sprite, `+0x40/+0x48` unit velocity, `+0x50` owner.
* [ ] Fireball: 16×16 `fire_ball`, 70 px/s, 11×11 carve, 7 px kill excluding owner, random rotation every frame, delete at x<−16 / x>656 / y<−16 / y≥496.
* [ ] Digger: 30×30 `digger1`, spawn `(−10, random(0..408)+56)`, x += 30·dt, carve `[x−26,x−11]×[y−67,y−50]`, 8 px kill excluding owner, deterministic `round((now−spawn)*8) mod 4` → `digger1/2/3/2`, delete at x>660.
* [ ] Xonix: hidden 16×16 sprite at `(0, random(0..408))`, x += 30·dt, set `map[round(y)*608+x] = 12` for x from old to new rounded x, delete at x>640. No front sprite, no material, no rotation.
* [ ] Bomb: 48×48 `s_bomb_1`, 2.0 s fuse with a 7 px kill test each frame (no map clear), `bomb.mp3` at 2.0 s, 0.5 s `x_bomb_1..4` blast with plus-pattern 7 px damage and the plus of five 17×17 clears, then delete.
* [ ] Virus: 65 slots, 12×12, per-virus 0.02..0.06 s frame, 16-frame ping-pong table, 100 px/s perimeter crawl, 6 px kill excluding owner, 11×11 clear; job 20 adds 10 px/s homing.
* [ ] Death: `rip` 16×16 → 8×8, 3 px/s drift along `+0x40`, 1.0 s, `death.mp3`.
* [ ] Reticle: `tele00..tele23` 24×48, frame `round(24·elapsed/lifetime)`, 1.0 s, position destination+(16,56), `teleport.mp3`; 40 px map clear at cast time.
* [ ] Keep the asymmetric/odd behaviour; note any deliberate change in `15_deviations.md`.
