# Boot, frame hook and state machine

Source: `analysis/decomp/decomp2/00895d90_FUN_00895d90.c`,
`00896c10_FUN_00896c10.c`, `00896d34_FUN_00896d34.c`,
`008a60e0_FUN_008a60e0.c`, `00897ea8_FUN_00897ea8.c`,
`00802ad0_FUN_00802ad0.c`, `0080317c_FUN_0080317c.c`,
`00803198_FUN_00803198.c`, `00883dfc_FUN_00883dfc.c`,
`00883d34_FUN_00883d34.c`, `0088392c_FUN_0088392c.c`.
Constants decoded with `analysis/tools/pe.py`. Line numbers are from the
current Ghidra export.

## Overview

`FormCreate` (`FUN_00895d90`) hides the cadence-like object at `Form1+0x304`,
builds the welcome strings, allocates 13 worm objects, clears the map and input
buffers, sets the global state to **100** (loading), creates the loading/about
sprites, loads all data tables, loads `wurmiemania.cfg`, and finally enables the
cadence object again. The last frame-hook step is therefore not in `FormCreate`.

The per-frame driver is `FUN_00896c10`. It reads a 64-bit time value from
`[Form1+0x304]+0x68`, stores it as `now`, computes
`dt = now - previous_now`, calls the state machine `FUN_008a60e0`, then the
input/effect/audio helpers, and finally saves `now` as the next
`previous_now`.

`GLSceneViewer1PostRender` (`FUN_00896d34`) only draws an immediate-mode 2D
overlay: a (currently dead) yellow rectangle and the live green preload
progress bar while the state is 100 (loading).

## Data layout

| Address | Type | Meaning | Evidence |
|---|---|---|---|
| `0x905354` | u8 | top-level state; `FormCreate` writes 100 | `00895d90:185` (`mov BYTE` in disassembly) |
| `0x8c8a3c`/`0x8c8a40` | f64 | previous `now` (lo/hi dwords) | `00896c10:50-51` |
| `0x8c8a44`/`0x8c8a48` | f64 | `dt = now - previous` | `00896c10:27` |
| `0x8c8a4c`/`0x8c8a50` | f64 | current `now` | `00896c10:25-26` |
| `0x905368` | f64 | current worm speed, px/s | `008a60e0:568`, `008a60e0:994`, `008a60e0:868` |
| `0x905358`/`0x90535c` | f64 | generic state-entry timestamp | `008a60e0:834-835`, `008a60e0:996` |
| `0x905360`/`0x905364` | f64 | speed-ramp start timestamp | `008a60e0:836-837`, `008a60e0:856` |
| `0x905370` | ptr[13] | 13 worm objects | `00895d90:194,201,337-339` |
| `0x92d100` | i32 | `active_players - 1`, bonus loop bound | `008a60e0:509-514`, `008a60e0:910-914` |
| `0x92d39c` | i32 | `active_players / 2` (rounded toward zero) | `008a60e0:498-502` |
| `0x92d198` | u8 | “play menu music” latch | `00895d90:108`, `008a60e0:1965-1969` |
| `0x92d37d`, `0x92d37e`, `0x92d380` | u8, u8, f64 | welcome speech flags/deadline | `00895d90:81-82`, `008a60e0:2048-2058` |
| `0x92d37c` | u8 | clear all keys for one frame | `008a60e0:3572`, `008af568:60-71` |
| `0x92d388`, `0x92d38c` | u8, f64 | crowd-sound latch/deadline | `008a60e0:1068-1073`, `008a60e0:1475-1483` |
| `0x908f20` | i32 | last preload index (`count-1`) | `008ba2e4:116-120` |
| `0x908f24` | i32 | current preload index | `008ba2e4:27`, `008a60e0:3284-3285` |
| `0x8c87b4` | ptr | `Form1` global pointer | `00895d90:354`, `00896d34:22` |
| `0x8c2008` | u32 | Delphi `RandSeed` | `0080317c:6`, `00802ad0:11-14` |
| `0x8c206c` | f64 | `2^-32` for `Random` (no range) | `00803198` + `pe.py f64` |
| `0x8c8a54` | u8[0x3c900] | 608×408 map bytes, cleared to `0xff` | `00895d90:139-148`, `008a60e0:578-586` |
| `0x9053a4` | u8[256] | current keyboard/input down flags | `00895d90:174-184`, `008a60e0:838-846` |

`00905354` is a byte in the binary. Ghidra types it as `int`; the disassembly
uses `mov BYTE PTR ds:0x905354,...` (`FormCreate` at `0x8960ab`). Values fit in
one byte.

## Exact algorithm

### 1. `FormCreate` (`FUN_00895d90`, `0x895d90`)

The function is a Delphi method (`Self` in `EAX`); `param_1` is `Form1`.
All `extraout_*` arguments and `in_stack_*` values in the decompiled body are
Ghidra artifacts of Delphi's register calling convention and stale registers.
`thunk_FUN_00802898` calls `FUN_00802898`, which raises a Delphi range-check
error (`FUN_0080284c`); those calls are compiler overflow guards, not game
logic.

1. **Hide the time/cadence object while the form is built.**

   ```c
   // 00895d90_FUN_00895d90.c:80-82
   FUN_0088392c(*(int *)(param_1 + 0x304),'\0');
   DAT_0092d37d = 1;
   DAT_0092d37e = 1;
   ```
   `FUN_0088392c` toggles the `+0x58` flag of the object at `Form1+0x304` and
   reads the current high-resolution time with `FUN_00883d34` (the same
   `QueryPerformanceCounter` helper used by `FUN_00883dfc`). `FormCreate`
   calls it with `'\0'` here and `'\x01'` at line 380.

