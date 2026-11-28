# Pre-rendered label font — identification and glyph inventory

The original UI text is **not drawn at runtime**. The words (`Bonus:`,
`Speed:`, job names, menu entries) are pre-rendered textures in
`menu_items.dat` (GLScene `GLMLmenu`). The `*_sa` single-character images are a
**separate uppercase pixel set** used for key names and dynamic digits.

## Font identification (resolved 2026-11-28)

The labels are **Cooper Black (`COOPBL.ttf`) rasterised at 18 px**, unhinted,
with fractional glyph advances and sub-pixel pen positions, no kerning, and a
baked drop shadow. Earlier notes (Times New Roman Bold; Cooper Black 22 px by
"cap height"; Cooper Antique) were wrong.

How it was established (`analysis/tools/font_match/`): the ink coverage of
184 shipped text labels was recovered as `max(R,G,B) * alpha` and compared,
in grayscale and without thresholds, with candidate renders after a best
integer shift. Mean error `|ref - cand| / ref ink`, each label at its best
integer size 13-26:

| Font | mean | labels won | width off by > 2 px |
|---|---|---|---|
| **Cooper Black (COOPBL)** | **0.110** | 88 | 1 |
| Cooper Std Black | 0.130 | 43 | 1 |
| Antique (Becker) | 0.131 | 25 | 3 |
| Pro Poster / Poster | 0.168 | 8 / 9 | 11 |
| Cooper Star Black / XBold | 0.224 / 0.277 | 11 / 0 | 26 / 26 |

Findings that matter when reproducing it:

- **No hinting and no supersampling.** FreeType hinting modes were worse
  (0.22 vs 0.09); 8x supersampling blurs stems and widens words by ~10 px.
- **Sub-pixel pen** (exact outline at the fractional pen position) is worth
  0.126 -> 0.093 over whole-pixel pen placement. Pen starts at x = 1.
- **Size:** 162 of 184 labels fit 18 px best, 18 fit 17 px (mostly the
  multi-word messages such as `Get ready`, `PLEASE WAIT`), 4 fit 19 px.
- **Baseline:** row 14 of the 32-px canvas fits 142 of 184 labels; short
  capitalised words often sit one row higher (+-1 px drift is normal). The
  white `1`..`12` and `Nb` number labels sit 3 rows higher than letters; the
  cyan `Nc` team digits use the normal baseline.
- **Shadow:** ink copy shifted 3 px right/down, Gaussian sigma 1.8, kernel
  radius 3 (finite: shadows end abruptly), strength 1.0.
- **Compositing:** a pixel with any ink (coverage > 0.02) is the plain ink
  colour at the ink's own alpha; the shadow is **not** mixed into
  antialiased ink edges. Only ink-free pixels carry the black shadow. Mixing
  them (the physically "correct" way) makes labels look crisper than the
  originals.
- Ink colours: white 59 labels, cyan 142, red 4 (`PLEASE WAIT`, `Select more
  ...`, `Waiting`), green 3 (`LOADING`, `Ready`, `Random`).

The port reproduces this in `game/src/cooper.rs` (see
`docs/original/15_deviations.md`, "Dynamic text").

## Glyphs present in the pre-baked title-case labels

- Lowercase: `a b c d e f g h i k l m n o p q r s t u v w x y`
- Uppercase: `A B C D E F G H I J K L M N O P Q R S T U V W`
- Digits in the serif style: `0`, `1` (`CPU iq 0/10`), `2`, `5`
  (`Copyright © 2005 …`)
- Punctuation: `:`, space, `©`
- The job labels add `V` (`Virus Infester`, `Virus Controller`) in the same
  face but coloured cyan; recolour the cyan core white to use it.

## Glyphs missing from the pre-baked title-case labels

- Lowercase: `j`, `z`
- Uppercase: `X`, `Y`, `Z`
- Serif digits: `3`, `4`, `6`, `7`, `8`, `9` (those exist only in the separate
  pixel digit set)

## The separate uppercase pixel set

`a_sa` … `z_sa` contain uppercase `A` … `Z`; `0_sa` … `9_sa` contain digits.
This set has **no lowercase**. It is used for dynamic key names and numeric
values, not for the serif title-case labels.

## Consequence for `Volume:` and dynamic text

`Volume:` has no original texture. It is `game/assets/custom/volume_sa.png`,
generated with the same pipeline as above. With the dynamic font enabled the
whole UI (pre-rendered labels, key names, numbers, messages) is re-rendered
from text with `cooper.rs`; the glyph coverage tables above then no longer
limit what can be drawn. Known non-matches: the `Copyright (c) 2005 ...` line
(different, smaller text) is left as its sprite.
