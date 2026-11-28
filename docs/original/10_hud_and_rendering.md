# HUD and rendering

Source: `analysis/decomp/decomp2/008bbfe8_FUN_008bbfe8.c`,
`008baabc_FUN_008baabc.c`, `008ba7b0_FUN_008ba7b0.c`,
`008bb810_FUN_008bb810.c`, `008bbc60_FUN_008bbc60.c`,
`008b240c_FUN_008b240c.c`, `00895d90_FUN_00895d90.c`,
`00897058_FUN_00897058.c`, `008bbe18_FUN_008bbe18.c`.
Constants decoded with `analysis/tools/pe.py f32|ext80|dump`.

Disassembly was used where Ghidra lost the stack arguments of the
immediate-mode helpers (`analysis/tools` has no disassembler; the commands
are listed inline, e.g. `objdump -d --start-address=0x8b26ef ...`).
`objdump` sees the PE at its linked addresses, which are the same as the
Ghidra VAs.

## Overview

Two independent rendering layers exist:

1. **Immediate-mode overlay** inside the form's `BeforeRender` handler
   `FUN_008b240c` (the DFM assigns `BeforeRender = GLSceneViewer1BeforeRender`,
   `analysis/TFORM1.dfm.txt:26`). It draws, in this order:
   background grid (if enabled), playfield border, the 12 mana bars, and the
   map cells. Everything is in absolute 640x480 screen pixels, top-left
   origin, one map cell = one 1-pixel `GL_POINT`.
2. **GLScene `TGLHUDSprite`/`TGLHUDText` objects**. `FUN_008bbfe8` creates the
   scoreboard sprites when a match is started from the menu; `FUN_008ba7b0`,
   `FUN_008baabc`, `FUN_008bb810`, `FUN_008bbc60` update their textures and
   positions. `TGLHUDSprite.Position` is the **centre** of the sprite in
   pixels (x right, y down), and `Width`/`Height` are the sprite size.

`FUN_008b240c` only draws in the states where the playfield is visible
(`008b240c_FUN_008b240c.c:246`):

```c
if (((DAT_00905354 < 4) || ((byte)(DAT_00905354 - 6) < 3)) ||
    ((byte)(DAT_00905354 + 0x38) < 5)) {
```
i.e. states 0..3, 6..8 and 200..204.

## Data layout

| Address | Type | Meaning | Evidence |
|---|---|---|---|
| `DAT_0092cf2c..38` | 4 x `TGLHUDSprite*` | game-number digits, 32x32, sprite centre y=20 | `008bbfe8:241-278` |
| `DAT_0092cf3c..4c` | 5 x `TGLHUDSprite*` | game-time digits, 32x32, y=20 | `008bbfe8:280-326` |
| `DAT_0092cf50..5c` | 4 x `TGLHUDSprite*` | real-time digits, 32x32, y=20 | `008bbfe8:327-364` |
| `DAT_0092cf60` | `TGLHUDSprite*` | 16x16 colon, y=12, x=611 | `008bbfe8:363-371,665-673` |
| `DAT_0092cfa8[0..11]` | 12 x `TGLHUDSprite*` | player colour swatches, 12x12, y=28 | `008bbfe8:388-420` |
| `DAT_0092cfd8[4*p+d]` | 48 x `TGLHUDSprite*` | score digits (4 per player), 24x24, y=48 | `008bbfe8:423-490` |
| `DAT_0092cf64[0..11]` | `int[12]` | player scores | `008a60e0:2100` |
| `DAT_0092cf98[0..3]` | `int[4]` | team scores | `008a60e0:2138` |
| `DAT_0092cf94` | `int` | 0 = deathmatch HUD, 1 = team HUD | `008a60e0:2086,2124` |
| `DAT_0092cf28` | `int` | "Game Number" displayed value; initialised from `DAT_00908564` | `008bbfe8:674-692`, `008ba7b0:34` |
| `DAT_00905370[0..11]` | `TCerv*` | worm/player objects; `+0x4c` TColor, `+0x50` second TColor (see Open questions), `+0x04` active-in-round, `+0x68` double mana | `00895d90:340-352`, `0089d998:25-26` |
| `DAT_008c8a54` | `byte[608*408]` | map cells, 0xFF = empty, else player index | `008b240c:1326` |

`TGLHUDSprite` class name is `TGLHUDSprite` (RTTI at `0x88e54c`); instance
size 0xB8. The material pointer is at object `+0x90` (`[0x24]`), the
position/scale point at `+0x44` (`[0x11]`), with X at `+0x18` and Y at `+0x1c`
(`FUN_0086cdb8`, `FUN_00888ce4` = width, `FUN_00888cbc` = height).

## Exact algorithm

