> **SUPERSEDED — DO NOT USE AS EVIDENCE (2026-11-27).**
>
> This document was written before the documentation-first rewrite. It contains
> unverified claims and at least one accepted-as-wrong section (menu hover).
> The authoritative, citation-backed reference is now `docs/original/`.
> Keep this file only as a pointer; verify every claim against the decompiled
> code before using it.

# WurmieMania — per-worm simulation update

**Function:** `FUN_00897ea8` — `TCerv.Update(dt)`  
**Binary:** `WurmieMania.exe`, image base `0x800000`  
**Code range:** `0x897ea8 .. 0x89d567` (ends with `ret 0x8`), size **22208 bytes**.  
  ⚠ `analysis/decomp/decomp2/index.tsv` lists `size=11431`, which is wrong — the function
  continues far past that point (the jump table and all post-switch blocks below are part of it).
**Caller:** state-machine case 1 in `FUN_008a60e0` (`analysis/decomp/decomp2/008a60e0_FUN_008a60e0.c:886-905`),
once per **active** worm (`+0x04 != 0`), in worm-array order `i = 0..11`, then `FUN_008b42cc` once for
all projectiles. Every frame `FUN_00896c10` sets globals then calls the state machine then the input
function (`00896c10_FUN_00896c10.c:25-30`).

This document is written so that the update can be re-implemented without reading x87 assembly.
All offsets are byte offsets into the `TCerv` instance. Addresses in `[]` are the EXE VA.
Line numbers like `decomp:2339` refer to `analysis/decomp/decomp2/00897ea8_FUN_00897ea8.c`.

---

## 1. ABI / parameters

Delphi register convention: `eax` = `Self`, `edx`/`ecx` = first two stack-substitute params,
remaining args on the stack. `ret 0x8` pops two 4-byte words.

```
FUN_00897ea8(TCerv *self, u32 unused_edx, u32 unused_ecx, f64 dt /*stack [ebp+8]*/, u32 dt_hi)
```

* `self` is `&DAT_00905370[i]` (the worm pointer array).
* The two register params are **never read** by the body (only echoed into the unused 3rd argument
  of the sprite-vertex setter). The effective signature is `update(self, dt: f64)`.
* `dt` is the frame delta `_DAT_008c8a44` = `now - prev_now` (`008a60e0_FUN_008a60e0.c:895-896`).
* `dt` is clamped to **0.1 s** at entry (`[0x897eb3]`, `decomp:325`):
  `if (0.1 < dt) dt = 0.1;`
* The **global** `_DAT_008c8a44` is *not* clamped; two blocks (infernal rotation, thicker radius)
  deliberately use the unclamped global (`[0x89abbd]`, `[0x89ac09]`, `[0x89b31f]`, `[0x89b369]`).

---

## 2. Coordinate system, playfield, units

* World coordinates are **pixels**, `x ∈ [0,607]`, `y ∈ [0,407]`. `x` = column (right), `y` = row
  (down). `+x` is `cos(angle)`, `+y` is `sin(angle)`; angle `0°` points right, `90°` points down.
* Angles are **degrees**, doubles, wrapped into `[0,360]` (see §7.5). Turn rate is **400 °/s**.
* Speed is **pixels/second** (double), stored in `+0x60`.
* The playfield is the global byte array `DAT_008c8a54`, **608 × 408 = 0x3c900** bytes, row stride
  **0x260 (608)**. Index = `row*608 + col`. `0xff` = empty. `0..11` = owning player index
  (= worm `+0x48`). `12` = Xonix barrier (written by `FUN_008be250`, `008be250_FUN_008be250.c:94`),
  lethal to every worm because it is “not empty and not mine”.
* The worm is a **raster trail**, not a polyline. Each head/branch paints a **2×2 cell brush**
  `(x,y),(x-1,y),(x,y-1),(x-1,y-1)` into the map. Collision is tested against map cells only.
* Sprite coordinates are passed as `(world.x + 16, world.y + 16 + 40)`; `16` and `40` are kept in
  this document as the literal sprite offsets (`_DAT_0089d5c4`, `_DAT_0089d5c8`).
* `Round()` is Delphi `Round` = x87 `FISTP` with the default control word → **round-to-nearest,
  ties-to-even**. Use that in Rust (`f64::round_ties_even`) if bit-exactness matters.

---

## 3. `TCerv` object layout (instance size `0x1254`)

All doubles are 8-byte aligned. `f32`/`f64` indicate stored precision; all arithmetic is x87
80-bit but results are stored as `f64`.

| Offset | Type | Meaning | Evidence |
|---:|---|---|---|
| `+0x00` | ptr | VMT | implicit |
| `+0x04` | u8 | **active** (alive & in round); 0 stops the worm update | `decomp:2941`, `0089e114:64` |
| `+0x08` | f64 | **anchor/tail x** (spawn point; swapped by reverser) | `0089d998:33`, `decomp:384` |
| `+0x10` | f64 | **anchor/tail y** | `0089d998:38`, `decomp:398` |
| `+0x18` | f64 | **anchor/tail angle** (deg), init `head_angle + 180` | `0089d998:40-48,265` |
| `+0x20` | f64 | **previous head x** (start of this frame’s trail segment) | `decomp:2351`, `[0x89c8c7]` |
| `+0x28` | f64 | **previous head y** | `decomp:2356`, `[0x89c8d9]` |
| `+0x30` | f64 | **current head x** | `decomp:2351` |
| `+0x38` | f64 | **current head y** | `decomp:2356` |
| `+0x40` | f64 | **head angle** (deg) | `[0x89b622]` |
| `+0x48` | u8 | **player index** 0..11 (same value used as map cell) | `decomp:810,1416` |
| `+0x4c` | u32 | `TColor` (set per player, `00895d90:345-357`) | `00895d90_FUN_00895d90.c:345` |
| `+0x50` | u8[4] | not touched by update | — |
| `+0x54` | u8 | **left key held** | `decomp:2333`, `008af568:0x8af798` |
| `+0x55` | u8 | **right key held** | `decomp:2338` |
| `+0x56` | u8 | left key code (setup record byte 8) | `008a60e0:530` |
| `+0x57` | u8 | right key code (record byte 9) | `008a60e0:545` |
| `+0x58` | u8 | fire key code (record byte 10) | `008a60e0:561` |
| `+0x59` | u8 | **fire / “job active this frame”** (see §5) | `decomp:339`, `008af568` |
| `+0x60` | f64 | **speed**, px/s; reset from base every frame | `decomp:329,384` / `[0x898042]` |
| `+0x68` | f64 | **mana** (doubles as job timer); init **81.0**, floor 1.0 | `0089d998:25-26`, `decomp:342` |
| `+0x70` | u8 | **job code** 0..20 (see §10) | `decomp:340`, `008a60e0:713` |
| `+0x71` | u8 | player index of the **stopper** that stopped me | `008af568:0x8afa79` |
| `+0x72` | u8 | **stopped-this-frame flag** | `decomp:2319`, `008af568:0x8af73f` |
| `+0x74` | ptr | fireball sprite (texture `shot`) | `decomp:419,438` |
| `+0x78` | f64 | fireball x | `decomp:431` |
| `+0x80` | f64 | fireball y | `decomp:435` |
| `+0x88` | f64 | fireball angle (deg) | `decomp:427` |
| `+0x90` | u8 | **fireball active** (also used as generic “projectile busy” gate by cases 14/15) | `decomp:412,1581` |
| `+0x98` | f64 | fireball animation state (zeroed on launch) | `decomp:439-441` |
| `+0xa0` | u8 | fireball sub-state (zeroed) | `decomp:441` |
| `+0xa4` | ptr[7] | shooter bullet sprites | `0089e368:769` |
| `+0xc0` | f64[7] | shooter bullet x (`+0xc0+i*8`) | `decomp:1602` |
| `+0xf8` | f64[7] | shooter bullet y (`+0xf8+i*8`) | `decomp:1606` |
| `+0x130` | f64[7] | shooter bullet angle (`+0x130+i*8`) | `decomp:1598` |
| `+0x168` | u8[7] | shooter bullet active | `decomp:1608`, `00897ba0` |
| `+0x170` | f64 | shooter next-shot time = `now + 11.5/speed` | `decomp:1612` |
| `+0x179` | u8 | shooter burst active | `decomp:1581` |
| `+0x17a` | u8 | shooter shot index 0..6 | `decomp:1610,1893` |
| `+0x17c` | ptr[4] | laser sprites (`+0x17c,+0x180,+0x184,+0x188`) | `decomp:456-478` |
| `+0x1d0` | u8 | **laser active** | `decomp:451` |
| `+0x1d8` | f64 | laser animation state (zeroed) | `decomp:479-481` |
| `+0x1e0` | u8 | laser sub-state (zeroed) | `decomp:481` |
| `+0x1e4` | ptr | death (“rip”) sprite | `0089e114:69`, `0089e368:306` |
| `+0x1f8` | f64 | death animation time (zeroed on death) | `0089e114:74` |
| `+0x200` | u8[5] | **branch/segment active flags** | `decomp:498,640` |
| `+0x208` | f64[5] | branch x | `decomp:511` |
| `+0x230` | f64[5] | branch y | `decomp:515` |
| `+0x258` | f64[5] | branch angle (deg) | `decomp:517` |
| `+0x280` | f64[5] | branch previous x | `decomp:605` |
| `+0x2a8` | f64[5] | branch previous y | `decomp:618` |
| `+0x2d0` | u8 | “branches already spawned / 5th branch used” | `decomp:528,566` |
| `+0x2d4` | ptr[65] | virus sprites | `0089e368:672` |
| `+0x3d8` | f64[65] | virus x | `decomp:680` |
| `+0x5e0` | f64[65] | virus y | `decomp:689` |
| `+0x7e8` | u8[65] | virus active | `decomp:640` |
| `+0x830` | f64[65] | virus random-walk accumulator (initialized 0) | `decomp:699`, `008b42cc:4361-4508` |
| `+0xa38` | f64[65] | virus random-walk interval (`0.02 + Random(5)/100`) | `decomp:707`, `008b42cc:4398` |
| `+0xc40` | u8[65] | virus per-virus state (initialized 0) | `decomp:712`, `008b42cc:4521` |
| `+0xc84` | i32[65] | virus direction velocity x | `decomp:737` |
| `+0xd88` | i32[65] | virus direction velocity y | `decomp:762` |
| `+0xe8c` | u8[65] | virus direction state: 1=up, 2=right, 3=down, 4=left | `decomp:767`, `008b42cc:3956-4234` |
| `+0xed0` | string | per-player virus texture base (`"a".."l"`) | `decomp:812-846` |
| `+0xed4` | u8 | virus-controller mode (`0` infester, `1` controller) | `decomp:847`, `decomp:1862` |
| `+0xed5` | u8 | controller follow/random toggle | `decomp:1867-1872` |
| `+0xed8` | ptr | rocket / atomic-bomb sprite | `decomp:1227` |
| `+0xee0` | f64 | launch x (rocket/atomic) | `decomp:1046` |
| `+0xee8` | f64 | launch y | `decomp:1048` |
| `+0xef0` | f64 | projectile flight time | `008b42cc:880` |
| `+0xef8` | i32 | projectile phase / countdown (atomic starts 200) | `decomp:1266`, `008b42cc:894` |
| `+0xefc` | u8 | **rocket active** | `decomp:1038` |
| `+0xefd` | u8 | rocket “just launched / needs first target” | `decomp:1045` |
| `+0xf00` | f64 | rocket x | `decomp:1052` |
| `+0xf08` | f64 | rocket y | `decomp:1056` |
| `+0xf10` | f64 | rocket target x | `decomp:1060` |
| `+0xf18` | f64 | rocket target y | `decomp:1064` |
| `+0xf20` | u8 | **atomic bomb active** | `decomp:1243` |
| `+0xf24` | i32 | spawn ordinal (0..n-1 within round) | `008a60e0:730` |
| `+0xf28` | u8 | **speed bonus active** | `decomp:331` |
| `+0xf30` | f64 | speed bonus start time | `0089f610:1232` |
| `+0xf38` | f64 | speed bonus factor (`2.0` or `0.5`) | `0089f610:1236` |
| `+0xf40` | u8 | current left key state | `008af568:0x8af6c0` |
| `+0xf41` | u8 | current right key state | |
| `+0xf42` | u8 | current fire key state | |
| `+0xf43` | u8 | previous left key state | `008af568:0x8af6e0` |
| `+0xf44` | u8 | previous right key state | |
| `+0xf45` | u8 | previous fire key state | |
| `+0xf80` | u8 | atomic “armed this frame” flag for AI | `decomp:337,1267`; read in `008acf24:637` |
| `+0x11f0` | ptr | teleporter sprite (`tele00`) | `decomp:1556` |
| `+0x11f4` | u8 | teleporter effect active | `decomp:1566` |
| `+0x11f8` | f64 | teleporter effect start time | `decomp:1567` |
| `+0x1200` | f64 | teleporter effect end time = `now + 50/base_speed` | `decomp:1569` |
| `+0x120c` | ptr | auxiliary worm glow particle emitter A | `00895d90:253` |
| `+0x1210` | ptr | auxiliary worm glow particle emitter B | `00895d90:304` |
| `+0x1214` | ptr | infernal flame sprite A | `decomp:1965` |
| `+0x1218` | ptr | infernal flame sprite B | `decomp:1977` |
| `+0x121c` | ptr | material for glow A | `00895d90:215` |
| `+0x1220` | ptr | material for glow B | `00895d90:224` |
| `+0x1224` | ptr | material used by flame A | `00895d90:229` |
| `+0x1228` | ptr | material used by flame B | `00895d90:239` |
| `+0x1230` | f64 | infernal flame A angle | `decomp:1953` |
| `+0x1238` | f64 | infernal flame B angle | `decomp:1958` |
| `+0x1240` | i32 | thicker state: `0` = shrink, `1` = grow | `decomp:1645`, `008af568:0x8afd51` |
| `+0x1248` | f64 | thicker radius, 1.0 .. 16.0 | `decomp:2232` |
| `+0x1250` | u8 | anti-virus bonus (walk over enemy viruses) | `0089f610:1282` |
| `+0x1251` | u8 | anti-rocket bonus (rockets ignore me) | `0089f610:1265` |

