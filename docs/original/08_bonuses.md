# Bonuses

Source: `analysis/decomp/decomp2/008a1894_FUN_008a1894.c`,
`008a1028_FUN_008a1028.c`, `008a0df4_FUN_008a0df4.c`,
`0089f610_FUN_0089f610.c`, `008ba554_FUN_008ba554.c`, caller
`008a60e0_FUN_008a60e0.c`, constants via `analysis/tools/pe.py`.

## Overview

The bonus system is **twelve independent per-player slots**, not a global
bonus list. Each slot owns:

* a state byte `0..10`,
* a bonus type byte `0..10`,
* a double timer,
* an X/Y integer position,
* a 96x192 “beam” sprite,
* a 16x16 “icon” sprite,
* a double timestamp used only by the icon animation.

`FUN_008a60e0` (game state 1) updates every slot from 0 through
`DAT_0092d100` once per frame:

```c
// 008a60e0_FUN_008a60e0.c:913
if (-1 < (int)DAT_0092d100) {
  local_28 = DAT_0092d100 + 1;
  ...
// 008a60e0_FUN_008a60e0.c:959
uVar3 = FUN_008a1894((undefined4 *)(&DAT_00908de8 + uVar3 * 8),pbVar9,pcVar18,piVar17,
                     piVar7,puVar14,(uint *)uVar20,(double *)((ulonglong)uVar20 >> 0x20));
```

`DAT_0092d100` is set at round start to `activePlayers - 1`:

```c
// 008a60e0_FUN_008a60e0.c:509
iVar6 = FUN_008b9bd4();
uVar3 = iVar6 - 1;
...
DAT_0092d100 = uVar3;
```

Therefore **at most one bonus per active player** can exist, up to 12. The
slots are fixed for the round; a dead player's slot is still updated because
the count is captured at round start. Slots are **not owned**: every slot's
pickup test scans all twelve worm slots, so any alive worm can pick any box.
Since slots are interchangeable, the port runs slots `0..activePlayers` too
(not "the slot of each active player"), which also keeps the RNG draw order
identical when the active players are not the first ones.

The only internal gate is `DAT_0090855c` (documented as the “bonuses ON/OFF”
setting; it is toggled by menu item id 700 at
`008a60e0_FUN_008a60e0.c:2199..2206`):

```c
// 008a1894_FUN_008a1894.c:62
if (DAT_0090855c != '\0') {
  switch(*param_2) {
```

## Data layout

### Bonus slot arrays (all 12 entries, independent of the 13th worm)

| Address | Type | Count | Meaning | Parameter in `FUN_008a1894` |
|---|---|---|---|---|
| `0x908d88` | pointer | 12 | beam sprite 96x192 | `param_5` |
| `0x908db8` | pointer | 12 | icon sprite 16x16 | `param_4` |
| `0x908de8` | f64 | 12 | icon-reveal timestamp | `param_1` |
| `0x908e48` | u8 | 12 | state `0..10` | `param_2` |
| `0x908e54` | u8 | 12 | bonus type `0..10` | `param_3` |
| `0x908e60` | f64 | 12 | state timer (seconds) | `param_8` |
| `0x908ec0` | i32 | 12 | bonus X, the logical pickup centre | `param_7` |
| `0x908ef0` | i32 | 12 | bonus Y, the logical pickup centre | `param_6` |

The call site passes them in exactly that order
(`008a60e0_FUN_008a60e0.c:921..960`). Do not read `0x908e60` as X or
`0x908ec0` as Y: `0x908e60` is the double timer, `0x908ec0` is X,
`0x908ef0` is Y. The spawn code proves the mapping:

```c
// 008a1894_FUN_008a1894.c:123
iVar2 = FUN_0080317c(0x224);
uVar3 = iVar2 + 0x1e;
...
*param_7 = uVar3;                 // X
iVar2 = FUN_0080317c(0x15c);
uVar3 = iVar2 + 0x1e;
...
*param_6 = uVar3;                 // Y
```

### Worm fields used by bonuses

| Offset | Type | Meaning |
|---|---|---|
| `+4` | u8 | alive/active flag |
| `+0x30` | f64 | head X |
| `+0x38` | f64 | head Y |
| `+0x40` | f64 | head angle, degrees |
| `+0x48` | u8 | player index (self test) |
| `+0x68` | f64 | mana |
| `+0x200+j` | u8 | body segment `j` active, `j=0..4` |
| `+0x208+j*8` | f64 | body segment `j` X |
| `+0x230+j*8` | f64 | body segment `j` Y |
| `+0x258+j*8` | f64 | body segment `j` angle, degrees (bomb placement) |
| `+0xf28` | u8 | speed bonus active |
| `+0xf30` | f64 | speed bonus start time |
| `+0xf38` | f64 | speed multiplier (`2.0` or `0.5`) |
| `+0x1250` | u8 | anti-virus flag |
| `+0x1251` | u8 | anti-rocket flag |

### Globals

| Address | Type | Meaning |
|---|---|---|
| `0x8c8a44` | f64 | frame `dt` = current time − previous time |
| `0x8c8a4c/0x8c8a50` | f64 | current time (two 32-bit halves) |
| `0x905368` | f64 | current global speed, px/s |
| `0x92d100` | i32 | active players − 1 |
| `0x92d394` | i32 | anti-rocket spawn/pickup counter |
| `0x92d398` | i32 | anti-virus spawn/pickup counter |
| `0x92d39c` | i32 | special cap = `activePlayers / 2` |
| `0x92cf94` | i32 | `0` = deathmatch, `1` = team game |
| `0x9084d7 + 12*i` | u8 | team id for worm `i` (config record stride 12) |

`dt` is produced once per frame in `FUN_00896c10`:

```c
// 00896c10_FUN_00896c10.c:25
DAT_008c8a4c = *(undefined4 *)(iVar1 + 0x68);
DAT_008c8a50 = *(undefined4 *)(iVar1 + 0x6c);
_DAT_008c8a44 = *(double *)(iVar1 + 0x68) - (double)CONCAT44(_DAT_008c8a40,_DAT_008c8a3c);
```

## Exact algorithm

### Reading the decompiler

Two helpers are easy to misread:

* `FUN_00802b54` is **not a RNG**. It is the x87 `FISTP` of whatever is on
  ST0; it returns a 64-bit integer rounded to nearest, **ties to even**
  (`0x802b54: fistpll`, default control word). Exact halves occur at real
  speeds: at speed 40, `1500/40 = 37.5` and `2500/40 = 62.5` give 38 and 62.
* `FUN_0080317c(n)` is the only RNG. It advances a 32-bit LCG and returns
  `floor(n * seed / 2^32)`:

```c
// 0080317c_FUN_0080317c.c:6
DAT_008c2008 = DAT_008c2008 * 0x8088405 + 1;
return (int)((ulonglong)param_1 * (ulonglong)DAT_008c2008 >> 0x20);
```

Thus `Random(n)` gives `0 .. n-1`.

* `FUN_008057f8(x,4,0)` is a signed 64-bit **remainder**
  (`FUN_0080577c`; `x % 4`). It is not `Random(4)`.

Every random draw in the bonus subsystem:

| Call | Where | Range |
|---|---|---|
| `Random(11)` | state 1, type | `0..10` |
| `Random(548)`, `Random(348)` | state 1, X/Y | `0..547`, `0..347` |
| `Random(9)` | state 1, special re-roll | `0..8` |
| `Random(round(1500/speed))` | state 0 timer | `0..round(1500/speed)-1` |
| `Random(round(2500/speed))` | state 2/3 → 4 timer | `0..round(2500/speed)-1` |
| none | `FUN_008a1028` icon animation | deterministic modulo 4 |

### State 0 — idle / arm cooldown

```c
// 008a1894_FUN_008a1894.c:64
case 0:
  *param_2 = 1;
  uVar3 = FUN_00802b54();
  local_24 = FUN_0080317c(uVar3);
  *param_8 = (double)(_DAT_008a2310 / (float)_DAT_00905368 +
                     (float)(int)local_24 / _DAT_008a230c);
  break;
```

The C hides the FISTP operand. The binary is:

```
0x8a190f  flds  0x8a2308        ; 1500.0
0x8a1915  fdivl 0x905368        ; / speed
0x8a191b  call  0x802b54        ; FISTP -> eax = round(1500/speed)
0x8a1920  call  0x80317c        ; Random(round(1500/speed))
```

`_DAT_008a2310` is `0.0`, so the actual formula is:

```
timer = Random( round(1500.0 / speed) ) / 10.0
state = 1
```

At speed 50 this is **0.0–2.9 s**, not 30–33 s. (The old `ai_and_data.md`
claim that `1500/speed` is a fixed base is wrong; the old `global_sim.md`
claim that the 1500 constant is unused is also wrong.) Since every round reset
puts the slots in state 0, the first bonus of a round can appear within
0–2.9 s at speed 50.

### State 1 — spawn

```c
// 008a1894_FUN_008a1894.c:71
case 1:
  *param_8 = *param_8 - _DAT_008c8a44;
  if (*param_8 < (double)_DAT_008a2310) {
    *param_2 = 2;
    *(undefined4 *)param_8 = 0;
    *(undefined4 *)((int)param_8 + 4) = 0;
    uVar3 = FUN_0080317c(0xb);
    ...
    *local_8 = (char)uVar3;
```

`*local_8` is the type byte, so the type roll is `Random(11) = 0..10`.

Then the special counters are handled **after the type has already been
incremented**:

```c
// 008a1894_FUN_008a1894.c:83
cVar1 = *local_8 + -9;
if (cVar1 == '\0') {
  DAT_0092d394 = DAT_0092d394 + 1;
  uVar3 = DAT_0092d394 + _DAT_0092d398;
  if (DAT_0092d39c <= (int)uVar3) {
    uVar3 = FUN_0080317c(9);
    *local_8 = (char)uVar3;
  }
}
else {
  cVar1 = *local_8 + -10;
  if (cVar1 == '\0') {
    _DAT_0092d398 = _DAT_0092d398 + 1;
    uVar3 = DAT_0092d394 + _DAT_0092d398;
    if (DAT_0092d39c <= (int)uVar3) {
      uVar3 = FUN_0080317c(9);
      *local_8 = (char)uVar3;
    }
  }
}
```

Consequences:

* `DAT_0092d39c = activePlayers / 2` (floor; `008a60e0:498..502`).
* A type-9/10 roll increments its counter **before** the cap test.
* If `counterAR + counterAV >= cap`, the type is replaced by
  `Random(9) = 0..8`; **the increment is not rolled back**.
* At 2–3 players the cap is 1, so the first anti-bonus roll is immediately
  re-rolled to 0–8 and the leaked counter can prevent later anti-bonuses.
* At 4 players the cap is 2: the first anti-bonus may spawn, the second is
  re-rolled and leaks a count.

Spawn coordinates:

```c
// 008a1894_FUN_008a1894.c:123
iVar2 = FUN_0080317c(0x224);       // 548
uVar3 = iVar2 + 0x1e;              // +30
*param_7 = uVar3;                  // X = 30..577

iVar2 = FUN_0080317c(0x15c);       // 348
uVar3 = iVar2 + 0x1e;              // +30
*param_6 = uVar3;                  // Y = 30..377
```

No wall/overlap check is done.

Sprite placement in the same state:

```c
// 008a1894_FUN_008a1894.c:148
FUN_0086cdb8(*(int **)(*param_5 + 0x44),0,uVar6,(int)(float)(int)uVar4);  // beam X
...
// 008a1894_FUN_008a1894.c:166
FUN_0086cdb8(*(int **)(*param_5 + 0x44),1,uVar6,(int)(float)(int)uVar3);  // beam Y
FUN_0087783c(*(int *)(*param_5 + 0x90),(uint *)&DAT_008a231c);            // "00"
(**(code **)(*(int *)*param_5 + 0x3c))((int *)*param_5,1);                // beam visible
...
// 008a1894_FUN_008a1894.c:178
FUN_0086cdb8(*(int **)(*param_4 + 0x44),0,uVar6,(int)(float)(int)uVar3);  // icon X
...
// 008a1894_FUN_008a1894.c:194
FUN_0086cdb8(*(int **)(*param_4 + 0x44),1,uVar6,(int)(float)(int)uVar4);  // icon Y
FUN_008a0df4();                                                          // base icon material
FUN_008c0674((uint *)"bonus.mp3");
```

The X/Y expressions are `X+0x10-1 = X+15`, `Y+0x10+0x28+1 = Y+57` for the
beam and `X+16`, `Y+56` for the icon.

The spawn sound is called with `beam.position.x - 16.0` on the x87 stack
(`008a1894:197`). `FUN_008c0674` converts that to a clamped pan value
(`x - 100`, clamp `-100..100`; `008c0674_FUN_008c0674.c:20..42`).

`FUN_008a0df4` sets the icon's base material (first frame) for the rolled
type; it does not change visibility.

### State 2 — beam only, icon still hidden

```c
// 008a1894_FUN_008a1894.c:201
case 2:
  *param_8 = *param_8 + _DAT_008c8a44;
  local_18 = FUN_00802b54();
  ...
  if ((*(char *)(*param_4 + 100) == '\0') && (0x48 < (int)local_18)) {
    (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,1);
    *local_14 = 3;
    *local_10 = DAT_008c8a4c;
    local_10[1] = DAT_008c8a50;
  }
  if ((int)local_18 < 0x90) {
    FUN_00803598((int)local_18 / 3,(char *)local_124);
    ...
    FUN_0087783c(*(int *)(*param_5 + 0x90),local_20);
  }
  else {
    uVar3 = FUN_00802b54();
    local_24 = FUN_0080317c(uVar3);
    *param_8 = (double)(_DAT_008a234c / (float)_DAT_00905368 +
                       (float)(int)local_24 / _DAT_008a230c);
    *local_14 = 4;
    (**(code **)(*(int *)*param_5 + 0x3c))((int *)*param_5,0);
  }
```

The hidden FISTP operand is `timer * 100.0` (`0x8a1ba0: fld timer; fmuls
0x8a2338=100.0; fistp`), so:

```
n = round(timer * 100.0)          // centiseconds
```

