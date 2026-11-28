> **SUPERSEDED — DO NOT USE AS EVIDENCE (2026-11-27).**
>
> This document was written before the documentation-first rewrite. It contains
> unverified claims and at least one accepted-as-wrong section (menu hover).
> The authoritative, citation-backed reference is now `docs/original/`.
> Keep this file only as a pointer; verify every claim against the decompiled
> code before using it.

# WurmieMania — UI, state machine, config and HUD specification

Reverse-engineered from `WurmieMania.exe` (image base `0x00800000`), the Ghidra dump in
`analysis/decomp/decomp2`, `analysis/TFORM1.dfm.txt`, the shipped `wurmiemania.cfg`,
and the RAR-packed data files `pak/dat.pak` (`keys.dat`, `menu_items.dat`,
`music.dat`, `sounds.dat`, `preload.dat`; password `rkgotb35zie7kua402`, see
`FUN_008bf900` @ `0x8bf900`).

All UI coordinates below are **640×480 GL coordinates with Y down**, origin top-left.
The form itself is 617×433 in `TFORM1.dfm.txt`, but `FormCreate`
(`FUN_00895d90` @ `0x895d90`, lines 154–160) forces the GL scene and full-screen viewer
to 640×480 (`0x280`×`0x1e0`). The DFM has no VCL buttons: every menu/button is a
textured GLScene sprite created through the generic menu-item system.

Conventions used in this document:

* `state` = `DAT_00905354` (`0x00905354`).
* `now` = the current time in seconds (`DAT_008c8a4c:DAT_008c8a50`, a double).
* “item id” is the integer at menu-item offset `+0x20` (`FUN_0089468c`, `0x89468c`).
* Every decompiled line citation is relative to the named file in
  `analysis/decomp/decomp2`.

---

## 1. The main state machine `DAT_00905354`

### 1.1 Dispatch mechanism

`FUN_008a60e0` @ `0x8a60e0` (17,840 bytes, decomp file
`008a60e0_FUN_008a60e0.c`) is called from `GLCadencer1Progress`
(`FUN_00896c10` @ `0x896c10`) once per frame. `FormCreate`
(`FUN_00895d90` line 185) initialises `state = 100`.

The dispatch is *not* a normal C switch. The compiler emitted:

```c
if (state < 0xcd) {                       // 0x8a60e0 line 460
    idx = state_map[state];               // byte table @ 0x8a6120
    switch (state) { ... }                // compiler jump table @ 0x8a61ed
}
```

The byte table at `0x8a6120` maps each state 0…204 to a 0…52 handler index; the
jump table at `0x8a61ed` contains the handler addresses. Decoding it shows:

* only the states listed in §1.2 have real handlers;
* all other states map to index 0 → `0x8aa85b`, the function epilogue
  (**no-op**);
* states ≥ `0xcd` (205) skip the whole switch and do nothing.

The decompiled source only prints the non-default handlers, so states that look
“missing” are deliberately no-ops, not decompiler gaps.

### 1.2 State table

| State | Handler (decomp lines) | Meaning | Typical next state |
|---:|---|---|---|
| `0` | 463–851 | Start a round: load cfg, assign jobs, respawn/reposition worms, clear input, build HUD, show “get_ready” | `2` |
| `1` | 852–990 | **Active match** frame | `6` when alive players/teams < 2 |
| `2` | 991–1028 | “Get ready” hold (0.5 s), slow speed 15 % | `200` |
| `3` | 1029–1033 | Immediate jump to countdown (legacy/unused) | `200` |
| `4` | 1034–1043 | Return to main menu (restore scene, hide HUD, stop sound) | `0x28` |
| `5` | 1044–1051 | Legacy: decrement a counter and go to round start; never entered | `0` |
| `6` | 1052–1468 | End-of-round transition: decrement remaining-games counter; choose final or intermediate result | `7` (final) / `8` (next round) |
| `7` | 1469–1501 | **Match-over** screen (“congratulations”), waits for menu/exit; crowd sound | `4` / quit |
| `8` | 1502–1692 | Intermediate round result + **next-round ready** screen; waits for human fire keys | `0` |
| `10` (`0x0a`) | 1693–1704 | Legacy intro fade-in, unreachable in this build (nothing assigns 10) | `0xb` |
| `11`–`15` (`0x0b`–`0x0f`) | 1705–1784 | Legacy logo/mania camera animation; unreachable | chain |
| `16`–`26` (`0x10`–`0x1a`) | 1785–1837 | Legacy logo/mania animation; unreachable | chain |
| `30`–`36` (`0x1e`–`0x24`) | 1838–1939 | Legacy mania animation; unreachable | `0x28` |
| `40` (`0x28`) | 1940–2042 | Build/show **main menu**, start menu music, reset marquee | `0x29` |
| `41` (`0x29`) | 2043–2179 | Main-menu idle: hover/click, warning speech, launch game/setup/about/quit | `0`,`0x2a`,`0x37` |
| `42` (`0x2a`) | 2180–2545 | **Setup screen** idle/click handling | `0x2b`…`0x35`, `0x28` |
| `43` (`0x2b`) | 2546–2634 | Player-type modal (`OFF/Human/CPU0/CPU10`) | `0x2a` |
| `44` (`0x2c`) | 2635–2763 | Job modal (21 jobs, random) | `0x2a` |
| `45` (`0x2d`) | 2764–2813 | Rebind **left** key modal | `0x2a` |
| `46` (`0x2e`) | 2814–2863 | Rebind **right** key modal | `0x2a` |
| `47` (`0x2f`) | 2864–2913 | Rebind **fire** key modal | `0x2a` |
| `48` (`0x30`) | 2914–2999 | Starting-position picker | `0x2a` |
| `49` (`0x31`) | 3000–3043 | Number-of-games picker | `0x2a` |
| `50` (`0x32`) | 3044–3087 | Constant-speed picker | `0x2a` |
| `51` (`0x33`) | 3088–3131 | Accelerating “from” speed picker | `0x2a` |
| `52` (`0x34`) | 3132–3175 | Accelerating “to” speed picker | `0x2a` |
| `53` (`0x35`) | 3176–3238 | Team (1–4) picker | `0x2a` |
| `55` (`0x37`) | 3239–3248 | **About** overlay | `0x29` |
| `100` (`0x64`) | 3249–3387 | Initial asset preload, progress bar, material-library streaming | `0x65` |
| `101` (`0x65`) | 3388–3400 | Finish loading, free preload lists | `0x28` |
| `200` (`0xc8`) | 3401–3436 | Countdown “3” | `0xc9` |
| `201` (`0xc9`) | 3437–3478 | Countdown “2” | `0xca` |
| `202` (`0xca`) | 3479–3520 | Countdown “1” | `0xcb` |
| `203` (`0xcb`) | 3521–3562 | Countdown “GO!” + “fight” speech | `0xcc` |
| `204` (`0xcc`) | 3563–3600 | 0.5 s hold, clear input, release worms | `1` |

**Explicit no-op states** (from the `0x8a6120` byte table):

```
9,
17–19 (0x11–0x13),
27–29 (0x1b–0x1d),
37–39 (0x25–0x27),
54 (0x36),
56–99 (0x38–0x63),
102–199 (0x66–0xc7)
```

`3`, `5` and the whole `10…36` chain have handlers but are **not reachable from
any assignment in this build**; they are remnants of the older intro/logo
sequence. The only external write is `FUN_008af568` line 571 (`state = 4` when
Esc/abort is detected in-game).

### 1.3 Per-state detail

#### State 0 — round setup (lines 463–851)

1. `FUN_008b9ae4` loads `wurmiemania.cfg` into the 164-byte blob at
   `DAT_009084cc`.
2. For all 12 players: if job byte is `0xff`, replace with
   `Random(0x14)+1` (1…20), i.e. `w_random` -> random job.
3. `DAT_0092d39c = active_count / 2`.
4. `DAT_0092d144/150/15c/168/174 = 1` (bonus/effect enable flags).
5. `FUN_008c0828` chooses a random menu/game music track.
6. `DAT_0092d100 = active_count - 1` (loop bound used by the per-player update
   in state 1).
7. If background effect is on (`DAT_00908569`), `FUN_008bf610` starts it.
8. Adds the text “get_ready” (id `20000`) at (215,235), scale **2.5**:
   `FUN_008949d8(...,0xd7,0xeb,...,"get_ready",20000)`.
9. Copies the three key codes to player fields `+0x56/+0x57/+0x58`, copies job
   to `+0x70`, sets initial speed `_DAT_00905368 = 50.0`.
10. Resets every worm (`FUN_008a2354(i)`), stops the four music channels and
    clears the colour/overlay buffer `DAT_008c8a54[0..0x3c8ff]`.
