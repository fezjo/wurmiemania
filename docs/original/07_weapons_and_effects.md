# Weapons and effects (projectiles, atomic bomb, lasers, viruses, death)

Source: `analysis/decomp/decomp2/008b42cc_FUN_008b42cc.c` (size 21610),
`00897ea8_FUN_00897ea8.c` (spawn side), `0089e368_FUN_0089e368.c` (round
reset), `0089e114_FUN_0089e114.c`, `0089e340_FUN_0089e340.c`,
`008a2734_FUN_008a2734.c`. Constants decoded with `analysis/tools/pe.py`
against `../wurmiemania/WurmieMania.exe`. Cross-checked against the machine
code with `objdump -d` where the decompiler dropped x87 arguments.

## Overview

`FUN_008b42cc` is the single per-frame effects pump. It is called once per
frame from the main state machine, immediately after all worm updates:

```c
// 008a60e0_FUN_008a60e0.c:908-909
FUN_008b42cc(iVar8,uVar3,iVar6);
```

Immediately after it, the game runs the four external entity lists and the
teleporter reticle in this fixed order:

```c
// 008a60e0_FUN_008a60e0.c:967-971
uVar15 = FUN_008bd87c(uVar3,uVar16,uVar15);   // bonus fireballs
FUN_008bdd54(uVar15,...);                     // diggers
FUN_008be250();                               // xonix
FUN_008be488();                               // bombs
FUN_008a2734();                               // teleporter reticle
```

`FUN_008b42cc` itself owns only per-worm fixed arrays. It has no TList; every
effect is a slot on the worm object, and every effect sprite is created once
by `FormCreate` (`00895d90`) and re-sized/hidden by the round reset
(`0089e368`). `FUN_008b42cc` never allocates a sprite.

The pump is organised as ten consecutive passes over all 12 worm slots, in
this order:

| # | Pass | Worm fields | Lines |
|---:|---|---|---|
| 1 | atomic bomb (arm/blink, cloud damage, detonation crater) | `+0xed8,+0xee0..0xeec,+0xef0,+0xef8,+0xf20` | 866–1405 |
| 2 | rocket | `+0xed8,+0xee0..0xeec,+0xef0,+0xef8,+0xefc,+0xefd,+0xf00..0xf1c` | 1406–2544 |
| 3 | killer fireball (move 2545–2805, carve+kill 2807–2991) | `+0x74,+0x78,+0x80,+0x88,+0x90,+0x98,+0xa0` | 2545–2992 |
| 4 | shooter shots (7) | `+0x168[7],+0xa4[7],+0xc0[?],+0xf8[?],+0x130[?]` | 2993–3459 |
| 5 | viruses (65) | `+0x2d4[65],+0x3d8[65],+0x5e0[65],+0x7e8[65],+0x830[65],+0xa38[65],+0xc40[65],+0xe8c[65]` | 3460–4740 |
| 6 | laser beams (4) update | `+0x17c[4],+0x1d0,+0x1d8,+0x1e0` | 4741–5021 |
| 7 | laser map carve | same | 5023–5186 |
| 8 | laser collision | same | 5188–5484 |
| 9 | death sprite | `+0x1e4,+0x1f8` | 5489–5608 |

There is no team check anywhere in the function. Each effect either excludes
its owner explicitly or does not have an owner at all; see the table in
"Owner rules". Every hit test has the same shape: the worm's previous head
`+0x20/+0x28` is tested and, on a hit, `FUN_0089e114` kills it (or promotes a
branch); then **each** active branch point is tested independently and cut with
`FUN_0089e340`. A head hit does not skip the branch tests.

## Shared conventions

* Worm index loops are `0 .. 0xb` (12 players). Out-of-range indexes call the
  Delphi range-check helper `thunk_FUN_00802898`.
* `DAT_00905370` is the array of 12 worm pointers. Every field below is an
  offset in that worm object.
* `DAT_008c8a44` is the frame delta in **seconds** (`00896c10_FUN_00896c10.c:27`).
  `DAT_00905368` is the current frame rate, normally 50.0
  (`008a60e0_FUN_008a60e0.c:568`).
* Timers use the pattern "add delta, then while timer > step: timer -= step,
  advance the animation". A step written as `K / FPS` seconds is `K` frames at
  50 fps.
* Sprite position is written through `FUN_0086cdb8(obj, 0|1, ..., value)`
  (x/y) and size through `FUN_00888cbc` (width) and `FUN_00888ce4` (height).
  Visibility is the virtual call at object vtable `+0x3c`.
* For almost every effect the sprite is placed at
  `(entity.x + 16, entity.y + 56)`. The `+16` is `_DAT_008b9798`, and
  `+16 + 40` is `_DAT_008b9798 + _DAT_008b9814`; the 40 is the playfield
  top margin. Effects that do not follow this are called out explicitly.
* The collision map is `DAT_008c8a54`, 608×408 bytes (`0x260 * 0x198`).
  `0xff` = empty. A carve writes `0xff` at every map cell inside the tested
  shape.

## Atomic bomb

### Data layout

| Offset | Type | Meaning |
|---|---|---|
| `+0xed8` | object* | sprite component (shared with the rocket) |
| `+0xee0` / `+0xee8` | double | blast centre x / y (copied from `+0x30`/`+0x38` at arm time) |
| `+0xef0` | double | animation timer (seconds) |
| `+0xef8` | int | frame/state: `200..205` = armed target, `1..99` odd = cloud |
| `+0xf20` | byte | active flag |
| `+0xf80` | byte | AI "atomic armed" flag (not used by the effect pump) |

### Arm / target phase

`FUN_00897ea8` case `0xc` arms the bomb when the job timer reaches zero:

```c
// 00897ea8_FUN_00897ea8.c:1243-1268
if (*(char *)(param_1 + 0xf20) == '\0') {
  *(undefined1 *)(param_1 + 0xf20) = 1;
  ... +0xee0 = +0x30 ... +0xee8 = +0x38 ...
  FUN_0087783c(sprite_material, (uint *)"target");
  FUN_00888cbc(sprite, ..., 48.0);
  FUN_00888ce4(sprite, ..., 48.0);
  FUN_00888d0c(sprite, ..., 0.0);
  ... visible = 1
  *(undefined4 *)(param_1 + 0xef8) = 200;
  *(undefined1 *)(param_1 + 0xf80) = 1;
  FUN_008c0674((uint *)"atomicalarm.mp3");
}
```

So there is **no projectile flight**. The bomb is armed on the caster's own
last branch point (`+0x30`/`+0x38`), the sprite is the `target` texture at
48×48, rotation 0, and the 1.2 s countdown starts. The idle size written by
the round reset for an atomic-bomber worm is 96×64
(`0089e368_FUN_0089e368.c:412-459`), but the sprite is hidden then and is
immediately changed to 48×48 when armed.

### Countdown / blink phase (`frame >= 200`)

```c
// 008b42cc_FUN_008b42cc.c:1092-1115
fVar10 = (float10)_DAT_008b9784 / (float10)_DAT_00905368; // 12/50 = 0.24 s
if (fVar10 < *(double *)(worm + 0xef0)) {
  do { ... *(double *)(worm+0xef0) -= fVar10; (*(int*)(worm+0xef8))++; ... }
  while (fVar10 < ...);
}
...
uVar2 = *(uint *)(worm + 0xef8) & 0x80000001;  // frame & 1
if (uVar2 == 0 && sprite.visible == 0) show;
if (uVar2 == 1 && sprite.visible != 0) hide;
```

* One frame-count tick every 12/50 = **0.24 s**.
* The target blinks: visible on even frames, hidden on odd frames.
* Starting frame is 200, so the sprite is visible at 200, hidden at 201,
  visible at 202, hidden at 203, visible at 204.

### Detonation (`frame > 204`)

```c
// 008b42cc_FUN_008b42cc.c:1202-1214
if (0xcc < *(int *)(worm + 0xef8)) {
  *(undefined4 *)(worm + 0xef8) = 1;
  *(undefined4 *)(worm + 0xef0) = 0;
  *(undefined4 *)(worm + 0xef4) = 0;
```

At 205 (1.2 s after arming) it:

1. sets `frame = 1`, timer = 0,
2. formats frame `1` as a two-digit material name (`"01"`) and selects the
   atomic texture library:

```c
// 008b42cc_FUN_008b42cc.c:1219-1225, 1245-1246
FUN_00803598(worm + 0xef8, local_144);      // IntToStr
FUN_00804b98(&local_30, local_144);
if (FUN_00804bf4(local_30) < 2) prepend "0";
...
FUN_008777fc(sprite_lib, *(DAT_008c87b4 + 0x324));  // GLMLatomic
FUN_0087783c(sprite_lib, local_30);                 // "01", "03", ...
```

3. moves the sprite up by 32 px and sets the cloud size:

```c
// 008b42cc_FUN_008b42cc.c:1232-1240
fVar12 = *(float *)(sprite_pos + 0x1c) - _DAT_008b9794;   // 32.0
FUN_0086cdb8(sprite, 1, ..., (int)fVar12);
...
fVar12 = 128.0; FUN_00888cbc(sprite, ..., fVar12);
fVar12 = 192.0; FUN_00888ce4(sprite, ..., fVar12);
```

Confirming machine code (width push is `0x43000000`, height `0x43400000`):

```
8b469b: push $0x43000000      ; 128.0f -> SetWidth
8b46bf: push $0x43400000      ; 192.0f -> SetHeight
8b460b: flds 0x1c(%eax)
8b460e: fsubs 0x8b9794        ; -32.0
```

4. shows the sprite and plays `atomovka.mp3`
   (`008b42cc_FUN_008b42cc.c:1276-1285`),
5. immediately carves the 100 px-diameter crater (see below). The detonation
   tick does **not** test worms (`008b42cc:1289-1400` has no `FUN_0089e114`);
   the first kill test is the next frame's cloud tick.

### Cloud animation (`frame = 1,3,...,99`)

```c
// 008b42cc_FUN_008b42cc.c:901-943
if (*(int *)(worm + 0xef8) < 100) {
  fVar10 = (float10)_DAT_008b97b8 / (float10)_DAT_00905368; // 2.5/50 = 0.05 s
  if (fVar10 < *(double *)(worm + 0xef0)) {
    do { ... timer -= 0.05; frame += 2; ... } while (...);
  }
  FUN_00803598(frame, local_144);
  ...
  FUN_0087783c(sprite_lib, local_30);      // "01","03",...,"99"
}
```

* Step: 2.5/50 = **0.05 s**.
* Frame advances by 2: names `"01"`, `"03"`, …, `"99"`.
* 50 cloud images × 0.05 s = **2.5 s**.
* At `frame >= 100` the next tick deactivates and hides the sprite
  (`008b42cc_FUN_008b42cc.c:1499-1516`).

The material library is `DAT_008c87b4 + 0x324` ("GLMLatomic"). The loader
registers exactly the odd two-digit names and the matching odd-numbered BMPs:

```c
// 008b0164_FUN_008b0164.c:382-403
uVar2 = local_14 * 2; uVar5 = uVar2 - 1;
FUN_00803598(uVar5, ...);             // 1,3,5,...,99
FUN_00804b98(&local_10, ...);
if (len < 2) prepend "0";             // -> "01" ... "99"
...
FUN_00879894(*(DAT_008c87b4 + 0x324), local_10, file, ...);
```

Asset check: `assets/original/gfx/atomic001.bmp` … `atomic099.bmp` are all
**64×96**. The game sets the sprite to **128×192**, i.e. exactly 2× the
texture. This resolves the disputed cloud size:

> The atomic cloud's on-screen world size is 128×192 (SetWidth 128,
> SetHeight 192). Its textures are 64×96, so the sprite is drawn at 2× the
> native bitmap. A live capture must show a cloud twice as wide and twice as
> high as the source BMP, i.e. 128×192 px at the 1:1 playfield camera, with
> its sprite position 32 px above the blast point (if GLScene's Position is
> the sprite centre, the centre is 32 px above the blast point).
> Drawing the cloud at 64×96 is wrong; drawing it at 128×192 without the
> 32 px vertical shift is also wrong by 32 px vertically.

### Damage and map carve

The kill test runs every frame while `frame < 100`
(`008b42cc_FUN_008b42cc.c:978-1090`), including the tick that pushes the frame
to 100 and deactivates the bomb. The crater is carved **once**, on the
detonation tick (`008b42cc_FUN_008b42cc.c:1289-1400`; the only `0xff` write in
the atomic pass, line 1389), so worms can paint trail inside the hole during
the cloud. Same geometry for both:

```c
// 008b42cc_FUN_008b42cc.c:1352-1389  (detonation copy; the cloud copy is 1020-1085)
if (x in [0,0x260) && y in [0,0x198)) {
  dx = (float)worm_x - (float)x;
  dy = (float)worm_y - (float)y;
  if (SQRT(dx*dx + dy*dy) < (float10)_DAT_008b97b4)   // 50.0
     map[y*0x260 + x] = 0xff;
}
```

* Iteration bounds come from `round(blast_x) - 50 .. round(blast_x) + 50`
  and the same in y (`008b42cc_FUN_008b42cc.c:1289-1316`).
* So the crater is a **circle of radius 50** (100 px diameter) centred on
  `+0xee0/+0xee8`, not on the sprite (the sprite is 32 px above it).
* Worm kill radius is the same **50 px**, measured to the worm body centre
  `+0x20/+0x28` (`008b42cc_FUN_008b42cc.c:992-1017`); branch points
  `+0x208/+0x230` are also tested for the same radius
  (`008b42cc_FUN_008b42cc.c:1046-1079`).
* No owner check: the caster can be killed by its own atomic bomb.
* Original bug: a rocket explosion start writes `+0xef8 = 0` into **worm slot
  1** (`DAT_00905374`, `008b5ace`) instead of the exploding worm. If worm 1 has
  an armed atomic bomb, its countdown frame becomes 0 and it falls into the
  cloud branch (damage every tick, no crater, no cloud sprite) until the frame
  reaches 100. See `14_known_original_bugs.md`.

## Rockets

### Data layout

| Offset | Type | Meaning |
|---|---|---|
| `+0xed8` | object* | sprite component |
| `+0xee0` / `+0xee8` | double | rocket body position |
| `+0xef0` | double | timer (seconds) |
| `+0xef8` | int | animation frame |
| `+0xefc` | byte | active |
| `+0xefd` | byte | 1 = flying, 0 = exploding |
| `+0xf00` / `+0xf08` | double | "aim point" that homes toward the target |
| `+0xf10` / `+0xf18` | double | selected target point |
| `+0xf1c` | int | target payload/type (copied with position) |

### Spawn

`FUN_00897ea8` case `0xb`:

```c
// 00897ea8_FUN_00897ea8.c:1037-1065
FUN_008c0674((uint *)"rocket.mp3");
*(undefined1 *)(param_1 + 0xefc) = 1;
*(undefined1 *)(param_1 + 0xefd) = 1;
... +0xee0..0xeec = +0x30..0x3c             // caster branch point
... +0xf00 = worm.x + 5*cos(facing)
... +0xf08 = worm.y + 5*sin(facing)
... +0xf10 = worm.x + 300*cos(facing)
... +0xf18 = worm.y + 300*sin(facing)
```

Then the nearest enemy worm or enemy branch point replaces
`+0xf10/+0xf18`; worms with `+0x1251 != 0` (no-rocket buff) are skipped
(`00897ea8_FUN_00897ea8.c:1066-1226`). The search excludes the caster by
player slot (`+0x48`).

### Flight

While `+0xefd == 1` (`008b42cc_FUN_008b42cc.c:1542-2540`):

1. **Animation.** Timer step 2.5/50 = 0.05 s; frame cycles 0,1,2,3 and resets
   at 4; materials are `rocket1`, `rocket2`, `rocket3`, `rocket2`
   (`008b42cc_FUN_008b42cc.c:1549-1655`).
2. **Retarget.** Every frame the nearest enemy head/branch point to the rocket
   body is found again (strict `<`, start distance 10000, head before
   branches); the search skips the caster (`local_10 != local_8`) and any worm
   with `+0x1251` set. With no candidate the old target is kept
   (`008b42cc_FUN_008b42cc.c:1656-1885`).
3. **Aim-point steering.** The aim point `+0xf00/+0xf08` moves toward the
   target at `0.8 * FPS * 2.0 * dt` = **80 px/s**:

```c
// 008b42cc_FUN_008b42cc.c:1916-1946
fVar10 = _DAT_008b97ec * (float10)_DAT_00905368 * (float10)_DAT_008b97f8
         * (float10)_DAT_008c8a44;              // 0.8 * 50 * 2.0 * dt
fVar10 = ((aim_x - target_x) * fVar10) / dist;
aim_x = aim_x - fVar10;
```

4. **Body movement.** The body moves toward the aim point at
   `0.8 * FPS * dt` = **40 px/s** (`008b42cc_FUN_008b42cc.c:1984-2067`).
   The decompiled expression is:
   `body.x += (aim.x - body.x) * 40*dt / |aim - body|`. Neither the aim point
   nor the body step is clamped to the distance, so a point that is closer than
   one step overshoots and swings back next frame (the aim point jitters around
   a stationary target).
5. **Rotation.** The original `gl_rotation` formula:

```c
// 008b42cc_FUN_008b42cc.c:2080-2124
slope = (aim_y - body_y) / (aim_x - body_x);   // 0.001 if dx == 0
if (dx <= 0) rot = atan(-slope,1)*180/pi + 180;
else         rot = atan( slope,1)*(-180)/pi;
```