* If the icon's cached visibility byte at `icon+0x64` is zero **and**
  `n > 72`, the icon is made visible, the slot records
  `now` in `0x908de8`, and the state becomes 3. The byte is the cached
  “visible” flag: the visibility setter at the icon's vtable `+0x3c` is
  `0x87eb88` and begins `cmp 0x64(%esi),%dl; mov %dl,0x64(%esi)`
  (`0087eb88`), so the test is exactly “icon currently hidden”.
* While `n < 144`, the beam material is `zpad2(trunc(n / 3))`, i.e.
  `"00"` .. `"47"`.
* When `n >= 144`, the beam is hidden and the state becomes 4.

The state-4 timer comes from the hidden FISTP operand `2500 / speed`
(`0x8a1c5a: flds 0x8a2348=2500; fdivl speed; fistp`), then:

```
timer = 750.0 / speed + Random( round(2500.0 / speed) ) / 10.0
```

At speed 50 this is **15.0–19.9 s**. This confirms the old long-visible
claim for the state-4 countdown itself.

The *continuous icon-visible window* is slightly longer than that countdown,
because the icon is already visible during the tail of the beam phase:

```
icon becomes visible at n > 72           ≈ 0.72–0.73 s after spawn
beam phase ends at   n >= 144            ≈ 1.44 s after spawn
icon stays visible through state 4       += 15.0–19.9 s at speed 50
continuous visible ≈ (1.44 - 0.73) + 15.0..19.9 = 15.71..20.61 s
```

After state 4 there are six blink phases of `20/speed`; the slot finally
returns to state 0 at approximately
`1.44 + L + 6*(20/speed)` = **18.84–23.74 s** after spawn at speed 50
(with `L = 15.0..19.9`).

### State 3 — beam + visible icon

State 3 is the same as state 2, except that it calls the icon animation every
frame and it no longer has the icon-reveal test:

```c
// 008a1894_FUN_008a1894.c:231
case 3:
  *param_8 = *param_8 + _DAT_008c8a44;
  local_18 = FUN_00802b54();
  ...
  FUN_008a1028();
  if ((int)local_18 < 0x90) {
    ... // same beam material zpad2(n/3)
  }
  else {
    ... // same 750/speed + Random(round(2500/speed))/10
    *local_14 = 4;
    (**(code **)(*(int *)*param_5 + 0x3c))((int *)*param_5,0);
  }
```

Icon visibility begins at `n > 72`, i.e. roughly 0.72–0.73 s after spawn.

### States 4..10 — long visible then six blink phases

Every state decrements the timer, animates the icon, and on `< 0` moves to the
next state and sets `timer = 20.0 / speed`:

```c
// 008a1894_FUN_008a1894.c:256
case 4:
  *param_8 = *param_8 - _DAT_008c8a44;
  FUN_008a1028();
  if (*param_8 < (double)_DAT_008a2310) {
    *local_14 = 5;
    *param_8 = (double)(_DAT_008a2350 / (float)_DAT_00905368);
    (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,0);
  }
  break;
```

| State | Duration | Icon visibility set on expiry | State on expiry |
|---|---|---:|---:|
| 4 | `750/speed + Random(round(2500/speed))/10` | hidden | 5 |
| 5 | `20/speed` | visible | 6 |
| 6 | `20/speed` | hidden | 7 |
| 7 | `20/speed` | visible | 8 |
| 8 | `20/speed` | hidden | 9 |
| 9 | `20/speed` | visible | 10 |
| 10 | `20/speed` | hidden | 0 |

On state 10 expiry the matching anti-bonus counter is decremented:

```c
// 008a1894_FUN_008a1894.c:317
cVar1 = *local_8 + -9;
if (cVar1 == '\0') {
  DAT_0092d394 = DAT_0092d394 + -1;
}
else {
  cVar1 = *local_8 + -10;
  if ((cVar1 == '\0') && (...)) {
    _DAT_0092d398 = _DAT_0092d398 + -1;
  }
}
```

At speed 50 one blink phase is `20/50 = 0.4 s`; at speed 15 it is `1.333 s`;
at speed 150 it is `0.133 s`.

### Pickup test

The pickup test runs only when the state has already left 2 and is still
below 10, i.e. **states 3..9**:

```c
// 008a1894_FUN_008a1894.c:334
if ((2 < *local_14) && (*local_14 < 10)) {
```

Therefore:

| Visibility | Pickable |
|---|---|
| hidden (states 0,1,2) | no |
| beam-only, icon hidden (state 2) | no |
| icon visible (states 3,4,6,8) | yes |
| icon hidden (states 5,7,9) | **yes** |
| icon visible (state 10) | **no** |

The test box is asymmetric and exclusive on both edges:

```c
// 008a1894_FUN_008a1894.c:352
if ((float10)*(double *)((&DAT_00905370)[uVar4] + 0x30) < fVar9) {   // headX < X+7
...
if (fVar9 < (float10)*(double *)((&DAT_00905370)[uVar3] + 0x30)) {   // X-9 < headX
...
if ((float10)*(double *)((&DAT_00905370)[uVar3] + 0x38) < fVar9) {   // headY < Y+9
...
if (fVar9 < (float10)*(double *)((&DAT_00905370)[uVar3] + 0x38)) {   // Y-7 < headY
```

So a point `(px,py)` is inside when:

```
X - 9 < px < X + 7
Y - 7 < py < Y + 9
```

The head is tested first. If it hits, both sprites are hidden, state becomes
0, the collector part byte (`param_4-5`) is set to `0xFF`, and
`FUN_0089f610` is called. Then all five body segments are tested with the same
box; a segment hit passes the segment index `0..4` instead of `0xFF`.

Important original quirk: there is **no `break` after a pickup**. After a
head hit the code still runs the segment loop, and after one worm it still
tests the remaining worms. Multiple worms (and the same worm's head plus
segments) can therefore receive the same bonus in the same frame if they
overlap the box. The state was captured before the loop; setting it to 0
inside the loop does not stop the loop.

### `FUN_008a1028` — icon frame animation

This is **deterministic time-based animation, not `Random(4)`**. It reads the
slot's icon-reveal timestamp (`0x908de8`, stored in state 2 when the icon is
shown), computes the difference from “now”, multiplies by 4.0, rounds, and
takes the remainder modulo 4:

```
0x8a1030  fldl   0x8c8a4c      ; now
0x8a103c  fsubl  (timestamp)   ; now - iconRevealTime
0x8a103e  fmuls  0x8a166c      ; * 4.0
0x8a1044  call   0x802b54      ; FISTP -> round(...)
0x8a1049  call   0x8057f8      ; ... % 4
```

```c
// 008a1028_FUN_008a1028.c:19
uVar1 = FUN_00802b54();
uVar1 = FUN_008057f8(uVar1,extraout_EDX,extraout_ECX,uVar3,uVar4);
...
switch(**(undefined1 **)(in_stack_00000004 + -4)) {
```

So:

```
frame = round((now - iconRevealTime) * 4.0) mod 4
```

`FISTP` rounds to nearest-even, so each material lasts about
0.25 s and the frame rate is exactly **4 changes per second**, independent of
the render frame rate. Because the frame number is monotone time, the icon
does not flicker randomly; it plays the 4-frame cycle in order.