11. Clears all per-worm transient flags (`+0x59`, `+0x90`, `+0x1d0`, `+0xefc`,
    `+0xf20`, `+0xf28`, `+0x2d0`, arrays `+0x200[5]`, `+0x7e8[65]`, etc.).
12. **Important:** worms whose type is not `1` (not OFF) get `+4 = 1`
    (alive/active). Humans are also active because they are `type 2`.
13. Assigns `+0xf24` = sequential start slot to active worms, then shuffles the
    slot order with **101 random swaps** (lines 739–807). This is the
    randomisation of starting positions.
14. Stores the player index in `+0x48` and calls `FUN_0089d998(player)` to place
    the worm according to the starting-position mode.
15. `state = 2`; stores `now` in both transition timers; clears the 256-byte
    keyboard-state array `DAT_009053a4`; refreshes HUD
    (`FUN_008ba7b0`, `FUN_008baabc`, `FUN_008bbc60`, `FUN_008bb810`).

#### State 1 — active match (lines 852–990)

Per frame:

1. Update real-time and game-time HUD (`FUN_008bbc60`, `FUN_008bb810`).
2. Compute current speed `_DAT_00905368`:
   * constant mode (`DAT_0090855d != 0`): `FUN_0089f56c(DAT_00908565)`;
   * accelerating mode: linear interpolation from
     `FUN_0089f56c(DAT_00908566)` to `FUN_0089f56c(DAT_00908567)` over **10 s**
     (`_DAT_008aa8a0 = 10.0`), then holds the “to” value.
   The value is one of 30,40,50,60,70,80,90,100,120,150 (percent).
3. Update each active worm: `FUN_00897ea8(player)`.
4. Run world update/collision/effects: `FUN_008b42cc` (21 KB).
5. HUD/game logic: `FUN_008bd87c`, `FUN_008bdd54`, `FUN_008be250`,
   `FUN_008be488`, `FUN_008a2734`.
6. If music channel is inactive, pick a new random track (`FUN_008c0828`).
7. End-of-round test:
   * deathmatch (`DAT_0092cf94 == 0`): `FUN_008ba298()` = number of alive
     worms; if `< 2` → `state = 6`, `FUN_0089e368()`.
   * team mode (`DAT_0092cf94 == 1`): `FUN_008ba1d0()` = number of teams with
     at least one alive worm; if `< 2` → `state = 6`.

#### State 2 — get ready (lines 991–1028)

* Sets `_DAT_00905368 = 15.0`.
* If `now - _DAT_00905358` > `_DAT_008aa89c` (**0.5 s**, float at
  `0x8aa89c`) → `state = 200`, reset timer.
* Still renders/updates all active worms and time HUD.

#### States 200, 201, 202, 203, 204 — countdown

Each state removes the previous countdown text (`FUN_00894bf4(menu,20000)`),
adds the next text at a fixed position, plays speech, and starts a
**0.6 s** timer (`_DAT_008aaa08`, 80-bit extended `0.6` at `0x8aaa08`):

| State | Texture | Position | Scale | Speech |
|---:|---|---|---:|---|
| 200 | `3` | (287,223) | 5.0 | `s_3.mp3` |
| 201 | `2` | (287,223) | 5.0 | `s_2.mp3` |
| 202 | `1` | (287,223) | 5.0 | `s_1.mp3` |
| 203 | `go` | (247,223) | 5.0 | `s_fight.mp3` |
| 204 | – | – | – | – |

State 204 waits **0.5 s** (`_DAT_008aa89c`), sets `DAT_0092d37c = 1` (clear
keyboard buffer on the next input frame) and enters state 1.
During states 2/3/200/201/202/203/204, worms are hidden if
“Positions = Surprise” (`DAT_00908563 == 0`), see `FUN_008b240c` lines
1351–1365.

#### State 6 — end of round (lines 1052–1468)

1. Removes countdown/result menu items.
2. **`DAT_0092cf28 = DAT_0092cf28 - 1`** — this is the “games remaining”
   counter initialised from the setup value.
3. If `DAT_0092cf28 != 0` → **intermediate round end**:
   * play round-end music `antipa38.mod` (`FUN_008c0718`);
   * decide winner: last alive player (`FUN_008bd684`) or last alive team
     (`FUN_008bd6c4`);
   * if exactly one survivor: `score[winner]++`, show player colour/team number
     + `won_this_round`; otherwise show `draw_game`;
   * add `main_menu` (id 20000) and `exit_program` (id 20001), plus
     `hit_the_fire_button` (id 20002);
   * mark CPU players ready and humans waiting;
   * `state = 8`.
4. If `DAT_0092cf28 == 0` → **match over**:
   * `state = 7`;
   * set crowd timer `now + 4.0` (`_DAT_008aa8a4`); if speech is off use
     `now + 0.1` (`_DAT_008aa8a8`, extended 0.1);
   * play speech `s_winner.mp3` (only audible if speech on);
   * add `main_menu` (380,370), `exit_program` (380,390), and the
     `congratulations` banner (230,100);
   * increment the final round winner’s score exactly as above; no
     `won_this_round` label is added on this final path.

#### State 7 — match over (lines 1469–1501)

* Updates real-time display (`FUN_008bbc60`) and menu hover (`FUN_0089f130`).
* When `now > _DAT_0092d38c` plays `crowd.mp3` once (DAT_0092d388 latch).
* Click handling:
  * id `20000` (`main_menu`) → `state = 4`, `menuclick.mp3`;
  * id `20001` (`exit_program`) → remove menu, close form, terminate app.

#### State 8 — round result + next-round ready (lines 1502–1692)

* Updates real-time HUD and hover.
* Handles `main_menu`/`exit_program` clicks exactly like state 7.
* For every player:
  * type `2` (human), not yet ready: poll the player’s fire key through
    `DAT_009053a4[fireKey]` and `FUN_0085dd8c(input, fireKey)`;
  * on the first press: set ready, play `key.mp3`, remove the corresponding
    `waiting` text (`FUN_00894bf4(30000+i)`), add `ready`;
  * CPU players are already marked ready in state 6.
* `hit_the_fire_button` (id 20002) is animated by `FUN_00894c2c` with a
  pulsing scale based on elapsed time.
* When every non-OFF player is ready (`DAT_0092d0c8[i] != 0`), removes all
  12 player labels and ids 20000/20001/20002… and sets `state = 0`.
* Layout of the `waiting`/`ready` labels:
  * players 0–3: x = 30, y = 95 + 90·i;
  * players 4–7: x = 539, y = 95 + 90·(i−4);
  * players 8–11: x = 148 + 90·(i−8), y = 440.

#### State 100 / 101 — loading

* State 100 shows `loading` (277,280) and `please_wait` (257,330), starts the
  logo fade, extracts `preload.dat`, and per frame loads one material library
  from `DAT_00908f24` and re-points its textures. When all entries are loaded,
  `state = 0x65`.
* `PostRender` draws the loading progress bar for this state (see §7).
* State 101 restores the static logo material, hides the loading overlay, frees
  the preload strings and enters the main menu (`state = 0x28`).

#### State 4 — back to main menu

`FUN_008ba708` restores the per-player scene objects, `FUN_008bd1b8` hides the
HUD sprites, all four music channels are stopped, then `state = 0x28`.

---

## 2. Main menu

### 2.1 Items and layout

Built in state 0x28 (lines 1950–1963). Every item is a texture from material
library **`GLMLmenu`** (material library object at `DAT_008c87b4+0x32c`);
`menu_items.dat` supplies its natural width × height.

Creation call is `FUN_008949d8(menu, x, y, layer, scale_x, scale_y, clickable, texture, id)`.
Positions below are pre-scale, in 640×480 coordinates:

| Texture | x | y | w×h (menu_items) | scale | id | Clickable | Purpose |
|---|---:|---:|---|---:|---:|---|---|
| `select_more_players` | 250 | 110 | 180×19 | 1.2 | 13 | no (label, hidden) | warning when <2 active |
| `select_more_teams` | 262 | 110 | 168×16 | 1.2 | 14 | no (label, hidden) | warning when <2 teams |
| `deathmatch` | 270 | 160 | 115×16 | 1.2 | 2 | yes | start deathmatch |
| `team_deathmatch` | 270 | 190 | 168×16 | 1.2 | 3 | yes | start team deathmatch |
| `set_up` | 270 | 240 | 56×19 | 1.2 | 7 | yes | setup screen |
| `about` | 270 | 290 | 60×16 | 1.2 | 11 | yes | about overlay |
| `quit` (`DAT_008aaad0`) | 270 | 340 | 45×18 | 1.2 | 12 | yes | exit |
| `glscene` | 480 | 420 | 116×48 | 1.0 | 1 | no | credit |
| `ultimately` | 10 | 420 | 176×48 | 1.0 | 1 | no | credit |
| `copyright` | 210 | 460 | 241×16 | 1.0 | 1 | no | credit |

