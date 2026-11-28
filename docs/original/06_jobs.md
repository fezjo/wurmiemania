# Jobs (abilities) — original WurmieMania v1.6

Source: `analysis/decomp/decomp2/00897ea8_FUN_00897ea8.c` (the per-worm update,
11 431 bytes), `008af568_FUN_008af568.c` (fire-key input / job activation),
`00895d90_FUN_00895d90.c` (creation of the infernal fire objects),
`008a2b20_FUN_008a2b20.c` (job names), `008b42cc_FUN_008b42cc.c` (later
projectile/atomic processing), and constants read with
`analysis/tools/pe.py`.

Scope note: `FUN_00897ea8` also contains the shared head/branch movement,
collision and trail code. That part is documented in `05_playfield_and_worms.md`;
this file documents the job switch, every job case, and the job-specific
post-switch blocks (shooter burst, infernal, thicker). Where a job's projectile
continues to live after launch, the launch state is documented here and the
projectile simulation is referenced to `07_weapons_and_effects.md`.

## Overview

Every active worm runs `FUN_00897ea8` once per frame. The first part of the
function clamps `dt`, resets speed, handles the speed bonus, clears the
one-frame atomic alarm, and then dispatches on the worm's job **only if the
one-frame `fire` flag `+0x59` is set**:

```c
// 00897ea8_FUN_00897ea8.c:325-340
if (_DAT_0089d56c < (float10)(double)CONCAT44(param_5,param_4)) {
  param_4 = 0x47ae147b;
  param_5 = 0x3f847ae1;
}
/* speed reset / speed bonus / atomic alarm, lines 329-337 */
if (*(char *)(param_1 + 0x59) != '\0') {
  switch(*(undefined1 *)(param_1 + 0x70)) {
```

`_DAT_0089d56c` is the x87 extended constant **0.1**
(`python3 analysis/tools/pe.py ext80 0x89d56c`). The active-worm gate is in the
caller, not here:

```c
// 008a60e0_FUN_008a60e0.c:899-905
iVar8 = (&DAT_00905370)[uVar5];
if (*(char *)(iVar8 + 4) != '\0') {
  /* argument setup omitted */
  iVar8 = FUN_00897ea8((&DAT_00905370)[uVar5],uVar3,iVar6,uVar15,uVar16);
}
```

So the effective dispatch gate is:

```
if (worm.active (+0x04))          // checked by the caller
  if (worm.fire (+0x59))          // set by FUN_008af568 for this frame
    switch (worm.job (+0x70))     // 1..20; 0 / >20 -> 0x89a96c
```

`+0x59` is produced outside the update by `FUN_008af568`; it is not the raw
keyboard state. `FUN_008af568` sets it on the **rising edge** of the fire key
for every job, and again on **every held frame** only for the continuous jobs
1, 2, 3, 4, 10, 17, 18, 19:

```c
// 008af568_FUN_008af568.c:460-472
switch(*(undefined1 *)((&DAT_00905370)[uVar4] + 0x70)) {
case 1:
case 2:
case 4:
case 10:
case 0x11:
case 0x12:
case 0x13:
  /* no per-job action in the held block */
  *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
  break;
```

The one-shot jobs 5, 6, 7, 8, 9, 11, 12, 13, 14, 15, 16 and 20 only get
`+0x59` on the press edge (`008af568_FUN_008af568.c:324-342`). Job 3 has its
own held-frame block (`008af568_FUN_008af568.c:474-535`). This is why the
reverser flips once per press, while the pauser can hold the worm still.

## Data layout (job-relevant fields)

| Offset | Type | Meaning | Evidence |
|---|---|---|---|
| `+0x04` | u8 | worm active/alive | `00897ea8:2941` uses it for trail; caller gates on it (`008a60e0:899-905`) |
| `+0x08`, `+0x10` | f64 | anchor/tail x, y (used by erector, b4, reverser) | `00897528` reads them; `00897ea8:384-403` swaps them |
| `+0x18` | f64 | anchor/tail angle (degrees) | reverser `00897ea8:384-403`; erector `00897528` |
| `+0x20`, `+0x28` | f64 | previous head x, y | fireball/laser/rocket/shooter spawn, repeller target |
| `+0x30`, `+0x38` | f64 | current head x, y | all job spawns |
| `+0x40` | f64 | head angle (degrees) | all aimed jobs |
| `+0x48` | u8 | player index 0..11 | self/other tests, virus colour |
| `+0x54`, `+0x55` | u8 | left/right held flags | zeroed by stopper/pauser |
| `+0x59` | u8 | fire/job-active for this frame | dispatch `00897ea8:339`; input `008af568` |
| `+0x60` | f64 | speed (base, possibly bonus/job-modified) | `00897ea8:329-330`, `350-360` |
| `+0x68` | f64 | mana | initial 81.0, floor 1.0 |
| `+0x70` | u8 | job id 1..20 | dispatch `00897ea8:340` |
| `+0x90` | u8 | fireball-active flag, reused as erector/teleporter gate | `00897ea8:412`, `1401`, `1452` |
| `+0x200..+0x204` | u8[5] | branch active flags | `00897ea8:498`, `508`, `1284`, `1294` |
| `+0x208 + 8*i` | f64 | branch x | `00897ea8:511-516` |
| `+0x230 + 8*i` | f64 | branch y | `00897ea8:515-516` |
| `+0x258 + 8*i` | f64 | branch angle | `00897ea8:517`, `527` |
| `+0x280 + 8*i` | f64 | branch previous x | `00897ea8:605-608` |
| `+0x2a8 + 8*i` | f64 | branch previous y | `00897ea8:618-621` |
| `+0x2d0` | u8 | "b4 has been created once" flag | `00897ea8:528`, `566` |
| `+0x11f0` | ptr | teleporter reticle sprite | `00897ea8:1556`, `008a2734:81` |
| `+0x11f4` | u8 | reticle active | `00897ea8:1566`, `008a2734:41` |
| `+0x11f8` | f64 | reticle start time | `00897ea8:1567-1568` |
| `+0x1200` | f64 | reticle end time | `00897ea8:1569-1571` |
| `+0x120c`, `+0x1210` | ptr | two fire-effect managers (`TGLFireFXManager`) | created `00895d90:195-208` |
| `+0x1214`, `+0x1218` | ptr | two flame sprite objects | attached `00895d90:319-336` |
| `+0x1224`, `+0x1228` | ptr | helper objects attached to the managers | `00895d90:227-268` |
| `+0x1230`, `+0x1238` | f64 | flame A/B angles (degrees) | reset `008af568:377-391`; updated `00897ea8:1953-1962` |
| `+0x1240` | i32 | thicker state: 0 shrink, 1 grow | input `008af568:450/561`; update `00897ea8:2231-2246` |
| `+0x1248` | f64 | thicker radius | `00897ea8:2232-2246` |
| `+0x1251` | u8 | anti-rocket flag (rocket skips this worm) | `00897ea8:1082` |
| `+0xed0` | 12-byte string | virus texture base (`"a"`..`"l"`) | `00897ea8:812-846`, `1827-1861` |
| `+0xed4` | u8 | virus-controller mode flag | `00897ea8:847` (infester=0), `1862` (controller=1) |
| `+0xed5` | u8 | controller follow/random toggle | `00897ea8:1867-1872` |
| `+0xed8` | ptr | rocket/atomic sprite | `00897ea8:1227`, `1253` |
| `+0xee0`, `+0xee8` | f64 | rocket/atomic launch position | `00897ea8:1046-1049`, `1249-1252` |
| `+0xef0`, `+0xef4` | f64 | rocket/atomic timers | `00897ea8:1232-1234`, `1264-1266` |
| `+0xef8` | i32 | atomic frame/countdown index (starts 200) | `00897ea8:1266`; `008b42cc:894-1207` |
| `+0xefc` | u8 | rocket active | `00897ea8:1038` |
| `+0xefd` | u8 | rocket launch sub-state (set to 1) | `00897ea8:1045`; `008b42cc:1421` |
| `+0xf00`, `+0xf08` | f64 | rocket current position | `00897ea8:1052-1057` |
| `+0xf10`, `+0xf18` | f64 | rocket target | `00897ea8:1060-1065` |
| `+0xf20` | u8 | atomic active | `00897ea8:1243` |
| `+0xf80` | u8 | one-frame atomic alarm | cleared `00897ea8:337`, set `1267` |
| `+0x168 + k` | u8[7] | shooter bullet active | `00897ea8:1608`, `1937` |
| `+0x170` | f64 | next shooter shot time | `00897ea8:1612-1614`, `1944-1946` |
| `+0x179` | u8 | shooter burst running | `00897ea8:1581`, `1611` |
| `+0x17a` | u8 | shooter shot index 0..6 | `00897ea8:1610`, `1885`, `1911` |
| `+0x1d0` | u8 | laser active | `00897ea8:451`, `474` |
| `+0x7e8 + i` | u8[65] | virus active | `00897ea8:640`, `694` |
| `+0x3d8 + 8*i` | f64 | virus x | `00897ea8:680` |
| `+0x5e0 + 8*i` | f64 | virus y | `00897ea8:689` |
| `+0x830 + 8*i` | f64 | virus walk accumulator | `00897ea8:699-700` |
| `+0xa38 + 8*i` | f64 | virus walk interval | `00897ea8:707` |
| `+0xc40 + i` | u8 | virus state | `00897ea8:712` |
| `+0xc84 + 4*i` | i32 | virus initial/random x velocity | `00897ea8:737` |
| `+0xd88 + 4*i` | i32 | virus initial/random y velocity | `00897ea8:762` |
| `+0xe8c + i` | u8 | virus direction state | `00897ea8:767` |

## Job id → name / material

The setup code maps ids 1..20 to these exact strings; the same strings are the
material/asset names in `assets/original/items/`:

```c
// 008a2b20_FUN_008a2b20.c:457, 481, 505, 529, 553
pcVar11 = "traveller";
pcVar11 = "speeder";
pcVar11 = "stopper";
pcVar11 = "warper";
pcVar11 = "reverser";
```

