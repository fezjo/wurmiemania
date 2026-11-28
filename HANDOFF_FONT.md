# Font comparison handoff — Volume label

> **RESOLVED 2026-11-28.** The font is Cooper Black 18 px, unhinted, sub-pixel
> pen, with a shadow that is not blended into antialiased edges. See
> `docs/original/font_inventory.md`, `game/src/cooper.rs` and
> `analysis/tools/font_match/`. Everything below is the historical record of the
> failed attempts; the Antique pick is obsolete.

**Date:** 2026-11-28
**Scope:** resolving the `Volume:` label font for the setup screen
**Status:** resolved and user-confirmed finished on 2026-11-28 (Cooper Black
18 px, dynamic renderer). The historical notes below are retained only as a
record of the rejected attempts.

This document records what was tried, what was measured, what the user said, and
what is currently in the tree. It deliberately contains no recommendation to
trust: the last render was rejected twice.

---

## 1. Starting point

`HANDOFF.md` said:

- the original label font is **Cooper**;
- the user had downloaded `cooper-becker-antique-cond-regular.zip`;
- the next step was to render `Bonus:` with it normalised by **cap height 15**
  and compare with `bonus_sa.png`;
- the current `volume_sa.png` was Cooper Black 22 px at cap 15.

That cap height is wrong (see §2).

---

## 2. Reference measurements

### `game/assets/items/bonus_sa.png` (white ink only)

| Property | Value |
|---|---|
| ink bbox | 62 × 13 px |
| full bbox incl. shadow | 66 × 17 px |
| cap height | **13 px** (rows 1–13) |
| shadow | separate, ~3 px down/right, Gaussian σ≈1.3, 70 % black |
| rasterisation | **native 1×**, 19 grey levels, stem interiors exactly 255 |

### `game/assets/items/background_effect_sa.png` ("Background Effect:")

| Property | Value |
|---|---|
| ink bbox | **178 × 17 px** |
| cap height | **13 px** (B rows 1–13) |
| baseline | row 13 |
| descender | 4 px (`g`) |

The label is pre-baked; the port draws it 1:1. The reference is **not**
supersampled: its vertical stems go 0 → 255 in one pixel, with grey only on
curves and diagonal edges.

### Word width at cap 13, natural spacing

| Face | width | notes |
|---|---:|---|
| Reference | **178** | |
| Antique (regular, user file) | **178** | at native size 18; cap 13 |
| Cooper\* Black | 178 | only with supersampled/fractional sizing |
| Pro Poster | 183 | |
| Poster Reg | 185 | |
| Cooper Black (COOPBL) | 188 | |
| Cooper Std Black | 188 | |
| Cooper\* XBold | 167 | |
| Antique Cond | 160 | |

---

## 3. What was tried

1. **FreeType/Pillow, supersampled 8× then downscaled.** Many sheets:
   stacked, single row, pairs, diff. Produces a grey spine (interior pixels
   248–251 instead of 255) and inflates the word to 188 px.
2. **Metrics:** XOR at alpha>128, IoU, alpha L1, best integer shift, em-size
   sweep 10–30, per-size tracking sweep.
3. **Windows GDI through Wine.** Built `gdirender.c` / `gdirender2.c` with
   `zig cc -target x86_64-windows-gnu`, ran under a private
   `WINEPREFIX=/tmp/wmfont/wp` on `:97`. Tested `ANTIALIASED_QUALITY` and
   `NONANTIALIASED_QUALITY`, batch heights, per-glyph `ExtTextOut` with a
   tracking parameter.
4. **Native 1× FreeType**, PIL monochrome (`mode="1"`), and **2× BOX downscale**
   with the four sub-pixel phases.

### Numeric highlights (do not treat as ground truth)

| Render | width | pixels off |
|---|---:|---:|
| Antique native size 18 | 178 | 285 |
| Antique 2× BOX phase (0,0) | 178 | 237 |
| Cooper Black native 18 | 177 | 205 (cap 12) |
| Cooper Black GDI 1-bit, −0.5 tracking | 178 | 341 (**invalid: letters merge**) |
| Cooper\* Black supersampled cap 13 | 178 | 399 |
| Cooper Black supersampled cap 13 | 188 | 839 |

The 341 result was obtained by squeezing with negative tracking; that is what
merged the letters. It must not be quoted as a match.

---

## 4. User feedback, in order

- Wants **side by side**, low resolution, **not stacked far apart**.
- Wanted the comparison webpage; asked which of these we have: Cooper,
  Antique Standard (D), Black Pro Poster, Black Standard (D), Black Regular.
- "The reference has a shadow and you calculated its height incorrectly. It's
  not centered. `Bonus` is not a good word. Show words that have capital E and
  F. Subtract the fonts and count how many pixels are off."
- "I think the issue might be that you are using different rendering/scaling."
- On the GDI sheets: "fonts look terrible, worse than before. StarBlack and
  StarXBold are not even rendering as the font. All the other ones are
  extremely thick, there is almost no gap in the B or o."
- "Do you have to make it 1bit?"
- "Cooper Black has the lowest pixels off, but it is clearly not rendered
  correctly, the letters are merged together. You are doing something wrong. It
  might be the right font, but you are messing it up."
- "It is again obviously broken, your way of making it 1bit is terrible."
- "Just fucking show me the antialiased version instead of fucking things up."
- "Show it to me with the diff."
- "Everyone except StarBlack does not match up in width."
- "I need to see the comparison with the diff, I don't understand what's your
  problem."
- "The spine of B has antialiasing while the reference has crisp black next to
  white boundary."
- "It still has antialiased spine."
- "And it looks worse, there are some visual artifacts and it looks broken."

---

## 5. Mistakes made (read before repeating them)

- **Displayed thresholded masks as "the font".** Thresholding at alpha>128
  turns GDI's edge coverage into solid, fat strokes and closes the counters.
  Only show grayscale renders; use thresholds for counting only, and say so.
- **Forced the width with negative tracking.** −0.5 px/char made glyphs collide;
  the resulting low pixel count was meaningless.
- **Supersampled 8× then downscaled.** This blurs edges (grey spine) and adds
  ~10 px of width.
- **Used each font's XOR-best height** rather than one common cap height, so
  faces appeared at different sizes and inconsistent weights.
- **Mixed renderers and sizes between replies**, so the reported numbers moved
  (295 / 341 / 399 / 839) and looked arbitrary.
- **Caught by the user, not by me:** Star fonts' GDI family is literally
  `Cooper*`, and GDI treats `*` as a wildcard, so both Star files resolved to
  one face.

---

## 6. Where the result lives

- `game/src/cooper.rs` (renderer), `game/src/label_text.rs` (label strings),
  `game/src/font.rs` (routing, `DYNAMIC_FONT_DEFAULT`),
  `game/assets/custom/volume_sa.png` (regenerated with the same pipeline),
  `game/assets/fonts/COOPBL.ttf`.
- Rules and measurements: `docs/original/font_inventory.md`; comparison
  scripts: `analysis/tools/font_match/`.
- Sections 1-5 above are kept only as the list of mistakes to avoid: compare
  at one common cap height, show grayscale at native size, never supersample,
  and do not trust GDI family names containing `*`.