2. **Build the welcome marquee text.** Eight string variables are assigned,
   then concatenated into `DAT_0092d378`:

   ```c
   // 00895d90_FUN_00895d90.c:83-107
   FUN_00804988(&DAT_0092d358,(undefined4 *)"                                 ");
   FUN_00804988(&DAT_0092d35c,
                (undefined4 *)
                "welcome to wurmiemania the ultimate worms deathmatch experience           click the setup menu item to prepare your worms           click one of the deathmatch menu items to start the game           good luck"
               );
   ...
   FUN_00804988(&DAT_0092d374,
                (undefined4 *)
                "     pauser can stop itself     virus controller can unleash and control viruses");
   FUN_00804cb4(&DAT_0092d378,8);
   ```
   The exact literals are at lines 83–106; line 107 concatenates eight of them.

3. **Allocate the object pools.** 128 objects are created into `0x8c87b8`,
   32 objects into `0x8c89b8`, then the 248,064-byte map is filled with `0xff`:

   ```c
   // 00895d90_FUN_00895d90.c:114-125
   do {
     uVar1 = FUN_00803b54((int *)PTR_PTR_00817348,'\x01',uVar4);
     ...
     *(uint *)(&DAT_008c87b8 + uVar2 * 4) = uVar1;
     uStack_c = uStack_c + 1;
   } while (uStack_c != 0x80);
   ```
   ```c
   // 00895d90_FUN_00895d90.c:127-148
   } while (uStack_c != 0x20);
   ...
   (&DAT_008c8a54)[uVar2] = 0xff;
   ...
   } while (uStack_c != 0x3c900);
   ```
   `0x8c87b8` is later indexed as an object table by the sound path
   (`008c0468:75`), and `0x8c89b8` by the music path (`008c0718:25`).

4. **Create five text/sprite managers.**

   ```c
   // 00895d90_FUN_00895d90.c:149-153
   DAT_009054b0 = FUN_00894904((int *)PTR_DAT_00894578,'\x01',uVar4);
   DAT_0092d0d4 = FUN_00894904((int *)PTR_DAT_00894578,'\x01',extraout_ECX_07);
   DAT_0092d0d8 = FUN_00894904((int *)PTR_DAT_00894578,'\x01',extraout_ECX_08);
   DAT_0092d0dc = FUN_00894904((int *)PTR_DAT_00894578,'\x01',extraout_ECX_09);
   DAT_0092d0e0 = FUN_00894904((int *)PTR_DAT_00894578,'\x01',extraout_ECX_10);
   ```

5. **Set the window/viewer size to 640×480.** The viewer field is
   `[Form1+0x2f8]`; the form itself is also resized:

   ```c
   // 00895d90_FUN_00895d90.c:156-163
   FUN_00839850((int *)DAT_008c87b4[0xbe],0);
   FUN_0083982c((int *)DAT_008c87b4[0xbe],0);
   FUN_00839878((int *)DAT_008c87b4[0xbe],0x280);
   FUN_0083989c((int *)DAT_008c87b4[0xbe],0x1e0);
   FUN_00839878(DAT_008c87b4,0x280);
   FUN_0083989c(DAT_008c87b4,0x1e0);
   FUN_00852c28(DAT_008c87b4,0x280);
   FUN_00852c58(DAT_008c87b4,0x1e0);
   ```
   `DAT_008c87b4` is `Form1`; `DAT_008c87b4[0xbe]` is `Form1+0x2f8`, the
   `GLSceneViewer1` field used by `PostRender`. `0x280` = 640, `0x1e0` = 480.
   The four `FUN_00839850/2c/78/9c` calls set the viewer bounds (0/0 and
   640/480); `FUN_00852c28/58` do the same for the form. The exact
   setter-to-edge mapping is a VCL/GLScene detail, but the resulting
   boot-time size in both cases is 640×480.

   There is **no camera or background-colour call** in `FormCreate`. The
   camera (`GLCamera1` targeting `DummyCube1`), the black viewer background and
   `GLFullScreenViewer1` (640×480, `RefreshRate = 0`) come from the form
   resource (`analysis/TFORM1.dfm.txt`), not from the decompiled body. Treat
   those as DFM data, not as code behaviour.

6. **Reset the frame clock and seed the RNG.**

   ```c
   // 00895d90_FUN_00895d90.c:171-173
   _DAT_008c8a3c = 0;
   _DAT_008c8a40 = 0;
   FUN_00802ad0();
   ```

7. **Clear the 256-byte input array and enter the loading state.**

   ```c
   // 00895d90_FUN_00895d90.c:174-185
   uStack_c = 0;
   ...
     (&DAT_009053a4)[uVar2] = 0;
     uStack_c = uStack_c + 1;
   } while (uStack_c != 0x100);
   DAT_00905354 = 100;
   ```

8. **Allocate 13 worm objects.** The loop condition is `!= 0xd`.

   ```c
   // 00895d90_FUN_00895d90.c:186-201
   uStack_c = 0;
   do {
     piVar3 = FUN_00897058((int *)PTR_DAT_008950ac,'\x01',uVar4);
     ...
     (&DAT_00905370)[uVar2] = (int)piVar3;
     piVar3 = FUN_00893574((int *)PTR_PTR_008930fc,'\x01',DAT_008c87b4);
     ...
     *(int **)((&DAT_00905370)[uVar2] + 0x120c) = piVar3;
     ...
   } while (uStack_c != 0xd);
   ```
   Each worm receives two scene objects at `+0x120c/+0x1210`, two more at
   `+0x121c/+0x1220`, two source/behaviour objects at `+0x1224/+0x1228`,
   material/scale/visibility setup, and a TColor at `+0x4c`:

   ```c
   // 00895d90_FUN_00895d90.c:340-352
   *(undefined4 *)(DAT_00905370 + 0x4c) = 0xff00;
   *(undefined4 *)(DAT_00905374 + 0x4c) = 0xff;
   *(undefined4 *)(DAT_00905378 + 0x4c) = 0xff0000;
   ...
   *(undefined **)(DAT_00905390 + 0x4c) = &DAT_00808080;
   ...
   *(undefined4 *)(DAT_009053a0 + 0x4c) = 0xffffff;
   ```
   In order (worm 0 to 12) the stored values are:
   `0x00FF00` (green), `0x0000FF` (red), `0xFF0000` (blue), `0xFFFF00`
   (yellow), `0x00FFFF` (cyan), `0xFF00FF` (magenta), `0x80FF00`,
   `0xFF8000`, `0x808080` (gray), `0x0080FF`, `0x8000FF`, `0xFF0080`,
   `0xFFFFFF` (white). Worm 8 is stored through a pointer-sized immediate
   (`&DAT_00808080`), but the value is the same `0x00808080`.