`FUN_008a1028` is called in states **3,4,5,6,7,8,9,10** — including the blink
states where the icon is hidden — but not in states 0,1,2. The icon-reveal
timestamp is written only once, at the state 2→3 transition, and is never
updated by the blink transitions, so the phase continues smoothly through the
hidden blink states.

### Complete icon material cycle

`FUN_008a0df4` sets the base material at spawn; `FUN_008a1028` selects one of
four frames while the slot is in states 3..10.

| Type | Base / frame 0 | Frame 1 | Frame 2 | Frame 3 |
|---:|---|---|---|---|
| 0 cherry | `cherry1` | `cherry2` | `cherry1` | `cherry2` |
| 1 fireball | `fire1` | `fire2` | `fire1` | `fire3` |
| 2 bomb | `bomb1` | `bomb2` | `bomb1` | `bomb3` |
| 3 heart | `heart1` | `heart2` | `heart1` | `heart2` |
| 4 poison | `poison1` | `poison2` | `poison1` | `poison2` |
| 5 speed up | `b_up_1` | `b_up_2` | `b_up_1` | `b_up_2` |
| 6 slow down | `b_down_1` | `b_down_2` | `b_down_1` | `b_down_2` |
| 7 digger | `b_digger_1` | `b_digger_2` | `b_digger_3` | `b_digger_2` |
| 8 xonix | `b_xonix_1` | `b_xonix_2` | `b_xonix_3` | `b_xonix_4` |
| 9 anti-rocket | `b_no_rocket_1` | `b_no_rocket_2` | `b_no_rocket_3` | `b_no_rocket_2` |
| 10 anti-virus | `b_no_virus_1` | `b_no_virus_2` | `b_no_virus_3` | `b_no_virus_2` |

Base materials are selected by `FUN_008a0df4`:

```c
// 008a0df4_FUN_008a0df4.c:8
switch(**(undefined1 **)(in_stack_00000004 + -4)) {
case 0: FUN_0087783c(...,(uint *)"cherry1"); return;
case 1: FUN_0087783c(...,(uint *)"fire1"); return;
...
```

No other code changes the icon material. When the icon is hidden (pickup,
blink off, state 10 expiry, round reset) the last material stays assigned; the
next spawn's `FUN_008a0df4` sets frame 0 again.

**Icon appearance.** The icon BMPs are 16×16 24-bit tiles with a solid
coloured 1-px border and a black interior. They are not transparent cut-outs:
a live original capture (`/tmp/wm/orig12_game.png`) shows the bordered squares
over the beam. Do not colour-key the border colour — several icons reuse that
colour inside the art (for example the red tractor body in `b_digger_1`), so a
key erases part of the icon. The 4 Hz frame cycle supplies the animation.

### Beam material animation

The beam uses its own numeric material names, unrelated to the icon:

* spawn: `"00"` (`008a1894:167`; also set at sprite creation in `008ba554`);
* states 2 and 3, while `n < 144`: `zpad2(trunc(n / 3))` = `"00"` .. `"47"`
  (`008a1894:213..220` and `238..245`);
* when `n >= 144`: the beam is hidden and is not changed again until the next
  spawn.

`zpad2` is built from `IntToStr(n / 3)`, then a literal `"0"` is prepended if
the string is shorter than two characters (`FUN_00804c40` with
`DAT_008a2344 = "0"`).

The material library is bound by `FUN_008777fc(sprite+0x90,
DAT_008c87b4+0x330)`; the loader associates the name `glmlmyst` with that
library at `008a60e0:3352`. The shipped textures are
`assets/original/gfx/myst00.bmp` … `myst47.bmp`, each **48x96**, drawn by the
**96x192** beam sprite (twice native size). They are 24-bit BMPs with a black
`(0,0,0)` background and a coloured core; the bonus code itself sets only the
material name.

### `FUN_0089f610` — applying a bonus

The switch uses the type byte and the collector-part byte from the caller's
frame. `param_4 + -4` is the type pointer; `param_4 + -5` is the part byte
(`0xFF` = head, `0..4` = body segment).

#### Type 0 — cherry

```c
// 0089f610_FUN_0089f610.c:209
fVar9 = (float10)*(double *)((&DAT_00905370)[uVar4] + 0x68) + (float10)_DAT_008a0ca8;
...
*(double *)((&DAT_00905370)[uVar4] + 0x68) = (double)fVar9;
...
FUN_008c0674((uint *)"ceresna.mp3");
```

Mana `+40.0` (`0x8a0ca8`). Only the picker. No clamp. Sound `ceresna.mp3`.

#### Type 1 — fireball

```c
// 0089f610_FUN_0089f610.c:221
iVar3 = FUN_008b9bd4();
if (1 < iVar3) {
  local_c = 0;
  do {
    ...
    if (*(byte *)((&DAT_00905370)[uVar4] + 0x48) != param_1) {
      if (*(char *)((&DAT_00905370)[uVar4] + 4) != '\0') {
        if (DAT_0092cf94 == 0) {
LAB_0089f764:
          FUN_008949d8(DAT_0092d0d4,0,0,0,0,0,0,(uint *)0x0,0);
```

* Only if the active-player count is `> 1`.
* Skip the picker (`worm+0x48 == param_1`).
* In deathmatch (`DAT_0092cf94 == 0`) target every other alive worm.
* In team mode (`DAT_0092cf94 == 1`) skip same-team worms: the compared byte
  is at effective address `DAT_009084d7 + 12*wormIndex` (the decompiled
  `[uVar*4]` with `uVar = index*3`).
* For each eligible target it creates **one fireball aimed at the target's
  head**, then one more for **each active body segment `0..4`** of that
  target. So the count per target is `1 + activeSegments`.
* Source point:
  * collector was the head (`param_4-5 == 0xFF`): picker head `+0x30/+0x38`;
  * collector was body segment `j`: picker segment `j` `+0x208+j*8` /
    `+0x230+j*8`.
* Projectile sprite position is source `+ (16, 56)`; direction is the
  normalized vector from source to the target part.
* Fireball sprite: 16x16, material `fire_ball`, visible 1, owner
  `worm+0x50 = param_1`, start time `now`, frame `0`.
* `fireball.mp3` is played inside the per-target head-fireball block, throttled
  to one sound per 0.3 s by `DAT_0092d150` (armed at round start,
  `008a60e0:513`) and `_DAT_0092d154` (`0x8a0cf0 = 0.3`; not reset per round).
  Hence the sound plays only if the pickup creates at least one fireball, and
  a second fireball pickup within 0.3 s is silent. No other code uses the flag.
* The direction is `(target - source) / distance` with no zero guard: a zero
  distance gives NaN (x87 `0/0`), reproduced by the port.
* The sprite position is stored as a float32 (`fstp dword` before
  `FUN_0086cdb8`); the decompiler's `(int)` cast is wrong
  (`0x89f7d8-0x89f801`).

#### Type 2 — bomb attack

```c
// 0089f610_FUN_0089f610.c:916
FUN_008c0674((uint *)"bombeaten.mp3");
iVar3 = FUN_008b9bd4();
if (1 < iVar3) {
  ...
  if (*(byte *)((&DAT_00905370)[uVar4] + 0x48) != param_1) {
    if (*(char *)((&DAT_00905370)[uVar4] + 4) != '\0') {
      if (DAT_0092cf94 == 0) {
LAB_008a03dd:
        FUN_008949d8(DAT_0092d0d8,0,0,0,0,0,0,(uint *)0x0,0);
```