| Id | Code name | Asset (`assets/original/items/`) | Evidence |
|---:|---|---|---|
| 0 | (none) | — | switch index 0 → `0x89a96c` (no job code); no case 0 in `008a2b20` |
| 1 | traveller | `traveller_sa.bmp` | `008a2b20:457` |
| 2 | speeder | `speeder_sa.bmp` | `008a2b20:481` |
| 3 | stopper | `stopper_sa.bmp` | `008a2b20:505` |
| 4 | warper | `warper_sa.bmp` | `008a2b20:529` |
| 5 | reverser | `reverser_sa.bmp` | `008a2b20:553` |
| 6 | killer | `killer_sa.bmp` | `008a2b20:577` |
| 7 | laser_shooter | `laser_shooter_sa.bmp` | `008a2b20:601` |
| 8 | multiplier | `multiplier_sa.bmp` | `008a2b20:625` |
| 9 | virus_infester | `virus_infester_sa.bmp` | `008a2b20:649` |
| 10 | repeller | `repeller_sa.bmp` | `008a2b20:673` |
| 11 | rocket_launcher | `rocket_launcher_sa.bmp` | `008a2b20:431` |
| 12 | atomic_bomber | `atomic_bomber_sa.bmp` | `008a2b20:726` |
| 13 | reproducer | `reproducer_sa.bmp` | `008a2b20:750` |
| 14 | erector | `erector_sa.bmp` | `008a2b20:774` |
| 15 | teleporter | `teleporter_sa.bmp` | `008a2b20:798` |
| 16 | shooter | `shooter_sa.bmp` | `008a2b20:822` |
| 17 | w_infernal | `w_infernal_sa.bmp` | `008a2b20:700` |
| 18 | w_thicker | `w_thicker_sa.bmp` | `008a2b20:848` |
| 19 | pauser | `pauser_sa.bmp` | `008a2b20:872` |
| 20 | virus_controller | `virus_controller_sa.bmp` | `008a2b20:896` |
| 0xff | w_random | `w_random_sa.bmp` | `008a2b20:920` |

The same order also appears as consecutive strings in `analysis/strings.txt`
lines 6582–6601 (`traveller` … `virus_controller`) and 6636–6655. Job id
`0xff` in the player config means "random"; the round start resolves it to
1..20. Job `0` is not a selectable ability and has no name string; it falls to
the same address as the end of the switch.

### Dispatch table

`jmp DWORD PTR [eax*4+0x897f58]` after `cmp eax,0x14; ja 0x89a96c`
(`00897ea8_FUN_00897ea8.c:339-340`, disassembly `0x897f41-0x897f51`). Dump of
the 21 entries (`pe.py dump 0x897f58 84`):

| Id | Target |
|---:|---|
| 0 | `0x89a96c` (end of switch / post-switch blocks) |
| 1 | `0x897fac` |
| 2 | `0x897feb` |
| 3 | `0x89804e` |
| 4 | `0x89808d` |
| 5 | `0x8980cc` |
| 6 | `0x8981ac` |
| 7 | `0x898346` |
| 8 | `0x898583` |
| 9 | `0x898e21` |
| 10 | `0x899321` |
| 11 | `0x8996a6` |
| 12 | `0x899b8f` |
| 13 | `0x898a30` |
| 14 | `0x899d30` |
| 15 | `0x899e51` |
| 16 | `0x89a181` |
| 17 | `0x89a360` |
| 18 | `0x89a3ca` |
| 19 | `0x89a425` |
| 20 | `0x89a464` |

Note that the case-13 block (`0x898a30`) is physically between case 8
(`0x898583`) and case 9 (`0x898e21`); Ghidra lists it later because it follows
the switch case order. The table values above are authoritative.

## Mana model (verified)

* Storage: `+0x68` f64.
* Initial value: **81.0**, not 80.0. The two 32-bit stores are `[+0x68]=0`
  and `[+0x6c]=0x40544000`, i.e. the double `0x4054400000000000` = 81.0:

```c
// 0089d998_FUN_0089d998.c:25-26
*(undefined4 *)(param_1 + 0x68) = 0;
*(undefined4 *)(param_1 + 0x6c) = 0x40544000;
```

The round reset does the same at `008a60e0_FUN_008a60e0.c:1462`
(`*(undefined4 *)(iVar6 + 0x6c) = 0x40544000;`). `pe.py f64` cannot read the
immediate, but the encoded double is exactly 81.0; `pe.py f32 0x89d580`
confirms the **floor** `_DAT_0089d580` = 1.0.

* Floor: 1.0. Every cost path either clamps after subtraction, or tests
  `1.0 <= mana` after subtraction.
* No passive regeneration exists in the job switch; all case writes to
  `+0x68` are subtractions. Bonus/mana additions are outside this function
  (documented in `08_bonuses.md`).
* Cost order:

  * **Continuous jobs** subtract first, then clamp. Ghidra prints `(float)`
    casts, but the machine code is `fld dword [cost]; fmul qword [dt];
    fsubr qword [mana]; fstp qword [mana]` (`0x897fac-0x897fbe`): the cost is a
    single-precision constant, but `dt` and `mana` are doubles and the product
    stays in x87 extended precision. The port uses one fused multiply-add:

```c
// 00897ea8_FUN_00897ea8.c:342-348 (job 1)
*(double *)(param_1 + 0x68) =
     (double)((float)*(double *)(param_1 + 0x68) -
             _DAT_0089d57c * (float)(double)CONCAT44(param_5,param_4));
if (*(double *)(param_1 + 0x68) < (double)_DAT_0089d580) {
  *(undefined4 *)(param_1 + 0x68) = 0;
  *(undefined4 *)(param_1 + 0x6c) = 0x3ff00000;
}
```

  * **Flat-cost jobs** subtract a double, then test:

```c
// 00897ea8_FUN_00897ea8.c:411-415 (job 6)
if (*(char *)(param_1 + 0x90) == '\0') {
  *(double *)(param_1 + 0x68) = *(double *)(param_1 + 0x68) - (double)_DAT_0089d5ac;
}
if ((double)_DAT_0089d580 <= *(double *)(param_1 + 0x68)) {
  /* case-specific launch code */
```

  * For jobs with an active projectile/branch, the cost is only subtracted
    when that object is **not** active. Then the ability triggers only if
    `mana >= 1.0` after the subtraction.
  * For the virus jobs the cost is conditional on free slots (see jobs 9/20).

Consequences of 81.0 + floor 1.0 (all verified from the case tests):

| Cost | Uses from a full 81 |
|---:|---|
| 80 flat | 1 |
| 40 flat | 2 |
| 20 flat | 4 |
| 10 flat | 8 |
| 5 per second | 16 s |
| 10 per second | 8 s |
| 20 per second | 4 s |
| 35 per second | 80/35 ≈ 2.2857 s |
| 40 per second | 2 s |
| 50 per second | 1.6 s |
| 70 per second | 80/70 ≈ 1.1429 s |

The 81st point matters: after an 80-cost action, `81 - 80 = 1.0`, and the
test is `1.0 <= mana`, so the action fires once. A port starting at 80.0 would
lose that use.

## Constants used by the job code

All values below were decoded with `analysis/tools/pe.py`. Values marked `f32`
are 4-byte singles; `ext80` are x87 80-bit extended constants.

| Address | Type | Value | Meaning |
|---|---|---|---|
| `0x89d56c` | ext80 | 0.1 | `dt` clamp |
| `0x89d578` | f32 | 5.0 | pauser cost/s; speed-bonus duration; multiplier offset |
| `0x89d57c` | f32 | 50.0 | traveller/warper cost/s; teleporter effect duration |
| `0x89d580` | f32 | 1.0 | mana floor / thresholds |
| `0x89d584` | f32 | 35.0 | speeder cost/s |
| `0x89d588` | f32 | 2.0 | speeder speed multiplier |
| `0x89d58c` | f32 | 70.0 | stopper cost/s |
| `0x89d590` | f32 | 10.0 | reverser cost; thicker rate; infernal flame radius |
| `0x89d5ac` | f32 | 20.0 | killer/laser/repeller/erector cost |
| `0x89d5b0` | ext80 | π | degrees→radians |
| `0x89d5bc` | f32 | 180.0 | degrees→radians divisor |
| `0x89d5c0` | f32 | 7.0 | fireball/shooter spawn offset |
| `0x89d5c4` | f32 | 16.0 | sprite x anchor |
| `0x89d5c8` | f32 | 40.0 | sprite y anchor; 40-cost jobs |
| `0x89d5e4` | f32 | 9.0 | laser side offset |
| `0x89d5fc` | f32 | 60.0 | multiplier b0/b1 angle offset and dead b2/b3 offset |
| `0x89d600` | f32 | 0.0 | angle wrap; b4 zero offset |
| `0x89d604` | f32 | 120.0 | multiplier b2/b3 angle offset |
| `0x89d620` | f32 | 90.0 | reproducer ±90° wing direction |
| `0x89d624` | f32 | 25.0 | reproducer inner wing offset |
| `0x89d628` | f32 | 80.0 | infester/controller batch cost |
| `0x89d62c` | f32 | 22.5 | infester angle step |
| `0x89d630` | f32 | 24.0 | infester spawn radius |
| `0x89d634` | f32 | 100.0 | virus interval divisor |
| `0x89d638` | ext80 | 0.02 | virus interval base |
| `0x89d644` | f32 | 304.0 | virus vx centre x |
| `0x89d648` | f32 | 204.0 | virus vy centre y |
| `0x89d700` | f32 | 1000.0 | repeller strength |
| `0x89d718` | f32 | 300.0 | infernal angular speed; rocket default target distance |
| `0x89d758` | ext80 | 0.3 | erector sound debounce |
| `0x89d78c` | f32 | 11.5 | shooter shot interval numerator |
| `0x89d7a4` | f32 | 32.0 | controller spawn radius |
| `0x89d7a8` | f32 | 360.0 | angle wrap |
| `0x89d7ac` | f32 | 320.0 | flame sprite x scene offset |
| `0x89d7b0` | f32 | 240.0 | flame sprite y scene offset |
| `0x89d7b4` | f32 | 4.0 | infernal clear-square radius |
| `0x89d7b8` | f32 | 6.0 | infernal kill radius |
| `0x89d7bc` | f32 | 400.0 | turn rate (movement) |
| `0x8affe0` | f32 | 1.0 | input-stage "mana > 1" threshold |
| `0x8b0054` | ext80 | 0.3 | infernal/thicker sound debounce |
| `0x8b9784` | f32 | 12.0 | atomic arming interval numerator |
| `0x8b97b4` | f32 | 50.0 | atomic damage/clear radius |
| `0x8b97b8` | f32 | 2.5 | atomic explosion frame interval numerator |
| `0x8b9794` | f32 | 32.0 | atomic sprite y offset |
| `0x8b9798` | f32 | 16.0 | atomic sprite y offset |
| `0x8a293c` | f32 | 24.0 | teleporter reticle fps |