### 1. HUD creation — `FUN_008bbfe8`

Called only from the main menu when `deathmatch`/`team_deathmatch` is chosen
(`008a60e0:2090` and `:2128`), after `FUN_008ba554` (result panels) and before
the first round. It is gated by the four cfg flags:

```c
// 008bbfe8_FUN_008bbfe8.c:217
if (DAT_0090855f != '\0') {          // "game_number" shown
  FUN_008949d8(DAT_009054b0,0x80,4,1,0x9999999a,0x3fe99999,0,
               (uint *)"game_number",1);
}
// :223  DAT_00908560 -> "game_time" at (0x154,4)
// :226  DAT_00908561 -> "real_time" at (0x1f0,4)
// :229  DAT_00908562 -> "score"     at (0x80,0x16)
```
`FUN_008949d8` adds a HUD text item; the arguments are
`(list, x, y, ?, colourLo, colourHi, ?, textureName, id)` and the positions are
the top-left of the text texture.  Scale pair `0x9999999a/0x3fe99999` is the
double `0.8`.

The game-number digits are four 32x32 sprites created at the same place and
hidden (`008bbfe8:241-278`):

```c
DAT_0092cf2c = FUN_00803d80(...,PTR_PTR_0088e490,...);   // TGLSprite
FUN_00888ce4(DAT_0092cf2c,...,32.0);                     // width
FUN_00888cbc(DAT_0092cf2c,...,32.0);                     // height
FUN_0086cdb8(DAT_0092cf2c[0x11],0,...,0x43a00000);       // X = 320
FUN_0086cdb8(DAT_0092cf2c[0x11],1,...,0x41a00000);       // Y = 20
FUN_0087783c(DAT_0092cf2c[0x24],&DAT_008bd190);          // blank material
(**(code **)(*DAT_0092cf2c + 0x3c))(DAT_0092cf2c,0);     // visible = false
```

Game-time creates **five** identical 32x32 sprites at `(320,20)`
(`DAT_0092cf3c..4c`), also hidden.

Real-time creates four 32x32 sprites at `(320,20)` plus the colon
(`008bbfe8:327-371`):

```c
FUN_00888ce4(DAT_0092cf60,...,16.0);
FUN_00888cbc(DAT_0092cf60,...,16.0);
FUN_0086cdb8(DAT_0092cf60[0x11],0,...,0x43a00000);   // X=320
FUN_0086cdb8(DAT_0092cf60[0x11],1,...,0x41400000);   // Y=12
```
At the end of the function the colon is placed at x=611 and shown
(`008bbfe8:665-673`):
```c
FUN_0087783c(DAT_0092cf60[0x24],(uint *)"dvojbodka");
FUN_0086cdb8((int *)DAT_0092cf60[0x11],0,...,0x4418c000);  // 611.0
```

The scoreboard is created only if `DAT_00908562 != 0` (`008bbfe8:373`).
For deathmatch (`DAT_0092cf94 == 0`) it creates, per *configured player*
(`FUN_008b9bd4()` returns the count of players whose cfg type is not 1):

* one colour swatch, 12x12, centre `(190 + 37*p, 28)`, visible, material =
  the texture name from `FUN_008bbe18(FUN_008b9c28(p))`;
* four score-digit sprites, 24x24, hidden, centre
  `(195 + 37*p + 8*d, 48)`, blank material.

```c
// 008bbfe8_FUN_008bbfe8.c:401
FUN_00888ce4(local_18,...,12.0);          // swatch width
FUN_00888cbc(local_18,...,12.0);          // swatch height
...
FUN_0086cdb8(local_18[0x11],0,...,(int)(float)(int)uVar4); // X=190+37*p
FUN_0086cdb8(local_18[0x11],1,...,0x41e00000);             // Y=28
```
`0x41e00000` is **28.0**, `0x42400000` is **48.0** (the initial digit Y).

For team mode (`DAT_0092cf94 == 1`, `008bbfe8:498-663`) the layout is
completely different: per *team* (`FUN_008b9e20()` teams,
`FUN_008b9eec(t)` team id):
* one 25.6x51.2 sprite at `(210 + 87*t, 35)` (`0x420c0000` = 35.0);
* one 32x32 team-number sprite at `(210 + 87*t + 36, 38)` (`0x42180000` = 38.0);
* four 24x24 score digits at `(195 + 87*t + 8*d, 48)`.

Finally the function sets `DAT_0092cf28` (the HUD "Game Number") from the
setup option `DAT_00908564` (`008bbfe8:674-692`): 3, 10, 21, 50, 100, 1000.
The setup screen labels this dropdown `score_limit` (`008a2b20:986-1004`), but
the HUD label texture is `game_number` and `DAT_0092cf28` is decremented once
per round (see `11_round_and_match_flow.md`).  This is an original naming
quirk.