* `bombeaten.mp3` plays once at entry, even if there is only one player.
* Same target filter as type 1: skip self; deathmatch = all other alive worms;
  team mode = different team only.
* For each target: one bomb for the head, then one for each active segment.
* Placement, per target part:

```
bombPos = partPos + (16, 56) + 100.0 * (cos(angleRad), sin(angleRad))
angleRad = (pi * angleDeg) / 180.0
```

  Head uses `worm+0x40`; body segment `j` uses `worm+0x258+j*8`.
  The `100.0` factor is `_DAT_0092d124 * _DAT_00905368`, where
  `_DAT_0092d124 = 100.0 / speed` (set in `008be488`), so the speed cancels.
* Bomb sprite: 48x48, material `s_bomb_1`, visible 1, start time `now`,
  animation frame `0`, entity mode/state `+0x68 = 0`. No owner is set.
* Head-vs-body pickup has **no effect** on bombs.

#### Type 3 — heart

```c
// 0089f610_FUN_0089f610.c:1109
fVar9 = (float10)*(double *)((&DAT_00905370)[uVar4] + 0x68) + (float10)_DAT_008a0d3c;
...
FUN_008c0674((uint *)"srdce.mp3");
```

Mana `+80.0` (`0x8a0d3c`). Only the picker. No clamp. `srdce.mp3`.

#### Type 4 — poison

```c
// 0089f610_FUN_0089f610.c:1125
fVar9 = (float10)*(double *)((&DAT_00905370)[uVar4] + 0x68) - (float10)_DAT_008a0d3c;
...
if (*(double *)((&DAT_00905370)[uVar4] + 0x68) < (double)_DAT_008a0d54) {
  ... *(undefined4 *)(iVar3 + 0x68) = 0;
      *(undefined4 *)(iVar3 + 0x6c) = 0x3ff00000;
}
...
FUN_008c0674((uint *)"poison.mp3");
```

Mana `-80.0`; if the **result** is `< 1.0` (`0x8a0d54 = 1.0`, not 0), mana
is set to exactly `1.0` (the two dwords written are `0` and `0x3ff00000`).
Only the picker. `poison.mp3`.

#### Type 5 — speed up

```c
// 0089f610_FUN_0089f610.c:1154
*(undefined1 *)((&DAT_00905370)[uVar4] + 0xf28) = 1;
...
*(undefined4 *)(iVar3 + 0xf30) = DAT_008c8a4c;
*(undefined4 *)(iVar3 + 0xf34) = DAT_008c8a50;
...
*(undefined4 *)(iVar3 + 0xf38) = 0;
*(undefined4 *)(iVar3 + 0xf3c) = 0x40000000;    // double 2.0
FUN_008c0674((uint *)"faster.mp3");
```

Sets `+0xf28 = 1`, start time `now`, multiplier `2.0`. Only the picker.
`faster.mp3`.

#### Type 6 — slow down

Same fields, multiplier `0.5` (high dword `0x3fe00000`). `slower.mp3`.

The 5-second duration is checked in the worm update, after the multiplier was
applied (so the frame that expires it still moves with the multiplier), and it
is a fixed **5.0 s** with a strict compare (`5.0 < now - start`), not scaled by
speed. The port expires it in `BonusSystem::tick_speed_bonuses`, after the
worms have moved:

```c
// 00897ea8_FUN_00897ea8.c:331
if ((*(char *)(param_1 + 0xf28) != '\0') &&
   (*(double *)(param_1 + 0x60) = *(double *)(param_1 + 0x60) * *(double *)(param_1 + 0xf38),
   (double)_DAT_0089d578 <
   (double)CONCAT44(DAT_008c8a50,DAT_008c8a4c) - *(double *)(param_1 + 0xf30))) {
  *(undefined1 *)(param_1 + 0xf28) = 0;
}
```

`_DAT_0089d578 = 5.0` (`0x89d578`, f32). A new speed bonus overwrites the
start time and multiplier; there is no stacking.

#### Type 7 — digger

```c
// 0089f610_FUN_0089f610.c:1204
FUN_008949d8(DAT_0092d0dc,0,0,0,0,0,0,(uint *)0x0,0);
FUN_0086cdb8(...,0,...,-0x3ee00000);          // -10.0
iVar3 = FUN_0080317c(0x198);
uVar4 = iVar3 + 0x10;
...
uVar2 = uVar4 + 0x28;                          // Random(408) + 56
...
FUN_00888cbc(...,30.0);
FUN_00888ce4(...,30.0);
FUN_0087783c(...,(uint *)"digger1");
...
*(uint *)(*(int *)(DAT_0092d0dc + 8) + 0x50) = param_1;
FUN_008c0674((uint *)"digger.mp3");
```

* Spawns at sprite `x = -10.0`, `y = Random(408) + 56` (`0..407 + 56`). In
  entity space (`sprite = entity + (16, 56)`) that is `x = -26`
  (`DIGGER_SPAWN_X`), `y = Random(408)`.
* Sprite 30x30, material `digger1`, visible 1, owner = picker.
* No team filter.
* `digger.mp3`.

#### Type 8 — xonix

```c
// 0089f610_FUN_0089f610.c:1241
FUN_008949d8(DAT_0092d0e0,0,0,0,0,0,0,(uint *)0x0,0);
FUN_0086cdb8(...,0,...,0);                     // x = 0.0
iVar3 = FUN_0080317c(0x198);
FUN_0086cdb8(...,1,...,(int)(float)iVar3);     // y = Random(408)
FUN_00888cbc(...,16.0);
FUN_00888ce4(...,16.0);
(**(code **)(*piVar1 + 0x3c))(piVar1,0);       // hidden
FUN_008c0674((uint *)"xonix.mp3");
```

* Spawns at sprite `x = 0.0`, `y = Random(408)`; the xonix pass uses sprite
  coordinates as map coordinates, so these are also the port's values.
* Sprite 16x16, left hidden at spawn, no material assignment here.
* No team filter, no owner.
* `xonix.mp3`.

#### Type 9 — anti-rocket

```c
// 0089f610_FUN_0089f610.c:1259
*(undefined1 *)(uVar4 + 0x1251) = 1;
DAT_0092d394 = DAT_0092d394 + 1;
...
FUN_008c0674((uint *)"rocket.mp3");
```

Picker only: sets `+0x1251 = 1` and increments the anti-rocket counter
**again** (it was already incremented at spawn). The flag is checked later by
rocket collision code. No effect on enemies or teammates. `rocket.mp3`.

#### Type 10 — anti-virus

```c
// 0089f610_FUN_0089f610.c:1276
*(undefined1 *)(uVar4 + 0x1250) = 1;
_DAT_0092d398 = _DAT_0092d398 + 1;
...
FUN_008c0674((uint *)"viruses.mp3");
```

Picker only: sets `+0x1250 = 1` and increments the anti-virus counter.
`viruses.mp3`.

Because a pickup sets the slot state to 0 directly, the natural state-10
decrement never runs: a picked anti-bonus permanently consumes its counter
for the rest of the round.

### Type/sound/effect summary