9. **Create the loading/about sprites.** Sizes are floats:
   `0x43a00000=320.0`, `0x43000000=128.0`, `0x453b8000=3000.0`.
   `DAT_0092d184` is 296×80 at (320,128); `DAT_009054a8` is 256×256 at
   (320,128) and later (3000,128); both are initially hidden. `DAT_009054ac`
   is the “mania” about/credits sprite.

   ```c
   // 00895d90_FUN_00895d90.c:354-365
   DAT_0092d184 = (int *)FUN_00803d80((int *)DAT_008c87b4[0xc4],PTR_PTR_0088e490,extraout_ECX_34);
   FUN_00888cbc(DAT_0092d184,extraout_EDX_12,extraout_ECX_35,296.0);
   FUN_00888ce4(DAT_0092d184,extraout_EDX_13,extraout_ECX_36,80.0);
   FUN_0086cdb8((int *)DAT_0092d184[0x11],0,extraout_ECX_37,0x43a00000);
   FUN_0086cdb8((int *)DAT_0092d184[0x11],1,extraout_ECX_38,0x43000000);
   ...
   DAT_009054ac = (int *)FUN_00803d80((int *)DAT_008c87b4[0xc4],PTR_PTR_0088e490,extraout_ECX_45);
   (**(code **)(*DAT_009054ac + 0x3c))(DAT_009054ac,0);
   FUN_008777fc(DAT_009054ac[0x24],DAT_008c87b4[199]);
   FUN_0087783c(DAT_009054ac[0x24],(uint *)"mania");
   ```

10. **Load the data tables and audio banks, then the config.**

    ```c
    // 00895d90_FUN_00895d90.c:366-372
    FUN_008b0164();      // menu_items.dat + material libraries
    FUN_008b996c();      // keys.dat
    FUN_008c0b74();      // sounds.dat
    FUN_008c0d28();      // music.dat
    uVar4 = FUN_008ba2e4();  // preload.dat
    FUN_008c02c0(uVar4,extraout_EDX_16); // BASS init + sound bank
    FUN_008c0358();      // music bank
    ```

11. **Finish boot.**

    ```c
    // 00895d90_FUN_00895d90.c:378-380
    DAT_009054c4 = 0;
    FUN_008b9ae4();
    FUN_0088392c(*(int *)(param_1 + 0x304),'\x01');
    ```
    The config is loaded after all data loaders, and only then is the
    frame/cadence object enabled.

### 2. Frame hook (`FUN_00896c10`, `0x896c10`)

`FUN_00896c10` is a Delphi method with four stack dwords (`ret 0x10` in
assembly), i.e. `Sender`, `const deltaTime: Double`, `const newTime: Double`.
The decompiled body stores only `param_1` and `param_2`; the two `Double`
arguments are **not used**. Instead the function re-reads the time object:

```c
// 00896c10_FUN_00896c10.c:24-30
iVar1 = *(int *)(param_1 + 0x304);
DAT_008c8a4c = *(undefined4 *)(iVar1 + 0x68);
DAT_008c8a50 = *(undefined4 *)(iVar1 + 0x6c);
_DAT_008c8a44 = *(double *)(iVar1 + 0x68) - (double)CONCAT44(_DAT_008c8a40,_DAT_008c8a3c);
...
FUN_008a60e0(iVar1,DAT_008c8a50,0);
```

Time origin and units:

* `FUN_00883dfc` writes `[obj+0x68] = (raw_time - [obj+0x70]) * [obj+0x38]`
  (`00883dfc:8-11`).
* `FUN_00883d34` obtains `raw_time`: mode `0` calls `FUN_0080a648`, mode `1`
  calls `QueryPerformanceCounter`, mode `2` does nothing; any other mode
  raises `"Assertion failure"` (`00883d34:11-20`).
* The resulting value is therefore a scaled elapsed time, and `dt` is its
  frame-to-frame delta. The 0.1 s clamp in `00897ea8` and the 0.01 s fallback
  prove the unit is seconds.

Per-frame order:

```c
// 00896c10_FUN_00896c10.c:30-51
FUN_008a60e0(iVar1,DAT_008c8a50,0);   // state machine, raw dt
FUN_008af568(uStack_8);               // input -> worm control flags
FUN_00804934((int *)&puStack_10);     // start a string list
do { ... BASS_ChannelIsActive(); ... } while (uStack_c != 0x14); // 20 slots
FUN_0083a0dc(*(int *)(*(int *)PTR_DAT_008c408c + 0x30c),puStack_10);
FUN_008b41b0();
FUN_008c1010();
_DAT_008c8a3c = *(undefined4 *)(*(int *)(uStack_8 + 0x304) + 0x68);
_DAT_008c8a40 = *(undefined4 *)(*(int *)(uStack_8 + 0x304) + 0x6c);
```

So the state machine sees the **new** `dt`, then input is sampled, then 20
BASS channels are polled and a textual status string is built, then
`FUN_008b41b0` (global effects/audio?) and `FUN_008c1010` (music state) run.
`now` is saved only at the very end; the next frame's `dt` is
`now(next) - now(this)`.

### 3. PostRender (`FUN_00896d34`, `0x896d34`)

`PostRender` starts an immediate-mode 2D polygon using the viewer size from
`[Form1+0x2f8]+0x48/+0x4c`:

```c
// 00896d34_FUN_00896d34.c:22-23
piVar1 = FUN_0088c65c((int *)PTR_DAT_0088c4e8,'\x01',*(int *)(*(int *)(param_1 + 0x2f8) + 0x48),
                      *(int *)(*(int *)(param_1 + 0x2f8) + 0x4c));
```

The yellow block is guarded by `DAT_00908d80`:

```c
// 00896d34_FUN_00896d34.c:26-28
if (DAT_00908d80 != '\0') {
  FUN_0088c890((int)piVar1,extraout_EDX,extraout_ECX,1.0);
  FUN_0088c858((int)piVar1,0xffff00,extraout_ECX_00);
```
The only writes to `0x908d80` in the export are zero stores in `008a60e0`
(e.g. `:2553`); no function sets it nonzero. The coordinates
`0x908d70/74/78/7c` are only read by `00896d34`; there are no writes in the
decompiled game code. This yellow rectangle is therefore effectively dead.

The live loading bar is drawn only in state `'d'` (100):

```c
// 00896d34_FUN_00896d34.c:126-146
if ((DAT_00905354 == 'd') && (-1 < DAT_00908f20)) {
  FUN_0088c890((int)piVar1,uVar6,uVar5,1.0);
  FUN_0088c858((int)piVar1,0xff00,extraout_ECX_03);
  uVar2 = (uint)((longlong)DAT_00908f24 * 0x59);
  ...
  FUN_0088c8f4((int)piVar1);
  FUN_0088c858((int)piVar1,0xa000,extraout_ECX_04);
  ...
  FUN_0088c8f4((int)piVar1);
}
```
The arithmetic is `x = (index * 0x59) / count + 0x117` = `(index*89)/count + 279`.
Assembly at `0x896f76-0x896f89` shows the border rectangle `(279,300)` to
`(279+width,300)`; the fill at `0x896fbc-0x896fcf` is the same span at
`y=301`. Colours are `0x00FF00` (border) and `0x00A000` (fill).

### 4. State machine (`FUN_008a60e0`, `0x8a60e0`)

#### 4.1 Dispatch

```c
// 008a60e0_FUN_008a60e0.c:460-462
if (DAT_00905354 < 0xcd) {
  uVar3 = (uint)(&switchD_008a6119::switchdataD_008a6120)[DAT_00905354];
  switch(DAT_00905354) {
```

The byte table at `0x8a6120` has 205 entries; entry 0 maps to the epilogue
`0x8aa85b`. The jump table at `0x8a61ed` contains 53 handler addresses. Decoding
both with `pe.py dump` gives the complete set of non-no-op states:

`0x00-0x08, 0x0a-0x10, 0x14-0x1a, 0x1e-0x24, 0x28-0x35, 0x37, 0x64, 0x65,
0xc8-0xcc`.

All other values `< 0xcd` (including `0x09, 0x11-0x13, 0x1b-0x1d, 0x25-0x27,
0x36`) map to entry 0 and do nothing. Values `>= 0xcd` skip the switch
completely. The decompiled `switch` only prints non-default cases, so missing
case labels are not decompiler gaps.

#### 4.2 State table

| State | Decomp lines | Per-frame work | Exit |
|---:|---|---|---|
| 0x00 | 463–851 | round start: reload cfg, resolve random jobs, copy keys/jobs to worms, reset map/worm flags, shuffle spawn order, spawn worms, build HUD | → 2 |
| 0x01 | 852–990 | gameplay: HUD clocks, speed, 12 worm updates, effects, bonuses, projectiles, win test | → 6 on win |
| 0x02 | 991–1027 | pre-countdown: HUD clocks, speed 15, update worms; after 0.5 s | → 200 |
| 0x03 | 1029–1033 | HUD clocks only | → 200 |
| 0x04 | 1034–1043 | leave match: stop 5 sounds, destroy HUD | → 0x28 |
| 0x05 | 1044–1051 | decrement `DAT_0092cf28` | → 0 |
| 0x06 | 1052–1468 | round over: stop 4 sounds, decrement games; if 0 → 7, else play `antipa38.mod`, build result screen, set mana 81, arm “ready” | → 7 or 8 |
| 0x07 | 1469–1501 | final scoreboard, crowd sound, hover/click | → 4 (main menu) or exit |
| 0x08 | 1502–1692 | “hit the fire button” screen; waits all active humans’ fire keys | → 0 |
| 0x0a | 1693–1704 | fade the full-screen sprite `DAT_009054a8` in | → 0x0b |
| 0x0b–0x10 | 1705–1788 | 1.0 s fades/scales of `DAT_009054a8` | → 0x14 |
| 0x14–0x1a | 1789–1837 | two `FUN_008b423c` transitions and `FUN_008b2360` | → 0x1e |
| 0x1e–0x24 | 1838–1938 | 1.0 s fades/scales of `DAT_009054ac` (about picture) | → 0x28 |
| 0x28 | 1940–2042 | build the main menu, 81 menu sprites, title, play `dlz-i1rm.xm` | → 0x29 |
| 0x29 | 2043–2179 | menu music, welcome speech, marquee, hover, click | → 0 / 0x37 / 0x2a / exit |
| 0x2a | 2180–2545 | setup screen, hover, click dispatch, save cfg on changes | → 0x28, 0x2b–0x35 |
| 0x2b | 2546–2634 | player-type picker | → 0x2a |
| 0x2c | 2635–2763 | job picker | → 0x2a |
| 0x2d | 2764–2813 | rebind Left | → 0x2a |
| 0x2e | 2814–2863 | rebind Right | → 0x2a |
| 0x2f | 2864–2913 | rebind Fire | → 0x2a |
| 0x30 | 2914–2999 | starting-position picker | → 0x2a |
| 0x31 | 3000–3043 | score-limit picker | → 0x2a |
| 0x32 | 3044–3087 | constant-speed picker | → 0x2a |
| 0x33 | 3088–3131 | accelerating “from” picker | → 0x2a |
| 0x34 | 3132–3175 | accelerating “to” picker | → 0x2a |
| 0x35 | 3176–3238 | team picker | → 0x2a |
| 0x37 | 3239–3248 | about marquee; click returns | → 0x29 |
| 0x64 (100) | 3249–3387 | preload one texture per frame and draw progress | → 0x65 |
| 0x65 (101) | 3388–3400 | finish loading: restore `glmlmania`, destroy loading sprites | → 0x28 |
| 0xc8 (200) | 3401–3436 | show “3”, play `s_3.mp3`, update worms | → 0xc9 |
| 0xc9 | 3437–3478 | after 0.6 s show “2”, `s_2.mp3`, update worms | → 0xca |
| 0xca | 3479–3520 | after 0.6 s show “1”, `s_1.mp3`, update worms | → 0xcb |
| 0xcb | 3521–3562 | after 0.6 s show “go”, `s_fight.mp3`, update worms | → 0xcc |
| 0xcc | 3563–3601 | after 0.5 s clear the countdown, update worms | → 1 |