The sprite `DAT_009054ac` (material `mania`, i.e. `wurmiemania.bmp` — loaded at
`008b0164:156` — a 128x128 bitmap) is made visible at 128x128 centred
`(56,56)` (`008bbfe8:235-239`): its screen rect is `(-8,-8)-(120,120)`, so the
logo is flush with the top-left corner.

### 2. Score update — `FUN_008baabc`

Called from `008a60e0` at game init (`:848`), at the round-result/match-over
screen (`:1133,1165`) and in state 7 (`:1471`).

Deathmatch branch (`008baabc:139-535`):
1. For each rank `r` in `0..count-1`, `FUN_008b9ca0(r)` returns the player
   index at that rank (players sorted by `DAT_0092cf64[]` descending, stable
   bubble sort, only configured players). The swatch sprite `DAT_0092cfa8[r]`
   gets that player's colour texture:
   ```c
   // 008baabc:152
   uVar3 = FUN_008b9ca0(local_10);          // player index at rank local_10
   FUN_008bbe18(uVar3,(int *)&local_1c);    // -> "cXXXXXX" colour texture
   FUN_0087783c(*(int *)(*(int *)(&DAT_0092cfa8 + local_10 * 4) + 0x90),local_1c);
   ```
   Note the swatch *index* is the rank, so the scoreboard is re-ordered by
   score every update.
2. For each rank, hides digit sprites `1..3` (`008baabc:179-197`), then shows
   as many digits as the score needs.  Digit 0 is the ones digit and is placed
   at `195 + 37*r`; a tens digit is placed at the same base and the ones digit
   is shifted right by 8.0 (`_DAT_008bb80c` = 8.0):
   ```c
   // 008baabc:237
   FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfd8 + uVar4*8) + 0x44),0,...,
                (int)fVar7);            // X = 0xc3 + 0x25*rank
   ```
   The score digits and swatch are therefore *not* per-player fixed: row
   position = rank, colour = player.

Team branch (`008baabc:538-...`): `FUN_008b9fd8(r)` returns the team id at
rank `r`.  It builds the list of teams that have at least one configured
player (`cfg[+0xd7]-1`), counts them in a 4-entry table, and sorts the team ids
by `DAT_0092cf98[]` descending with the same strict-`<` (stable) bubble sort as
`0x8b9ca0`; the rank is the array index (`008b9fd8:22-140`, comparison at
`:119`).  The team number
(1..4) is written into the `DAT_0092d098[]` 32x32 sprites and the team score
digits into the four 24x24 sprites per team at `(195 + 87*t + 8*d, 48)`.

### 3. Game number — `FUN_008ba7b0`

```c
// 008ba7b0_FUN_008ba7b0.c:31
DAT_0092cf30..38 visible = 0;
digit0 = DAT_0092cf28 % 10;  X = 260 (0x43820000);
if (DAT_0092cf28 > 9)  { digit1 = (n/10)%10;  digit0.X += 12 (0x8baab8); }
if (DAT_0092cf28 > 99) { digit2 = (n/100)%10; digit0.X += 12; digit1.X += 12; }
if (DAT_0092cf28 > 999){ digit3 = (n/1000)%10; digit0.X += 12; digit1.X += 12; digit2.X += 12; }
```
So the number is left-aligned at sprite centre x=260 (visible glyphs start
around x=245) and grows to the right in 12-px steps. Sprites are 32x32; the
digit glyph is drawn in the top-left ~10x11 of the frame (see Quirks).

### 4. Game time — `FUN_008bb810`

```c
// 008bb810_FUN_008bb810.c:37
if (DAT_00908560 != '\0') {
  local_c = FUN_00802b54();      // round(now - 0x905360), see 0x8bb839
  ... digits ...
  FUN_0086cdb8(DAT_0092cf3c[0x11],0,...,0x43e10000);   // X=450
}
```
`0x8bb839` shows the source:
`fldl 0x8c8a4c; fsubl 0x905360; call 0x802b54` — the rounded number of seconds
elapsed since the time stamp at `0x905360` (set in state 0, i.e. at round
start, `008a60e0:836`). Five digits max, ones at x=450, each further digit
shifts the ones digit by 12.0 (`_DAT_008bbc5c`).

### 5. Real-time clock — `FUN_008bbc60`

`FUN_0080a614`/`FUN_0080a2f0` decode the system time into hour (`local_6`) and
minute (`local_8`) words, then (`008bbc60:31-46`):

