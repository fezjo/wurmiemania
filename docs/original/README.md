# Original WurmieMania — behaviour reference

This directory is the **source of truth** for what the original game actually
does. It is derived only from:

1. the decompiled executable in `analysis/decomp/decomp2/`,
2. constants read directly from `../wurmiemania/WurmieMania.exe` with
   `analysis/tools/pe.py`,
3. the shipped data files (`assets/original/`, `analysis/strings.txt`),
4. direct observation of the original running under Wine when a question cannot
   be settled from code.

It supersedes `analysis/specs/` wherever the two disagree. Prose in those older
specs is not evidence; a claim is only trusted here when it cites a decompiled
function (and ideally a quoted snippet).

## Rules

- **No guessing.** If the decompiler does not show it, write it under
  *Open questions* instead of filling the gap with a plausible design.
- **Every behaviour gets a citation**: function address, Ghidra file, and a
  short code snippet. Line numbers are from the current Ghidra export.
- **List exact constants** (`0x...` address, value, type). x87 80-bit constants
  must be decoded with `pe.py ext80`; they are *not* `f64`.
- **Record original quirks and bugs**, do not silently fix them. A port
  deviation is a separate, explicit decision in `15_deviations.md`.
- **The port must be a nearly perfect rewrite first.** Improvements/refactors
  come after parity and must be documented in `15_deviations.md`.

## Documents

| File | Scope |
|---|---|
| `01_boot_and_frame.md` | process start, FormCreate, GLScene setup, frame hook, dt, state machine |
| `02_config_data_assets.md` | cfg, `menu_items.dat`, `keys.dat`, sounds/music tables, asset loading |
| `03_ui_shell_and_menu.md` | menu item model, hover, hit testing, main menu, about, marquee, result screens |
| `04_setup_screen.md` | setup layout, modal pickers, key rebinding, previews, save/load |
| `05_playfield_and_worms.md` | map, coordinates, worm struct, movement, trail, collision, death, branches |
| `06_jobs.md` | all 20 jobs, mana costs, per-frame behaviour |
| `07_weapons_and_effects.md` | rockets, atomic, lasers, fireballs, shots, viruses, explosions, teleports |
| `08_bonuses.md` | bonus spawn/idle/pickup state machine, icon animation, every bonus effect |
| `09_entities.md` | diggers, xonix, bombs, death sprites, repeller, teleporter reticle |
| `10_hud_and_rendering.md` | HUD, scoreboard, mana bars, background, worm head/body rendering |
| `11_round_and_match_flow.md` | player spawn, countdown, round end, match end, scores |
| `12_ai.md` | IQ0/IQ10, plan search, job overlay, input generation |
| `13_audio_and_speech.md` | sounds, music, speech, positioning |
| `14_known_original_bugs.md` | quirks that are part of observed behaviour |
| `15_deviations.md` | deliberate port differences, each with reason and owner |
| `16_legacy_complexity.md` | index of port code that is complex only because it replicates original behaviour |
| `font_inventory.md` | pre-rendered label font identification (Cooper Black 18 px, unhinted sub-pixel; shadow/compositing rules) and available/missing glyphs |
| `PARITY_LOG.md` | every port change made from the decompilation, with evidence |
| `function_map.md` | address → function → document, growing as we read |

## Reading helper

```bash
# decode a constant at a Ghidra VA
python3 analysis/tools/pe.py ext80 0x89f3cc 1
python3 analysis/tools/pe.py f32   0x89f3d8 1
python3 analysis/tools/pe.py f64   0x89c1a0 1

# dump the bytes of a table
python3 analysis/tools/pe.py dump 0x92cf64 64

# find a function/address in the Ghidra export
grep -rn "FUN_0089f130" analysis/decomp/decomp2/*.c
```

## Status

Documentation is being rebuilt from scratch in this order:

1. boot/frame/state machine, config and data files,
2. menu/hover/setup/HUD,
3. worm physics/jobs/branches,
4. weapons/effects/bonuses/entities,
5. AI/audio/round flow.

The port is changed only after the corresponding document section has been
written and checked against the decompiled code.