Effective clickable rectangles (x..x+w·scale, y..y+h·scale):

```
deathmatch        270..408.0 , 160..179.2
team_deathmatch   270..471.6 , 190..209.2
set_up            270..337.2 , 240..262.8
about             270..342.0 , 290..309.2
quit              270..324.0 , 340..361.6
select_more_players 250..466 , 110..132.8   (hidden)
select_more_teams   262..463.6,110..129.2   (hidden)
```

State 0x28 then hides ids 13/14 with `FUN_00894cb8(menu, 13/14)`; they are shown
again with `FUN_00894c88(menu, 13/14)` when a start is refused.

The menu window is a single linked list (`DAT_009054b0`). Item fields are set by
`FUN_0089468c` (`0x89468c`):

| Offset | Meaning |
|---:|---|
| `+0x04` | next item |
| `+0x08` | x |
| `+0x0c` | y |
| `+0x10` | natural width |
| `+0x14` | natural height |
| `+0x18` | scaled width (hit-test) |
| `+0x1c` | scaled height (hit-test) |
| `+0x20` | id |
| `+0x28` | scale x |
| `+0x2c` | scale y |
| `+0x30` | clickable/visible flag |
| `+0x34` | layer, `1` = base UI, `2` = modal |
| `+0x38` | sprite object |

**Fonts and colours.** There are no TTF fonts in the UI. Every caption is a
pre-rendered texture whose natural width/height comes from `menu_items.dat`.
Colours are baked into the texture (e.g. cyan key digits use textures `1c`…`9c`,
player colours use `cRRGGBB`), and hover is indicated only by scaling the
sprite. A port that substitutes a normal font must reproduce the rectangles in
this document; a port that keeps the original textures can use the widths
directly.

### 2.2 Hover and click

`FUN_0089f130` (`0x89f130`) runs every menu frame:

1. `DAT_009054b4 = 0`.
2. Iterate all items; an item is hit when
   `x < mouseX < x+scaledW`, `y < mouseY < y+scaledH`, the item is clickable,
   and the menu layer matches (`menu layer == 1`, or `menu layer == 2` and item
   layer == 2).
3. The last hit item writes its id to `DAT_009054b4`.
4. The hit sprite is scaled up with a sine pulse
   (`~1.0 + 0.3·sin(t)`), other sprites return to their base scale.

The mouse coordinates come directly from `GLSceneViewer1MouseMove`
(`FUN_008b992c` @ `0x8b992c`): `DAT_009054bc = X`, `DAT_009054c0 = Y`.
A click only sets `DAT_009054c4 = 1` (`FUN_008b9954` @ `0x8b9954`); the state
machine consumes the click on the next frame.

There is **no keyboard navigation and no persistent selected row** in the main
menu or setup screen. The only keyboard-driven UI paths are key rebinding
(any single key) and the state-8 ready gate (fire keys). Escape cancels modal
dialogs; in game, an abort path in `FUN_008af568` line 571 can force state 4.

### 2.3 Main-menu actions (state 0x29, lines 2043–2179)

| id | Action |
|---:|---|
| 2 | If active players < 2 → show id 13 and (once per hover) play `s_neplayers.mp3`. Otherwise: `DAT_0092cf94 = 0` (deathmatch), clear player scores (`DAT_0092cf64[0..11]=0`), clear overlay buffer, `FUN_008ba554`, `FUN_008bbfe8` (build HUD), `FUN_008a295c`, `menuclick.mp3`, `state = 0`. |
| 3 | If distinct teams < 2 → show id 14 and play `s_neteams.mp3`. Otherwise: `DAT_0092cf94 = 1`, clear team scores (`DAT_0092cf98[0..3]=0`), same start sequence, `state = 0`. |
| 7 | `FUN_008b9ae4` (reload cfg), `FUN_008a2b20` (draw setup), `FUN_008a295c` (hide menu sprites), `state = 0x2a`, `menuclick.mp3`. |
| 11 | `state = 0x37`, menu layer = 2, add `empty` (520×344 at 60,26) and `about_pic` (512×336 at 64,30), `menuclick.mp3`. |
| 12 | Remove menu, `FUN_0088392c(Application, 0)`, `FUN_00859820` → exit. |

Hovering item 2/3 with too few players/teams plays the warning speech only when
the hovered id changes (`DAT_009054b8` stores the previous hover id).

### 2.4 Music and the scrolling welcome marquee

State 0x28 starts `dlz-i1rm.xm` (`FUN_008c0718`) unless the
`DAT_0092d198` “returning from setup” flag is set. If the music channel stops,
state 0x29 calls `FUN_008c0828`, which randomly chooses one of 18 hard-coded
track names (see `FUN_008c0828` lines 18–96: `poppia.xm`, `antipa16.mod`,
`antipa24.mod`, `battles2.mod`, `dlz-flks.xm`, `dlz-grjp.xm`, `dlz-lion.xm`,
`dlz-mep1.xm`, `dt_intr1.xm`, `dt_shine.xm`, `gogsad.xm`, `_za_air.xm`,
`_za_bee.xm`, `_za_cool.mod`, `_za_cwl.xm`, `_za_dan1.xm`, `_za_ke.mod`,
`_za_lov1.xm`).

The “logo animation” is an 81-sprite text marquee:

* `FormCreate` concatenates 8 welcome/help strings
  (`FUN_00895d90` lines 99–108) into the 1095-character string
  `DAT_0092d378` (length `0x447`); this is exactly the text
  “welcome to wurmiemania … good luck … you can use the following worms …”.
* State 0x28 creates `DAT_0092d19c[0..80]`, all 16×16 sprites at (660,400),
  material `GLMLmenu`, initially hidden. Sprite `[0x24]` gets texture `" "`
  (blank/glyph atlas).
* `FUN_008c1628` (`0x8c1628`, called every frame in state 0x29) spawns the next
  character from `DAT_0092d378` whenever the most recently spawned sprite has
  `x < 640`, using a free slot (`FUN_008c15e4`). New sprites start at **x = 650,
  y = 400**.
* Each sprite moves left by `100 · dt` pixels (`_DAT_008c1ab4 = 100.0`) and is
  removed when `x < -40` (`_DAT_008c1ab8 = -40.0`).
* Glyph metrics and per-character scale come from the `menu_items.dat` table
  through `FUN_008c1384`; characters `'b'` and `'d'` shift the baseline by one
  pixel. The script restarts after 1095 characters.
* The static `glscene`/`ultimately`/`copyright` credits and the GLScene logo
  sprites are separate, non-animated items.

---

## 3. Setup screen

### 3.1 Rendering

`FUN_008a2b20` (`0x8a2b20`) rebuilds the whole setup screen every time a value
changes. It clears the menu list (`FUN_0089496c`), then adds textures from
`GLMLmenu` with scale **1.1** for headers/rows and **1.0** for some values.

Header row (y = 78):

| Texture | x | y | w×h | id | Clickable |
|---|---:|---:|---|---:|---|
| `player` | 7 | 78 | 60×19 | 0 | no |
| `team` | 84 | 78 | 52×16 | 1 | no |
| `active` | 158 | 78 | 61×16 | 99 | **yes** (apply to all) |
| `left` | 256 | 78 | 40×16 | 1 | no |
| `right` | 329 | 78 | 54×19 | 1 | no |
| `fire` | 402 | 78 | 40×16 | 1 | no |
| `job` | 476 | 78 | 35×16 | 199 | **yes** (apply to all) |
| `back` | 574 | 454 | 48×15 | 1 | **yes** |

Player rows `i = 0…11` (text scale 1.1; row stride 16 px):

| Column | x | y | Content | id |
|---|---:|---:|---|---:|
| player number | 26 | 101 + 16·i | `i+1` | 0 |
| team | 84 | 98 + 16·i | `N` + `"c"` texture (cyan digit; N = 1…4) | 2000 + i |
| active | 158 | 98 + 16·i | `off` / `human` / `cpuiq0` / `cpuiq10` | 100 + i |
| left key | 256 | 98 + 16·i | key name from `keys.dat` | 300 + i |
| right key | 329 | 98 + 16·i | key name | 400 + i |
| fire key | 402 | 98 + 16·i | key name | 500 + i |
| job | 476 | 98 + 16·i | job name | 200 + i |
| player colour swatch | 7 | 100 + 16·i | one of 12 `cRRGGBB` textures, 16×16 scale 0.9 | 1 |