| sprite | digit | X |
|---|---|---|
| `DAT_0092cf50` | hour ones | 608 (`0x44180000`) |
| `DAT_0092cf54` | hour tens | 596 (`0x44150000`) |
| `DAT_0092cf58` | minute ones | 639 (`0x441fc000`) |
| `DAT_0092cf5c` | minute tens | 627 (`0x441cc000`) |

The colon sprite `DAT_0092cf60` sits at x=611, y=12, so the display is
`HH:MM` with Y=20 for the 32x32 digit frames.

### 6. Player colour textures — `FUN_008bbe18`

Index 0..11 maps to texture names `c00ff00`, `cff0000`, `c0000ff`, `c00ffff`,
`cffff00`, `cff00ff`, `c00ff80`, `c0080ff`, `c808080`, `cff8000`, `cff0080`,
`c8000ff` (`008bbe18:7-42`). These are the same twelve colours assigned to
`worm+0x4c` in FormCreate (`00895d90:340-352`, Delphi TColor = `$00BBGGRR`):

| idx | `+0x4c` | RGB | name |
|---:|---|---|---|
| 0 | 0x0000FF00 | 0,255,0 | green |
| 1 | 0x000000FF | 255,0,0 | red |
| 2 | 0x00FF0000 | 0,0,255 | blue |
| 3 | 0x00FFFF00 | 0,255,255 | cyan |
| 4 | 0x0000FFFF | 255,255,0 | yellow |
| 5 | 0x00FF00FF | 255,0,255 | magenta |
| 6 | 0x0080FF00 | 0,255,128 | spring green |
| 7 | 0x00FF8000 | 0,128,255 | azure |
| 8 | 0x00808080 | 128,128,128 | grey |
| 9 | 0x000080FF | 255,128,0 | orange |
| 10 | 0x008000FF | 255,0,128 | pink |
| 11 | 0x00FF0080 | 128,0,255 | purple |

### 7. `BeforeRender` — `FUN_008b240c`

#### 7.1 Background grid

If `DAT_00908569 != 0` (setup "background_effect") and the state is not 0
(`008b240c:249`):

* vertical spacing `DAT_0092d0f4` and horizontal spacing `DAT_0092d0f0` are
  random at round start (`FUN_008bf610`):
  * `DAT_0092d0f4 = random(0x50) + 0x14` = 20..99,
  * `DAT_0092d0f0 = random(100) + 0x14` = 20..119 (`008bf610:43-54`);
  * `DAT_0092d0e8/DAT_0092d0ec` are random scroll speeds 5..163 and 5..124;
  * `DAT_0092d0e4` is a random TColor.
* horizontal lines at `y = i * DAT_0092d0f4 + round(DAT_0092d0e8 * now)`
  spanning x = 0..640 (full screen, `0x8b252e-0x8b254e`);
* vertical lines at `x = i * DAT_0092d0f0 + round(DAT_0092d0ec * now)`
  spanning y = 0..480 (`0x8b25f5-0x8b261b`);
* line width 1 (`FUN_0088c8b4(piVar4,1)` at `008b240c:372`).

The grid is not clipped to the playfield; the screenshot
`analysis/reference/original_12p_game.png` has a full-width grid line at
y=47 (checked pixel-wise).

#### 7.2 Playfield border

Four `GL_LINES` after setting white (`008b240c:369-377`) form the rectangle
`(16,56)-(624,464)` (`0x8b2669-0x8b26ce`):
`(16,56)-(16,464)`, `(16,56)-(624,56)`, `(624,56)-(624,464)`,
`(16,464)-(625,464)`.  The two vertical lines rasterise at x=15 and x=623;
the horizontal lines appear at y=56 and y=464 (see the rasterisation note in
§7.4).

#### 7.3 Map cells

Two loops draw the 608x408 map array as individual `GL_POINTS`
(`008b240c:1315-1406`, helper `FUN_0088c924` = `glBegin(GL_POINTS)` +
`glVertex2i`):

```c
bVar1 = (&DAT_008c8a54)[uStack_20];      // 0xFF = empty
if (bVar1 != 0xff) {
  FUN_0088c858(piVar4, *(uint *)((&DAT_00905370)[bVar1] + 0x4c)); // or +0x50
  // vertex = (x + 16, y + 56)
}
```
Cell `(x,y)` with `x = 0..607`, `y = 0..407` is drawn at screen
`(16+x, 56+y)`. Colour source depends on state:
* states 0, 7, 8: `worm+0x50` (`008b240c:1334`);
* all other drawn states: `worm+0x4c` (`008b240c:1381`).
With the setup option "positions" (`DAT_00908563`) clear, no map is drawn in
states 2, 3, 200..204 (`008b240c:1360-1362`).

The map cell is one pixel; there is no head sprite here.  The bright head
blob seen in game is a GLScene object/light created in FormCreate (see 7.5).