6. **Sprite.** Position `(body.x+16, body.y+56)`; rotation set as above;
   visible (`008b42cc_FUN_008b42cc.c:2130-2157`). Reset size is 24×24
   (`0089e368_FUN_0089e368.c:359-406`).

### Impact, timeout, bounds

* Impact test: any worm **other than the caster** (`local_10 != local_8`,
  line 2162) whose body or branch point is within 7 px of the rocket body
  (`_DAT_008b9818 = 7.0`). Each hit calls `FUN_0089e114`/`FUN_0089e340`,
  restarts the explosion and plays `rocketboom.mp3` again
  (`008b42cc_FUN_008b42cc.c:2195-2205`, branch points 2306-2311). User-verified:
  the rocket does not kill its owner.
* Explosion start sets `+0xefd = 0`, timer 0, material library
  `DAT_008c87b4 + 0x328`, material `"000"`, size **32×32**, and plays
  `rocketboom.mp3` (`008b42cc_FUN_008b42cc.c:2199-2249`).
* Timeout: if the body gets within 2.0 px of its **target** (`+0xf10/+0xf18`,
  `_DAT_008b97f8`) it explodes the same way, with no damage
  (`008b42cc_FUN_008b42cc.c:2377-2449`).
* Out of bounds: sprite x < −10, x > 650, y < −10 or y > 490 deactivates the
  rocket without an explosion; the test runs after the impact tests, so it also
  cancels an explosion started in the same frame
  (`008b42cc_FUN_008b42cc.c:2459-2540`).

### Explosion animation

While `+0xefd == 0` (`008b42cc_FUN_008b42cc.c:1421-1540`):

* timer step `_DAT_008b984c` = **0.03 s** (`0x8b984c` is an ext80, not
  `5/50`; disassembly at `0x8b5f44` loads it directly);
* frame 0..24 → three-digit material `"000"` … `"024"` from library
  `+0x328`. The explosion start does **not** reset the rocket's own `+0xef8`
  (the slot-1 bug above), so the counter continues from the flight frame 0..3:
  the explosion shows `"000"` first, then jumps to the counter value on the
  first tick and lasts `0.03*(25 - frame)` s (0.66–0.75 s). The material is
  only written on ticks;
* size remains **32×32** during the animation;
* when frame >= 25: hide, `+0xefc = 0`, restore the shots library (`+800`),
  and set size back to **24×24**.

The 24×24 value in older notes is the post-animation reset, not the
explosion size.

## Killer fireball (job 6)

| Offset | Type | Meaning |
|---|---|---|
| `+0x74` | object* | sprite |
| `+0x78` / `+0x80` | double | entity position |
| `+0x88` | double | travel angle (degrees) |
| `+0x90` | byte | active |
| `+0x98` | double | animation timer |
| `+0xa0` | byte | frame (0 or 1) |

Spawn (`00897ea8_FUN_00897ea8.c:411-444`): starts 7 px ahead of the caster
(`+0x78/+0x80 = +0x20/+0x28 + 7*cos/sin(+0x40)`), angle = caster facing,
sprite visible, timer/frame 0, `fireball.mp3`. Reset size is 16×16
(`0089e368_FUN_0089e368.c:253-301`).

Per frame (`008b42cc_FUN_008b42cc.c:2553-2802`):

* Timer step `5/50 = 0.10 s`; frame toggles 0→1→0; size is
  `16 + 2*frame` = **16 or 18 px** (never 20; frame 2 is reset to 0 in the
  same tick, lines 2618-2625).
* Movement: `pos += 150 * dt * (cos,+sin)(+0x88)`, speed **150 px/s**
  (lines 2683-2724).
* Sprite at `(pos.x+16, pos.y+56)`.
* Bounds: sprite must stay inside x ∈ [−10,650], y ∈ [−10,490]; otherwise
  hide + deactivate (lines 2758-2802).
* Damage: any worm within **7 px** is killed, **owner excluded**
  (`local_8 != local_c`, lines 2914-2920, 2974-2980). Carve and kill run in a
  second pass, only if the fireball survived the bounds test.
* Carve: 11×11 (`pos ± 5`, `_DAT_008b9858`) written `0xff`
  (`008b42cc_FUN_008b42cc.c:2764-2879`; machine code at `0x8b6644` loads
  `+0x78`, subtracts/adds 5.0). The 33×33 carve belongs to the bonus
  fireball list (`008bd87c`), not this job-6 fireball.

## Shooter shots (job 16, "tripple")

Seven slots so a volley can be in flight at once.

| Offset | Type | Meaning |
|---|---|---|
| `+0xa4[7]` | object* | sprites |
| `+0xc0[?]` | double | entity x |
| `+0xf8[?]` | double | entity y |
| `+0x130[?]` | double | fixed travel angle |
| `+0x168[7]` | byte | active |

Spawn (`00897ea8_FUN_00897ea8.c:1580-1616`): slot 0 is filled on the first
shot, then `+0x17a` increments 0..6 on later volleys
(`00897ea8_FUN_00897ea8.c:1881-1949`). Each shot starts 7 px ahead of the
caster, angle = caster facing at spawn, sprite visible, and
`gulomet.mp3` plays once per volley. Shots 2–7 are released from the job code
(before the worm moves) when `+0x170 < now`, from the head `+0x20/+0x28` and
the *current* heading; each release sets `+0x170 = now + 11.5/FPS`, so the
spacing is the first frame boundary after 0.23 s, not an average of 0.23 s. Reset size is 10×10 and material
`tripple` (`0089e368_FUN_0089e368.c:758-854`).

Per frame (`008b42cc_FUN_008b42cc.c:2993-3459`):

* entity moves along its fixed angle at **110 px/s**
  (`_DAT_008b9860` = 110; lines 3018-3082);
* sprite at `(pos.x+16, pos.y+56)`;
* kill radius **5 px** (`_DAT_008b9858`; lines 3366-3372), owner excluded
  (`local_8 != local_c`);