## Per-job reference

Every case starts with `cost` and then tests `mana`. The snippets below are the
exact relevant lines from the current Ghidra export.

### 1 — traveller (case `0x897fac`, `00897ea8:341-349`)

* Cost: `50 * dt`; clamp to 1.0.
* No other code in the case. The effect is in the shared collision/bounds code:
  while `job == 1 && fire && mana > 1.0`, map hits (own or foreign/Xonix) do
  **not** kill the worm:

```c
// 00897ea8_FUN_00897ea8.c:2648-2651
if (((*(char *)(param_1 + 0x70) != '\x01') || (*(char *)(param_1 + 0x59) == '\0')) ||
   (*(double *)(param_1 + 0x68) <= (double)_DAT_0089d580)) {
  FUN_0089e114(param_1);
}
```

Before each lethal head probe (`00897ea8:2644-2647`, `2715-2717`,
`2787-2789`, `2859-2861`, `2931-2933`) the IQ10 auto-press `FUN_00897c84`
runs when the player type (`DAT_009084cc`) is 4, the job is 1 and fire is off.
It is a nested procedure of `FUN_00897ea8` (it reads the caller's frame): it
sets `+0x59 = 1` and subtracts `50 * dt` in the same way as case 1. The kill
test that follows then sees fire and, if `mana > 1.0` remains, spares the worm.
It plays no sound, and branch probes do not call it. `FUN_00897c84` also has a
reverser branch (`param_2 == 5`) that no call site uses. Ported as
`Worm::auto_press`; the CPU's own fire flag is rewritten next frame.

The same test appears for every head probe and for branch probes. Because the
cost is applied earlier in the same update, the ghost ends on the frame where
the subtraction leaves `mana <= 1.0`.
* Visuals: none; the worm trail still overwrites the map.
* Sound: `traveller.mp3` only on the press edge with `mana > 1.0`
  (`008af568:226-231`).

### 2 — speeder (case `0x897feb`, `00897ea8:350-361`)

* Cost: `35 * dt`; clamp to 1.0.
* After the clamp, if `mana > 1.0`, `speed *= 2.0`:

```c
// 00897ea8_FUN_00897ea8.c:358-360
if ((double)_DAT_0089d580 < *(double *)(param_1 + 0x68)) {
  *(double *)(param_1 + 0x60) = *(double *)(param_1 + 0x60) * (double)_DAT_0089d588;
}
```

`speed` was already set to the base speed and possibly multiplied by the
speed-up bonus at `00897ea8:329-336`, so x2 can compound with the bonus.
* Sound: `speeder.mp3` on press edge with `mana > 1.0` (`008af568:243-247`).

### 3 — stopper (case `0x89804e`, `00897ea8:362-370`)

* Cost: `70 * dt`; clamp to 1.0.
* The update itself only pays mana. The actual stopping is written by the
  input stage into **other** worms' flags `+0x72 = 1`, `+0x71 = stopper player`
  (`008af568:255-315` for the press edge; `008af568:479-535` for held frames).
  In team mode (`DAT_0092cf94 == 1`) it skips worms with the same team byte
  (player config `+11`, compared at `008af568:281-301` and `505-525`).
* The update then zeroes the victim's speed and left/right for that frame:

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

`+0x72` is cleared for every active worm at the start of each input frame
(`008af568:154-164`), so the stop lasts only while the stopper holds fire and
has mana. The check `+0x71 != own player` prevents self-stopping in the odd
case the flag points at itself.
* Sound: `pause.mp3` once on the press edge with `mana > 1.0`
  (`008af568:306-309`); no sound on held frames.

### 4 — warper (case `0x89808d`, `00897ea8:371-379`)

* Cost: `50 * dt`; clamp to 1.0.
* No case-local movement. While `job == 4 && fire && mana > 1.0`, the shared
  out-of-bounds path does not kill; it warps the offending axis
  (`00897ea8:2538-2594`):
  * `Round(x) < 2` → `prev.x = head.x = 605.0`
  * `Round(x) >= 606` → `prev.x = head.x = 2.0`
  * `Round(y) < 2` → `prev.y = head.y = 405.0`
  * `Round(y) >= 406` → `prev.y = head.y = 2.0`
  Each warp plays `teleport.mp3` (`00897ea8:2554`, `2566`, `2578`, `2590`).
  The wrap checks run on **every** warper frame, not only when the head is
  already out of bounds, so `Round(x) == 1` or `606` warps immediately. The
  destinations are inside the opposite edge (605/405), not outside it. If
  fire is released, the next out-of-bounds test kills the worm. The warper
  never wraps branches; an out-of-bounds branch survives while the warper is
  active but is not repositioned.
* AI assist: if the player type is 4 and the worm is out of bounds with fire
  off, `FUN_00897c84(player, 4)` sets fire and subtracts `50 * dt`
  (`00897ea8:2506-2509`), so a CPU warper wraps instead of dying (see job 1
  for the shared mechanism).
* Sound: no activation sound; only the per-axis `teleport.mp3` when warping.

### 5 — reverser (case `0x8980cc`, `00897ea8:380-410`)

* Cost: **10 flat**. If the result is `< 1.0`, clamp to 1.0 and do nothing.
  Otherwise swap:
  * `+0x18` (anchor angle) ↔ `+0x40` (head angle)
  * `+0x08` (anchor x) ↔ `+0x20` (previous head x)
  * `+0x10` (anchor y) ↔ `+0x28` (previous head y)
  The current head `+0x30/+0x38` is **not** moved. On the next movement the
  worm integrates from the old anchor, so it appears to jump back to the start
  of its trail and run in the reversed direction.
* Sound: `reverser.mp3` after a successful swap (`00897ea8:404`).
* Trigger: one-shot (press edge only), so it flips once per press.

### 6 — killer / fireball (case `0x8981ac`, `00897ea8:411-449`)

* Cost: **20 flat**, but only when `+0x90 == 0` (no fireball in flight).
* If `mana >= 1.0` and `+0x90 == 0`, launch:
  * `fireball.angle (+0x88) = head angle (+0x40)`
  * `fireball.x (+0x78) = prev.x (+0x20) + 7 * cos(head angle)`
  * `fireball.y (+0x80) = prev.y (+0x28) + 7 * sin(head angle)`
  (the `7 *` is `0x89d5c0`; the cos/sin are called at `00897ea8:418/423`).
  * sprite object `+0x74` vertices:
    `(prev.x + 16 + 7cos, prev.y + 16 + 40 + 7sin)`
    (`16.0` at `0x89d5c4`, `40.0` at `0x89d5c8`).
  * set `+0x90 = 1`, `+0x98 = 0`, `+0x9c = 0`, `+0xa0 = 0`; show sprite.
* Lifetime: until `FUN_008b42cc` clears `+0x90` (projectile doc 07).
* Material: `"shot"`, reset to 16×16 in `0089e368_FUN_0089e368.c:253-295`.
* Sound: `fireball.mp3` (`00897ea8:442`).

### 7 — laser shooter (case `0x898346`, `00897ea8:450-489`)

* Cost: **20 flat**, only when `+0x1d0 == 0` (no laser volley active).
* If `mana >= 1.0` and `+0x1d0 == 0`, position four beam sprites around the
  previous head and show them:
  * `+0x17c`: `(prev.x + 16 + 9, prev.y + 16 + 40)` east
  * `+0x180`: `(prev.x + 16 - 9, prev.y + 16 + 40)` west
  * `+0x184`: `(prev.x + 16, prev.y + 16 + 40 + 9)` south
  * `+0x188`: `(prev.x + 16, prev.y + 16 + 40 - 9)` north
  `9.0` is `0x89d5e4`; the `16/40` anchors are `0x89d5c4/0x89d5c8`.
* Set `+0x1d0 = 1`, `+0x1d8 = 0`, `+0x1dc = 0`, `+0x1e0 = 0`.
* Lifetime: until `FUN_008b42cc` clears `+0x1d0` (doc 07).
* Material: `"laserh"`/`"laserv"` (reset in `0089e368`).
* Sound: `laser.mp3` (`00897ea8:482`).

### 8 — multiplier (case `0x898583`, `00897ea8:490-631`)

**Re-use gate.** First it scans the five branch-active flags; if **any** is
set, it does nothing (not even mana cost):

```c
// 00897ea8_FUN_00897ea8.c:493-504
do {
uVar12 = local_28;
if (4 < local_28) {
  uVar12 = thunk_FUN_00802898(local_28);
}
if (*(char *)(param_1 + 0x200 + uVar12) != '\0') {
  bVar18 = true;
}
local_28 = local_28 + 1;
} while (local_28 != 5);
if (!bVar18) {
  *(double *)(param_1 + 0x68) = *(double *)(param_1 + 0x68) - (double)_DAT_0089d5c8;
}
```

* Cost: **40 flat** only when all five branches are inactive.
* If `mana >= 1.0` and no branch is active, create five branches. Branch
  positions use the **current head** `+0x30/+0x38`; all are 5 px behind the
  head (`0x89d578` = 5.0), except b4:

| Branch | Position | Angle | Evidence |
|---:|---|---|---|
| b0 | `head - 5*dir(H)` | `H + 60` | `00897ea8:508-517` |
| b1 | `head - 5*dir(H)` | `H - 60` | `00897ea8:518-527` |
| b2 first use | `tail - 5*dir(A0)` | `A0 + 60` | `00897ea8:528-540` (immediately overwritten) |
| b3 first use | `tail - 5*dir(A0)` | `A0 - 60` | `00897ea8:541-552` (immediately overwritten) |
| b4 first use only | `tail` (`+0*dir(A0)`) | `A0` | `00897ea8:553-566` |
| b2 net | `head - 5*dir(H)` | `H + 120` | `00897ea8:568-580` |
| b3 net | `head - 5*dir(H)` | `H - 120` | `00897ea8:581-592` |

`H` = head angle `+0x40`, `A0` = anchor angle `+0x18`. The first-use b2/b3
stores at the tail are dead stores: the immediately following
`if (+0x2d0 != 0)` block always runs after `+0x2d0` was set to 1 and overwrites
b2/b3 with the head-relative `H ± 120` values. This is a real quirk.

`b0`'s angle is **`H + 60`**, not `H` (verified in disassembly at
`0x898662-0x89866e`: `fld [head+0x40]; fadd 0x89d5fc; fstp [0x258]`).
Old prose that says "b0 angle = H" is wrong.

