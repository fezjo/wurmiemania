> **SUPERSEDED — DO NOT USE AS EVIDENCE (2026-11-27).**
>
> This document was written before the documentation-first rewrite. It contains
> unverified claims and at least one accepted-as-wrong section (menu hover).
> The authoritative, citation-backed reference is now `docs/original/`.
> Keep this file only as a pointer; verify every claim against the decompiled
> code before using it.

# WurmieMania — Global simulation, bonuses, entities and round flow

Reverse-engineering notes for a faithful Rust port.
Sources: `/home/fezjo/Games/wurmiemania/WurmieMania.exe` (PE32 i386, image base `0x800000`),
Ghidra output in `analysis/decomp/decomp2/`, manual in `docs/manual_html/`.

All addresses are virtual addresses in the EXE. Data addresses in the `0x8c2000…0x930000`
range are zero-initialised at load (BSS) unless noted.

---

## 0. Corrections to the assumptions in the task

Several of the task's identifications are wrong; the actual map is:

| Task assumption | Reality |
|---|---|
| `FUN_008bd87c` = bonus pickup/spawn/update | **`FUN_008bd87c` is the *fireball* effect-list update** (list `DAT_0092d0d4`). It moves fireballs, carves the map, cuts/kills worms, spins the sprite and deletes off-screen items. |
| bonus logic | `FUN_008a1894` (`0x8a1894`) is the per-slot **bonus spawn/idle/pickup-animation state machine**; `FUN_0089f610` (`0x89f610`) **applies a bonus** to a worm. They are called from `FUN_008a60e0` (state 1) after `FUN_008b42cc`. |
| `FUN_008be488` = generic entity update | `FUN_008be488` = **bombs** list (`DAT_0092d0d8`). |
| `FUN_008bdd54` | **digger** list (`DAT_0092d0dc`). |
| `FUN_008be250` | **xonix** list (`DAT_0092d0e0`). |
| `FUN_008b9ae4` = bonus/effect reset | It is **only a config loader** (`wurmiemania.cfg`, 0xA4 bytes → `0x9084cc`). Real resets are `FUN_0089e368`, `FUN_008a2354`, and the round-start block of `FUN_008a60e0`. |

`FUN_008b42cc`, `FUN_008bd87c`, `FUN_008bdd54`, `FUN_008be250`, `FUN_008be488`,
`FUN_0089e368` are all **parameterless `procedure`s**; the “parameters” Ghidra shows are
stale register values (`eax/edx/ecx`) and must be ignored.

---

## 1. Frame order (authoritative)

`FUN_00896c10` (GLScene frame hook) computes

```
now      = high-resolution time (seconds, double)   // DAT_008c8a4c / DAT_008c8a50 (lo/hi dword)
dt       = now - previous_now                        // _DAT_008c8a44 (double)
```

`dt` is **not clamped** here (`FUN_00896c10 @ 0x896c10`).
`FUN_00897ea8` internally clamps the *movement* dt: at entry it does
`fld [0x89d56c] (=0.1); fcomp dt; jae skip` and if `dt > 0.1 s` it replaces dt with the
double `0.01` (`0x897eb3…0x897ece`). This is the only dt clamp; effect timers in
`FUN_008b42cc` use the raw `dt`.

Then `FUN_008a60e0` runs the game state machine. In state `1` (= playing, `DAT_00905354 == 1`):

```
1. current speed:  _DAT_00905368 = speed_setting (double, px/s), 50 = "speed 50"
2. for i = 0..11: if worm[i].alive: FUN_00897ea8(worm[i], dt)     // per-worm move/trail/death
3. FUN_008b42cc()                                                  // global effects/collisions
4. for slot = 0 .. DAT_0092d100:  FUN_008a1894(bonus slot)         // bonus spawn/idle/pickup anim
5. FUN_008bd87c()                                                  // fireballs
6. FUN_008bdd54()                                                  // diggers
7. FUN_008be250()                                                  // xonix
8. FUN_008be488()                                                  // bombs
9. FUN_008a2734()                                                  // teleporter reticle animation
10. win check:
      if !team_mode  { if alive_worms()  < 2 -> state=6; FUN_0089e368() }
      else           { if alive_teams()  < 2 -> state=6; FUN_0089e368() }
```
(call sequence verified at `0x8a6af2…0x8a6c8e`).

Consequences for the port:
* Effects do not tick outside state 1 (pauses, countdown, round-over, menus).
* All effect lifetimes are expressed in real seconds; most *animation* rates are divided by
  the global speed so that animation speed scales with the “speed” setting.
* Movement, carting, kills and drawing are interleaved; a worm that dies in step 2 is already
  dead when step 3 runs.

---

## 2. Coordinate systems

* Map: `uint8 map[608*408]` at `0x8c8a54`. Index = `y*608 + x`, `0xFF` = empty,
  `0..11` = worm trail owner index, `12 (0x0C)` = xonix wall (neutral).