* carve 9×9 (`pos ± 4`, `_DAT_008b9864`; lines 3263-3319; disassembly
  `0x8b6d67`);
* bounds x ∈ [−10,650], y ∈ [−10,490]; otherwise hide + deactivate
  (lines 3147-3216).

## Viruses (jobs 9 and 20)

Viruses are a **65-slot per-worm array**, not a TList.

| Offset | Type | Meaning |
|---|---|---|
| `+0x2d4[65]` | object* | sprites |
| `+0x3d8[65]` | double | x |
| `+0x5e0[65]` | double | y |
| `+0x7e8[65]` | byte | active |
| `+0x830[65]` | double | animation timer |
| `+0xa38[65]` | double | frame duration |
| `+0xc40[65]` | byte | animation frame 0..15 |
| `+0xe8c[65]` | byte | crawl direction 1..4 |
| `+0xed0` | object* | per-worm virus material library |
| `+0xed4` | byte | homing enabled (job 20) |
| `+0xed5` | byte | homing alternation flag |

Spawn, job 9 (`00897ea8_FUN_00897ea8.c:632-849`):

* only if at least 16 free slots (`0xf < iStack_20`);
* 16 viruses at angle `k*22.5°`, radius **24 px** (`_DAT_0089d630`)
  around the caster's current branch point; a separate random −100..+100
  value per virus is stored in `+0xc84`/`+0xd88` (see 09);
* active, frame 0, duration `0.02 + rand(5)/100` s, material `"virus1"`,
  visible; `+0xed4 = 0`; `viruses.mp3`.

Spawn, job 20 (`00897ea8_FUN_00897ea8.c:1657-1864`) is the same idea with
24 viruses (`0x18`), radius **32 px** (`_DAT_0089d7a4`), `+0xed4 = 1`, and
the `+0xed5` flag toggled while fewer than 24 are alive.

Per frame (`008b42cc_FUN_008b42cc.c:3460-4738`):

* Animation: timer step = per-virus duration; frame increments, wraps at 16
  (lines 4361-4508). Material is a ping-pong over 16 frames:

| frame | material | frame | material |
|---:|---|---:|---|
| 0, 8 | `virus1` | 9, 15 | `virus6` |
| 1, 7 | `virus2` | 10, 14 | `virus7` |
| 2, 6 | `virus3` | 11, 13 | `virus8` |
| 3, 5 | `virus4` | 12 | `virus9` |
| 4 | `virus5` | | |

  Reset size is 12×12 (`0089e368_FUN_0089e368.c:661-757`).
* Crawl: `+0xe8c` is assigned at a map edge and then moves the virus at
  **100 px/s** (`_DAT_008b9880`):
  * left edge (x < −8) → state 1: y−− (up);
  * top edge (y < −8) → state 2: x++ (right);
  * right edge (x > 616) → state 3: y++ (down);
  * bottom edge (y > 416) → state 4: x−− (left); delete when x + 16 < −10
    (lines 3944-4032, 4045-4296).
* Spawn state 0 has no edge motion: a random walk
  `dx = (FPS/50)*2*dt*(Random(3648) + bias_x - 1824)/80` (y: `Random(2448)`,
  `-1224`; lines 3489-3578) whose bias `(+0xc84/+0xd88)` was set at spawn to
  `Random(200) + round(centre - caster) - 100` (centre 304/204), i.e. a weak
  pull towards the screen centre plus noise of about 0.5 px/frame. A virus
  usually hovers near the caster for a long time; once outside −8..616 /
  −8..416 it starts the perimeter crawl. See `09_entities.md`.
* Per-slot order (worm, then slot 0..64): walk (2 RNG draws, x then y) →
  homing → carve → kill → edge detection (four sequential tests, later wins,
  runs in every state) → crawl (four sequential `if`s in order 1,3,2,4, so
  1→2 and 3→4 also move again in the same frame) → animation.
* Sprite at `(x+16, y+56)`, size 12×12 (lines 4308-4348).
* Damage: any worm within **6 px** is killed (`_DAT_008b9870`; lines 3843-3849);
  branch points likewise (3917-3923). The owner is excluded
  (`local_8 != local_10`, line 3844).
* Carve: 11×11 (`pos ± 5`, `_DAT_008b9858`; lines 3764-3789).
* Homing (job 20 only, `+0xed4 != 0` and `+0xed5 == 0`): the position moves
  toward the caster's next head `+0x30/+0x38` at **10 px/s** (`_DAT_008b986c`;
  lines 3593-3705). The owner flag `+0xed5` makes the swarm alternate between
  homing and free crawl; the exact toggle rule lives in the spawn code
  (`00897ea8_FUN_00897ea8.c:1862-1871`).

## Lasers (job 7)

Four sprites, one per cardinal direction.

| Offset | Type | Meaning |
|---|---|---|
| `+0x17c[4]` | object* | sprites: 0=east, 1=west, 2=south, 3=north |
| `+0x1d0` | byte | active |
| `+0x1d8` | double | animation timer |
| `+0x1e0` | byte | frame (0 or 1) |

Spawn (`00897ea8_FUN_00897ea8.c:450-483`):

```c
// 00897ea8_FUN_00897ea8.c:456-473
s0 = (worm.x + 16 + 9, worm.y + 56);
s1 = (worm.x + 16 - 9, worm.y + 56);
s2 = (worm.x + 16,     worm.y + 56 + 9);
s3 = (worm.x + 16,     worm.y + 56 - 9);
... all visible, timer/frame 0
... laser.mp3
```

Reset size is 12×12, materials `laserh` for sprites 0/1 and `laserv` for
sprites 2/3 (`0089e368_FUN_0089e368.c:467-660`). No code in the spawn or
update ever writes a rotation for the four laser sprites; `laserh` is the
horizontal texture and `laserv` the vertical one.

Per frame (`008b42cc_FUN_008b42cc.c:4749-5021`):