| Type | Name | Pickup sound | Target filter |
|---:|---|---|---|
| 0 | cherry | `ceresna.mp3` | picker only |
| 1 | fireball | `fireball.mp3` (0.3 s throttle) | all other alive worms; team mode skips same team |
| 2 | bomb | `bombeaten.mp3` (once) | all other alive worms; team mode skips same team |
| 3 | heart | `srdce.mp3` | picker only |
| 4 | poison | `poison.mp3` | picker only |
| 5 | speed up | `faster.mp3` | picker only |
| 6 | slow down | `slower.mp3` | picker only |
| 7 | digger | `digger.mp3` | no team filter; owner set |
| 8 | xonix | `xonix.mp3` | no team filter; no owner |
| 9 | anti-rocket | `rocket.mp3` | picker only |
| 10 | anti-virus | `viruses.mp3` | picker only |

Spawn sound: `bonus.mp3`.

## Bonus sprite creation — `FUN_008ba554`

`FUN_008ba554` creates **12 beam sprites and 12 icon sprites** in one loop
(`local_8 = 0..11`). `FUN_008bbfe8` is the HUD/scoreboard builder and does
**not** create bonus sprites; only `008ba554` touches `0x908d88`/`0x908db8`.

Beam, created first:

```c
// 008ba554_FUN_008ba554.c:41
FUN_008777fc(piVar1[0x24],*(undefined4 *)(DAT_008c87b4 + 0x330));
FUN_00888ce4(piVar1,...,192.0);          // height
FUN_00888cbc(piVar1,...,96.0);           // width
FUN_0086cdb8((int *)piVar1[0x11],0,...,0x43a00000);  // x = 320.0
FUN_0086cdb8((int *)piVar1[0x11],1,...,0x43700000);  // y = 240.0
FUN_0087783c(piVar1[0x24],(uint *)&DAT_008ba6f4);    // "00"
(**(code **)(*piVar1 + 0x3c))(piVar1,0);             // hidden
```

Icon, created second:

```c
// 008ba554_FUN_008ba554.c:60
FUN_008777fc(piVar1[0x24],*(undefined4 *)(DAT_008c87b4 + 0x330));
FUN_00888ce4(piVar1,...,16.0);
FUN_00888cbc(piVar1,...,16.0);
FUN_0086cdb8((int *)piVar1[0x11],0,...,0x43a00000);  // x = 320.0
FUN_0086cdb8((int *)piVar1[0x11],1,...,0x43700000);  // y = 240.0
FUN_0087783c(piVar1[0x24],(uint *)"cherry");
(**(code **)(*piVar1 + 0x3c))(piVar1,0);             // hidden
```

Exact sizes and placement:

| Object | Width | Height | Initial material | Initial position | On spawn |
|---|---:|---:|---|---|---|
| beam (`0x908d88`) | 96 | 192 | `"00"` (`0x8ba6f4`) | `(320,240)` | `(X+15, Y+57)`, material `"00"`, visible |
| icon (`0x908db8`) | 16 | 16 | `cherry` (`0x8ba6fc`) | `(320,240)` | `(X+16, Y+56)`, base material, hidden |

`FUN_00888cbc` is width / sprite `+0x98`, `FUN_00888ce4` is height / `+0x9c`
(see `analysis/specs/sprite_sizes.md`, itself marked superseded but consistent
with the call order here). No anchor/pivot property is written anywhere in
these functions.

## Counters, round reset and pause

* `DAT_0092d39c = activePlayers / 2` is computed at round start
  (`008a60e0:495..502`).
* `DAT_0092d394` / `_DAT_0092d398` are zeroed at round start/end by
  `FUN_0089e368`:

```c
// 0089e368_FUN_0089e368.c:144
DAT_0092d394 = 0;
_DAT_0092d398 = 0;
```

`FUN_0089e368` also resets all twelve state bytes to 0 and hides all twelve
beam and icon sprites:

```c
// 0089e368_FUN_0089e368.c:224
(&DAT_00908e48)[uVar2] = 0;
...
// 0089e368_FUN_0089e368.c:233
(**(code **)(**(int **)(&DAT_00908d88 + uVar2 * 4) + 0x3c))
          (*(int **)(&DAT_00908d88 + uVar2 * 4),0);
...
// 0089e368_FUN_0089e368.c:243
(**(code **)(**(int **)(&DAT_00908db8 + uVar2 * 4) + 0x3c))
          (*(int **)(&DAT_00908db8 + uVar2 * 4),0);
```

It is called at round start (`008a60e0:716`) and when the round ends
(`008a60e0:980` and `:987`). It does not reset the type/timer values; state 0
re-arms the timer on the next gameplay frame.

Per-worm anti-bonus flags are cleared by `FUN_008a2354`:

```c
// 008a2354_FUN_008a2354.c:21
*(undefined1 *)((&DAT_00905370)[uVar2] + 0x1251) = 0;
...
*(undefined1 *)((&DAT_00905370)[uVar2] + 0x1250) = 0;
```

`008a60e0:571` calls it for every worm during the round-start reset.

**Pause/round end:** `FUN_008a1894` is called only from the gameplay case
(`008a60e0` state 1). No pause flag is referenced inside the bonus function.
If the game stops calling `FUN_008a60e0` state 1 (menu, countdown, round-over),
the bonus timers simply freeze; on round end `FUN_0089e368` hides the boxes
and resets the states immediately. There is no global “pause” state found in
this code; the only `pauser` in the executable is the job/ability name.

## Constants

All decoded with `analysis/tools/pe.py` against
`/home/fezjo/Games/wurmiemania/WurmieMania.exe`.

| Address | Type | Value | Meaning |
|---|---|---|---|
| `0x8a2308` | f32 | `1500.0` | state-0 Random range numerator |
| `0x8a230c` | f32 | `10.0` | random divisor for all timer formulas |
| `0x8a2310` | f32 | `0.0` | zero base / state-4 comparison |
| `0x8a231c` | char[] | `"00"` | beam material at spawn |
| `0x8a2320` | f32 | `16.0` | subtract from beam X for spawn sound |
| `0x8a232c` | char[] | `"bonus.mp3"` | spawn sound |
| `0x8a2338` | f32 | `100.0` | timer → centiseconds multiplier |
| `0x8a2344` | char[] | `"0"` | zero-pad prefix |
| `0x8a2348` | f32 | `2500.0` | long-visible Random range numerator |
| `0x8a234c` | f32 | `750.0` | long-visible base numerator |
| `0x8a2350` | f32 | `20.0` | blink numerator (`20/speed` seconds) |
| `0x8a166c` | f32 | `4.0` | icon animation steps per second |
| `0x8a0ca8` | f32 | `40.0` | cherry mana |
| `0x8a0cc0` | f32 | `16.0` | projectile X offset |
| `0x8a0cf0` | ext80 | `0.3` | `fireball.mp3` cooldown |
| `0x8a0d14` | ext80 | `3.1415926535897931` | π, degrees → radians |
| `0x8a0d20` | f32 | `180.0` | degrees divisor |
| `0x8a0d24` | f32 | `56.0` | projectile Y offset |
| `0x8a0d3c` | f32 | `80.0` | heart / poison mana amount |
| `0x8a0d54` | f32 | `1.0` | poison clamp threshold |
| `0x89d578` | f32 | `5.0` | speed-bonus duration, seconds |
| `0x8bf54c` | f32 | `100.0` | bomb forward offset numerator; `0x92d124 = 100/speed` |
| `0x8ba6f4` | char[] | `"00"` | beam material at creation |
| `0x8ba6fc` | char[] | `"cherry"` | icon material at creation |