* After positioning, all five current positions are copied to the branch
  previous-position arrays (`+0x280/+0x2a8`), so the first trail segment starts
  at the spawn points (`00897ea8:594-623`). Branch movement itself adds
  `dt*speed*dir` to the **current** position, not to the previous array
  (`00897ea8:2429-2461`).
* `+0x2d0` is set to 1 on the first-ever use (`00897ea8:566`). On later uses,
  the b4 block is skipped entirely: if b4 has died, re-activation creates only
  b0–b3. This is another real quirk.
* Branch motion/turn/collision is the shared branch code (`00897ea8:2359-2464`
  and `3251-3715`): branches are independent heads, turn at `400*dt` with
  left/right, move at the worm's current `speed`, and are deactivated by any
  occupied map cell (own or enemy/Xonix) unless the worm has the job-1 ghost.
* Death/promotion: on head death, `FUN_0089e114` promotes the first active
  branch to be the new head and clears its active flag; if none is active, the
  worm dies (`0089e114_FUN_0089e114.c:12-71`, `73-96`). `FUN_0089e340` only
  clears `+0x200+i` (`0089e340_FUN_0089e340.c:5-11`); the branch's already
  painted trail cells are not erased. There is no mana refund, and the
  multiplier/reproducer cannot re-trigger until **all** branches are inactive.
* Material: none (branches have no sprite).
* Sound: `multiplier.mp3` on every successful creation (`00897ea8:624`).

### 9 — virus infester (case `0x898e21`, `00897ea8:632-855`)

* Count free slots among the **first 65** virus slots (`+0x7e8 + i`,
  `i = 0..64`). If free count `> 15`, subtract **80 flat**; otherwise no cost
  and no action.
* If `mana >= 1.0` and free count `> 15`, spawn exactly 16 viruses:
  * slot scan starts at index 0 and walks forward; occupied slots are skipped.
    It does not wrap, but `free > 15` guarantees 16 free slots exist in 0..64.
  * for spawn ordinal `k = 0..15`:
    * angle `= k * 22.5°` (`0x89d62c`)
    * `x = head.x + 24*cos(angle)` (`0x89d630` = 24.0)
    * `y = head.y + 24*sin(angle)`
    * `active = 1`, `walk_acc (+0x830) = 0`, `state (+0xc40) = 0`
    * `walk_interval (+0xa38) = 0.02 + Random(5)/100.0` (0.02..0.06;
      `0x89d638` ext80 0.02, `0x89d634` 100.0)
    * RNG order per virus: `Random(5)` (interval), `Random(200)` (vx),
      `Random(200)` (vy)
    * `vx (+0xc84) = Random(200) + Round(304 - head.x) - 100`
    * `vy (+0xd88) = Random(200) + Round(204 - head.y) - 100`
      (`0x89d644`=304, `0x89d648`=204; the `Round` calls are at
      `00897ea8:715`, `740`)
    * `dir (+0xe8c) = 0`
    * texture `"virus1"`, sprite vertices `(x+16, y+16+40)`, show
  * store the player's virus texture base (`"a"`..`"l"`) into `+0xed0`
    (`00897ea8:810-846`; table at `0x89d664` etc.).
  * `+0xed4 = 0`.
* Sound: `viruses.mp3` (`00897ea8:848`).
* Lifetime/motion of the viruses is in `FUN_008b42cc` (doc 07). The spawn
  does not check team/owner; the texture base only supplies colour.

### 10 — repeller (case `0x899321`, `00897ea8:856-1036`)

* Cost: **20 * dt**; clamp to 1.0.
* If `mana > 1.0` after the clamp, for every other active worm (`player index
  != +0x48`) that is not currently stopped (`other.+0x72 == 0`):

```c
// 00897ea8_FUN_00897ea8.c:893-906
fVar19 = (((float10)*(double *)(other + 0x20) -
          (float10)*(double *)(param_1 + 0x30)) * 1000.0 *
         dt) / (d*d);
fVar19 = fVar19 + (float10)*(double *)(other + 0x20);
*(double *)(other + 0x20) = (double)fVar19;
```

and the same for `y` (`+0x28` vs `+0x38`), then for every active branch of that
worm it applies the same displacement to the branch's **current** position
(`+0x208/+0x230`), not its previous position (`00897ea8:925-1030`).
* `1000.0` is `0x89d700`.
* No distance cutoff and no `d == 0` guard. At `d == 0` the division produces
  inf/NaN. It pushes every other worm regardless of team, so teammates are
  pushed too. Self is the only exclusion.
* Visuals: none.
* Sound: `repeller.mp3` on press edge with `mana > 1.0`
  (`008af568:353-357`).

### 11 — rocket launcher (case `0x8996a6`, `00897ea8:1037-1241`)

* Cost: **40 flat**, only when `+0xefc == 0` (no rocket active).
* If `mana >= 1.0` and no rocket:
  * play `rocket.mp3`
  * `+0xefc = 1`, `+0xefd = 1`
  * launch position `+0xee0/+0xee8 = head.x/head.y`
  * rocket current position `+0xf00/+0xf08 = prev + 5*dir(H)` (`5.0` =
    `0x89d578`)
  * default target `+0xf10/+0xf18 = prev + 300*dir(H)` (`300.0` =
    `0x89d718`)
  * nearest distance starts at `10000.0` (`00897ea8:1066`)
  * scan the other 11 players; skip self, skip inactive, skip worms with
    `+0x1251 != 0` (anti-rocket). For each such worm:
    * consider its previous head `+0x20/+0x28`; if closer than the current
      nearest, copy it to the target
    * consider each active branch `+0x208/+0x230`; if closer, copy that branch
      to the target (`00897ea8:1125-1221`)
  * position sprite `+0xed8` at `(head.x + 16, head.y + 16 + 40)`, show it
  * zero `+0xef0`, `+0xef4`, `+0xef8`
* Team: no team check; the rocket can target teammates. The flight code in
  `FUN_008b42cc` (`:1700-1880`) re-selects the target from the launch point
  every frame, so the port leaves the job-time target to the first entity
  update.
* Lifetime/flight/explosion: `FUN_008b42cc` (doc 07). `+0xefc` is cleared when
  the rocket resolves.
* Material: `"rocket1"` (reset to 24×24 in `0089e368`).

### 12 — atomic bomber (case `0x899b8f`, `00897ea8:1242-1275`)

* Cost: **40 flat**, only when `+0xf20 == 0` (no bomb active).
* If `mana >= 1.0` and no bomb:
  * `+0xf20 = 1`
  * launch position `+0xee0/+0xee8 = head`
  * position sprite `+0xed8` at `(head.x + 16, head.y + 16 + 40)`
  * texture `"target"` from material library `DAT_008c87b4+800`
  * set size `48.0 × 48.0`, rotation `0.0`
  * show sprite
  * `+0xef0 = 0`, `+0xef4 = 0`, `+0xef8 = 200`
  * `+0xf80 = 1` (one-frame AI alarm)
  * play `atomicalarm.mp3`
* There is no homing/target selection: the target sprite sits at the launch
  head. The bomb resolves at that position.
* Detail in `FUN_008b42cc` (verified for this document because the countdown is
  job-specific):
  * `+0xf20 != 0` starts the atomic block (`008b42cc:873`).
  * `+0xef0 += dt` every frame (`008b42cc:880-887`).
  * while `+0xef8 >= 200`: every `12.0/base_speed` seconds, subtract that
    interval from `+0xef0` and increment `+0xef8` by 1 (`008b42cc:1091-1138`);
    the sprite blinks according to `+0xef8 & 1` (`008b42cc:1146-1195`). This
    gives roughly 200→205 and a fuse of about `5 * 12/base_speed` seconds
    (1.2 s at base speed 50).
  * when `+0xef8 > 204` (0xcc), it resets `+0xef8 = 1`, zeroes `+0xef0`,
    switches to the atomic explosion material library at
    `DAT_008c87b4+0x324`, sets 128×192, shows it and plays `atomovka.mp3`
    (`008b42cc:1202-1285`). The first frame name is built from the value 1
    (`FUN_00803598(1)`); later frames come from the same `atomic0..` family
    (`analysis/strings.txt:6828`).
  * on that detonation frame it clears map cells in a **disc of radius 50**
    around the launch position (not a square): `Round(x)±50`, `Round(y)±50`,
    `hypot < 50.0 -> map = 0xff` (`008b42cc:1289-1398`; `0x8b97b4` = 50.0).
  * while the explosion frame `< 100`, every `2.5/base_speed` seconds it
    increments `+0xef8` by 2 and updates the `atomic0..` texture
    (`008b42cc:894-961`); at `>= 100` it sets `+0xf20 = 0` and hides the
    sprite (`008b42cc:953-975`). During those frames it also kills every
    active worm whose `+0x20/+0x28` is within 50 of the launch position, and
    deactivates branches within 50 (`008b42cc:986-1085`).
    **The kill loop does not exclude the owner**, so a worm that stays within
    50 of its own launch point dies too. This is a real quirk.
* Material: `"target"` 48×48 at launch; `atomic0xx` explosion frames
  (128×192) at detonation.
* Sound: `atomicalarm.mp3` at launch; `atomovka.mp3` at detonation.

### 13 — reproducer (case `0x898a30`, `00897ea8:1276-1399`)

* Re-use gate: identical to multiplier. If **any** of the five branches is
  active, no cost and no action. Cost **40 flat** only when all are inactive.
* If `mana >= 1.0` and no branch is active:

| Branch | Position | Angle | Evidence |
|---:|---|---|---|
| b0 | `head - 25*dir(H+90)` | `H` | `00897ea8:1294-1306` |
| b1 | `head - 50*dir(H+90)` | `H` | `00897ea8:1307-1319` |
| b2 | `head - 25*dir(H-90)` | `H` | `00897ea8:1320-1332` |
| b3 | `head - 50*dir(H-90)` | `H` | `00897ea8:1333-1345` |
| b4 first use only | `tail` (offset 0) | `A0` | `00897ea8:1346-1360` |

`0x89d620` = 90°, `0x89d624` = 25°, `0x89d57c` = 50°. All four wing branches
have angle `H` (not `H ± something`). b4 is the old anchor and has the anchor
angle; it is created only while `+0x2d0 == 0`, which is set to 1 here
(`00897ea8:1360`). Therefore, after b4 dies, re-activation creates only the
four wing branches.
* Previous positions are copied from the current positions
  (`00897ea8:1362-1391`).
* Branch motion/death/promotion: same as multiplier.
* Material: none.
* Sound: `multiplier.mp3` (`00897ea8:1392`).

### 14 — erector (case `0x899d30`, `00897ea8:1400-1450`)

* Cost: **20 flat**, gated by `+0x90 == 0`. `+0x90` is the fireball-active
  flag and is never set for an erector, so in practice every press costs 20.