**Not verified / probably side data:** `+0x50..+0x53`, `+0x5a..+0x5f`, `+0x18c..+0x1cf`,
`+0xf2c`, `+0xf3c`, `+0x11e4..+0x11ef`. These are not read by the worm update.

---

## 4. Globals and constants

### 4.1 Type of each constant (important — the decompiler prints many of them as doubles)

| Address | Type | Value | Use |
|---|---|---|---|
| `0x89d56c` | **TBYTE** | `0.1` | max dt |
| `0x89d578` | f32 | `5.0` | speed-bonus duration; branch spacing; pauser cost/s |
| `0x89d57c` | f32 | `50.0` | traveller/warper cost/s; reproducer outer offset; teleporter effect duration numerator |
| `0x89d580` | f32 | `1.0` | mana floor; movement epsilon; min thick radius |
| `0x89d584` | f32 | `35.0` | speeder cost/s |
| `0x89d588` | f32 | `2.0` | speeder ×2; trail samples per pixel |
| `0x89d58c` | f32 | `70.0` | stopper cost/s |
| `0x89d590` | f32 | `10.0` | reverser cost; infernal radius; thicker rate |
| `0x89d5ac` | f32 | `20.0` | killer/laser cost; repeller cost/s |
| `0x89d5b0` | **TBYTE** | `π` | deg→rad |
| `0x89d5bc` | f32 | `180.0` | deg→rad divisor |
| `0x89d5c0` | f32 | `7.0` | projectile spawn forward offset |
| `0x89d5c4` | f32 | `16.0` | sprite X centre offset |
| `0x89d5c8` | f32 | `40.0` | sprite Y extra offset; multiplier/reproducer cost; teleporter clear radius; infernal cost/s |
| `0x89d5e4` | f32 | `9.0` | laser lateral offset |
| `0x89d5fc` | f32 | `60.0` | multiplier branch angle ±60 |
| `0x89d600` | f32 | `0.0` | angle minimum / zero offset |
| `0x89d604` | f32 | `120.0` | multiplier branch angle ±120 |
| `0x89d620` | f32 | `90.0` | reproducer perpendicular angle |
| `0x89d624` | f32 | `25.0` | reproducer wing offset |
| `0x89d628` | f32 | `80.0` | virus batch cost |
| `0x89d62c` | f32 | `22.5` | infester virus angular step |
| `0x89d630` | f32 | `24.0` | infester virus radius |
| `0x89d634` | f32 | `100.0` | virus random timer denominator |
| `0x89d638` | **TBYTE** | `0.02` | virus random timer base |
| `0x89d644` | f32 | `304.0` | field centre x |
| `0x89d648` | f32 | `204.0` | field centre y |
| `0x89d700` | f32 | `1000.0` | repeller push coefficient |
| `0x89d718` | f32 | `300.0` | infernal rotation deg/s; rocket default target distance |
| `0x89d758` | **TBYTE** | `0.3` | erector sound de-bounce |
| `0x89d78c` | f32 | `11.5` | shooter shot interval numerator |
| `0x89d7a4` | f32 | `32.0` | virus-controller spawn radius |
| `0x89d7a8` | f32 | `360.0` | angle wrap |
| `0x89d7ac` | f32 | `320.0` | infernal sprite X origin offset (render only) |
| `0x89d7b0` | f32 | `240.0` | infernal sprite Y origin offset (render only) |
| `0x89d7b4` | f32 | `4.0` | infernal clear half-size |
| `0x89d7b8` | f32 | `6.0` | infernal kill radius |
| `0x89d7bc` | f32 | `400.0` | turn rate deg/s |
| `0x8affe0` | f32 | `1.0` | “has mana” test in input/AI |
| `0x8b0054` | **TBYTE** | `0.3` | infernal/thick sound de-bounce |
| `0x8c8a44` | f64 | frame dt | global delta |
| `0x8c8a4c` | f64 | now | seconds since game start |
| `0x905368` | f64 | base speed | set to 50.0 at round start (`008a60e0:568`), can be overridden by setup (`008a60e0:868-881`) |
| `0x8c8a54` | u8[0x3c900] | playfield | |
| `0x905370` | `TCerv*[12]` | worm pointers | |
| `0x9084cc` | struct[12]×12 B | player config: `[0]`=type, `[1]`=job, `[8..10]`=keys, `[11]`=team | `008a60e0:462-565` |
| `0x92cf64` | i32[12] | solo round-win counters | `008a60e0:1105` |
| `0x92cf98` | i32[4] | team round-win counters | `008a60e0:1117` |

> Note: `0x8b0040` (mentioned in the task prompt) is **not referenced by any instruction**; it lies
> inside the embedded sound-filename string table (`"infernal.mp3\0"` etc.), not a float constant.
> The actual float/TBYTE constants near it are `0x8affe0=1.0` and `0x8b0054=0.3`.

### 4.2 Player configuration record (`0x9084cc + player*12`)