The 12 colour swatches are **fixed by row** (not by team) and are the player’s
in-game colour:

```
row 0 c00ff00 green      row 1 cff0000 red       row 2 c0000ff blue
row 3 c00ffff cyan       row 4 cffff00 yellow    row 5 cff00ff magenta
row 6 c00ff80 spring     row 7 c0080ff azure     row 8 c808080 grey
row 9 cff8000 orange     row10 cff0080 pink      row11 c8000ff violet
```

Bottom section (all scale 1.1 unless noted):

| Label texture | label x,y | Value x,y | Value id | Values |
|---|---:|---:|---:|---|
| `bonus` | 26,302 | 100,302 | 700 | `off` / `on` |
| `speed` | 26,326 | 100,327 | 800 | `accelerating` / `constant` |
| `from` | 240,327 | 320,329 | 1300 | 30…150 (only accelerating) |
| `to` | 400,327 | 448,329 | 1400 | 30…150 (only accelerating) |
| (constant value) | – | 222,329 | 1200 | 30…150 (only constant) |
| `starting_position` | 26,350 | 222,351 | 900 | see below |
| `score_limit` (“Games:”) | 26,374 | 200,377 | 1100 | 3,10,21,50,100,1000 |
| `background_effect` | 26,430 | 230,431 | 1006 | `off` / `on` |
| `sounds` | 26,454 | 114,455 | 1005 | `off` / `on` |
| `speech` | 170,454 | 256,455 | 1008 | `off` / `on` |
| `music` | 314,454 | 387,455 | 1007 | `off` / `on` |
| `leftright` / `rightleft` | 450,439 | – | 1009 | stereo swap |
| `game_number` | 340,374 | 520,375 | 1000 | `hide` / `show` |
| `game_time` | 26,390 | 200,391 | 1001 | `hide` / `show` |
| `real_time` | 340,390 | 520,391 | 1002 | `hide` / `show` |
| `score` | 26,406 | 200,407 | 1003 | `hide` / `show` |
| `positions` | 340,406 | 520,407 | 1004 | `surprise` / `show` |

The value textures are `off`/`on`, `accelerating`/`constant`, `show`/`hide`,
`surprise`, and the speed/game-count textures (`3b`, `10b`, `21b`, `50b`,
`100b`, `1000b`, `30b` … `150b`).

Starting-position values (state 0x30, stored in `DAT_0090855e`):

| Value | Texture | Meaning |
|---:|---|---|
| 0 | `into_the_middle` | start near centre |
| 1 | `away_from_the_middle` | start near edges |
| 2 | `circle` | on a circle |
| 3 | `proportional_random` | random, proportional spacing |
| 4 | `random` | fully random |
| 5 | `race` | race layout (with `race_pic`) |

### 3.2 Setup click handling (state 0x2a, lines 2180–2545)

| Clicked id | Action |
|---:|---|
| 1 | `back`: save cfg (`FUN_008b9b5c`), remove menu, `state = 0x28`, `menuclick.mp3`. |
| 99 | Player-type modal for **all** players (`DAT_0092d180 = 1`), `state = 0x2b`. |
| 100+i | Player-type modal for player `i`, `DAT_0092d180 = 0`, `state = 0x2b`. |
| 199 | Job modal for all players (`DAT_0092d180 = 1`), `state = 0x2c`. |
| 200+i | Job modal for player `i`, `state = 0x2c`. |
| 300+i | Left-key modal for player `i`, `state = 0x2d`, store mouse pos for popup placement. |
| 400+i | Right-key modal, `state = 0x2e`. |
| 500+i | Fire-key modal, `state = 0x2f`. |
| 700 | Toggle bonus (`DAT_0090855c`), play `off.mp3` or `on.mp3`, save cfg, redraw. |
| 800 | Toggle speed mode (`DAT_0090855d`), `menuclick.mp3`, save, redraw. |
| 900 | Open starting-position picker, `state = 0x30`. |
| 1000 | Toggle `game_number` show (`DAT_0090855f`), save, redraw. |
| 1001 | Toggle `game_time` show (`DAT_00908560`). |
| 1002 | Toggle `real_time` show (`DAT_00908561`). |
| 1003 | Toggle `score` show (`DAT_00908562`). |
| 1004 | Toggle `positions` (`DAT_00908563`: 0 = surprise, 1 = show). |
| 1005 | Toggle `sounds` (`DAT_00908568`), `off.mp3`/`on.mp3`. |
| 1006 | Toggle `background_effect` (`DAT_00908569`), `off.mp3`/`on.mp3`. |
| 1007 | Toggle `music` (`DAT_0090856b`), `off.mp3`/`on.mp3`; `BASS_ChannelStop` on off. |
| 1008 | Toggle `speech` (`DAT_0090856a`), `off.mp3`/`on.mp3`. |
| 1009 | Toggle stereo swap (`DAT_0090856c`), `menuclick.mp3`. |
| 1100 | Open games picker, `state = 0x31`. |
| 1200 | Open constant-speed picker, `state = 0x32`. |
| 1300 | Open “from” speed picker, `state = 0x33`. |
| 1400 | Open “to” speed picker, `state = 0x34`. |
| 2000+i | Open team picker for player `i`, `state = 0x35`. |

Every successful change saves the whole 164-byte cfg (`FUN_008b9b5c`) and
rebuilds the setup screen (`FUN_008a2b20`).

### 3.3 Modal dialogs

All use menu layer 2; clicking outside (no item hit) leaves `DAT_009054b4 = 0`,
which every modal treats as “cancel/back”. Escape also cancels (e.g.
`FUN_0085dd8c(input,0x1b)` in states 0x2b/0x2c/0x30…0x35).

**Player type** (`FUN_008a2b20` type popup, state 0x2b):

* Background `empty`, 94×122, at (132, 58+16·i).
* Four 1-line choices at x = 148, y = 90+16·i, 106+16·i, 122+16·i, 138+16·i:

| Texture | id | Stored type |
|---|---:|---:|
| `off` | 10101 | 1 |
| `human` | 10102 | 2 |
| `cpuiq0` | 10103 | 3 |
| `cpuiq10` | 10104 | 4 |

If opened from id 99 (`DAT_0092d180 = 1`), the result is written to all 12
records.

**Job** (`FUN_008a4a04`, state 0x2c):

* Panel `empty`, 188×368, at x = 440, y = click-dependent (mouse Y − 8 + 0x42 +
  16·row, clamped by the decompiler’s arithmetic).
* Options at x = 456, one row every 16 px, ids 10201…10221 in this order:

```
10201 traveller      10202 speeder       10203 stopper
10204 warper         10205 reverser      10206 killer
10207 laser_shooter  10208 multiplier    10209 virus_infester
10210 repeller       10211 rocket_launcher 10212 atomic_bomber
10213 reproducer     10214 erector       10215 teleporter
10216 shooter        10217 w_infernal    10218 w_thicker
10219 pauser         10220 virus_controller 10221 w_random
```

Stored job code = id − 10200 (1…20); `w_random` writes `0xff` and is resolved to
a random 1…20 at the start of each round. If opened from id 199, the same job is
written to all players.

**Key rebinding** (`FUN_008a4914`, states 0x2d–0x2f):

* Panel `empty` (48×138) near the mouse, plus `press_a_key` text.
* Waits until exactly one key is down (`FUN_0089f470`), then stores the key code
  (`FUN_0089f518`) into cfg byte +8/+9/+10 of the selected player, plays
  `key.mp3`, saves cfg, redraws, returns to 0x2a.
* Clicking id 0 (outside) cancels without changing the key.

**Team** (`FUN_008a5ed4`, state 0x35):

* Panel `empty` (92×48) near the click.
* Four choices, ids 12000…12003, textures `1c`, `2c`, `3c`, `4c`; stores team
  number 1…4 into cfg byte +11. Although the handler accepts 12000…12011, only
  four choices are drawn in this build.

**Starting position** (`FUN_008a5534`, state 0x30):

* Panel `empty` 260×128 at (206,341); six options at x = 222,
  y = 357,373,389,405,421,438, ids 10884…10889, textures
  `into_the_middle`, `away_from_the_middle`, `circle`,
  `proportional_random`, `random`, `race`.

**Games** (`FUN_008a57a4`, state 0x31):

* Small panel near the mouse; six choices ids 11036…11041 with textures
  `3b`,`10b`,`21b`,`50b`,`100b`,`1000b`; stores games index 0…5.

**Speed** (`FUN_008a5a78`, states 0x32–0x34):

* Small panel near the mouse; ten choices ids 11200…11209 with textures
  `30b`…`150b`; the current state decides whether the value is written to the
  constant speed (+0x99), the accelerating “from” (+0x9a) or “to” (+0x9b).