* If `mana >= 1.0` and `+0x90 == 0`:
  1. Scan all `0x3c900` map cells and replace every cell equal to the player's
     index with `0xff` (erase the worm's entire trail):

```c
// 00897ea8_FUN_00897ea8.c:1416-1422
if ((&DAT_008c8a54)[uVar12] == *(char *)(param_1 + 0x48)) {
  /* map scan; index arithmetic omitted here */
  (&DAT_008c8a54)[uVar13] = 0xff;
}
```

  2. Call `FUN_00897528(player)` (`00897ea8:1432`). It draws a line from the
     anchor `(ax, ay)` (`+0x08/+0x10`) to the head `(hx, hy)` (`+0x30/+0x38`)
     in the player's colour and does nothing if both coordinates are equal.
     If `|ax-hx| > |ay-hy|` it walks x over `Round(min)..Round(max)` of the two
     endpoints and takes `y = Round(hy + (ay-hy)*(ix-hx)/(ax-hx))`; otherwise
     (ties included) it walks y and takes `x = Round(hx + (ax-hx)*(iy-hy)/(ay-hy))`
     (`0x89761d-0x897682`, `0x8978e8-0x89794d`). The interpolation uses the exact
     head, not its rounded cell. Each step stamps the linear map indices
     `i = y*0x260 + x`, `i-1`, `i-0x261` (i.e. `(x,y)`, `(x-1,y)`, `(x-1,y-1)`)
     when `0 <= i <= 0x3c900`; there is no per-axis check, so a stamp at
     `x == 0` lands on the last cell of the previous row. It does not look at
     the old cell value, so the line overwrites enemy trails.
  3. Sound gate (global, not per worm), reached only when the cost was paid:

```c
// 00897ea8_FUN_00897ea8.c:1433-1443
if (DAT_0092d168 == '\0') {
  if (_DAT_0092d16c < now) { DAT_0092d168 = 1; }
}
else {
  FUN_008c0674((uint *)"erekcia.mp3");
  _DAT_0092d16c = now + 0.3;
  DAT_0092d168 = 0;
}
```

`0x89d758` is ext80 **0.3**. The three gate flags are initialized to 1 at
round/game start (`008a60e0_FUN_008a60e0.c:505-507` sets
`DAT_0092d15c`, `DAT_0092d168`, `DAT_0092d174 = 1`).

**Sound gate.** This is a two-state machine, not a plain "at most once per
0.3 s": a press with the flag set plays the sound and clears the flag; a press
with the flag clear plays nothing and sets the flag only if the 0.3 s stamp has
passed. So the first press sounds, the next press after the window only
re-arms, the one after that sounds again. Presses inside the window are
silent. Infernal (`008af568:396-409`) and thicker (`:432-450`) use the same
machine with their own flag/stamp pairs. Two worms share one gate.
* Lifetime: the wall is ordinary map cells; it lasts until erased/overwritten.
* Material: none (map cells).

### 15 — teleporter (case `0x899e51`, `00897ea8:1451-1579`)

* Cost: **40 flat**, gated by `+0x90 == 0`.
* If `mana >= 1.0` and `+0x90 == 0`:
  * `x = Random(0x224) + 30` → 30..577 (`Random(548)`)
  * `y = Random(0x15c) + 30` → 30..377 (`Random(348)`)
  * set `head (+0x30/+0x38) = prev (+0x20/+0x28) = (x,y)`
  * set `head angle (+0x40) = Random(0x168)` → 0..359
  * clear a disc of radius **40** around `(Round(x), Round(y))`:
    for `ix = Round(x)-40 .. Round(x)+40`, `iy = Round(y)-40 .. Round(y)+40`,
    if in bounds and `hypot(ix-x, iy-y) < 40.0`, write `0xff`
    (`00897ea8:1498-1555`; `0x89d5c8` = 40.0). The destination is thus a
    pre-cleared hole, and the old location is not cleared.
  * place reticle sprite `+0x11f0` at `(x+16, y+16+40)`, material `"tele00"`,
    size **24 × 48**, show it (`00897ea8:1556-1565`).
  * `+0x11f4 = 1`
  * `+0x11f8 = now`
  * `+0x1200 = now + 50.0/base_speed` (0x89d57c = 50.0), so 1.0 s at base
    speed 50.
  * play `teleport.mp3`.
* Reticle animation (`FUN_008a2734`, `008a2734_FUN_008a2734.c:38-96`):
  while `+0x11f4` and `now <= +0x1200`, frame index =
  `Round((now - +0x11f8) * 24.0)` clamped to `0..23` (`0x8a293c` = 24.0 fps),
  then set material `"tele" + frame` (`tele00`..`tele23`). After the end time,
  clear `+0x11f4` and hide the sprite.
* Material: `tele00`..`tele23`.

### 16 — shooter (case `0x89a181`, `00897ea8:1580-1622`)

* Cost: **40 flat**, only if no burst is running (`+0x179 == 0`) and no bullet
  is alive (`FUN_00897ba0(player) == 0`, which scans the seven `+0x168+k`
  flags, `00897ba0_FUN_00897ba0.c:11-31`).
* If `mana >= 1.0` and both gates pass, fire shot 0 immediately:
  * angle `+0x130 = head angle`
  * position `+0xc0/+0xf8 = prev + 7*dir(H)` (`7.0` = `0x89d5c0`)
  * sprite `+0xa4` at `(prev.x + 16 + 7cos, prev.y + 16 + 40 + 7sin)`
  * `+0x168 = 1` (shot 0 active); show sprite
  * `+0x17a = 0` (shot index); `+0x179 = 1` (burst running)
  * `+0x170 = now + 11.5/base_speed` (`0x89d78c` = 11.5)
  * play `gulomet.mp3`
* Burst continuation is a post-switch block (`00897ea8:1881-1950`):
  if `job == 0x10 && +0x179 && +0x170 < now`:
  * increment `+0x17a` (byte)
  * `k = +0x17a` (1..6)
  * angle `+0x130 + 8k = head angle`
  * position `+0xc0 + 8k = prev + 7*dir(H)`
  * `+0xf8 + 8k = prev.y + 7*sin(H)`
  * `+0x168 + k = 1`; show sprite `+0xa4 + 4k`
  * `+0x170 = now + 11.5/base_speed`
  * if `k == 6`, `+0x179 = 0`
* Total: **7 shots** (k=0 immediate, then k=1..6 at 11.5/base_speed
  intervals). At base speed 50 that is 0.23 s apart, ~1.38 s for the burst.
  Each shot uses the worm's **then-current** head angle and previous position.
* Material: `"tripple"`, 10×10 (`0089e368_FUN_0089e368.c:769-840`).
* Lifetime of individual bullets: `FUN_008b42cc` clears `+0x168+k` (doc 07).

### 17 — infernal (case `0x89a360`, `00897ea8:1623-1635`; flame block `00897ea8:1951-2229`)

#### Creation / objects

At startup, `FUN_00895d90` creates two fire-effect managers per worm:

```c
// 00895d90_FUN_00895d90.c:195-201
piVar3 = FUN_00893574((int *)PTR_PTR_008930fc,'\x01',DAT_008c87b4);
uVar2 = uStack_c;
if (0xc < uStack_c) {
  piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
  uVar2 = extraout_EDX_01;
}
(&DAT_00905370)[uVar2] = (int)piVar3;
piVar3 = FUN_00893574((int *)PTR_PTR_008930fc,'\x01',DAT_008c87b4);
uVar2 = uStack_c;
if (0xc < uStack_c) {
  piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
  uVar2 = extraout_EDX_02;
}
*(int **)((&DAT_00905370)[uVar2] + 0x120c) = piVar3;
```

The immediately following block (`00895d90:202-208`) repeats the same
constructor/store for `+0x1210`.

`PTR_PTR_008930fc` points into a class-descriptor region at `0x893148`; the
literal `TGLFireFXManager` is at `0x893178`
(`python3 analysis/tools/pe.py dump 0x893170 32`). The
binary also contains the GLScene class names `GLFireFX`, `TGLFireFXManager`,
`TGLBFireFX`, `ParticleLife`, `FireRadius`, etc. (`analysis/strings.txt:6268-6292`).
So these are the two GLScene fire managers the user described, not a bitmap
and not the shot/bonus icon.

The same loop creates helper objects and wires the two later flame visuals:

* `+0x121c`, `+0x1220`: `FUN_0086f58c` (`00895d90:209-222`).
* `+0x1224 = FUN_00893d74(+0x121c)`,
  `+0x1228 = FUN_00893d74(+0x1220)` (`00895d90:227-246`).
* `FUN_00893fbc(+0x1224, +0x120c)` and
  `FUN_00893fbc(+0x1228, +0x1210)` (`00895d90:251-268`).
* The existing objects at `+0x1214` and `+0x1218` are passed through
  `FUN_0087ec28`; the returned objects are attached to `+0x1224`/`+0x1228`
  with `FUN_0086fa9c` (`00895d90:319-336`). Their vertex arrays are what the
  infernal block writes each frame (`00897ea8:1965-1986`). Their own creation
  is not in this snippet; this document therefore only claims the wiring and
  the vertex updates, not the class of `+0x1214/+0x1218`.

Manager parameters set for both objects (`00895d90:275-314`); these are
immediate IEEE-754 floats:

| Field | Value | First manager | Second manager |
|---|---:|---|---|
| `+0x70` | 8.0 (`0x41000000`) | same | same |
| `+0x58` | 0.0 | same | same |
| `+0x50` | 1.0 (`0x3f800000`) | same | same |
| `+0x74` | 5.0 (`0x40a00000`) | same | same |
| `+0x68` color[0..3] via `FUN_0087418c` | 1,1,0,1 | yes | yes |
| `+0x6c` alpha/color[0..3] | 1,0,0,1 | yes | 0,1,0,1 (`00895d90:308-311`) |
| `+0x4c` | 7.0 (`0x40e00000`) | same | same |
| `+0x78` | 1 (hidden/disabled) | yes | yes |

`FUN_00893814(manager, 0x30)` is also called for both. The decompiler does
not name the `TGLFireFXManager` properties, so the exact meaning of `+0x4c`
(7.0), `+0x70` (8.0) and `+0x74` (5.0) is listed under *Open questions*; the
values are exact.

#### Visibility gating

* Startup and round reset set both `+0x78 = 1` (`00895d90:291`, `314`;
  `0089e368:163`, `168`).
* On the **press edge** the input function resets both angles to the head
  angle (always); if `mana > 1.0` it also sets both `+0x78 = 0` (show) and
  plays the sound:

```c
// 008af568_FUN_008af568.c:377-391, 414-419
*(undefined4 *)(uVar4 + 0x1230) = *(undefined4 *)(iVar6 + 0x40);
*(undefined4 *)(uVar4 + 0x1234) = *(undefined4 *)(iVar6 + 0x44);
/* second 32-bit half copied the same way */
*(undefined4 *)(uVar4 + 0x1238) = *(undefined4 *)(iVar6 + 0x40);
*(undefined4 *)(uVar4 + 0x123c) = *(undefined4 *)(iVar6 + 0x44);
*(undefined1 *)(*(int *)((&DAT_00905370)[uVar4] + 0x120c) + 0x78) = 0;
*(undefined1 *)(*(int *)((&DAT_00905370)[uVar4] + 0x1210) + 0x78) = 0;
```

* On release, both are set back to 1 (`008af568:544-554`).
* If the case drains mana to `<= 1.0`, it sets both to 1
  (`00897ea8:1631-1634`).
* The per-frame flame block runs only if `job == 0x11` **and**
  `[+0x120c].+0x78 == 0`:

```c
// 00897ea8_FUN_00897ea8.c:1951-1952
if ((*(char *)(param_1 + 0x70) == '\x11') &&
   (*(char *)(*(int *)(param_1 + 0x120c) + 0x78) == '\0')) {
```

Only the first manager's visibility byte is tested. All writers in the code
set both bytes together, but if they ever diverge the second is ignored.

#### Mana

* Case 17 subtracts `40 * dt`, clamps to 1.0, and hides both flames if
  `mana <= 1.0` (`00897ea8:1624-1634`). The visibility is not re-shown while
  fire stays held; the player must release and press again (and have mana > 1).
* No cooldown other than mana/visibility.
* Sound: `infernal.mp3` on the press edge with `mana > 1.0`, through the
  shared sound gate `DAT_0092d15c/_DAT_0092d160` (`008af568:396-409`; `0x8b0054`
  ext80 = 0.3, see *Sound gate* below). No per-frame sound.

#### Exact per-frame motion and damage

Both angles are in degrees. `A = +0x1230`, `B = +0x1238`. The update uses the
**unclamped global frame delta** `DAT_008c8a44` (`_DAT_00897ea8`'s local dt is
not used here):

```c
// 00897ea8_FUN_00897ea8.c:1953-1962
A = (double)(300.0 * global_dt + A);
if (360.0 < A) A -= 360.0;
B = (double)(B - 300.0 * global_dt);
if (B < 0.0) B += 360.0;
```

`0x89d718` = 300.0, `0x89d7a8` = 360.0, `0x89d600` = 0.0. This is **not** a
sine oscillation and **not** angle reflection: each angle integrates
continuously, A increasing and B decreasing, with a single ±360° wrap.
Relative speed is 600°/s; one full circle takes 1.2 s. Because both are offsets
from the same head, the two flames orbit the head in opposite directions and
cross twice per revolution. At the moment of activation both angles equal the
head angle, so both flames start 10 px in front of the head and then separate.

World (gameplay) positions:

```
flameA = (head.x + 10*cos(A), head.y + 10*sin(A))
flameB = (head.x + 10*cos(B), head.y + 10*sin(B))
```

`10.0` is `0x89d590` (the same constant as the reverser cost/thicker rate).
The sprite vertices additionally subtract the scene-centering offsets 320 and
240 and add the usual 16/40 anchors:

```c
// 00897ea8_FUN_00897ea8.c:1963-1974 (flame A; condensed)
fVar19 = (pi * A) / 180.0;
FUN_00802b1c();  /* fcos: ST0 = cos(fVar19) */
FUN_0086cdb8(vertex_array, 0, (int)((head.x + ST0*10.0) - 320.0 + 16.0));
FUN_00802b44();  /* fsin: ST0 = sin(fVar19) */
FUN_0086cdb8(vertex_array, 1, (int)((head.y + ST0*10.0) - 240.0 + 16.0 + 40.0));
```

`320.0` = `0x89d7ac`, `240.0` = `0x89d7b0`. The map clearing and kill tests
use the world positions above, not the `-320/-240` sprite coordinates.

For **each** flame, in this order:

1. Clear a **9×9 square** centred on `Round(flame)` (radius 4), clamped to
   `0..607` / `0..407`, setting every cell to `0xff`:

```c
// 00897ea8_FUN_00897ea8.c:2015-2028 (flame A)
if (((-1 < (int)local_2c) && ((int)local_2c < 0x260)) &&
   ((-1 < (int)local_24 && ((int)local_24 < 0x198)))) {
  /* index = y*0x260 + x, bounds-checked */
  (&DAT_008c8a54)[uVar13] = 0xff;
}
```

   `x` runs `Round(flameA.x)-4 .. +4`, `y` likewise
   (`0x89d7b4` = 4.0; disassembly `0x89ade8-0x89ae1e` for the bounds). This
   erases trails, including the infernal worm's own trail.
2. Kill other worms:
   for each active worm except the owner (`player != +0x48`), if
   `hypot(other.prev (+0x20/+0x28) - flame) < 6.0`, call
   `FUN_0089e114(other)` (kill, or promote a branch for jobs 8/13).
   Then for each active branch of that other worm, if
   `hypot(branch (+0x208/+0x230) - flame) < 6.0`, call
   `FUN_0089e340(other, branch)` (remove that branch only)
   (`00897ea8:2038-2105`; `0x89d7b8` = 6.0). The branch loop still runs even
   if the whole worm was just killed.
3. The same two steps are then repeated for flame B
   (`00897ea8:2108-2228`).

Order: A clear → A kills → B clear → B kills. The clear writes `0xff`
regardless of previous contents. Team is not checked: the flames kill
teammates. The owner is excluded from the worm kill, but its own trail is
still erased.

Material/particles: the managers are `TGLFireFXManager` objects; the sprites
are the two attached objects. There is no BMP material name for the flame.

### 18 — thicker (case `0x89a3ca`, `00897ea8:1636-1647`; disc `00897ea8:2230-2318`)

* Cost: **10 * dt** (`0x89d590`), clamp to 1.0.
* If `mana <= 1.0` after the clamp, set `+0x1240 = 0` (start shrinking)
  (`00897ea8:1644-1645`).
* Input on press with `mana > 1.0` sets `+0x1240 = 1` and plays `thick.mp3`
  through the shared sound gate `DAT_0092d174/_DAT_0092d178`
  (`008af568:432-450`; `0x8b0054` = 0.3). The `mana > 1.0` test uses the mana
  from before this frame's cost, so a press at 1.05 mana still plays the sound
  and growth stops in the same frame. On release it sets `+0x1240 = 0`
  (`008af568:556-561`).
* Per-frame disc (`00897ea8:2230-2318`), using the **unclamped global dt**
  `DAT_008c8a44`:
  * if `+0x1240 == 0`: `R -= 10*global_dt`; if `R < 1.0`, `R = 1.0`.
  * else if `+0x1240 == 1`: `R += 10*global_dt`; if `R > 16.0`, `R = 16.0`.
  * if `Round(R) > 1`, paint a filled disc of radius `R`:
    * centre `= (head.x + R*cos(H+180), head.y + R*sin(H+180))`
      = `R` px **behind** the head (`00897ea8:2251-2289`).
    * x from `Round(cx - R + 1)` to `Round(cx + R - 1)`
    * y from `Round(cy - R + 1)` to `Round(cy + R + 1)` — note the
      **`+R+1`** on the y upper bound, unlike x. This is real (disassembly
      `0x89b48e-0x89b4c6`).
    * for each in-bounds cell, if `hypot(ix-cx, iy-cy) < R`, write the
      player index into the map (`00897ea8:2283-2305`).
* The disc is painted **before** movement and head collision that frame. It
  can overwrite any trail; it is the worm's own colour.
* Radius state is reset at round reset: `+0x1248 = 0`, `+0x1240 = 0`
  (`0089e368:209,215`). At `R=0` the `Round(R)>1` test skips the stamp; the
  first grow step goes to 10*dt and then `Round` is 0 or 1 for a while.
* Material: none (map cells).
* Sound: `thick.mp3` on press with 0.3 s debounce.

### 19 — pauser (case `0x89a425`, `00897ea8:1648-1656`; stop `00897ea8:2326-2332`)

* Cost: **5 * dt** (`0x89d578` = 5.0), clamp to 1.0.
* After the switch, if `job == 0x13 (19) && fire && mana > 1.0`, zero speed
  and left/right:

```c
// 00897ea8_FUN_00897ea8.c:2326-2332
if (((*(char *)(param_1 + 0x70) == '\x13') && (*(char *)(param_1 + 0x59) != '\0')) &&
   ((double)_DAT_0089d580 < *(double *)(param_1 + 0x68))) {
  *(undefined4 *)(param_1 + 0x60) = 0;
  *(undefined4 *)(param_1 + 100) = 0;
  *(undefined1 *)(param_1 + 0x54) = 0;
  *(undefined1 *)(param_1 + 0x55) = 0;
}
```

This pauses only the pauser itself, not other worms. The rest of the update
still runs: bounds checks, the five head collision probes (including the 3 px
front probe), and trail painting with zero displacement (the 2×2 brush at the
same place). No sound.

### 20 — virus controller (case `0x89a464`, `00897ea8:1657-1878`)

* Count free slots among the **first 24** virus slots (`i = 0..0x17`).
* Cost:
  * if `free == 24`: **80 flat** (new batch)
  * else if `free < 24`: **40 flat** (toggle)
* If `mana < 1.0` after the subtraction, clamp and abort.
* If `free == 24`, spawn 24 viruses at the head:
  * for `k = 0..23`:
    * angle `= k * 15°` (`0xf` in the multiply at `00897ea8:1681`; no
      separate 15.0 constant, the integer 15 is used)
    * `x = head.x + 32*cos(angle)` (`0x89d7a4` = 32.0)
    * `y = head.y + 32*sin(angle)`
    * same per-virus fields as job 9: active, walk_acc 0, state 0,
      interval `0.02 + Random(5)/100`, vx/vy
      `Random(200) + Round(304/204 - head) - 100`, dir 0, texture `"virus1"`,
      sprite at `(x+16, y+16+40)`, shown
  * store the player's virus texture base into `+0xed0` (same `"a".."l"`
    table)
  * `+0xed4 = 1` (controller mode)
  * `+0xed5 = 1`
  * play `viruses.mp3`
