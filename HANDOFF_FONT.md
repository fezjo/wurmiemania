# Font comparison handoff — Volume label

> **RESOLVED 2026-11-28.** The font is Cooper Black 18 px, unhinted, sub-pixel
> pen, with a shadow that is not blended into antialiased edges. See
> `docs/original/font_inventory.md`, `game/src/cooper.rs` and
> `analysis/tools/font_match/`. Everything below is the historical record of the
> failed attempts; its "§7 What to try next" and the Antique pick are obsolete.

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

## 6. Current tree state

- `game/assets/custom/volume_sa.png` — rebuilt from **Antique, native size 18,
  cap 13**, natural spacing, soft shadow; white ink 77×13 at (1,1) on a 128×32
  canvas.
- `game/src/ui.rs`:
  - `VOLUME_LABEL_X = 295`
  - `VOLUME_VALUE_X = 390` (was 400)
  - `VOLUME_ROW_W = 125` (was 140)
  - `VOLUME_Y = 430`
- Build clean; `cargo test --lib` → **126 passed**.
- The last in-game screenshot (`/tmp/wmfont/setup_small.png`) predates the
  current asset: it was taken with the Star Black version.

---

## 7. What to try next

1. **Do not supersample.** The reference is a native 1-px-grid rasterisation.
2. Control the **horizontal phase** instead: rasterise at 2× or 4× and
   downsample with a chosen sample offset (BOX, phase (1,0) gives a stem edge of
   ~252 next to 255 instead of ~120), or use a library with real sub-pixel
   positioning (FreeType `FT_Set_Transform`, cairo/pango). Upstream, Pillow
   cannot sub-pixel-position glyphs.
3. Compare **all faces at exactly cap 13**, natural advances, no tracking.
4. Show **grayscale** images at native size (1× or small integer zoom), one row,
   reference first. Keep diff overlays soft (R = reference alpha, G = font
   alpha); no binary masks in the displayed image.
5. Decide on the face by **dimensions first**: only the Antique at native 18
   gives 178 px at cap 13 among native integer sizes. Verify the stem phase
   before any further scoring.

---

## 8. Files

### Repo
- `game/assets/custom/volume_sa.png`
- `game/src/ui.rs` (volume constants)
- `game/assets/items/bonus_sa.png`, `background_effect_sa.png`

### Fonts
- `/tmp/fonts/COOPBL.ttf` — Cooper Black
- `/tmp/fonts/cooper_std/CooperBlackStd.otf` — Cooper Std Black
- `/tmp/fonts/CooperStar-Black.ttf`, `CooperStar-ExtraBold.ttf`
- `/tmp/fonts/user_antique/Cooper Becker Antique Cond Regular/…ttf`
- `/home/fezjo/Downloads/cooper-becker-antique.ttf` — regular Antique
- `/tmp/fonts/user_new/owf/Cooper Black Pro Poster/…ttf`
- `/tmp/fonts/user_new/poster/Cooper-Black-Poster Regular/…ttf`

### Scripts and images (`/tmp/wmfont`)
- `ef_test.py` — reference mask, word render, XOR/IoU
- `size_sweep.py`, `gdi_sweep.py` — sweeps and charts
- `gdirender2.c` — GDI renderer (build:
  `mise x zig@0.17.1 -- zig cc -target x86_64-windows-gnu -O2 gdirender2.c -o gdirender2.exe -lgdi32 -luser32`)
- `make_volume.py` — builds `volume_sa.png`
- `diff_antique18.png`, `starblack_pair.png`, `antialiased_row_1x.png`,
  `ef_diff_sheet.png`, `antialiased_with_diff.png`

### GDI harness usage
```bash
DISPLAY=:97 WINEPREFIX=/tmp/wmfont/wp WINEDEBUG=-all \
  wine /tmp/wmfont/gdirender2.exe <fontfile> <family> <weight> <text> \
       <outprefix> <h0> <h1> [aa:0|1] [tracking]
```
Wine's GDI is a FreeType-based reimplementation, not Windows GDI. It is useful
for a single-rasterizer comparison, not for reproducing Windows pixel output.