#### 7.4 Mana bars (the twelve bars)

Each of the twelve player blocks is gated only by the player's active flag
`worm+4`. That flag is "alive/participating in this round": state 0 sets it
for every configured player (`008a60e0:665-695`) and the death path clears it
when the worm dies without a branch left to promote (`0089e114:64`).  A worm
that still has branches promotes one and keeps `+4` set.  The bar therefore
disappears when the player is eliminated, and a mid-game capture with fewer
than 12 outlines means fewer than 12 players are still in the round.

One block (player `p`, deathmatch layout) does:

1. set colour white, draw 4 one-pixel lines (outline);
2. set colour `worm+0x4c`, draw a filled quad (bright part);
3. compute the same colour with each RGB component halved (`>>1 & 0x7f`),
   draw a second filled quad (dark part).

The fills are drawn with `FUN_0088c93c` (GL_QUADS) and the outline with
`FUN_0088c8f4` (GL_LINES). Ghidra does not recover the stack arguments, so the
rectangles below were read from the push immediates and the `fstp` value
(`objdump -d --start-address=0x8b26d3 --stop-address=0x8b3fd5`).  The line
convention, verified against the border rectangle, is:
`(edx,ecx) -> (first_push, second_push)`.  The reconstructed bar rectangles
match the captured positions in
`analysis/reference/original_12p_game.png` (the green bar is at x=4..10,
y=64..145).

The fill height is `min(mana, 81.0)` pixels, because `FUN_008b23d0`
(`0x8b23d0`) clamps its double argument against the f32 at `0x8b2408`
(**81.0**, not 81.5) and returns `81.0`; then `fadds` adds the slot anchor
(64.0 for the top row). Mana itself is the double at `worm+0x68`, initialised
to **81.0** at spawn (`0089d998:25-26`, high dword `0x40544000`).

Example, player 0 (`008b240c:379-456`, disassembly `0x8b26e2-0x8b28d3`):

```c
// 008b240c_FUN_008b240c.c:379
if (*(char *)(DAT_00905370 + 4) != '\0') {
  FUN_0088c858((int)piVar4,0xffffff,...);          // white
  // lines (5,64)-(11,64), (5,146)-(12,146),
  //       (5,64)-(5,146), (11,64)-(11,146)   <- outline
  FUN_0088c858((int)piVar4,*(uint *)(DAT_00905370 + 0x4c),...);
  // quad x 6..9, y 64..64+min(mana,81)          <- bright fill
  // dark colour = (R>>1,G>>1,B>>1)
  // quad x 9..11, y 64..64+min(mana,81)         <- dark fill
}
```
The two quads are `x=6..9` and `x=9..11`; the outline spans x=5..11
(the bottom line is drawn to x=12).  All other blocks are identical with a
different anchor; the anchors are the constants at `0x8b4190`
(`64.0, 90.0, 180.0, 270.0, 145.0, 235.0, 325.0, 415.0`).  The full table:

| player | side | outline (x0,y0)-(x1,y1) | bright fill | dark fill | grows |
|---:|---|---|---|---|---|
| 0 | left | (5,64)-(12,146) | x 6..9, y 64..64+min(m,81) | x 9..11, same y | down |
| 1 | left | (5,154)-(12,236) | x 6..9, y 154..154+min(m,81) | x 9..11 | down |
| 2 | left | (5,244)-(12,326) | x 6..9, y 244..244+min(m,81) | x 9..11 | down |
| 3 | left | (5,334)-(12,416) | x 6..9, y 334..334+min(m,81) | x 9..11 | down |
| 4 | right | (629,64)-(636,146) | x 630..633, y 64..64+min(m,81) | x 633..635 | down |
| 5 | right | (629,154)-(636,236) | x 630..633, y 154.. | x 633..635 | down |
| 6 | right | (629,244)-(636,326) | x 630..633, y 244.. | x 633..635 | down |
| 7 | right | (629,334)-(636,416) | x 630..633, y 334.. | x 633..635 | down |
| 8 | bottom | (144,469)-(227,475) | x 145..145+min(m,81), y 469..472 | y 472..474 | right |
| 9 | bottom | (234,469)-(317,475) | x 235..235+min(m,81), y 469..472 | y 472..474 | right |
| 10 | bottom | (324,469)-(407,475) | x 325..325+min(m,81), y 469..472 | y 472..474 | right |
| 11 | bottom | (414,469)-(497,475) | x 415..415+min(m,81), y 469..472 | y 472..474 | right |