* Timer step `0.1 s` (`_DAT_008b9914` = 0.1; lines 4762-4767).
* Frame increments and wraps at 2 → 0 (lines 4803-4816). Therefore the size
  is `12 + 2*frame` = **12 or 14 px**, never 16.
* Only the width of sprites 2/3 (vertical) and the height of sprites 0/1
  (horizontal) are set from that size (lines 4825-4887); the other dimension
  stays 12. Horizontal tips are 12×(12|14), vertical tips (12|14)×12.
* Movement: each tip moves outward at **100 px/s**
  (`_DAT_008b9880`): s0 x+, s1 x−, s2 y+, s3 y− (lines 4888-4954).
* End: only when **all four** tips are out of bounds — s0.x > 650,
  s1.x < −10, s2.y > 490, s3.y < −10; then all four are hidden and
  `+0x1d0 = 0` (`008b42cc_FUN_008b42cc.c:4961-5014`).
* Carve, after all four updates (`008b42cc_FUN_008b42cc.c:5023-5186`):
  * east/west beams: 11×5 (`x ± 5`, `y ± 2`);
  * south/north beams: 5×11 (`x ± 2`, `y ± 5`).
* Collision (`008b42cc_FUN_008b42cc.c:5188-5484`): axis-aligned box test,
  **±4 px** around each beam's entity position
  (`|worm.x - sprite.x + 16| < 4` and the same in y); the owner is excluded
  (`local_8 != local_c`).

The beam asset is 16×16, not a long strip; the effect is four small
“drills” moving outward from the head, not four full-length beams. The laser
stays active (blocking a new cast) until the farthest tip has left the screen.

## Death sprite ("rip")

One sprite per worm; no list.

| Offset | Type | Meaning |
|---|---|---|
| `+0x1e4` | object* | sprite |
| `+0x1f8` | double | age (seconds) |

`FUN_0089e114` spawns it when a worm has no branch point left:

```c
// 0089e114_FUN_0089e114.c:63-76
*(undefined1 *)(param_1 + 4) = 0;
... reticle hidden, branch sprites hidden ...
FUN_0086cdb8(sprite, 0, ..., (int)(worm.x + 16));
FUN_0086cdb8(sprite, 1, ..., (int)(worm.y + 16 + 40));
... visible = 1
*(undefined4 *)(param_1 + 0x1f8) = 0;
FUN_008c0674((uint *)"death.mp3");
```

Reset size is 16×16, material `rip` (`0089e368_FUN_0089e368.c:306-354`).
Per frame while visible (`008b42cc_FUN_008b42cc.c:5489-5608`):

* `age += dt`;
* while age <= 1.0 s: drift by **3 px/s** in the death direction `+0x40`:
  `pos += dt * 3 * (cos,+sin)(+0x40)` (lines 5512-5560);
* size = `16 - 8*age` → **16×16 down to 8×8** over 1 s
  (lines 5561-5596);
* at age > 1.0 hide (lines 5598-5605).

## Integration of the external effect lists

These are documented in `09_entities.md`; their contract with this frame is:

| Call | List | What it does | Called after |
|---|---|---|---|
| `FUN_008bd87c` | `DAT_0092d0d4` | bonus fireballs: move 70 px/s, 33×33 carve, 7 px kill, random spin | `FUN_008b42cc` |
| `FUN_008bdd54` | `DAT_0092d0dc` | diggers: move 30 px/s in x, 16×18 carve, 8 px kill | fireballs |
| `FUN_008be250` | `DAT_0092d0e0` | xonix: draw one map column of value 12 per frame | diggers |
| `FUN_008be488` | `DAT_0092d0d8` | bombs: 2 s fuse, 0.5 s blast | xonix |
| `FUN_008a2734` | per-worm `+0x11f0` | teleporter reticle animation | bombs |

`FUN_008a2734` is included here because it is the only remaining per-frame
effect that is not in `FUN_008b42cc`:

```c
// 008a2734_FUN_008a2734.c:42-81
if (fVar4 <= *(double *)(worm + 0x1200)) {
  uVar1 = FUN_00802b54();          // random frame, see below
  local_c = clamp(uVar1, 0, 0x17);
  FUN_00803598(local_c, local_110); // "0".."23"
  ...
  FUN_00804c40(&local_10, "tele", local_10);
  FUN_0087783c(reticle_sprite, local_10);  // "tele00".."tele23"
}
else { +0x11f4 = 0; hide reticle; }
```

* The frame is deterministic: `clamp(round(24*(now - start)/(end - start)),
  0, 23)` (`0x8a2861`, constant `0x8a293c = 24.0`; start `+0x11f8`, end
  `+0x1200`), i.e. the 24 images play in order over the lifetime. No RNG is
  drawn. Materials are `tele00` … `tele23` (24×48).
* Lifetime: `+0x1200 = now + _DAT_0089d57c/FPS` = **1.0 s**
  (`00897ea8_FUN_00897ea8.c:1569-1572`; `_DAT_0089d57c` = 50).
* Spawned by job 15 at the teleport destination `+16/+56`, size 24×48,
  `tele00`, sound `teleport.mp3` (`00897ea8_FUN_00897ea8.c:1451-1572`).

## Round reset (`FUN_0089e368`) — effect-relevant part

All sprites are hidden and reset here before a round:

| Effect | Sprite field | Size | Material | Lines |
|---|---|---|---:|---|
| killer fireball | `+0x74` | 16×16 | `shot` | 253-301 |
| death rip | `+0x1e4` | 16×16 | `rip` | 306-354 |
| rocket (job 0xb) | `+0xed8` | 24×24 | `rocket1` | 359-406 |
| atomic idle (job 0xc) | `+0xed8` | 96×64 | `target` | 412-459 |
| laser 0/1 | `+0x17c+0,+4` | 12×12 | `laserh` | 467-563 |
| laser 2/3 | `+0x17c+8,+12` | 12×12 | `laserv` | 564-660 |
| virus ×65 | `+0x2d4[i]` | 12×12 | `virus1a` | 661-757 |
| shooter ×7 | `+0xa4[i]` | 10×10 | `tripple` | 758-854 |
| reticle | `+0x11f0` | (not set here) | (not set here) | 144-158 |