```
+0: u8  type      (0/2 = human-ish, 1 = not playing, 3/4 = computer; 4 enables AI assists)
+1: u8  job       (0xff = random -> assigned 1..20 at round start; 008a60e0:478-490)
+2..+7: name / colour data (not used by update)
+8: u8  left key code
+9: u8  right key code
+10: u8 fire key code
+11: u8 team id (1..4)
```
`type != 1` ⇒ worm active and mana set to **81.0** (`008a60e0:1430-1462`; the two stores are
`[+0x68]=0`, `[+0x6c]=0x40544000`, i.e. the double `0x4054400000000000` = **81.0**, not 80.0 —
this extra point is what makes an 80-cost ability usable from a “full” bar).

### 4.3 Helper functions used by the update

| Address | Meaning |
|---|---|
| `0x802b1c` | `fcos` — **cosine** (the decompiler calls it before “sin” uses; do not trust names) |
| `0x802b44` | `fsin` — **sine** |
| `0x802b54` | `FISTP qword` — `Round(x)` to int64 in `eax:edx` (int32 range-checked by callers) |
| `0x80317c` | `Random(n)` — LCG, returns `0..n-1`, seed `0x8c2008` |
| `0x897bf4` | `ClampToMap(x,y, caller_ebp)` — `ix=Round(x)` clamped `0..607`, `iy=Round(y)` clamped `0..407`; stores into caller locals `[ebp-4]`, `[ebp-8]` |
| `0x86cdb8` | `SetVertex(obj, index, value: f32)` — writes `obj[0x18+index*4]` then fires VMT `+0x10` |
| `0x888cbc` | `SetWidth(obj, f32)` (`obj+0x98`) |
| `0x888ce4` | `SetHeight(obj, f32)` (`obj+0x9c`) |
| `0x888d0c` | `SetRotation(obj, f32)` (`obj+0xa0`) |
| `0x8777fc` / `0x87783c` | select material library / set texture by name |
| `0x8c0674` | `PlaySound(name, x: f64)`: pan = `clamp(Round(x*200/608)-100, -100, 100)`, then `0x8c0468` |
| `0x89e114` | worm death / branch promotion (§8) |
| `0x89e340` | clear branch active flag `+0x200+i = 0` |
| `0x897ba0` | “any of the player's 7 shooter bullets active?” |
| `0x897c84` | AI auto-fire assist (§5.2) |
| `0x897528` | erector line rasteriser (§10.14) |

---

## 5. Control inputs (`+0x54`, `+0x55`, `+0x59`)

These flags are produced **before** the update by `FUN_008af568` (called from `FUN_00896c10` after
the state machine; so they apply to the next frame).

### 5.1 Continuous vs one-shot

* `+0x54`/`+0x55` = “left/right **held**” (`008af568:0x8af76f-0x8af807`). They are **not** edge
  events:
  ```
  left  = key_left  && !key_right
  right = key_right && !key_left
  ```
  (simultaneous presses cancel).
* `+0x59` = “fire / job active”. It is 0 by default each frame and set by a job-specific table:
  * **Rising edge** of the fire key (`pressed now && not pressed last frame`,
    `008af568:0x8af822-0x8af841`) runs the job’s activation block. All jobs set `+0x59=1` there
    (some only if certain conditions also hold).
  * While the fire key is **held** (`008af568:0x8afd5b`), jobs
    **1 traveller, 2 speeder, 3 stopper, 4 warper, 10 repeller, 17 infernal, 18 thicker, 19 pauser**
    set `+0x59=1` again. For job 3 the held block first re-applies the stop flags
    (`008af568:0x8afdea-0x8afecd`) and then reaches the shared `+0x59=1` store at
    `008af568:0x8afeda`; the other continuous jobs jump straight to that store via
    `008af568:0x8afdcd`.
  * Net result: **continuous jobs** run every held frame; **one-shot jobs**
    (5,6,7,8,9,11,12,13,14,15,16,20) run only on the frame the key goes down.
* On release (`008af568:0x8afef2`): job 17 hides the infernal flames (sets
  `[+0x120c/+0x1210].+0x78 = 1`), job 18 clears `+0x1240`.

Activation blocks also play the “job” sounds (`traveller.mp3`, `speeder.mp3`, `pause.mp3`,
`repeller.mp3`, `infernal.mp3`, `thick.mp3`) but **only if `+0x68 > 1.0`**.

**Timing:** `FUN_00896c10` calls the state machine (which calls the worm update) **before**
`FUN_008af568` (input). The flags produced by the input function are therefore consumed by the
**next** update. This one-frame delay is harmless for held keys but is part of the exact timing for
press/release edges. `FUN_00897ea8` itself never polls the keyboard.

### 5.2 AI assists (`FUN_00897c84`)

Called from inside the worm update when the player’s config `type == 4`:

* `mode 1` (traveller): `+0x59 = 1`, `mana -= 50*dt`, floor 1.0.
* `mode 4` (warper): `+0x59 = 1`, `mana -= 50*dt`, floor 1.0.
* `mode 5` (reverser): `+0x59 = 1`, `mana -= 10`, floor 1.0, then perform the
  reverser swap (`0x897d73-0x897e97`). Not called from the update.

---

## 6. Initial state at round start / spawn (`FUN_0089d998`)

For each active worm at round start (`008a60e0:1420-1462`):
```
active = 1
mana   = 81.0
+0xf24 = spawn ordinal (0..n-1)
job    = config[player].job (0xff resolved to Random(20)+1 at 008a60e0:478)
```
Then `FUN_0089d998(worm)` (`0089d998_FUN_0089d998.c:25-266`) sets:

```
mana (+0x68) = 81.0
switch spawn_pattern (DAT_0090855e, 0..5):
  case 0..2: positions on a circle around (304,204)
  case 3:    grid / corners
  case 4:    rejection-sampled random points (min distance 100)
  case 5:    evenly spaced rows
tail  +0x08/+0x10 = chosen point
tail  +0x18       = chosen angle (degrees, wrapped 0..360)
head  +0x40       = tail_angle
head  +0x30/+0x38 = same point
prev  +0x20/+0x28 = same point
tail  +0x18      += 180            // tail points opposite to head
```
So at spawn the head and anchor are the same point; the anchor angle points backwards. The
reverser later swaps head/anchor (see §10.5), which makes the worm run from its spawn anchor.

---

## 7. Exact update flow

```
update(self, dt_raw):
  dt = min(dt_raw, 0.1)                    // [0x897eb3]
  self.speed = BASE_SPEED                  // [0x897ed2]
  if self.speed_bonus_active:              // [0x897ee7]
      self.speed *= self.speed_bonus_factor
      if NOW - self.speed_bonus_start > 5.0:
          self.speed_bonus_active = false
  self.atomic_alarm = false                // +0xf80 = 0 [0x897f2d]
  if self.fire:
      job_switch(self, dt)                 // [0x897f41 .. 0x89a96c]
  post_switch(self, dt_raw)                // shooter burst, infernal, thicker
  movement(self, dt)                       // [0x89b575]
  if self.active:                          // +0x04
      head_collision_and_trail(self)
  branch_loop(self, dt)                    // [0x89c8e5]
```

Important: **all** job logic (including mana drain) is gated on `+0x59` being set this frame.
Movement, bounds checks, trails and branch updates always run for active worms.

### 7.1 Head movement (`[0x89b5e1-0x89b6c1]`, decomp:2333-2358)

```
if left:  angle -= 400*dt
if right: angle += 400*dt
if angle < 0:    angle += 360
if angle > 360:  angle -= 360          // note: strict '>' — 360 is left as 360
ax = angle * π / 180
head.x = prev_head.x + dt * speed * cos(ax)
head.y = prev_head.y + dt * speed * sin(ax)
```
There is **no acceleration, friction or per-frame position clamp**; `speed` is set by §7.0 and by
job 2. Collisions/bounds are handled separately (§7.4/§7.5). `dt` is the clamped local.

### 7.2 Branch movement (`[0x89b6ca-0x89b8e3]`, decomp:2359-2464)

For `i = 0..4`, if `branch_active[i]`:
```
if left:  branch_angle[i] -= 400*dt
if right: branch_angle[i] += 400*dt
wrap branch_angle[i] into [0,360] exactly like the head
branch.x[i] = branch_prev.x[i] + dt*speed*cos(branch_angle[i]*π/180)
branch.y[i] = branch_prev.y[i] + dt*speed*sin(branch_angle[i]*π/180)
```
Branches are **independent kinematic agents**: they do not follow the head; they have their own
angle and own previous position, and they turn at the same 400 °/s. Only jobs 8 and 13 create
them, so for all other jobs the loop is a no-op.

### 7.3 Head out-of-bounds (`[0x89b8e9-0x89bb9a]`, decomp:2465-2594)

First bounds pass, then AI, then second bounds pass (the code really does it twice):

```
out = Round(x) < 1 || Round(x) >= 607 || Round(y) < 1 || Round(y) >= 407
```
(valid head cells: `x 1..606`, `y 1..406`).

If `out` and `config[player].type == 4 && job == 4 (warper) && fire == 0`:
call `FUN_00897c84(player, 4)` (AI turns fire on and pays mana). Then re-test.

If still `out`:
* if `job == 4 && fire && mana > 1.0` → **warp by axis** (`[0x89ba33-0x89bb98]`):
  ```
  if Round(x) < 2:     prev.x = head.x = 612.0
  if Round(x) >= 606:  prev.x = head.x = 2.0
  if Round(y) < 2:     prev.y = head.y = 405.0
  if Round(y) >= 406:  prev.y = head.y = 2.0
  ```
  Each axis is handled independently. `612` and `405` are deliberately **outside** the legal area:
  the worm is “outside” for one frame and must move back in while fire is still held, otherwise it
  dies on the next frame. Setting prev = head prevents a trail line across the screen.
  `teleport.mp3` is played with pan based on the new x.
* else `FUN_0089e114(self)` (death) and **skip** the remaining head probes and head trail;
  execution continues at the branch loop.

