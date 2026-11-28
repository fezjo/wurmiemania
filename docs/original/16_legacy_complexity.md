# Legacy-matching complexity

Places where the port is noticeably more complicated than a fresh design would
be, because the original (Delphi, x87, GLScene) behaves that way and the
observable play, look or sound depends on it. Each area's doc has the full
table with addresses; this is the index. "Simplifiable" means a simpler form
exists that changes nothing observable.

| Area | Where | Why it is complicated | Simplifiable |
|---|---|---|---|
| Boot / frame (01) | `Phase::GetReady` + `Countdown`, `worm::physics_dt`, welcome/crowd one-shot deadlines | Folds original states 2 and 0xc8..0xcc with their own timers; long-frame dt replacement; flag+deadline pairs cancelled on state exit | No (`physics_dt` only if the frame clamp is guaranteed) |
| Data / assets (02) | `assets::texture_from_entry`, `dat::records(pad_last)`, `bmp.rs` | GLScene material flags; last record of `music.dat` lacks its blank line; stale `bfSize`, alpha in 32-bit BI_RGB | Alpha could be baked into the PNGs, at the cost of exact-RGB exports |
| UI (03, 04) | `marquee.rs`, `HoverState`, `ui::Modal` geometry, `bottom_values`/`item_rect`, `settings.rs` cfg record, `keymap.rs` | 81-slot proportional-glyph scroller; dt-dependent multiplicative hover; popups placed relative to the mouse; hit boxes follow the shown material; byte-compatible cfg; VK vs ASCII codes in `keys.dat` | Marquee pool could be a `Vec` |
| Worm / playfield (05) | probe loop + `death_events`, `turned`/`mul_add`, `sweep`/`stamp`, parallel `branch_*` arrays | Death routine runs once per lethal probe with no exit; x87 extended temporaries; half-pixel stepped 4-cell stamp; fixed five `TCerv` slots | Branch arrays → struct array (cross-module churn) |
| Jobs (06) | `SoundGate`, input latches on pre-cost mana, `Worm::drain`, `draw_wall`, `apply_thicker`, `auto_press`, repeller | Two-state press-sound machine; fused-multiply cost; linear-index erector stamps; asymmetric thicker bounds; CPU press interleaved with collision | `drain` could be a plain subtraction (1 ulp) |
| Weapons / entities (07, 09) | `update_virus` order, `pull`, `Rocket::{frame,shown}` + slot-1 reset, `carve_rect`, `strike` | Per-slot tests override earlier ones; unclamped aim steps; the original's slot-1 explosion bug; separately rounded bounds; head then every branch | No |
| Bonuses (08) | `fistp()`, anti-flag counters, pickup without break, `fireball_sound`, `icon_reveal_time` | Ties-to-even rounding (visible at speed 40); counter leaks; every overlapping part collects; two-variable sound re-arm | No |
| Round flow / HUD (10, 11) | job-then-move per worm, `place_worms` mode 3, `Countdown` dwells, `start_round` RNG draw order, HUD `round_ties_even` | One call per worm in the original; transposed slot grid; draws for all 12 slots | RNG-order parity only |
| AI (12) | `replan` plan buffers, `active_step`, random-draw plumbing, latch/pulse shapes, per-job LOS ranges, `simulate` overrun/grace | Best/current buffers copy only the steps; rescans from step 0; draw count and order are shared LCG state | No |
| Audio (13) | `MusicSequencer`, `update_music` + `SetupHit::Back`, `flag_sound`, `pan_from_x`, crowd/welcome deadlines | Four-state fade machine with synthesised ramps; silent states; flag-before-clip with inverted file names; `FISTP` rounding | No |
