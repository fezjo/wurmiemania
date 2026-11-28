# Config, data files and assets

Source: `analysis/decomp/decomp2/008b9ae4_FUN_008b9ae4.c`,
`008b9b5c_FUN_008b9b5c.c`, `008b996c_FUN_008b996c.c`,
`008b0164_FUN_008b0164.c`, `008c0b74_FUN_008c0b74.c`,
`008c0d28_FUN_008c0d28.c`, `008ba2e4_FUN_008ba2e4.c`,
`008bf900_FUN_008bf900.c`, `008bf6e8_FUN_008bf6e8.c`,
`008a60e0_FUN_008a60e0.c`, `008a2b20_FUN_008a2b20.c`,
`008b9bd4_FUN_008b9bd4.c`, `008b9e20_FUN_008b9e20.c`,
`008c0468_FUN_008c0468.c`, `008c0718_FUN_008c0718.c`.
Constants decoded with `analysis/tools/pe.py`; default bytes read from the
shipped files under `assets/original/`.

## Overview

`FormCreate` loads the data files in this order:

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

`wurmiemania.cfg` is loaded afterwards (`00895d90:379`). Each `.dat` loader
first calls `FUN_008bf900(name, "dat.pak")`, which extracts that member from
`pak\dat.pak` into the working directory; the loader then reads the extracted
file and calls `FUN_00809120(name)` (`DeleteFileA`) to remove it.

The config is a raw 164-byte image of `0x9084cc`. That address is in the BSS
section, so `pe.py dump` cannot read it from the EXE; the shipped
`assets/original/wurmiemania.cfg` is the actual initial image.

## Data layout

### `wurmiemania.cfg` — 164 bytes (`0xa4`)

| Offset | Type | Meaning | Evidence |
|---:|---|---|---|
| `0x00 + i*12 + 0` | u8 | player control type: 1 OFF, 2 human, 3 CPU IQ0, 4 CPU IQ10 | `008b9bd4:23`; labels `008a2b20:206-301` |
| `+1` | u8 | job code 1..20; `0xff` = random | `008a60e0:475-494`; `008a60e0:707-713` |
| `+2..+7` | u8[6] | no field access at these offsets in the export; all 0 in shipped cfg | shipped cfg |
| `+8` | u8 | Left key code | `008a60e0:529-535`; `008a60e0:2796` |
| `+9` | u8 | Right key code | `008a60e0:544-550`; `008a60e0:2846` |
| `+10` | u8 | Fire key code | `008a60e0:559-565`; `008a60e0:2896` |
| `+11` | u8 | team 1..4 | `008b9e20:41`; `008a60e0:3219` |

`i` is 0..11. The 13th allocated worm object has no cfg record.

Global tail, `0x90855c..0x90856f` (`0x9084cc + 0x90`):

| Addr | Off | Type | Shipped | Meaning | Evidence |
|---|---:|---|---:|---|---|
| `0x90855c` | 0x90 | u8 | 1 | bonus pickups enabled | `008a2b20:941-947`; toggle `008a60e0:2197-2208` |
| `0x90855d` | 0x91 | u8 | 1 | speed mode: 0 accelerating, nonzero constant | `008a2b20:948-965`; `008a60e0:855` |
| `0x90855e` | 0x92 | u8 | 3 | starting-position index 0..5 | `008a2b20:966-985`; picker `008a60e0:2962-2984` |
| `0x90855f` | 0x93 | u8 | 1 | show game number | `008a2b20:1040-1046`; `008a60e0:2381-2391` |
| `0x908560` | 0x94 | u8 | 1 | show game time | `008a2b20:1047-1053`; `008a60e0:2411-2421` |
| `0x908561` | 0x95 | u8 | 1 | show real time | `008a2b20:1054-1060`; `008a60e0:2423-2433` |
| `0x908562` | 0x96 | u8 | 1 | show score | `008a2b20:1061-1067`; `008a60e0:2185-2195` |
| `0x908563` | 0x97 | u8 | 1 | positions: 0 surprise, nonzero show | `008a2b20:1068-1076`; `008a60e0:2452-2462` |
| `0x908564` | 0x98 | u8 | 3 | score-limit index 0..5 → 3/10/21/50/100/1000 | `008a2b20:986-1005`; `008bbfe8:674-692` |
| `0x908565` | 0x99 | u8 | 2 | constant speed index 0..9 → 30..150 | `008a2b20:961-964`; `0089f56c` |
| `0x908566` | 0x9a | u8 | 4 | accelerating “from” speed index | `008a2b20:953-955` |
| `0x908567` | 0x9b | u8 | 2 | accelerating “to” speed index | `008a2b20:956-958` |
| `0x908568` | 0x9c | u8 | 1 | sound effects enabled | `008a2b20:1013-1019`; `008c0468:32` |
| `0x908569` | 0x9d | u8 | 1 | background effect enabled | `008a2b20:1006-1012`; `008a60e0:515` |
| `0x90856a` | 0x9e | u8 | 1 | speech enabled | `008a2b20:1027-1033`; `008a60e0:1070` |
| `0x90856b` | 0x9f | u8 | 1 | music enabled | `008a2b20:1020-1026`; `008c0718:31` |
| `0x90856c` | 0xa0 | u8 | 0 | stereo swap: 0 leftright, 1 rightleft | `008a2b20:1034-1039` |
| `0x90856d` | 0xa1 | u8 | 0x20 | not referenced | shipped cfg |
| `0x90856e` | 0xa2 | u8 | 0x20 | not referenced | shipped cfg |
| `0x90856f` | 0xa3 | u8 | 0x20 | not referenced | shipped cfg |