* Else (`free < 24`), toggle `+0xed5`:
  `1 -> 0`, otherwise `0 -> 1` (`00897ea8:1866-1873`). No sound on toggle.
  In the virus simulation `+0xed4 != 0` and `+0xed5 == 0` means "follow the
  controller's head"; `+0xed5 != 0` means independent/random movement
  (`008b42cc:3583-3588`). So the first press (new batch) leaves mode 1
  (random), and subsequent presses toggle to follow (0) and back.
* The controller ignores virus slots 24..64 when counting, so it can spawn
  another 24 even if those are active.
* Lifetime/motion in `FUN_008b42cc` (doc 07).

## Post-switch blocks

The switch is followed by three unconditional job checks (they run even for
job 0, but their job comparison fails):

1. Shooter burst: `00897ea8:1881-1950` — job 16 only.
2. Infernal flames: `00897ea8:1951-2229` — job 17 and `[+0x120c].+0x78 == 0`.
3. Thicker disc: `00897ea8:2230-2318` — job 18 only.

Then the stopper/pauser stop flags are applied (`00897ea8:2319-2332`), then
movement (`00897ea8:2333-2358`) and the shared collision/trail/branch code.

## Original quirks

1. **Multiplier b0 starts at `H+60`, not `H`**; b1 at `H-60`; b2/b3 at
   `H+120`/`H-120`. The first-use b2/b3 stores at the anchor are dead stores
   overwritten immediately (`00897ea8:528-592`).
2. **b4 is one-time.** `+0x2d0` stays 1 after the first multiplier/reproducer
   activation. If b4 dies, later re-activations create only four branches
   (`00897ea8:528-567`, `1346-1361`).
3. **Branches spawn around the head and are collision-probed in the same
   update.** Any occupied cell (own trail included) deactivates a branch unless
   the worm has job-1 ghosting. The exact reason the original's branches often
   survive the first probe is not resolved in this function alone; see
   *Open questions*. The port currently ignores own trail, which is a
   deliberate deviation documented in `15_deviations.md`.
4. **Repeller has no distance limit and no `d==0` guard**; it pushes
   teammates and can produce inf/NaN at coincident positions
   (`00897ea8:888-924`).
5. **Infernal kills teammates**, erases any trail in its 9×9 squares, and checks
   only the first manager's visibility byte (`00897ea8:1951-1952`).
6. **Atomic damages its owner.** The kill loop has no self exclusion
   (`008b42cc:986-1017`), and the clear disc is radius 50 around the launch
   point.
7. **Thicker's y scan is asymmetric**: `y` upper bound is `cy + R + 1`, while
   `x` upper bound is `cx + R - 1` (`00897ea8:2269-2289`; disassembly
   `0x89b48e-0x89b4c6`). The distance test still limits the painted disc.
8. **Erector clears the whole own trail before drawing the wall**, and the wall
   can overwrite enemy trails because it writes unconditionally inside bounds
   (`00897ea8:1416-1432`; `00897528`).
9. **Teleporter clears a radius-40 disc at the destination**, erasing trails
   there, and places the reticle for `50/base_speed` seconds
   (`00897ea8:1498-1571`).
10. **Stopper flags are global per input frame.** `+0x72` is cleared for every
    active worm at the start of `FUN_008af568`; the stopper must keep holding
    fire to keep victims stopped (`008af568:154-164`, `255-315`).
11. **Pauser stops only itself.** It still runs collision/trail with zero
    displacement (`00897ea8:2326-2332`).
12. **Continuous mana costs use a single-precision cost constant** but double
    `dt` and `mana` with an extended-precision product (`0x897fac-0x897fbe`);
    the earlier claim that the subtraction ran in `float` was a decompiler
    artifact. Flat costs are plain doubles.
13. **Sound gates for infernal/thicker/erector are global**, not per worm
    (`0x8b0054`, `0x89d758`, globals `0x92d15c/0x92d174/0x92d168`). Two worms
    using the same job can suppress each other's sound. The gate is a
    two-state machine, so spaced presses alternate (see *Sound gate*).
14. **Job 9's slot scan does not wrap**, but `free > 15` guarantees 16 free
    slots among the 65; job 20 only looks at the first 24 slots and ignores
    24..64 (`00897ea8:636-645`, `1660-1670`).
15. **Job 14's `+0x90` gate is a reused fireball flag** and is always 0 for an
    erector, so it does not act as a cooldown (`00897ea8:1401-1406`).

### GLScene property mapping (resolved from `GLFireFX.pas`)

The `TGLFireFXManager` constructor in `00893574_FUN_00893574.c` writes the same
field offsets as the GLScene class declaration, so the game's writes map to
named properties:

| Offset | Property | Constructor default | Infernal value |
|---|---|---:|---:|
| `+0x4c` | `ParticleSize` | 1.0 | **7.0** |
| `+0x50` | `FireDensity` | 1.0 | 1.0 |
| `+0x58` | `FireCrown` | 0.0 | 0.0 |
| `+0x68` | `InnerColor` | yellow | (1,1,0,1) |
| `+0x6c` | `OuterColor` | orange | A (1,0,0,1) red / B (0,1,0,1) green |
| `+0x70` | `FireBurst` | 0.0 | **8.0** |
| `+0x74` | `FireRadius` | 1.0 | **5.0** |
| `+0x78` | `Disabled` | 0 | 1 hidden, 0 shown |

`FUN_00893814(manager, 0x30)` then sets **`MaxParticles = 48`** (the
constructor default is 256). Unchanged defaults: `ParticleLife=3`,
`ParticleInterval=0.1`, `UseInterval=true`, `NoZWrite=true`,
`FireDir=(0,0.5,0)`, `InitialDir=(0,1,0)`. `FireEvaporation=0.86` is stored
but `CalcFire` never reads it. `Reference` (`+0x7c`) is never assigned, so the
particles live in the owner's local space (see "Attachment").

#### Particle algorithm (all from the decompilation)

The GLScene unit is linked into the EXE, so nothing here is guessed:

* `Progress` `FUN_00893880`: if not paused and `ParticleInterval > 0`, call
  `CalcFire(dt = (|FireBurst| + 1) * frameDelta)`. With `FireBurst = 8` the
  fire therefore runs at **9× real time**.
* `CalcFire` `FUN_0089391c`, per step:
  1. for each particle: `TTL -= dt`; if `TTL > 0`: `speed += FireDir * dt`,
     then `pos += speed * dt`; otherwise swap in the last particle and shrink.
  2. unless `Disabled`: `IntervalDelta += dt / ParticleInterval`; when it is
     `> 1`, emit **one** particle (`UseInterval` ends the repeat loop; none if
     `count >= MaxParticles`) and keep `Frac(IntervalDelta)`. At 60 fps that is
     one particle per frame.
  3. new particle: `p = ((r*2-1)*FireRadius, (r*2-1)*FireRadius,
     (r*2-1)*FireRadius + FireCrown)` rotated about **Y** by `2π·r`
     (`FUN_00860744`; `0x893b4c` is an 80-bit π), `speed = InitialDir`,
     `Alpha = FireDensity`, `TTL = LifeLength = (0.5 + 0.5·r) * ParticleLife`.
* `Disabled` only stops step 2: live particles keep ageing and being drawn, so
  a released flame burns out for ≈0.3 s real time where it was.
* `TGLBFireFX.Render` `FUN_00893fe4`: depth test only, no depth write,
  `glBlendFunc(SRC_ALPHA, ONE)`; each particle is a `GL_TRIANGLE_FAN`
  (`FUN_00893b5c`): centre vertex with colour `InnerColor` and alpha
  `Alpha * TTL / LifeLength²`, then seven rim vertices (a hexagon scaled by
  `ParticleSize`, camera right/up axes) with `OuterColor` and **alpha 0**.

##### Attachment

`TGLBFireFX` effects are added to the two sprite objects `+0x1214` / `+0x1218`
(`00895d90:319-336`), whose positions the per-frame block moves to
`head + 10·(cos, sin)(A or B)`. Because `Reference` is nil, particles are
emitted at the owner's local origin and drawn in the owner's matrix: the whole
cloud moves with its flame and does not leave a trail. The sprite is only
repositioned while the infernal is firing, so after release the remaining
particles burn out at the last position. GLScene's Y axis is up, so particles
rise on screen.