### 7.4 Head collision probes (`[0x89bb9a-0x89c22f]`, decomp:2595-2940)

Five probes, in this order (`R = 3.0`, `a = head angle`):

| # | cell coordinate |
|---|---|
| 1 | `(x - 1 + 3*cos(a), y - 1 + 3*sin(a))` — front |
| 2 | `(x, y)` |
| 3 | `(x - 1, y)` |
| 4 | `(x, y - 1)` |
| 5 | `(x - 1, y - 1)` |

Each coordinate is rounded and clamped to `x∈[0,607]`, `y∈[0,407]` (inline, `[0x89bbc3-0x89bc70]`).
For each probe:

```
cell = map[idx]
if cell == player_index:
    if config[player].type == 4 && job == 1 && fire == 0:
        FUN_00897c84(player, 1)                 // AI traveller auto-phases
    if !(job == 1 && fire && mana > 1.0):
        FUN_0089e114(self)                      // die / demote branch
else if cell != 0xff:
    if cell != player_index:
        if config[player].type == 4 && job == 1 && fire == 0:
            FUN_00897c84(player, 1)
        if !(job == 1 && fire && mana > 1.0):
            FUN_0089e114(self)
```

Notes:
* All five probes are evaluated **even after a death** (there is no early return). For jobs 8/13
  this can consume multiple branches in one frame; for normal jobs it can replay the death sound
  and reposition the death sprite several times per frame.
* `cell == own index` is a self-hit; any other non-`0xff` value (other player or Xonix `12`) is a
  hit too.
* `job 1 + fire + mana>1` is the traveller invincibility (“xonix-like” ghosting). It also lets the
  traveller overwrite other trails: the trail paint happens unconditionally after the probes.
* Head probes are **point samples**, not swept. A fast worm can tunnel through a thin wall if `dt`
  is large (dt is capped at 0.1 s → at 50 px/s that is 5 px per update).

### 7.5 Head trail paint (`[0x89c232-0x89c8e5]`, decomp:2941-3250)

Runs only if `+0x04` is still set (alive after probes).

```
dx = head.x - prev_head.x
dy = head.y - prev_head.y
dist = sqrt(dx*dx + dy*dy)
if dist <= 1.0:
    paint_2x2(head.x, head.y)
else:
    n = Round(dist * 2.0) + 1                 // 0.5 px sampling
    for k = 0 .. n-1:
        px = prev_head.x + dx * k / (2.0*dist)
        py = prev_head.y + dy * k / (2.0*dist)
        paint_2x2(px, py)
prev_head = head
```

`paint_2x2(px,py)` — each of the four coordinates is rounded/clamped independently
(`[0x89c771-0x89c8c1]`, `[0x89d2f5-0x89d4dd]`):
```
ix0 = clamp(Round(px  ), 0, 607);  iy0 = clamp(Round(py  ), 0, 407)
ix1 = clamp(Round(px-1), 0, 607);  iy1 = clamp(Round(py-1), 0, 407)
map[iy0*608 + ix0] = player     // (x,   y)
map[iy1*608 + ix0] = player     // (x,   y-1)
map[iy0*608 + ix1] = player     // (x-1, y)
map[iy1*608 + ix1] = player     // (x-1, y-1)
```
(The EXE reloads `x`, `y`, `x-1`, `y-1` from the worm fields before each `Round`, so at the map
border the four cells collapse by clamping rather than wrapping. The four cells are the 2×2 block
around `(x,y)`; the order in which they are written is irrelevant because all four get the same
value.)

`k` stops at `Round(2·dist)`, i.e. the last sample is the current head. The brush is 2×2 because
the worm is 2 px wide. `Round` ties-to-even matters at exact 0.5 values.

### 7.6 Branch collision + trail (`[0x89c8e5-0x89d567]`, decomp:3251-3715)

For `i = 0..4`, if `branch_active[i]`:

1. **Bounds** (same limits as head, `x 1..606`, `y 1..406`). If out:
   * if `job == 4 && fire && mana > 1.0`, continue (warper protection);
   * else `FUN_0089e340(self, i)` (deactivate this branch) and go to next branch.
   (No position warp for branches — a warper branch outside is simply kept alive but not moved back.)
2. **Five collision probes** (same set as head, using the branch’s own angle and position).
   For each hit:
   ```
   if !(job == 1 && fire && mana > 1.0):
       FUN_0089e340(self, i)       // remove branch; NO 00897c84 AI assist here
   ```
   `FUN_0089e340` only clears `+0x200+i`; it does **not** kill the worm and does **not** erase the
   branch’s existing trail cells.
3. **Trail paint** for the branch (same `paint_2x2` sweep as §7.5, using `branch_prev` →
   `branch`). Note: the branch paint runs even if it was just deactivated by a collision above
   (the code does not re-check the flag), so the branch’s last position is still painted.
4. `branch_prev[i] = branch[i]`.

---

## 8. Death and branch promotion (`FUN_0089e114`, 528 bytes)

```
FUN_0089e114(self):
  promoted = false
  if job == 8 (multiplier) or job == 13 (reproducer):
      for i = 0..4:
          if branch_active[i] and not promoted:
              promoted = true
              prev_head = branch[i].pos
              head      = branch[i].pos
              head_angle = branch[i].angle
              branch_active[i] = false
              break
  if not promoted:
      self.active (+0x04) = 0
      hide teleporter sprite (+0x11f0) and clear +0x11f4
      hide glow sprites: [ [self+0x120c]+0x78 ] = 1, [ [self+0x1210]+0x78 ] = 1
      position death sprite (+0x1e4) at (prev_head.x+16, prev_head.y+16+40)
      show death sprite
      +0x1f8 = 0 (f64), +0x1fc = 0
      PlaySound("death.mp3", prev_head.x)
```

Consequences:
* `+0x04=0` means the worm is skipped by the state machine from the next frame onward; its trail
  cells remain in the map and remain lethal to others.
* No score/kill counter is changed here. The game scores **round wins**, not kills: when
  `FUN_008ba298()` (active worms) or `FUN_008ba1d0()` (distinct teams) drops below 2, the state
  machine enters state 6 and increments `0x92cf64[player]` (solo) or `0x92cf98[team]`
  (`008a60e0_FUN_008a60e0.c:1090-1130`). Death itself is only “active=0 + visuals + sound”.
* The death sprite is animated in `FUN_008b42cc` from `+0x1f8` (`008b42cc:5499`).

---

## 9. Mana model

* Storage: `+0x68` f64, initial and per-round reset **81.0** (`0089d998:25-26`,
  `008a60e0:1462`; `0x40544000` is the high word of the double `0x4054400000000000` = 81.0).
  There is **no passive regeneration** anywhere.
* Bonuses (`FUN_0089f610`, called from `FUN_008a1894` when a worm part touches a bonus):
  * cherry: `mana += 40.0`, `ceresna.mp3` (`0089f610:209`)
  * heart: `mana += 80.0`, `srdce.mp3` (`0089f610:1114`)
  * poison: `mana -= 80.0`, then if `mana < 1.0` set `1.0`, `poison.mp3` (`0089f610:1130-1145`)
  * speed up: `+0xf28=1`, `+0xf30=now`, `+0xf38=2.0`, `faster.mp3` (`0089f610:1232`)
  * slow down: `+0xf28=1`, `+0xf30=now`, `+0xf38=0.5`, `slower.mp3` (`0089f610:1232`)
  * There is **no upper clamp** in the code. The UI/manual call 80 “full”, but the real starting
    value is 81.0 and bonuses can push it arbitrarily high.
* Costs are subtracted **before** the “can I use it” test. After subtraction:
  ```
  if mana < 1.0: mana = 1.0;  ability does NOT trigger this frame
  ```
  The combination “start 81, floor 1” reproduces the manual exactly:
  * 20-point action → **4** uses (81→61→41→21→1)
  * 40-point action → **2** uses (81→41→1)
  * 80-point action → **1** use (81→1)
  * reverser (10) → **8** uses (81→71→…→11→1)
  * pauser (5/s) → **16 s** ((81−1)/5)
  * speeder (35/s) → **2.2857 s**, traveller/warper (50/s) → **1.6 s**, stopper (70/s) → **1.1429 s**
  * thicker (10/s) → **8 s**, infernal/repeller (40/s) → **2 s**
  Once mana is 1.0, every further cost subtraction goes below 1 and is clamped back to 1.0, so no
  ability triggers. Continuous jobs test `mana > 1.0` after the per-frame subtraction; flat-cost
  jobs test `mana >= 1.0` after the flat subtraction (which is why the 81st point matters).

---

## 10. Job reference

Job codes (`+0x70`, byte; case table at `[0x897f58]`, decomp:340):

| Code | Job | Cost | Case VA |
|---:|---|---|---|
| 1 | traveller | 50 /s | `0x897fac` |
| 2 | speeder | 35 /s | `0x897feb` |
| 3 | stopper | 70 /s | `0x89804e` |
| 4 | warper | 50 /s | `0x89808d` |
| 5 | reverser | 10 /press | `0x8980cc` |
| 6 | killer (fireball) | 20 /shot | `0x8981ac` |
| 7 | laser shooter | 20 /volley | `0x898346` |
| 8 | multiplier | 40 /multiply | `0x898583` |
| 9 | virus infester | 80 /batch (16) | `0x898e21` |
| 10 | repeller | 20 /s | `0x899321` |
| 11 | rocket launcher | 40 /rocket | `0x8996a6` |
| 12 | atomic bomber | 40 /launch | `0x899b8f` |
| 13 | reproducer | 40 /reproduce | `0x898a30` |
| 14 | erector | 20 /erection | `0x899d30` |
| 15 | teleporter | 40 /teleport | `0x899e51` |
| 16 | shooter | 40 /burst | `0x89a181` |
| 17 | infernal | 40 /s | `0x89a360` |
| 18 | thicker | 10 /s | `0x89a3ca` |
| 19 | pauser | 5 /s | `0x89a425` |
| 20 | virus controller | 80 /batch, 40 /toggle | `0x89a464` |
| 0 | none / random-unresolved | — | `0x89a96c` (default) |