---

## 4. Configuration and data-file formats

### 4.1 `wurmiemania.cfg`

* Size: **164 bytes**, no header/checksum/version.
* Loaded at round start and when entering setup:
  `FUN_008b9ae4` (`0x8b9ae4`) does `Reset(f,1)` and
  `BlockRead(f, @DAT_009084cc, 164)`.
* Saved after every setup change and on “Back”: `FUN_008b9b5c` (`0x8b9b5c`)
  does `Rewrite(f,1)` and `BlockWrite(f, @DAT_009084cc, 164)`.
* The whole 164 bytes live in one global buffer `DAT_009084cc`. Settings are
  simply globals at fixed offsets inside that buffer (e.g. `DAT_0090855c =
  DAT_009084cc + 0x90`). Therefore “save” is a raw memory dump.
* There is no validation, default initialisation or version field. If the file
  is missing or short, the globals stay zero/garbage; the shipped game relies on
  the installed 164-byte file. A port should supply sane defaults derived from
  the shipped values below.

#### Player records — 12 × 12 bytes at offsets 0x00…0x8F

| Offset | Field |
|---:|---|
| +0 | Control type: `1` = OFF, `2` = Human, `3` = CPU IQ0, `4` = CPU IQ10 |
| +1 | Job: `1…20`, `0xff` = random (resolved each round) |
| +2…+7 | Reserved / always zero (never read by the game) |
| +8 | Left key code (DirectInput keyboard code, 0…255) |
| +9 | Right key code |
| +10 | Fire key code |
| +11 | Team number, `1…4` (the team picker only offers 1–4) |

#### Global settings — 17 bytes at 0x90…0xA0

| Offset | Global | Meaning | Values |
|---:|---|---|---|
| 0x90 | `DAT_0090855c` | Bonus pickups | 0 = off, 1 = on |
| 0x91 | `DAT_0090855d` | Speed mode | 0 = accelerating, 1 = constant |
| 0x92 | `DAT_0090855e` | Starting position | 0…5 (see §3.1) |
| 0x93 | `DAT_0090855f` | Show game number | 0 = hide, 1 = show |
| 0x94 | `DAT_00908560` | Show game time | 0 = hide, 1 = show |
| 0x95 | `DAT_00908561` | Show real time | 0 = hide, 1 = show |
| 0x96 | `DAT_00908562` | Show score | 0 = hide, 1 = show |
| 0x97 | `DAT_00908563` | Positions | 0 = surprise, 1 = show |
| 0x98 | `DAT_00908564` | Number of games index | 0…5 → 3,10,21,50,100,1000 |
| 0x99 | `DAT_00908565` | Constant speed index | 0…9 → 30…150 |
| 0x9A | `DAT_00908566` | Accelerating “from” index | 0…9 → 30…150 |
| 0x9B | `DAT_00908567` | Accelerating “to” index | 0…9 → 30…150 |
| 0x9C | `DAT_00908568` | Sound effects | 0 = off, 1 = on |
| 0x9D | `DAT_00908569` | Background effect | 0 = off, 1 = on |
| 0x9E | `DAT_0090856a` | Speech | 0 = off, 1 = on |
| 0x9F | `DAT_0090856b` | Music | 0 = off, 1 = on |
| 0xA0 | `DAT_0090856c` | Stereo swap | 0 = left→left / right→right, 1 = swapped |
| 0xA1…0xA3 | – | 3 bytes padding; shipped file contains `0x20 0x20 0x20` |

Speed index → value (`FUN_0089f56c`, `0x89f56c`):

```
0→30  1→40  2→50  3→60  4→70  5→80  6→90  7→100  8→120  9→150
```

#### Shipped default `wurmiemania.cfg` decoded

Players 1–12 (`type, job, left, right, fire, team`):

| # | Type | Job | Left | Right | Fire | Team |
|---:|---|---:|---:|---:|---:|---:|
| 1 | 2 Human | 6 killer | 37 (`Left`) | 39 (`Right`) | 40 (`Down`) | 1 |
| 2 | 2 Human | 6 killer | 81 (`Q`) | 90 (`Z`) | 65 (`A`) | 1 |
| 3 | 1 OFF | 255 random | 37 | 39 | 40 | 2 |
| 4 | 1 OFF | 6 | 81 | 69 (`E`) | 87 (`W`) | 2 |
| 5 | 1 OFF | 6 | 33 (`PgUp`) | 36 (`Home`) | 35 (`End`) | 2 |
| 6 | 1 OFF | 6 | 55 (`7`) | 36 (`Home`) | 96 (`Num0`) | 2 |
| 7 | 1 OFF | 6 | 65 (`A`) | 66 (`B`) | 67 (`C`) | 2 |
| 8 | 1 OFF | 6 | 27 (`Esc`) | 47 (`/`) | 40 (`Down`) | 2 |
| 9 | 1 OFF | 6 | 68 (`D`) | 76 (`L`) | 40 | 2 |
| 10 | 1 OFF | 6 | 33 | 36 | 35 | 2 |
| 11 | 1 OFF | 6 | 81 | 90 | 65 | 2 |
| 12 | 1 OFF | 6 | 32 (`Space`) | 51 (`3`) | 40 | 2 |

Global bytes: bonus=1, speed mode=1 (constant), start position=3
(proportional random), show game number=1, game time=1, real time=1, score=1,
positions=1 (show), games index=3 (50), constant speed=2 (50), from=4 (70),
to=2 (50), sounds=1, background=1, speech=1, music=1, stereo=0.

> The published setup screenshot uses a different configuration (numpad keys,
> job `Atomic Bomber`), so treat the screenshot as illustrative only.

### 4.2 `keys.dat`