* Game coordinates (“entity space”): x grows right, y grows down.
  Worm head is `(worm+0x20, worm+0x28)`; the *next* head (after this frame's move) is
  `(worm+0x30, worm+0x38)`.
* Sprite (GLScene) space: `spriteX = entityX + 16`, `spriteY = entityY + 56`
  (constants `0x8b9798 = 16.0`, `0x8b9814 = 40.0` in `FUN_008b42cc`).
  This is used almost everywhere except a few special cases listed below (xonix, bonus beam).
* World bounds used by the effect code are expressed in *sprite* coordinates, hence they look
  asymmetric when converted to entity coordinates (see each entity below).

Helpers used by the engine (semantics):
`FUN_0086cdb8(posObj, 0|1, _, int)` = set world X/Y of a sprite; `FUN_00888cbc/ce4(sprite,…)`
= set width/height; `FUN_00888d0c(sprite,…)` = set rotation (degrees);
`FUN_0087783c(material, name)` = set material by library name;
`FUN_008777fc(material, lib)` = set material library; `[sprite.vtable+0x3C](sprite, bool)` =
set `Visible`; `FUN_008c0674(name)` = play sound.

---

## 3. Global data structures

### 3.1 Worms — `TCerv`, size `0x1254`, pointers at `0x905370 + i*4`

There are **13** `TCerv` objects: indices 0..11 are the 12 players; index **12 is a dummy**
created together with them (`FUN_00895d90` creates 0..12, loop ends with `uStack_c == 0xD`).
The xonix writes map value `12`, so that dummy's trail colour (`+0x50`) is used by the
renderer for xonix walls. All gameplay loops run only 0..11 (or 0..12 with an explicit
`if (0xC < i)` range check).

Only fields used by the functions documented here. “?” = observed but meaning not fully
proven; do not rely on it for unrelated features.

| Offset | Type | Meaning |
|---|---|---|
| `+0x04` | u8 | alive flag (1 = alive) |
| `+0x08/+0x10` | double | tail end point (x,y) |
| `+0x18` | double | tail end heading angle (degrees) |
| `+0x20/+0x28` | double | head point (x,y) — collision reference for effects |
| `+0x30/+0x38` | double | next head point (x,y) — painted/collision-checked this frame, pickup test point |
| `+0x40` | double | heading angle, degrees (0 = +x, 90 = +y) |
| `+0x48` | u8 | player index 0..11 |
| `+0x4c` | TColor | player colour (BGR) |
| `+0x50` | TColor | trail colour used by renderer |
| `+0x54/+0x55` | u8 | steer left / steer right |
| `+0x56..0x58` | u8 | per-player control ids copied from settings |
| `+0x59` | u8 | “fire held / ability active” gate (the big switch in `FUN_00897ea8` only runs when 1) |
| `+0x60` | double | current speed copied from `_DAT_00905368` |
| `+0x68` | double | **mana pool** (starts 0, no clamp, shown as “points”) |
| `+0x70` | u8 | **job id** 1..20 (see §7) |
| `+0x71/+0x72` | u8 | ? |
| `+0x74` | ptr | killer-fireball sprite |
| `+0x78/+0x80` | double | killer-fireball position |
| `+0x88` | double | killer-fireball angle (degrees, constant while flying) |
| `+0x90` | u8 | killer-fireball active |
| `+0x98` | double | killer-fireball animation timer |
| `+0xa0` | u8 | killer-fireball animation frame (0..2) |
| `+0xa4 + i*4`, i=0..6 | ptr | shooter-shot sprites (7) |
| `+0xc0 + i*8` | double | shooter-shot x (7) |
| `+0xf8 + i*8` | double | shooter-shot y (7) |
| `+0x130 + i*8` | double | shooter-shot angle (7) |
| `+0x168 + i` | u8 | shooter-shot active (7) |
| `+0x170` | double | shooter next-shot time |
| `+0x179` | u8 | shooter volley in progress |
| `+0x17a` | u8 | shooter current shot index 0..6 |
| `+0x17c..+0x188` | ptr | 4 laser sprites: right, left, down, up |
| `+0x1d0` | u8 | laser active |
| `+0x1d8` | double | laser animation timer |
| `+0x1e0` | u8 | laser frame 0..2 |
| `+0x1e4` | ptr | death (“rip”) sprite |
| `+0x1f8` | double | death animation timer |
| `+0x200 + i`, i=0..4 | u8 | extra body segment active (multiplier/reproducer) |
| `+0x208 + i*8` | double | segment x |
| `+0x230 + i*8` | double | segment y |
| `+0x258 + i*8` | double | segment “z” (used as its own motion angle / thickness) |
| `+0x280/+0x2a8 + i*8` | double | copies of segment x/y at creation |
| `+0x2d0` | u8 | segments initialised |
| `+0x2d4 + i*4`, i=0..63 | ptr | virus sprites (64) |
| `+0x3d8 + i*8` | double | virus x |
| `+0x5e0 + i*8` | double | virus y |
| `+0x7e8 + i` | u8 | virus active |
| `+0x830 + i*8` | double | virus animation timer |
| `+0xa38 + i*8` | double | virus animation interval |
| `+0xc40 + i` | u8 | virus animation frame 0..15 |
| `+0xc84 + i*4` | int | virus random-walk base vx (position-biased, §4.E) |
| `+0xd88 + i*4` | int | virus random-walk base vy (position-biased, §4.E) |
| `+0xe8c + i` | u8 | virus edge/bounce state 0..4 |
| `+0xed0` | string | virus material suffix, one letter `a`..`l` (per worm) |
| `+0xed4` | u8 | virus-controller mode enabled |
| `+0xed5` | u8 | virus-controller “follow” currently on |
| `+0xed8` | ptr | rocket / atomic-bomb sprite |
| `+0xee0/+0xee8` | double | rocket position / atomic bomb position |
| `+0xef0` | double | rocket/atomic timer |
| `+0xef8` | int | rocket frame 0..3 / atomic frame (200..204, then 1..99) |
| `+0xefc` | u8 | rocket active |
| `+0xefd` | u8 | rocket homing phase (1 = flying, 0 = exploding) |
| `+0xf00/+0xf08` | double | rocket aim point |
| `+0xf10/+0xf18` | double | rocket target point |
| `+0xf20` | u8 | atomic bomb active |
| `+0xf24` | int | shuffled starting order |
| `+0xf28` | u8 | speed-up/slow-down bonus active |
| `+0xf30` | double | speed bonus start time |
| `+0xf38` | double | speed bonus multiplier (2.0 or 0.5) |
| `+0xf40..0xf45` | u8 | input state (prev/left, prev/right, prev/fire, cur/left, cur/right, cur/fire) |
| `+0xf50/+0xf60` | double | per-job random cooldown timers |
| `+0xed8` etc. | | |
| `+0x11f0` | ptr | teleport reticle sprite |
| `+0x11f4` | u8 | teleport reticle active |
| `+0x11f8/+0x11fc` | double | teleport start time |
| `+0x1200` | double | teleport end time |
| `+0x120c/+0x1210` | ptr | worm body sprites (hidden while infernal/pauser) |
| `+0x1214/+0x1218` | ptr | infernal flame sprites |
| `+0x1230/+0x1238` | double | infernal flame angles (deg, 300 °/s) |
| `+0x1240` | int | thicker active (0/1) |
| `+0x1248` | double | thicker radius, 0..16 |
| `+0x124c` | double | thicker radius timer |
| `+0x1250` | u8 | anti-virus bonus active (this round) |
| `+0x1251` | u8 | anti-rocket bonus active (this round) |

Worm object layout was cross-checked in `FUN_00897ea8`, `FUN_0089e114`, `FUN_008b42cc`,
`FUN_0089f610`, `FUN_008be488`, `FUN_008a2354`.

### 3.2 Effect lists (`TList`, Delphi)

Created in `FUN_00895d90` (`0x895d90:149…153`), all `TList.Create` (`FUN_00894904`), cleared at
round start (`FUN_008a60e0:573…576`) and at match cleanup.

| Global | Address | Update function | Contents |
|---|---|---|---|
| `DAT_0092d0d4` | `0x92d0d4` | `FUN_008bd87c` | fireballs (Fireball bonus) |
| `DAT_0092d0dc` | `0x92d0dc` | `FUN_008bdd54` | diggers |
| `DAT_0092d0e0` | `0x92d0e0` | `FUN_008be250` | xonix |
| `DAT_0092d0d8` | `0x92d0d8` | `FUN_008be488` | bombs |
| `DAT_009054b0` | `0x9054b0` | — | UI text objects (not simulation) |

TList layout: `+0` vtable, `+4` head item, `+8` tail item, `+0xC` count. Item layout
(observed across all four lists; only the fields each list uses are meaningful):
`+0` vtable, `+4` next, `+8` prev, `+0x38` sprite object, `+0x40` double vx,
`+0x48` double vy, `+0x50` u32 owner worm index, `+0x58/+0x5c` double start/creation time,
`+0x60` int frame/state, `+0x64` u8 “already processed this frame” flag,
`+0x68` int bomb state (bombs only).

Deletion helper: `FUN_00894bb8(list, index)` removes item #index from the list
(`0x894bb8`). Add helper: `FUN_008949d8(list, …)` (arguments are passed to the item
constructor; the game always passes zeros, then fills the fields manually).

Because an item can be deleted while iterating, all four update loops use this pattern:

```
for item in list: item.vis = 0
i = 0; item = list.head
while item:
   if item.vis: i += 1; item = item.next; continue   // already handled
   item.vis = 1
   ... update ...
   if should_delete:
        FUN_00894bb8(list, i)   // i = current index
        i = 0; item = list.head // restart from head
   else:
        i += 1; item = item.next
```

### 3.3 Sprite object layout (GLScene)

`+0x44` position object (`+0x18` float x, `+0x1c` float y); `+0x64` byte `Visible`
(Ghidra exposes it as the raw field); `+0x90` material; `+0x98` width float; `+0x9c`
height float; `+0xa0` rotation float (degrees); vtable `+0x3c` = `SetVisible(bool)`.
(The item flag at `+0x64` mentioned in §3.2 is the same offset in the *list item*,
not the sprite; do not confuse the two objects.)

### 3.4 Global simulation globals

| Global | Type | Meaning |
|---|---|---|
| `_DAT_00905368` | double | current speed (px/s), set each frame from the speed setting; 50 by default |
| `_DAT_008c8a44` | double | frame delta time (s) |
| `_DAT_008c8a4c`/`DAT_008c8a50` | double | current time (lo/hi dword) |
| `_DAT_008c8a3c`/`DAT_008c8a40` | double | previous time |
| `DAT_0092d100` | int | active players − 1 → number of bonus slots − 1 (0..11) |
| `DAT_0092d39c` | int | max simultaneous “special” bonuses = `players/2` (integer) |
| `DAT_0092d394` | int | number of anti-rocket bonuses spawned/used this round |
| `_DAT_0092d398` | int | number of anti-virus bonuses spawned/used this round |
| `DAT_0092d124` | double | bomb placement distance = `100.0 / speed` |
| `DAT_0092cf94` | u8 | 0 = deathmatch, 1 = team game |
| `DAT_0092cf64` | int[12] | score (round wins) per player |
| `DAT_0092cf98` | int[4] | score (round wins) per team |
| `DAT_0092cf28` | int | remaining games in the match |
| `DAT_0092d144`/`_DAT_0092d148` | u8 / double | bomb sound cooldown armed / end time |
| `DAT_0092d150`/`_DAT_0092d154` | u8 / double | fireball sound cooldown |
| `DAT_0092d15c`/`_DAT_0092d160` | u8 / double | infernal sound cooldown |
| `DAT_0092d168`/`_DAT_0092d16c` | u8 / double | erector sound cooldown |
| `DAT_0092d174`/`_DAT_0092d178` | u8 / double | thicker sound cooldown |
| `DAT_0090855c` | u8 | “bonuses ON” switch (0 ⇒ bonus system entirely skipped) |
| `0x9084cc` | 12×12 bytes | per-player settings (see §7.1) |
| `0x908d88 + i*4` | ptr[12] | bonus “beam” sprite (96×192) |
| `0x908db8 + i*4` | ptr[12] | bonus “icon” sprite (16×16) |
| `0x908de8 + i*8` | struct[12] | bonus slot struct (8 bytes) |
| `0x908e48 + i` | u8[12] | bonus slot state 0..10 |
| `0x908e54 + i` | u8[12] | bonus slot type 0..10 |
| `0x908e60 + i*8` | int[12] | bonus slot x |
| `0x908ec0 + i*4` | int[12] | bonus slot y |
| `0x908ef0 + i*4` | int[12] | bonus slot ? (passed but unused by the state machine) |

---

## 4. `FUN_008b42cc` — global effect update (0x8b42cc, 21 610 bytes)

Called once per playing frame after all worms moved. It contains **seven independent
per-worm/global sections** executed in this order. Sections A–B loop over all 12 worms;
C–F loop over worms and their sub-slots; G loops over worms.

### 4.0 Helpers/conventions used in all sections

* `dt = _DAT_008c8a44`
* `speed = _DAT_00905368`
* All “interval” timers use the pattern

  ```
  timer += dt
  while timer > interval_base/speed:
      timer -= interval_base/speed
      ++frame
      ...
  ```

  so `interval_base/speed` seconds per frame.
* Sprite position = `(entityX+16, entityY+56)` unless stated.
* Collision distance is always measured in entity coordinates against the worm **head**
  `(worm+0x20/+0x28)` and the 5 body segments `(worm+0x208+i*8, +0x230+i*8)`.
* A hit on a worm calls `FUN_0089e114(worm)`; a hit on a segment calls
  `FUN_0089e340(worm, i)` (see §9).
* Entity kills do not award score; there is no per-kill attribution anywhere.

---

### 4.A Atomic bomb (job 12) — `0x8b4324 … 0x8b4ca3`

Per worm with `worm+0xf20 != 0`:

```
timer(+0xef0) += dt

if frame(+0xef8) > 199:                  // “target / detonation / cloud” phase
    while timer > 12.0/speed:            // 0x8b9784 = 12.0
        timer -= 12.0/speed
        frame += 1
    if frame <= 204:                     // 0xCC
        material = zero-pad2(decimal(frame))   // "200".."204" (no such materials;
                                               // the spawn material "target" stays)
        [continue with next worm]
    else:                                // frame == 205 → detonate
        frame = 1
        timer = 0
        material = zero-pad2("1") = "01"
        sprite.y -= 32                   // 0x8b9794 = 32.0
        sound "atomovka.mp3"
        // then fall through to damage
    // damage & map carve (only on the detonation tick)
    clear map: for all cells in [x-50..x+50]×[y-50..y+50]
               if distance(cell, bombPos) < 50: map[cell] = 0xFF
    for every alive worm w:
        if distance(w.head, bombPos) < 50: FUN_0089e114(w)
        for i in 0..4: if segment active and distance(seg, bombPos) < 50:
                            FUN_0089e340(w, i)
    // NOTE: no owner check: the atomic bomber can kill itself.
else:                                     // frame < 200 → flight/cloud animation
    if frame < 100:
        while timer > 2.5/speed:          // 0x8b97b8 = 2.5
            timer -= 2.5/speed
            frame += 2                    // 1,3,5,…,99
        if frame < 100:
            material = zero-pad2(decimal(frame))   // "01" … "99" (odd)
        else:
            worm+0xf20 = 0
            sprite.Visible = false
```

Spawn (job 12, `FUN_00897ea8` case 0xC) sets `+0xf20=1`,
`+0xee0/+0xee8 = +0x30/+0x38` (the *next* head), `frame=200`, `timer=0`, sprite material
`"target"`, size 48×48, visible,
`+0xf80=1`, sound `"atomicalarm.mp3"`; mana −40.
Detonation happens **1.2 s** after spawn at speed 50 (5 × 12/50 s), the expanding cloud
lasts **2.45 s** (49 × 2.5/50 s), then the sprite hides.

Sprite: `+0xed8`; size 48×48 (target), 128×192 (cloud, set on detonation), 24×24 is the
post-reset default (`FUN_0089e368`).

---

### 4.B Rocket launcher (job 11) — `0x8b4ca8 … 0x8b6154`

Per worm with `worm+0xefc != 0`.

**Phase 1 — flying (`+0xefd != 0`)**

```
timer += dt
while timer > 2.5/speed:
    timer -= 2.5/speed
    frame = (frame+1) & 3
    material = ["rocket1","rocket2","rocket3","rocket2"][frame]     // 0x8b97c0/cc/d0

target = nearest point belonging to another alive worm, excluding worms with +0x1251
         (anti-rocket); candidate points are the head (+0x20) and the 5 segments;
         distance measured from the rocket position (+0xee0/+0xee8).
         Store → +0xf10/+0xf18.

// aim point (+0xf00/+0xf08) moves toward target at 1.6*speed*dt  (0.8 [ext 0x8b97ec] * 2.0 [0x8b97f8])
aim += normalize(target - aim) * (1.6 * speed * dt)
// rocket moves toward aim point at 0.8*speed*dt
pos += normalize(aim - pos) * (0.8 * speed * dt)

rotation = degrees(atan2(aim.y-pos.y, aim.x-pos.x)) mapped to GLScene:
   dx = aim.x-pos.x;  if dx == 0: dx = 0.001
   slope = (aim.y-pos.y)/dx
   if dx <= 0: rot = atan(-slope)*180/pi + 180
   else:       rot = atan(slope)*(-180)/pi

sprite.pos = pos + (16,56)

if distance(target, pos) < 2.0  (0x8b97f8)              -> explode
if distance(worm.head/segment, pos) < 7.0 (0x8b9818):      // for all other worms
        FUN_0089e114 / FUN_0089e340; explode
if sprite out of bounds: x < -10, x > 650, y < -10, y > 490  (0x8b9840/44/48)
        -> +0xefc = 0; sprite.Visible = false

explode:
        +0xefd = 0; timer = 0; frame = 0
        material = "000"; size 32×32; sound "rocketboom.mp3"
        (sprite stays at the last position)
```
The rocket does **not** carve the map; it only kills/cuts.
It is not stopped by walls.

**Phase 2 — explosion (`+0xefd == 0`, `+0xefc != 0`)**

```
timer += dt
while timer > 0.03:          // extended constant 0x8b984c = 0.03 s, NOT speed-scaled
    timer -= 0.03
    frame += 1
if frame > 24:
    +0xefc = 0
    sprite.Visible = false
    material = material_lib_entry(DAT_008c87b4+0x320); size 24×24
else:
    material = zero-pad3(decimal(frame))    // "000".."024" → textures e0001_000..024
```

Spawn (`FUN_00897ea8` case 0xB): `+0xefc=1`, `+0xefd=1`,
`pos = +0x30/+0x38` (the *next* head), `aim = +0x20/+0x28 + 5.0*(cos,sin)`
(`0x89d578=5`), `target = +0x20/+0x28 + 300*(cos,sin)` (placeholder, immediately replaced
by the nearest-enemy search),
`timer=0`, `frame=0`, sprite material `"target"`, size 48×48, visible,
sound `"rocket.mp3"`; mana −40.
Rocket sprite = `+0xed8`.

---

### 4.C Killer fireball (job 6) — `0x8b6166 … 0x8b6600` (loop ends `0x8b6600`)

Per worm with `worm+0x90 != 0`:

```
timer(+0x98) += dt
while timer > 5.0/speed:              // 0x8b9858 = 5.0
    timer -= 5.0/speed
    frame(+0xa0) = (frame+1) % 3
    sprite.width = sprite.height = 16 + 2*frame     // 16,18,20

angle = +0x88 (constant, set at spawn)
pos(+0x78/+0x80) += (cos(angle), sin(angle)) * (150 * speed * dt / 50)   // 3*speed px/s
sprite.pos = pos + (16,56)

// carve 11×11 around pos
for x in round(pos.x-5) .. round(pos.x+5):
  for y in round(pos.y-5) .. round(pos.y+5):
     if in map: map[y*608+x] = 0xFF

for every alive worm w with w.index != owner:
    if distance(w.head, pos) < 7.0: FUN_0089e114(w)
    for i in 0..4: if segment active and distance(seg,pos) < 7.0: FUN_0089e340(w,i)

if sprite out of bounds: x < -10, x > 650, y < -10, y > 490
    +0x90 = 0; sprite.Visible = false
```

Spawn (`FUN_00897ea8` case 6): `pos = head + 7*(cos,sin)` (`0x89d5c0=7`),
`angle = worm.heading`, `+0x90=1`, `timer=0`, `frame=0`, sprite visible,
sound `"fireball.mp3"`; mana −20 (only when `+0x90 == 0`).
Sprite: `+0x74`, material default `"shot"`, size 16..20.
The owner is immune (`local_8 != local_c` check before the damage call); a teammate is not.

---

### 4.D Shooter volley (job 16) — `0x8b660a … 0x8b70e6`

Two passes.

**Pass 1 — move/bounds** for each worm, each shot `i = 0..6` with `worm+0x168+i != 0`:

```
angle = +0x130+i*8
pos.x(+0xc0+i*8) += cos(angle) * (110 * speed * dt / 50)     // 2.2*speed px/s, 0x8b9860=110
pos.y(+0xf8+i*8) += sin(angle) * (110 * speed * dt / 50)
sprite.pos = pos + (16,56)

if sprite out of bounds: x<-10, x>650, y<-10, y>490:
    sprite.Visible = false
    +0x168+i = 0
```

**Pass 2 — collision/carve** for each active shot:

```
for x in round(pos.x-5)..round(pos.x+5):
  for y in round(pos.y-5)..round(pos.y+5):
     if in map: map[y*608+x] = 0xFF

for every other alive worm w:
    if distance(w.head, pos) < 5.0: FUN_0089e114(w)
    for i 0..4: if segment and distance < 5.0: FUN_0089e340(w,i)
```

Spawn (`FUN_00897ea8` case 0x10): first shot immediately at
`head + 7*(cos,sin)` with `angle = worm.heading`, then while the volley flag
`+0x179` is set, one new shot every `11.5/speed` s (`0x89d78c=11.5`) using the *current*
heading, until 7 shots are fired. Mana cost 40 per volley (`+0x68 -= 40` each frame while
`+0x179==0` and no shot is active). Can't start a new volley while any of the 7 shots is
active (`FUN_00897ba0`). Sound `"gulomet.mp3"`.
Sprites `+0xa4+i*4`, material `"tripple"`, size 10×10.

---

### 4.E Viruses (jobs 9 / 20) — `0x8b70f1 … 0x8b8af1`

For each worm, 64 virus slots (`i = 0..63`), only if `worm+0x7e8+i != 0`.

**Animation** (always):
```
timer(+0x830+i*8) += dt
while timer >= interval(+0xa38+i*8):
    timer -= interval
    frame(+0xc40+i) = (frame+1) & 0x0F      // 0..15
material = "virus" + frame_to_sprite(frame) + worm.suffix(+0xed0)
```
`frame_to_sprite`: frame 0,8→1; 1,7→2; 2,6→3; 3,5→4; 4→5; 9,15→6; 10,14→7; 11,13→8; 12→9.
(The suffix letter `a`..`l` is assigned per worm at spawn, so the sprite material is e.g.
`"virus1a"`.) Sprite size 12×12.

**Motion**
```
if edge_state(+0xe8c+i) == 0:                       // free random walk
    vx = Random(0xE40) + (+0xc84+i*4) - 0x720       // Random(3648)+base-1824
    vy = Random(0x990) + (+0xd88+i*4) - 0x4C8       // Random(2448)+base-1224
    x  += vx * (speed/50) * 2.0 * dt / 80.0         // 0x8b97f8=2, 0x8b9868=80
    y  += vy * (speed/50) * 2.0 * dt / 80.0
else:                                              // edge circulation
    state 1: y -= 100*dt; if y < -8  then state=2
    state 3: y += 100*dt; if y > 416 then state=4
    state 2: x += 100*dt; if x > 616 then state=3
    state 4: x -= 100*dt; if x+16 < -10 then { active=0; sprite.Visible=false }
    // then re-evaluate the four edge tests (in this order) and assign state 1..4:
    if x < -8   -> 1
    if x > 616  -> 3
    if y < -8   -> 2
    if y > 416  -> 4
```

**Virus-controller homing** (job 20, `+0xed4 != 0 && +0xed5 == 0`):
```
d = distance(worm.head(+0x30/+0x38), viruspos)
viruspos += (worm.head - viruspos) * (10 * speed/50 * dt) / d     // 0.2*speed px/s
```

**Collision & carve** (after the motion, still per virus):
```
for x in round(x-5)..round(x+5):
  for y in round(y-5)..round(y+5): map[y*608+x]=0xFF      // 11×11

for every alive worm w != owner:
    if w+0x1250 (anti-virus): skip
    if distance(w.head, viruspos) < 6.0 (0x8b9870): FUN_0089e114(w)
    for i 0..4: if segment and distance < 6.0: FUN_0089e340(w,i)
```
Spawn (`FUN_00897ea8` case 9 / 0x14):
* job 9 (Virus infester): requires ≥16 free slots; costs 80 mana; spawns **16** viruses
  on a circle of radius 24 (`0x89d630`) around the head, spaced 22.5° apart (`0x89d62c`).
  `interval = 0.02 + Random(5)/100` (0.02..0.06 s; ext `0x89d638 = 0.02`, `0x89d634 = 100`).
  Base random-walk velocities (stored at `+0xc84/+0xd88`) are position-biased:
  `base_vx = Random(200) + round(304.0 - worm.head.x) - 100` (`0x89d644 = 304.0`),
  `base_vy = Random(200) + round(204.0 - worm.head.y) - 100` (`0x89d648 = 204.0`).
  So near the horizontal/vertical centre the base is ≈ −100..99, and near an edge it
  biases back toward the centre. `edge_state=0`, material `"virus1"`.
  Then sets worm suffix letter per worm index (0→`a`, 1→`b`, …, 11→`l`, stored at `+0xed0`).
* job 20 (Virus controller): counts free slots only among the **first 24** slots
  (`i = 0..23`). If all 24 are free (count == 24) it costs 80 and spawns **24** viruses
  on a circle of radius 32 (`0x89d7a4 = 32`) spaced 15° apart (24×15° = 360°) and sets
  `+0xed4=1,+0xed5=1`. If any of the first 24 slots is occupied it costs 40 and merely
  toggles `+0xed5` (follow mode on/off). This means the “24 free slots” test is a quirk:
  after a spawn, pressing fire only toggles, even though 40 of the 64 slots are free.
* Maximum 64 per worm. Viruses never expire by time; they only deactivate by the
  state-4 condition above, or by round reset.

---

### 4.F Lasers (job 7) — `0x8b8b20 … 0x8b94dd`

Per worm with `worm+0x1d0 != 0`:

```
timer(+0x1d8) += dt
while timer > 5.0/speed:                 // 0.1*50/speed ; ext 0x8b9914 = 0.1
    timer -= 5.0/speed
    frame(+0x1e0) = (frame+1) % 3
    thickness = 12 + 2*frame
    sprites[2].width = sprites[3].width = thickness     // vertical beams
    sprites[0].height = sprites[1].height = thickness   // horizontal beams

sprite[0].x += 2*speed*dt      // right
sprite[1].x -= 2*speed*dt      // left
sprite[2].y += 2*speed*dt      // down
sprite[3].y -= 2*speed*dt      // up

if sprite[0].x > 650 or sprite[1].x < -10 or
   sprite[2].y > 490 or sprite[3].y < -10:
       hide all four; +0x1d0 = 0
```

Carve (while active), in sprite coordinates:
* horizontal beams (indices 0,1): clear `x ∈ [round(spriteX-5-16), round(spriteX+5-16)]`,
  `y ∈ [round(spriteY-2-16-40), round(spriteY+2-16-40)]` → 11×5 rectangle at the beam tip.
* vertical beams (indices 2,3): 5×11 rectangle (`x ±2`, `y ±5`).

Kill test: for every worm and segment, if
`|worm.x - spriteX + 16| < 4` **and** `|worm.y - spriteY + 56| < 4` (0x8b9864 = 4.0)
→ `FUN_0089e114` / `FUN_0089e340`, excluding the laser owner.
Sprite list `+0x17c,+0x180,+0x184,+0x188`; materials `"laserh"` (0,1), `"laserv"` (2,3);
size 12 (+2 per frame). Spawn at ±9 (`0x89d5e4`) from the head, sound `"laser.mp3"`,
mana −20. The laser stays active until a tip leaves the bounds (~5–6 s).

---

### 4.G Death sprite animation — `0x8b94dd … 0x8b976d`

For each worm whose death sprite (`+0x1e4`) is visible:

```
+0x1f8 += dt
if +0x1f8 <= 1.0:                              // 0x8b9920 = 1.0 s
    sprite.pos += (cos(heading+0x40), sin(heading+0x40)) * (3*dt)   // 0x8b9924 = 3
    sprite.width = sprite.height = 16 - 8*(+0x1f8)                  // 0x8b9928 = 8
else:
    sprite.Visible = false
```
Material `"rip"` (tombstone), initial size 16×16.

---

## 5. Bonus system

### 5.1 Per-player settings block (`0x9084cc`, 12 bytes × 12 players)

| Offset | Meaning |
|---|---|
| `+0` | player kind: `1` = OFF, `2` = CPU, `3`/`4` = human (4 is tested for traveller/warper) |
| `+1` | job id `1..20`, or `-1` = random (resolved to `Random(20)+1` at round start) |
| `+8/+9/+10` | control ids copied to worm `+0x56/+0x57/+0x58` |
| `+11` | team id `1..4` (`0x9084d7 + i*12`) |

The config file `wurmiemania.cfg` also contains 20 bytes after the 144 player bytes:
`0x90855c` = bonus ON/OFF; `0x90855d` = accelerating-speed flag; `0x908564..67` = speed
settings. `FUN_008b9ae4` loads the whole `0xA4`-byte block.

### 5.2 `FUN_008a1894` — bonus slot state machine (0x8a1894)

Called once per player slot (`slot = 0 .. DAT_0092d100`). If `DAT_0090855c == 0` it returns
immediately. Signs: `param_2 = state byte`, `param_3 = type byte`, `param_4 = icon sprite`,
`param_5 = beam sprite`, `param_6 = int y`, `param_7 = int x`, `param_8 = double timer`.

States:

| State | Behaviour |
|---|---|
| 0 | Idle/cooldown. `timer = Random(round(speed))/10`; `state = 1`. At speed 50: **0.0–4.9 s**. (`_DAT_008a2310` is `0.0`, not 1500; the 1500 at `0x8a2308` is unused here.) |
| 1 | Spawn. `state=2`, `timer=0`, choose type, position, show beam, set icon material, play `bonus.mp3`. |
| 2 | Beam visible, icon hidden. `timer += dt`, `n = round(timer*100)`. If icon hidden and `n > 72` → show icon, `state=3`. While `n < 144`: beam material = zero-pad2(`n/3`) → `"00".."47"` (myst textures, 33.3 fps). Else: hide beam, `state=4`, `timer = 750/speed + Random(round(speed))/10` (**15.0–19.9 s** at speed 50). |
| 3 | Icon visible, still `n < 144`. `timer += dt`; animate icon (random 4-frame, see below); same beam animation/expiry as state 2. |
| 4 | Long visible phase. `timer -= dt`; animate icon; when `timer < 0` → `state=5`, `timer = 20/speed` (0.4 s), hide icon. |
| 5 | `timer -= dt`; animate icon; when `<0` → `state=6`, timer=0.4 s, show icon. |
| 6 | → `state=7`, 0.4 s, hide icon. |
| 7 | → `state=8`, 0.4 s, show icon. |
| 8 | → `state=9`, 0.4 s, hide icon. |
| 9 | → `state=10`, 0.4 s, show icon. |
| 10 | `timer -= dt`; animate icon; when `<0`: hide icon, `state=0`, and if type is 9/10 decrement the corresponding special counter. |

Spawn detail (state 1, `0x8a197f…0x8a1b8a`):

```
type = Random(11)                                  // 0..10
if type == 9:  counterAR++; if counterAR+counterAV >= players/2: type = Random(9)
if type == 10: counterAV++; if counterAR+counterAV >= players/2: type = Random(9)
x = Random(0x224) + 30                             // 30..577
y = Random(0x15C) + 30                             // 30..377
beam.pos  = (x+15, y+57)      // note the extra ±1
icon.pos  = (x+16, y+56)
beam.material = "00"; beam.Visible = true
icon.material = icon_material(type); icon.Visible = false
sound "bonus.mp3" (3D x = x-16)
```

Animation of the icon while visible (`FUN_008a1028`): every frame, choose
`r = Random(4)` and set the icon material to frame `r` from the type's 4-frame cycle
(see table). This is not time-based; it flickers at the render framerate.

Beam sprite = 96×192, icon = 16×16 (created in `FUN_008ba554`).

### 5.3 Bonus types, sprites, frames, effects (`FUN_0089f610`, 0x89f610)

| ID | Name (manual) | Icon frames (random 4-cycle) | Effect | Sound |
|---|---|---|---|---|
| 0 | Cherry | `cherry1, cherry2, cherry1, cherry2` | `mana += 40` (`0x8a0ca8`) | `ceresna.mp3` |
| 1 | Fireball | `fire1, fire2, fire1, fire3` | spawn one fireball from picker toward every enemy worm (or, if picked by a body segment, from that segment toward every enemy segment) | `fireball.mp3` |
| 2 | Bomb attack | `bomb1, bomb2, bomb1, bomb3` | place a bomb 100 px in front of every enemy worm and of each of its 5 segments | `bombeaten.mp3` |
| 3 | Heart | `heart1, heart2, heart1, heart2` | `mana += 80` (`0x8a0d3c`) | `srdce.mp3` |
| 4 | Poison | `poison1, poison2, poison1, poison2` | `mana -= 80`, clamp to 0 if `< 1.0` (`0x8a0d3c`, `0x8a0d54`) | `poison.mp3` |
| 5 | Speed up | `b_up_1, b_up_2, b_up_1, b_up_2` | `+0xf28=1`, `+0xf30=now`, `+0xf38=2.0` for 5 s | `faster.mp3` |
| 6 | Slow down | `b_down_1, b_down_2, b_down_1, b_down_2` | `+0xf28=1`, `+0xf30=now`, `+0xf38=0.5` for 5 s | `slower.mp3` |
| 7 | Digger | `b_digger_1, b_digger_2, b_digger_3, b_digger_2` | add digger (§6.2), owner = picker | `digger.mp3` |
| 8 | Xonix | `b_xonix_1, b_xonix_2, b_xonix_3, b_xonix_4` | add xonix (§6.3) | `xonix.mp3` |
| 9 | Anti-rocket | `b_no_rocket_1, b_no_rocket_2, b_no_rocket_3, b_no_rocket_2` | `worm+0x1251=1`, `DAT_0092d394++` | `rocket.mp3` |
| 10 | Anti-virus | `b_no_virus_1, b_no_virus_2, b_no_virus_3, b_no_virus_2` | `worm+0x1250=1`, `_DAT_0092d398++` | `viruses.mp3` |

Speed-up/slow-down duration is checked in `FUN_00897ea8` (top): if `+0xf28` and
`now - +0xf30 > 5.0`, `+0xf28=0`. The current speed used for movement is
`speed * +0xf38` while active.

Team handling for bonus effects: the fireball and bomb loops skip worms of the same team
when `DAT_0092cf94 == 1` (team game). Digger/xonix do not team-filter.

### 5.4 Bonus pickup test (`0x8a1ff1 … 0x8a22e5`)

Only when `3 <= state <= 9`. For each alive worm `w`:

```
if  (x0 - 9 < w.head.x < x0 + 7) and (y0 - 7 < w.head.y < y0 + 9):
        hide icon; hide beam; state = 0
        FUN_0089f610(w, slot)              // -5 = 0xFF (head)
else for i in 0..4 where segment active:
        if same box around segment:
                hide icon; hide beam; state = 0
                FUN_0089f610(w, slot) with -5 = i
```
The AABB is asymmetric: 16 px wide, 16 px tall, centred at `(x0-1, y0+1)`.
Because the pickup only runs in states 3..9, an item is **not collectible during the first
0.72 s** (state 2) nor during the final 0.4 s (state 10).

Special counters (`DAT_0092d394`/`_DAT_0092d398`) are incremented again in
`FUN_0089f610` cases 9/10, and never decremented after a pickup, so each picked-up
anti-rocket/anti-virus permanently consumes a special-bonus slot for the rest of the round
(the natural despawn would have decremented it, but pickup sets state 0 directly).

---

## 6. Effect entities

### 6.1 Fireballs (`FUN_008bd87c`, 0x8bd87c, list `DAT_0092d0d4`)

Per item:

```
sprite = item.sprite; pos = sprite.position (world)

// move in world space (note: uses the sprite object's floats, not an entity pos + offset)
sprite.x += item.vx * 70.0 * dt * speed / 50.0      // 0x8bdd30=70, 0x8bdd34=50
sprite.y += item.vy * 70.0 * dt * speed / 50.0

// carve 11×11 in entity coords (sprite - 16, sprite - 16 - 40)
for x in round(sprite.x-21)..round(sprite.x-11):
  for y in round(sprite.y-61)..round(sprite.y-51):
       map[y*608+x] = 0xFF

// kill/cut
for every alive worm w with w.index != item.owner(+0x50):
    if distance(w.head, sprite - (16,56)) < 7.0: FUN_0089e114(w)
    for i 0..4: if segment active and distance(seg, sprite-(16,56)) < 7.0:
                     FUN_0089e340(w,i)

sprite.rotation = Random(360)            // 0x168
if sprite.x < -16 or sprite.x > 656 or sprite.y < -16 or sprite.y > 496:
    delete item (FUN_00894bb8)
```
Constants: `0x8bdd30=70.0, 0x8bdd34=50.0, 0x8bdd38=16.0, 0x8bdd3c=5.0,
0x8bdd40=40.0, 0x8bdd44=7.0, 0x8bdd48=-16.0, 0x8bdd4c=656.0, 0x8bdd50=496.0`.
Sprite: material `"fire_ball"`, size 16×16, visible on spawn.
Speed = 1.4 × global speed (70 px/s at speed 50).
Owner is stored at `+0x50`; the owner is immune.

### 6.2 Diggers (`FUN_008bdd54`, 0x8bdd54, list `DAT_0092d0dc`)

```
sprite.x += 30.0 * dt * speed / 50.0            // 0x8be1f8/0x8be1fc = 30/50
// y does not change
frame = Random(4) -> ["digger1","digger2","digger3","digger2"]
   (re-randomised every frame; `Random(5)` then `mod 4` in the original)
// carve 11×11 at (sprite.x-16, sprite.y-56)
for x in round(sprite.x-21)..round(sprite.x-11):
  for y in round(sprite.y-61)..round(sprite.y-51): map[y*608+x]=0xFF

for every alive worm w:
    if w.index == item.owner(+0x50): continue        // cannot hurt the collector
    if distance(w.head, (sprite.x-16, sprite.y-56)) < 8.0: FUN_0089e114(w)
    for i 0..4: segment distance < 8.0 -> FUN_0089e340(w,i)

if sprite.x > 660.0 (0x8be24c): delete item
```
Spawn: sprite x = −10.0, y = `Random(408) + 16 + 40` (so entity y = `Random(408)`),
size 30×30, material `"digger1"`, visible, sound `"digger.mp3"`.
Speed 0.6 × global speed (30 px/s at speed 50); crosses the map in ~22 s.

### 6.3 Xonix (`FUN_008be250`, 0x8be250, list `DAT_0092d0e0`)

```
oldX = round(sprite.x)
sprite.x += 30.0 * dt * speed / 50.0            // 0x8be47c/0x8be480
newX = round(sprite.x)
y = round(sprite.y)                             // sprite.y is raw 0..407, no +56
for x in oldX .. newX:
    if 0 <= x < 608 and 0 <= y < 408:
        map[y*608 + x] = 12                     // 0x0C = xonix wall
if sprite.x > 640.0 (0x8be484): delete item
```
Spawn: sprite x = 0, y = `Random(408)`, size 16×16, sound `"xonix.mp3"`.
The xonix draws a 1-px-tall line; it never kills directly, but worms die when they touch
the `12` cells (the map collision rule rejects any value other than `0xFF`).
The `y` coordinate is used raw (no world offset), unlike every other sprite.

### 6.4 Bombs (`FUN_008be488`, 0x8be488, list `DAT_0092d0d8`)

Item fields: `+0x58/+0x5c` start time, `+0x60` frame 0..3, `+0x68` state 0/1.

```
if state == 0:                                   // fuse
    frame = Random(4) -> ["s_bomb_1","s_bomb_2","s_bomb_3","s_bomb_2"]
    if now - start <= _DAT_0092d124:  return     // _DAT_0092d124 = 100.0/speed
    state = 1; start = now
    if !DAT_0092d144 and _DAT_0092d148 < now: DAT_0092d144 = 1
    if DAT_0092d144:
        sound "bomb.mp3"; DAT_0092d144 = 0
        _DAT_0092d148 = now + 0.3 (ext 0x8bf564)
else if state == 1:                              // explosion
    frame = Random(4) -> ["x_bomb_1","x_bomb_2","x_bomb_3","x_bomb_4"]
    if now - start > 0.5 (0x8bf5bc): delete item
    // damage + carve (every frame while state 1)
    cx = sprite.x-16; cy = sprite.y-56
    for every alive worm w:
        if distance(w.head, (cx,cy)) < 7.0: FUN_0089e114(w)
        for i 0..4: segment distance < 7.0 -> FUN_0089e340(w,i)
    // map: plus-shaped blast = five 17×17 squares centred at
    // (cx,cy), (cx±16,cy), (cx,cy±16); fill 0xFF
    for each of the five centres (ox,oy):
        for x in round(cx+ox-8)..round(cx+ox+8):
          for y in round(cy+oy-8)..round(cy+oy+8): map[...] = 0xFF
```
Constants: `0x8bf54c=100.0`, `0x8bf5b0=16.0`, `0x8bf5b4=40.0`, `0x8bf5b8=7.0`,
`0x8bf5bc=0.5`, `0x8bf570=8.0`, ext `0x8bf564=0.3`.
Fuse = 2 s at speed 50, explosion = 0.5 s. Bomb sprite size 48×48.
Spawn (bonus type 2): one item per enemy worm **and per active body segment**:
```
point = enemy head (or segment i)
dir   = cos/sin(enemy heading + 0x40)  // for segments: their own z angle
bombWorld = point + (16,56) + dir * 100.0
```
i.e. 100 px in front of the affected point. Team game: same-team worms are skipped.
No owner field is set for bombs (they are placed on enemies only).

---

## 7. Jobs, mana costs and abilities (worm `+0x70`)

Job IDs were recovered from the round-start copy (`FUN_008a60e0:701…713`) and from the
`FUN_00897ea8` switch. Costs match `Jobs.htm` exactly.

| ID | Job | Ability (fire held / pressed) | Cost |
|---|---|---|---|
| 1 | Traveller | pass through any trail while fire held | 50 pts/s |
| 2 | Speeder | speed ×2 | 35 pts/s |
| 3 | Stopper | stop all other worms | 70 pts/s |
| 4 | Warper | wrap from one border to the opposite | 50 pts/s |
| 5 | Reverser | swap head/tail and direction | 10 pts/switch |
| 6 | Killer | one fireball (§4.C) | 20 pts |
| 7 | Laser shooter | 4 lasers (§4.F) | 20 pts |
| 8 | Multiplier | create 5 body segments | 40 pts |
| 9 | Virus infester | 16 viruses (§4.E) | 80 pts |
| 10 | Repeller | push other worms away at 1000 px/s | 20 pts/s |
| 11 | Rocket launcher | rocket (§4.B) | 40 pts |
| 12 | Atomic bomber | atomic bomb (§4.A) | 40 pts |
| 13 | Reproducer | 5 body segments (wing layout) | 40 pts |
| 14 | Erector | clear own trail, draw a line from start to current pos | 20 pts |
| 15 | Teleporter | teleport to random position, clear a radius-40 disk | 40 pts |
| 16 | Shooter | 7 shots (§4.D) | 40 pts/volley |
| 17 | Infernal | two large flame sprites orbit at 90 px, 300 °/s; worm body hidden | 40 pts/s |
| 18 | Thicker | radius grows 0→16 (10 px/s); extra disk painting | 10 pts/s |
| 19 | Pauser | worm stops | 5 pts/s |
| 20 | Virus controller | 24 viruses, toggle follow mode | 80 + 40 |
| — | Random | resolved at round start to `Random(20)+1` | — |

Mana is `worm+0x68` (double), starts at 0 (`FUN_0089d998`), is never clamped upward
(cherry/heart can exceed 80; the manual's “+80 = full” is only approximately true in code),
and is clamped to 0 after poison. There is no regeneration.

Order of operations for one-shot abilities (verified in assembly, e.g. killer at
`0x8981bb…0x8981da`): the cost is subtracted **first**, then the code tests
`mana > 1.0` (`fcomp 1.0; jae no_fire`). Therefore a worm with exactly the nominal cost
(e.g. 20 for a killer shot) cannot fire; it needs cost+1. With a full 80-point pool the
killer gets 3 fireballs, not the manual's 4. Reproduce the code, not the manual, if
frame-accurate behaviour is the goal.

---

## 8. Collisions, death, map writes, win/score/teams

### 8.1 Per-worm movement & trail collision (`FUN_00897ea8`, 0x897ea8)

Only the parts needed for the global simulation:

```
if dt > 0.1: dt = 0.01

speed = _DAT_00905368 * (speed_bonus_active ? +0xf38 : 1)
if speed_bonus_active and now - +0xf30 > 5.0: speed_bonus_active = 0

// move head
newHead.x = head.x + speed*dt*cos(heading)
newHead.y = head.y + speed*dt*sin(heading)
// (heading is changed by steering; ±400 °/s max, clamped to [0,360))

// border handling
if newHead outside [0,608)x[0,408):
    if job == 4 (warper) and fire held and mana > 0:
         wrap coordinate (x→~2 or ~612, y→~2 or ~405), sound teleport
    else:
         cut worm (FUN_0089e114) and skip painting

// 2×2 brush collision: check the 4 cells that will be painted
for (dx,dy) in [(0,0),(-1,0),(0,-1),(-1,-1)]:
    v = map[round(newHead)+ (dx,dy)]
    if v == own index:
        if job == 1 (traveller) and fire held and mana > 0: mana -= 50*dt   // allowed
        else: cut worm (FUN_0089e114); goto end
    else if v != 0xFF:
        if job == 1 and fire held and mana > 0: mana -= 50*dt              // allowed
        else: cut worm (FUN_0089e114); goto end

// paint 2×2 brush at every 0.5 px along old head → new head
n = round(distance(oldHead,newHead) * 2.0)
for j in 0..n-1:
    p = oldHead + (newHead-oldHead)*j/(2.0*distance)
    map[p] = map[p+(-1,0)] = map[p+(0,-1)] = map[p+(-1,-1)] = own index
// also paint the same 2×2 at newHead (duplicated by the original code)

// job 18 (thicker): additionally paint a disk of radius +0x1248
// (0..16, grows 10 px/s while held) around a point 1 radius behind the head.
```

Trail rules:
* There is **no direct worm-vs-worm collision**. Two worms may overlap freely; the only
  worm-worm interaction is via the trail cells they write into the shared map (and via
  effects).
* Trails are permanent for the round; there is **no maximum trail length** and no tail
  erasure. A worm dies when it (or its thicker brush) is about to enter any non-empty cell,
  including its own trail, unless it is a Traveller with fire held and mana > 0.
* The thicker brush is **not** collision-checked: it overwrites other trails/walls with its
  own index without dying.
* The map value is the worm index, so the renderer colours the trail with
  `worm[value].trailColor (+0x50)` / `colour (+0x4c)` (`FUN_008b240c`).

### 8.2 `FUN_0089e114` (0x89e114) — projectile hit on a worm

```
if worm.job == 8 (multiplier) or worm.job == 13 (reproducer):
    find the first active segment i = 0..4
    if found:
        head = segment[i]                 // teleports head to the cut point
        +0x20/+0x24 = +0x30/+0x34 = seg.x
        +0x28/+0x2c = +0x38/+0x3c = seg.y
        +0x40/+0x44 = seg.z
        segment[i].active = 0
        return                            // survives, loses one body segment
// otherwise: the worm dies
alive(+0x04) = 0
hide teleport sprite (+0x11f0), +0x11f4 = 0
hide worm body sprites: (+0x120c)+0x78 = 1, (+0x1210)+0x78 = 1
show death sprite (+0x1e4) at (head + (16,56))
+0x1f8 = 0
sound "death.mp3"
```
This is why multiplier/reproducer worms can be “cut” instead of dying.

`FUN_0089e340(worm,i)` just clears `worm+0x200+i` (a hit removes that body segment).

### 8.2b Complete map-write catalogue

Every write to `0x8c8a54` in the game code, with the value written:

| Writer | Address | Region | Value |
|---|---|---|---|
| startup/init | `0x895d90` | whole 608×408 | `0xFF` |
| round start | `0x8a60e0` | whole map | `0xFF` |
| leave to menu | `0x8a60e0` | whole map | `0xFF` |
| worm move | `0x897ea8` | 2×2 brush at 0.5-px steps along old→new head | worm index |
| thicker (job 18) | `0x897ea8` | disk radius `+0x1248` (0..16) behind head | worm index |
| erector (job 14) | `0x897ea8` + `0x897528` | every cell equal to own index (whole-map scan), then a line from tail to head | `0xFF`, then worm index |
| teleporter (job 15) | `0x897ea8` | disk radius 40 around the new position | `0xFF` |
| killer fireball | `0x8b42cc` §4.C | 11×11 around fireball | `0xFF` |
| shooter shot | `0x8b42cc` §4.D | 11×11 around shot | `0xFF` |
| virus | `0x8b42cc` §4.E | 11×11 around virus | `0xFF` |
| laser | `0x8b42cc` §4.F | 11×5 (horizontal) / 5×11 (vertical) at each tip | `0xFF` |
| atomic bomb | `0x8b42cc` §4.A | disk radius 50 on detonation | `0xFF` |
| fireball (bonus) | `0x8bd87c` | 11×11 around fireball | `0xFF` |
| digger | `0x8bdd54` | 11×11 along path | `0xFF` |
| xonix | `0x8be250` | 1-px horizontal line at `y=round(spriteY)`, `x=oldX..newX` | `12` |
| bomb | `0x8be488` | five 17×17 squares at (0,0),(±16,0),(0,±16) relative to bomb | `0xFF` |

There is no other writer. In particular, rockets, death animation and `FUN_0089e368`
never touch the map.

### 8.3 Win detection and score

* `FUN_008ba298` = number of alive worms (`+0x04`).
* `FUN_008ba1d0` = number of distinct teams among alive worms (team id from
  `0x9084d7 + i*12`, minus 1; 0..3).
* Round end in state 1: `< 2` alive worms (deathmatch) or `< 2` alive teams (team game).
  It sets `DAT_00905354 = 6` and calls `FUN_0089e368`.
* When the match reaches state 6/7, the score logic (`FUN_008a60e0:1078…1170`):
  * deathmatch: `player = FUN_008bd684()` (last alive worm index);
    if exactly one alive worm, `score_player[player]++`, otherwise draw.
  * team: `team = FUN_008bd6c4()` (team of last alive worm); if exactly one alive team,
    `score_team[team]++`, otherwise draw.
  * `DAT_0092cf28` is decremented once per game; when it hits 0 → state 7 (match over).
* There is **no per-kill score, no kill counter and no kill attribution**. “Score” in the
  setup/UI means rounds won.

### 8.4 Team handling

* `DAT_0092cf94` = 0/1 (deathmatch/team).
* Bonus fireball/bomb effects skip same-team worms.
* Digger/xonix/rocket/atomic/lasers/viruses do **not** team-filter.
* Anti-rocket (`+0x1251`) makes a worm invisible to rocket targeting (both the per-worm
  rocket launch target search and the global rocket update).
* Anti-virus (`+0x1250`) makes a worm immune to virus collisions only.

---

## 9. Round lifecycle and resets

### 9.1 `FUN_008b9ae4` (0x8b9ae4) — config loader (not a gameplay reset)

```
FUN_00802e5c(buf, "wurmiemania.cfg");
FUN_008034f0(buf, 1);                  // open for read
FUN_00802fb4(buf, &DAT_009084cc, 0xA4, nil);   // read 164 bytes
FUN_00802ff4(buf);                     // close
```
The 164 bytes contain 12 × 12 player settings + 20 bytes of global settings
(`0x90855c…0x90856f`). `FUN_008b9b5c` is the corresponding save routine.

Related small “state queries”:
`FUN_008b9bd4` = number of configured players (blocks with `+0 != 1`);
`FUN_008b9c28`/`FUN_008b9ca0` = next/previous active player; `FUN_008b9e20` = number of
configured teams.

### 9.2 Round start (`FUN_008a60e0`, case 1 entry, `0x8a5...` / decomp 470…860)

1. Resolve random jobs: for each player with job `-1`, `job = Random(20)+1`.
2. `DAT_0092d39c = players/2` (special-bonus cap).
3. Reset sound-cooldown flags: `DAT_0092d144,0x150,0x15c,0x168,0x174 = 1`.
4. `DAT_0092d100 = players - 1` (bonus slots).
5. Copy per-player control ids to `worm+0x56/+0x57/+0x58`; copy job to `worm+0x70`.
6. `FUN_0089e368()` (reset all effect/bonus visuals).
7. `_DAT_00905368 = 50.0`.
8. For each worm: `FUN_008a2354(i)` (per-round worm init: clears anti flags, hides
   effect sprites, resets input/ability timers, seeds random cooldowns), then
   `FUN_0089d998(worm)` (starting position, mana 0, heading, etc.).
9. Clear the four effect lists (`FUN_0089496c`).
10. Clear whole map to `0xFF` (`0x3C900 = 608*408` bytes).
11. Clear per-worm flags: `+0x59, +0x90, +0x1d0, +0xefc, +0xf20, +0xf28, +0x2d0`;
    clear all 5 segment flags and all 64 virus flags.
12. Clear alive flags `+0x04=0`, `+0x54/+0x55=0`; then set alive from settings.
13. Assign `+0x48` (player index) and shuffle start order via `+0xf24`.
14. Reset per-player/team scores for a new match, `DAT_00905354 = 2` (countdown),
    `FUN_008ba7b0`, `FUN_008baabc`, `FUN_008bbc60`, `FUN_008bb810`.

### 9.3 `FUN_0089e368` (0x89e368) — round-end / round-start visual cleanup

Called (a) at round start after jobs are set, and (b) when the win check fails at the end of
a round. It does **not** clear the map and does not kill worms; it resets counters and
hides/re-initialises every effect sprite:

```
DAT_0092d394 = 0; DAT_0092d398 = 0

for each worm i (0..11):
    +0x11f4 = 0; hide teleport sprite (+0x11f0)
    (+0x120c)+0x78 = 1; (+0x1210)+0x78 = 1      // show body sprites
    +0xefc = 0; +0xefd = 0                       // rocket off
    for j=0..6: hide shot sprite (+0xa4+j*4); +0x168+j = 0
    +0x1248 = 0.0; +0x124c = 1.0; +0x1240 = 0    // thicker off

for i=0..11:
    0x908e48[i] = 0                              // bonus state = 0
    hide both bonus sprites (0x908d88[i], 0x908db8[i])

for each worm i:
    hide/reset infernal/fireball sprite (+0x74): material lib +800 ("shot"), size 16×16,
        pos (0,0), material "shot", hidden
    hide/reset death sprite (+0x1e4): material lib +800, size 16×16, pos (0,0),
        material "rip", hidden
    if job == 11 (rocket): reset +0xed8: lib +800, size 24×24, pos (0,0),
        material "rocket1"
    if job == 12 (atomic): reset +0xed8: lib +0x324, width 96, height 64, pos (0,0),
        material "01"
    hide +0xed8
    for j=0..1: reset laser sprite (+0x17c+j*4): material "laserh", size 12×12, hidden
    for j=2..3: reset laser sprite (+0x17c+j*4): material "laserv", size 12×12, hidden
    for j=0..63: reset virus sprite (+0x2d4+j*4): material "virus1a", size 12×12, hidden
    for j=0..6: reset shot sprite (+0xa4+j*4): material "tripple", size 10×10, hidden
```
It also re-arms nothing else; the per-round worm init is `FUN_008a2354`.

### 9.4 `FUN_008a2354` (0x8a2354) — per-worm round init (relevant subset)

Clears `+0x1251, +0x1250, +0x11f4`, hides `+0x11f0`, hides all 7 shots and clears `+0x168`,
clears input bytes `+0xf40…+0xf45`, sets random cooldown timers `+0xf50/+0xf60`, clears
`+0xed4/+0xed5/+0xf6a/+0xf80…+0xfd0`, etc.

### 9.5 Match/round state machine (context)

`FUN_008a60e0` `DAT_00905354`:
`0` idle, `1` playing, `2` countdown/get-ready, `3` paused?, `4` round transition,
`5` game-count decrement, `6` round-over cleanup, `7` match-over screen, `0x28` match
cleanup. `FUN_0089e368` is invoked from state 1 on win and from the round-start block.

---

## 10. Exact constants and assets

### 10.1 `FUN_008b42cc` constants

| Address | Value | Use |
|---|---|---|
| `0x8b9784` | f32 12.0 | atomic frame interval / speed |
| `0x8b9794` | f32 32.0 | atomic cloud Y shift |
| `0x8b9798` | f32 16.0 | sprite X offset |
| `0x8b97b4` | f32 50.0 | atomic damage/carve radius, speed divisor |
| `0x8b97b8` | f32 2.5 | rocket/atomic frame interval base |
| `0x8b97ec` | ext 0.8 | rocket body speed factor |
| `0x8b97f4` | f32 2.0 | rocket aim speed multiplier |
| `0x8b97f8` | f32 2.0 | rocket “reached target” distance, virus velocity factor |
| `0x8b97fc` | f32 0.0 | angle-zero fallback |
| `0x8b9800` | f32 −180.0 | rotation conversion |
| `0x8b9804` | ext π | radians |
| `0x8b9810` | f32 180.0 | degrees |
| `0x8b9814` | f32 40.0 | sprite Y offset (16+40) |
| `0x8b9818` | f32 7.0 | rocket damage radius |
| `0x8b9820/24` | int 3 / `"000"` | rocket explosion frame padding |
| `0x8b9840` | f32 −10.0 | bounds min |
| `0x8b9844` | f32 650.0 | bounds max X |
| `0x8b9848` | f32 490.0 | bounds max Y |
| `0x8b984c` | ext 0.03 | rocket explosion frame interval |
| `0x8b9858` | f32 5.0 | fireball/shot/digger carve half-size, infernal interval base |
| `0x8b985c` | f32 150.0 | killer-fireball speed factor |
| `0x8b9860` | f32 110.0 | shooter-shot speed factor |
| `0x8b9864` | f32 4.0 | laser hit tolerance |
| `0x8b9868` | f32 80.0 | virus random velocity divisor |
| `0x8b986c` | f32 10.0 | virus homing speed factor |
| `0x8b9870` | f32 6.0 | virus damage radius |
| `0x8b9874` | f32 −8.0 | virus left/top bounce threshold |
| `0x8b9878` | f32 616.0 | virus right threshold |
| `0x8b987c` | f32 416.0 | virus bottom threshold |
| `0x8b9880` | f32 100.0 | virus edge speed, laser tip speed |
| `0x8b9914` | ext 0.1 | laser frame interval base (0.1×50/speed) |
| `0x8b9920` | f32 1.0 | death sprite lifetime |
| `0x8b9924` | f32 3.0 | death sprite drift speed |
| `0x8b9928` | f32 8.0 | death sprite shrink rate |

Other functions:
`FUN_008bd87c`: `0x8bdd30=70.0, 0x8bdd34=50.0, 0x8bdd38=16.0, 0x8bdd3c=5.0,
0x8bdd40=40.0, 0x8bdd44=7.0, 0x8bdd48=−16.0, 0x8bdd4c=656.0, 0x8bdd50=496.0`.
`FUN_008bdd54`: `0x8be1f8=30.0, 0x8be1fc=50.0, 0x8be200=16.0, 0x8be204=10.0,
0x8be208=5.0, 0x8be20c=40.0, 0x8be210=1.0, 0x8be214=4.0, 0x8be218=8.0,
0x8be24c=660.0`.
`FUN_008be250`: `0x8be47c=30.0, 0x8be480=50.0, 0x8be484=640.0`.
`FUN_008be488`: `0x8bf54c=100.0, 0x8bf564=ext 0.3, 0x8bf570=8.0, 0x8bf5b0=16.0,
0x8bf5b4=40.0, 0x8bf5b8=7.0, 0x8bf5bc=0.5`.
`FUN_008a1894`: `0x8a2308=1500.0 (unused by the bonus state machine), 0x8a230c=10.0, 0x8a2310=0.0 (cooldown threshold/base),
0x8a2310=0.0, 0x8a231c="00", 0x8a2320=16.0, 0x8a232c="bonus.mp3",
0x8a2338=100.0, 0x8a2344="0", 0x8a2348=2500.0, 0x8a234c=750.0, 0x8a2350=20.0`.
`FUN_0089f610`: `0x8a0ca8=40.0, 0x8a0cc0=16.0, 0x8a0d14=π, 0x8a0d20=180.0,
0x8a0d24=56.0, 0x8a0d3c=80.0, 0x8a0d54=1.0`.

### 10.2 Material libraries and frame sets (from `assets/original/dat/preload.dat`)

| Library | Materials |
|---|---|
| `GLMLatomic` | `"01","03",…,"99"` (50 odd 2-digit frames) — atomic cloud |
| `glmlrocket` | `"000"…"024"` (25 frames) — rocket explosion (textures `e0001_000..024`) |
| `glmlmyst` | `"00"…"47"` (48 frames) + all bonus icon materials + `b_digger_*`, `b_xonix_*`, `b_up_*`, `b_down_*`, `bomb1..3`, `cherry1/2`, `fire1..3`, `heart1/2`, `poison1/2` |
| `GLMLshots` | `shot, rip, laserv, laserh, virus1..9, rocket1..3, target, fireball, digger1..3, s_bomb_1..3, x_bomb_1..4` |

Other material names used directly: `"fire_ball"` (bonus fireball), `"tripple"` (shooter
shots; not present in `preload.dat`, texture `tripple.bmp` exists), `"01"` (atomic default
after reset), `"rocket1"` (rocket default), `"laserh"/"laserv"`, `"virus1a"`, `"rip"`.

Sound files (from `strings.txt` / `assets/original/dat/sounds.dat`):
`bonus.mp3, ceresna.mp3, srdce.mp3, poison.mp3, fireball.mp3, bombeaten.mp3,
digger.mp3, xonix.mp3, faster.mp3, slower.mp3, rocket.mp3, atomicalarm.mp3,
atomovka.mp3, rocketboom.mp3, bomb.mp3, laser.mp3, gulomet.mp3, infernal.mp3,
thick.mp3, death.mp3, viruses.mp3, erekcia.mp3, teleport.mp3, reverser.mp3,
multiplier.mp3, repeller.mp3`.

---

## 11. Implementation-ready pseudocode

### 11.1 `update_global(dt)` (= `FUN_008b42cc`)

```
speed = g.speed; now = g.now

// A. atomic bombs
for w in worms:
    if not w.atomic_active: continue
    w.atomic_timer += dt
    if w.atomic_frame > 199:
        while w.atomic_timer > 12.0/speed:
            w.atomic_timer -= 12.0/speed
            w.atomic_frame += 1
        if w.atomic_frame <= 204:
            set_material(w.rocket_sprite, zpad(dec(w.atomic_frame), 2))
            continue
        // detonate
        w.atomic_frame = 1; w.atomic_timer = 0
        set_material(w.rocket_sprite, "01")
        w.rocket_sprite.y -= 32
        play("atomovka.mp3")
        carve_disk(w.bomb_pos, 50.0, 0xFF)
        cut_worms_in_radius(w.bomb_pos, 50.0, include_owner=true)
    else if w.atomic_frame < 100:
        while w.atomic_timer > 2.5/speed:
            w.atomic_timer -= 2.5/speed
            w.atomic_frame += 2
        if w.atomic_frame < 100:
            set_material(w.rocket_sprite, zpad(dec(w.atomic_frame), 2))
        else:
            w.atomic_active = false
            w.rocket_sprite.visible = false

// B. rockets
for w in worms:
    if not w.rocket_active: continue
    spr = w.rocket_sprite
    if w.rocket_homing:
        w.rocket_timer += dt
        while w.rocket_timer > 2.5/speed:
            w.rocket_timer -= 2.5/speed
            w.rocket_frame = (w.rocket_frame+1)&3
            set_material(spr, ["rocket1","rocket2","rocket3","rocket2"][w.rocket_frame])
        tgt = nearest_enemy_point(w.rocket_pos, skip=w.index, skip_antirocket=true)
        w.rocket_target = tgt
        w.rocket_aim += normalize(w.rocket_target - w.rocket_aim) * 1.6*speed*dt
        w.rocket_pos += normalize(w.rocket_aim  - w.rocket_pos ) * 0.8*speed*dt
        spr.rotation = angle_deg(w.rocket_aim - w.rocket_pos)
        spr.pos = w.rocket_pos + (16,56)
        hit = dist(w.rocket_target, w.rocket_pos) < 2.0
        if not hit:
            hit = cut_worms_in_radius(w.rocket_pos, 7.0, skip_owner=w.index,
                                      return_hit=true)
        if not hit and out_of_bounds(spr, -10,650,-10,490):
            w.rocket_active = false; spr.visible = false
        if hit:
            w.rocket_homing = false; w.rocket_timer = 0; w.rocket_frame = 0
            set_material(spr, "000"); set_size(spr, 32,32)
            play("rocketboom.mp3")
    else:
        w.rocket_timer += dt
        while w.rocket_timer > 0.03:
            w.rocket_timer -= 0.03
            w.rocket_frame += 1
        if w.rocket_frame > 24:
            w.rocket_active = false; spr.visible = false
            set_material(spr, MAT_24); set_size(spr,24,24)
        else:
            set_material(spr, zpad(dec(w.rocket_frame), 3))

// C. killer fireballs
for w in worms:
    if not w.fireball_active: continue
    w.fireball_timer += dt
    while w.fireball_timer > 5.0/speed:
        w.fireball_timer -= 5.0/speed
        w.fireball_frame = (w.fireball_frame+1)%3
        set_size(w.fireball_sprite, 16+2*w.fireball_frame, 16+2*w.fireball_frame)
    w.fireball_pos += dir(w.fireball_angle) * (3.0*speed*dt)
    w.fireball_sprite.pos = w.fireball_pos + (16,56)
    carve_box(w.fireball_pos, 5, 0xFF)
    cut_worms_in_radius(w.fireball_pos, 7.0, include_owner=true)
    if out_of_bounds(w.fireball_sprite, -10,650,-10,490):
        w.fireball_active = false; w.fireball_sprite.visible = false

// D. shooter shots
for w in worms:
    for i in 0..6:
        if not w.shot_active[i]: continue
        w.shot_pos[i] += dir(w.shot_angle[i]) * (2.2*speed*dt)
        spr.pos = w.shot_pos[i] + (16,56)
        if out_of_bounds(spr,-10,650,-10,490):
            spr.visible = false; w.shot_active[i] = false
for w in worms:
    for i in 0..6:
        if not w.shot_active[i]: continue
        carve_box(w.shot_pos[i], 5, 0xFF)
        cut_worms_in_radius(w.shot_pos[i], 5.0, skip_owner=w.index)

// E. viruses
for w in worms:
    for i in 0..63:
        if not w.virus_active[i]: continue
        w.virus_timer[i] += dt
        while w.virus_timer[i] >= w.virus_interval[i]:
            w.virus_timer[i] -= w.virus_interval[i]
            w.virus_frame[i] = (w.virus_frame[i]+1) & 0xF
        set_material(w.virus_sprite[i],
                     "virus" + virus_frame_map[w.virus_frame[i]] + w.virus_suffix)
        if w.virus_state[i] == 0:
            vx = rnd(3648) + w.virus_base_x[i] - 1824
            vy = rnd(2448) + w.virus_base_y[i] - 1224
            w.virus_pos[i] += (vx,vy) * (2.0*speed*dt/80.0)
        else:
            switch w.virus_state[i]:
              1: w.virus_pos.y -= 100*dt; if y < -8: state=2
              3: w.virus_pos.y += 100*dt; if y > 416: state=4
              2: w.virus_pos.x += 100*dt; if x > 616: state=3
              4: w.virus_pos.x -= 100*dt
                 if x+16 < -10: { active=false; sprite.visible=false }
        // edge re-evaluation runs for ALL viruses, including state 0 (0x8b78e1)
        if x < -8: state=1
        if x > 616: state=3
        if y < -8: state=2
        if y > 416: state=4
        if w.virus_ctrl_active and not w.virus_follow:
            d = dist(w.head, w.virus_pos[i])
            w.virus_pos[i] += (w.head - w.virus_pos[i]) * (0.2*speed*dt)/d
        w.virus_sprite[i].pos = w.virus_pos[i] + (16,56)
        carve_box(w.virus_pos[i], 5, 0xFF)
        cut_worms_in_radius(w.virus_pos[i], 6.0, skip_owner=w.index,
                            skip_antivirus=true)

// F. lasers
for w in worms:
    if not w.laser_active: continue
    w.laser_timer += dt
    while w.laser_timer > 5.0/speed:
        w.laser_timer -= 5.0/speed
        w.laser_frame = (w.laser_frame+1)%3
        th = 12+2*w.laser_frame
        set_width (w.laser_spr[2], th); set_width (w.laser_spr[3], th)
        set_height(w.laser_spr[0], th); set_height(w.laser_spr[1], th)
    w.laser_spr[0].x += 2*speed*dt; w.laser_spr[1].x -= 2*speed*dt
    w.laser_spr[2].y += 2*speed*dt; w.laser_spr[3].y -= 2*speed*dt
    if w.laser_spr[0].x>650 or w.laser_spr[1].x<-10 or
       w.laser_spr[2].y>490 or w.laser_spr[3].y<-10:
        hide all 4; w.laser_active = false; continue
    // map clear at tips
    for k in 0..1:  carve_box_sprite(w.laser_spr[k], halfx=5, halfy=2)
    for k in 2..3:  carve_box_sprite(w.laser_spr[k], halfx=2, halfy=5)
    // kill: within 4 px box around each tip
    for k in 0..3:
        for every worm v != w:
            if abs(v.head.x - (spr.x-16)) < 4 and
               abs(v.head.y - (spr.y-56)) < 4: cut(v)
            for j 0..4: same test on segments -> clear_segment(v,j)

// G. death sprites
for w in worms:
    if not w.death_sprite.visible: continue
    w.death_timer += dt
    if w.death_timer <= 1.0:
        w.death_sprite.pos += dir(w.heading) * (3*dt)
        s = 16 - 8*w.death_timer
        set_size(w.death_sprite, s, s)
    else:
        w.death_sprite.visible = false
```

Helpers:
```
cut_worms_in_radius(p, r, include_owner, skip_owner, skip_antivirus, return_hit):
    hit=false
    for w in worms:
        if not w.alive: continue
        if w.index == skip_owner: continue
        if skip_antivirus and w.anti_virus: continue
        if dist(w.head, p) < r: FUN_0089e114(w); hit=true
        for i in 0..4:
            if w.seg_active[i] and dist(w.seg[i], p) < r:
                FUN_0089e340(w,i); hit=true
    return hit
```

### 11.2 `update_bonuses(dt)` (= `FUN_008a1894` per slot + `FUN_0089f610`)

```
if not g.bonuses_enabled: return
for slot in 0..g.player_count-1:
    switch slot.state:
      0: slot.timer = rnd(round(speed))/10; slot.state=1
      1: slot.timer=0; slot.state=2
         slot.type = rnd(11)
         if slot.type==9: ar++; if ar+av >= players/2: slot.type=rnd(9)
         if slot.type==10: av++; if ar+av >= players/2: slot.type=rnd(9)
         slot.x = rnd(0x224)+30; slot.y = rnd(0x15C)+30
         beam.pos=(x+15,y+57); beam.material="00"; beam.visible=true
         icon.pos=(x+16,y+56); icon.material=icon_frame(slot.type,0); icon.visible=false
         play("bonus.mp3")
      2: slot.timer += dt; n=round(slot.timer*100)
         if not icon.visible and n>72: icon.visible=true; slot.state=3; slot.t=now
         if n < 144: beam.material = zpad(dec(n/3),2)
         else: beam.visible=false; slot.state=4
               slot.timer = 750/speed + rnd(round(speed))/10
      3: slot.timer += dt; n=round(slot.timer*100)
         icon.material = icon_frame(slot.type, rnd(4))
         if n < 144: beam.material = zpad(dec(n/3),2)
         else: beam.visible=false; slot.state=4
               slot.timer = 750/speed + rnd(round(speed))/10
      4: slot.timer -= dt; icon.material=icon_frame(slot.type,rnd(4))
         if slot.timer<0: slot.state=5; slot.timer=20/speed; icon.visible=false
      5: slot.timer -= dt; icon.material=icon_frame(slot.type,rnd(4))
         if slot.timer<0: slot.state=6; slot.timer=20/speed; icon.visible=true
      6: slot.timer -= dt; icon.material=icon_frame(slot.type,rnd(4))
         if slot.timer<0: slot.state=7; slot.timer=20/speed; icon.visible=false
      7: slot.timer -= dt; icon.material=icon_frame(slot.type,rnd(4))
         if slot.timer<0: slot.state=8; slot.timer=20/speed; icon.visible=true
      8: slot.timer -= dt; icon.material=icon_frame(slot.type,rnd(4))
         if slot.timer<0: slot.state=9; slot.timer=20/speed; icon.visible=false
      9: slot.timer -= dt; icon.material=icon_frame(slot.type,rnd(4))
         if slot.timer<0: slot.state=10; slot.timer=20/speed; icon.visible=true
      10: slot.timer -= dt; icon.material=icon_frame(slot.type,rnd(4))
          if slot.timer<0:
              icon.visible=false; slot.state=0
              if slot.type==9: ar--; if slot.type==10: av--

    if 3 <= slot.state <= 9:
        picked = false
        for w in worms:
            if not w.alive: continue
            if in_box(w.head, slot.x, slot.y): apply_bonus(w, slot); picked=true
            else:
                for i in 0..4:
                    if w.seg_active[i] and in_box(w.seg[i], slot.x, slot.y):
                        apply_bonus(w, slot, segment=i); picked=true
        if picked:
            icon.visible=false; beam.visible=false; slot.state=0

in_box(p, x0, y0): return x0-9 < p.x < x0+7 and y0-7 < p.y < y0+9
```

`icon_frame(type, r)` table: see §5.3 (index `r` 0..3).
`apply_bonus` implements §5.3; mana is a double with no upper clamp.

### 11.3 `update_fireballs/diggers/xonix/bombs` — see §6.

---

## 12. Known quirks/bugs in the original (keep or fix deliberately)

1. Bonus icon is not collectible during the first 0.72 s and the last visible 0.4 s
   (states 2 and 10 are excluded from the pickup test).
2. Atomic target-phase materials `"200".."204"` do not exist; the sprite keeps `"target"`.
3. `"tripple"` is used for shooter shots but is absent from `preload.dat`.
4. Digger/xonix use a slightly different coordinate convention (xonix Y is raw, not +56).
5. Bonus anti-rocket/anti-virus counters are incremented twice (spawn + pickup) and
   decremented only on natural despawn, so each pickup permanently reduces future
   availability for the round.
6. `FUN_0089e114` allows cutting only for jobs 8 and 13; all other jobs die on the first
   projectile hit even if they have multiplier-style body segments.
7. The atomic bomber has **no owner check**; it can (and normally must) run from its own
   bomb. Rocket, killer fireball, shots, lasers and viruses all exclude their owner.
8. The killer fireball, shots, lasers and viruses exclude only the owner, not teammates.
9. `FUN_008b42cc` uses the previous head position (`+0x20`) for effect collision, while the
   movement/painting/pickup code uses the new head (`+0x30`); effects are therefore one
   frame “behind” worm movement (≈1 px at 50 px/s and 60 fps).
10. Effects tick only while `DAT_00905354 == 1`; pausing does not advance their timers.

---

## 13. Reference map of the Ghidra files

| Function | Address | File |
|---|---|---|
| `FUN_008b42cc` | 0x8b42cc | `analysis/decomp/decomp2/008b42cc_FUN_008b42cc.c` |
| `FUN_008bd87c` | 0x8bd87c | `…/008bd87c_FUN_008bd87c.c` |
| `FUN_008bdd54` | 0x8bdd54 | `…/008bdd54_FUN_008bdd54.c` |
| `FUN_008be250` | 0x8be250 | `…/008be250_FUN_008be250.c` |
| `FUN_008be488` | 0x8be488 | `…/008be488_FUN_008be488.c` |
| `FUN_0089e368` | 0x89e368 | `…/0089e368_FUN_0089e368.c` |
| `FUN_0089e114` | 0x89e114 | `…/0089e114_FUN_0089e114.c` |
| `FUN_0089e340` | 0x89e340 | `…/0089e340_FUN_0089e340.c` |
| `FUN_008a1894` | 0x8a1894 | `…/008a1894_FUN_008a1894.c` |
| `FUN_0089f610` | 0x89f610 | `…/0089f610_FUN_0089f610.c` |
| `FUN_008a0df4` | 0x8a0df4 | bonus icon material by type |
| `FUN_008a1028` | 0x8a1028 | bonus icon 4-frame animation |
| `FUN_008b9ae4` | 0x8b9ae4 | config load |
| `FUN_008b9b5c` | 0x8b9b5c | config save |
| `FUN_008b9bd4` | 0x8b9bd4 | configured player count |
| `FUN_008ba298` | 0x8ba298 | alive worm count |
| `FUN_008ba1d0` | 0x8ba1d0 | alive team count |
| `FUN_008a2354` | 0x8a2354 | per-round worm init |
| `FUN_008a60e0` | 0x8a60e0 | main state machine / round setup |
| `FUN_00897ea8` | 0x897ea8 | per-worm move / trail / jobs |
| `FUN_00896c10` | 0x896c10 | frame hook / dt |
