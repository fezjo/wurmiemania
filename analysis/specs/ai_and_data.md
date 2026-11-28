> **SUPERSEDED — DO NOT USE AS EVIDENCE (2026-11-27).**
>
> This document was written before the documentation-first rewrite. It contains
> unverified claims and at least one accepted-as-wrong section (menu hover).
> The authoritative, citation-backed reference is now `docs/original/`.
> Keep this file only as a pointer; verify every claim against the decompiled
> code before using it.

# WurmieMania — AI, timers, static tables and settings (port specification)

Scope: exact behaviour of the CPU worm controllers, the per-frame input pipeline, every
AI-related constant, the raw settings file layout, the runtime tables that are populated
from it, job/bonus/colour/team numbering, and a Rust-ready data layout.

All addresses are **virtual addresses (VA)** in `WurmieMania.exe` (image base `0x800000`).
For this binary:

```
file offset = VA - 0x800c00        (valid for .text at 0x801000.. and .data 0x8c2000..0x8c4114)
```

Addresses `>= 0x8c5000` (e.g. `0x908xxx`, `0x92xxxx`) are **BSS**: they are zero-filled at
load time and are written at runtime. The file `wurmiemania.cfg` is the initial image of
`0x9084cc`, so “data tables around 0x9084cc” are not constants in the EXE — they are the
decoded configuration. This is proven by:

* `analysis/decomp/decomp2/008b9ae4_FUN_008b9ae4.c` — reads `wurmiemania.cfg`, then
  `BlockRead` into `&DAT_009084cc`, length `0xa4` (164 bytes).
* `analysis/decomp/decomp2/008b9b5c_FUN_008b9b5c.c` — writes the same 164 bytes back.
* The shipped `wurmiemania.cfg` is exactly 164 bytes.

Decompiler output is under `analysis/decomp/decomp2/`. Line references below are to those
files; function entry addresses are authoritative if lines drift.

---

## 0. Corrections to the assumptions in the task

These matter because they prevent implementing the wrong thing:

1. **`FUN_008a1894` is not an AI controller.** It is the *bonus box / pickup* state machine
   (`bonus.mp3`, states 0..10, random bonus type 0..10, pickup radius tests, 12 slot arrays
   at `0x908d88..0x908f20`). Call site: `008a60e0_FUN_008a60e0.c:959` inside the gameplay
   state; loop count is `DAT_0092d100+1` = number of active worms.
2. **`FUN_008acf24` is not “synthesised key presses”.** It is the **job/ability AI overlay**,
   called once per active CPU worm per frame from `FUN_008af568`
   (`008af568_FUN_008af568.c:143`). Its first block (lines 123..407) is the *only* place where
   IQ0/IQ10 steering differs; the rest is a `switch(job)` that automatically presses the fire
   button for certain jobs.
3. **`FUN_008a5534`, `FUN_008a57a4`, `FUN_008a5a78`, `FUN_008a5ed4` are menu builders**, not
   AI. They create the sub-menus for starting position (`0x2a94..`), score limit
   (`0x2b5c..`), speed (`0x2bc0..`) and team (`12000`, `0x2ee1..`). See §8.10.
4. **There is no “target nearest enemy” steering and no “turn toward/away”.** IQ10 generates
   random plans and keeps the one that survives longest; it avoids trails/projectiles and is
   attracted by bonus boxes (within 6 px of the simulated path). All enemy “reactions” are
   the job-specific fire triggers in §5.
5. **There is no configurable “number of games” field** in the 164-byte cfg. `0x90855f` is
   the show/hide flag for the *game-number HUD*. The only numeric limit is `score_limit`
   → `DAT_0092cf28`; in this build that variable is (mis)used as the post-round countdown
   and the HUD number, while the round itself ends last-worm-standing (see §9.3).

---

## 1. Frame loop and AI call order

The GLCadencer callback is `FUN_00896c10` (`00896c10_FUN_00896c10.c`):

```
DAT_008c8a4c/50  = current scene time (double, seconds)
DAT_008c8a44/48  = frame delta (double, seconds)  = now - previous
FUN_008a60e0(...)          // game state machine; state 1 = gameplay
FUN_008af568(...)          // keyboard/CPU input processing for this frame
... BASS channel upkeep, HUD text ...
```

Gameplay state `DAT_00905354 == 1` (`008a60e0_FUN_008a60e0.c:852`):

1. `FUN_00897ea8(worm, dt)` for every active worm — physics, trail, abilities
   (line 903).
2. `FUN_008b42cc(...)` — effects/shot lists (line 909).
3. Bonus boxes: `FUN_008a1894(...)` for `DAT_0092d100+1` slots (lines 910..965).
4. HUD/audio helpers (`FUN_008bd87c`, `FUN_008bdd54`, `FUN_008be250`, `FUN_008be488`,
   `FUN_008a2734`).

Then, still in the same cadenza tick, `FUN_008af568` runs. Only if
`DAT_00905354 == 1` (`008af568_FUN_008af568.c:118`):

* For each worm with `playerType > 2` (i.e. any CPU, see §2):
  `FUN_008acf24(i, ...)` (`008af568_FUN_008af568.c:142..143`).
* Then, for each active worm, map virtual keys to the real key flags
  (`+0x54/+0x55/+0x59`), lines 168..450.
* Then, for each active worm, first-press job actions (`switch(job)`), lines 452..570.

**Ordering consequence for the port:** the physics update (`FUN_00897ea8`) consumes
`+0x54/+0x55/+0x59` *before* the AI of that frame runs. AI decisions therefore take effect
on the **next** frame. `FUN_008af568` also copies `+0xf40/+0xf41/+0xf42` to
`+0xf43/+0xf44/+0xf45` *before* calling `FUN_008acf24`, so `FUN_008af3f8` (“previous
virtual key”) implements proper edge detection.

---

## 2. Player slots and the IQ encoding

`DAT_00905370 + i*4` (i = 0..12) holds 13 `TCerv` object pointers. **13 objects are
allocated**, but only slots **0..11** are players; slot 12 exists for the menu/demo
and is white. Evidence: allocation loop `i != 0xd` in `00895d90_FUN_00895d90.c:182..335`;
all gameplay loops use `0xc` (12).

`DAT_009084cc + i*12` is the per-worm settings record (`TCervSetup`, 12 bytes):

| off | type | meaning |
|----|------|---------|
| +0 | u8 | player type: 0 invalid/empty, **1 = OFF**, **2 = human**, **3 = CPU IQ0**, **4 = CPU IQ10** |
| +1 | u8 | job code 1..20, **0xff = random** |
| +2..+7 | 6×u8 | reserved, always 0 in shipped cfg and code |
| +8 | u8 | left virtual-key code |
| +9 | u8 | right virtual-key code |
| +10 | u8 | fire virtual-key code |
| +11 | u8 | team 1..4 (cfg uses 1..4) |

Menu writes type 1..4 for item ids `0x2775..0x2778`
(`008a60e0_FUN_008a60e0.c:2554..2615`). Labels:
`008a2b20_FUN_008a2b20.c:206..300` → 1 `"off"`, 2 `"human"`, 3 `"cpuiq0"`, 4 `"cpuiq10"`.

Active test used everywhere: `playerType != 1` (e.g. `008b9bd4_FUN_008b9bd4.c`).
Player index written to `worm+0x48`; `worm+0x4c` is the fixed colour (not from cfg).

Random job resolution at round start (`008a60e0_FUN_008a60e0.c:475..494`):
if `job == 0xff`, `job = Random(20)+1` (Delphi `Random(0x14)` → 0..19).

Team mode: `DAT_0092cf94` = 0 individual, 1 team. It is set by the “single/team game”
menu, not by cfg (`008a60e0_FUN_008a60e0.c:2086`, `:2124`).

---

## 3. IQ0 (`playerType == 3`) — pure random

Implementation: `008acf24_FUN_008acf24.c:123..282`. It does **no sensing at all** (no
enemy checks, no walls, no trails). Two independent timers alternate a steering phase and a
fire phase.

Constants (all four-byte `float`, except time values are seconds after division by speed):

```
0x008a2308 = 1500.0   0x008a2728 = 1000.0   0x008a272c = 100.0   0x008a2730 = 5.0
0x008af240 = 4500.0   0x008af244 = 100.0    0x008af248 = 5.0
0x008af24c = 500.0    0x008af250 = 0.0      0x008af254 = 1000.0
```

Initial values written in `FUN_008a2354` (`008a2354_FUN_008a2354.c:145..210`):

```
turnTimerStart  (+0xf48, double) = now
turnTimerDur    (+0xf50, double) = 5/speed + Random(Round(1000/speed))/100
fireTimerStart  (+0xf58, double) = now
fireTimerDur    (+0xf60, double) = 5/speed + Random(Round(1000/speed))/100
turnPhase       (+0xf68, u8)     = 0
firePhase       (+0xf69, u8)     = 0
```

Steering (`008acf24_FUN_008acf24.c:123..210`):

```
if now > start + duration:
    if turnPhase == 0:
        turnPhase = 1
        if Random(2) == 0:  left  = 1   (+0xf40)
        else:               right = 1   (+0xf41)
        duration = Random(Round(500/speed))/100          // 0 .. (500/speed)/100 s
    else:
        turnPhase = 0
        left = right = 0
        duration = 5/speed + Random(Round(4500/speed))/100
    start = now
```

