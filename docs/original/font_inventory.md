# Pre-rendered label font — identification and glyph inventory

The original UI text is **not drawn at runtime**. The words (`Bonus:`,
`Speed:`, job names, menu entries) are pre-rendered textures in
`menu_items.dat` (GLScene `GLMLmenu`). The `*_sa` single-character images are a
**separate uppercase pixel set** used for key names and dynamic digits.

## Font identification

The title-case labels are a **Cooper** face, not Times New Roman. The earlier
Times identification was based on the full ink bounding box; when the
comparison is normalized by **capital height**, Cooper Black matches:

- reference `Bonus:` cap height ≈ 15 px;
- Cooper Black at 22 px has cap height ≈ 15 px and the same stroke weight;
- the T.26/URW **Cooper Antique** “Antique Regular” sample matches even more
  closely (same sharp serifs and weight).

The exact commercial variant the user listed is **Cooper Antique Std Standard
(D)** / **Cooper Black Std Antique (D)**. It is not available from the free
mirrors (Cloudflare/captcha), so the port currently uses **Cooper Black 22 px**
for the port-only `Volume:` label, normalized to the reference cap height.
If the exact `CooperAntD`/`CooperBlackStd-Antique` font file is provided, it
should replace Cooper Black.

The labels also have a baked dark shadow; candidates are rendered with a 1-px
shadow for comparison.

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

## Consequence for `Volume:`

All glyphs needed for `Volume:` are present (`V` from the job labels,
`o`/`l`/`u`/`m`/`e`/`:` from setup labels). The port does not need to extract a
font from the labels: the current embedded `volume_sa.png` is rendered in
Cooper Black 22 px at the reference cap height, with the same shadow. Replace
it with the exact Cooper Antique face if that file becomes available.
