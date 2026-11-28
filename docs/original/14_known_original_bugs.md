# Known original quirks and bugs

These are real behaviours of WurmieMania v1.6. A parity build keeps them unless
`15_deviations.md` explicitly says otherwise. Each item cites the subsystem doc
with the decompiled evidence.

## Simulation

1. `dt > 0.1` is replaced with `0.01` inside the worm update; effects use the
   raw frame delta. (`05`, `01`)
2. Worm head probes: own colour on the +3 px look-ahead kills, own colour on the
   2x2 brush cells is ignored; other trails and xonix walls kill on the 2x2
   cells. There is no head-to-head collision. (`05`)
3. A branch deactivated by collision still paints its trail that frame; an
   out-of-bounds branch is deactivated and skips the paint. (`05`)
4. Multiplier branches 0-3 all spawn at the same `head − 5·dir(H)` point; only
   their angles differ. Branch 4 is the round anchor and is created once per
   round. (`06`)
5. The multiplier b0 angle is `H+60`; using `H` makes it run down the parent's
   trail and die on the look-ahead probe. (`06`)
6. Repeller has no distance limit and no zero-distance guard; it pushes
   teammates too. (`06`)
7. Atomic bombs and bombs can kill their owner; rockets, killer fireballs,
   shooter shots, lasers and viruses exclude only the owner, not teammates.
   (`07`, `09`)
8. Stopper/pauser zero speed and turn flags but still run bounds, probes and
   trail painting. (`06`, `05`)
9. The thinner/thicker disc's y upper bound is `cy+R+1` while x is `cx+R−1`. (`06`)
10. Fireball/laser animation frames wrap `2 → 0` in the same tick, so their
    maximum sizes are 18 and 14 px, never 20/16. (`07`)
11. Atomic clouds are 128×192 (2× the 64×96 textures) and the sprite is shifted
    32 px up from the damage centre. (`07`)
12. Xonix has no visible sprite; it writes value 12 from the old to the new
    rounded x per frame and the map renderer paints it white. (`09`)
13. Digger sprite frames are `digger1/2/3/2` from `round(8·age) mod 4`. (`09`)
14. Death rip shrinks from 16 to 8 px while drifting at 3 px/s. (`07`)
15. Teleporter reticle plays `tele00..23` in order over its lifetime. (`09`)
16. A rocket explosion start clears `+0xef8` of worm slot 1 instead of its own
    worm (`008b5ace`): the rocket's own frame counter keeps its flight value,
    and worm 1's armed atomic bomb drops into the damage-only cloud phase.
    (`07`)
17. The virus branch-point owner test compares the owner index with the slot
    index (`008b42cc:3917`); harmless in play. (`07`)
18. Lasers stay active until the farthest of the four tips leaves the screen,
    so a laser aimed near an edge blocks the next cast for seconds. (`07`)

19. Every lethal head probe calls the death routine again: running into a
    wall of another colour plays `death.mp3` up to four times at once, and a
    multiplier/reproducer whose promoted head is still lethal promotes the
    next branch in the same frame. A promoted head is still stamped that
    frame. (`05`)
20. A death or branch promotion caused by the bounds test skips the head
    probes and the head paint, and the death sprite sits at the previous
    head, one step behind the visible worm. (`05`)
21. The spawn shuffle swaps the slot of two random *worms* 101 times; the
    mode-4 rejection test only compares against lower-numbered players'
    anchors. (`05`)

## Bonuses

22. Bonus cooldown is `Random(round(1500/speed))/10` = 0..2.9 s at speed 50.
    (`08`)
23. Icon frame is `round((now−reveal)·4) mod 4`: a deterministic 4 Hz loop, not
    random and not 1 Hz. (`08`)
24. Invisible blink states 5/7/9 are still pickable; the final visible state 10
    is not. (`08`)
25. One pickup can award the same bonus to every overlapping head/segment/worm
    in the same frame. (`08`)
26. Anti-bonus counters increment before the cap test and are not rolled back on
    a re-roll; a picked anti-bonus never decrements its counter. (`08`)
    The fireball pickup sound is throttled to once per 0.3 s and only plays
    when a target exists; a zero fireball distance gives a NaN direction. (`08`)
27. Poison clamps to exactly 1.0, not 0. (`08`)
28. The beam sprite is 96×192 over a 48×96 texture. (`08`)

## UI / HUD

29. Hover is multiplicative and capped at 1.05×; the hit box never grows, and
    every overlapping hoverable item grows while only the last id is returned.
    (`03`)
30. Hidden sprites are still hover-tested; only the hoverable flag gates it.
    (`03`)
31. The About screen has no hover; any click closes it. (`03`)
32. `hit_the_fire_button` is a static label, hoverable 0. (`03`)
33. The countdown is 0.5 s of `get_ready`, then 3/2/1/go at 0.6 s each, then a
    further 0.5 s before play; worms already move during it. (`01`, `11`)
34. The HUD “Game Number” is the number of remaining rounds, not a score limit.
    (`10`, `11`)
35. The real-time clock digits are placed at x 627/639 (minutes) and 596/608
    (hours), with the colon at 611. (`10`)
36. Mana bars are twelve: four per side and four below the playfield; fill
    length is `min(mana,81)` pixels, not a percentage. (`10`)
37. The playfield grid spacing, scroll speed and colour are random each round;
    each colour channel is 0..63, giving a dark random tint. (`10`)
38. Scores re-order the scoreboard rows each update (rank position, player
    colour). (`10`)

## Round flow

39. Teams can be up to four; team mode skips same-team targets only for
    fireball/bomb bonuses, not for other effects. (`08`, `07`)
40. A draw or a win decrements the games counter; match-over replaces the
    round-result screen when it reaches zero. (`11`)

## AI

41. IQ10 executes the best plan's steps with the *last built* plan's step count
    and start time, so fixed manoeuvres run on into leftover steps and long
    random winners are cut short. (`12`)
42. The planner scores survival up to plan end or horizon + 10 s, and always
    draws all 200 random plans even after a bonus stopped the search. (`12`)
43. The atomic bomber CPU is not held off by its cooldown: it presses fire every
    other frame while an enemy is within 32 px or the path is blocked. (`12`)
44. CPU infernal/pauser use the blocked-path timer even when an enemy was found
    first; the planner treats its own atomic bomb as a hazard. (`12`)
45. AI commands are produced after the frame's movement, so they take effect one
    frame late, and the stopper alarm `+0xf80` lives for one frame only. (`12`)
46. The erector wall stamps by linear map index without a per-axis check, so a
    stamp at `x == 0` writes the last cell of the previous row. (`06`)
47. Infernal, thicker and erector share one press-sound gate per job across all
    worms; because it needs a re-arming press, spaced presses alternate between
    sound and silence. (`06`)
48. A press at the mana floor edge still plays the thicker/infernal sound even
    though the same frame's cost ends the effect. (`06`)

If a port change fixes one of these on purpose, record it in
`15_deviations.md` with the reason.