Shipped defaults, decoded from `assets/original/wurmiemania.cfg`:

| Slot | Type | Job | Left | Right | Fire | Team |
|---:|---:|---:|---:|---:|---:|---:|
| 0 | 2 human | 6 | 37 `0x25` `kleft` | 39 `0x27` `apostrof` | 40 `0x28` `down` | 1 |
| 1 | 2 human | 6 | 81 `0x51` `q` | 90 `0x5a` `z` | 65 `0x41` `a` | 1 |
| 2 | 1 off | 255 random | 37 | 39 | 40 | 2 |
| 3 | 1 off | 6 | 81 `q` | 69 `0x45` `e` | 87 `0x57` `w` | 2 |
| 4 | 1 off | 6 | 33 `0x21` `pgup` | 36 `0x24` `home` | 35 `0x23` `end` | 2 |
| 5 | 1 off | 6 | 55 `0x37` `7c` | 36 `home` | 96 `0x60` `num0` | 2 |
| 6 | 1 off | 6 | 65 `a` | 66 `0x42` `b` | 67 `0x43` `c` | 2 |
| 7 | 1 off | 6 | 27 `0x1b` `esc` | 47 `0x2f` `lomnitko` | 40 `down` | 2 |
| 8 | 1 off | 6 | 68 `0x44` `d` | 76 `0x4c` `l` | 40 | 2 |
| 9 | 1 off | 6 | 33 `pgup` | 36 `home` | 35 `end` | 2 |
| 10 | 1 off | 6 | 81 `q` | 90 `z` | 65 `a` | 2 |
| 11 | 1 off | 6 | 32 `0x20` `space` | 51 `0x33` `3c` | 40 `down` | 2 |

The key names above are the names from the shipped `keys.dat` table
(`0089f3e8` lookup), not VK names. Global defaults: bonus 1, constant speed,
starting position 3 (`proportional_random`), all HUD items shown, positions
shown, score limit 50, constant speed 50, accelerating from 70 to 50, sounds
on, background on, speech on, music on, stereo normal, padding `20 20 20`.

The score-limit index maps to the match length at HUD creation:

```c
// 008bbfe8_FUN_008bbfe8.c:674-692
  switch(DAT_00908564) {
  case 0:
    DAT_0092cf28 = 3;
    break;
  case 1:
    DAT_0092cf28 = 10;
    break;
  case 2:
    DAT_0092cf28 = 0x15;
    break;
  case 3:
    DAT_0092cf28 = 0x32;
    break;
  case 4:
    DAT_0092cf28 = 100;
    break;
  case 5:
    DAT_0092cf28 = 1000;
  }
```

The speed index maps to px/s in `0089f56c`:

```c
// 0089f56c_FUN_0089f56c.c:7-38
  switch(param_1) {
  case 0:
    local_c = 0x1e;
    break;
  case 1:
    local_c = 0x28;
    break;
  case 2:
    local_c = 0x32;
    break;
  case 3:
    local_c = 0x3c;
    break;
  case 4:
    local_c = 0x46;
    break;
  case 5:
    local_c = 0x50;
    break;
  case 6:
    local_c = 0x5a;
    break;
  case 7:
    local_c = 100;
    break;
  case 8:
    local_c = 0x78;
    break;
  case 9:
    local_c = 0x96;
  }
```

### Runtime tables