### 10.1 Traveller (1)
* `mana -= 50*dt`; floor to 1.
* No other per-frame action here. Its real effect is in every collision probe and the branch
  probes: `job==1 && fire && mana>1` ⇒ ignore all map hits.
* Holding fire also passes through other worms/xonix.

### 10.2 Speeder (2)
* `mana -= 35*dt`; floor 1.
* If `mana > 1` after the subtraction: `speed *= 2.0`.
* Combined with the speed-up bonus this gives the manual’s ×4 maximum.

### 10.3 Stopper (3)
* `mana -= 70*dt`; floor 1.
* The actual stopping is done by the input function on the **rising edge** and on **held** frames:
  for every other active worm of a different team (`team` = config byte 11, only in team mode
  `DAT_0092cf94==1`), set `other.+0x72 = 1`, `other.+0x71 = self.player`, and play `pause.mp3`
  once per press (`008af568:0x8af999-0x8afac5`, `0x8afdea-0x8afeda`).
* In the update, `+0x72/+0x71` cause `speed = 0`, `left = right = 0` for that frame (§7.0).
  `+0x72` is cleared for all active worms at the start of every input frame (`008af568:0x8af72b`),
  so stopping lasts until the stopper releases the key.

### 10.4 Warper (4)
* `mana -= 50*dt`; floor 1.
* Movement is normal; the warp behaviour is the out-of-bounds handling in §7.3. While
  `fire && mana>1` the worm is immune to the bounds death and wraps at the edges.

### 10.5 Reverser (5)
* `mana -= 10` (flat, no dt); floor 1.
* If `mana >= 1` after the subtraction, swap:
  ```
  swap(+0x18, +0x40)   // tail angle  <-> head angle
  swap(+0x08, +0x20)   // tail x      <-> prev head x
  swap(+0x10, +0x28)   // tail y      <-> prev head y
  PlaySound("reverser.mp3", prev_head.x)   // after the swap = old tail x
  ```
  `+0x30/+0x38` (current head position) is **not** swapped. On the following movement the head
  integrates from the new `prev_head` (= old tail point), so the worm effectively teleports back
  to its spawn anchor and runs in the reversed direction. The old head becomes the new anchor.
* Because the input only sets `+0x59` on the press edge, this happens once per press.

### 10.6 Killer / fireball (6)
* If `+0x90 == 0` (no fireball in flight): `mana -= 20` (flat).
* If `mana < 1`: clamp and abort.
* If `+0x90 != 0`: abort.
* Else launch (`[0x898200-0x89833c]`):
  ```
  a = head_angle
  fireball.angle (+0x88) = a
  fireball.x  (+0x78) = prev_head.x + 7*cos(a*π/180)
  fireball.y  (+0x80) = prev_head.y + 7*sin(a*π/180)
  +0x90 = 1; +0x98 = 0; +0x9c = 0; +0xa0 = 0
  show sprite +0x74 (texture "shot"), vertices at
      (prev_head.x + 16 + 7cos, prev_head.y + 16 + 40 + 7sin)
  PlaySound("fireball.mp3", prev_head.x)
  ```
* Motion/collision of the fireball is in `FUN_008b42cc` (`008b42cc:2553-2814`), which clears `+0x90`
  when it hits/expires.

### 10.7 Laser shooter (7)
* If `+0x1d0 == 0`: `mana -= 20` (flat); clamp/abort as above.
* If not already active: set the four laser sprites at ±9 px around `prev_head`, show them, set
  `+0x1d0=1`, zero `+0x1d8/+0x1dc/+0x1e0`, play `laser.mp3`.
  ```
  sprite +0x17c: (prev.x + 16 + 9, prev.y + 16 + 40)      // east
  sprite +0x180: (prev.x + 16 - 9, prev.y + 16 + 40)      // west
  sprite +0x184: (prev.x + 16,     prev.y + 16 + 40 + 9)  // south
  sprite +0x188: (prev.x + 16,     prev.y + 16 + 40 - 9)  // north
  ```
* The four beams are simulated in `FUN_008b42cc` (`008b42cc:4749-5030`), which clears `+0x1d0`.

### 10.8 Multiplier (8)
* If **no** branch is active (`+0x200..+0x204` all 0): `mana -= 40` (flat); else no cost.
* If `mana < 1`: clamp and abort. If a branch is already active: abort.
* If no branch is active, create the 5 branch agents (`[0x898583-0x898a2b]`):
  ```
  common: R = 5.0, H = head_angle
  b0: pos = head - 5*dir(H),        angle = H
  b1: pos = head - 5*dir(H),        angle = H - 60
  b2: pos = head - 5*dir(H),        angle = H + 60     (first time from tail branch, then overwritten)
  b3: pos = head - 5*dir(H),        angle = H - 60     (…)
  b4: pos = anchor (+0x08/+0x10),   angle = anchor_angle (+0x18)
  ```
  Exact code path: for `+0x2d0 == 0` it first writes b2/b3 5 px behind the anchor with angles
  `anchor_angle ± 60`, sets b4 = anchor, then sets `+0x2d0=1`; the immediately following
  `if (+0x2d0 != 0)` block then overwrites b2/b3 with the head-based ±60/±120 values.
  Net result on the first use:
  ```
  b0: head -5*dir(H),  angle H
  b1: head -5*dir(H),  angle H - 60
  b2: head -5*dir(H),  angle H + 120
  b3: head -5*dir(H),  angle H - 120
  b4: anchor,          angle anchor_angle
  ```
  Subsequent uses only rewrite b2/b3 (angles `H ± 120`) and repeat b0/b1; b4 keeps its angle.
  All five `branch_active` flags are set on the first use, their previous positions = their current
  positions, and `+0x2d0=1`.
* `PlaySound("multiplier.mp3", head.x)`.
* The main worm keeps moving and is now one of six independent trail-drawing heads. Head death
  promotes the first active branch (§8).

### 10.9 Virus infester (9)
* Count free virus slots among the first 65 (`i=0..64`, flags `+0x7e8`).
* If free count > 15: `mana -= 80` (flat); else no cost.
* If `mana < 1`: clamp and abort.
* If free count > 15, spawn exactly 16 viruses (`[0x898e21-0x89931c]`):
  ```
  for k = 0..15:
      j = next free slot from a running index (skips active slots, wraps at 65)
      ang = k * 22.5°
      virus.x[j] = head.x + 24*cos(ang*π/180)
      virus.y[j] = head.y + 24*sin(ang*π/180)
      active[j] = 1
      walk_acc[j] = 0                         // +0x830 f64
      walk_interval[j] = 0.02 + Random(5)/100.0  // +0xa38 f64 (0.02..0.06)
      state[j] = 0                            // +0xc40
      vx[j] = Random(200) + Round(304 - head.x) - 100   // +0xc84 i32
      vy[j] = Random(200) + Round(204 - head.y) - 100   // +0xd88 i32
      dir[j] = 0                              // +0xe8c
      texture "virus1"; sprite vertices (x+16, y+16+40); show
  store player texture base ("a".."l") into +0xed0
  +0xed4 = 0
  PlaySound("viruses.mp3", prev_head.x)
  ```
* Virus motion, collisions and expiry are in `FUN_008b42cc` (`008b42cc:3500-4700`).

### 10.10 Repeller (10)
* `mana -= 20*dt`; floor 1.
* If `mana > 1` after: for every **other** active worm that is **not currently stopped**
  (`other.+0x72 == 0`):
  ```
  d = sqrt((other.prev.x - self.head.x)^2 + (other.prev.y - self.head.y)^2)
  other.prev.x += (other.prev.x - self.head.x) * 1000 * dt / (d*d)
  other.prev.y += (other.prev.y - self.head.y) * 1000 * dt / (d*d)
  ```
  Then the same displacement is applied to each **active branch** of that worm, using the branch’s
  position vs. `self.head`. `self` is not excluded from being pushed by other repellers; the
  per-worm ordering matters. No `d==0` guard (division by zero yields inf/NaN).
* Only moves the other worm’s `prev`/branch positions, not its `head`/current position; the next
  frame’s integration starts from the pushed `prev`, so it effectively shoves them.

### 10.11 Rocket launcher (11)
* If `+0xefc == 0` (no rocket): `mana -= 40` (flat); else no cost.
* If `mana < 1`: clamp and abort. If rocket already active: abort.
* Else (`[0x8996a6-0x899b8a]`):
  ```
  PlaySound("rocket.mp3", prev_head.x)
  +0xefc = 1; +0xefd = 1
  launch pos (+0xee0/+0xee8) = head
  rocket pos (+0xf00/+0xf08) = prev_head + 5*dir(head_angle)
  target     (+0xf10/+0xf18) = prev_head + 300*dir(head_angle)   // default
  nearest = 10000.0
  for each other active worm not anti-rocket (+0x1251==0):
      consider its head (prev pos +0x20/+0x28) and all active branches
      if dist < nearest: nearest = dist; target = that point
  position sprite +0xed8 at head+16/head+16+40, show
  +0xef0 = 0; +0xef4 = 0; +0xef8 = 0
  ```
* Pursuit/explosion and `+0xefc=0` are done in `FUN_008b42cc` (`008b42cc:1414-2530`), which also
  switches the rocket texture between `rocket1/rocket2/rocket3`.