Each bar is thus 7 px wide (vertical) or 7 px tall (horizontal), with a 5-px
fill (3 px bright + 2 px dark), and the four bottom bars sit below the
playfield border (`y=469..475`, i.e. in the 464..480 bottom strip).  The
capture `analysis/reference/original_12p_game.png` corroborates this: the
bottom strip shows a filled (magenta) bar at x=325..405 and an outlined bar at
x=145..185, which are players 10 and 8.

**Rasterisation caveat.** A 1-px vertical `GL_LINES` segment written at code
x is rasterised one pixel to the left; horizontal segments and filled quads
are not shifted.  Evidence: the border is written at `x=16/624` and appears at
`15/623`; the left bar is written at `x=5/11` and appears at `4/10`; the right
bar at `629/635` appears at `628/634`.  Therefore the *visible* bar outlines
are `x=4..10` (left) and `x=628..634` (right), and the visible fills are
`x=6..8` bright + `x=9..10` dark (left), `x=630..632` bright + `x=633..634`
dark (right).  Pixel checks on the capture: at y=100 the left bar is
white@4, green@6-8, (0,127,0)@9-10, nothing@11; at y=470/471 the bottom bar is
`(255,0,128)` for rows 469-471 and `(127,0,64)` for rows 472-473.

### 7.5 Worm head/body sprites — `FUN_00895d90` / `FUN_00897058`

FormCreate creates, for each of the 13 `TCerv` objects (`00895d90:186-217`):

* `worm+0x120c` and `worm+0x1210`: two `TGLLightSource` objects
  (`FUN_00893574`, `PTR_PTR_008930fc`), configured with colour components and
  made visible (`00895d90:277-291,298-314`);
* `worm+0x1214` and `worm+0x1218`: two attached glow sprites
  (`FUN_00893d74`, `PTR_PTR_00893480`), initially 0x0;
* `worm+0x1224`/`+0x1228` link the light to the glow.

`FUN_00897058` allocates the rest of the per-worm sprites (offsets are
dword indices in the decompiled file; byte offsets shown here):

| byte offset | count | later texture (from `FUN_0089e368`) |
|---|---:|---|
| `+0x74` (`[0x1d]`) | 1 | `shot` 16x16 |
| `+0x1e4` (`[0x79]`) | 1 | `rip` 16x16 |
| `+0x11f0` (`[0x47c]`) | 1 | reticle (hidden) |
| `+0xa4` (`[0x29..0x2f]`) | 7 | `tripple` 10x10 |
| `+0x17c` (`[0x5f..0x62]`) | 4 | `laserh`/`laserv` 12x12 |
| `+0x2d4` (`[0xb5..0xf5]`) | 65 | `virus1a` 12x12 |
| `+0xed8` (`[0x3b6]`) | 1 | `rocket1` / atomic |
| `+0x1214`,`+0x1218` | 2 | teleport reticle, 0-size until used |

The body/trail itself is the map (7.3), not a sprite.  The exact composition
of the head glow (which of the two lights / glow sprites is visible at rest)
is not recovered; see Open questions.

### 8. HUD update call sites in `FUN_008a60e0`

| state | calls | lines |
|---|---|---|
| 0 (round init) | `0x8ba7b0`, `0x8baabc`, `0x8bbc60`, `0x8bb810` once after spawn | `008a60e0:847-850` |
| 1 (playing) | `0x8bb810`, `0x8bbc60` every frame | `:853-854` |
| 2 (pre-countdown) | `0x8bbc60`, `0x8bb810` every frame | `:992-993` |
| 3 | `0x8bbc60`, `0x8bb810` | `:1030-1031` |
| 6 (round/match result) | `0x8baabc` when announcing the round winner | `:1133,1165` |
| 7 (match over) | `0x8bbc60`, `0x8baabc`, `0x8ba7b0` every frame | `:1470-1472` |
| 8 (round result) | `0x8bbc60` every frame | `:1503` |
| 200..204 (countdown) | `0x8bb810`, `0x8bbc60` every frame | `:3402-3403, 3438-3439, 3480-3481, 3522-3523, 3564-3565` |

`FUN_008bd1b8` removes all HUD sprites when returning to the main menu
(`008a60e0:1036`, state 4).

### 9. Overlay order

1. `BeforeRender` `FUN_008b240c`: grid → border → 12 mana bars → map cells,
   all as immediate-mode primitives.
2. GLScene object list, in creation order.  Created in FormCreate:
   per-worm lights/glows, logo; in the menu when starting a match:
   `FUN_008ba554` result panels/cherries then `FUN_008bbfe8` swatches/digits;
   HUD text items are added to `DAT_009054b0` and are scene objects too.
   Since HUD sprites ignore Z and are drawn in list order, later-created
   sprites (score digits, countdown numbers) cover earlier ones.
3. `PostRender` `FUN_00896d34` — loading bar only, no gameplay overlay.