So at speed 50: a turn burst lasts **0–0.099 s**, then a straight run lasts
**0.10–0.999 s** (mean 0.55 s). At speed 15: 0–0.33 s turn, 0.33–3.33 s straight.
Left/right is 50/50. The two flags are never both set.

Fire (`008acf24_FUN_008acf24.c:211..281`):

```
if now > start + duration:
    if firePhase == 0:
        firePhase = 1; fire = 1          // +0xf42
    else:
        firePhase = 0; fire = 0
    duration = 5/speed + Random(Round(1000/speed))/100   // 0.10 .. 0.29 s at speed 50
    start = now
```

Thus fire is held for one phase and released for one phase, each 0.10–0.29 s at speed 50
(mean 0.195 s, roughly 2.5 toggles/s). At speed 15 each phase is 0.33–1.0 s.
The **initial** duration uses `1000` as well; only the later turn-on phase uses `500`.

IQ0 still runs the shared job overlay below, so a job such as killer/speeder can add
extra fire pulses; but its movement is always the random walk above.

There is **no** reaction to walls/trails/enemies/bonuses. Manual wording confirms:
“Really dummy, pure randomness, unpredictability and response-to-nothing”.

---

## 4. IQ10 (`playerType == 4`) — random-plan selection with collision simulation

Implementation: `008acf24_FUN_008acf24.c:284..478` plus helpers:

* `008ab54c_FUN_008ab54c.c` — 21-entry **fixed maneuver catalog** (index = candidate id)
* `008ac030_FUN_008ac030.c` — random plan generator (200 samples per decision)
* `008ac21c_FUN_008ac21c.c` — simulate a plan, return score/success
* `008acc64_FUN_008acc64.c` — execute one step of the stored plan
* `008aada8_FUN_008aada8.c` — random sampling of a straight ray for job AI
* `008ab090`, `008ab148`, `008aaf5c`, `008ab3ac` — job AI sensing helpers

### 4.1 State machine at `worm+0xfd0`

| value | meaning |
|------|---------|
| 0 | idle → evaluate 21 fixed + 200 random plans, choose best, set state 2 |
| 2 | execute stored plan; validate it each frame; on failure/finish → 0 |
| 3 | timed “busy” state used by jobs 6/16 (killer/shooter); ends after `20/speed` s → 0 |

Planning (`008acf24_FUN_008acf24.c:291..407`):

```
if fd0 == 0:
    DAT_0092d10c/110 = 0          // best score double
    DAT_0092d114 = 0              // bonus-found flag
    DAT_0092d115 = 0              // stop-updating flag
    for k = 0 .. 20:              // 21 fixed maneuvers
        build_fixed_plan(worm, k) // FUN_008ab54c, table in §4.2a
        simulate(worm, 35.0/speed) // sets 0x92d104 score and 0x92d114
        if !stop:
            if score > best || bonus:
                best = score
                copy 16 entries (+0x100 bytes) from +0x10e0 to +0xfe0
                if bonus: stop = 1
    for k = 0 .. 199:             // 200 random plans
        build_random_plan(worm)   // FUN_008ac030, §4.2b
        simulate(worm, 35.0/speed)
        if !stop:
            if score > best || bonus:
                best = score
                copy 16 entries from +0x10e0 to +0xfe0
                if bonus: stop = 1
    copy +0xfe0 .. +0x10e0        // promote best plan
    fd0 = 2
```

Execution/validation (`008acf24_FUN_008acf24.c:408..478`):

```
elif fd0 == 2:
    if !FUN_008acc64(worm):        // plan exhausted or invalid
        fd0 = 0
        turnPhase = 0; left = right = 0
    else:
        if !simulate(worm, 25.0/speed):   // re-validate from now
            fd0 = 0; clear +0xf68,+0xf40,+0xf41
elif fd0 == 3:
    if fd8 + 20.0/speed < now:
        fd0 = 0
```

There is **no fixed decision period**: a new plan is generated when the previous one is
finished, when the per-frame revalidation detects a collision, or when a job forces state 3.
A plan can be up to ~12 s long; in open space it usually runs until the next replan trigger.

Quirk: `+0xfe0` (best-plan buffer) is not cleared when planning starts and `best` starts at
0.0 with a strict `>`. If all 221 candidates score 0 (instant collision), the code promotes
whatever was already in `+0xfe0`. A port should explicitly use an empty plan in that case.

### 4.2a Fixed maneuver catalog (`FUN_008ab54c(worm, k)`, k=0..20)

These 21 plans are deterministic. Directions: 0 = straight, 1 = left, 2 = right.
Durations in seconds; `count` is the number of entries written to `+0x10e0`/`+0x11e0`.

| k | plan | count |
|---|------|------:|
| 0 | *(empty plan)* | 0 |
| 1 | L 0.30 | 1 |
| 2 | R 0.30 | 1 |
| 3 | L 0.50 | 1 |
| 4 | R 0.50 | 1 |
| 5 | S 0.20, L 0.30 | 2 |
| 6 | S 0.20, R 0.30 | 2 |
| 7 | S 0.20, L 0.70 | 2 |
| 8 | S 0.20, R 0.70 | 2 |
| 9 | R 0.30, L 0.70 | 2 |
| 10 | L 0.30, R 0.70 | 2 |
| 11 | S 0.30 | 1 |
| 12 | S 0.50 | 1 |
| 13 | L 0.40 | 1 |
| 14 | R 0.40 | 1 |
| 15 | L 0.80 | 1 |
| 16 | R 0.80 | 1 |
| 17 | L 0.60 | 1 |
| 18 | R 0.60 | 1 |
| 19 | L 0.15 | 1 |
| 20 | R 0.15 | 1 |

The empty plan has score 0 and cannot beat the initial `best = 0` under a strict `>`.
`FUN_008ab54c` writes only these entries; it does not append a terminator.

### 4.2b Random plan generation (`FUN_008ac030(worm)`)

Plan array at `worm+0x10e0`: **16 entries × 16 bytes**:

```
struct PlanEntry { u8 dir; u8 pad[7]; f64 duration; }   // dir 0=straight, 1=left, 2=right
```

`FUN_008ac030`:

```
n = Random(14) + 1                       // 1..14 actions
for i in 0..n-1:
    dir = Random(3)                       // 0,1,2
    if dir == 0: dur = (Random(0x50)+1)/100   // 0.01 .. 0.80 s
    else:        dur = (Random(0x28)+1)/100   // 0.01 .. 0.40 s
    plan[i] = {dir, dur}
plan[n] = {0, 0.8}                        // forced straight terminator, 0.8 s
count (+0x11e0) = n+1
cursor (+0x11e1) = 0
start time (+0x11e8) = now
```

(`008ac030_FUN_008ac030.c`; tail writes `0x9999999a/0x3fe99999` = 0.8 and increments the
count; `0x50`, `0x28`, `100` are decoded floats.)

So each replan costs **21 fixed simulations + 200 random-plan simulations = 221 plan
evaluations**, not 21. If a bonus-reaching plan is found, `0x92d115` prevents replacing it
but the remaining simulations still run (the loop is not aborted).

### 4.3 Simulation and scoring (`FUN_008ac21c`)

State used:

```
x      = worm+0x30 (f64)       y = worm+0x38 (f64)
angle  = worm+0x40 (f64, deg)  speed = worm+0x60 (f64, px/s)
plan   = worm+0x10e0, count = +0x11e0, cursor = +0x11e1, start = +0x11e8
step   = 0.04 s                (x87 80-bit constant at 0x008acc28)
turn   = ±16° per step         (float at 0x008acc0c) → 400°/s, same as the real turn rate
```

Algorithm:

```
t0        = worm.planStartTime (= worm+0x11e8)
target    = param (35/speed for planning, 25/speed for validation)
simTime   = t0
score     = 0
cursor    = worm.planCursor; start = t0
while true:
    if cursor >= count:
        return (simTime - t0 >= target)
    if start + plan[cursor].dur < simTime:
        while start + plan[cursor].dur < simTime:
            start += plan[cursor].dur; cursor++
            if cursor >= count: return (simTime - t0 >= target)
    angle += (dir==1 ? -16 : dir==2 ? +16 : 0)
    x += 0.04 * speed * cos(angle*pi/180)
    y += 0.04 * speed * sin(angle*pi/180)
    simTime += 0.04
    score   += 0.04
    if simTime - t0 > target + 10: return   // hard cap
    bounds: 1 <= x <= 606 and 1 <= y <= 406, else return 0
    grid cell (round(x),round(y)) plus 4 corners
        (x,y),(x+1,y),(x,y+1),(x+1,y+1): if any occupied and elapsed > 0.1 s → return 0
    for every other active worm (skip self):
        if worm+0x1250 == 0:                       // collision-ignore guard A
            for every trail segment 0..0x40:
                if distance(current, segment) < 10.0 → return 0
        if worm+0x1251 == 0:                       // collision-ignore guard B
            if other+0xefd != 0 and distance(current, other) < 40.0 → return 0
    for every projectile in DAT_0092d0dc (skip owner==self):
        if distance < 12.0 → return 0
    for every projectile in DAT_0092d0d8:
        if distance < 24.0 → return 0
    for every projectile in DAT_0092d0d4 (skip owner==self):
        if distance < 12.0 → return 0
    for every active worm with worm+0xf20 != 0:
        if distance < 60.0 → return 0
    for bonus slot s with state in 3..9 and type not in {4,5,6}:
        if distance(current, boxCenter) <= 6.0: bonusFlag = 1
```

