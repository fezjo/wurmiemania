# Function map

Ghidra export: `analysis/decomp/decomp2/`. Image base used by Ghidra:
`0x800000`. `index.tsv` lists address, name, size, file.

Status legend: `DONE` documented, `WIP`, `TODO`, `VENDOR` (Delphi/GLScene/
library code, not game logic).

| Address | Function | Size | Document | Status |
|---|---|---:|---|---|
| 0x895d90 | FormCreate / worm allocation / welcome text | 10628 | 01, 03 | DONE |
| 0x896c10 | GLScene frame hook / dt | 284 | 01 | DONE |
| 0x896d34 | PostRender loading bar | 300 | 01 | DONE |
| 0x897ea8 | per-worm movement / jobs | 11431 | 05, 06 | DONE |
| 0x89d998 | worm spawn positions | 1768 | 11 | DONE |
| 0x89e114 | worm death / branch promotion | 468 | 05 | DONE |
| 0x89e340 | deactivate branch | 40 | 05 | DONE |
| 0x89e368 | round reset | 3193 | 11 | DONE |
| 0x89f130 | menu hover | 668 | 03 | DONE |
| 0x89f610 | apply bonus effect | 5738 | 08 | DONE |
| 0x8a0df4 | bonus icon material by type | ? | 08 | DONE |
| 0x8a1028 | bonus icon frame animation | 1560 | 08 | DONE |
| 0x8a1894 | bonus spawn/idle/pickup state machine | 2618 | 08 | DONE |
| 0x8a2354 | per-round worm init | 980 | 11 | DONE |
| 0x8a2734 | teleporter reticle animation | ? | 09 | DONE |
| 0x8a295c | hide menu sprites | ? | 03 | DONE |
| 0x8a2b20 | setup screen renderer | 5361 | 04 | DONE |
| 0x8a60e0 | main state machine | 17840 | 01, 03, 11 | DONE |
| 0x8acf24 | AI job overlay | 8890 | 12 | DONE |
| 0x8af568 | input → worm control flags | 2588 | 12 | DONE |
| 0x8b0164 | menu_items.dat / preload | 6261 | 02 | DONE |
| 0x8b42cc | global effects / projectiles | 21610 | 07 | DONE |
| 0x8b9ae4 | config load | 763 | 02 | DONE |
| 0x8b9b5c | config save | ? | 02 | DONE |
| 0x8b996c | keys.dat loader | ? | 02 | DONE |
| 0x8baabc | HUD score update | 3397 | 10 | DONE |
| 0x8ba298 | count alive worms | ? | 11 | DONE |
| 0x8ba1d0 | count alive teams | ? | 11 | DONE |
| 0x8ba7b0 | HUD game number | ? | 10 | DONE |
| 0x8bb810 | HUD game time (rounded `now - round start`) | ? | 10 | DONE |
| 0x8b9ca0 | player at score rank | ? | 10 | DONE |
| 0x8b9fd8 | team at score rank | 503 | 10 | DONE |
| 0x8bd684 | last alive worm (round winner) | ? | 11 | DONE |
| 0x8bd6c4 | team of last alive worm | ? | 11 | DONE |
| 0x8bf610 | random background grid | ? | 10 | DONE |
| 0x8bbfe8 | HUD sprite creation | 4397 | 10 | DONE |
| 0x8bbc60 | real-time clock digits | ? | 10 | DONE |
| 0x8bd87c | fireballs | 1201 | 07 | DONE |
| 0x8bdd54 | diggers | 1186 | 09 | DONE |
| 0x8be250 | xonix | 274 | 09 | DONE |
| 0x8be488 | bombs | 4289 | 09 | DONE |
| 0x8c0718 | play music | ? | 13 | DONE |
| 0x8c0828 | random music track | ? | 13 | DONE |
| 0x8c1628 | welcome marquee | 1135 | 03 | DONE |