The `0x0a…0x24` “about/credits” chain has **no writer** in the export:
the only stores to `DAT_00905354` are those shown by the disassembly, and none
writes `0x0a`. It is dead in normal play; the main-menu “about” path uses
0x37 instead.

#### 4.3 State 0 — round start (463–851)

Order:

1. `FUN_008b9ae4()` reloads `wurmiemania.cfg` (line 464).
2. For each of the 12 player records, if job byte is `0xff`, assign
   `Random(20)+1`:

   ```c
   // 008a60e0_FUN_008a60e0.c:475-494
   if ((&DAT_009084cd)[uVar5 * 4] == -1) {
     iVar6 = FUN_0080317c(0x14);
     uVar3 = iVar6 + 1;
     ...
     (&DAT_009084cd)[iVar6 * 4] = (char)uVar3;
   }
   ```
   `DAT_009084cd + i*12` is record byte `+1` (`job`).

3. Count active players (`type != 1`); set `DAT_0092d39c = count/2`,
   `DAT_0092d100 = count-1`, and five reset globals to 1:

   ```c
   // 008a60e0_FUN_008a60e0.c:498-518
   uVar3 = FUN_008b9bd4();
   DAT_0092d39c = (int)uVar3 >> 1;
   ...
   DAT_0092d144 = 1;
   DAT_0092d150 = 1;
   DAT_0092d15c = 1;
   DAT_0092d168 = 1;
   DAT_0092d174 = 1;
   FUN_008c0828();
   iVar6 = FUN_008b9bd4();
   uVar3 = iVar6 - 1;
   DAT_0092d100 = uVar3;
   if (DAT_00908569 != '\0') {
     FUN_008bf610();
   }
   FUN_008949d8(DAT_009054b0,0xd7,0xeb,1,0,0x40040000,0,(uint *)"get_ready",20000);
   ```

4. Copy each record’s three key codes into `worm+0x56/+0x57/+0x58` and set
   the base speed to 50.0:

   ```c
   // 008a60e0_FUN_008a60e0.c:526-568
   uVar5 = CONCAT31((int3)(uVar5 >> 8),(&DAT_009084d4)[uVar5 * 4]);
   ...
   *(char *)((&DAT_00905370)[uVar3] + 0x56) = (char)uVar5;
   ...
   _DAT_00905368 = 50.0;
   ```

5. `FUN_008a2354(i)` for all 12 worms, stop four sounds, clear the map
   (`0x3c900` bytes to `0xff`), clear per-worm effect/flag bytes, clear
   `worm+0x200..+0x204` and `worm+0x7e8..+0x828`, clear `+4/+0x54/+0x55`,
   mark every `type != 1` worm active (`+4 = 1`), copy the resolved job to
   `+0x70`, and call `FUN_0089e368()` (round reset).
6. Assign spawn ordinals `+0xf24` to active worms, then shuffle them 100 times:

   ```c
   // 008a60e0_FUN_008a60e0.c:739-744
   local_c = 0;
   do {
     uVar3 = FUN_008b9bd4();
     local_14 = FUN_0080317c(uVar3);
     uVar3 = FUN_008b9bd4();
     local_18 = FUN_0080317c(uVar3);
   ```
   The two random indices are resolved to active worms and their `+0xf24`
   values are swapped (lines 785–805).

7. For each active worm, store the player index at `+0x48` and call
   `FUN_0089d998(worm)` to spawn it.
8. Set state 2, stamp both timestamps, clear the 256-byte input array, and
   build/refresh the HUD:

   ```c
   // 008a60e0_FUN_008a60e0.c:833-850
   DAT_00905354 = 2;
   _DAT_00905358 = DAT_008c8a4c;
   _DAT_0090535c = DAT_008c8a50;
   _DAT_00905360 = DAT_008c8a4c;
   _DAT_00905364 = DAT_008c8a50;
   ...
   (&DAT_009053a4)[uVar3] = 0;
   ...
   FUN_008ba7b0();
   FUN_008baabc();
   FUN_008bbc60();
   FUN_008bb810();
   ```

#### 4.4 State 1 — gameplay (852–990)

Exact order:

1. `FUN_008bb810()` then `FUN_008bbc60()` (game-time / real-time HUD digits).
2. Compute `_DAT_00905368` (px/s):

   ```c
   // 008a60e0_FUN_008a60e0.c:855-884
   if (DAT_0090855d == '\0') {
     if (elapsed <= (double)_DAT_008aa8a0) {
       ...
       local_3c = (elapsed * local_30) / (float10)_DAT_008aa8a0;
       _DAT_00905368 = (double)(local_3c + (float10)local_40);
     } else {
       _DAT_00905368 = (double)FUN_0089f56c(DAT_00908567);
     }
   } else {
     _DAT_00905368 = (double)FUN_0089f56c(DAT_00908565);
   }
   ```
   `_DAT_008aa8a0` is f32 10.0. `DAT_0090855d` is the setup speed mode:
   0 = accelerating, nonzero = constant. `FUN_0089f56c` maps index 0..9 to
   30, 40, 50, 60, 70, 80, 90, 100, 120, 150.

3. For `i = 0..11`, if `worm[i]+4 != 0`, call
   `FUN_00897ea8(worm[i], dt)` (raw `dt`).

   ```c
   // 008a60e0_FUN_008a60e0.c:894-903
   if (*(char *)(iVar8 + 4) != '\0') {
     ...
     iVar8 = FUN_00897ea8((&DAT_00905370)[uVar5],uVar3,iVar6,uVar15,uVar16);
   }
   ```