At the end, globals:

```
DAT_0092d104/108 = score (double, seconds survived)
DAT_0092d114     = bonusFlag
```

`worm+0x1250` and `worm+0x1251` are set by the anti-virus / anti-rocket pickups
(`0089f610_FUN_0089f610.c:1265` and `:1282`) and selectively disable the corresponding
obstacle checks above.

The outer loop uses `score > best || bonusFlag`, and stops replacing the best once a
bonus-reaching plan has been found (`0x92d115`). So the effective objective is:

1. reach/pass the target time without any collision, then
2. maximize survival time (up to target+10 s), and
3. prefer a plan that comes within 6 px of a bonus box whose type is not 4/5/6
   (poison, speed-up, slow-down are not treated as attractive).

There is **no nearest-enemy term** in the score. Enemy bodies/trails are only obstacles.
A “target” only appears as the bonus-box attraction above.

### 4.4 Plan execution (`FUN_008acc64`)

```
if start + plan[cursor].dur < now:
    do { start += plan[cursor].dur; cursor++ }
    while start + plan[cursor].dur < now && cursor < count
if cursor >= count: return 0
switch plan[cursor].dir:
    0: turnPhase=0; left=0; right=0
    1: turnPhase=1; left=1; right=0
    2: turnPhase=1; left=0; right=1
return 1
```

The real physics then applies the 400°/s turn and `speed` movement (see §7.1). Thus IQ10
steers identically to a human holding the same left/right key, just with a plan.

### 4.5 What IQ10 does **not** do

* It does not shoot on its own. `+0xf42` is only set by the job overlay (§5).
  Consequently IQ10 with job 1 (traveller) or job 4 (warper) **never** uses its ability.
* It does not chase enemies, aim at enemies, or turn toward/away from them.
* It does not avoid its **own** trail, only other worms' trails/bodies.
* It does not pathfind on the cell grid beyond the 4-corner test; it samples random plans.

---

## 5. Shared job/ability AI overlay (`FUN_008acf24`, switch at +0x70)

The switch runs for **both** CPU types after the type-specific block. It only manipulates
the virtual fire flag `+0xf42` (and bookkeeping flags). It never sets left/right. Timers are
`*Start`/`*Dur` pairs storing `now` and `now + duration` (double).

Distance/angle helpers (all ignore same-team worms when `DAT_0092cf94 == 1`, i.e. in team
mode; in individual mode every other active worm is an enemy):

* `FUN_008aaf5c(worm, maxDist, minDist)` → 1 if any enemy distance in `[minDist,maxDist]`.
* `FUN_008ab148(worm, angleTolDeg, maxDist, minDist)` → 1 if any enemy distance in
  `[minDist,maxDist]` **and** the bearing to it differs from the worm heading by at most
  `angleTolDeg` (wrapped to 0..180). Used as a forward fire cone.
* `FUN_008ab090(worm, margin)` → 1 if `x < margin || y < margin || x > 608-margin || y > 408-margin`.
* `FUN_008aada8(worm, maxSteps, minSteps)` → samples the current heading at 1-px steps
  for step counts between the two rounded arguments; returns **1 if all sampled grid cells
  are free and inside**, 0 if any is blocked/outside. (The decompiler drops these two
  double arguments; the assembly call sites show them, e.g. job 5 passes `6.0,3.0`.)
* `FUN_008ab3ac(worm)` → axis-alignment test used by laser shooter (see caveat below).

| job | name | AI trigger (per frame) | fire on-time / notes |
|----:|------|------------------------|----------------------|
| 1 | traveller | none | no auto ability (IQ10 never uses it) |
| 2 | speeder | any enemy distance `< 30.0` | `+0xf42=1`; off after `25/speed` s (0.5 s @50); flag `+0xf6a` |
| 3 | stopper | any enemy has `+0xf80 != 0` (atomic alarm armed) **or** distance `< 20.0` | off after `20/speed` s (0.4 s @50) |
| 4 | warper | none | no auto ability |
| 5 | reverser | if `+0xf42==0`: `FUN_008aada8(worm,6.0,3.0)==0` (path blocked) **or** `FUN_008ab090(worm,3.0)` (near border) | one-frame pulse; next frame clears |
| 6,16 | killer, shooter | if `+0xf81==0` and (`FUN_008aada8(worm,4.0,3.0)==0` **or** forward cone `FUN_008ab148(worm,10.0,48.0,1.0)`) | one-frame pulse; sets `+0xfd0=3` for `20/speed` s |
| 7 | laser_shooter | if `+0xf82==0` and (`FUN_008ab3ac(worm)` or `FUN_008aada8(...)`) | pulse; flag `+0xf82` |
| 8,13 | multiplier, reproducer | none (alternates every frame) | `+0xf42` toggles 1/0 with flag `+0xf83` → one-frame pulse every other frame |
| 9 | virus_infester | if `+0xf81==0`: path blocked, or enemy distance 18..28 | one-frame pulse; flag `+0xf81` cleared next frame |
| 10 | repeller | if `+0xf84==0`: any enemy distance 1..40 | starts a 4-pulse sequence: `+0xf88` count 1→4; pulse durations are `Random(Round(C/speed))/100` with C = 5000, 2000 or 1000 depending on the branch (0–0.99 s / 0–0.39 s / 0–0.19 s at speed 50); start `+0xf90`, dur `+0xf98`; after 4 → clear |
| 11 | rocket_launcher | always | `+0xf42` toggles 1/0 with flag `0xfa0` (4000) every frame |
| 12 | atomic_bomber | if `+0xf42==0`: enemy distance 1..32 **or** path blocked | sets `+0fa8=now`, `+0fb0=150/speed` s (3 s @50), flag `+0xfa1`; `+0xf80` set by the ability itself |
| 14 | erector | if `+0xf42==0` and `+0xfb8==0`: enemy distance 1..20 **or** path blocked | `+0xfc0=now`, `+0xfc8=50/speed` s (1 s @50) |
| 15 | teleporter | same as erector but distance 1..10 | same 50/speed s |
| 17 | infernal (w_infernal) | if `+0xf6a==0`: any enemy distance `< 30.0` **or** path blocked | off after `40/speed` s (0.8 s @50) |
| 18 | thicker (w_thicker) | same as 17 | off after `50/speed` s (1.0 s @50); also sets `+0x1240=1` |
| 19 | pauser | same as 17 | off after `(1.0 + Random(30)/10) * 50/speed` s = 1.0–3.9 s @50 |
| 20 | virus_controller | if `+0xf81==0`: path blocked **or** enemy distance 28..36 | one-frame pulse; flag `+0xf81`; timer `400/speed` s (8 s @50) |

Notes:

* Cases 6/16 use the same 0.4 s `fd0=3` busy state; this interacts with IQ10's plan state
  machine and cancels the current movement plan for those 0.4 s.
* Job 7's decompiled predicate (`FUN_008ab3ac`) is a reconstruction of an axis-alignment
  test: it returns true for a worm in the same row (`|dy| < 5`, `|dx| < 20`) or same column
  at longer range (`|dx| < 5`, `|dy| >= 20`). Verify against the assembly before relying on
  the exact corner cases (`008ab3ac_FUN_008ab3ac.c`).
* The timers `+0xf70/+0xf78` are shared by cases 2/3/17/18/19; `+0xf90/+0xf98` by case 10;
  `+0xfa8/+0xfb0` by case 12; `+0xfc0/+0xfc8` by cases 14/15. They cannot be active at the
  same time because a worm has one job.

The actual ability effects (mana drain, speed x2, pause, shot creation, etc.) live in
`FUN_00897ea8` and are triggered by `+0x59`; the overlay only presses/releases the button.

---

## 6. Key/input generation pipeline

For every active worm, every frame (`008af568_FUN_008af568.c:168..450`):

```
leftHeld  (+0x54) = key('left')  && !key('right')
rightHeld (+0x55) = key('right') && !key('left')
fireHeld  (+0x59) = key('fire')        (after job-specific overrides)
```

`key(k)` is `FUN_008af2a0(worm, k)`:

* **human** (`type==2`): `DXInput_KeyPressed(VK[worm+0x56/57/58])`.
* **CPU** (`type>2`): virtual byte `worm+0xf40/0xf41/0xf42`.

`FUN_008af3f8(worm,k)` returns the previous-frame value:

* human: byte in `DAT_009053a4[VK]` (previous keyboard bitmap).
* CPU: `worm+0xf43/0xf44/0xf45`.

Therefore:

* CPU keys in cfg (`+0x56..+0x58`) are **ignored** for CPU worms.
* If both left and right are true, both are suppressed (no turn).
* “Just pressed” for job first-press actions is `key(k) && !previous(k)`.
* Left decreases the heading angle, right increases it (see §7.1); the two are mutually
  exclusive in this layer.