| Address | Record | Count/limit | Meaning |
|---|---|---|---|
| `0x908570` | u8 code + 4-byte string pointer, stride 8 | 256 | `keys.dat` code→name |
| `0x9054c8` | i32 count | — | number of `menu_items.dat` records |
| `0x9054cc` | string + i32 width + i32 height, stride 12 | 1024 (`>0x3ff` range error) | menu texture sizes |
| `0x910f28` | i32 id + 4-byte string pointer, stride 8 | 4096, cleared | `sounds.dat` |
| `0x92d118` | i32 | — | number of sound records |
| `0x918f28` | i32 id + string + 3×i32, stride 20 | 4096, cleared | `music.dat` |
| `0x92d11c` | i32 | — | number of music records |
| `0x908f28` | 4-byte library string + 4-byte texture string, stride 8 | 4096, cleared | `preload.dat` |
| `0x908f20` | i32 | — | last preload index (`count-1`) |

## Exact algorithm

### 1. Config load / save

Load:

```c
// 008b9ae4_FUN_008b9ae4.c:6-14
undefined4 local_150 [83];
FUN_00802e5c(local_150,"wurmiemania.cfg");
FUN_008034f0(local_150,1);
FUN_008028a4();
FUN_00802fb4(local_150,&DAT_009084cc,0xa4,(uint *)0x0);
FUN_008028a4();
FUN_00802ff4((undefined *)local_150);
```

Save:

```c
// 008b9b5c_FUN_008b9b5c.c:6-14
FUN_00802e5c(local_150,"wurmiemania.cfg");
FUN_0080350c(local_150,1);
FUN_008028a4();
FUN_00802fd4(local_150,&DAT_009084cc,0xa4,(uint *)0x0);
FUN_008028a4();
FUN_00802ff4((undefined *)local_150);
```

Both use record size 1 and transfer exactly `0xa4` bytes between the file and
the single global buffer at `0x9084cc`. There is no header, version, checksum,
length check, or validation. The result of Reset/BlockRead is not tested in
the decompiled body.

When it happens:

* Load: `FormCreate` (`00895d90:379`), every round start (`008a60e0:464`), and
  when entering Setup (`008a60e0:2157`).
* Save: every Setup mutation. Examples: back (`008a60e0:2213`), bonus toggle
  (`:2194`), speed mode (`:2207`), game number (`:2390`), player type
  (`:2620`), job (`:2749`), Left key (`:2801`), Right key (`:2851`), Fire key
  (`:2901`), starting position (`:2982`), score limit (`:3029`), constant
  speed (`:3073`), accelerating from/to (`:3117`, `:3161`), team (`:3224`).
  All successful mutations write the entire 164-byte block.

### 2. `keys.dat`

Format: two CRLF lines per entry, no header:

```
<decimal key code>
<display name>
```

Shipped file: 93 entries (186 newline-separated fields including the final
empty field after the last CRLF).

The table uses ASCII codes for printable punctuation, which collide with real
virtual-key codes (`46` is both `.` and Delete, `39` is both apostrophe and
Right, `96` is both backquote and Numpad0, `44` is both `,` and PrintScreen).
The port therefore binds OEM punctuation with the Windows `VK_OEM_*` codes and
uses its own fallback names; see `15_deviations.md`.

Loader:

```c
// 008b996c_FUN_008b996c.c:23-56
FUN_008bf900("keys.dat",(undefined4 *)"dat.pak");
FUN_00802e5c(local_1dc,"keys.dat");
FUN_00802bf8((undefined *)local_1dc);
...
while (local_8 != (byte *)0x0) {
  uVar1 = FUN_008035a4(local_8,&local_10);
  local_a = (undefined1)uVar1;
  (&DAT_00908570)[(uint)local_9 * 8] = local_a;
  ...
  uVar1 = FUN_00804988((int *)(&DAT_00908574 + (uint)local_9 * 8),(undefined4 *)local_8);
  ...
  FUN_0080334c((undefined *)local_1dc,(int *)&local_8);
  ...
}
FUN_00809120("keys.dat");
```

* The clear loop is a **byte** counter (`local_9`); it wraps 0→255→0, so 256
  entries are cleared.
* `FUN_008035a4` is Delphi `Val`/`StrToInt`: it skips spaces, accepts `+`/`-`,
  `$`/`0x`/`0X` hex, otherwise decimal, and returns the parsed low byte
  (`008035a4:24-88`).
* `FUN_0080334c` reads a whole line and `008033b8` consumes the CR/LF
  (`008033b8:8-20`).
* The string is stored via `FUN_00804988`, a Delphi string assignment
  (reference-counted copy).

Lookup and missing-entry handling:

```c
// 0089f3e8_FUN_0089f3e8.c:12-36
local_10 = 0xffffffff;
...
uVar1 = (uint)(byte)(&DAT_00908570)[uVar1 * 8];
} while (uVar1 != param_1);
...
FUN_00804988(piVar2,*(undefined4 **)(&DAT_00908574 + uVar1 * 8));
if (local_10 == 0xff) {
  FUN_00804988(param_2,(undefined4 *)&DAT_0089f46c);
}
```
If no code matches, the fallback string is `"f12"` at `0x89f46c`.