It also clears `+0xefc`, `+0xefd` and all 7 shot flags (`+0x168[0..6]`), and
hides the teleporter and both branch sprites. Virus slot flags `+0x7e8[]`
are hidden here but are not cleared by this function.

## Owner rules

| Effect | Owner field | Self-damage possible? | Evidence |
|---|---|---|---|
| atomic | none | **yes** | no `local_8 != local_c` check, 1013-1080 |
| rocket | `local_8` = worm index | **no** | 2162 |
| killer fireball | `local_8` = worm index | **no** | 2914-2920 |
| shooter shot | `local_8` = worm index | **no** | 3366-3372 |
| virus | `local_8` = worm index | **no** | 3844 |
| laser | `local_8` = worm index | **no** | 5303-5308 |
| digger | `+0x50` | **no** | `008bdd54_FUN_008bdd54.c:125-131` |
| bonus fireball | `+0x50` | **no** | `008bd87c_FUN_008bd87c.c:121-127` |
| bomb | none | **yes** | `008be488_FUN_008be488.c:130` |

No function in this scope compares player teams. Team play is implemented
by scoring/death rules elsewhere; effects damage teammates exactly like
enemies.

## Constants

| Address | Type | Value | Meaning |
|---|---|---:|---|
| `0x8b9784` | f32 | 12.0 | atomic blink step numerator (12/50 s) |
| `0x8b9794` | f32 | 32.0 | atomic cloud vertical offset |
| `0x8b9798` | f32 | 16.0 | sprite x anchor / y anchor part |
| `0x8b97b4` | f32 | 50.0 | atomic radius; also FPS base divisor |
| `0x8b97b8` | f32 | 2.5 | fireball/cloud animation step numerator |
| `0x8b97ec` | **ext80** | 0.8 | rocket speed coefficient |
| `0x8b97f8` | f32 | 2.0 | rocket steering coefficient / timeout radius |
| `0x8b97fc` | f32 | 0.0 | zero test |
| `0x8b9800` | f32 | −180.0 | rotation sign |
| `0x8b9804` | **ext80** | π | degrees/radians |
| `0x8b9810` | f32 | 180.0 | degrees/radians |
| `0x8b9814` | f32 | 40.0 | playfield top margin / y anchor part |
| `0x8b9818` | f32 | 7.0 | rocket impact radius |
| `0x8b9840` | f32 | −10.0 | lower screen bound |
| `0x8b9844` | f32 | 650.0 | right screen bound |
| `0x8b9848` | f32 | 490.0 | lower screen bound |
| `0x8b984c` | **ext80** | 0.03 | rocket explosion frame step |
| `0x8b9858` | f32 | 5.0 | shot kill radius / fireball carve half-size |
| `0x8b985c` | f32 | 150.0 | killer fireball speed |
| `0x8b9860` | f32 | 110.0 | shot speed |
| `0x8b9864` | f32 | 4.0 | shooter-shot carve half-size / laser hit box |
| `0x8b9868` | f32 | 80.0 | divisor in the virus walk term |
| `0x8b986c` | f32 | 10.0 | virus homing speed |
| `0x8b9870` | f32 | 6.0 | virus kill radius |
| `0x8b9874` | f32 | −8.0 | virus left/top crawl bound |
| `0x8b9878` | f32 | 616.0 | virus right crawl bound |
| `0x8b987c` | f32 | 416.0 | virus bottom crawl bound |
| `0x8b9880` | f32 | 100.0 | laser/virus speed |
| `0x8b9914` | **ext80** | 0.1 | laser animation step |
| `0x8b9920` | f32 | 1.0 | death age limit |
| `0x8b9924` | f32 | 3.0 | death drift speed |
| `0x8b9928` | f32 | 8.0 | death shrink rate |
| `0x89d57c` | f32 | 50.0 | reticle lifetime numerator |
| `0x89d5b0` | **ext80** | π | degrees/radians |
| `0x89d5c4` | f32 | 16.0 | sprite x anchor |
| `0x89d5c8` | f32 | 40.0 | playfield top margin |
| `0x89d5e4` | f32 | 9.0 | laser head offset |
| `0x89d718` | f32 | 300.0 | rocket initial aim distance |
| `0x89d78c` | f32 | 11.5 | shooter volley interval (frames) |

## Original quirks

1. **Atomic cloud is 2× its textures.** 64×96 BMPs are drawn at 128×192.
   This is deliberate in code, not a camera scale.
2. **Atomic has no flight.** It arms at the caster's branch point, blinks
   for 1.2 s, then detonates. Older notes that describe a launch are wrong.
3. **Atomic cloud is 32 px above the blast.** Damage and crater stay at the
   entity, so the visual cloud is not centred on the hole.
4. **Atomic damages its owner** and every frame of the 2.5 s cloud repeats
   the 50 px kill test (but not the crater).
5. **Rocket warhead cannot kill its owner.** The impact loop is guarded by
   `if (victim != rocket_owner)` (`008b42cc:2162`); targeting also excludes
   the owner. Killer fireball, shooter shots, viruses and lasers exclude their
   owner too; atomic, bomb never do.
6. **Rocket explosion is 32×32 for 25 frames of 0.03 s (0.75 s).** The
   24×24 value is the reset after the animation.
7. **Fireball and laser never reach their third frame.** `frame==2` is reset
   to 0 in the same tick, so fireball is 16/18 px and laser 12/14 px.
8. **Laser is four square tips**, not four long beams.
9. **Death rip shrinks 16→8** while drifting at 3 px/s for 1 s.
10. **Rocket explosion start clears worm slot 1's frame**, not the rocket's
    own (see Atomic bomb and Rocket).
11. **Virus branch-point owner test compares the owner with the slot index**
    (`008b42cc:3917`), harmless because a virus owner has no branches.