4. `FUN_008b42cc()` — global effects/projectiles.
5. For `slot = 0 .. DAT_0092d100`, call `FUN_008a1894` on the 12 bonus-slot
   arrays (lines 910–965). `DAT_0092d100` is `active_players - 1`.
6. `FUN_008bd87c()` (fireballs).
7. `FUN_008bdd54()` (diggers).
8. `FUN_008be250()` (xonix).
9. `FUN_008be488()` (bombs).
10. `FUN_008a2734()` (teleporter reticle).
11. If `BASS_ChannelIsActive() == 0`, call `FUN_008c0828()` for a random
    music track.
12. Win test:

    ```c
    // 008a60e0_FUN_008a60e0.c:976-988
    if (DAT_0092cf94 == 0) {
      iVar6 = FUN_008ba298();
      if (iVar6 < 2) {
        DAT_00905354 = 6;
        FUN_0089e368();
      }
    }
    else {
      iVar6 = FUN_008ba1d0();
      if (iVar6 < 2) {
        DAT_00905354 = 6;
        FUN_0089e368();
      }
    }
    ```

Only the **movement** call clamps `dt`. `00897ea8` starts with:

```c
// 00897ea8_FUN_00897ea8.c:325-330
if (_DAT_0089d56c < (float10)(double)CONCAT44(param_5,param_4)) {
  param_4 = 0x47ae147b;
  param_5 = 0x3f847ae1;
}
*(undefined4 *)(param_1 + 0x60) = DAT_00905368;
```
`_DAT_0089d56c` is x87 extended **0.1**; the replacement pair
`0x3f847ae1:0x47ae147b` is the little-endian double `0.01`. Every other
consumer of `dt` (effects, bonuses, projectiles) reads the raw
`0x8c8a44/0x8c8a48` value.

#### 4.5 Countdown 200 → 0xc9 → 0xca → 0xcb → 0xcc (3401–3601)

State 2 waits 0.5 s (`0x8aa89c` f32 0.5), then sets state 200 and stamps the
timer. State 200 displays “3” and plays `s_3.mp3`:

```c
// 008a60e0_FUN_008a60e0.c:3401-3409
FUN_008bb810();
FUN_008bbc60();
FUN_00894bf4(DAT_009054b0,20000);
FUN_008949d8(DAT_009054b0,0x11f,0xdf,1,0,0x40140000,0,(uint *)&DAT_008aa9f4,20000);
FUN_008c03fc((uint *)"s_3.mp3");
_DAT_00905358 = DAT_008c8a4c;
_DAT_0090535c = DAT_008c8a50;
DAT_00905354 = 0xc9;
```
Each of 0xc9/0xca/0xcb checks `elapsed >= 0.6` (`0x8aaa08` ext80 0.6) and
shows “2”/“1”/“go” (`0x8aaa1c`, `0x8aaa38`, `0x8aaa54`). 0xcc waits 0.5 s
(`0x8aa89c`) and enters gameplay:

```c
// 008a60e0_FUN_008a60e0.c:3568-3574
if ((double)_DAT_008aa89c <= elapsed) {
  FUN_00894bf4(DAT_009054b0,20000);
  DAT_0092d37c = 1;
  DAT_00905354 = 1;
}
```
All five countdown states call the 12-worm update loop every frame, so worms
are already moving during “3-2-1-go”.

#### 4.6 Round over, match over and replay (state 6, 1052–1468)

State 6 stops four sounds, decrements the games counter, and branches:

```c
// 008a60e0_FUN_008a60e0.c:1052-1074
FUN_0089496c(DAT_0092d0dc);
...
DAT_0092cf28 = DAT_0092cf28 + -1;
if (DAT_0092cf28 == 0) {
  DAT_00905354 = 7;
  ...
  _DAT_0092d38c = now + (double)_DAT_008aa8a4;   // 4.0
  if (DAT_0090856a == '\0') {
    _DAT_0092d38c = (double)(_DAT_008aa8a8 + (float10)now); // 0.1
  }
  FUN_008c03fc((uint *)"s_winner.mp3");
  ...
} else {
  FUN_008c0718((uint *)"antipa38.mod",0);
  ...
}
```
In the “more rounds” branch it builds `waiting`/`ready` labels, shows
`hit_the_fire_button`, sets state 8, stamps the timer, clears the per-player
key state, and for every non-OFF player sets `+4 = 1` and writes the double at
`+0x68` to **81.0** (low dword 0, high dword `0x40544000`):

```c
// 008a60e0_FUN_008a60e0.c:1455-1462
*(undefined1 *)((&DAT_00905370)[uVar3] + 4) = 1;
...
*(undefined4 *)(iVar6 + 0x68) = 0;
*(undefined4 *)(iVar6 + 0x6c) = 0x40544000;
```
`0x40544000:0x00000000` is the double 81.0 (mana).

State 7 handles “main_menu” (`20000` → state 4) and “exit_program”
(`0x4e21` → `FUN_00859820`, application close). State 8 removes all labels and
returns to state 0 when every active player has pressed their fire key
(lines 1671–1690).

#### 4.7 Loading state 100/101 and preload (3249–3400)

State 100 is the first state after boot. It builds two labels (“loading”,
“please_wait”), shows `DAT_009054a8`, and then consumes one preload entry per
frame:

```c
// 008a60e0_FUN_008a60e0.c:3249-3256
if (DAT_00908f20 == -1) {
  DAT_00905354 = 0x65;
}
else {
  if (DAT_00908f24 == 0) {
    FUN_008949d8(DAT_009054b0,0x115,0x118,1,0x9999999a,0x3ff19999,0, (uint *)"loading",1);
    FUN_008949d8(DAT_009054b0,0x101,0x14a,1,0x9999999a,0x3ff19999,0, (uint *)"please_wait",1);
```

For each index it compares the preload entry’s library string with the eight
material-library names and selects the matching library, then assigns the
entry’s texture name:

```c
// 008a60e0_FUN_008a60e0.c:3284-3290
uVar10 = DAT_00908f24 == 0xfff;
uVar3 = DAT_00908f24;
...
FUN_00804d40(*(uint **)(&DAT_00908f28 + uVar3 * 8),(uint *)"GLML1");
if ((bool)uVar10) {
  FUN_008777fc(DAT_009054a8[0x24],*(undefined4 *)(DAT_008c87b4 + 0x314));
}
...
FUN_0087783c(DAT_009054a8[0x24],*(uint **)(&DAT_00908f2c + uVar3 * 8));
```
The decompiler loses the `00804d40` equality result and reuses a stale
`uVar10`; assembly at `0x8aa51a-0x8aa543` shows the real branch: if the
library string equals `"GLML1"`, set the material source to
`[Form1+0x314]`. The eight comparisons use the library components at
`Form1+0x314/0x318/0x31c/0x320/0x324/0x328/0x32c/0x330`
(`GLML1`, `glmllogo`, `glmlmania`, `GLMLshots`, `GLMLatomic`,
`glmlrocket`, `GLMLmenu`, `glmlmyst`). After the comparison, the preload
texture name is assigned.

A progress sprite is advanced on a real-time deadline
(`_DAT_0092d190`), then the index is incremented and the state changes to 0x65
when the last entry was processed:

```c
// 008a60e0_FUN_008a60e0.c:3378-3385
bVar11 = SCARRY4(DAT_00908f24,1);
DAT_00908f24 = DAT_00908f24 + 1;
...
if (DAT_00908f20 < (int)DAT_00908f24) {
  DAT_00905354 = 0x65;
}
```
0x65 switches the loading sprite to `glmllogo` / `"logo"`, hides it, frees the
two temporary textures and enters the main menu (0x28).

### 5. RNG

The Delphi `Random` implementation is **not** `0x802b54`, `0x8057f8`, or
`thunk_00802898`:

* `FUN_00802b54` is `Round`: it converts the x87 `ST0` value with
  `ROUND` (`00802b54:6-10`).
* `FUN_008057f8` / `FUN_0080577c` are the 64-bit division/modulo helpers
  (`FUN_0080577c` is a 64-bit remainder loop; used by `008a1028`,
  `008b240c`, `008bdd54`, `008be488`).
* `thunk_FUN_00802898` is a Delphi range-check error thunk
  (`00802898:8` calls `FUN_0080284c`, which invokes the runtime error hook).

The actual LCG:

```c
// 0080317c_FUN_0080317c.c:3-8
undefined4 FUN_0080317c(uint param_1)
{
  DAT_008c2008 = DAT_008c2008 * 0x8088405 + 1;
  return (int)((ulonglong)param_1 * (ulonglong)DAT_008c2008 >> 0x20);
}
```
`FUN_0080317c(range)` is `Random(range)`: advance the seed, then return the
high 32 bits of `range * seed`. The multiplier is `0x08088405` =
134,775,813; increment = 1.

`FUN_00803198()` is `Random` with no range: it advances the same seed and
returns `seed * 2^-32` in `ST0`. The decompiled body shows only the seed
update; assembly at `0x8031ac-0x8031bb` does
`fld QWORD PTR [0x8c206c]`, `fild`, `fmulp`. `pe.py f64 0x8c206c` gives
`2.3283064365386963e-10` (`0x3df0000000000000`).

Initial seed: `FormCreate` calls `FUN_00802ad0()` at line 173, which writes:

```c
// 00802ad0_FUN_00802ad0.c:9-14
BVar1 = QueryPerformanceCounter(&local_8);
if (BVar1 == 0) {
  DAT_008c2008 = GetTickCount();
  return;
}
DAT_008c2008 = local_8.s.LowPart;
```
So the startup seed is the low 32 bits of `QueryPerformanceCounter`, or
`GetTickCount` if QPC fails. There is no fixed seed.

First consumers: `Random(20)+1` for random jobs (`008a60e0:476`) and
`Random(18)` for the menu track (`008c0828:18`).

## Constants

| Address | Type | Value | Meaning |
|---|---|---|---|
| `0x905354` | u8 | 100 (`0x64`) | initial loading state |
| `0x89d56c` | ext80 | 0.1 | `dt` clamp threshold in `00897ea8` |
| immediate `0x3f847ae147ae147b` | f64 | 0.01 | replacement `dt` when over 0.1 s |
| `0x8aa89c` | f32 | 0.5 | state 2 delay; state 0xcc delay |
| `0x8aa8a0` | f32 | 10.0 | accelerating-speed ramp duration |
| `0x8aa8a4` | f32 | 4.0 | crowd-sound delay when speech is on |
| `0x8aa8a8` | ext80 | 0.1 | crowd-sound delay when speech is off |
| `0x8aaa08` | ext80 | 0.6 | countdown step 3→2→1→go |
| `0x8aa9c8` | ext80 | 0.03 | setup-picker visual factor |
| `0x8aab68` | ext80 | 0.35 | welcome-speech delay |
| `0x8c206c` | f64 | 2.3283064365386963e-10 | `2^-32` for `Random` |
| immediate `0x08088405` | u32 | 134775813 | LCG multiplier |
| immediate `1` | u32 | 1 | LCG increment |
| `0x8aa9d4` | f32 | 1.0 | fade duration / offset |
| `0x8aaa6c` | f32 | 5.0 | width/height slope in states 0x0b–0x23 |
| `0x8aaa70` | f32 | 384.0 | sprite size base |
| `0x8aaa74` | f32 | 389.0 | sprite size base |
| `0x8aaa78` | f32 | 394.0 | sprite size base |
| immediate `0x280` | int | 640 | window/viewer width |
| immediate `0x1e0` | int | 480 | window/viewer height |
| immediate `0x59` | int | 89 | preload bar pixel span |
| immediate `0x117` | int | 279 | preload bar x origin |
| immediate `0x12c`/`0x12d` | int | 300/301 | preload bar y coordinates |
| immediate `0xff00` | TColor | green | preload bar border |
| immediate `0xa000` | TColor | dark green | preload bar fill |
| immediate `0xffff00` | TColor | yellow | dead yellow rectangle |