Port: `game/src/firefx.rs` (algorithm, unit-tested) and `App::draw_fire`
(additive triangle fans through a macroquad material). The hexagon's exact
vertex order is the one detail taken from GLScene's source rather than the
decompile (the decompiled fan has the same 1 + 7 vertex layout).

## Open questions

* **Branch first-frame survival** (settled, `05_playfield_and_worms.md` "Original
  branch survival analysis"). Branches are created in the job switch, then
  moved and probed in the same update. Probes 2-5 ignore the worm's own colour
  and only the +3 px look-ahead reacts to it; the look-ahead of every seeded
  branch lands about 2.5 px beside the parent's trail, so branches survive
  unless they spawn out of bounds or on another colour.
* **`+0xefd` meaning.** Job 11 sets it to 1. `FUN_008b42cc` treats `0` as a
  25-frame launch/arming animation path and non-zero as the flight path
  (`008b42cc:1421-1540`). The exact design intent is not named.
* **Exact atomic fuse timing.** The code increments `+0xef8` in a loop while
  the accumulated timer exceeds `12.0/base_speed`; a long frame can skip
  several increments. A live capture is needed to confirm the visible
  countdown at non-50 speeds.
* **Why multiplier b0 is `H+60`.** The code is unambiguous; whether this is a
  deliberate fan-out or an off-by-one design is unknown.
* **Infernal second-manager visibility.** Only `[+0x120c].+0x78` gates the
  per-frame block. All current writers set both managers together, but the
  second manager's byte is not tested (`00897ea8:1951-1952`).
* **Virus sim details** (movement, collision, expiry, what `+0xc40` states
  mean) are in `FUN_008b42cc` and belong to `07_weapons_and_effects.md`.

## Implementation checklist per job

| Job | Trigger | Per-frame effect | Cost | Cooldown / gate | Lifetime | Visuals | Sounds |
|---:|---|---|---:|---|---|---|---|
| 1 traveller | press; held re-arms `+0x59` | ghost through any map cell while `fire && mana>1`; still paints trail | 50/s | mana; ghost ends at `mana<=1` | while held | none | `traveller.mp3` on press if mana>1 |
| 2 speeder | press; held re-arms | `speed *= 2` if `mana>1` | 35/s | mana | while held | none | `speeder.mp3` on press if mana>1 |
| 3 stopper | press; held re-applies stop | zero other worms' speed/left/right via `+0x72/+0x71`; team-aware | 70/s | mana | while held | none | `pause.mp3` on press if mana>1 |
| 4 warper | press; held re-arms | warp each out-of-bounds axis to 605/2 or 405/2 | 50/s | mana; no death while `fire && mana>1` | while held | none | `teleport.mp3` per axis warp |
| 5 reverser | press edge only | swap anchor angle/pos with previous head; head stays | 10 flat | mana>=1 after subtract | one frame | trail jump | `reverser.mp3` |
| 6 killer | press edge only | launch fireball from `prev+7*dir(H)` | 20 flat | `+0x90==0`; mana | until `+0x90` cleared | `shot` 16×16 | `fireball.mp3` |
| 7 laser | press edge only | show 4 beams at ±9 around `prev+16/+56` | 20 flat | `+0x1d0==0`; mana | until `+0x1d0` cleared | `laserh`/`laserv` | `laser.mp3` |
| 8 multiplier | press edge only | create 5 branches (b0 H+60, b1 H-60, b2 H+120, b3 H-120 at head-5; b4 tail once) | 40 flat | any branch active blocks; mana | until branches die/promote | none | `multiplier.mp3` |
| 9 infester | press edge only | spawn 16 viruses on a 24 px circle every 22.5° | 80 flat | free>15 among 65; mana | virus lifetime in 07 | `virus1` sprites | `viruses.mp3` |
| 10 repeller | press; held re-arms | push other worms' prev and branches by `dx*1000*dt/d²` | 20/s | mana>1; other not stopped | while held | none | `repeller.mp3` on press if mana>1 |
| 11 rocket | press edge only | launch rocket from `prev+5*dir(H)`, target nearest other head/branch | 40 flat | `+0xefc==0`; mana | until rocket resolves (07) | `rocket1` 24×24 | `rocket.mp3` |
| 12 atomic | press edge only | place target at head; arm fuse 200; blink; detonate | 40 flat | `+0xf20==0`; mana | ~1.2 s arm + ~2.5 s explosion at speed 50 | `target` 48×48, `atomic0xx` 128×192 | `atomicalarm.mp3`, `atomovka.mp3` |
| 13 reproducer | press edge only | create 4 wing branches at ±25/50 px around H±90, angle H; b4 tail once | 40 flat | any branch active blocks; mana | until branches die/promote | none | `multiplier.mp3` |
| 14 erector | press edge only | erase own trail; draw 3-cell wall anchor→head | 20 flat | `+0x90==0` (always); mana | wall permanent | map cells | `erekcia.mp3` with 0.3 s global debounce |
| 15 teleporter | press edge only | teleport to random 30..577/30..377, angle 0..359; clear radius 40 | 40 flat | `+0x90==0`; mana | reticle 50/speed s | `tele00..23` 24×48 | `teleport.mp3` |
| 16 shooter | press edge only | 7 shots, first immediate then every 11.5/speed | 40 flat | no burst and no bullet; mana | burst ~1.38 s at speed 50; bullets 07 | `tripple` 10×10 | `gulomet.mp3` |
| 17 infernal | press edge; held re-arms | two managers visible; A +=300°/s, B -=300°/s; flames at head+10 dir; 9×9 clear; kill radius 6 | 40/s | mana>1; visibility; press resets angles | while held and mana>1 | `TGLFireFXManager` + two sprites | `infernal.mp3` on press, 0.3 s global debounce |
| 18 thicker | press edge; held re-arms | grow R at 10/s to 16, shrink to 1; disc R behind head | 10/s | mana>1; `+0x1240` | body while R>1 | map cells | `thick.mp3` on press, 0.3 s global debounce |
| 19 pauser | press; held re-arms | zero own speed/left/right | 5/s | mana>1 | while held | none | none |
| 20 virus controller | press edge only | 24 viruses on 32 px circle every 15°, or toggle `+0xed5` | 80 batch / 40 toggle | free==24 for batch, otherwise any; mana | virus lifetime in 07 | `virus1` sprites | `viruses.mp3` on batch only |

## Port impact

The job logic lives in `game/src/sim/jobs.rs` and the branch/shared update in
`game/src/sim/worm.rs`. Behaviours in this document that need an explicit
decision or correction are:

* Job 8's b0 angle (`H+60`, not `H`) and the one-time b4 rule.
* Job 9/20 slot ranges (65 vs first 24), spawn counts (16 vs 24), angles
  (22.5° vs 15°) and radii (24 vs 32 px).
* Job 10 cost is 20/s (4 s from full), not 40/s.
* Job 12 self-damage, radius-50 disc, blink/fuse frame reuse.
* Job 14 wall rasteriser and global sound debounce.
* Job 15 reticle timing (`50/base_speed`, 24 fps frames).
* Job 16 burst count/timing and the pre-burst "no bullet alive" check.
* Job 17 must be two rotating flame sprites/particle managers at
  `head + 10*dir(angle)`, not a cone; the clear rectangle is 9×9 and the kill
  radius is 6. The `-320/-240` values are scene-centering offsets, not map
  offsets.
* Job 18 y-scan asymmetry and 1..16 radius clamp.
* Continuous mana cost: one fused multiply-add (see *Mana model*).

Any deliberate divergence (for example, ignoring a branch's own trail) must be
recorded in `15_deviations.md`; it is not part of the original behaviour.

### Status 2026-11-28 (updated after the parity review)

All bullets above are implemented in the current port except job 15's
animated `tele00..23` reticle (the port still draws a 0.5 s cyan ring), and
the per-worm interleaving of job and movement (see `15_deviations.md`).

The job switch now runs before movement, so job effects use the
start-of-frame head and may activate on the death frame. The stopper mana
gate, per-virus `Random(200)`, 65 virus slots, rocket-owner exclusion,
infernal/thicker press latches, all-branch cutting, the erector y-major brush
and the job activation sounds are in `game/src/sim/jobs.rs`,
`game/src/sim/entities.rs`, `game/src/sim/worm.rs` and
`game/src/sim/mod.rs`.

## Legacy-matching complexity

Parts of the port that are more involved than a plain reimplementation
because they reproduce original behaviour:

| Where | What is complicated | Forced by | Simpler equivalent? |
|---|---|---|---|
| `jobs.rs` `SoundGate` | two-state arm/disarm gate shared by all worms | `DAT_0092d15c/168/174` machine (`008af568:396-450`, `00897ea8:1433-1443`) | A plain "at least 0.3 s since the last sound" plays on every spaced press; the original skips every other one. No exact simpler form. |
| `jobs.rs` `update` / `press_latches` | edge latches (sound, infernal show, thicker grow) split from the held-key switch, and run on pre-cost mana | the original splits `FUN_008af568` (input) from `FUN_00897ea8` (case switch) | Folding them together would change which frames play sounds at the mana floor. |
| `Worm::drain` | fused multiply-add | x87 extended product in `0x897fac` | Plain `mana - rate*dt` differs by one ulp only. |
| `jobs.rs` `draw_wall` | linear-index stamps, exact-head interpolation, rounded endpoint span | `FUN_00897528` | A Bresenham line differs by pixels and does not wrap at `x == 0`. |
| `jobs.rs` `apply_thicker` | asymmetric y bound, radius starting at 1 | `00897ea8:2230-2318` | Symmetric bounds paint one row less. |
| `jobs.rs` `update(.., global_dt)` | two deltas: clamped for costs, raw for infernal angle and thicker radius | `00897ea8:1953-1962`, `2231-2246` use `DAT_008c8a44` | Using one delta only differs on frames longer than 0.1 s. |
| `Worm::auto_press` | CPU presses fire inside the collision code and pays the cost mid-update | `FUN_00897c84` called from `00897ea8:2508,2646,2717,...` | None: the cost and the survival test must interleave. |
| `jobs.rs` repeller | pushes through `dx*1000*dt/(d*d)` with `d = sqrt(..)` and no zero guard | `00897ea8:893-1030` | `dist_sq` directly is equal up to one ulp; NaN at `d == 0` is intentional. |
