# WurmieMania asset findings

This document records what the Rust port's preparation tool and font loader
actually found in `assets/original/`. Counts and byte-level observations come
from the extracted 2005 distribution, not from guesses.

## Inventory

| Directory | Files | Notes |
|---|---:|---|
| `gfx/` | 307 BMP | all 24-bpp, all BI_RGB |
| `items/` | 234 BMP | 210 × 32-bpp, 24 × 24-bpp |
| `dat/` | 5 text | CRLF, one value per line |
| `snd/` | 42 MP3 | sound effects |
| `music/` | 20 | 16 × `.xm`, 4 × `.mod` tracker modules |

All 541 BMPs use a 40-byte `BITMAPINFOHEADER`, `biCompression = 0` (BI_RGB),
positive height (bottom-up rows), and a 54-byte pixel offset.

## BMP quirk: stale file-size fields

All 210 32-bpp item BMPs have a **stale `bfSize` header field**. For example,
`items/0_sa.bmp` claims `bfSize = 39990`, while the file is 4150 bytes. The
dimensions and pixel offset are correct; only the file-size field is wrong.
ImageMagick refuses these files ("improper image header"), and PIL decodes them
as opaque RGB. The port therefore uses `src/bmp.rs`, a small tolerant reader
that validates the pixel offset and dimensions and ignores `bfSize`.

## Transparency convention

### 24-bit `gfx/` sprites

There is no alpha channel. The original uses a **colour key equal to the
top-left pixel** of each image. It is *not* always black:

| Top-left key | Sprite count |
|---|---:|
| `#000000` | 276 |
| `#FF0000` | 6 |
| nine other keys | 2 each |
| seven other keys | 1 each |

Red and cyan keys are deliberate: for example `cherry1.bmp` and
`b_digger_1.bmp` use `#FF0000`, and `bomb1.bmp` uses `#00B0F0`, so the black
outlines inside those sprites are not erased. `wurmiemania.bmp`, `virus*.bmp`,
and most effects use black.

The 19 atomic frames with non-uniform corners still have a black top-left
pixel; their other corners contain near-black fire-glow artefacts. One
exception is `fire_ball.bmp`, whose top-left pixel is `#020202` while the
sprite has almost no flat background. The preparer still records the top-left
colour, which is the convention; `fire_ball` is the known edge case.

The converted `assets/gfx/*.png` files are kept as **24-bit RGB** with the exact
original RGB bytes. `manifest.ron` stores the key; the runtime applies it only
when it builds the GPU RGBA texture.

### 32-bit `items/` images

All 210 32-bpp item BMPs carry a real alpha channel in the fourth byte, even
though BI_RGB does not define one. Every one of them contains non-opaque
pixels. The channel has three kinds of values:

* `0` for fully transparent pixels,
* `255` for opaque pixels,
* intermediate values for antialiasing.

For example `0_sa.bmp` (32×32) has 839 fully transparent pixels, 136 partially
transparent pixels, and 49 opaque pixels. RGB under fully transparent pixels is
zero, so the data is non-premultiplied and straightforward to decode as BGRA.
These files are converted to RGBA PNGs and drawn with normal alpha blending.

The 24 remaining item images are opaque 24-bpp pictures, colour swatches, or
blank frames. Pictures and arrow overlays use the same top-left colour-key rule
as `gfx` (usually black). The solid `cRRGGBB_sa` player-colour swatches and the
solid `empty_sa` frame are stored **opaque**: applying their top-left key would
make the entire image transparent.

## Font / glyph convention