The `TColor` values are Delphi `$00BBGGRR` values; `0xff00` is pure green and
`0xa000` is dark green.

## Original quirks

* **The frame hook ignores its `deltaTime`/`newTime` arguments.** It re-reads
  the time object at `Form1+0x304`; the arguments passed by `GLCadencer` are
  discarded.
* **The state variable is a byte, not an int.** Ghidra's `int` is a type
  artifact; `FormCreate` emits `mov BYTE PTR ds:0x905354,0x64`.
* **The `0x0a…0x24` about/credits chain is unreachable.** The state table has
  handlers for it, but no store writes `0x0a`. The live “about” screen is
  state 0x37.
* **The yellow `PostRender` block never appears.** `0x908d80` is only ever
  cleared; `0x908d70/74/78/7c` are never written. The code for it is present
  but dead.
* **The green loading bar advances by one preload entry per frame**, not by a
  fixed time step; a fast machine loads the same number of textures per frame
  as a slow one, but finishes sooner because there are more frames.
* **Worms move during the countdown.** States 2, 200, 0xc9, 0xca, 0xcb and 0xcc
  all call the per-worm update.
* **`dt` is only clamped for movement.** Effects, bonuses and projectiles use
  raw frame time; a long frame can therefore move worms by at most 0.01 s but
  advance effect timers by the full delta.
* **13 worm objects are allocated, but only records 0..11 are players.**
  `FormCreate` loops to `0xd`; all gameplay loops use `0xc`.
* **State 6 decrements the “games” counter on every round**, including a draw.
  The counter is initialised from the score-limit index 0..5 as
  3, 10, 21, 50, 100, 1000.
* **Re-entering a round sets mana to 81.0**, not to a full 100.
* **The loading state is entered before any config is loaded**, so a broken
  config does not stop the preload screen; `FUN_008b9ae4` runs after all data
  tables at line 379.

## Open questions

* **Exact class of `Form1+0x304`.** The code treats it as a time source with
  `+0x58` enabled flag, `+0x68` current time, `+0x70` previous/offset and
  `+0x38` scale (`0088392c`, `00883dfc`). Whether this is `GLCadencer1` or a
  scene-owned timer cannot be settled from the decompiled body alone. Evidence
  needed: RTTI/DFM field map or a live debugger breakpoint on
  `FUN_0088392c`.
* **Camera and background colour.** No function in `FormCreate` sets a camera
  position or a viewer background colour. `TFORM1.dfm.txt` records
  `GLSceneViewer1.Buffer.BackgroundColor = clBlack` and
  `GLCamera1.TargetObject = DummyCube1`, but this is form data, not decompiled
  code. Evidence needed: decode the DFM binary blobs or a live capture.
* **Refresh rate / fixed timestep.** The cadence object drives
  `FUN_00896c10`; no code sets a fixed step. `TFORM1.dfm.txt` has
  `GLFullScreenViewer1.RefreshRate = 0`, but the actual presenter rate is not
  visible in the export.
* **`0x92d37d` / `0x92d37e` / `0x92d380`.** The code clearly delays
  `s_welcome.mp3` by 0.35 s after the first menu frame, but the two flags are
  only ever set in `FormCreate` and cleared in state 0x29. A live trace is
  needed to state which flag is “speech pending” and which is “first frame”.
* **Meaning of `0x92d144/150/15c/168/174`.** `FormCreate`/state 0 set them to 1;
  they are not otherwise read in this function. Evidence needed: HUD/team
  score code.

## Port impact

Rust: `main.rs` (window, 640x480 render target letterboxed into the window,
frame pacing), `app.rs` (`App::tick`, one call per displayed frame), `sim`
(`Phase`) and `marquee.rs`.

State mapping (the port has no byte-valued state variable):

| Original state | Port |
|---|---|
| 0x28 build menu, 0x29 menu, 0x37 about | `Screen::MainMenu` / `Screen::About` (`Phase::MainMenu`/`About`) |
| 0x2a..0x35 setup and pickers | `Screen::Setup` plus `ui::Modal` |
| 0 round start | `Game::start_round` |
| 2, 0xc8..0xcc | `Phase::GetReady`, `Phase::Countdown { index }` |
| 1 | `Phase::Playing` |
| 6, 8 | `Phase::RoundOver` |
| 6 to 7 (match end) | `Phase::MatchOver` |
| 4 | `App::abort_match` / result-screen "main menu" |
| 100, 101 loading | not ported (see below) |
| 0x0a..0x24 | unreachable in the original, not ported |

The port preserves: raw dt for effects with the `0.1 -> 0.01` replacement only
in `worm::physics_dt`; the countdown order and worm updates during it; worms
ticked at speed 15 before the round; the Delphi LCG; the 0.5 s `get_ready`
and 0.6 s countdown steps; mana 81.0 at round-over; score index -> 3/10/21/50/100/1000.

Deviations (`15_deviations.md`): no loading screen; frame dt is clamped to
0.05 s; the clock-derived seed; the cfg lives in the user config dir and is
read at start-up and on entering Setup and saved on every Setup change,
but not re-read at every round start (the same bytes unless edited externally);
window pacing (`WURMIEMANIA_FPS`, vsync otherwise) and letterboxing.

### Legacy-matching complexity

* `Phase::Countdown { index }` plus `GetReady` is five original states
  (2, 0xc8..0xcc) with separate timers and labels. Forced by the original
  timings (0.5/0.6/0.6/0.6/0.5 s) and by worms moving during them; a single
  timer would not reproduce the label/sound schedule. No simpler equivalent.
* `worm::physics_dt` keeps a `> 0.1 -> 0.01` replacement that `App::tick`'s
  0.05 s clamp makes unreachable in normal play. It is kept so `Game::update`
  alone (tests, sandbox) stays equal to the original for long frames.
* The welcome-speech deadline (0.35 s after the first menu frame) and the
  `crowd.mp3` deadline (4 s or 0.1 s) are one-shot timers on the wall clock /
  state clock, as in the original; they cannot be folded into the music
  sequencer because they are cancelled by leaving the state.