## Open questions

1. **Sprite origin semantics.** All offsets above are the values passed to
   `FUN_0086cdb8`. GLScene may interpret `Position` as the sprite centre.
   The relative offsets (cloud 32 px above entity, etc.) are certain; the
   absolute top-left box needs a live capture. Evidence needed: capture a
   rocket/atomic cloud over a known map pixel.
2. **Atomic target `96×64`.** The round reset sets 96×64 but the sprite is
   hidden and the first cast changes it to 48×48. No code path in this
   function makes 96×64 visible. Confirm with a capture of a job-0xc worm
   immediately after round reset.
3. **Virus perimeter direction.** The four state transitions are clear, but
   the code does not use a single clockwise rule for the first/last edge; the
   exact bounce order at the top-left corner should be checked with a capture
   (see `09_entities.md`).
4. **`_DAT_008b9868` = 80.0** is used in the virus spawn block
   (`00897ea8_FUN_00897ea8.c:1570` etc) as a divisor, but its role is not
   needed by `FUN_008b42cc`; verify in `06_jobs.md`.

## Port impact

* Any port code that draws the atomic cloud at the BMP size (64×96) must
  change to 128×192 and offset the cloud 32 px above the damage centre.
* Laser code that draws long beams or rotates `laserh`/`laserv` must become
  four small square tips growing 12↔14 px and moving outward at 100 px/s.
* Fireball growth must stop at 18; laser growth must stop at 14.
* Rocket explosions must be 32×32 for up to 25 frames at 0.03 s; the 24×24
  reset is only the post-animation size.
* Add owner-hit rules exactly as in the table above; do not "fix" the atomic
  and bomb self-damage in the parity build; record any intentional change in
  `15_deviations.md`.

## Legacy-matching complexity (port)

* `entities.rs::update_virus`: the original's per-slot order (walk, homing,
  carve, kill, four sequential edge tests, four sequential crawl `if`s) is kept
  verbatim because later tests override earlier ones and a state change moves
  again in the same frame. A `match` on the state would be simpler but changes
  trajectories at the corners. `update` also sorts viruses by (owner, slot) to
  keep the RNG draw order.
* `entities.rs::pull`: unclamped step (overshoot and swing-back of the rocket
  aim point). A clamped step would be simpler but removes the aim jitter.
* `entities.rs::Rocket::{frame, shown}` and `reset_slot_one_frame`: reproduce
  the slot-1 `+0xef8` bug and the "material only changes on ticks" rule. A plain
  `frame` field would be simpler but shortens/alters the explosion and drops
  the atomic side effect.
* `entities.rs::carve_rect`: bounds rounded separately with ties-to-even
  (x87 `FISTP`), which differs from rounding the centre only at x.5.
* `entities.rs::strike`: head then every branch independently, shared by all
  effects.
* Sprite positions of the original are float32 in the sprite object; the port
  keeps `f64`. The difference is below 1e-3 px and only changes a carve edge at
  exact `.5` boundaries.

## Implementation checklist

* [ ] Atomic arm: `target` 48×48, rotation 0, position `(branch.x+16, branch.y+56)`, sound `atomicalarm.mp3`, frame=200.
* [ ] Atomic blink: 0.24 s per frame; visible on even, hidden on odd; frames 200..204; detonate at >204.
* [ ] Atomic detonation: material library `+0x324`, name `"01"`, size 128×192, sprite y −= 32, sound `atomovka.mp3`.
* [ ] Atomic cloud: 0.05 s per step, frame += 2 (`"03"`…`"99"`), 2.5 s total, then hide.
* [ ] Atomic damage every cloud frame + detonation frame: circle radius 50 at `+0xee0/+0xee8`, map clear radius 50; owner included.
* [ ] Rocket spawn: `rocket.mp3`, position = branch point, aim 5 px ahead; nearest enemy target.
* [ ] Rocket flight: aim point 80 px/s toward target; body 40 px/s toward aim; 0.05 s frame cycle `rocket1,rocket2,rocket3,rocket2`; 24×24.
* [ ] Rocket rotation: exact `gl_rotation` formula (atan, ±180/π, +180 when dx<=0).
* [ ] Rocket impact: 7 px, any other worm and branch points, owner **excluded**; 32×32 `"000"`, `rocketboom.mp3`, then 25 frames at 0.03 s; hide and reset 24×24 after frame 24.
* [ ] Rocket timeout: within 2 px of aim point, same 32×32 explosion, no damage.
* [ ] Rocket bounds: sprite outside [−10,650]×[−10,490] → hide, deactivate.
* [ ] Killer fireball: spawn 7 px ahead, 150 px/s, 16/18 px every 0.1 s, 7 px kill, 11×11 carve, bounds [−10,650]×[−10,490].
* [ ] Shooter: 7 slots, 10×10 `tripple`, 110 px/s, 5 px kill, 9×9 carve, 0.23 s between volley slots, bounds [−10,650]×[−10,490], sound `gulomet.mp3`.
* [ ] Viruses: 65 slots, 12×12, 0.02..0.06 s frame step, 16-frame ping-pong material table, 100 px/s perimeter crawl, 6 px kill, 11×11 carve; job 20 homing 10 px/s.
* [ ] Laser: 4 sprites 12×12 `laserh`/`laserv`, start `(head.x+16±9, head.y+56)` / `(head.x+16, head.y+56±9)`, 12/14 px, 0.1 s step, 100 px/s, 11×5 or 5×11 carve, ±4 px hit box, owner excluded, end when all four tips leave [−10,650]×[−10,490].
* [ ] Death: `rip` 16×16, 3 px/s drift along `+0x40`, shrink `16−8t`, hide after 1 s, `death.mp3`.
* [ ] Reticle: `tele00`..`tele23`, 24×48, random frame every frame, 1.0 s lifetime, `teleport.mp3`.
* [ ] Preserve the original owner/team behaviour exactly; list any change in `15_deviations.md`.
