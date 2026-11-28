> **SUPERSEDED — DO NOT USE AS EVIDENCE (2026-11-27).**
>
> This document was written before the documentation-first rewrite. It contains
> unverified claims and at least one accepted-as-wrong section (menu hover).
> The authoritative, citation-backed reference is now `docs/original/`.
> Keep this file only as a pointer; verify every claim against the decompiled
> code before using it.

# Sprite sizes and anchors — extracted from the decompiled original

Source of truth: `analysis/decomp/decomp2/`. Width calls are `FUN_00888cbc`
(`SetWidth`, sprite `+0x98`); height calls are `FUN_00888ce4` (`SetHeight`,
sprite `+0x9c`). All sizes are GLScene world/screen pixels at the original
640×480 camera scale (the game uses 1:1 for these sprites).

The port must not use the native PNG/BMP size when the original explicitly
sets a size. Several assets are larger than the size the game draws them at
(for example `tripple.bmp` is 16×16 but reset to 10×10, and `digger1.bmp` is
40×40 but spawned as 30×30).

## Per-round reset sizes (`FUN_0089e368`)

| Sprite / entity | Width | Height | Material | Source |
|---|---:|---:|---|---|
| Killer fireball | 16 | 16 | `shot` | lines 255–274 |
| Death “rip” | 16 | 16 | `rip` | lines 308–327 |
| Rocket flight | 24 | 24 | `rocket1` | lines 366–385 |
| Atomic bomber (idle/reset) | 96 | 64 | `target` | lines 419–438 |
| Laser beam (all four) | 12 | 12 | `laserh` / `laserv` | lines 480–605 |
| Virus | 12 | 12 | `virus1a` … | lines 674–702 |
| Shooter bullet | 10 | 10 | `tripple` | lines 771–799 |

## Spawn / animation sizes

| Effect | Width | Height | Notes | Source |
|---|---:|---:|---|---|
| Killer fireball animation | `16 + 2·frame` | same | frame 0..2 → 16/18/20, updated every `5/speed` s | `008b42cc` 2657/2681 |
| Atomic target phase | 48 | 48 | set on launch; texture `target` | `00897ea8` 1260–1261 |
| Atomic cloud | 128 | 192 | set on detonation; texture `atomicNNN` | `008b42cc` 1252–1271 |
| Rocket explosion on impact | 32 | 32 | head, body segment or aim-point hit | `008b42cc` 2226–2245, 2337–2356, 2426–2445 |
| Rocket explosion on timeout | 24 | 24 | reaches its aim point without a hit | `008b42cc` 1517–1536 |
| Bonus fireball | 16 | 16 | `fire_ball` | `008bd87c` / reset |
| Digger | 30 | 30 | despite 40×40 source BMP | `0089f610` case 7 |
| Xonix | 16 | 16 | material `b_xonix_1` | `0089f610` case 8, `008a0df4` |
| Bomb fuse / blast | 48 | 48 | native `s_bomb_*` / `x_bomb_*` (48×48 BMPs) | `008be488` |
| Bonus beam | 96 | 192 | `myst00..47` | `008ba554`, `008a1894` |
| Bonus icon | 16 | 16 | bonus frame cycle | `008ba554`, `008a1028` |
| Laser thickness | 12/14/16 | varies | frame 0..2; horizontal beams grow height, vertical beams grow width | `008b42cc` 4838–4883 |
| Death rip shrink | `16 − 8·t` | same | over `t = 0..1` s, then hidden | `008b42cc` 5570–5596 |

## Anchor / offset rules

* The entity-to-sprite offset is `sprite = entity + (16, 56)` for most
  projectiles and effects.
* Xonix is the exception: its `y` is the raw scanline (no `+56`).
* The atomic cloud is drawn 32 px higher than its damage centre:
  `sprite.y -= 32.0` (`_DAT_008b9794`). The carve radius remains 50 px around
  the entity position.
* Bonus beam: sprite position `(x + 15, y + 57)` and icon position
  `(x + 16, y + 56)`. In entity coordinates both are centred on roughly
  `(x − 1, y + 1)`, so the 96×192 beam and the 16×16 icon share a centre.
* Laser beams start at `head ± 9 px` on the axis:
  * `sprite[0]` (right/east): `(prev.x + 16 + 9, prev.y + 56)`
  * `sprite[1]` (left/west): `(prev.x + 16 − 9, prev.y + 56)`
  * `sprite[2]` (down/south): `(prev.x + 16, prev.y + 56 + 9)`
  * `sprite[3]` (up/north): `(prev.x + 16, prev.y + 56 − 9)`
* Laser orientation: `laserh` is already a horizontal beam, `laserv` is
  already vertical. **Do not rotate either texture.** The old port rotated
  beams 2/3 by 90°, which turned the vertical asset horizontal.
* Rockets rotate using the original `gl_rotation(dx, dy)` formula
  (`008b42cc` 2080–2144). The port's `atan2` approximation is visually
  equivalent for the 24×24 flight sprite.

## HUD sprites (`FUN_008bbfe8`)

| Sprite | Width | Height | Source |
|---|---:|---:|---|
| HUD logo | 128 | 128 | lines 236–237 |
| Score/game digits | 32 | 32 | lines 245–358 |
| Rank square | 12 | 12 | lines 401–402 |
| Score digits | 24 | 24 | lines 459–460 |
| Team panel | 51.2 | 25.6 | lines 525–526 |
| Team number | 32 | 32 | lines 564–565 |

HUD labels use scale 0.8; see `ui_state_machine.md` §7.

## Setup-screen previews

* Starting-position preview: 64×64 picture at `(464, 298)` in the 640×480
  frame, drawn from `{into_the_middle,away_from_the_middle,circle,
  proportional_random,random,race}_pic`.
* Job/ability preview: not present in the original UI. The mirrored Web site
  supplies screenshots in `site/www.michalfarkas.net/wurmiemania/pics/`; see
  the open item in `TRACKING.md`.