* Extracted from `dat.pak` to the working directory.
* Plain text, CRLF, **2 lines per key**, 93 entries, no header.
* Line 1 = decimal key code (0…255); line 2 = display name (Slovak/English
  names such as `left`, `right`, `up`, `down`, `space`, `enter`, `esc`,
  `num0`…`num9`, `kleft`, `kright`, `pgup`, `pgdn`, `home`, `end`, `ins`,
  `del`, `tab`, `caps`, `shift`, `ctrl`, `alt`, `scrl`, `f1`…`f12`,
  `rovnasa` (`=`), `bodka` (`.`), `ciarka` (`,`), `bodkociarka` (`;`),
  `apostrof` (`'`), `lomnitko` (`/`), `lomnitkoopacne` (`\`), brackets, etc.).
* Loaded by `FUN_008b996c` (`0x8b996c`): code → `DAT_00908570[i*8]`,
  name → `DAT_00908574[i*8]`.
* `FUN_0089f3e8` (`0x89f3e8`) looks a code up and returns its name; unknown
  codes fall back to the short string `"f12"` at `0x89f46c`.

### 4.3 `menu_items.dat`

* Plain text, CRLF, **3 lines per record**: `texture_name`, `width`, `height`.
* 234 records. It is loaded by `FUN_008b0164` (`0x8b0164`, lines 642–699) into
  three parallel arrays:
  `DAT_009054cc[i]` = name, `DAT_009054d0[i]` = width,
  `DAT_009054d4[i]` = height; count is `DAT_009054c8`.
* These are the natural sizes used to build and hit-test every menu sprite
  before the actual BMP/texture is loaded. Important examples:

```
empty 16x16          press_a_key 106x18      score_limit 68x16
bonus 64x15          speed 62x19             starting_position 164x19
game_number 138x16   game_time 110x16        real_time 98x16
score 58x16          positions 92x16         show 54x16 / hide 44x16
sounds 75x16         speech 72x17            music 60x15
leftright 56x32      rightleft 56x32         back 48x15
deathmatch 115x16    team_deathmatch 168x16  set_up 56x19
about 60x16          quit 45x18              glscene 116x48
ultimately 176x48    copyright 241x16        about_pic 512x336
select_more_players 180x19                    select_more_teams 168x16
loading 87x15        please_wait 127x15       congratulations 148x18
main_menu 97x15      exit_program 118x18      won_this_round 135x15
draw_game 99x18      hit_the_fire_button 163x15  get_ready 87x17
ready 56x17          waiting 70x18            go 31x15
job names and all key names as listed in §4.2
```

### 4.4 `music.dat` and `sounds.dat`

`music.dat` (20 records, each followed by a blank line: id, filename, three
metadata integers; 6 lines per record), parsed by `FUN_008c0d28` (`0x8c0d28`):

```
id            filename          metadata
1             dlz-i1rm.xm       2 3 42
2             poppia.xm         2 3 47
3             antipa16.mod      1 2 38
4             antipa24.mod      1 2 119
5             antipa38.mod      1 2 17
...
20            _za_lov1.xm       1 2 42
```

`sounds.dat` (42 records, 2 lines each: id, filename; ids 2…43), parsed by
`FUN_008c0b74` (`0x8c0b74`):

```
2 laser.mp3      3 atomovka.mp3   4 bonus.mp3     5 viruses.mp3
6 teleport.mp3   7 pause.mp3      8 poison.mp3    9 menuclick.mp3
10 key.mp3       11 on.mp3        12 off.mp3      13 death.mp3
14 ceresna.mp3   15 srdce.mp3     16 atomicalarm.mp3 17 digger.mp3
18 faster.mp3    19 multiplier.mp3 20 repeller.mp3 21 reverser.mp3
22 slower.mp3    23 speeder.mp3   24 traveller.mp3 25 xonix.mp3
26 crowd.mp3     27 rocket.mp3    28 rocketboom.mp3 29 bomb.mp3
30 fireball.mp3  31 bombeaten.mp3 32 thick.mp3    33 infernal.mp3
34 erekcia.mp3   35 gulomet.mp3   36 s_1.mp3      37 s_2.mp3
38 s_3.mp3       39 s_fight.mp3   40 s_neplayers.mp3 41 s_neteams.mp3
42 s_welcome.mp3 43 s_winner.mp3
```

`preload.dat` (2918 bytes) is a list of material-library/texture pairs consumed
by states 100/101; it is not needed for UI emulation, only for asset streaming.

---

## 5. Score, round and match logic

### 5.1 Data

| Global | Meaning |
|---|---|
| `DAT_0092cf64[0..11]` | Deathmatch round wins per player |
| `DAT_0092cf98[0..3]` | Team round wins per team (team number 1…4 stored at index 0…3) |
| `DAT_0092cf28` | Remaining games counter; initialised from cfg games index at match start |
| `DAT_0092cf94` | Mode: 0 = deathmatch, 1 = team deathmatch |
| `DAT_0092d0c8[0..11]` | “Ready” latch used by state 8 |
| `DAT_009053a4[0..255]` | Current keyboard state snapshot |
| `DAT_0092cf2c…38` | HUD digits for game number |
| `DAT_0092cf3c…4c` | HUD digits for game time |
| `DAT_0092cf50…60` | HUD digits + colon for real time |
| `DAT_0092cfa8[12]`, `DAT_0092cfd8[48]` | HUD rank number + 4 score digits (deathmatch) |
| `DAT_0092d098[12]`, `DAT_0092cfd8[48]` | HUD team number + 4 score digits (team mode) |

### 5.2 Starting a match

* Deathmatch requires `FUN_008b9bd4() >= 2` (at least two non-OFF players).
* Team match requires `FUN_008b9e20() >= 2` (at least two distinct team numbers
  among active players).
* On start: mode set, the corresponding score array cleared, menu removed,
  `FUN_008bbfe8` builds all HUD sprites, `FUN_008a295c` hides menu sprites, and
  `state = 0`.
* `FUN_008bbfe8` also maps the games index to the counter:

```
index 0→3, 1→10, 2→21, 3→50, 4→100, 5→1000
```

### 5.3 Round end

A round ends when fewer than two individual worms (deathmatch) or fewer than
two teams (team match) are alive. `FUN_008ba298` counts worms with `+4 != 0`;
`FUN_008ba1d0` counts distinct team numbers among alive worms.

In state 6:

1. Decrement `DAT_0092cf28` once.
2. Determine the survivor:
   * deathmatch: `FUN_008bd684()` returns the only alive player index;
   * team: `FUN_008bd6c4()` returns the only alive team index (0…3).
3. If a survivor exists: increment `DAT_0092cf64[player]` or
   `DAT_0092cf98[team]`, show `won_this_round` with the winner’s colour
   (deathmatch) or team number (team mode). Otherwise show `draw_game`.
4. If `DAT_0092cf28 > 0` → state 8 (next round ready).
   If `DAT_0092cf28 == 0` → state 7 (match over, `congratulations`).

There is no “first to N points” test: the match length is the number of games
selected in setup. The HUD “Game Number” is the *remaining* games counter.

### 5.4 HUD scoreboard ranking

`FUN_008baabc` (`0x8baabc`) is **not** called every game frame. It is called:

* at round start from state 0 (line 848);
* after a score increment on each round-end path (lines 1133, 1165);
* every frame of the match-over screen (state 7, line 1471).

It rebuilds the scoreboard in score order:

* Deathmatch:
  * rank order is computed with a bubble sort in `FUN_008b9ca0` (`0x8b9ca0`):
    active player indices are sorted descending by `DAT_0092cf64`.
  * for display row `i`, it takes the player at rank `i`, sets the rank-number
    sprite texture to player colour + number (`FUN_008bbe18`), and renders the
    score digits from `DAT_0092cf64[player]`.
* Team match:
  * teams are sorted by `DAT_0092cf98` in `FUN_008b9fd8`.
  * for display row `i`, it shows the team number, a `team`-textured panel and
    the team score digits.
* Score digits are right-aligned by shifting earlier digits left by 8 px
  (`_DAT_008bb80c = 8.0`).

Because ranking is recomputed on those events, the displayed order changes at
round start/end (and continuously on the match-over screen), not while a round
is in progress.

### 5.5 Winner / draw / congratulations screens

Intermediate round end (state 8 entry):

* `won_this_round` at (0x104,0x78) next to the winner colour swatch at
  (0xe1,0x75); or team number at (0x10a,0x7c) plus `won_this_round` at
  (0x123,0x79);
* `draw_game` at (0x109,0x78);
* `main_menu` at (350,350), `exit_program` at (350,370);
* `hit_the_fire_button` at (205,200), scale 1.5;
* `waiting`/`ready` labels in the three groups described in §1.3.

Final match end (state 7):

* `congratulations` at (230,100), scale 1.3;
* `main_menu` at (380,370), `exit_program` at (380,390), scale 1.1;
* `s_winner.mp3` speech, then `crowd.mp3` after 4 s (0.1 s when speech is off);
* no per-player `won_this_round` row is added on this final path.

“Replay”, “start”, “create”, “join” and all `network_*` textures exist in
`menu_items.dat` but are **not used in this build** (legacy assets).

---

## 6. Sound and speech handling

Three independent gates:

| Gate | Global | Effect |
|---|---|---|
| Sound effects | `DAT_00908568` | `FUN_008c0468` / `FUN_008c0674` do nothing when 0 |
| Speech | `DAT_0090856a` | `FUN_008c03fc` does nothing when 0; it temporarily forces the sound gate on |
| Music | `DAT_0090856b` | `FUN_008c0718` / `FUN_008c0828` do nothing when 0 |
| Stereo | `DAT_0090856c` | swaps BASS pan channels |

`FUN_008c0674` is the positional version of `FUN_008c0468`: it computes volume
from the sound source’s on-screen distance/pan and clamps the volume to
−100…100 before calling `FUN_008c0468`.

### 6.1 Speech (`FUN_008c03fc`)

| Event | File | Where |
|---|---|---|
| First main-menu entry | `s_welcome.mp3` | state 0x29, once after a short delay (`DAT_0092d37d/37e`, timer `_DAT_0092d380`) |
| Not enough players for deathmatch | `s_neplayers.mp3` | state 0x29 hover/click id 2 |
| Not enough teams for team match | `s_neteams.mp3` | state 0x29 hover/click id 3 |
| Countdown 3/2/1 | `s_3.mp3`, `s_2.mp3`, `s_1.mp3` | states 200/201/202 |
| Countdown GO | `s_fight.mp3` | state 203 |
| Match over | `s_winner.mp3` | state 6 final path |

### 6.2 UI sound effects (`FUN_008c0468`)

| Event | File |
|---|---|
| Any successful menu click | `menuclick.mp3` |
| Key press / rebind / ready | `key.mp3` |
| Toggle on | `on.mp3` |
| Toggle off | `off.mp3` |
| Match-over crowd | `crowd.mp3` |
| Bonus pickup | `bonus.mp3` (`FUN_008a1894` line 198) |
| Worm death | `death.mp3` (`FUN_0089e114` line 76) |

### 6.3 Gameplay sound effects

Observed call sites (all positional through `FUN_008c0674` unless noted):

| Event | File | Call site |
|---|---|---|
| Laser shot | `laser.mp3` | `FUN_00897ea8` line 482 |
| Fireball | `fireball.mp3` | `FUN_00897ea8` line 442 / `FUN_0089f610` line 520 |
| Reverse move | `reverser.mp3` | `FUN_00897ea8` line 404 |
| Multiplier split | `multiplier.mp3` | `FUN_00897ea8` lines 624, 1392 |
| Teleport | `teleport.mp3` | `FUN_00897ea8` lines 1572, 2554, 2566, 2578, 2590 |
| Virus release | `viruses.mp3` | `FUN_00897ea8` lines 848, 1864 / `FUN_0089f610` line 1291 |
| Rocket launch | `rocket.mp3` | `FUN_00897ea8` line 1043 / `FUN_0089f610` line 1274 |
| Atomic alarm | `atomicalarm.mp3` | `FUN_00897ea8` line 1268 |
| Erector | `erekcia.mp3` | `FUN_00897ea8` line 1439 |
| Shooter burst | `gulomet.mp3` | `FUN_00897ea8` line 1615 |
| Bomb eaten | `bombeaten.mp3` | `FUN_0089f610` line 916 |
| Heart bonus | `srdce.mp3` | `FUN_0089f610` ~1210 |
| Poison | `poison.mp3` | `FUN_0089f610` ~1230 |
| Speed up | `faster.mp3` | `FUN_0089f610` ~1255 |
| Slow down | `slower.mp3` | `FUN_0089f610` ~1280 |
| Digger | `digger.mp3` | `FUN_0089f610` ~1315 |
| Xonix | `xonix.mp3` | `FUN_0089f610` ~1333 |
| Cherry / bonus | `ceresna.mp3` | `FUN_0089f610` line 218 |
| Rocket explosion | `rocketboom.mp3` | `FUN_008b42cc` lines 2249, 2360, 2449 |
| Atomic bomb | `atomovka.mp3` | `FUN_008b42cc` line 1285 |
| Bomb | `bomb.mp3` | `FUN_008be488` line 210 |
| Job speeder | `speeder.mp3` | `FUN_008af568` line 247 |
| Job traveller | `traveller.mp3` | `FUN_008af568` line 230 |
| Pauser | `pause.mp3` | `FUN_008af568` line 309 |
| Repeller | `repeller.mp3` | `FUN_008af568` line 357 |
| Infernal | `infernal.mp3` | `FUN_008af568` line 406 |
| Thicker | `thick.mp3` | `FUN_008af568` line 442 |

### 6.4 Music

* Main menu: `dlz-i1rm.xm` immediately, then a random track from the 18-entry
  hard-coded list in `FUN_008c0828` whenever the channel becomes idle.
* Match: same random track selection (state 0 and state 1).
* Round end: `antipa38.mod` on the intermediate path; the final path uses
  `s_winner` speech and `crowd` instead.
* `music.dat` contains 20 tracks; only 18 are reachable from the random
  selector.

---

## 7. HUD and PostRender

### 7.1 PostRender (`GLSceneViewer1PostRender` = `FUN_00896d34`, `0x896d34`)

**PostRender does not draw player mana, health or status boxes.** It draws only
the loading progress bar:

* It begins an immediate-mode 2D polygon with `FUN_0088c65c` using the viewer
  size.
* If `DAT_00908d80 != 0`, it draws a yellow (`0xffff00`) rectangle using the
  globals `DAT_00908d70/DAT_00908d74` (x,y) and
  `DAT_00908d78/DAT_00908d7c` (width,height), plus dark-yellow fill lines.
* If `state == 100` and `DAT_00908f20 >= 0`, it draws a green (`0x00ff00`)
  border and a dark-green (`0x00a000`) fill whose width is
  `DAT_00908f24 / DAT_00908f20` of the bar:
  `x = (i*89)/count + 279`. This is the asset-preload progress bar.

No other HUD is drawn in PostRender. All in-game status is sprite/GLScene based.

### 7.2 HUD creation (`FUN_008bbfe8`, `0x8bbfe8`)

HUD sprites are created once at match start, depending on the “show …” flags.
Labels are scaled by **0.8** (`0x3fe99999`):

| Label | Position | Size | Condition |
|---|---:|---|---|
| `game_number` | 128,4 | 138×16 | `DAT_0090855f` |
| `game_time` | 340,4 | 110×16 | `DAT_00908560` |
| `real_time` | 496,4 | 98×16 | `DAT_00908561` |
| `score` | 128,22 | 58×16 | `DAT_00908562` |

Digit sprites are 32×32 (texture glyphs). Their positions:

* **Game number** (`FUN_008ba7b0`): digits start at x = **260**, y = **20**,
  spacing **12 px** leftwards for extra digits. Value = remaining games
  (`DAT_0092cf28`). It is refreshed at the start of each round.
* **Game time** (`FUN_008bb810`): digits start at x = **450**, y = **20**,
  spacing **12 px** leftwards; up to 5 digits of elapsed game seconds.
* **Real time** (`FUN_008bbc60`): fixed positions HH:MM,
  hours tens = 596, hours units = 608, colon = 611,
  minutes tens = 627, minutes units = 639; y = 20. The colon texture is
  `dvojbodka`. Values are the current local wall-clock hour/minute
  (`FUN_0080a614` / `FUN_0080a2f0`).
* **Score — deathmatch** (`FUN_008baabc` lines 139–500):
  * rank number: 12×12 sprite at x = **190 + 37·i**, y = **28**;
  * score: four 24×24 digit sprites at x = **195 + 37·i + 8·digit**,
    y = **48** (most significant digit left).
  * Texture for the rank number is the player colour (`cRRGGBB`), so the
    scoreboard number is coloured per player.
* **Score — team** (`FUN_008baabc` lines 580–940):
  * team panel: 51.2×25.6 sprite, texture `team`, at x = **210 + 87·i**,
    y = **35**;
  * team number: 32×32 sprite at x = **246 + 87·i**, y = **38**;
  * team score: four 24×24 digits at x = **198 + 87·i + 8·digit**, y = **48**.

Only non-OFF players (deathmatch) or teams that have at least one non-OFF
player (team mode) are shown, in score order. Worms that died during the round
remain on the scoreboard.

### 7.3 Playfield rendering

`GLSceneViewer1BeforeRender` = `FUN_008b240c` (`0x8b240c`) draws the map,
walls, static sprites, bonus/malus objects and worms. It respects
“Positions = Surprise”: while the state is one of
`2,3,200,0xc9,0xca,0xcb,0xcc` and `DAT_00908563 == 0`, the worms are not drawn
so they appear only after GO. Background-effect lines are toggled by
`DAT_00908569`.

---

## 8. Clean pseudocode and implementation tables

### 8.1 Rust-ish pseudocode

```rust
// Called once per frame.
fn on_cadence_tick(dt: f32) {
    match state {
        0 => {
            load_cfg();
            resolve_random_jobs();
            reset_round_state();
            assign_start_slots_and_shuffle(101);
            place_worms_for_starting_position();
            build_hud();
            add_text("get_ready", 215, 235, 20000);
            set_timer(0.0);
            state = 2;
        }
        2 => {
            current_speed = 15.0;
            if now() - state_timer > 0.5 { state = 200; }
            update_visible_worms();
        }
        200 => { after(0.6) { show_countdown("3", 287, 223); speech("s_3.mp3"); state=201; } }
        201 => { after(0.6) { show_countdown("2", 287, 223); speech("s_2.mp3"); state=202; } }
        202 => { after(0.6) { show_countdown("1", 287, 223); speech("s_1.mp3"); state=203; } }
        203 => { after(0.6) { show_countdown("go", 247, 223); speech("s_fight.mp3"); state=204; } }
        204 => { if now()-state_timer > 0.5 { clear_key_state(); state = 1; } }

        1 => {
            update_speed();
            for p in active_players { update_worm(p); }
            update_world_collisions_and_effects();
            update_hud();
            if alive_players_or_teams() < 2 {
                remove_countdown_and_result_items();
                remaining_games -= 1;
                if remaining_games > 0 { show_round_result(); state = 8; }
                else                   { show_congratulations(); state = 7; }
            }
        }

        6 => { /* folded into the 1 handler above in the real binary */ }

        8 => {
            draw_round_result_and_ready_panel();
            for p in players {
                if p.control_type == HUMAN && !p.ready && fire_key_pressed(p) {
                    p.ready = true;
                    play("key.mp3");
                    replace_text(30000 + p.index, "waiting", "ready");
                }
            }
            if all_non_off_players_ready() {
                remove_ready_items();
                state = 0;
            }
            if click_id == 20000 { state = 4; play("menuclick.mp3"); }
            if click_id == 20001 { quit(); }
        }

        7 => {
            draw_congratulations_and_menu();
            if now() > crowd_timer { play_once("crowd.mp3"); }
            if click_id == 20000 { state = 4; play("menuclick.mp3"); }
            if click_id == 20001 { quit(); }
        }

        4 => { restore_scene(); hide_hud(); stop_all_music(); state = 0x28; }

        0x28 => {
            clear_menu();
            build_main_menu_items();
            hide_warning_items();
            play_music_or_random("dlz-i1rm.xm");
            reset_marquee();
            state = 0x29;
        }
        0x29 => {
            hover_and_click_test();
            if click_id == 2 { /* start deathmatch or warn */ }
            if click_id == 3 { /* start team match or warn */ }
            if click_id == 7 { load_cfg(); draw_setup(); state = 0x2a; }
            if click_id == 11 { show_about(); state = 0x37; }
            if click_id == 12 { quit(); }
            update_marquee(dt);
        }

        0x2a => handle_setup_click(),          // -> 0..0x35 / 0x28
        0x2b..=0x35 => handle_modal_click(),    // -> 0x2a
        0x37 => { draw_about(); if clicked { state = 0x29; } }

        100 => { draw_loading(); stream_one_material(); if done { state = 0x65; } }
        0x65 => { finish_loading(); state = 0x28; }

        _ => {} // all other states are no-ops / unreachable legacy
    }
}
```

### 8.2 Menu / setup / HUD rectangle summary

```text
MAIN MENU (640x480, Y down, scale 1.2 unless noted)
  select_more_players  250,110   216 x  22.8  id 13 (hidden)
  select_more_teams    262,110   201.6x 19.2  id 14 (hidden)
  deathmatch           270,160   138 x 19.2   id 2
  team_deathmatch      270,190   201.6x 19.2  id 3
  set_up               270,240    67.2x 22.8  id 7
  about                270,290    72 x 19.2   id 11
  quit                 270,340    54 x 21.6   id 12
  glscene              480,420   116 x 48     scale 1.0
  ultimately            10,420   176 x 48     scale 1.0
  copyright            210,460   241 x 16     scale 1.0

SETUP SCREEN (scale 1.1)
  headers y=78: player(7), team(84), active(158,id99), left(256),
                right(329), fire(402), job(476,id199)
  back                574,454    52.8x16.5   id 1
  rows i=0..11:
    player #           26,101+16i   (i+1)
    team               84, 98+16i   N+"c"        id 2000+i
    active            158, 98+16i   off/human/cpuiq0/cpuiq10  id 100+i
    left key          256, 98+16i   key name     id 300+i
    right key         329, 98+16i   key name     id 400+i
    fire key          402, 98+16i   key name     id 500+i
    job               476, 98+16i   job name     id 200+i
    colour swatch       7,100+16i   14.4x14.4    row colour
  bottom:
    bonus              26,302  value 100,302  id 700
    speed              26,326  value 100,327  id 800
    from               240,327 value 320,329  id 1300
    to                 400,327 value 448,329  id 1400
    constant                      222,329    id 1200
    starting_position  26,350  value 222,351  id 900
    score_limit/games  26,374  value 200,377  id 1100
    background_effect  26,430  value 230,431  id 1006
    sounds             26,454  value 114,455  id 1005
    speech            170,454  value 256,455  id 1008
    music             314,454  value 387,455  id 1007
    stereo            450,439  61.6x35.2     id 1009
    game_number       340,374  value 520,375  id 1000
    game_time          26,390  value 200,391  id 1001
    real_time         340,390  value 520,391  id 1002
    score              26,406  value 200,407  id 1003
    positions         340,406  value 520,407  id 1004

HUD (scale 0.8 labels)
  game_number label  128,4   110.4x12.8    digits x=260,y=20 step -12
  game_time   label  340,4    88  x12.8    digits x=450,y=20 step -12
  real_time   label  496,4    78.4x12.8    HH 596/608, ':' 611, MM 627/639, y=20
  score       label  128,22   46.4x12.8
  deathmatch scoreboard: rank 12x12 at (190+37i,28);
                         4 digits 24x24 at (195+37i+8d,48)
  team scoreboard:       panel 51.2x25.6 at (210+87i,35);
                         team no. 32x32 at (246+87i,38);
                         4 digits 24x24 at (198+87i+8d,48)
```

### 8.3 Porting notes / caveats

* Menu text is **pre-rendered textures**, not VCL labels. A Rust port can either
  ship the original `menu_items.dat` textures or substitute a bitmap font while
  preserving the rectangles above.
* All positions are pre-scale; the hit box is `x … x + width·scale_x`,
  `y … y + height·scale_y`.
* `menu_items.dat` widths are authoritative for hit-testing even before the
  texture is loaded.
* The key display fallback for unknown codes is the literal string `"f12"`
  (`0x89f46c`); cfg files may contain mouse-button codes 1/2 that are not in
  `keys.dat`, so the setup screen will show the fallback for those.
* `0xff` job means “random”; it is resolved at the start of every round, so the
  job cell shows the random job icon only until the first round.
* States `3`, `5`, `9`, `10…36` (the old logo/camera intro) and `54` are
  unreachable or no-op in this build; `40–53` are the live main-menu/setup
  states. Do not implement the old intro unless you intentionally restore it.
* The original implementation decrements `DAT_0092cf28` in state 6 **once per
  round** (state 6 immediately leaves for state 8 or 7), so it behaves as the
  remaining-games counter. Preserve that semantic rather than a per-frame
  decrement.
* `PostRender` is only a loading bar; do not put gameplay HUD there if you want
  to match the original layering.

---

## Appendix A — quick address index

| Address | Decomp file | Purpose |
|---:|---|---|
| `0x8a60e0` | `008a60e0_FUN_008a60e0.c` | master state machine / UI click dispatch |
| `0x896d34` | `00896d34_FUN_00896d34.c` | PostRender loading bar |
| `0x8b240c` | `008b240c_FUN_008b240c.c` | BeforeRender map/worm drawing |
| `0x8b992c` | `008b992c_FUN_008b992c.c` | mouse move → `DAT_009054bc/c0` |
| `0x8b9954` | `008b9954_FUN_008b9954.c` | click latch |
| `0x89468c` | `0089468c_FUN_0089468c.c` | menu-item constructor |
| `0x8949d8` | `008949d8_FUN_008949d8.c` | add menu item |
| `0x894a58` | `00894a58_FUN_00894a58.c` | add menu item with explicit w/h |
| `0x89496c` | `0089496c_FUN_0089496c.c` | clear menu list |
| `0x894bf4` | `00894bf4_FUN_00894bf4.c` | remove item by id |
| `0x894cb8` / `0x894c88` | `00894cb8…`, `00894c88…` | hide/show item by id |
| `0x894c2c` | `00894c2c_FUN_00894c2c.c` | rescale item by id |
| `0x89f130` | `0089f130_FUN_0089f130.c` | hover test, click id, pulse scale |
| `0x8a2b20` | `008a2b20_FUN_008a2b20.c` | setup screen renderer |
| `0x8b9ae4` / `0x8b9b5c` | `008b9ae4…`, `008b9b5c…` | cfg load / save |
| `0x8b996c` | `008b996c_FUN_008b996c.c` | keys.dat loader |
| `0x8b0164` | `008b0164_FUN_008b0164.c` | menu_items.dat loader / asset preload |
| `0x8c0b74` / `0x8c0d28` | `008c0b74…`, `008c0d28…` | sounds.dat / music.dat loaders |
| `0x8c0468` / `0x8c0674` | `008c0468…`, `008c0674…` | sound effect / positional sound |
| `0x8c03fc` | `008c03fc_FUN_008c03fc.c` | speech |
| `0x8c0718` / `0x8c0828` | `008c0718…`, `008c0828…` | music / random track |
| `0x8bbfe8` | `008bbfe8_FUN_008bbfe8.c` | HUD sprite creation |
| `0x8baabc` | `008baabc_FUN_008baabc.c` | HUD score update |
| `0x8ba7b0` / `0x8bb810` / `0x8bbc60` | see files | game-number / game-time / real-time digits |
| `0x8b9bd4` / `0x8b9e20` | `008b9bd4…`, `008b9e20…` | active player / active team counts |
| `0x8b9ca0` / `0x8b9fd8` | `008b9ca0…`, `008b9fd8…` | rank sort for deathmatch / team |
| `0x8bbe18` | `008bbe18_FUN_008bbe18.c` | player colour texture name |
| `0x8bd684` / `0x8bd6c4` | `008bd684…`, `008bd6c4…` | surviving player / team |
| `0x895d90` | `00895d90_FUN_00895d90.c` | FormCreate, welcome-script concatenation |
| `0x8c1628` | `008c1628_FUN_008c1628.c` | scrolling marquee animation |
| `0x8bf900` | `008bf900_FUN_008bf900.c` | RAR extraction from `dat.pak` (password in binary) |