The logo (`DAT_009054ac`, `wurmiemania.bmp`) is at 128x128 `(56,56)` in game
(`008bbfe8:235-239`) and is animated to 384x384 `(320,326)` on the
About/credits screen (`008a60e0:1846-1850,1702-1703`).  The welcome marquee is
`FUN_008c1628` in state 0x29 (`008a60e0:2062`); `FUN_008a295c` hides the menu
sprites when a match starts (`008a60e0:2114,2152`).

## Constants

| Address | Type | Value | Meaning |
|---|---|---|---|
| `0x8b2408` | f32 | 81.0 | mana clamp |
| `0x8b4190` | f32 | 64.0 | first vertical-bar fill top (also the base added to every vertical fill) |
| `0x8b4194` | f32 | 90.0 | row pitch added for slots 1..3 |
| `0x8b4198` | f32 | 180.0 | row pitch ×2 |
| `0x8b419c` | f32 | 270.0 | row pitch ×3 |
| `0x8b41a0` | f32 | 145.0 | first bottom-bar fill left edge |
| `0x8b41a4` | f32 | 235.0 | second bottom bar fill left |
| `0x8b41a8` | f32 | 325.0 | third bottom bar fill left |
| `0x8b41ac` | f32 | 415.0 | fourth bottom bar fill left |
| `0x8bb80c` | f32 | 8.0 | score-digit spacing |
| `0x8bbc5c` | f32 | 12.0 | game-time digit spacing |
| `0x8baab8` | f32 | 12.0 | game-number digit spacing |
| `0x41e00000` | f32 (immediate) | 28.0 | swatch centre y |
| `0x42400000` | f32 (immediate) | 48.0 | score-digit centre y |
| `0x43a00000` | f32 (immediate) | 320.0 | initial digit x |
| `0x41a00000` | f32 (immediate) | 20.0 | HUD digit centre y |
| `0x43820000` | f32 (immediate) | 260.0 | game-number digit x |
| `0x43e10000` | f32 (immediate) | 450.0 | game-time digit x |
| `0x44180000` | f32 (immediate) | 608.0 | clock hour-ones x |
| `0x44150000` | f32 (immediate) | 596.0 | clock hour-tens x |
| `0x441fc000` | f32 (immediate) | 639.0 | clock minute-ones x |
| `0x441cc000` | f32 (immediate) | 627.0 | clock minute-tens x |
| `0x4418c000` | f32 (immediate) | 611.0 | clock colon x |
| `0x41400000` | f32 (immediate) | 12.0 | clock colon y |
| `0x40544000` | high dword of double | 81.0 | initial mana (`0089d998:26`) |

## Original quirks

* The typeface textures are much larger than the glyph: a 32x32 game-number
  sprite draws its digit in the top-left ~10x11 pixels, so the visible digit is
  up and left of the sprite centre. The 24x24 score digits are the same: the
  glyph occupies the top-left ~8x8. This is why `README`-style "centre"
  coordinates look off by 10 px in captures.
* The scoreboard is sorted by score, not by player index (`FUN_008b9ca0`);
  the swatch colour moves with the player, the column position is the rank.
* `DAT_0092cf28` is labelled `score_limit` in the setup screen but is shown as
  `Game Number` and counts rounds (see doc 11).
* The "map" is drawn as one `GL_POINT` per cell, 608x408 cells, so the trail is
  exactly 1 px wide regardless of resolution.
* The background grid is not clipped to the playfield; it spans the whole
  640x480 frame and scrolls with time.
* In states 0/7/8 the map colour comes from `worm+0x50`; no writer for that
  field was found in the game code (see Open questions).
* Mana bars are gated by `+4`. A player who dies during play loses `+4` and
  their bar disappears. At round end (`008a60e0:1430-1462`, state 6) the game
  restores `+4 = 1` and mana `= 81.0` for every configured player, so the full
  twelve bars reappear on the result screen. That is how the screen shows who
  has not pressed fire yet.

## Open questions

* **`worm+0x50`**: `008b240c:1334` reads it as a TColor in states 0/7/8. It is
  not written anywhere in the decompiled game code; the class constructor
  `TCerv` (`VMT 0x8950f8`) was not recovered. A live memory dump, or finding
  the `TCerv.Create` body, would settle whether it is a per-player shadow
  colour or a leftover float.
* **Exact head glow**: the two `TGLLightSource`/glow objects per worm are
  created and coloured, but the render path is GLScene code. Which object is
  the visible white blob, and its size, is not derived from the decompilation.
* **`TGLHUDSprite` DPI factor**: the modern GLScene source scales positions by
  `renderDPI/96`; the game sets `PixelsPerInch = 96`
  (`analysis/TFORM1.dfm.txt:15`), so the factor is 1.0. Not proven from the
  binary itself but consistent with every measured sprite position.