### 3. `menu_items.dat`

Format: three CRLF lines per record:

```
<texture/material name>
<width>
<height>
```

Shipped file: 234 records (`702` lines). Record layout is 12 bytes:

```c
// 008b0164_FUN_008b0164.c:642-699
FUN_008bf900("menu_items.dat",(undefined4 *)"dat.pak");
FUN_00802e5c(local_22c,"menu_items.dat");
...
DAT_009054c8 = 0;
FUN_0080334c((undefined *)local_22c,(int *)&local_10);
...
while (local_10 != (uint *)0x0) {
  ...
  FUN_00804988(&DAT_009054cc + uVar5,local_10);
  ...
  uVar5 = FUN_00803268((undefined *)local_22c);
  ...
  (&DAT_009054d0)[iVar6] = uVar5;
  ...
  uVar5 = FUN_00803268((undefined *)local_22c);
  ...
  (&DAT_009054d4)[iVar6] = uVar5;
  ...
  DAT_009054c8 = DAT_009054c8 + 1;
  ...
}
FUN_00809120("menu_items.dat");
```

* `+0` = Delphi string pointer (texture/material name).
* `+4` = width (`DAT_009054d0 + count*12`).
* `+8` = height (`DAT_009054d4 + count*12`).
* `FUN_00803268` reads an integer token up to whitespace and calls the same
  `Val` helper (`00803268:10-38`).
* Count is `DAT_009054c8`; more than 1023 records raises a range-check error
  because the index is checked against `0x3ff` (`008b0164:651-658`).
* There is no fallback for a missing texture; the menu code later assigns the
  name to a material library (`008a60e0:1950-1961`).

### 4. `sounds.dat`

Format: two CRLF lines per entry:

```
<id>
<file name>
```

Shipped file: 42 entries, ids 2..43. Record 8 bytes:

```c
// 008c0b74_FUN_008c0b74.c:23-71
FUN_008bf900("sounds.dat",(undefined4 *)"dat.pak");
FUN_00802e5c(local_1e0,"sounds.dat");
...
FUN_00804934((int *)(&DAT_00910f2c + uVar1 * 8));
...
while (local_8 != (byte *)0x0) {
  local_10 = FUN_008035a4(local_8,&local_14);
  ...
  *(uint *)(&DAT_00910f28 + uVar1 * 8) = local_10;
  ...
  FUN_00804988((int *)(&DAT_00910f2c + uVar1 * 8),(undefined4 *)local_8);
  ...
}
DAT_0092d118 = local_c;
```
* `+0` = integer id (`0x910f28 + i*8`).
* `+4` = file-name string (`0x910f2c + i*8`).
* 4096 slots are cleared at start-up (`local_c != 0x1000`); the loader allows
  up to index `0xfff`.
* Playback searches by **file name**, then uses the id to select an object:

  ```c
  // 008c0468_FUN_008c0468.c:45-61
  FUN_00804d40(puVar2,*(uint **)(&DAT_00910f2c + uVar1 * 8));
  if ((bool)uVar5) {
    ...
    local_14 = *(uint *)(&DAT_00910f28 + uVar1 * 8);
    break;
  }
  ```
  The id is range-checked against `0x7f` before indexing `0x8c87b8`
  (`008c0468:70-75`). Missing names simply play nothing; `local_15` stays
  false.

### 5. `music.dat`

Format: **six** CRLF lines per record; the sixth line is a blank separator and
is read but not stored:

```
<id>
<file name>
<int 1>
<int 2>
<int 3>
<blank>
```

Shipped file: 20 records. Record 20 bytes:

```c
// 008c0d28_FUN_008c0d28.c:25-131
FUN_008bf900("music.dat",(undefined4 *)"dat.pak");
FUN_00802e5c(local_1e4,"music.dat");
...
while (local_8 != (byte *)0x0) {
  local_10 = FUN_008035a4(local_8,&local_14);
  ...
  *(uint *)(&DAT_00918f28 + uVar2 * 4) = local_10;
  ...
  FUN_00804988((int *)(&DAT_00918f2c + uVar2 * 4),(undefined4 *)local_8);
  ...
  local_18 = FUN_008035a4(local_8,&local_14);
  ...
  *(uint *)(&DAT_00918f30 + uVar2 * 4) = local_18;
  ...
  local_18 = FUN_008035a4(local_8,&local_14);
  ...
  *(uint *)(&DAT_00918f34 + uVar2 * 4) = local_18;
  ...
  local_18 = FUN_008035a4(local_8,&local_14);
  ...
  *(uint *)(&DAT_00918f38 + uVar2 * 4) = local_18;
  ...
  /* next read is the ignored blank separator */
  FUN_0080334c((undefined *)local_1e4,(int *)&local_8);
  ...
}
DAT_0092d11c = local_c;
```
* `+0` = id (`0x918f28 + i*20`).
* `+4` = file-name string.
* `+8`, `+12`, `+16` = three integer timing values. `008c1010` multiplies
  `+8` and `+12` by 1000 and passes them to `BASS_ChannelSlideAttributes`
  (`008c1010:43-50`, `:74-81`); `+16` is added to the current time as a
  deadline (`008c1010:59`, `:91`).
* 4096 slots are cleared; ids are checked against `0x1f` before indexing
  `0x8c89b8` (`008bfda8:148-153`, `008c1010:22-25`).
* Missing names are ignored: `008c0718` only sets the pending-track globals
  when it finds a match (`008c0718:57-79`).

### 6. `preload.dat`

Format: two CRLF lines per entry, **texture first, library second**:

```
<texture/material name>
<material library name>
```

Shipped file: 176 entries. Record 8 bytes:

```c
// 008ba2e4_FUN_008ba2e4.c:27-75
DAT_00908f24 = 0;
FUN_008bf900("preload.dat",(undefined4 *)"dat.pak");
FUN_00802e5c(local_1e0,"preload.dat");
...
while (local_10 != (undefined4 *)0x0) {
  ...
  FUN_00804988((int *)(&DAT_00908f2c + uVar1 * 8),local_10);
  ...
  uVar1 = FUN_00804988((int *)(&DAT_00908f28 + uVar1 * 8),local_10);
  ...
}
```

* `+0` = library string (`0x908f28 + i*8`).
* `+4` = texture string (`0x908f2c + i*8`).
* After loading the file, all `menu_items.dat` textures are appended with the
  library name `"GLMLmenu"`:

  ```c
  // 008ba2e4_FUN_008ba2e4.c:76-113
  if (0 < DAT_009054c8) {
    ...
      FUN_00804988((int *)(&DAT_00908f28 + uVar1 * 8),(undefined4 *)"GLMLmenu");
      ...
      uVar1 = FUN_00804988(piVar2,(undefined4 *)(&DAT_009054cc)[iVar3]);
      ...
  }
  ```
  This duplicates any menu texture already listed in `preload.dat`.
* The final count is stored as `DAT_00908f20 = local_8 - 1`; an empty list
  gives `-1` (`008ba2e4:116-120`).
* State 100 consumes one entry per frame and compares `+0` against the eight
  library names; see `01_boot_and_frame.md` §4.7. The actual material name
  assigned is `+4` (`008a60e0:3289-3360`).

### 7. Material libraries and BMP loading

`FormCreate` has the form's material-library components at
`Form1+0x314..0x338` (ten libraries in the DFM). `008b0164` loads/configures
the `GLML1`, `glmllogo`, `glmlmania`, `GLMLatomic`, `GLMLrocket`, `GLMLmenu`,
`glmlmyst` and `GLMLtele` libraries; `GLMLshots` is loaded through
`FUN_008b0074` and `GLMLloading` is used by state 100 but has no BMP-loading
call in `008b0164`. State 100 only compares the eight names that occur in
`preload.dat`. The bindings start as follows:

```c
// 008b0164_FUN_008b0164.c:150-156
FUN_008799ac(*(int *)(DAT_008c87b4 + 0x314),(uint *)"empty",local_c);
...
FUN_00879894(*(int *)(DAT_008c87b4 + 0x318),(uint *)&DAT_008b1a44,(uint *)"logo.bmp",'\x01');
FUN_00809120("logo.bmp");
...
FUN_00879894(*(int *)(DAT_008c87b4 + 0x31c),(uint *)"mania",(uint *)"wurmiemania.bmp",'\x01');
FUN_00809120("wurmiemania.bmp");
```

`FUN_008b0074(name, bmp)` loads into `Form1+0x320` (`GLMLshots`):

```c
// 008b0074_FUN_008b0074.c:24-27
FUN_008bf6e8();
uVar1 = 1;
FUN_00879894(*(int *)(DAT_008c87b4 + 800),local_8,local_c,'\x01');
FUN_00809120((undefined *)local_c);
```
`800` decimal = `0x320`. `FUN_008b00ec` does the same into `Form1+0x330`
(`glmlmyst`) (`008b00ec:24-27`). The library mapping and example material
names:

| Form field | Library | Loaded/used examples | Evidence |
|---|---|---|---|
| `+0x314` | `GLML1` | `"empty"` placeholder | `008b0164:150`; `008a60e0:3289` |
| `+0x318` | `glmllogo` | `logo.bmp` | `008b0164:152`; `008a60e0:3298` |
| `+0x31c` | `glmlmania` | `mania` from `wurmiemania.bmp` | `008b0164:156`; `008a60e0:3307` |
| `+0x320` | `GLMLshots` | `rip`, `shot`, `fire_ball`, `tripple`, `laserv`, `laserh`, `rocket1..3`, `target`, `digger1..3`, `s_bomb_1..3`, `x_bomb_1..4` | `008b0164:245-317`; `008b0074:26`; `008a60e0:3316` |
| `+0x324` | `GLMLatomic` | generated atomic frames, loop 1..50 | `008b0164:380-407`; `008a60e0:3325` |
| `+0x328` | `glmlrocket` | generated rocket frames, loop 0..24 | `008b0164:450-469`; `008a60e0:3334` |
| `+0x32c` | `GLMLmenu` | every `menu_items.dat` texture | `008ba2e4:89`; `008a60e0:3343` |
| `+0x330` | `glmlmyst` | generated frames 0..47 plus `bomb1..3`, `cherry1..2`, `fire1..3`, `heart1..2`, `poison1..2`, `b_up`, `b_down`, `b_digger`, `b_xonix`, `b_no_rocket`, `b_no_virus` | `008b0164:500-545`; `008b00ec:26`; `008a60e0:3352` |
| `+0x334` | `GLMLtele` | `tele0..tele23` (prefix `"tele"` plus 0..0x17) | `008b0164:591-609`; DFM `GLMLtele` |
| `+0x338` | `GLMLloading` | loading-screen glyphs; used with `DAT_0092d188/18c` | `008a60e0:3258-3278`; DFM `GLMLloading` |

`preload.dat` uses only the eight names `GLML1`, `glmllogo`, `glmlmania`,
`GLMLshots`, `GLMLatomic`, `glmlrocket`, `GLMLmenu`, `glmlmyst`; state 100
does not compare `GLMLtele` or `GLMLloading`.

Naming convention: the material name is normally the file stem; e.g.
`"rocket1"` → `"rocket1.bmp"`, `"rip"` → `"rip.bmp"`. The loader deletes the
BMP after loading (`FUN_00809120`), so the working directory does not keep the
extracted bitmap.

Transparency/alpha: the decompiled loaders show no colour-key or alpha-test
parameter; `FUN_00879894` receives only a boolean-like `param_4` (all call
sites pass a nonzero char: `'\x01'` or `-0xc`) and sets material/texture flags:

```c
// 00879894_FUN_00879894.c:23-29
puVar1 = (undefined4 *)FUN_00878b4c(*(int **)(param_1 + 0x34),0,param_3);
FUN_008787b4(puVar1,param_2);
piVar2 = (int *)FUN_008777a4(puVar1[6]);
FUN_00875fa4(piVar2,'\x05');
FUN_00875f94(piVar2,'\x01');
FUN_00875fb4(piVar2,'\x01');
FUN_00875fc4(piVar2,'\0');
```
The flag names are not recoverable from this export. The only opacity-like
writes in boot are to a six-float material array:

```c
// 00895d90_FUN_00895d90.c:281-288
FUN_0087418c(*(int **)(iVar5 + 0x68),3,extraout_ECX_15,1.0);
FUN_0087418c(*(int **)(iVar5 + 0x68),0,extraout_ECX_16,1.0);
FUN_0087418c(*(int **)(iVar5 + 0x68),2,extraout_ECX_17,0.0);
FUN_0087418c(*(int **)(iVar5 + 0x68),1,extraout_ECX_18,1.0);
...
FUN_0087418c(*(int **)(iVar5 + 0x6c),3,extraout_ECX_29,1.0);
FUN_0087418c(*(int **)(iVar5 + 0x6c),0,extraout_ECX_30,0.0);
FUN_0087418c(*(int **)(iVar5 + 0x6c),2,extraout_ECX_31,0.0);
FUN_0087418c(*(int **)(iVar5 + 0x6c),1,extraout_ECX_32,1.0);
```
`FUN_0087418c` writes `float` index `param_2` of the six-float block at
`material+0x18` (`0087418c:6-8`). Both worm materials have index 3 set to
1.0. If this is GLScene's RGBA array, both are fully opaque; the export does
not name the array.

### 8. RAR extraction (`FUN_008bf900`, `FUN_008bf6e8`)