## Original quirks

1. **State 0 is short.** It is `Random(round(1500/speed))/10`, i.e. `0..2.9 s`
   at speed 50, not `Random(round(speed))/10` and not `30..33 s`.
2. **The icon animation is deterministic, not random.** It is
   `round((now - iconRevealTime) * 4) % 4`; there is no RNG in
   `FUN_008a1028`.
3. **The icon is pickable while invisible.** States 5,7,9 have the icon hidden
   but still answer the pickup box; state 10 is visible but not pickable.
4. **One pickup can award multiple times in the same frame.** The pickup
   loops do not break after a hit; overlapping heads/segments/worms all get
   the effect.
5. **Anti-bonus counters leak on a re-roll.** The counter is incremented before
   the cap check and is not rolled back when the type is replaced by
   `Random(9)`. A re-rolled anti-bonus can therefore permanently reduce the
   remaining special-bonus budget.
6. **A picked anti-bonus never decrements.** Pickup sets state 0 directly, so
   the state-10 decrement only applies to boxes that expire naturally.
7. **Poison clamps to 1.0, not 0.** If the post-subtraction mana is `< 1.0`,
   it becomes exactly `1.0`; mana in `[1.0, 80.0)` is kept.
8. **Speed bonuses last a fixed 5.0 s**, independent of the global speed.
9. **The beam is a 96x192 quad over a 48x96 texture.** Native `myst00..47.bmp`
   are 48x96; the sprite is explicitly doubled.
10. **Spawn positions ignore walls and other bonuses.** `X`/`Y` are plain
    `Random(548)+30` / `Random(348)+30`.
11. **Slots equal the round-start player count, not the current alive count.**
    A dead player's slot keeps running.
12. **Beam material names are numeric strings**, `"00"`..`"47"`, not icon
    materials. The beam and icon have separate animation/material systems.
13. **The fireball pickup sound is throttled and target-dependent** (see the
    type-1 section): a pickup with no eligible target is silent.
14. **A zero source-target distance yields a NaN fireball direction.**

## Open questions

* **Default anchor/pivot.** No `Anchor`/pivot property is written in the bonus
  code; GLScene may default to centered sprites. Evidence needed: GLScene
  class source or a live sprite dump.
* **Beam material blending.** The bonus code only assigns the material name.
  Whether `glmlmyst` uses colorkey/alpha/additive blending is not shown in
  these functions. Needed: the material-library loader / `.glml` data.
* **Why are the visual offsets `(X+15,Y+57)` and `(X+16,Y+56)`?** They are
  hardcoded; the logical pickup centre is `(X,Y)`. The coordinate convention
  that produced the `+16,+56` offset is documented elsewhere
  (`09_entities.md`/`10_hud_and_rendering.md`), not by this function.
* **Was multiple-award-per-frame intended?** The code plainly does it, but no
  comment or test confirms intent. It is recorded as a quirk rather than a
  design decision.
* **Is there any global pause path?** None was found in this function. A live
  test (pause key/menu) would confirm whether `FUN_008a60e0` stops being
  called.

## Port notes

The Rust owner is `game/src/sim/bonus.rs` (`BonusSystem::update`) plus the
event handler in `Game::update_effects` (`game/src/sim/mod.rs`) that turns
`BonusEvent`s into entities and sounds.

* Draw order per slot per frame follows the slot index: state-0 range, then at
  spawn type, optional `Random(9)` re-roll, X, Y; at pickup (in hit order)
  digger/xonix `Random(408)`; at the state-2/3 to 4 switch the `Random` for the
  long timer. The bonus fireball spin and other entity draws come later in
  `Game::update_effects`, as in `008a60e0`.
* The spawn sound pan is `beam.x - 16 = X - 1`; the pickup sound pan uses the
  collector's head x (the original passes whatever is on the x87 stack).
* Counters can go negative only through sandbox-forced slots; nothing clamps
  them.

### Legacy-matching complexity

| Where | What is complicated | Forced by | Simpler equivalent |
|---|---|---|---|
| `fistp()` in `bonus.rs` | Ties-to-even rounding for every `Random(round(k/speed))`, `timer*100` and the icon frame | x87 `FISTP`, exact halves at speeds like 40 | None; `f64::round` differs at speed 40 |
| `resolve_special_type` | Counter incremented before the cap test and never rolled back; re-roll `Random(9)` | `008a1894` case 1 | None observable-equivalent |
| `update` pickup block | No break after a hit: every overlapping head/segment of every worm collects, applied in order against already-updated mana/counters | `008a1894` loops | A first-hit-only scan is simpler but changes play (double awards) |
| `apply_kind` anti types | Counter incremented again on pickup, never decremented for picked boxes | `0089f610` cases 9/10 | None |
| `fireball_sound` | Two-variable re-arm (`armed` + `rearm` time), sound only with a target | `0089f610` case 1 | A plain 0.3 s timestamp differs when a pickup has no target or the same frame |
| `Beam`/`BeamWithIcon` merge in `update` | States 2 and 3 share code except the icon reveal test (icon hidden and `n > 72`) | `008a1894` cases 2/3 | Two arms would duplicate the beam logic |
| `icon_reveal_time` | Icon phase anchored once at reveal and continued through hidden blink states | `008a1028` reads `0x908de8` | None |

## Implementation checklist

### Per-slot per-frame state machine

Use the current global `speed` (px/s) and `dt` (seconds).

```
if !bonusesEnabled: return

switch state:
  case 0:
      timer = Random(round(1500.0 / speed)) / 10.0
      state = 1

  case 1:
      timer -= dt
      if timer < 0.0:
          timer = 0.0
          state = 2
          type = Random(11)
          if type == 9:
              antiRocket += 1
              if antiRocket + antiVirus >= cap:
                  type = Random(9)
          else if type == 10:
              antiVirus += 1
              if antiRocket + antiVirus >= cap:
                  type = Random(9)
          X = Random(548) + 30
          Y = Random(348) + 30
          beam.pos = (X + 15, Y + 57)
          beam.material = "00"
          beam.visible = true
          icon.pos = (X + 16, Y + 56)
          icon.material = baseMaterial(type)
          icon.visible = false          // already hidden; do not show here
          play("bonus.mp3", pan(beam.x - 16.0))

  case 2:
      timer += dt
      n = round(timer * 100.0)
      if icon.visibleFlag == false and n > 72:
          icon.visible = true
          iconRevealTime = now
          state = 3
      if n < 144:
          beam.material = zpad2(trunc(n / 3))
      else:
          beam.visible = false
          state = 4
          timer = 750.0 / speed + Random(round(2500.0 / speed)) / 10.0

  case 3:
      timer += dt
      n = round(timer * 100.0)
      icon.material = frameMaterial(type, round((now - iconRevealTime) * 4.0) mod 4)
      if n < 144:
          beam.material = zpad2(trunc(n / 3))
      else:
          beam.visible = false
          state = 4
          timer = 750.0 / speed + Random(round(2500.0 / speed)) / 10.0

  case 4..10:
      timer -= dt
      icon.material = frameMaterial(type, round((now - iconRevealTime) * 4.0) mod 4)
      if timer < 0.0:
          switch state:
            case 4:  state=5;  icon.visible=false; timer=20.0/speed
            case 5:  state=6;  icon.visible=true;  timer=20.0/speed
            case 6:  state=7;  icon.visible=false; timer=20.0/speed
            case 7:  state=8;  icon.visible=true;  timer=20.0/speed
            case 8:  state=9;  icon.visible=false; timer=20.0/speed
            case 9:  state=10; icon.visible=true;  timer=20.0/speed
            case 10: icon.visible=false; state=0
                     if type == 9:  antiRocket -= 1
                     if type == 10: antiVirus -= 1
```