### 10.12 Atomic bomber (12)
* If `+0xf20 == 0`: `mana -= 40` (flat); else no cost.
* If `mana < 1`: clamp and abort. If already active: abort.
* Else (`[0x899b8f-0x899d2b]`):
  ```
  +0xf20 = 1
  launch pos (+0xee0/+0xee8) = head
  position sprite +0xed8 at head+16/head+16+40
  texture "target"; size 48 x 48; rotation 0; show
  +0xef0 = 0; +0xef4 = 0; +0xef8 = 200
  +0xf80 = 1                       // AI alarm for one frame
  PlaySound("atomicalarm.mp3", prev_head.x)
  ```
* Fuse, movement, explosion and clearing are in `FUN_008b42cc` (`008b42cc:873-1260`).

### 10.13 Reproducer (13)
* If **no** branch active: `mana -= 40`; else no cost. Clamp/abort like multiplier.
* If no branch active (`[0x898a30-0x898e1c]`):
  ```
  H = head_angle
  b0: pos = head - 25*dir(H+90),  angle = H
  b1: pos = head - 50*dir(H+90),  angle = H
  b2: pos = head - 25*dir(H-90),  angle = H
  b3: pos = head - 50*dir(H-90),  angle = H
  b4 (first time only, +0x2d0==0): pos = anchor, angle = anchor_angle; +0x2d0=1
  ```
  All four wing branches are behind the head, perpendicular to it (matches the manual’s “four
  wing-worms”). `PlaySound("multiplier.mp3", head.x)`.

### 10.14 Erector (14)
* If `+0x90 == 0`: `mana -= 20` (flat).
* If `mana < 1`: clamp and abort. If `+0x90 != 0`: abort. (For this job `+0x90` is always 0,
  because erector never launches a fireball.)
* Else (`[0x899d30-0x899e51]`):
  1. Scan the entire `0x3c900` map and replace every cell equal to `self.player` with `0xff`
     (erase the worm’s whole trail).
  2. `FUN_00897528(self.player)` draws a line from the **anchor** (`+0x08/+0x10`) to the **head**
     (`+0x30/+0x38`) in the worm’s colour. The line is rasterised on the major axis with a
     **3-cell brush**: `(ix,iy)`, `(ix-1,iy)`, `(ix-1,iy-1)` (`00897528:0x8976f2,0x897731,0x897773`
     and the symmetric branch for steep lines). Each write is bounds-checked, not clamped.
  3. Sound de-bounce via global `DAT_0092d168` / `_DAT_0092d16c`:
     ```
     if DAT_0092d168 == 0:
         if _DAT_0092d16c < now: DAT_0092d168 = 1
     else:
         PlaySound("erekcia.mp3", prev_head.x)
         _DAT_0092d16c = now + 0.3
         DAT_0092d168 = 0
     ```
     (This is a 0.3 s de-bounce around the sound, not part of the geometry.)

### 10.15 Teleporter (15)
* If `+0x90 == 0`: `mana -= 40` (flat). Clamp/abort; if `+0x90 != 0` abort.
* Else (`[0x899e51-0x89a17c]`):
  ```
  x = Random(0x224) + 30          // 30..577
  y = Random(0x15c) + 30          // 30..377
  head = prev_head = (x,y)
  head_angle = Random(0x168)      // 0..359
  clear a disc of radius 40 around (Round(x),Round(y)):
      for ix = Round(x)-40 .. Round(x)+40:
        for iy = Round(y)-40 .. Round(y)+40:
          if (ix,iy) in bounds and hypot(ix-x, iy-y) < 40: map[iy*608+ix] = 0xff
  position sprite +0x11f0 at (x+16, y+16+40), texture "tele00", size 24x48, show
  +0x11f4 = 1
  +0x11f8 = now
  +0x1200 = now + 50.0/base_speed
  PlaySound("teleport.mp3", prev_head.x)
  ```
* The “teleporter effect” end time is read by `FUN_008b42cc` to hide the sprite.

### 10.16 Shooter (16)
* If `+0x179 == 0` (no burst running) and `FUN_00897ba0(player) == 0` (no bullets alive):
  `mana -= 40` (flat). Else no cost.
* Clamp/abort; if a burst is running or any bullet is alive: abort.
* Else start the burst (`[0x89a181-0x89a35b]`):
  ```
  shot 0: angle = head_angle
          x = prev_head.x + 7*cos(a), y = prev_head.y + 7*sin(a)
          active[0]=1; show sprite +0xa4
  +0x17a = 0
  +0x179 = 1
  +0x170 = now + 11.5/base_speed
  PlaySound("gulomet.mp3", prev_head.x)
  ```
* Post-switch burst (`[0x89a96c-0x89ab97]`): if `job==16 && +0x179 && +0x170 < now`:
  ```
  +0x17a += 1
  k = +0x17a (1..6)
  angle[k] = head_angle
  x[k] = prev_head.x + 7cos, y[k] = prev_head.y + 7sin
  active[k] = 1; show sprite +0xa4+k*4
  +0x170 = now + 11.5/base_speed
  if k == 6: +0x179 = 0
  ```
  So 7 shots total, 11.5/speed seconds apart, each launched from the worm’s then-current
  `prev_head`.
* Bullet movement/collision/expiry in `FUN_008b42cc` (clears `+0x168+k`).

### 10.17 Infernal (17)
* `mana -= 40*dt`; floor 1.
* The angle update and the damaging flames are in the post-switch block
  (`[0x89ab97-0x89b2f7]`, decomp:1951-2229) while the worm’s glow sprites are “visible”
  (`[+0x120c].+0x78 == 0`):
  ```
  A (+0x1230) = wrap(A + 300*global_dt)
  B (+0x1238) = wrap(B - 300*global_dt)
  flameA pos = (head.x + 10*cos(A), head.y + 10*sin(A))
  flameB pos = (head.x + 10*cos(B), head.y + 10*sin(B))
  for each flame pos p:
      clear map square: ix = Round(p.x)-4 .. Round(p.x)+4
                        iy = Round(p.y)-4 .. Round(p.y)+4   (clamped to 0..607/0..407) -> 0xff
      for each other active worm:
          if hypot(other.prev - p) < 6.0: FUN_0089e114(other)
          for each active branch of other:
              if hypot(branch - p) < 6.0: FUN_0089e340(other, branch)
  ```
  Sprite positions are the same, with the render-only offsets `-320` and `-240` plus the usual
  `+16/+40`:
  ```
  vertex0 = (head.x + 10cos - 320 + 16)
  vertex1 = (head.y + 10sin - 240 + 16 + 40)
  ```
* `+0x1230/+0x1238` are reset to the head angle on each fire press
  (`008af568:0x8afb8e-0x8afbd4`).

### 10.18 Thicker (18)
* `mana -= 10*dt`; floor 1.
* If `mana <= 1.0`: set `+0x1240 = 0` (shrink).
* Post-switch (`[0x89b2f7-0x89b575]`), using **global** dt for the radius:
  ```
  if +0x1240 == 0:
      +0x1248 -= 10*global_dt; if +0x1248 < 1.0: +0x1248 = 1.0
  else if +0x1240 == 1:
      +0x1248 += 10*global_dt; if +0x1248 > 16.0: +0x1248 = 16.0
  if Round(+0x1248) > 1:
      R = +0x1248
      cx = head.x + R*cos((head_angle+180)*π/180)
      cy = head.y + R*sin((head_angle+180)*π/180)
      for ix = Round(cx - R + 1) .. Round(cx + R - 1):
        for iy = Round(cy - R + 1) .. Round(cy + R - 1):
          if in bounds and hypot(ix-cx, iy-cy) < R:
              map[iy*608+ix] = player
  ```
  So the body is a filled disc centred **R pixels behind the head**, growing at 10 px/s while fire
  is held and shrinking at 10 px/s after release/mana end. `+0x1240=1` is set by the input function
  on press while mana > 1 (`008af568:0x8afd51`); release sets it to 0.

### 10.19 Pauser (19)
* `mana -= 5*dt`; floor 1.
* After the switch (`[0x89b5a5-0x89b5e0]`): if `job==19 && fire && mana>1`:
  `speed = 0; left = right = 0`. The worm still “moves” with zero displacement (no trail), and
  can still be hit/repelled.

### 10.20 Virus controller (20)
* Count free slots among the **first 24** viruses (`i=0..23`).
* If `free == 24`: `mana -= 80` (flat, new batch). Else if `free < 24`: `mana -= 40` (flat, toggle).
* If `mana < 1`: clamp and abort.
* If `free == 24` (`[0x89a4f3-0x89a91b]`):
  ```
  for k = 0..23:
      ang = k * 15°
      virus.x[k] = head.x + 32*cos(ang*π/180)
      virus.y[k] = head.y + 32*sin(ang*π/180)
      active[k] = 1
      walk_acc = 0                          // +0x830 f64
      walk_interval = 0.02 + Random(5)/100  // +0xa38 f64
      state = 0                             // +0xc40
      vx = Random(200) + Round(304-head.x) - 100
      vy = Random(200) + Round(204-head.y) - 100
      dir = 0                               // +0xe8c
      texture "virus1"; position (x+16,y+16+40); show
  store player texture base into +0xed0
  +0xed4 = 1
  +0xed5 = 1
  PlaySound("viruses.mp3", prev_head.x)
  ```
* Else (`free < 24`): toggle `+0xed5` (`0↔1`). The meaning is “viruses follow the controller”
  vs “move randomly”; it is consumed by the virus AI in `FUN_008b42cc`
  (`008b42cc:3583-3588`).
* The 24 viruses themselves are simulated in `FUN_008b42cc`.

---

## 11. Interactions with other systems (not in this function)

These are important for a complete port but are **outside** `FUN_00897ea8`:

| System | Where | Notes |
|---|---|---|
| Fireball, laser beams, rocket, atomic bomb, 7 shooter bullets, 65 viruses, death animation | `FUN_008b42cc` | Called once per frame after all worms. It moves projectiles, clears the “active” flags listed above, kills worms, clears map cells, updates rocket textures (`rocket1/2/3`), animates the `rip` sprite. |
| Bonus spawning | `FUN_008a1894` per player | State machine that chooses a bonus type and places it. |
| Bonus pickup | `FUN_008a1894:330-480` | Distance box: head or any active branch must satisfy `bonus.x-9 < part.x < bonus.x+7` and `bonus.y-7 < part.y < bonus.y+9`. On pickup it hides the bonus sprites, resets the state and calls `FUN_0089f610(player, type)`. |
| Bonus effects | `FUN_0089f610` | Types: 0 cherry (+40 mana), 1 fireball-at-every-enemy, 2 bomb attack, 3 heart (+80), 4 poison (−80), 5 speed ×2, 6 speed ×0.5, 7 digger, 8 xonix, 9 anti-rocket (`+0x1251=1`), 10 anti-virus (`+0x1250=1`). |
| Respawn/round reset | `FUN_0089e368` | Clears all projectiles, branch flags, virus flags, `+0x2d0`, `+0x1240`, `+0x1248`, hides all sprites. |
| Input | `FUN_008af568` | Produces `+0x54/+0x55/+0x59`, stopper flags, and the one-shot activation sounds. |
| AI | `FUN_008acf24`, `FUN_008af568` (type > 2) | Drives `+0xf40..+0xf45` instead of keyboard, and `FUN_00897c84` assists inside the update. |
| Round scoring | `FUN_008a60e0` state 6 | Wins counted in `0x92cf64[player]` / `0x92cf98[team]`; no per-kill score. |

---

## 12. Audio calls made **inside** `FUN_00897ea8`

All are `FUN_008c0674(name, x)` → stereo pan from `x` (see §4.3).

| Trigger | Sound | Pan x |
|---|---|---|
| job 5 reverser swap | `reverser.mp3` | new `prev_head.x` (old anchor x) |
| job 6 fireball | `fireball.mp3` | `prev_head.x` |
| job 7 laser | `laser.mp3` | `prev_head.x` |
| job 8 multiplier | `multiplier.mp3` | `head.x` |
| job 9 infester | `viruses.mp3` | `prev_head.x` |
| job 11 rocket | `rocket.mp3` | `prev_head.x` |
| job 12 atomic | `atomicalarm.mp3` | `prev_head.x` |
| job 13 reproducer | `multiplier.mp3` | `head.x` |
| job 14 erector | `erekcia.mp3` (0.3 s debounce) | `prev_head.x` |
| job 15 teleporter | `teleport.mp3` | `prev_head.x` |
| job 16 shooter | `gulomet.mp3` | `prev_head.x` |
| job 20 virus controller | `viruses.mp3` | `prev_head.x` |
| warper edge wrap | `teleport.mp3` | warped x (2 or 612, etc.) |
| death | `death.mp3` | `prev_head.x` |

Remember: the job sounds also require the `fire` flag (`+0x59`) that frame. Continuous jobs
(traveller/speeder/stopper/warper/repeller/infernal/thicker/pauser) play their **input-stage**
sounds (`traveller.mp3`, `speeder.mp3`, `pause.mp3`, `repeller.mp3`, `infernal.mp3`, `thick.mp3`)
only on press/hold with mana > 1 (`FUN_008af568`).

---

## 13. Clean pseudocode

```rust
const MAP_W: i32 = 608;
const MAP_H: i32 = 408;
const PI: f64 = std::f64::consts::PI;
const TURN_RATE: f64 = 400.0;
const DT_MAX: f64 = 0.1;
const PROBE_R: f64 = 3.0;

fn deg_rad(a: f64) -> f64 { a * PI / 180.0 }

fn wrap360(mut a: f64) -> f64 {
    if a < 0.0 { a += 360.0; }
    if a > 360.0 { a -= 360.0; }
    a
}

fn paint_2x2(map: &mut [u8; 0x3c900], px: f64, py: f64, owner: u8) {
    // every coordinate is rounded/clamped independently, exactly like the EXE
    let ix0 = round(px).clamp(0.0, 607.0) as usize;
    let iy0 = round(py).clamp(0.0, 407.0) as usize;
    let ix1 = round(px - 1.0).clamp(0.0, 607.0) as usize;
    let iy1 = round(py - 1.0).clamp(0.0, 407.0) as usize;
    map[iy0 * 608 + ix0] = owner;
    map[iy1 * 608 + ix0] = owner;
    map[iy0 * 608 + ix1] = owner;
    map[iy1 * 608 + ix1] = owner;
}

fn update(w: &mut Worm, map: &mut [u8; 0x3c900], dt_raw: f64, now: f64, base_speed: f64) {
    let dt = dt_raw.min(DT_MAX);

    // --- 1. speed, speed bonus, alarm -------------------------------------
    w.speed = base_speed;
    if w.speed_bonus_active {
        w.speed *= w.speed_bonus_factor;
        if now - w.speed_bonus_start > 5.0 { w.speed_bonus_active = false; }
    }
    w.atomic_alarm = false;

    // --- 2. job activation (only on +0x59 frames) -------------------------
    if w.fire {
        match w.job {
            1 => { w.mana = (w.mana - 50.0*dt).max(1.0); }
            2 => {
                w.mana = (w.mana - 35.0*dt).max(1.0);
                if w.mana > 1.0 { w.speed *= 2.0; }
            }
            3 => { w.mana = (w.mana - 70.0*dt).max(1.0); }
            4 => { w.mana = (w.mana - 50.0*dt).max(1.0); }
            5 => { // reverser
                w.mana -= 10.0;
                if w.mana < 1.0 { w.mana = 1.0; }
                else {
                    std::mem::swap(&mut w.anchor_angle, &mut w.head_angle);
                    std::mem::swap(&mut w.anchor_x, &mut w.prev_x);
                    std::mem::swap(&mut w.anchor_y, &mut w.prev_y);
                    play("reverser.mp3", w.prev_x);
                }
            }
            6  => try_fireball(w, dt, map),
            7  => try_laser(w, dt, map),
            8  => try_multiplier(w, dt),
            9  => try_infester(w, dt),
            10 => repeller(w, dt, now),
            11 => try_rocket(w, dt),
            12 => try_atomic(w, dt),
            13 => try_reproducer(w, dt),
            14 => try_erector(w, dt, map),
            15 => try_teleporter(w, dt, map, now),
            16 => try_shooter(w, dt, now),
            17 => { w.mana = (w.mana - 40.0*dt).max(1.0); }
            18 => {
                w.mana = (w.mana - 10.0*dt).max(1.0);
                if w.mana <= 1.0 { w.thicker_state = 0; }
            }
            19 => { w.mana = (w.mana - 5.0*dt).max(1.0); }
            20 => try_virus_controller(w, dt),
            _  => {}
        }
    }

    // --- 3. post-switch: shooter burst / infernal / thicker ---------------
    shooter_burst_update(w, now);
    infernal_update(w, map, dt_raw);
    thicker_update(w, map, dt_raw);

    // --- 4. stop / pause ---------------------------------------------------
    if w.stopped && w.stopper_player != w.player { w.speed = 0.0; w.left = false; w.right = false; }
    if w.job == 19 && w.fire && w.mana > 1.0   { w.speed = 0.0; w.left = false; w.right = false; }

    // --- 5. head kinematics ------------------------------------------------
    if w.left  { w.head_angle -= TURN_RATE*dt; }
    if w.right { w.head_angle += TURN_RATE*dt; }
    w.head_angle = wrap360(w.head_angle);
    w.head_x = w.prev_x + dt*w.speed*deg_rad(w.head_angle).cos();
    w.head_y = w.prev_y + dt*w.speed*deg_rad(w.head_angle).sin();

    for i in 0..5 {
        if !w.branch_active[i] { continue; }
        if w.left  { w.branch_angle[i] -= TURN_RATE*dt; }
        if w.right { w.branch_angle[i] += TURN_RATE*dt; }
        w.branch_angle[i] = wrap360(w.branch_angle[i]);
        w.branch_x[i] = w.branch_prev_x[i] + dt*w.speed*deg_rad(w.branch_angle[i]).cos();
        w.branch_y[i] = w.branch_prev_y[i] + dt*w.speed*deg_rad(w.branch_angle[i]).sin();
    }

    // --- 6. head bounds (with AI warper assist) ---------------------------
    if out_of_bounds(w.head_x, w.head_y) {
        if player_type(w.player) == 4 && w.job == 4 && !w.fire {
            ai_auto_fire(w, 4);                 // sets fire, mana -= 50*dt
        }
    }
    if out_of_bounds(w.head_x, w.head_y) {
        if w.job == 4 && w.fire && w.mana > 1.0 {
            warp_edges(w, map);
        } else {
            kill_worm(w);                       // 0089e114
            goto branches;                      // skip head probes+trail
        }
    }

    // --- 7. head collision probes -----------------------------------------
    let a = deg_rad(w.head_angle);
    let probes = [
        (w.head_x - 1.0 + PROBE_R*a.cos(), w.head_y - 1.0 + PROBE_R*a.sin()),
        (w.head_x,               w.head_y),
        (w.head_x - 1.0,         w.head_y),
        (w.head_x,               w.head_y - 1.0),
        (w.head_x - 1.0,         w.head_y - 1.0),
    ];
    for (px, py) in probes {
        let idx = cell_index(px, py);           // rounded, clamped 0..607/0..407
        let cell = map[idx];
        if cell == w.player {
            if player_type(w.player) == 4 && w.job == 1 && !w.fire { ai_auto_fire(w, 1); }
            if !(w.job == 1 && w.fire && w.mana > 1.0) { kill_worm(w); }
        } else if cell != 0xff {
            if player_type(w.player) == 4 && w.job == 1 && !w.fire { ai_auto_fire(w, 1); }
            if !(w.job == 1 && w.fire && w.mana > 1.0) { kill_worm(w); }
        }
    }

    // --- 8. head trail -----------------------------------------------------
    if w.active {
        let dx = w.head_x - w.prev_x;
        let dy = w.head_y - w.prev_y;
        let dist = (dx*dx + dy*dy).sqrt();
        if dist <= 1.0 {
            paint_2x2(map, w.head_x, w.head_y, w.player);
        } else {
            let n = round(dist*2.0) as i64 + 1;
            for k in 0..n {
                let px = w.prev_x + dx * (k as f64) / (2.0*dist);
                let py = w.prev_y + dy * (k as f64) / (2.0*dist);
                paint_2x2(map, px, py, w.player);
            }
        }
        w.prev_x = w.head_x;
        w.prev_y = w.head_y;
    }

branches:
    // --- 9. branches -------------------------------------------------------
    for i in 0..5 {
        if !w.branch_active[i] { continue; }
        if out_of_bounds(w.branch_x[i], w.branch_y[i]) {
            if !(w.job == 4 && w.fire && w.mana > 1.0) {
                w.branch_active[i] = false;
                continue;
            }
        }
        let b = deg_rad(w.branch_angle[i]);
        let bprobes = [
            (w.branch_x[i] - 1.0 + PROBE_R*b.cos(), w.branch_y[i] - 1.0 + PROBE_R*b.sin()),
            (w.branch_x[i],               w.branch_y[i]),
            (w.branch_x[i] - 1.0,         w.branch_y[i]),
            (w.branch_x[i],               w.branch_y[i] - 1.0),
            (w.branch_x[i] - 1.0,         w.branch_y[i] - 1.0),
        ];
        for (px, py) in bprobes {
            let cell = map[cell_index(px, py)];
            // EXE: if cell == own  -> remove branch unless traveller-ghost
            //      else if cell != 0xff -> remove branch unless traveller-ghost
            // i.e. any occupied cell (own = self-hit, other = enemy/xonix) kills the branch.
            if cell != 0xff {
                if !(w.job == 1 && w.fire && w.mana > 1.0) {
                    w.branch_active[i] = false;      // 0089e340; note: paint below still runs
                }
            }
        }
        // trail
        let dx = w.branch_x[i] - w.branch_prev_x[i];
        let dy = w.branch_y[i] - w.branch_prev_y[i];
        let dist = (dx*dx + dy*dy).sqrt();
        if dist <= 1.0 {
            paint_2x2(map, w.branch_x[i], w.branch_y[i], w.player);
        } else {
            let n = round(dist*2.0) as i64 + 1;
            for k in 0..n {
                let px = w.branch_prev_x[i] + dx*(k as f64)/(2.0*dist);
                let py = w.branch_prev_y[i] + dy*(k as f64)/(2.0*dist);
                paint_2x2(map, px, py, w.player);
            }
        }
        w.branch_prev_x[i] = w.branch_x[i];
        w.branch_prev_y[i] = w.branch_y[i];
    }
}
```