`FUN_008bf900(member, pak)` builds `"pak\" + pak`, opens it with
`RAROpenArchive`, sets the password, scans headers, compares the member name,
and extracts with `RARProcessFile` (op 2), then closes the archive:

```c
// 008bf900_FUN_008bf900.c:59-75
FUN_00804c40(local_24,(undefined4 *)&DAT_008bfb04,local_c);
...
local_28 = local_4284[0];
local_10 = (int *)RAROpenArchive();
...
RARSetPassword();
...
local_14 = RARReadHeader();
while ((local_14 == 0 && (uVar4 = local_29 == '\0', (bool)uVar4))) {
...
  local_18 = RARProcessFile();
...
}
RARCloseArchive();
```
`DAT_008bfb04` is the literal `"pak\"`; the password is
`"rkgotb35zie7kua402"` at `0x8bfb14` (`pe.py str`). `FUN_008bf6e8` is the same
pattern for `pak\gfx.pak` (`008bf6e8:55`, password at `008bf8ec`) and is
called before each BMP material load. The decompiler loses the result of the
name comparison; assembly shows the equality branch around `0x8bfa5d`.

The loaders then open the extracted file, read it, and delete it with
`FUN_00809120` (`DeleteFileA`, `00809120:9-10`). Startup therefore leaves no
`keys.dat`, `menu_items.dat`, `sounds.dat`, `music.dat`, or `preload.dat`
behind.

## Constants

| Address / literal | Type | Value | Meaning |
|---|---|---|---|
| `"wurmiemania.cfg"` | string | — | config file name |
| `0xa4` | int | 164 | config image size |
| `0x100` | int | 256 | number of key-table slots cleared |
| `0x908570`/`0x908574` | base | — | key code/name arrays, stride 8 |
| `0x3ff` | int | 1023 | menu-item index limit |
| `0x9054c8` | i32 | — | menu-item count |
| `0x9054cc` | base | — | menu records, stride 12 |
| `0x1000` | int | 4096 | sound/music/preload slot count cleared |
| `0xfff` | int | 4095 | maximum data index |
| `0x910f28` | base | — | sound records, stride 8 |
| `0x918f28` | base | — | music records, stride 20 |
| `0x908f28` | base | — | preload records, stride 8 |
| `0x7f` | int | 127 | sound id range check |
| `0x1f` | int | 31 | music id range check |
| `0x20` | byte | 32 | config padding byte |
| `"pak\"` @ `0x8bfb04` | string | — | archive directory prefix |
| `"dat.pak"` | string | — | data archive name |
| `"gfx.pak"` | string | — | graphics archive name |
| `"rkgotb35zie7kua402"` @ `0x8bfb14` | string | — | RAR password |
| score index 0..5 | int | 3, 10, 21, 50, 100, 1000 | match length from `0x908564` |
| speed index 0..9 | int | 30, 40, 50, 60, 70, 80, 90, 100, 120, 150 | px/s from `0x908565..0x908567` |

## Original quirks

* **The config is a raw BSS image, not a structured file.** `0x9084cc` is in
  `.bss`; load/save use `BlockRead`/`BlockWrite` of 164 bytes. There is no
  header, version, checksum, or per-field validation.
* **The “games” counter is the score limit.** `0x908564` is labelled
  `score_limit` in the setup screen and maps to 3/10/21/50/100/1000; state 6
  decrements it once per round.
* **`0x908563` is “positions” but only shows/hides the starting-position
  indicator.** The actual position algorithm is `0x90855e`.
* **`0x90855d` is inverted-looking:** zero means accelerating, nonzero means
  constant. The shipped value is 1.
* **The accelerating speed indices are ignored while the mode is constant.**
  Shipped `from=70`, `to=50`, but the game uses constant 50.
* **`music.dat` has a sixth, unused blank line per record.** The loader reads
  and discards it; a file without blank separators would desynchronise the
  parse.
* **`preload.dat` is texture-first, library-second**, the opposite of the
  in-memory record order (`+0` library, `+4` texture).
* **All `menu_items.dat` textures are appended to the preload list with
  `GLMLmenu`**, even when already present in `preload.dat`; duplicates are
  loaded twice.
* **Sound/music ids are much smaller than the table capacities.** The loader
  accepts up to 4096 entries, but playback range-checks sound id `< 0x80` and
  music id `< 0x20`; a file with larger ids would raise a range-check error
  when that entry is played.
* **Missing sound/music names are silent.** The lookup functions simply do
  nothing when no name matches.
* **Unknown key codes display as `"f12"`.** The actual input still uses the
  raw code; only the label is wrong.