**There is no packed font atlas in the distribution.** Each `items/*_sa.bmp`
file is one pre-rendered text image (the `_sa` suffix appears to mean "string
with alpha", but that expansion is inferred). The manifest treats them as
individual textures.

Evidence:

* `a_sa.bmp` is 32×32 and contains a cyan uppercase **A**.
* `press_a_key_sa.bmp` is 112×32 and contains the whole phrase "Press a key".
* `main_menu_sa.bmp` is 112×32 and contains "Main menu".
* `about_pic_sa.bmp` is a 512×336 opaque picture.
* `cFF0000_sa.bmp` is a 16×16 solid red colour swatch.

### Single-character glyphs

The 46 single-character files are the usable glyph set:

* 26 letters: `a_sa` … `z_sa`, rendered as **uppercase** `A` … `Z`
  (the file name is lowercase; the pixels are uppercase),
* 10 digits: `0_sa` … `9_sa`,
* 10 punctuation glyphs named in Slovak, matching names in `keys.dat`:
  `bodka` (`.`), `ciarka` (`,`), `bodkociarka` (`;`), `dvojbodka` (`:`),
  `apostrof` (`'`), `rovnasa` (`=`), `zatvorkaleft` (`[`),
  `zatvorkaright` (`]`), `lomnitko` (`/`), `lomnitkoopacne` (`\`).

The glyph canvases are padded: width is rounded up to a multiple of 16, height
is usually 32 (some punctuation is 16), and the visible ink is top-aligned
around y = 1–2. There is no per-glyph advance or kerning data in the
distribution. `manifest.ron` stores the tight alpha bounding box and uses
`advance = bbox_width + 1` as an approximation. The loader uppercases composed
text and falls back to macroquad's built-in font for characters that have no
original glyph (lowercase, accented letters, most punctuation).

When `assets/fonts/COOPBL.ttf` exists, the loader instead renders all text
(including the pre-rendered label words) at runtime with `src/cooper.rs`;
`WURMIEMANIA_DYNAMIC_FONT=0` restores the sprite path. The label stem -> text
table is `src/label_text.rs`.

### Multi-character labels

The other 164 alpha item images are complete labels, not glyphs. Examples:
`back_sa` ("Back"), `score_limit_sa` ("Score limit"), `press_a_key_sa`
("Press a key"), `num0_sa` ("Num 0"). The loader indexes them by file stem without the `_sa` suffix and
draws them verbatim, which is how the original UI avoids needing an atlas.

Numeric naming variants exist:

* `0c_sa`, `1c_sa`, … `9c_sa` are 16×32 key-cap labels (the `c` suffix is not
  part of the visible text; the file contains a single small digit).
* `10b_sa`, `21b_sa`, `100b_sa`, `120b_sa`, `1000b_sa`, `150b_sa` and similar
  are alternate numeric labels, most of them 16 or 32 pixels high. The exact
  meaning of the `b` suffix is **not confirmed**.

Unresolved details: the original font face and point size, the true advance
table, the purpose of the `b` variants, and whether the 16-high punctuation
glyphs were intended for a separate small-text style.

## DAT file layouts

| File | Records | Fields per record | Meaning |
|---|---:|---:|---|
| `keys.dat` | 93 | 2 | Windows virtual-key code, internal name |
| `menu_items.dat` | 234 | 3 | label texture stem, x, y |
| `sounds.dat` | 42 | 2 | sound id, MP3 file |
| `preload.dat` | 176 | 2 | GLScene object name, texture package |
| `music.dat` | 20 | 6 | id, tracker file, param1, param2, seconds, blank |

`music.dat` records end with a blank line; the final record in the shipped file
has no trailing newline, so the parser pads it. The meanings of the two small
numeric music parameters (observed values 1–3) are not confirmed. `preload.dat`
names are GLScene object names (for example `01`, `virus1`, `mania`) rather
than direct BMP stems, so exact filename matching is not expected.

## Generated output

`cargo run --bin prepare_assets` writes:

* `game/assets/gfx/<name>.png` — 307 exact 24-bit RGB PNGs,
* `game/assets/items/<name>.png` — 210 RGBA PNGs + 24 RGB PNGs,
* `game/assets/manifest.ron` — dimensions, source bit depth, alpha flag,
  colour key, glyph metadata, statistics, and notes.

A full pixel comparison against the originals confirmed 541/541 files match
exactly (RGB for opaque sources, RGBA for alpha sources).
