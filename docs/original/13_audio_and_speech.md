# Audio, music and speech

Source: `analysis/decomp/decomp2/*.c`, constants via
`analysis/tools/pe.py`. BASS call arguments that Ghidra dropped were recovered
with `objdump -D` at the same VA; those are marked `(disasm 0x...)`.

Audio uses BASS (the executable's version check expects `0x00010002`): one
music channel plus 20 stream channels. There are no 3D calls, no distance
attenuation and no per-sound volume; the only spatial parameter is a stereo pan
derived from the source's world X coordinate. Speech is just an ordinary sound
stream forced to pan 0.

## Overview

FormCreate (`FUN_00895d90`) creates the index tables, initialises BASS, and
loads the audio payloads:

```c
// 00895d90_FUN_00895d90.c:368-372
FUN_008c0b74();          // parse sounds.dat
FUN_008c0d28();          // parse music.dat
FUN_008c02c0(...);       // BASS_GetVersion / BASS_Init / load sound payloads
FUN_008c0358();          // load music payloads
```

Every frame the GLScene frame hook calls the music state machine:

```c
// 00896c10_FUN_00896c10.c:47-49
FUN_0083a0dc(..., puStack_10);   // 20 BASS_ChannelIsActive debug entries
FUN_008b41b0();
FUN_008c1010();                  // music request/fade/stop state machine
```

The frame hook also loops BASS_ChannelIsActive over 20 sound slots
(`00896c10:34-46`) only to build a debug string.

## Data layout

### Index files

`assets/original/dat/sounds.dat` (CRLF, 42 records):

```
2
laser.mp3
3
atomovka.mp3
...
43
s_winner.mp3
```

Each record is `numeric id` + `filename`. The id indexes the extracted audio
payload table; it is **not** the array index.

`assets/original/dat/music.dat` (CRLF, 20 records, blank line between records):

```
1
dlz-i1rm.xm
1
2
42

2
poppia.xm
1
2
47
...
```

Fields per record: `id`, `filename`, `fade-in seconds`, `fade-out seconds`,
`play duration seconds`.

Both index files are extracted from `dat.pak` at startup:
`FUN_008bf900("sounds.dat","dat.pak")` (`008c0b74:23`) and
`FUN_008bf900("music.dat","dat.pak")` (`008c0d28:25`).

### Runtime tables

| Address | Meaning |
|---|---|
| `DAT_00910f28` | sounds.dat record, 8 bytes: `+0` numeric id, `+4` name list |
| `DAT_0092d118` | number of sound records (42) |
| `DAT_008c87b8` | 128 sound payload memory-stream objects, indexed by sounds.dat id |
| `DAT_008c89b8` | 32 music payload memory-stream objects, indexed by music.dat id |
| `DAT_0092d3a4` | 20 sound stream handles |
| `DAT_00918f28` | music.dat record, 20 bytes: `+0` id, `+4` name, `+8` fade-in, `+0xc` fade-out, `+0x10` duration |
| `DAT_0092d11c` | number of music records (20) |
| `DAT_0092d424` | current music handle |
| `DAT_0092d12c` | music state: 0 idle, 1 playing, 2 fading out, 3 crossfading |
| `DAT_0092d138` | music channel active bool |
| `DAT_0092d139` | music request pending |
| `DAT_0092d13c` | requested music payload id |
| `DAT_0092d140` | requested music table index |
| `DAT_0092d130` | next music timer (double, seconds) |
| `DAT_008c8a38` | audio initialised flag |
| `DAT_00908568` | sound-effects enabled |
| `DAT_0090856a` | speech enabled |
| `DAT_0090856b` | music enabled |
| `DAT_0090856c` | stereo swap (0 = `leftright`, 1 = `rightleft`) |

## Initialisation and failure

```c
// 008c02c0_FUN_008c02c0.c:20-32
DAT_008c8a38 = '\x01';
uVar1 = FUN_00807604(2, 1);          // (2 & 0xffff) | (1 << 16) = 0x00010002
uVar2 = BASS_GetVersion();
if (uVar1 != uVar2) DAT_008c8a38 = '\0';
iVar3 = BASS_Init();
if (iVar3 == 0) DAT_008c8a38 = '\0';
if ((DAT_008c8a38 != '\0') && (0 < DAT_0092d118))
  FUN_008bfb28();                    // extract/load sound payloads
```

`BASS_Init` arguments (disasm 0x8c0300-0x8c030d):

```c
BASS_Init(1, 44100, 0, 0, 0);
```

version check target is exactly `0x00010002`.

`FUN_008c0358` loads the music payloads only if audio is up and the music table
is non-empty:

```c
// 008c0358_FUN_008c0358.c:17-19
if ((DAT_008c8a38 != '\0') && (0 < DAT_0092d11c))
  FUN_008bfda8();
```

If either check fails:

* `DAT_008c8a38 = 0`,
* `FUN_008c0468` (sound), `FUN_008c0718` (music) and `FUN_008c03fc` (speech)
  do nothing,
* no sound/music payloads are loaded,
* no message box or other user-visible error is produced.

The per-frame `FUN_008c1010` does **not** check `DAT_008c8a38`; it still calls
`BASS_ChannelIsActive` with the zero handle `DAT_0092d424`. What the shipped
BASS returns for handle 0 is not verified here; the state machine then either
stays idle or stops immediately (no load is requested because no game code
posts a request when audio is down).

## Sound-effect playback

### `FUN_008c0674(name)` — positional entry

Ghidra shows only the filename, but the caller pushes a 64-bit double (the
source world X) before the call; the function is `stdcall` with one 8-byte
stack argument (`ret $8` at 0x8c070a). It converts X to pan:

```c
// 008c0674_FUN_008c0674.c:25-42 ; disasm 0x8c0693-0x8c06e5
x = *(double *)(ebp + 8);
pan = Round(x * 200.0f / 608.0f) - 100;
if (pan < -100) pan = -100;
if (pan >  100) pan =  100;
FUN_008c0468(name, pan);
```

Exact constants: `200.0` f32 at `0x8c0710`, `608.0` f32 at `0x8c0714`.
Thus `x = 0` → `-100` (hard left), `x = 608` → `+100` (hard right),
`x = 304` → `0`.

Callers pass the worm/entity X. Examples from `FUN_00897ea8`:

```asm
; 0x898194 (reverser sound after swapping positions)
mov   -0xc(%ebp),%eax
push  0x24(%eax)
push  0x20(%eax)          ; double at worm+0x20
mov   $0x89d59c,%eax      ; "reverser.mp3"
call  0x8c0674

; 0x898a14 (multiplier sound)
mov   0x905370(,%eax,4),%eax
push  0x34(%eax)
push  0x30(%eax)          ; double at worm+0x30
mov   $0x89d610,%eax      ; "multiplier.mp3"
call  0x8c0674
```

`+0x20/+0x28` is the position at frame start and `+0x30/+0x38` the current
position (`00897ea8:329-345`); individual call sites use one or the other.

Sounds fired from UI/menu code call `FUN_008c0468(name, 0)` directly, so they
are centred.

### `FUN_008c0468(name, pan)` — stream player

```c
// 008c0468_FUN_008c0468.c:32
if (DAT_008c8a38 && DAT_0092d118 > 0 && DAT_00908568) {
  // linear search of sounds.dat records for name -> id, index
  // find a free channel among slots 0..19
  // BASS_StreamCreateFile(TRUE, payload, 0, length, 0x40000)
  // BASS_ChannelSetAttributes(handle, -1, -1, pan)
  // BASS_ChannelPlay(handle, -1)
}
```

The BASS arguments from disasm:

```c
// 0x8c054a-0x8c058d
BASS_StreamCreateFile(TRUE, data_ptr, 0, data_len, 0x40000);

// 0x8c05e6-0x8c060b (stereo swap on, pan != -101)
BASS_ChannelSetAttributes(handle, -1, -1, -pan);
// 0x8c0612-0x8c062f (stereo swap off)
BASS_ChannelSetAttributes(handle, -1, -1, pan);
// 0x8c05c2-0x8c05df (pan == -101 special case)
BASS_ChannelSetAttributes(handle, -1, -1, -101);

// 0x8c0634-0x8c064b
BASS_ChannelPlay(handle, -1);
```

Flag `0x40000` is the raw BASS flag used for every stream; no loop flag is
set. `-1` frequency/volume means "leave unchanged" (BASS convention), so the
sound volume is the BASS default (100); only pan is positional.

Channel allocation (`FUN_008c03ac`): scan `DAT_0092d3a4[0..19]`, return the
first slot whose `BASS_ChannelIsActive` is 0, else `-1`. With all 20 busy the
sound is silently dropped.

The name must exist in sounds.dat; otherwise no sound is produced.

### `FUN_008c03fc(name)` — speech

```c
// 008c03fc_FUN_008c03fc.c:19-24
if (DAT_0090856a != '\0') {           // speech enabled
  local_9 = DAT_00908568;             // save sound-effects flag
  DAT_00908568 = 1;                   // force sounds on for this call
  FUN_008c0468(name, 0);              // pan 0 = centre
  DAT_00908568 = local_9;
}
```

Speech uses the same 20 stream slots and the same sounds.dat records as sound
effects; it is not a separate subsystem. It plays even when sound effects are
switched off, as long as speech is on.

## Music

### `FUN_008c0718(name, 0)` — request a track

```c
// 008c0718_FUN_008c0718.c:31-79
if (DAT_008c8a38 && DAT_0092d11c > 0 && DAT_0090856b) {
  // linear search of music.dat records for name
  // on match: request_id   = record.id;
  //           request_slot = record_index;
  DAT_0092d139 = 1;
  DAT_0092d13c = id;
  DAT_0092d140 = slot;
}
```

This only posts a request. Loading/fading/stopping happens in the per-frame
`FUN_008c1010`.

### `FUN_008c1010` — music state machine

State 0 (idle / load pending):

```c
// 008c1010_FUN_008c1010.c:18-61 ; disasm 0x8c1088-0x8c117c
BASS_MusicLoad(TRUE, payload, 0, data_len, 0x40000, 0);
BASS_ChannelSetAttributes(handle, -1, 0, -101);   // start at volume 0
BASS_ChannelPlay(handle, -1);
BASS_ChannelSlideAttributes(handle, -1, 75, -101, fade_in * 1000);
timer = now + duration_seconds;
state = 1;
```

Exact values: target volume `75`, pan `-101`, fade time
`fade_in_seconds * 1000` (music.dat stores 1 and 2, so 1000 ms / 2000 ms).

State 1 (playing):

```c
// 008c1010_FUN_008c1010.c:64-98 ; disasm 0x8c119f-0x8c126c
if (active && now > timer) {
  BASS_ChannelSlideAttributes(handle, -1, 0, -101, fade_out * 1000);
  state = 2;
  timer = now + fade_out_seconds;
}
if (active && request_pending) {
  BASS_ChannelSlideAttributes(handle, -1, 0, -101, 1000);
  state = 3;
  timer = now + 1.0;
}
```

State 2 (fade-out finished):

```c
// 008c1010_FUN_008c1010.c:100-105
if (active && now > timer) BASS_ChannelStop(handle);
```

State 3 (crossfade finished):

```c
// 008c1010_FUN_008c1010.c:106-108
if (active && now > timer) BASS_ChannelStop(handle);
```

At the top of every call:

```c
// 008c1010_FUN_008c1010.c:13-17
active = BASS_ChannelIsActive(handle) != 0;
if (!active && request_pending) state = 0;
```

So a request arriving while playing fades the current track to silence over
1.0 s, stops it, then state 0 loads the new track. A request arriving while
nothing is playing loads immediately. Music is timed by the music.dat
`duration` field, not by the real module length; the only BASS flag passed is
`0x40000` (see Open questions for its exact name in this BASS build).

### `FUN_008c0828` — random track

```c
// 008c0828_FUN_008c0828.c:18-74
local_8 = FUN_0080317c(0x12);        // Random(18), 0..17
switch (local_8) {
case 0: name = "poppia.xm";     break;
case 1: name = "antipa16.mod";  break;
case 2: name = "antipa24.mod";  break;
case 3: name = "battles2.mod";  break;
case 4: name = "dlz-flks.xm";   break;
case 5: name = "dlz-grjp.xm";   break;
case 6: name = "dlz-lion.xm";   break;
case 7: name = "dlz-mep1.xm";   break;
case 8: name = "dt_intr1.xm";   break;
case 9: name = "dt_shine.xm";   break;
case 10: name = "gogsad.xm";    break;
case 11: name = "_za_air.xm";   break;
case 12: name = "_za_bee.xm";   break;
case 13: name = "_za_cool.mod"; break;
case 14: name = "_za_cwl.xm";   break;
case 15: name = "_za_dan1.xm";  break;
case 16: name = "_za_ke.mod";   break;
case 17: name = "_za_lov1.xm";  break;
}
FUN_008c0718(name, 0);
```

The random list deliberately omits `dlz-i1rm.xm` (menu track) and
`antipa38.mod` (between-rounds track). `Random(18)` advances the global LCG.

## Music playlist

`music.dat` has 20 records. Fade-in/fade-out are seconds; duration is seconds.

| Id | File | Fade-in | Fade-out | Duration |
|---:|---|---:|---:|---:|
| 1 | `dlz-i1rm.xm` | 1 | 2 | 42 |
| 2 | `poppia.xm` | 1 | 2 | 47 |
| 3 | `antipa16.mod` | 1 | 2 | 38 |
| 4 | `antipa24.mod` | 1 | 2 | 119 |
| 5 | `antipa38.mod` | 1 | 2 | 17 |
| 6 | `battles2.mod` | 1 | 2 | 135 |
| 7 | `dlz-flks.xm` | 1 | 2 | 18 |
| 8 | `dlz-grjp.xm` | 1 | 2 | 43 |
| 9 | `dlz-lion.xm` | 1 | 2 | 57 |
| 10 | `dlz-mep1.xm` | 1 | 2 | 26 |
| 11 | `dt_intr1.xm` | 1 | 2 | 43 |
| 12 | `dt_shine.xm` | 1 | 2 | 150 |
| 13 | `gogsad.xm` | 1 | 2 | 160 |
| 14 | `_za_ke.mod` | 1 | 2 | 50 |
| 15 | `_za_air.xm` | 1 | 2 | 55 |
| 16 | `_za_bee.xm` | 1 | 2 | 35 |
| 17 | `_za_cool.mod` | 1 | 2 | 100 |
| 18 | `_za_cwl.xm` | 1 | 2 | 50 |
| 19 | `_za_dan1.xm` | 1 | 2 | 55 |
| 20 | `_za_lov1.xm` | 1 | 2 | 42 |

State interaction (all in `FUN_008a60e0`):

| Where | Call | Meaning |
|---|---|---|
| state 0, match init | `FUN_008c0828()` at 508 | first random track |
| state 1, every frame | `if BASS_ChannelIsActive()==0 FUN_008c0828()` at 972-974 | next random track when current ends |
| state 6, match continues | `FUN_008c0718("antipa38.mod",0)` at 1113 | between-rounds track |
| state 6, match over | sets state 7 at 1056, then `BASS_ChannelSlideAttributes(...,0,...,1000)` at 1064-1067, then `FUN_008c03fc("s_winner.mp3")` at 1074 | state change, fade to 0, winner speech |
| menu entry | `FUN_008c0718("dlz-i1rm.xm",0)` at 1966 | menu track, only if `DAT_0092d198 == 0` |
| state 0x29 (menu) | `if BASS_ChannelIsActive()==0 FUN_008c0828()` at 2046 | next random track when current ends |

Music toggle off (`menu item 0x3ef`) calls `BASS_ChannelStop` immediately when
the setting changes from on to off (`008a60e0:2489-2498`). Music toggle on does
not start a track by itself; the next state trigger does.

Random tracks start **only** from the two `FUN_008c0828` sites above (round
running, main menu). The setup, about and between-rounds states never start
music. Returning from setup with `back` (item 1) sets `DAT_0092d198`
(`008a60e0:2215`), which makes the next menu entry skip the `dlz-i1rm.xm`
request (`1965-1969`), so the playing track continues; every other return to
the menu requests `dlz-i1rm.xm`.

## Sound list (sounds.dat)

42 records, in file order:

```
2 laser.mp3            3 atomovka.mp3         4 bonus.mp3
5 viruses.mp3          6 teleport.mp3          7 pause.mp3
8 poison.mp3           9 menuclick.mp3        10 key.mp3
11 on.mp3             12 off.mp3              13 death.mp3
14 ceresna.mp3        15 srdce.mp3            16 atomicalarm.mp3
17 digger.mp3         18 faster.mp3           19 multiplier.mp3
20 repeller.mp3       21 reverser.mp3         22 slower.mp3
23 speeder.mp3        24 traveller.mp3        25 xonix.mp3
26 crowd.mp3          27 rocket.mp3           28 rocketboom.mp3
29 bomb.mp3           30 fireball.mp3         31 bombeaten.mp3
32 thick.mp3          33 infernal.mp3         34 erekcia.mp3
35 gulomet.mp3        36 s_1.mp3              37 s_2.mp3
38 s_3.mp3            39 s_fight.mp3          40 s_neplayers.mp3
41 s_neteams.mp3      42 s_welcome.mp3        43 s_winner.mp3
```

The numeric id is used to fetch the payload from the extracted sound archive
(`DAT_008c87b8[id]`), loaded by `FUN_008bfb28` from `snd.pak` through
unrar.dll. `FUN_008c0468` searches the sounds.dat records by filename and then
indexes the payload array by that record's numeric id. The payload arrays
themselves (128 sound objects, 32 music objects) are created earlier in
`FUN_00895d90:120-138`; the loaders only fill them.

## Speech clips and triggers

All go through `FUN_008c03fc` (speech enabled, pan 0):

| Clip | Trigger | Code |
|---|---|---|
| `s_welcome.mp3` | menu state 0x29, once, 0.35 s after the menu-open trigger; pending flag `DAT_0092d37d`, deadline `DAT_0092d380` | 008a60e0:2049-2053; delay `0x8aab68` = 0.35 |
| `s_neplayers.mp3` | menu selection becomes Deathmatch and fewer than 2 active players | 008a60e0:2066-2070 |
| `s_neteams.mp3` | menu selection becomes Team Deathmatch and fewer than 2 teams | 008a60e0:2071-2075 |
| `s_3.mp3` | countdown state 200 | 008a60e0:3406 |
| `s_2.mp3` | state 0xc9 handler, 0.6 s after `s_3`, then enters 0xca | 008a60e0:3447 |
| `s_1.mp3` | state 0xca handler, 0.6 s after `s_2`, then enters 0xcb | 008a60e0:3489 |
| `s_fight.mp3` | state 0xcb handler, 0.6 s after `s_1`, then enters 0xcc | 008a60e0:3531 |
| `s_winner.mp3` | match over: state 6 sets state 7 when `DAT_0092cf28` becomes 0, fades the music, then plays this | 008a60e0:1056-1074 |

Countdown interval is `_DAT_008aaa08` ext80 = **0.6 s** (0x8aaa08). State
0xcc (after `s_fight`) holds `_DAT_008aa89c` f32 = **0.5 s** before the round
starts (`008a60e0:3563-3575`), so the cues land at 0, 0.6, 1.2 and 1.8 s and
play begins at 2.3 s (after the 0.5 s `get_ready` pause of state 2).

`crowd.mp3` is not speech: `FUN_008c0468("crowd.mp3", 0)`, so it needs the
`sounds` flag. State 6 arms it when the match ends (`DAT_0092d388 = 1`,
deadline `DAT_0092d38c`); state 7 plays it once when the clock passes the
deadline (`008a60e0:1475-1483`). The deadline is now + `_DAT_008aa8a4` f32
= **4.0 s** when speech is enabled, otherwise now + `_DAT_008aa8a8` ext80 =
**0.1 s** (`008a60e0:1068-1073`), i.e. the crowd waits for the winner clip.

Warning clips are menu-hover warnings, not countdown warnings: they play when
the highlighted menu item changes to Deathmatch/Team Deathmatch with too few
players/teams.

## Stereo swap and volume

Menu item ids in `008a60e0`:

| Item id | Setting flag | Label | Behaviour |
|---:|---|---|---|
| 0x3ed | `DAT_00908568` | `sounds` | enable/disable `FUN_008c0468` |
| 0x3ee | `DAT_00908569` | `background_effect` | not audio (rendering) |
| 0x3ef | `DAT_0090856b` | `music` | enable/disable `FUN_008c0718`; turning off stops the channel |
| 0x3f0 | `DAT_0090856a` | `speech` | enable/disable `FUN_008c03fc` |
| 0x3f1 | `DAT_0090856c` | `leftright` / `rightleft` | negate pan when enabled |

`008c0468` negates the pan only when `DAT_0090856c != 0` (disasm
0x8c05b3-0x8c060b). The label shown at 0x3f1 is `"leftright"` when the flag is
0 and `"rightleft"` when it is 1 (`008a2b20:1034-1041`).

Volume:

* sound streams: `BASS_ChannelSetAttributes(handle, -1, -1, pan)` leaves volume
  at the BASS default (100); there is no volume setting or per-sound volume,
* music: starts at volume 0, fades in to **75** over 1 s, fades out to **0**
  over 2 s, and crossfades to 0 over 1 s on a track change,
* no master/global volume, no distance attenuation.

## Original quirks

* The setting feedback sounds are inverted relative to the flag meaning:
  `sounds` item 0x3ed does
  `if (flag == 0) { flag = 1; play "off.mp3"; } else { flag = 0; play "on.mp3"; }`
  (`008a60e0:2465-2472`). The flag changes **before** the clip, so turning
  sounds on plays `off.mp3` (audible) and turning them off plays a muted
  `on.mp3`. The other flags (background_effect, music, speech, and the HUD
  toggles at 0x3eb etc.) play the inverted clip with the same names but are
  unaffected by the order.
* `FUN_008c0828` is called every frame while the music channel is inactive,
  including with music switched off, so it consumes `Random(18)` from the
  shared LCG each frame; the port keeps an independent music RNG.
* Speech temporarily forces `DAT_00908568 = 1`, so turning sound effects off
  does not silence speech if the speech flag is on.
* A 20-voice limit silently drops new sounds when all slots are active.
* Music is cut by a timer from music.dat, not by the module's real length;
  long modules are truncated, short ones are padded with silence.
* The only BASS flag passed for music is `0x40000`; the game relies on its own
  duration timer and does not query the module length.
* If BASS version/init fails there is no fallback and no error message; the
  game is simply silent.

## Open questions

* The executable requires `BASS_GetVersion() == 0x00010002` (version 1.2),
  while the shipped `bass.dll` file metadata reports image version 2.1 and its
  export table contains BASS 2.x functions. Whether the shipped DLL returns
  `0x00010002` (e.g. by patching or by a different build) is unverified; if it
  does not, all audio is disabled. A live BASS_GetVersion check under Wine
  would settle this.
* The exact BASS flag name for `0x40000` (stream/music autofree in BASS 2.x)
  is not proven for this BASS build; the code only uses the raw value.
* The pan value `-101` is passed for music and for the special sound case. It
  is assumed to mean "leave pan unchanged" (BASS convention); confirm against
  the shipped BASS headers.
* `FUN_008bfb28` / `FUN_008bfda8` use unrar.dll to read `snd.pak` / `music.pak`
  and store payloads in memory; the exact archive layout (RAR) and the mapping
  from sounds.dat ids to archive entries are not fully decoded here. A dump of
  the paks would settle it.
* The music.dat blank-line handling is inferred from the file and the parser's
  line calls; the parser internals (`FUN_0080334c`, `FUN_008033b8`) are
  vendor string-list code and were not decompiled in detail.

## Implementation checklist

Exact values and names:

* `BASS_Init(1, 44100, 0, 0, 0)`, version `0x00010002`.
* sound streams: `BASS_StreamCreateFile(TRUE, data, 0, len, 0x40000)`;
  `BASS_ChannelSetAttributes(handle, -1, -1, pan)`;
  `BASS_ChannelPlay(handle, -1)`.
* 20 sound channels, first inactive slot.
* pan: `clamp(Round(x * 200 / 608) - 100, -100, 100)`; negate if stereo swap.
* speech: `FUN_008c0468(name, 0)`, guard `DAT_0090856a`, temporarily force
  sound effects on.
* music: `BASS_MusicLoad(TRUE, data, 0, len, 0x40000, 0)`;
  start volume 0, slide to 75 over `fade_in*1000` ms;
  after `duration` s slide to 0 over `fade_out*1000` ms, then stop;
  crossfade out over 1000 ms on a new request.
* music random list: 18 names, `Random(18)`, excludes `dlz-i1rm.xm` and
  `antipa38.mod`.
* special tracks: `dlz-i1rm.xm` on menu entry; `antipa38.mod` between rounds.
* countdown 0.6 s; winner delay 4.0 s (0.1 s without speech); welcome delay
  0.35 s.
* toggles: sounds 0x3ed, background_effect 0x3ee, music 0x3ef, speech 0x3f0,
  stereo swap 0x3f1.
* if audio init fails: `DAT_008c8a38 = 0`, all play functions become no-ops,
  no UI.

## Legacy-matching complexity in the port

* `music.rs::MusicSequencer` replays the four-state machine with ramps
  because BASS slides volume natively and the port must synthesise the fade
  gain itself. A simpler "play, then fade timer" would lose the 1 s switch
  fade and the rule that a request waits for a duration fade-out to finish.
* `app.rs::update_music` starts random tracks only in the main menu and while
  a round is running, and `SetupHit::Back` does not request the menu track
  (`DAT_0092d198`); a blanket "keep music playing" rule would be simpler
  but would restart or start tracks where the original is silent.
* `app.rs` toggles: `Sounds` sets the flag before `flag_sound` so the muted
  `on.mp3` / audible `off.mp3` asymmetry survives; no simpler equivalent
  without changing what is heard.
* `audio::pan_from_x` uses banker's rounding (x87 `FISTP`) and clamps; plain
  rounding differs on exact `.5` ties only.
* `crowd_pending`/`crowd_delay` and `welcome_pending`/`welcome_deadline`
  mirror the original one-shot flag + deadline pairs; they could be a single
  timer queue but then pause and menu-state exits would not cancel like the
  original.

## Port impact

Rust audio module must mirror:

* `load_sounds_dat` / `load_music_dat` formats (id + name; id + name + fade-in
  + fade-out + duration),
* one music channel with the 0/1/2/3 state machine and exact fades,
* 20 stream voices with silent drop,
* pan-only positional sound and the stereo-swap negation,
* speech as a centred stream with the sound-effects override,
* the same 18-name random playlist and state triggers,
* mute behaviour when BASS is unavailable.

Deliberate differences (e.g. using a real audio backend with volume control,
or looping music) belong in `15_deviations.md`.