Job-specific overrides in `FUN_008af568` also force `+0x59=1` for most jobs on first press
and perform side effects (job 3 pauses every other active worm by setting their
`+0x72=1`, `+0x71=self`; job 17 initialises infernal positions; job 18 sets `+0x1240=1`;
job 19 clears `+0x1240` on release; job 12 sets/clears the atomic state). These are shared
by humans and CPUs.

---

## 7. Timers and constants (decoded from EXE bytes)

All `Random(n)` are Delphi `Random`: uniform `0..n-1` using the LCG at `DAT_008c2008`
(see §7.6). `Round` is x87 round-to-nearest-even (`FUN_00802b54` / `FUN_00802b60`).

### 7.1 Global frame/movement

| address | type | value | role |
|---------|------|-------|------|
| `0x008c8a4c/50` | f64 | runtime | current scene time (s) |
| `0x008c8a44/48` | f64 | runtime | frame delta dt (s) |
| `0x0089d56c` | x87 80-bit | 0.1 | if `dt > 0.1`, dt is clamped to `0.01` (`0x3f847ae1/0x47ae147b`) |
| `0x0089d5b0` | x87 80-bit | π | degree→radian numerator |
| `0x0089d5bc` | f64 | 180.0 | degree→radian denominator |
| `0x0089d600` | f64 | 0.0 | angle wrap low |
| `0x0089d7a8` | f64 | 360.0 | angle wrap high |
| `0x0089d7bc` | f64 | 400.0 | turn rate, degrees/s |
| `0x0089d578` | f64 | 5.0 | movement/trail offset constant |
| `0x0089d57c` | f64 | 50.0 | traveller mana/s |
| `0x0089d584` | f64 | 35.0 | speeder mana/s |
| `0x0089d588` | f64 | 2.0 | speeder speed multiplier |
| `0x0089d58c` | f64 | 70.0 | stopper mana/s |
| `0x0089d5ac` | f64 | 20.0 | killer/laser cost per shot |
| `0x0089d5c8` | f64 | 40.0 | multiplier/reproducer cost |
| `0x0089d628` | f64 | 80.0 | virus batch cost |
| `0x0089d580` | f64 | 1.0 | minimum mana (ability disabled below 1) |
| `0x0089d57c` etc. | | | see job table |
| `0x0089d624` | f64 | 25.0 | repeller? timer support |
| `0x0089d5c0` | f64 | 7.0 | internal |
| `0x0089d5c4` | f64 | 16.0 | visual offset |
| `0x0089d5fc` | f64 | 60.0 | internal |
| `0x0089d604` | f64 | 120.0 | internal |
| `0x0089d620` | f64 | 90.0 | internal |
| `0x0089d62c` | f64 | 22.5 | internal |
| `0x0089d630` | f64 | 24.0 | internal |
| `0x0089d634` | f64 | 100.0 | internal |
| `0x0089d638` | x87 | 0.02 | internal |
| `0x0089d644` | f64 | 304.0 | centre X |
| `0x0089d648` | f64 | 204.0 | centre Y |
| `0x0089d700` | f64 | 1000.0 | race/placement time |
| `0x0089d718` | f64 | 300.0 | internal |
| `0x0089d758` | x87 | 0.3 | internal |
| `0x0089d78c` | f64 | 11.5 | internal |
| `0x0089d7a4` | f64 | 32.0 | internal |
| `0x0089d7ac` | f64 | 320.0 | internal |
| `0x0089d7b0` | f64 | 240.0 | internal |
| `0x0089d7b4` | f64 | 4.0 | internal |
| `0x0089d7b8` | f64 | 6.0 | internal |

Worm physics (`FUN_00897ea8`):

```
speed (+0x60) = DAT_00905368                       // game speed, px/s
if speed-bonus active: speed *= 2.0 (+0xf38)
heading (+0x40) -= 400*dt if +0x54, += 400*dt if +0x55
wrap heading into [0,360)
x (+0x30) = previous x (+0x20) + dt*speed*cos(pi*heading/180)
y (+0x38) = previous y (+0x28) + dt*speed*sin(pi*heading/180)
```

Mana starts at 80.0 (`+0x68` double; `0089d998_FUN_0089d998.c:26`).

### 7.2 IQ0 values

Already listed in §3. Summary:

| constant | value | used for |
|----------|-------|----------|
| `0x008a2728` | 1000.0 | initial turn/fire duration random range |
| `0x008a272c` | 100.0 | duration divisor |
| `0x008a2730` | 5.0 | duration base / speed |
| `0x008af24c` | 500.0 | turn-on random range |
| `0x008af250` | 0.0 | turn-on base |
| `0x008af240` | 4500.0 | turn-off random range |
| `0x008af248` | 5.0 | turn-off/fire base / speed |
| `0x008af254` | 1000.0 | fire phase random range |
| `0x008af244` | 100.0 | duration divisor |

Formulas (seconds):

```
initial turn/fire : 5/speed + U[0, round(1000/speed)-1]/100
turn burst        :           U[0, round(500/speed)-1]/100
straight run      : 5/speed + U[0, round(4500/speed)-1]/100
fire on/off       : 5/speed + U[0, round(1000/speed)-1]/100
```

### 7.3 IQ10 values

| address | type | value | role |
|---------|------|-------|------|
| `0x008af258` | float | 35.0 | planning target = 35/speed s |
| `0x008af274` | float | 25.0 | validation target = 25/speed s |
| `0x008acc28` | x87 80-bit | 0.04 | simulation step (s) |
| `0x008acc0c` | float | 16.0 | turn per step (deg) → 400°/s |
| `0x008acc18` | x87 80-bit | π | deg→rad |
| `0x008acc24` | float | 180.0 | deg→rad |
| `0x008acc34` | float | 1.0 | lower world bound |
| `0x008acc38` | float | 606.0 | upper X bound |
| `0x008acc3c` | float | 406.0 | upper Y bound |
| `0x008acc40` | x87 80-bit | 0.1 | obstacle grace time (s) |
| `0x008acc4c` | float | 10.0 | trail clearance |
| `0x008acc50` | float | 40.0 | worm-body/virus clearance |
| `0x008acc54` | float | 12.0 | projectile clearance (lists 0x92d0dc, 0x92d0d4) |
| `0x008acc58` | float | 24.0 | projectile clearance (list 0x92d0d8) |
| `0x008acc5c` | float | 60.0 | atomic-armed worm clearance |
| `0x008acc60` | float | 6.0 | bonus attraction radius |
| `0x008ac218` | float | 100.0 | (plan helper divisor) |
| `0x008ab140` | f64 | 608.0 | world width |
| `0x008ab144` | f64 | 408.0 | world height |

Candidate counts: **21 fixed maneuvers + 200 random plans = 221 simulations per replan**.
Random plan length 1..14 actions plus a 0.8 s straight terminator; fixed plans are 0, 1 or 2
entries and have no terminator.

### 7.4 Job overlay values

| address | float | used by |
|---------|-------|---------|
| `0x008af274` | 25.0 | speeder on-time |
| `0x008af278` | 20.0 | stopper on-time / job 3 |
| `0x008af27c` | 30.0 | proximity radius for jobs 2/17/18/19 |
| `0x008af280` | 5000.0 | repeller pulse random range |
| `0x008af284` | 2000.0 | repeller later-pulse random range |
| `0x008af288` | 150.0 | atomic cooldown (150/speed s) |
| `0x008af28c` | 50.0 | erector/teleporter cooldown (50/speed s); pauser multiplier |
| `0x008af290` | 40.0 | infernal on-time |
| `0x008af294` | 10.0 | pauser random divisor |
| `0x008af298` | 1.0 | pauser random base |
| `0x008af29c` | 400.0 | virus-controller on-time (400/speed s) |
| `0x008affe0` | 1.0 | mana threshold for job first-press sounds |
| `0x008b0054` | 0.3 | anti-bonus sound cooldown |

### 7.5 Job sensing/aim constants

| address | type | value | role |
|---------|------|-------|------|
| `0x008ab3a0` | float | 0.0 | angle wrap low |
| `0x008ab3a4` | f64 | 360.0 | angle wrap high |
| `0x008ab3a8` | float | 180.0 | angle half-turn |
| `0x008ab544` | float | 5.0 | laser alignment tolerance (px) |
| `0x008ab548` | float | 20.0 | laser alignment range (px) |
| `0x008ab140/144` | f64 | 608/408 | border helper |

### 7.6 RNG and Round

`FUN_0080317c(range)` (`0080317c_FUN_0080317c.c`):

```
seed = seed * 0x08088405 + 1                       // uint32, DAT_008c2008
return uint32((uint64(range) * uint64(seed)) >> 32) // 0..range-1
```

`FUN_00802b54` and `FUN_00802b60` both return `Round(ST0)` (x87 current rounding mode,
normally round-to-nearest-even). They are used as inline `Round(x)`; in the decompiled
source their implicit argument is easy to miss.

To reproduce the original sequences in Rust, use a `u32` LCG with the same seed and the
high-multiply; `rand::random_range` will not match.

---

## 8. Static/runtime data tables

### 8.1 `wurmiemania.cfg` — raw 164-byte image of `0x9084cc`

`xxd wurmiemania.cfg`:

```
00000000: 0206 0000 0000 0000 2527 2801 0206 0000  ........
00000010: 0000 0000 515a 4101 01ff 0000 0000 0000  ....QZA.........
00000020: 2527 2802 0106 0000 0000 0000 5145 5702  %'(.........QEW.
00000030: 0106 0000 0000 0000 2124 2302 0106 0000  ........!$#.....
00000040: 0000 0000 3724 6002 0106 0000 0000 0000  ....7$`.........
00000050: 4142 4302 0106 0000 0000 0000 1b2f 2802  ABC........../(.
00000060: 0106 0000 0000 0000 444c 2802 0106 0000  ........DL(.....
00000070: 0000 0000 2124 2302 0106 0000 0000 0000  ....!$#.........
00000080: 515a 4102 0106 0000 0000 0000 2033 2802  QZA......... 3(.
00000090: 0101 0301 0101 0101 0302 0402 0101 0101  ................
000000a0: 0020 2020                                .   
```

Memory image:

```
0x9084cc + 0x00 .. 0x8f : 12 × 12-byte player records   (144 bytes)
0x9084cc + 0x90 .. 0xa3 : global settings                (20 bytes)
```

Global tail bytes (`0x90855c..0x90856f`):

| addr | shipped | meaning |
|------|---------|---------|
| `0x90855c` | 1 | bonuses enabled |
| `0x90855d` | 1 | speed mode: 0 = accelerating, nonzero = constant |
| `0x90855e` | 3 | starting position 0..5 (§10) |
| `0x90855f` | 1 | show game number (0 hide, nonzero show) |
| `0x908560` | 1 | show game time |
| `0x908561` | 1 | show real time |
| `0x908562` | 1 | show score |
| `0x908563` | 1 | positions: 0 = surprise, nonzero = show |
| `0x908564` | 3 | score-limit index 0..5 → 3/10/21/50/100/1000 |
| `0x908565` | 2 | constant-speed index 0..9 → 30..150 |
| `0x908566` | 4 | accelerating “from” speed index |
| `0x908567` | 2 | accelerating “to” speed index |
| `0x908568` | 1 | sounds ON (0 off) |
| `0x908569` | 1 | background effect ON |
| `0x90856a` | 1 | speech ON |
| `0x90856b` | 1 | music ON |
| `0x90856c` | 0 | stereo: 0 = leftright, nonzero = rightleft |
| `0x90856d..0x90856f` | 0x20 | unused padding |

So the shipped defaults are: bonuses ON, **constant** speed 50 px/s (index 2),
starting positions “proportional_random”, score limit 50, all HUD info shown, sounds/bg/
speech/music ON, stereo normal. The “from/to” indices 70/50 are inactive because the speed
mode is constant.

The cfg is read/written raw by `FUN_008b9ae4` / `FUN_008b9b5c`; do not reorder fields.

### 8.2 Player records decoded from the shipped cfg

Format: `<type> <job> 00 00 00 00 00 00 <left> <right> <fire> <team>`

| slot | type | job | left VK | right VK | fire VK | team |
|-----:|------|-----|---------|----------|---------|------|
| 0 | 2 human | 6 killer | 0x25 VK_LEFT | 0x27 VK_RIGHT | 0x28 VK_DOWN | 1 |
| 1 | 2 human | 6 killer | 0x51 'Q' | 0x5A 'Z' | 0x41 'A' | 1 |
| 2 | 1 OFF | 0xFF random | 0x25 | 0x27 | 0x28 | 2 |
| 3 | 1 OFF | 6 | 0x51 | 0x45 | 0x57 | 2 |
| 4 | 1 OFF | 6 | 0x21 | 0x24 | 0x23 | 2 |
| 5 | 1 OFF | 6 | 0x37 | 0x24 | 0x60 | 2 |
| 6 | 1 OFF | 6 | 0x41 | 0x42 | 0x43 | 2 |
| 7 | 1 OFF | 6 | 0x1B | 0x2F | 0x28 | 2 |
| 8 | 1 OFF | 6 | 0x44 | 0x4C | 0x28 | 2 |
| 9 | 1 OFF | 6 | 0x21 | 0x24 | 0x23 | 2 |
| 10 | 1 OFF | 6 | 0x51 | 0x5A | 0x41 | 2 |
| 11 | 1 OFF | 6 | 0x20 | 0x33 | 0x28 | 2 |

VK names: 0x25 Left, 0x27 Right, 0x28 Down, 0x21 PageUp, 0x24 Home, 0x23 End,
0x1B Esc, 0x20 Space, 0x2F Help (VK_HELP), 0x60 NumPad0. `keys.dat` (inside the encrypted
`items.pak`/`dat.pak` RAR) maps these codes to display strings; the RAR is encrypted, so the
codes above are the practical source of truth.

Slots 2..11 are OFF in the shipped file. The 13th allocated `TCerv` (slot index 12) has no
cfg record and is not a player.

### 8.3 Runtime bonus-box arrays (`0x908d88..0x908f20`)

All are 12-slot arrays, independent of the 13th worm:

| base | stride | count | type | use |
|------|--------|-------|------|-----|
| `0x908d88` | 4 | 12 | pointer | box GL object (`param_5`) |
| `0x908db8` | 4 | 12 | pointer | beacon/light GL object (`param_4`) |
| `0x908de8` | 8 | 12 | double | timestamp (state 3) |
| `0x908e48` | 1 | 12 | u8 | state 0..10 |
| `0x908e54` | 1 | 12 | u8 | bonus type 0..10 |
| `0x908e60` | 8 | 12 | double | countdown (s) |
| `0x908ec0` | 4 | 12 | int | box X |
| `0x908ef0` | 4 | 12 | int | box Y |
| `0x908f20` | — | — | int | loading-screen state (not gameplay) |
| `0x908f24` | — | — | int | loading progress counter |
| `0x908f28` | 8 | 0x1000 | ptr | loading material/name strings |

The number of active bonus boxes is `DAT_0092d100 + 1`, where
`DAT_0092d100 = activeWorms - 1` (`008a60e0_FUN_008a60e0.c:509..514`).
Loop call site: `008a60e0_FUN_008a60e0.c:910..965`.

Bonus-box state machine (`008a1894_FUN_008a1894.c`):

| state | code lines | behaviour |
|------|------------|-----------|
| 0 | 64..70 | countdown `1500/speed + Random(Round(1500/speed))/10` (30–33 s @50); → 1 |
| 1 | 71..200 | countdown; on expiry → 2, pick type, random position, show box, `bonus.mp3`, countdown 0 |
| 2 | 201..230 | progress `+= dt`; at >72 (and light off) show the light and state 3; display `floor(progress)/3`; at ≥144 hide the box, state 4, countdown `750/speed + Random(Round(2500/speed))/10` (15–19.9 s @50) |
| 3 | 231..255 | same progress; at ≥144 → state 4 |
| 4 | 256..264 | countdown -= dt; at <0 → 5, 20/speed; the light is hidden on entry |
| 5..9 | 265..309 | alternate light on/off every 20/speed (0.4 s @50), state++ |
| 10 | 310..330 | hide, state 0, decrement the matching anti-bonus counter |
| pickup | 331..480 | if any active worm body is within the box tolerance: award, hide both, state 0; also checks each worm's 5 child slots (`+0x200`, `+0x208`, `+0x230`) |

Spawn coordinates: X = `Random(0x224)+30` (30..577), Y = `Random(0x15c)+30` (30..377).
The GL objects are placed at logical X+15 and Y+57 (decompiled literal offsets); the logical
box centre used by the pickup test is the pair of ints at `0x908ec0/0x908ef0`.

Bonus type selection is `Random(11)` = 0..10. Types 9 (anti-rocket) and 10 (anti-virus) are
re-rolled to 0..8 when `counters >= DAT_0092d39c`, where
`DAT_0092d39c = activeWorms/2` (`008a60e0_FUN_008a60e0.c:498..502`). Counters:
`DAT_0092d394` (anti-rocket), `_DAT_0092d398` (anti-virus). This limits concurrent copies.

Pickup test tolerances: X in `[boxX-9, boxX+7]`, Y in `[boxY-7, boxY+9]` (as decompiled).

### 8.4 Colours (fixed by worm index, `00895d90_FUN_00895d90.c:340..352`)

| index | value written to `+0x4c` | RGB |
|------:|--------------------------|-----|
| 0 | `0x00ff00` | green |
| 1 | `0x0000ff` | blue |
| 2 | `0xff0000` | red |
| 3 | `0xffff00` | yellow |
| 4 | `0x00ffff` | cyan |
| 5 | `0xff00ff` | magenta |
| 6 | `0x80ff00` | chartreuse |
| 7 | `0xff8000` | orange |
| 8 | `0x808080` | grey |
| 9 | `0x0080ff` | azure |
| 10 | `0x8000ff` | violet |
| 11 | `0xff0080` | pink |
| 12 | `0xffffff` | white (13th/menu object) |

The menu text colours (`0x008a2b20_FUN_008a2b20.c:314..325`) use a *different* order:
`c00ff00, cff0000, c0000ff, c00ffff, cffff00, cff00ff, c00ff80, c0080ff, c808080,
cff8000, cff0080, c8000ff`; these are UI swatches, not worm colours.

### 8.5 `TCerv` worm object (size `0x1254`), AI-relevant fields

| offset | type | meaning |
|--------|------|---------|
| `+0x04` | u8 | active (1 = in game) |
| `+0x08/+0x10` | f64 | start X / start Y |
| `+0x18` | f64 | start heading (deg) |
| `+0x20/+0x28` | f64 | previous X / previous Y |
| `+0x30/+0x38` | f64 | current X / current Y |
| `+0x40` | f64 | movement heading (deg) |
| `+0x48` | u8 | worm index 0..11 |
| `+0x4c` | u32 | colour (see §8.4) |
| `+0x54` | u8 | left held |
| `+0x55` | u8 | right held |
| `+0x56/+0x57/+0x58` | u8 | left/right/fire VK codes (human only) |
| `+0x59` | u8 | fire held |
| `+0x60` | f64 | current speed (px/s) |
| `+0x68` | f64 | mana (0..80) |
| `+0x70` | u8 | job code 1..20 |
| `+0x71` | u8 | index of worm that paused this one |
| `+0x72` | u8 | paused by stopper |
| `+0x74` | ptr | worm GL node |
| `+0xa4 + k*4` | ptr[7] | body/segment nodes |
| `+0x168 + k` | u8[7] | segment visible flags |
| `+0x1d0` | u8 | (reset in startup) |
| `+0x1e4` | ptr | extra node |
| `+0x200 + k` | u8[5] | child/wing worm active |
| `+0x208 + k*8` | f64[5] | child X |
| `+0x230 + k*8` | f64[5] | child Y |
| `+0x2d0` | u8 | (reset) |
| `+0x3d8 + s*8` | f64[0x41] | trail segment X |
| `+0x5e0 + s*8` | f64[0x41] | trail segment Y |
| `+0x7e8 + s` | u8[0x41] | trail segment present |
| `+0xee0/+0xee8` | f64 | special position (virus/atomic) |
| `+0xed8` | ptr | special effect node |
| `+0xefc/+0xefd` | u8 | special flags |
| `+0xf20` | u8 | atomic/bomb target flag (IQ10 clearance 60) |
| `+0xf24` | int | player order / turn number |
| `+0xf28` | u8 | speed-bonus active |
| `+0xf30` | f64 | speed-bonus end time |
| `+0xf38` | f64 | speed multiplier (2.0 for speeder/bonus) |
| `+0xf40/+0xf41/+0xf42` | u8 | virtual left/right/fire (CPU) |
| `+0xf43/+0xf44/+0xf45` | u8 | previous virtual left/right/fire |
| `+0xf48/+0xf50` | f64 | IQ0 turn timer start/duration |
| `+0xf58/+0xf60` | f64 | IQ0 fire timer start/duration |
| `+0xf68/+0xf69` | u8 | IQ0 turn/fire phase |
| `+0xf6a` | u8 | job 2/3/17/18/19 latch |
| `+0xf70/+0xf78` | f64 | job 2/3/17/18/19 timer start/duration |
| `+0xf80` | u8 | atomic alarm armed |
| `+0xf81..+0xf84` | u8 | per-job latch flags |
| `+0xf88` | int | repeller pulse counter |
| `+0xf90/+0xf98` | f64 | repeller timer start/duration |
| `+0xfa1` | u8 | atomic cooldown active |
| `+0xfa8/+0xfb0` | f64 | atomic timer start/duration |
| `+0xfb8` | u8 | erector/teleporter cooldown active |
| `+0xfc0/+0xfc8` | f64 | erector/teleporter timer |
| `+0xfd0` | u8 | IQ10 plan state 0/2/3 |
| `+0xfd8` | f64 | job 6/16 busy start time |
| `+0xfe0` | PlanEntry[16] | best-plan snapshot |
| `+0x10e0` | PlanEntry[16] | current/candidate plan |
| `+0x11e0` | u8 | plan entry count |
| `+0x11e1` | u8 | plan cursor |
| `+0x11e8` | f64 | plan start time |
| `+0x11f0` | ptr | overlay/status node |
| `+0x11f4` | u8 | label active |
| `+0x1200` | f64 | label timeout |
| `+0x120c/+0x1210` | ptr | infernal flame nodes |
| `+0x1214/+0x1218` | ptr | infernal parent nodes |
| `+0x1230..+0x123f` | f64[2] | infernal positions |
| `+0x1240` | int | thick flag (0/1) |
| `+0x1248/+0x124c` | f64 | thick geometry scale |
| `+0x1250/+0x1251` | u8 | collision-ignore flags (anti-virus / anti-rocket) |

`PlanEntry = { u8 dir; u8 pad[7]; f64 duration }` (16 bytes).

### 8.6 Jobs (1..20)

Source of names: `008a2b20_FUN_008a2b20.c:190..300` (menu) and `008a60e0_FUN_008a60e0.c`
(menu/winner strings). `0xff` is “random”; 0 is unused.

| code | name | manual cost | AI auto-fire? |
|-----:|------|-------------|----------------|
| 1 | traveller | 50 pts/s | no |
| 2 | speeder | 35 pts/s | yes, radius 30, 0.5 s |
| 3 | stopper | 70 pts/s | yes, radius 20 / atomic alarm |
| 4 | warper | 50 pts/s | no |
| 5 | reverser | 10 pts/switch | yes, blocked/near edge |
| 6 | killer | 20 pts/fireball | yes, forward cone 10°, 1..48 |
| 7 | laser_shooter | 20 pts/laser | yes, axis alignment |
| 8 | multiplier | 40 pts/mult | yes, every other frame |
| 9 | virus_infester | 80 pts/batch | yes, radius 18..28 |
| 10 | repeller | 20 pts/s | yes, 4 pulsed bursts |
| 11 | rocket_launcher | 40 pts/rocket | yes, every other frame |
| 12 | atomic_bomber | 40 pts/bomb | yes, radius 1..32, 3 s |
| 13 | reproducer | 40 pts/repro | yes, every other frame |
| 14 | erector | 20 pts/erection | yes, radius 1..20, 1 s |
| 15 | teleporter | 40 pts/teleport | yes, radius 1..10, 1 s |
| 16 | shooter | 40 pts/volley | yes, same as killer |
| 17 | infernal (`w_infernal`) | 40 pts/s | yes, radius 30, 0.8 s |
| 18 | thicker (`w_thicker`) | 10 pts/s | yes, radius 30, 1 s |
| 19 | pauser | 5 pts/s | yes, radius 30, 1.0–3.9 s @50 |
| 20 | virus_controller | 80 pts/batch + 40/switch | yes, radius 28..36, 8 s @50 |

Mana costs in code: `00897ea8_FUN_00897ea8.c:339..1880` (cases per job); e.g. job 1
subtracts 50/s (`0x89d57c`), job 2 35/s (`0x89d584`), job 3 70/s (`0x89d58c`), job 6/7
20 per shot (`0x89d5ac`), job 8/13 40 (`0x89d5c8`), job 9/20 80 (`0x89d628`). Mana is
clamped at 0 and the ability is disabled below 1.0.

### 8.7 Bonuses (0..10)

Type numbering is confirmed by the sprite selector `008a0df4_FUN_008a0df4.c` and the
effect switch `0089f610_FUN_0089f610.c`.

| code | name | sprite | sound | effect |
|-----:|------|--------|-------|--------|
| 0 | cherry | `cherry1` | `ceresna.mp3` | mana +40 |
| 1 | fireball | `fire1` | `fireball.mp3` | fireball toward every enemy |
| 2 | bomb attack | `bomb1` | `bombeaten.mp3` | bomb in front of every enemy |
| 3 | heart | `heart1` | `srdce.mp3` | mana +80 |
| 4 | poison | `poison1` | `poison.mp3` | mana −80, clamp 0 |
| 5 | speed up | `b_up_1` | `faster.mp3` | speed ×2 for 5 s @50 |
| 6 | slow down | `b_down_1` | `slower.mp3` | speed ×0.5 for 5 s @50 |
| 7 | digger | `b_digger_1` | `digger.mp3` | digger crosses screen |
| 8 | xonix | `b_xonix_1` | `xonix.mp3` | xonix crosses screen |
| 9 | anti-rocket | `b_no_rocket_1` | `rocket.mp3` | immune to rockets this round |
| 10 | anti-virus | `b_no_virus_1` | `viruses.mp3` | immune to viruses this round |

Bonus sprites are 3-frame animations in `items.pak` (`bomb1..3`, `s_bomb_1..3`,
`x_bomb_1..2`); the type index selects the first frame.

### 8.8 Team tables

* Per-worm setup `+11` = team 1..4 (cfg).
* Individual round wins: `DAT_0092cf64 + i*4`, 12 ints.
* Team round wins: `DAT_0092cf98 + t*4`, 4 ints (team-1).
* `DAT_0092cf94` = 0 individual / 1 team.
* Team enumeration/count: `FUN_008b9e20` (count distinct teams among active players),
  `FUN_008b9eec(teamIndex)` (nth team), `FUN_008ba1d0` (active player count),
  `FUN_008ba298` (active player count). AI friend/foe test is simply
  `team[other] == team[self]` in team mode; compare `008aaf5c`/`008ab148`/`008ab3ac`.

### 8.9 Sound files referenced by gameplay code

`antipa38.mod`, `atomicalarm.mp3`, `atomovka.mp3`, `bombeaten.mp3`, `bomb.mp3`,
`bonus.mp3`, `ceresna.mp3`, `crowd.mp3`, `death.mp3`, `digger.mp3`, `erekcia.mp3`,
`faster.mp3`, `fireball.mp3`, `gulomet.mp3`, `infernal.mp3`, `key.mp3`, `laser.mp3`,
`menuclick.mp3`, `multiplier.mp3`, `off.mp3`, `on.mp3`, `pause.mp3`, `poison.mp3`,
`repeller.mp3`, `reverser.mp3`, `rocketboom.mp3`, `rocket.mp3`, `s_1.mp3`, `s_2.mp3`,
`s_3.mp3`, `s_fight.mp3`, `slower.mp3`, `s_neplayers.mp3`, `s_neteams.mp3`,
`speeder.mp3`, `srdce.mp3`, `s_welcome.mp3`, `s_winner.mp3`, `teleport.mp3`,
`thick.mp3`, `traveller.mp3`, `viruses.mp3`, `xonix.mp3`.

Sound gating: `DAT_00908568` (sounds), `0x90856a` (speech), `0x90856b` (music),
`0x90856c` (stereo). BASS calls are in `008c03fc`, `008c0468`, `008c0674`, `008c0718`.

### 8.10 Menu builders / option ids (not AI)

| function | menu | ids |
|----------|------|-----|
| `008a5534` | starting position | 60000 empty, 0x2a94 into_the_middle, 0x2a95 away_from_the_middle, 0x2a96 circle, 0x2a97 proportional_random, 0x2a98 random, 0x2a99 race |
| `008a57a4` | score limit | 0x2b5c “3b”, 0x2b5d “10b”, 0x2b5e “21b”, 0x2b5f “50b”, 0x2b60 “100b”, 0x2b61 “1000b” |
| `008a5a78` | speed | 0x2bc0..0x2bc9 “30b..150b” |
| `008a5ed4` | team | 12000 “1c”, 0x2ee1 “2c”, 0x2ee2 “3c”, 0x2ee3 “4c” |

Menu option state updates are in `008a60e0_FUN_008a60e0.c:2962..3210`:
position→`0x90855e`, score→`0x908564`, constant speed→`0x908565`, from→`0x908566`,
to→`0x908567`, team→`+11` of the selected player record.

---

## 9. Global settings semantics

### 9.1 Speed (`DAT_00905368`, double, px/s)

* Startup default 50.0 (`008a60e0_FUN_008a60e0.c:568`), get-ready state 15.0 (`:994`).
* Speed index→value (`0089f56c`): 0→30, 1→40, 2→50, 3→60, 4→70, 5→80, 6→90, 7→100,
  8→120, 9→150.
* Constant mode (`0x90855d != 0`): `speed = value(0x908565)` every frame.
* Accelerating mode (`0x90855d == 0`): for the first 10 s
  `speed = from + (to-from) * elapsed/10`, then `speed = to`
  (`008a60e0_FUN_008a60e0.c:852..884`, constant `0x8aa8a0 = 10.0`).
* All AI timers use `constant/speed`, so higher speed shortens every decision interval
  and ability duration proportionally.

### 9.2 Starting positions (`0x90855e`)

See §10 for formulas. Values 0..5; default shipped value 3 (proportional_random).

### 9.3 Score limit / game number (`0x908564`)

Index→`DAT_0092cf28` (`008bbfe8_FUN_008bbfe8.c:674..692`):
0→3, 1→10, 2→21, 3→50, 4→100, 5→1000.

`DAT_0092cf28` is then used for three different things (original code quirk):

1. HUD “game number” display (`008ba7b0`, up to 4 digits).
2. Post-round countdown: state 6 decrements it once per frame, then shows the menu
   (`008a60e0_FUN_008a60e0.c:1052..1110`).
3. The match has no separate “number of games” field; rounds end when one player/team
   remains (`FUN_008ba1d0`/`FUN_008ba298 < 2`).

Per-player/per-team round-win counters are `0x92cf64[i]` and `0x92cf98[t]`.

### 9.4 Flags

| global | default | meaning |
|--------|---------|---------|
| `0x90855c` | 1 | bonuses enabled (if 0, `FUN_008a1894` returns immediately) |
| `0x90855d` | 1 | 0 accelerating, nonzero constant |
| `0x90855f` | 1 | show game number |
| `0x908560` | 1 | show game time |
| `0x908561` | 1 | show real time |
| `0x908562` | 1 | show score |
| `0x908563` | 1 (show) | 0 surprise positions, nonzero show |
| `0x908568` | 1 | sounds |
| `0x908569` | 1 | background effect |
| `0x90856a` | 1 | speech |
| `0x90856b` | 1 | music |
| `0x90856c` | 0 | stereo swap (0 = normal left/right) |

---

## 10. Starting-position formulas (`FUN_0089d998`)

Inputs: `n = FUN_008b9bd4()` active worms, `i = worm+0xf24` (0-based order).
All angles are degrees; `cos`/`sin` use `pi*angle/180`.
Radial heading is `atan2(Y-204, X-288) * 180/pi` (note the atan2 reference is
`(288,204)`, not the position centre `(304,204)`; this is what the original passes to
`FUN_0089d7c0`).

| mode | X | Y | heading (+0x40) | notes |
|------|---|---|---------|-------|
| 0 into_the_middle | `304 + 273.6*cos(360*i/n)` | `204 + 183.6*sin(360*i/n)` | `atan2(Y-204, X-288)` | outer ring |
| 1 away_from_the_middle | `304 + 60.8*cos(360*i/n)` | `204 + 40.8*sin(360*i/n)` | `atan2(Y-204, X-288) + 180` | inner ring |
| 2 circle | `304 + 243.2*cos(360*i/n)` | `204 + 163.2*sin(360*i/n)` | `atan2(Y-204, X-288) + 90` | tangential |
| 3 proportional_random | see below | see below | `Random(360)` | see below |
| 4 random | `Random(508)+50` | `Random(308)+50` | `Random(360)` | rejects positions within 100 px of an earlier active worm |
| 5 race | `16.0` | `(i+1)*408/n` | `0` | start line on the left |

Mode 3 exact code:

```
if n == 3: X = (i+1)*608/3;      Y = 204.0
elif n == 2: X = (i+1)*608/2;    Y = 204.0
else:
    cols = round(sqrt(n))
    if n != cols*cols: cols += 1
    X = ((i % cols)+1) * 608 / (cols+1)
    Y = ((i / cols)+1) * 408 / (round(sqrt(n))+1)
heading = Random(360)
```

Constants: `304.0` (`0x89e0b4`), `204.0` (`0x89e0c4`), `273.6` (`0x89e0a8`), `183.6`
(`0x89e0b8`), `60.8` (`0x89e0d0`), `40.8` (`0x89e0dc`), `243.2` (`0x89e0ec`), `163.2`
(`0x89e0f8`), `90` (`0x89e104`), `100` clearance (`0x89e110`), `2` (`0x89e0a4`), π
(`0x89e098`), `180` (`0x89e0e8`).

For modes 0..2 the code stores `radial + offset` into `+0x40`, then at function end adds
`180` to `+0x18` (the stored tail/heading field). Worm starting X/Y are `+0x08/+0x10`;
`+0x20/+0x28` are set equal (previous position); mana `+0x68 = 80.0`.

---

## 11. Rust-ready data layout

### 11.1 Constants / enums

```rust
pub const MAX_PLAYERS: usize = 12;          // playable slots
pub const WORMS_ALLOCATED: usize = 13;      // 13th is menu/demo
pub const MAX_BONUS_SLOTS: usize = 12;
pub const GRID_W: usize = 608;
pub const GRID_H: usize = 408;
pub const GRID_LEN: usize = GRID_W * GRID_H; // 0x3c900
pub const WORLD_CENTER: (f64, f64) = (304.0, 204.0);
pub const TURN_RATE_DEG_PER_S: f64 = 400.0;
pub const MAX_MANA: f64 = 80.0;
pub const PLAN_STEP_S: f64 = 0.04;
pub const PLAN_MAX_ENTRIES: usize = 16;
pub const PLAN_FIXED_CANDIDATES: usize = 21;
pub const PLAN_RANDOM_CANDIDATES: usize = 200;

#[repr(u8)]
pub enum PlayerKind { Empty = 0, Off = 1, Human = 2, CpuIq0 = 3, CpuIq10 = 4 }

#[repr(u8)]
pub enum Job {
    Traveller = 1, Speeder = 2, Stopper = 3, Warper = 4, Reverser = 5,
    Killer = 6, LaserShooter = 7, Multiplier = 8, VirusInfester = 9,
    Repeller = 10, RocketLauncher = 11, AtomicBomber = 12, Reproducer = 13,
    Erector = 14, Teleporter = 15, Shooter = 16, Infernal = 17,
    Thicker = 18, Pauser = 19, VirusController = 20,
}

#[repr(u8)]
pub enum BonusKind {
    Cherry = 0, Fireball = 1, BombAttack = 2, Heart = 3, Poison = 4,
    SpeedUp = 5, SlowDown = 6, Digger = 7, Xonix = 8,
    AntiRocket = 9, AntiVirus = 10,
}

#[derive(Clone, Copy, Default)]
pub struct PlanEntry { pub dir: u8, pub _pad: [u8; 7], pub duration: f64 }

#[derive(Clone, Copy)]
pub struct WormSetup {           // exactly 12 bytes, serialised raw
    pub kind: PlayerKind,        // +0
    pub job: u8,                 // +1 (0xff = random)
    pub reserved: [u8; 6],       // +2..+7
    pub key_left: u8,            // +8
    pub key_right: u8,           // +9
    pub key_fire: u8,            // +10
    pub team: u8,                // +11 (1..4)
}

pub struct Settings {            // 164-byte cfg
    pub players: [WormSetup; MAX_PLAYERS],
    pub bonuses: bool,
    pub constant_speed: bool,
    pub start_position: u8,      // 0..5
    pub show_game_number: bool,
    pub show_game_time: bool,
    pub show_real_time: bool,
    pub show_score: bool,
    pub show_positions: bool,    // false = surprise
    pub score_limit_index: u8,   // 0..5
    pub constant_speed_index: u8,// 0..9
    pub from_speed_index: u8,    // 0..9
    pub to_speed_index: u8,      // 0..9
    pub sounds: bool,
    pub background_effect: bool,
    pub speech: bool,
    pub music: bool,
    pub stereo_swap: bool,
    // cfg bytes 0xa1..0xa3 padding (3 bytes)
}
```

Byte-exact round-trip caveat: `show_positions` is tested as “zero = surprise, nonzero = show”,
so it can legitimately hold values other than 1. Everything else in the shipped file is 0/1;
storing the fields as `u8` is the safest option if a byte-identical cfg is required.

Defaults from the shipped cfg:

```rust
Settings {
    players: [
        WormSetup { kind: Human, job: 6, reserved: [0;6], key_left: 0x25, key_right: 0x27, key_fire: 0x28, team: 1 },
        WormSetup { kind: Human, job: 6, reserved: [0;6], key_left: 0x51, key_right: 0x5A, key_fire: 0x41, team: 1 },
        WormSetup { kind: Off, job: 0xFF, reserved: [0;6], key_left: 0x25, key_right: 0x27, key_fire: 0x28, team: 2 },
        // … rest of shipped slots 3..11, see §8.2
    ],
    bonuses: true, constant_speed: true, start_position: 3,
    show_game_number: true, show_game_time: true, show_real_time: true,
    show_score: true, show_positions: true,
    score_limit_index: 3, constant_speed_index: 2,
    from_speed_index: 4, to_speed_index: 2,
    sounds: true, background_effect: true, speech: true, music: true,
    stereo_swap: false,
}
```

### 11.2 AI state

```rust
pub struct WormAi {
    pub virtual_left: bool,          // +0xf40
    pub virtual_right: bool,         // +0xf41
    pub virtual_fire: bool,          // +0xf42
    pub prev_left: bool,             // +0xf43
    pub prev_right: bool,            // +0xf44
    pub prev_fire: bool,             // +0xf45

    pub turn_start: f64, pub turn_dur: f64,   // +0xf48/+0xf50 (IQ0)
    pub fire_start: f64, pub fire_dur: f64,   // +0xf58/+0xf60 (IQ0)
    pub turn_phase: bool, pub fire_phase: bool, // +0xf68/+0xf69

    pub job_latch: bool,             // +0xf6a
    pub job_timer_start: f64, pub job_timer_dur: f64, // +0xf70/+0xf78

    pub atomic_alarm: bool,          // +0xf80
    pub latch81: bool, pub latch82: bool, pub latch83: bool, pub latch84: bool,
    pub repeller_count: i32,         // +0xf88
    pub repeller_start: f64, pub repeller_dur: f64, // +0xf90/+0xf98

    pub plan_state: u8,              // +0xfd0  0 idle, 2 executing, 3 busy
    pub busy_start: f64,             // +0xfd8
    pub best_plan: [PlanEntry; PLAN_MAX_ENTRIES], // +0xfe0
    pub plan: [PlanEntry; PLAN_MAX_ENTRIES],      // +0x10e0
    pub plan_count: u8,              // +0x11e0
    pub plan_cursor: u8,             // +0x11e1
    pub plan_start: f64,             // +0x11e8
}
```

### 11.3 AI pseudocode to implement

```rust
fn cpu_update(w: &mut Worm, world: &World, now: f64, dt: f64) {
    if w.kind == PlayerKind::CpuIq0 {
        // §3: two independent timers, no sensing
        if now > w.turn_start + w.turn_dur {
            if !w.turn_phase {
                w.turn_phase = true;
                if random(2) == 0 { w.virtual_left = true; w.virtual_right = false; }
                else              { w.virtual_left = false; w.virtual_right = true; }
                w.turn_dur = random(round(500.0/speed)) as f64 / 100.0;
            } else {
                w.turn_phase = false;
                w.virtual_left = false; w.virtual_right = false;
                w.turn_dur = 5.0/speed + random(round(4500.0/speed)) as f64 / 100.0;
            }
            w.turn_start = now;
        }
        if now > w.fire_start + w.fire_dur {
            w.fire_phase = !w.fire_phase;
            w.virtual_fire = w.fire_phase;
            w.fire_dur = 5.0/speed + random(round(1000.0/speed)) as f64 / 100.0;
            w.fire_start = now;
        }
    } else if w.kind == PlayerKind::CpuIq10 {
        match w.plan_state {
            0 => {
                let mut best = 0.0;              // original initialises best to 0.0
                let mut stop = false;
                for k in 0..21 {                 // fixed catalog
                    build_fixed_plan(w, k);
                    let (score, bonus) = simulate(w, world, now, 35.0/speed);
                    if !stop && (score > best || bonus) {
                        best = score;
                        w.best_plan = w.plan;
                        if bonus { stop = true; }
                    }
                }
                for _ in 0..200 {                // random plans
                    build_random_plan(w, now);
                    let (score, bonus) = simulate(w, world, now, 35.0/speed);
                    if !stop && (score > best || bonus) {
                        best = score;
                        w.best_plan = w.plan;
                        if bonus { stop = true; }
                    }
                }
                w.plan = w.best_plan;
                w.plan_state = 2;
            }
            2 => {
                if !execute_plan_step(w, now) {
                    w.plan_state = 0;
                    w.turn_phase = false;
                    w.virtual_left = false; w.virtual_right = false;
                } else if !simulate(w, world, now, 25.0/speed).0 {
                    w.plan_state = 0;
                    w.turn_phase = false;
                    w.virtual_left = false; w.virtual_right = false;
                }
            }
            3 => {
                if w.busy_start + 20.0/speed < now { w.plan_state = 0; }
            }
            _ => {}
        }
    }
    apply_job_auto_fire(w, world, now);   // §5, for all CPU types
}
```

### 11.4 Porting gotchas

* Clamp `dt` to `0.01` when `dt > 0.1` before any AI timer/physics.
* `speed` is `px/s`; never treat the 15..150 values as per-frame steps.
* The AI runs **after** physics in the original, so decisions apply one frame later.
* `left` and `right` are mutually exclusive when generated; both false if both virtual
  flags are set.
* IQ10 never fires unless the job overlay presses fire.
* `+0xfd0` is shared between IQ10 planning and the killer/shooter 0.4 s busy state.
* Bonus boxes are still collectible during the blinking phase (visibility is not part of
  the pickup test).
* The 13th worm exists but must not be included in gameplay loops 0..11.
* `Random` must use the Delphi LCG to reproduce timing exactly.

---

## 12. Primary citations

| topic | file / address |
|-------|----------------|
| Game state machine, call order, HUD | `analysis/decomp/decomp2/008a60e0_FUN_008a60e0.c` |
| Cadenza tick / dt | `00896c10_FUN_00896c10.c` |
| Input pipeline, virtual keys | `008af568_FUN_008af568.c`, `008af2a0_FUN_008af2a0.c`, `008af3f8_FUN_008af3f8.c` |
| IQ0/IQ10 + job overlay | `008acf24_FUN_008acf24.c` |
| IQ10 plan build | `008ab54c_FUN_008ab54c.c`, `008ac030_FUN_008ac030.c` |
| IQ10 simulate | `008ac21c_FUN_008ac21c.c` |
| IQ10 execute | `008acc64_FUN_008acc64.c` |
| Job sensing | `008aada8`, `008ab090`, `008ab148`, `008ab3ac`, `008aaf5c` |
| Worm physics/abilities | `00897ea8_FUN_00897ea8.c` |
| Worm reset / AI timers | `008a2354_FUN_008a2354.c` |
| Starting positions | `0089d998_FUN_0089d998.c` |
| Bonus box | `008a1894_FUN_008a1894.c`, `0089f610_FUN_0089f610.c`, `008a0df4_FUN_008a0df4.c` |
| Job/bonus/colour menus | `008a2b20_FUN_008a2b20.c`, `008a5534/57a4/5a78/5ed4` |
| Object/colour creation | `00895d90_FUN_00895d90.c` |
| Config load/save | `008b9ae4_FUN_008b9ae4.c`, `008b9b5c_FUN_008b9b5c.c` |
| Active/team counts | `008b9bd4`, `008b9e20`, `008b9eec`, `008ba1d0`, `008ba298` |
| HUD score/limit | `008bbfe8_FUN_008bbfe8.c`, `008ba7b0_FUN_008ba7b0.c` |
| Manual | `docs/manual_html/Setup.htm`, `Jobs.htm`, `Bonuses.htm` |