Notes on the pseudocode:
* The branch collision condition above is deliberately simplified; the exact code is
  `if cell == own || cell != 0xff` (with `cell != own` in the second arm). Since `cell == own`
  satisfies `cell != 0xff`, the union is “cell is occupied by me or by anything else”, i.e.
  `cell != 0xff`. The code in the EXE really does spell out both cases; functionally:
  `if cell != 0xff && !ghost { remove branch }`.
* `out_of_bounds` is `Round(x) < 1 || Round(x) >= 607 || Round(y) < 1 || Round(y) >= 407`.
* `cell_index` rounds and **clamps** to `0..607/0..407` (unlike the alive test, which uses strict
  range checks).
* `kill_worm` = `0089e114` (may promote a branch instead of dying for jobs 8/13).
* `play(name, x)` is the pan-sound helper `0x8c0674`.
* For the Rust port, keep a per-worm `is_ai` flag from the player config; the AI assists inside the
  update are only for `type == 4`.

---

## 14. Quirks, ambiguities and fidelity warnings

1. **`Round` uses ties-to-even.** Use `round_ties_even` (or x87-compatible rounding) for map
   painting/probes if you want pixel-exact replay.
2. **All five head probes are evaluated even after death.** For jobs 8/13 this can consume several
   branches in one frame; for other jobs the death sound/sprite may be re-triggered. Do not add an
   early `return` if you want exact behaviour.
3. **The head probe set and the trail brush agree on the 2×2 cells** `(x,y),(x-1,y),(x,y-1),
   (x-1,y-1)`; the branch probes are the same five points. There is no separate “head vs head”
   check — head collisions are only detected via already-painted map cells.
4. **The front probe is point-sampled** at only 3 px ahead. With `dt` up to 0.1 and speed >40 px/s
   a worm can skip over a 1-px wall. The trail is swept, collisions are not.
5. **The trail brush writes overwrite anything**, including enemy trail cells, after the probes
   have run. Because the probes are not swept, the 2×2 brush can erase cells that were not probed
   (e.g. the far corner on fast movement).
6. **Mana starts at 81.0, not 80.0.** The two stores are `[+0x68]=0`, `[+0x6c]=0x40544000`,
   which is the double `0x4054400000000000` = **81.0** (`0089d998:25-26`, `008a60e0:1462`).
   The floor is 1.0, so “full” yields exactly the manual’s use counts (4×20, 2×40, 1×80, 8×10,
   16 s of pauser). A port that starts at 80.0 will be off by one use on every ability.
7. **Flat costs ignore `dt`** (reverser, killer, laser, multiplier, infester, rocket, atomic,
   reproducer, erector, teleporter, shooter, virus controller). Per-second costs apply the
   **clamped** dt.
8. **Two radius/rotation updates use the unclamped global dt** (infernal `300*_DAT_008c8a44`,
   thicker `10*_DAT_008c8a44`), while movement uses the clamped local dt. This only matters when a
   frame exceeds 0.1 s.
9. **`+0x59` is a one-frame job-active flag.** One-shot jobs run once per key press; continuous
   jobs run every held frame. The input function (not the worm update) decides this. A port that
   simply uses “key is down” would make the reverser flip every frame and drain 10 per frame.
10. **Stopper uses a per-frame global flag** `+0x72/+0x71` written by the input function; the update
    only consumes it. In team mode it skips teammates (config byte 11).
11. **Warper warp positions are outside the legal area** (612/2, 405/2). The worm must keep fire
    held and move back in; releasing fire while outside causes death.
12. **`+0x1250/+0x1251`** (anti-virus / anti-rocket) are never read by the worm update; they are
    read by the virus/rocket subsystems.
13. **The multiplier/reproducer “first use” tail-arm geometry is dead code** because the second
    `if (+0x2d0 != 0)` block immediately overwrites b2/b3 with head-relative values. A port can
    implement the “net” result in §10.8/§10.13.
14. **Uncertain:** the exact visual meaning of `+0x120c/+0x1210` (they are GLScene particle-emitter
    objects created in `FUN_00895d90`; their `+0x78` byte is used as a visibility/lock flag but the
    field’s exact GLScene semantics were not traced). Their visibility is the gate for the infernal
    effect; for the simulation, treat “infernal active” as `[+0x120c].+0x78 == 0`.
15. **Uncertain:** the player record byte 0 semantics are inferred from three observations
    (`1`=not playing, `>2`=AI, `==4`=AI-with-assists). It may encode difficulty levels.
16. **`0x8b0040` is not a constant** (it is inside a sound-name string). The real constants are in
    §4.1.

---

## 15. Address → topic index

| VA | Topic |
|---|---|
| `0x897ea8` | function entry, dt clamp, speed reset |
| `0x897f41` | job switch dispatch (table at `0x897f58`) |
| `0x897fac` | job 1 traveller |
| `0x897feb` | job 2 speeder |
| `0x89804e` | job 3 stopper |
| `0x89808d` | job 4 warper |
| `0x8980cc` | job 5 reverser |
| `0x8981ac` | job 6 fireball |
| `0x898346` | job 7 laser |
| `0x898583` | job 8 multiplier |
| `0x898a30` | job 13 reproducer |
| `0x898e21` | job 9 infester |
| `0x899321` | job 10 repeller |
| `0x8996a6` | job 11 rocket |
| `0x899b8f` | job 12 atomic |
| `0x899d30` | job 14 erector |
| `0x899e51` | job 15 teleporter |
| `0x89a181` | job 16 shooter |
| `0x89a360` | job 17 infernal |
| `0x89a3ca` | job 18 thicker |
| `0x89a425` | job 19 pauser |
| `0x89a464` | job 20 virus controller |
| `0x89a96c` | shooter burst update (post-switch) |
| `0x89ab97` | infernal rotation, flame placement, clear/kill |
| `0x89b2f7` | thicker radius + disc stamp |
| `0x89b575` | movement section starts |
| `0x89b8e9` | head bounds / AI warper / warp |
| `0x89bb9a` | head collision probes (5) |
| `0x89c232` | head trail paint |
| `0x89c8e5` | branch loop |
| `0x89d567` | `ret 0x8` (function end) |
| `0x89d998` | spawn (`TCerv.Init`) |
| `0x89e114` | death / branch promotion |
| `0x89e340` | deactivate branch |
| `0x89e368` | round reset |
| `0x8af568` | input → `+0x54/+0x55/+0x59`, stopper |
| `0x897c84` | AI auto-fire assists |
| `0x8b42cc` | projectiles/viruses/effects update |
| `0x89f610` | bonus effects (mana, speed, etc.) |
| `0x8a1894` | bonus spawn/pickup |
| `0x8a60e0` | main state machine; calls the worm update |