* **The extracted `.dat`/BMP files are deleted after loading.** Re-running the
  game with the archive missing cannot work even if the extracted files exist
  from a previous run.
* **The three config padding bytes are `0x20`, not zero.** They are preserved
  by the raw save.

## Open questions

* **Missing/short `wurmiemania.cfg`.** The decompiled loader does not check
  Reset or BlockRead results. Whether the game raises a Delphi I/O exception,
  leaves the BSS zeroed, or partially overwrites the buffer needs a live test
  (or the VCL I/O error path). Evidence needed: run with the file removed and
  capture the exception dialog.
* **Exact semantics of the six-float material array.** `FUN_0087418c` writes
  indices 0..3 and 3 is set to 1.0 on both worm materials. The export does not
  identify whether index 3 is alpha, emission, or another GLScene property.
  Evidence needed: GLScene class layout or a live material inspector.
* **`FUN_00879894` parameter 4.** All call sites pass a nonzero char
  (`'\x01'` or `-0xc`), but the branch meanings are `008726e8` vs `008727d8`
  class pointers; the parameter's name is not recoverable. Evidence needed:
  RTTI or a material dump.
* **`FUN_008bf6e8` member selection.** It opens `pak\gfx.pak` with no visible
  argument; the decompiler loses the comparison target. It is called before
  each BMP load, so it either extracts one named member or all members.
  Evidence needed: disassembly of the comparison branch or a live trace of
  files created in the working directory.
* **Sound id semantics.** The id selects a preallocated object at `0x8c87b8`,
  but the object class and why 128 slots exist are not visible. Evidence
  needed: RTTI of `PTR_PTR_00817348` or a debugger watch on the array.
* **Config write durability.** `FUN_008b9b5c` calls `Rewrite`/`BlockWrite` and
  closes the file; whether Delphi flushes to disk before the process exits is
  not visible. Evidence needed: VCL source for the installed Delphi version or
  a crash-during-save test.
* **`music.dat` field names.** The three integers are used as two
  millisecond slide times and one deadline offset (`008c1010`), but their
  intended musical meaning (fade-in, fade-out, loop delay) is not named in the
  export.

## Port impact

Rust: `sim/settings.rs` (164-byte image, 188-byte extension, load/save and
paths), `dat.rs` (the five parsers), `keymap.rs` (code to name, `"f12"`
fallback), `assets.rs` + `bin/prepare_assets.rs` (BMP to PNG, manifest, colour
key), `audio.rs` / `music.rs` (name-keyed lookup).

The port preserves:

* the 164-byte layout and shipped defaults (a 188-byte 14-player file is
  written; `15_deviations.md`),
* score-limit index -> 3/10/21/50/100/1000 and speed index -> 30..150,
* the `0xff` random-job sentinel and `Random(20)+1` resolution,
* the line layouts: keys 2, menu_items 3, sounds 2, music 6 with a discarded
  blank (the last record may lack it), preload texture-first,
* missing sound/music names being silent,
* saving after every Setup mutation.

Differences:

* The original extracts `pak\dat.pak` / `gfx.pak` (RAR, password-protected) at
  start-up and deletes the files; the port reads the already extracted
  `assets/original/dat` files and PNGs converted once by `prepare_assets`.
* `preload.dat` and the material libraries are not used at run time (no
  loading screen, `15_deviations.md`); the sprites are loaded eagerly from the
  manifest. `prepare_assets` only cross-checks `preload.dat`.
* `keys.dat` is parsed as strict decimal; the original `Val` also accepts
  `$`/`0x` hex and signs, which the shipped file does not use.
* `sounds.dat` ids are not used: the port plays by file name only.
* The cfg path is `--config`/`WURMIEMANIA_CFG`/XDG, never the install dir.

### Legacy-matching complexity

* `assets.rs::texture_from_entry`: the colour key (top-left pixel), the
  opaque bonus icons and the brightness-alpha rule for `shot`, `fire_ball`,
  `mystNN` and `atomicNNN`. The original sets material/texture flags in
  `FUN_00879894` that the export does not name; the port reproduces the
  look per sprite. A simpler
  equivalent is baking the alpha into the PNGs in `prepare_assets` (would
  remove the runtime name rules but changes the "PNG is exact RGB" invariant).
* `dat.rs::records(pad_last)`: only for `music.dat`, whose final record lacks
  the sixth (blank) line in the shipped file; the original reads it through
  the end of the file. Simpler equivalent: none short of editing the data.
* `bmp.rs`: a tolerant reader that ignores the stale `bfSize` and reads the
  fourth byte of 32-bit BI_RGB items as alpha (what the original loader does with it
  is not visible in the export). Standard decoders reject or drop it; no
  simpler equivalent.