`Random(n)`: `(n * seed) >> 32` of the 32-bit LCG
`seed = seed * 0x8088405 + 1`; result `0..n-1`.
`round` = nearest integer (`FISTP` default), not `floor`.
`zpad2(n)` = decimal `n`, left-padded to two characters with `'0'`.

Speed-bonus expiry, checked in the worm update:

```
if w.speedBonusActive and (now - w.speedBonusStart) > 5.0:
    w.speedBonusActive = false
```

While active, the worm's per-frame speed is computed from the global speed
and then multiplied by `w.speedBonusFactor` (`2.0` or `0.5`).

### Pickup test

Only for `3 <= state <= 9`.

```
for w in 0..11:
    if w.alive:
        if inside(X, Y, w.head.x, w.head.y):
            hide beam; hide icon; state = 0
            apply(w, type, part = 0xFF)
        for j in 0..4:
            if w.segmentActive[j]:
                if inside(X, Y, w.segmentX[j], w.segmentY[j]):
                    hide beam; hide icon; state = 0
                    apply(w, type, part = j)

inside(BX, BY, px, py) =
    (BX - 9 < px) && (px < BX + 7) &&
    (BY - 7 < py) && (py < BY + 9)
```

Do **not** stop after the first hit if reproducing the original; all
overlapping parts/worms are awarded.

### Effect application

```
apply(w, type, part):
  case 0: w.mana += 40.0; sound("ceresna.mp3")
  case 3: w.mana += 80.0; sound("srdce.mp3")
  case 4: w.mana -= 80.0
          if w.mana < 1.0: w.mana = 1.0
          sound("poison.mp3")
  case 5: w.speedBonus = 1; w.speedStart = now; w.speedFactor = 2.0
          sound("faster.mp3")
  case 6: w.speedBonus = 1; w.speedStart = now; w.speedFactor = 0.5
          sound("slower.mp3")
  case 9: w.antiRocket = 1; antiRocketCount += 1; sound("rocket.mp3")
  case 10: w.antiVirus = 1; antiVirusCount += 1; sound("viruses.mp3")
  case 7: spawn digger at (-10.0, Random(408) + 56)
          owner = w; size 30x30; material "digger1"; visible; sound("digger.mp3")
  case 8: spawn xonix at (0.0, Random(408))
          size 16x16; hidden; sound("xonix.mp3")
  case 1: if activePlayers > 1:
              for t in 0..11 where t.alive && t.id != w.id
                           && (teamMode == 0 || team[t] != team[w]):
                  spawnFireball(source = partPoint(w, part), target = t.head)
                  for j in 0..4 where t.segmentActive[j]:
                      spawnFireball(source = partPoint(w, part), target = t.segment[j])
  case 2: sound("bombeaten.mp3") once
          if activePlayers > 1:
              for t in 0..11 with same filter:
                  spawnBomb(target = t.head, angle = t.headAngle)
                  for j in 0..4 where t.segmentActive[j]:
                      spawnBomb(target = t.segment[j], angle = t.segmentAngle[j])
```

`spawnFireball`/`spawnBomb` details: source/target `+ (16,56)` for visual
position; bomb world position adds `100 * (cos(angleRad), sin(angleRad))`;
fireball velocity direction is the normalized `target - source`.

## Symptom diagnosis

### Digger / xonix icons flicker or look random

Original behaviour: the icon frame is **not random**. It is a 4 Hz
time-based loop anchored at the moment the icon first became visible:

```
frame = round((now - iconRevealTime) * 4) % 4
```

The cycles are:

* digger: `b_digger_1 → b_digger_2 → b_digger_3 → b_digger_2`
* xonix: `b_xonix_1 → b_xonix_2 → b_xonix_3 → b_xonix_4`

If a port appears to flicker:

1. It is probably calling `Random(4)` per frame, or choosing a random frame
   per render frame. That would explain exactly the “flicker” symptom; the
   original never does this.
2. It may be resetting the frame when the icon is hidden/shown in states
   5/7/9 or at a blink transition. The original keeps one phase for the whole
   life of the icon.
3. It may be advancing at render-frame rate instead of 4 Hz. The original
   material changes 4 times per second, not 60.
4. It may be showing the wrong frame table (e.g., using only the base
   `b_digger_1`/`b_xonix_1`). The original always uses the 4-entry cycle,
   including the repeated frame 0-at-index-2 pattern for many types.

The original icons therefore look like a smooth, consistent loop because the
frames are near-identical and the cycle is deterministic and time-based, not
because the material is static.

### Beam too dark or black

Original beam facts:

* size 96x192; native texture `myst00.bmp`..`myst47.bmp` is 48x96;
* material library `glmlmyst`, material names `"00"`..`"47"`;
* spawn material is `"00"`, animated every 0.03 s to `floor(n/3)`;
* position `(X+15, Y+57)`;
* the BMPs are 24-bit with a black background and a coloured core;
* the bonus code sets only the material name, not colour, alpha or blending.

A port beam that is too dark/black usually means one of:

1. The `myst` texture is drawn opaque, including its black background. The
   original must rely on the `glmlmyst` material/library transparency
   (colorkey or alpha). Check the material setup, not just the bitmap.
2. The port uses the icon material (e.g. `b_digger_1`) or an untextured
   `"00"` material for the beam instead of `glmlmyst`/`"00"`..`"47"`.
3. The port uses the native 48x96 texture at 48x96 instead of the original
   96x192 quad, or swaps width/height. The original explicitly sets width 96
   and height 192.
4. The port leaves the beam visible after `n >= 144` or displays a leftover
   dark quad; original hides it at the end of the beam phase and only the
   icon remains.
5. The port applies a global darkening/tint to effect sprites; the original
   sets no colour here.

### Other common mismatches

* Bonus appears too late: state 0 must be `Random(round(1500/speed))/10`
  (0..2.9 s at 50), not 30 s.
* Bonus stays visible too long/short: state 4 is
  `750/speed + Random(round(2500/speed))/10` (15.0..19.9 s at 50).
* Bonus disappears during a blink when the player touches it: invisible
  states 5/7/9 are still pickable; only state 10 and states 0..2 are not.
* Too many anti-bonuses: check the cap and the pre-test increment leak.
* Beam and icon timing disagree: beam ends at `n >= 144`; icon appears at
  `n > 72`; both use `n = round(timer*100)` from the same state-2/3 timer.