* **Team-mode HUD colours**: the team panels use material `form+0x330`, which
  was not chased; only the geometry (25.6x51.2, 32x32 number, 4 digits) is
  documented.

## Port impact

* `game/src/app.rs::draw_mana_bars` currently draws only 8 bars and comments
  that players 8..11 have none; this is wrong (see the user-reported issue).
  It must draw 4 left, 4 right and 4 bottom bars with the table above, the
  3-px bright/2-px dark fill and the `min(mana,81)` length.
* `game/src/app.rs` HUD label/digit positions are close but the digit textures
  need the glyph-in-frame offset documented above.
* `game/src/render.rs` assumes the map is scaled to the viewport; the original
  is a 1:1 pixel grid (608x408) at `(16,56)`, so at 640x480 it is exact.
* `game/src/render.rs` draws the border at
  `PLAYFIELD_X/Y..`, which matches `(16,56)-(624,464)`.
* Background grid must be full-frame, not playfield-clipped.

## Implementation checklist

* [ ] HUD text labels: `game_number` (128,4), `game_time` (340,4),
      `real_time` (496,4), `score` (128,22), scale 0.8.
* [ ] Game-number digits: 32x32 sprite centres, y=20, first digit x=260,
      step 12; up to 4 digits; glyph top-left aligned.
* [ ] Game-time digits: y=20, first digit x=450, step 12; value =
      `floor(now - round_start)`, up to 5 digits.
* [ ] Clock: hour tens/ones at x=596/608, colon at 611, minute tens/ones at
      x=627/639, all y=20 except the 16x16 colon at y=12.
* [ ] Score swatches: 12x12 at `(190+37*p, 28)`, colour texture by player.
* [ ] Score digits: 24x24 at `(195+37*rank+8*d, 48)`, hidden unless needed;
      tens/hundreds/thousands digits are inserted to the left of the ones
      digit by shifting the ones +8 px each.
* [ ] Scoreboard rows are sorted by score descending, stable for ties.
* [ ] Grid: full 640x480, 1-px lines, random spacing 20..99 / 20..119, random
      scroll, random colour, regenerated at round start when
      `background_effect` is on.
* [ ] Border: white 1-px rectangle `(16,56)-(624,464)`.
* [ ] Map: 608x408 1-px points at `(16+x,56+y)`, colour `worm+0x4c`, 0xFF
      empty; use `worm+0x50` in result states; hidden in countdown when
      `positions` is off.
* [ ] Mana bars: 12 bars, 4 left `x=5..11` (visible 4..10), 4 right
      `x=629..635` (visible 628..634), 4 bottom `y=469..475`; anchors
      `64/154/244/334` and `144/234/324/414`; outline 1-px white; bright 3-px
      + dark 2-px; fill length `min(mana,81)`, top-down / left-right; mana
      starts at 81.
* [ ] Bars are drawn only when the player is participating in the round
      (`+4`), but remain while a player is dead but still in the round.

## User-reported issue: mana bars

**Symptom:** the original shows twelve mana bars, the port shows eight (or the
last four are cut off).

**Cause in the port:** `game/src/app.rs:627-655` hard-codes
`for i in 0..8.min(MAX_PLAYERS)` and only handles players 0..3 (left) and 4..7
(right); the comment asserts "players 8..11 have no mana bar". The original
creates **four bars on the left edge, four on the right edge and four along
the bottom edge**, all twelve in the same `FUN_008b240c` loop
(`008b240c:379-1314`; the bottom four are the last four blocks whose outline
constant is `y=469..475`). The "bottom" bars are horizontal and grow
rightwards; they are easy to miss because their fill is a thin 5-px strip just
below the playfield border.

The exact rectangles are in the table in §7.4.  Note also:
* the port's `x=4` / `x=628` already match the *visible* position (the code
  writes 5..11 / 629..635 and the 1-px vertical lines rasterise one pixel
  left); the right edge, however, is one pixel too wide (the original's
  visible slot is 4..10 / 628..634);
* the port draws a 7x83 black rectangle with a white outline and a single
  4-px fill; the original has a 3-px bright band plus a 2-px 50%-darkened band
  (visible bright `x=6..8`, dark `9..10` on the left, `630..632`/`633..634` on
  the right, `y=469..471`/`472..473` on the bottom);
* the port uses `worm.mana / 81.0` which is right, but it gates the bar on the
  *configured* player kind instead of the per-round `+4` flag.  The original
  removes a player's bar when that player is eliminated, so the port must use
  the round alive flag (and keep the bar while a branch promotion keeps the
  worm alive).
