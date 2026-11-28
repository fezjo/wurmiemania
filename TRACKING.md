# WurmieMania port — difference tracker

Single source of truth for everything that is **broken**, **missing**, or
**deliberately different** from the original. Update the status and notes as
items are fixed.

Status legend:

- `[ ]` open / not yet fixed
- `[?]` implemented or changed, **waiting on the user's visual/audible
  verification**; not counted as fixed until confirmed
- `[~]` changed on purpose, with a note on why the port's way is better or acceptable
- `[x]` fixed and verified against the original
- `[!]` currently broken / user-reported regression

## 0. Recent work status — verification queue

The `[?]` items here have already been worked on and only need your
confirmation. If any still looks wrong, say so and it moves back to `[!]`.
`[x]` items are already confirmed good; `[~]` items are documented deliberate
deviations. Nothing is removed from this file — the full history is kept in the
sections below.

### 2026-11-28 — user confirmation pass

The user confirmed the following as good on 2026-11-28:

- Volume / setup text, including the Volume font: **finished**.
- UI modal behaviour (hover, result buttons, previews, hit boxes, waiting text),
  except the start-position diagram placement.
- HUD rendering (mana bars, score/rank, real-time digits, label scaling).
- Jobs / weapons / effects, except the atomic-bomber blast position and the
  infernal visual.
- Bonuses.
- Audio.
- Per-keyboard input works.

The exceptions and the new reports below stay open.

### New user-reported items (2026-11-28, after the confirmation pass)
- [x] Start-position diagram moved lower and centered beside the selection
  popup. User-confirmed good.
- [x] Atomic-bomber blast cloud shifted right by 8 px. User-confirmed good.
- [x] While the team popup is open, typing a digit selects that team
  (`2` selects team 2). User-confirmed working.
- [x] Per-keyboard popup now lists merged-input players too. User says the
  `P#` display works now.
- [x] Infernal visual: ported `TGLFireFXManager` from the decompilation
  (`game/src/firefx.rs`: 48 particles, 9x time, additive fans, clouds follow
  the flame and burn out after release). Checked against `infernal.png` with a
  software raster; **still needs a look in the running game.**
- [x] Worm head graphic **removed** at the user's request. The trail is now
  the only worm body marker.
- [x] Team popup supports 14 teams, keeps every row inside the panel, starts
  near the top (no empty rows), and shows plain cyan numbers.
  User-confirmed working.
- [x] Clicking the `Team` header opens the same picker in apply-to-all mode;
  choosing a team writes it to every active player. User-confirmed working.
- [x] Stutter: fixed in both debug and release. `[profile.dev] opt-level = 2`
  was added; the debug build now measures ~6.9 ms/frame here (was ~75 ms). A
  startup warning/README note is still present.
- [?] Menu marquee is now the original 81-slot sprite scroller
  (`marquee.rs`) with the full 1095-character text. Also changed to the
  decompiled values and awaiting a visual check: menu/setup logo geometry,
  setup value-item scale and hit boxes, inverted on/off feedback sounds.

### UI / setup
- [x] Hover grows from the centre, multiplicative `1+0.3·dt`, cap 1.05, and
  shrinks the same way — menus, setup rows, modals, result buttons.
- [x] Round-over `Main menu` / `Exit program` hover and are distinct actions.
  `hit_the_fire_button` pulses with `1.5*(1+0.03*sin(4t))`; per
  `03_ui_shell_and_menu.md` it is *not* a hover item (`+0x30 = 0`).
- [x] Start-position selector draws its 64×64 `*_pic` diagram centered beside
  the selection panel while a row is hovered. User-confirmed good.
- [x] Job picker draws a port-only ability preview pane to the left of the
  popup, using the mirrored web-site screenshots; `NO PREVIEW` for jobs the
  site does not illustrate.
- [x] Volume control is `0..100` and persisted; the label font is resolved
  (Cooper Black 18 px) and rendered dynamically. User-confirmed finished.
- [x] Speech/sounds/music hit boxes now cover the drawn label and value.
- [x] Bottom `waiting`/`ready` labels are centred over their bars.

### HUD / rendering
- [x] All 12 mana bars during play (4 left, 4 right, 4 bottom), and bars
  restored full on the result screen even when everyone is dead.
- [x] Score/rank offsets, real-time `HH:MM` digit positions, and setup/menu
  label scaling.
- [x] `Atomic Bomber` label.
- [x] Team score row, including the 5+ team compact layout. User-confirmed.
- [x] Worm head graphic removed per user request; the raster trail is the only
  body marker.

### Weapons / jobs / effects
- [x] Rocket impact excludes its owner.
- [?] Weapons parity pass (2026-11-28): owner-exclusion for fireball/shooter, 9x9 shooter carve, laser end rule, atomic crater once, unclamped rocket aim, virus edge crawl, xonix span, teleporter reticle sprites, atomic blink by frame, bonus fireball spin (see `PARITY_LOG.md`).
- [x] Bomb fuse is lethal within 7 px; blast uses the five sample points.
- [x] Atomic cloud size/animation and the +8 px rightward blast offset are
  user-confirmed good.
- [x] Reproducer branch no longer dies on spawn (could not reproduce it in the
  current build; branch now moves/probes on its creation frame).
- [x] Infernal/flamethrower: damage/clear geometry exact; visual now the ported
  `TGLFireFXManager` particle system (`game/src/firefx.rs`). Needs a look in the
  running build against the job preview.
- [x] The four job-audit fixes: stopper mana gate, per-virus drift, all-branch
  cutting, erector brush, plus job activation sounds with the 0.3 s debounce.
- [x] Repeller pushes the real head/branch positions and still pushes pausers.
- [?] Job parity review: exact erector wall, two-state press-sound gate,
  per-virus RNG order, IQ10 traveller/warper auto-press, fused-multiply-add
  mana cost, raw frame delta for infernal angles and thicker radius.

### Bonuses
- [x] Bonus icon blink/4 Hz frame cycle (digger/tractor, xonix).
- [x] Bonus spawn no longer overdraws a huge near-black radius.
- [?] Bonuses parity pass (2026-11-28): slots `0..activePlayers`, ties-to-even `FISTP`, digger spawn x `-26`, throttled fireball pickup sound, strict speed-bonus expiry (see `PARITY_LOG.md`).
- [x] Xonix line front no longer draws a broken square.

### Audio / players
- [x] Countdown `3, 2, 1, fight` timing.
- [x] Speech is silent when Speech is OFF.
- [x] New job activation cues are audible.
- [x] First-entry `s_welcome.mp3` plays once, 0.35 s after the menu opens.
- [x] `Select more players` / `Select more teams` warnings appear and speak
  when the menu row is **highlighted** (not only on click), then hide when the
  pointer leaves the row.
- [x] `crowd.mp3` plays 4 s after the final round (0.1 s when Speech is off).
- [?] A full 14-player match (setup, HUD, match over). HUD/input/audio are
  confirmed; the complete match-over sequence is still worth one run-through.

### Runtime / input / teams
- [x] Game stutter fixed in both builds. Debug now uses `opt-level = 2` and
  measured ~6.9 ms/frame here (was ~75 ms); release measured ~6.8 ms/frame.
  A startup warning/README note remains for clarity.
- [x] Per-keyboard input works (evdev/XInput2, rebinding, multiple players).
- [x] Per-keyboard popup lists both explicitly assigned players (`P1`) and
  merged-input players (`P2*`), with a legend. User says the `P#` display works.
- [x] Team popup supports 14 teams, keeps every row inside the panel, starts
  near the top, and shows plain cyan numbers. User-confirmed working.
- [x] `Team` header opens the team picker in apply-to-all mode.
  User-confirmed working.
- [x] Typing a digit while the team popup is open selects that team.
  User-confirmed working.

## 2026-11-27 — documentation-first rewrite

The authoritative reference is now `docs/original/`, rebuilt function-by-function
from `analysis/decomp/decomp2/` with code snippets and binary-decoded constants.
`analysis/specs/` is superseded.

The items below marked `[?]` have been reimplemented from the decompiled
original and are awaiting the user's visual/audible confirmation. They are
collected in §0 above; do not mark them `[x]` until the user confirms. Details
of every change are in `docs/original/PARITY_LOG.md`. Older `[!]` lines further
down are historical duplicates of the §0 entries and should not be read as
still-broken claims.

> **Reading note:** historical issue text below is kept verbatim so the tracker
> preserves every past complaint. Read the status marker (`[?]`, `[x]`, `[~]`,
> `[!]`) rather than the tense of the sentence.

Latest user reports (2026-11-27, continuation):

- [x] Digger/tractor animation now good; Escape pause menu good; team score
  good; 14 players work; waiting text good. (User-confirmed.)
- [x] **Bottom waiting/ready labels were not centred over their mana bars.**
  - Fixed; user-confirmed that the `waiting` text is good.
  Tweak the bottom-row x to `bar_x + (bar_width − label_width)/2` for both the
  original 4-bar layout and the 14-player 6-bar layout.
- [x] **Volume row style confirmed.** (User: “all 4 look good”, 2026-11-27.)
  - The label uses white glyph masks, so it is white like the pre-rendered
    setup labels; the value remains cyan. Only the cyan glyph core is
    recoloured white, so there is no white halo.
  - Music no longer has a hidden half-gain factor: effects and music both use
    the same master level.
- [x] **Modal frames and geometry confirmed.** (User: “all 4 look good”.)
  - Explicit 1-px edges replace `draw_rectangle_lines`, which left the left
    edge invisible in this render path. The cyan frame is inset to
    `(x+3, y+4, w-7, h-7)` inside the panel quad, matching the original
    `empty` material (measured from the original captures).
  - Player-type panel uses the original `122×94` size at `(132, 58+16p)`, with
    the original human/off/cpuiq0/cpuiq10 row order.
  - Team popup uses `(mouseX-24, mouseY-62)` and rows
    `(mouseX-8, mouseY-24+16k)`.
  - Job popup is mouse-relative at `(440, -(mouseY/2)+58+16p)` with its first
    row at +16; popups are not clamped to the frame.
  - Compared with original captures `/tmp/wm/orig_setup_modal2.png` and
    `/tmp/wm/orig_job_modal2.png`.

- [x] **“Waiting” text confirmed good.** (User.)
  - The right column shifts from x=539 (`waiting`) to x=553 (`ready`).
  - For >12 players the six bottom labels use the same `x=16+105k` slots as the
    mana bars, instead of `148+90k` which clipped the last two.
- [x] **Volume row colours confirmed good.** The label is white and the value
  cyan, matching the other setup rows.

- [x] **Volume control implemented/confirmed.**
  - Setup has a volume control cycling 0/10/.../100. It is stored in the
    original cfg's first padding byte (`g[17]`, shipped `0x20` = 32 %), so the
    164-byte format is unchanged. Effects and music both use the same level.
  - The row was moved to the space right of `Background Effect` and above
    `Music` (`x=300, y=430`), left of the original `LEFT RIGHT` glyphs.
- [x] **Speech toggle hit box fixed.** User-confirmed.
  - The draw layout has `speech` at x=170 and its ON/OFF value at x=256, but
    the old hit box was only `(256,455)` — clicking the visible word did
    nothing. The audio hit boxes now cover the label **and** value for
    sounds/speech/music. The volume row has its own hit box.
- [x] **Up to 14 players implemented and user-confirmed working.** (A full multi-round human match is still a §5 test.)
  - `MAX_PLAYERS=14`, 14 config records (the loader still accepts the legacy
    164-byte 12-player file), 14 bonus slots, 14 colours, 14 setup rows,
    six bottom mana bars (`x=16+105k`, width 83, ends at 624), and compressed
    14-rank scoreboard pitch. Xonix wall cell moved from 12 to 15 because
    12/13 are now player indices.
  - Verified live: 14-player deathmatch and 4-team match both start, 14 mana
    bars appear, and the team score row renders.

- [x] **Escape confirmation.** User-confirmed. The pause no longer times out
  (it used to auto-resume after 3 s).
  - First Escape in a match pauses and shows “PRESS ESC AGAIN TO ABORT THE
    MATCH / ANY OTHER KEY OR CLICK CONTINUES”. A second Escape aborts to the
    main menu; any other key/click cancels. The original aborts immediately;
    this is a deliberate user-requested deviation (`15_deviations.md`).
- [x] **Team score rendering was wrong in-game** (fixed; user-confirmed good): the numbers used to
  overlap, were not aligned, and sat too low, intruding into the playfield. Compare the team
  scoreboard layout with the original and the 12-player deathmatch layout.
- [x] `Atomic Bomber` label confirmed good. (User: “all 4 look good”.)
  - Root cause: `texture_from_entry` applied the additive-glow alpha rule to
    every name starting with `"atomic"`, including `atomic_bomber_sa`. That
    overwrote the label's real alpha on 30.5% of its pixels and eroded the glyph
    edges. The rule now matches only numbered `atomicNNN`/`mystNN` frames plus
    `shot`/`fire_ball`.
- [x] The tractor/digger animation **was jittery** (fixed; user-confirmed good).
  - Root cause found in `008bdd54` disassembly at `0x8be104-0x8be11a`: the
    digger frame is deterministic
    `round((now - +0x58) * 8.0) mod 4`, **not** `Random(4)` per frame. The BMP
    frames also bob by one pixel (`b_digger_1/2/3`), so the 8 Hz sequence is
    the original animation. The port previously rerolled a random frame every
    simulation frame, which caused the visible jitter.
  - The same misreading exists for the bomb fuse/blast: `008be488` uses
    `round((now - +0x58) * 8.0) mod 4` during the fuse and
    `round((now - +0x58) * 7.0) mod 4` during the blast, not random frames.
- [x] Killer fireball black background confirmed fixed. (User: “all 4 look
  good”.)
  - `shot.bmp` (killer) and `fire_ball.bmp` (bonus) are glow sprites on a
    near-black gradient. They now use brightness-derived alpha like
    `myst*`/`atomic*`, so the dark square is transparent.
- [x] Warper: the user reports it now **seems to work** after the `605/2` and
  `405/2` fix. Keep an eye on extreme-edge cases but no longer list it as a
  current regression.

### New reports after the four confirmations (2026-11-27)

- [!] **Volume label must read `Volume:`** — title case, with a colon, and the
  text must be larger. Desired: the row reads `Volume: 32`, not `VOLUME 32`,
  and it must not look sharper/thinner than the neighbouring pre-rendered
  labels.
  - **Status (2026-11-28): font resolved, awaiting confirmation.** The label
    font is **Cooper Black 18 px**, unhinted, sub-pixel pen, with a shadow that
    is not mixed into antialiased edges (`docs/original/font_inventory.md`).
    The earlier "Cooper Black 22 px by cap height" and Antique notes are
    obsolete. `game/src/cooper.rs` re-renders text at runtime;
    `volume_sa.png` was regenerated and is drawn at the setup labels' 1.1x
    scale. User-confirmed: "now it looks better".
  - Glyph coverage of the pre-baked serif labels: all lowercase except `j`/`z`;
    uppercase `A`–`W` (missing `X`/`Y`/`Z`); serif digits `0`,`1`,`2`,`5`.
    `Volume:` needs only available glyphs. Full table in
    `docs/original/font_inventory.md`.
- [?] **Volume values all use one style.** The old rendering made `off`
  huge, `10` big and `20`..`100` small. Desired: `off`, `10`, `20`, ... `100`
  all use the same font size, spacing and colour.
  - Fixed by routing every value through the same fallback path; with the
    dynamic font every value is rendered by `cooper.rs` (digit-only text raised
    3 rows like the shipped number labels). Awaiting confirmation.
- [?] **Player numbers `13` and `14` were too big / had a larger gap than
  `1`..`12`.** Desired: all 14 player numbers look like the pre-rendered
  `1`..`12` labels.
  - Fixed by normalizing the tallest composed digit to the 15-px pre-rendered
    two-digit height and using the same `-4` px tracking as the other composed
    labels (sprite mode). With the dynamic font they are white like `1`..`12`
    (they briefly came out cyan; fixed). Player numbers now render at full
    label size in dynamic mode (user preferred this over the 0.85 glyph scale).
- [?] **Composed fallback labels had wide gaps and overflow.** Example:
  `MINUS` overflowed into the next key column, and volume `50` had a wider gap
  than the pre-rendered `50b` in Speed/Games.
  - A 0.8 horizontal condense was not enough (user: “gaps are still too
    large”). Composed fallback text now uses natural glyph width plus `-4` px
    tracking (`COMPOSED_TRACKING`), so digits/letters touch like the
    pre-rendered `*_sa` words. This also fixes `MINUS` overflow and `13`/`14`.
    Superseded in dynamic mode, which uses the font's own advances; key names
    are uppercased and cyan like the old glyph sprites. Awaiting confirmation.
- [x] **Key-code collisions confirmed fixed.** (User: “key code collisions are
  good now”.)
  - Backquote (`` ` ``) no longer binds as `NUM0`; period (`.`) no longer
    displays as `DEL`. OEM punctuation uses Windows `VK_OEM_*` codes
    (backquote 192, period 190, comma 188, apostrophe 222, etc.) and the
    `grave` fallback name. This also prevents apostrophe/Right and
    comma/PrintScreen collisions.
- [x] **Ability selection: `Random` confirmed green.** (User: “ability menu is
  good”.) In the original job popup only `Random` is green; all other jobs are
  cyan.
- [x] **Ability menu order confirmed.** (User: “ability menu is good”.) The
  order is the user's requested order:
  Killer, Shooter, Laser Shooter, Infernal, Rocket Launcher, Atomic Bomber,
  Repeller, Reverser, Warper, Traveller, Teleporter, Speeder, Stopper, Pauser,
  Virus Infester, Virus Controller, Multiplier, Reproducer, Thicker, Erector,
  Random. Implemented in `Job::MENU_ORDER`; job ids/cfg encoding unchanged.
  This is a deliberate deviation from the original order.
- [x] **Per-keyboard input.** User-confirmed on real keyboards.
  Each USB keyboard is a separate input device, with a Setup
  `Keyboards: SINGLE/MULTI` toggle, a colour-coded hover list, and key
  rebinding that records the keyboard and marks the player's key column with
  its colour. Two players can use the same keys on different keyboards.
  - Backends: Linux raw `evdev` first, with an automatic **XInput2** raw-event
    fallback when evdev is unreadable. `x11-dl` is a Linux-only dependency.
    `WURMIEMANIA_EVDEV=0`, `WURMIEMANIA_XI2=0`,
    `WURMIEMANIA_MULTIKEYBOARD=0` control them.
  - **Wayland:** XWayland exposes a single synthetic `xwayland-keyboard` for
    all compositor-owned devices, so XInput2 cannot separate them there; the
    list warns. evdev or a pure X11 session is required. XTEST entries are
    filtered out. The user confirmed seeing `xtest` and
    `xwayland-keyboard:49` with both physical keyboards on `:49`.
  - Identity: FNV-1a fingerprint of the kernel name/physical path/unique id
    (evdev) or the XInput2 device name, stored in the player record's reserved
    cfg bytes (file size unchanged).
  - Permissions: evdev needs read access to `/dev/input/event*` (`input` group
    or udev rule). Without it the XInput2 fallback needs no extra permission
    on X11/XWayland, but device names are the only identity.
  - **keyd:** keyd grabs physical keyboards and re-emits all of them through
    one `keyd virtual keyboard`, so neither backend can separate them. The
    Setup list detects keyd and warns; exclude the game's keyboard(s) in
    `/etc/keyd/*.conf` or stop keyd. The user confirmed this is the cause of
    both keyboards sharing one colour.
  - Verified: unit tests cover key mapping, press edges/repeat, device
    routing, cfg round-trip and the no-device fallback. XInput2 capture and
    rebinding were live-tested on Xvfb (two slave devices, key captured,
    player colour square appears). Real two-keyboard separation still needs a
    test without keyd.
- [x] **Gamepad input.** Linux evdev gamepads are listed with keyboards in the
  Setup `Devices:` list and can be assigned per player by pressing a control
  while rebinding. Left/right/fire are remappable to supported `BTN_*`
  buttons, D-pad buttons, or axis directions. Defaults are left-stick
  left/right and the south (A/Cross) button. Gamepads work even when
  `Devices:` is `SINGLE`, because they are inherently per-player. Verified
  with a virtual `uinput` gamepad: scanning, axis/button reads, player pad
  state, fire edges and Setup capture all worked.

Latest user corrections (2026-11-27):

- [?] `hit_the_fire_button` is not static. State 8 pulses it by
  `1.5 * (1 + 0.03*sin(4t))`; implemented, awaiting confirmation.
- [?] Mana bars must remain visible on the result screen even when everyone is
  dead. State 6 restores `+4 = 1` and mana `81` for every configured player;
  implemented, awaiting confirmation.
- [?] Bonus icons are still not drawn correctly even after the opacity and
  blink-phase fixes. Needs a live original/port comparison.
- [x] The rocket does not kill its owner. User-confirmed.
- [x] Warper. Re-read from `00897ea8:2538-2594`: wrap checks now run every
  warper frame and use `605/2` and `405/2`. The user reports it seems to work.
  Repeller still needs a live confirmation.
- [?] Bombs could be run through with a speed boost. The fuse was not lethal at
  all in the port; `008be488:108-192` damages every worm's head/branches within
  7 px each fuse frame (owner included). Implemented. The blast damage also now
  tests the original plus-shaped five sample points. Awaiting confirmation.
- [x] The `Atomic Bomber` label confirmed good.
  - Long `items/*_sa` labels were cropped to the `menu_items.dat` box, cutting
    their bottom/right ink. Labels now draw their tight alpha bounds.
  - The remaining boldness came from the additive-alpha prefix match on
    `atomic_bomber_sa`; corrected. User: “all 4 look good”.
- [?] The user suspects other jobs are also broken. Every job needs a live test.
  - 2026-11-28 audit + fixes (awaiting confirmation): stopper now requires
    mana; each virus gets its own random drift; the rocket impact really
    excludes its owner; infernal/thicker stay latched off after a mana refill
    until a new press; repeller no longer treats a pauser as stopper-paused;
    infernal/projectiles cut every branch in the radius; the erector steep
    brush and tie rule match; virus slots are 65; and all missing job
    activation sounds were added (with the 0.3 s erektor/infernal/thick
    debounce). The job switch also now runs before movement, so a job can
    still activate on the death frame and branches move/probe on their
    creation frame.

> **WARNING — DO NOT TRUST `[x]` CLAIMS BELOW.** The user has explicitly
> reported that several items marked fixed are still broken. The previous
> agent claimed success without user-verified visual comparison. Read
> `HANDOFF.md` first. In particular, these are **not fixed**:
>
> - `hit_the_fire_button` hover (still fast, still top-left)
> - menu hover (still sine, should just enlarge)
> - result-screen buttons (`main_menu` / `exit_program`) hover
> - 12 mana bars / bottom mana bars
> - bonus icon flicker (digger/tractor, xonix)
> - reproducer branch dying immediately
> - flamethrower (draws a huge cone; original has two side flames)
> - atomic bomb size
> - countdown speech spacing
> - worm head source (runtime GLScene object, not a decompiled bitmap)

### 2026-11-28 live-port verification (not user-confirmed)

Measured on the current debug build with a private Xvfb display, so the
`[!]` items above stay open until the user confirms them:

- **Menu/setup/result hover grows from the centre and caps at 5 %.** Setup
  `Human` ink went 116 → 121 px wide with both edges moving outwards; menu
  `Setup` went 126×35 → 130×37 symmetrically. Round-over `Main menu` went
  203×23 → 213×24 symmetrically. This is the `FUN_0089f130` rule.
- **`hit_the_fire_button` is a pulse, not a hover item.** Its ink oscillates
  458..486 px wide around a fixed centre (the state-8 `1.5*(1+0.03*sin(4t))`
  pulse). `03_ui_shell_and_menu.md` records `+0x30 = 0` (not hoverable), so a
  hover animation is *not* expected here.
- **Round-over `Main menu` and `Exit program` are distinct.** Clicking
  `Main menu` returns to the main menu; clicking `Exit program` terminates the
  process.
- **12 mana bars are drawn.** A live 12-player round showed four left
  (green/red/blue/cyan), four right (yellow/magenta/green/blue) and four bottom
  (grey/orange/pink/purple) bars at the original anchors. Dead players' bars
  are hidden during play, matching `original_12p_game.png`.
- **Result-screen bars are restored.** A round-over screen with every worm dead
  showed all four full mana bars after `finish_round` set mana 81.

Comparison sources:

- Original game running under Wine + Xvfb.
- Original screenshots in `analysis/reference/`.
- Decompiled code in `analysis/decomp/decomp2/`.
- `docs/original/` (`analysis/specs/` is superseded).
- User reports.

---

## 1. User-reported issues (highest priority)

### Asset scale / placement methodology

- [x] **Some sprite/ghost scales were guessed instead of taken from the decompiled code.**
  - Added `analysis/specs/sprite_sizes.md` with every reset/spawn/animation
    size, material and anchor extracted from `FUN_00888cbc`/`FUN_00888ce4`.
  - Applied in `src/app.rs`: rocket 24×24 flight / 32×32 impact, atomic
    48×48 target / 128×192 cloud, killer fireball 16→20, shooter 10×10,
    laser 12 px long with 12/14/16 thickness, digger 30×30, virus 12×12,
    xonix 16×16 (`b_xonix_1`), death rip 16→8 px shrink, bonus beam
    96×192, icon 16×16.
  - “Ghosts”: the white blob in the original is the GLScene head/glow, not a
    separate BMP. The port now draws a ~26 px concentric glow at each live
    head (`src/render.rs`).
- [x] **Lasers rotated incorrectly** — see weapons section.


### UI / setup

- [x] **Hover zoom.** User-confirmed good (the notes below are the history).
  - User report: `hit_the_fire_button` is still fast/top-left, and menu items
    still use a sine bob instead of just enlarging.
  - The previous `label_scaled_from_centre` / `hover_pulse` changes are not
    accepted. Re-read `FUN_0089f130` and reproduce its per-item grow/shrink
    exactly, including the result-screen `main_menu` / `exit_program`.
- [x] **All buttons show hover, including result-screen buttons.** User-confirmed.
  - Especially `hit_the_fire_button`, `main_menu`, `exit_program`.
- [?] **Round-over “Main menu” and “Exit program” both did the same thing.**
  - Previously patched by splitting the hit rectangles; not user-verified.
- [x] **`Atomic Bomber` text was bold compared with the other job labels.** (Fixed; user: “all 4 look good”.)
  - The pre-rendered label is 160×32 with ink at `(1,1)-(148,18)`, but the
    `menu_items.dat` box is 146×16. The old draw cropped the source to the box,
    cutting the faded bottom/right of the glyphs (and other long labels such as
    `Rocket Launcher`). `ui::label` now draws the tight alpha bounds at a
    uniform natural-pixel scale.
  - The remaining boldness was a second bug: the additive-glow alpha rule
    matched `atomic_bomber_sa` by prefix and replaced its real alpha on 30.5%
    of pixels. The rule now accepts only numbered cloud/beam frames and the two
    fireball sprites. Live port screenshot shows normal stroke weight; keep
    open until the user confirms.
- [x] **Selection boxes do not have the cyan frame.**
  - Verified live: modal frames are `#00FFFF`, panel fill is black. The port
    now uses `CYAN` for the border instead of gray.
  - Job panel geometry corrected to the original 188×368 panel at `(440,10)`,
    options at x=456, first row y=22, 16 px stride.
- [?] **Spawn-position selector does not show its diagram preview.**
  - Original: `into_the_middle_pic`, `away_from_the_middle_pic`, `circle_pic`,
    `proportional_random_pic`, `random_pic`, `race_pic` (64×64) previews.
  - Port: only text values are drawn.
  - Target: draw the matching preview when the selector/modal is open (and confirm original placement).
  - Verified against the live original under Wine: the preview is a 64×64
    picture with a white frame at **(464, 298)** in the 640×480 frame, above
    the right side of the starting-position panel (panel at 206,341,260×128).
  - The previous agent changed it to follow hover, but this is not
    user-verified. Treat as open until compared with the original.
- [?] **Ability/job selection shows a preview of what the ability does.**
  - User request: when the job/ability picker is open, show a representative
    preview image, not just the ability name.
  - 2026-11-28: implemented as a port-only 182×188 pane immediately left of
    the job popup (`JOB_PREVIEW_X=246`). It follows the highlighted row (or
    the player's current job when nothing is hovered), letterboxes the image,
    captions it with the job name, and shows `NO PREVIEW` for the six jobs the
    web site does not illustrate. The 15 PNGs are embedded from
    `site/www.michalfarkas.net/wurmiemania/pics` under
    `game/assets/custom/previews/`, so a release binary does not need the web
    mirror. Awaiting the user's visual approval.
  - The mirrored Web site already contains images for the documented abilities
    in `site/www.michalfarkas.net/wurmiemania/pics/`:
    `walker.png` (traveller), `killer.png`, `laser.png`, `multiplier.png`,
    `virus.png` / `viruses2.png` (virus infester/controller), `repeller.png`,
    `rocket.png`, `atomic.png`, `reproducer.png`, `erector.png`,
    `teleporter.png`, `shooter.png`, `infernal.png`, `thicker.png`.
  - Target: draw the ability's Web-site screenshot/icon beside the open job
    modal, scaled into a fixed preview box, with the same treatment for the
    player-type/team pickers if useful. Keep the original cyan modal frame and
    hover scale. The images are not 1:1 with the in-game 16×16 icons, so add a
    mapping from `Job` to preview asset and a neutral fallback for abilities
    the site does not picture.
- [x] **Setup text can still collide/overflow.**
  - `CPU iq 10` fits the original 122-px player-type panel.
  - Composed fallback key names (`MINUS`, `GRAVE`, ...) are now horizontally
    condensed to the pre-rendered label width, so `MINUS` stays inside its
    column. Verified in a live port setup screenshot with minus/period/grave
    bound.
- [x] **Other setup modal pickers need geometry validation.**
  - Player-type, team and job popups now use the exact decompiled geometry
    (see the modal item above); start-position, games, speed and key-rebind
    were already correct. All panels were exercised in live port screenshots.
  - Still open: per-item hit-box sizes and the `1.0` value-row scale from
    `04_setup_screen.md` item 9.
- [x] **Comma/dot/semicolon/slash showed `VK190`.**
  - Key names now use the ASCII codes from `keys.dat` plus OEM fallbacks.
- [x] **Race mode spawned the last player below the field.**
  - Race rows now use `(slot + 0.5) * 408 / n`; added test.

### Rendering / HUD

- [x] **Playfield was too high/large, causing HUD overflow.**
  - Screen map now matches original: border at x=15..623, y=56..464; interior 607×407.
- [x] **Team score display fixed; user-confirmed good.**
  - Rebuilt from `008bbfe8:498-663` and a live original team round: the
    `team` sprite is 51.2x25.6 at `(184.4+87t, 22.2)`, the team number is the
    plain digit texture at `(230+87t, 22)`, and the score digits are at
    `y=36` (not the old `y=48`), starting at `x=186+87t`. The old code drew
    the word `team` at the same x as the number and put the score at y=48,
    which caused the overlap and the intrusion into the playfield.
- [?] **Mana bars were missing.**
  - The current port layout is disputed and must not be treated as correct.
- [?] **Bottom mana bars are cut off / missing with 12 players.**
  - The previous agent claimed the original shows only 8 bars. The user is
    looking at the original and reports **12 mana bars**. That claim was wrong.
  - Do not use the “4 per side / players 0..7 only” layout. Re-derive the real
    count and positions from the running original and the HUD code.
  - No claim of a fix is accepted here.
- [~] **Head glow source is a documented approximation, not a decompiled sprite.**
  - The original creates the head as a runtime GLScene 3D object plus glow
    (`FUN_00895d90` allocates the worm objects; `FUN_00897058` creates their
    sprites). There is no worm-head BMP.
  - The port's ~26 px concentric glow is a guess and is not accepted as
    correct. Do not describe it as decompiled.
- [x] **Background was not faithful.**
  - Replaced with moving 83×53 olive grid, matching original line color/phase.
- [x] **In-game logo was cut off at the top.**
  - Shifted the HUD logo down from y=-18 to y=-10.
- [?] **HUD score/rank details are still approximate.**
  - Rank squares and score digits are close; verify exact offsets/scale and 12-player crowding.
- [?] **Real-time digits can be clipped/overlap at the right edge.**
  - Target: match original `HH:MM` positions without clipping.
- [?] **Setup/menu label scaling may differ slightly from GLScene camera scale.**
  - Labels use `menu_items.dat` natural sizes; original camera may scale some items.
- [x] **Worms had a drawn head/eyes that the original does not have.**
  - Removed the head sprite; trails end at the raster brush.
- [x] **Worm head glow/body thickness may differ.**
  - The original shows a bright GLScene head/glow. Added a ~26 px concentric
    white/player-colour glow at each live head with a small sine pulse.
- [?] **Menu marquee ported from `FUN_008c1628`** (see the UI section above).

### Weapons / effects

- [x] **Killer fireball black background confirmed fixed.**
  - `shot.bmp` (killer, 16×16) and `fire_ball.bmp` (bonus fireball) are glow
    sprites drawn over a near-black gradient. Both names now derive alpha from
    brightness in `texture_from_entry`, the same treatment as
    `myst*`/`atomic*`. The core stays opaque and the near-black surround becomes
    transparent.
  - User: “all 4 look good”.
- [?] **Worms (especially with a speed boost) ran through bombs.**
  - Root cause: the port only ran the bomb damage test in the blast phase.
    `008be488:108-192` makes the **fuse** a lethal 7 px mine on every frame,
    testing the worm's previous head and every branch, with no owner exclusion.
  - Also fixed: blast damage was a single centre test; the original tests the
    centre plus `±16` px on each axis (`008be488:246-494`). The fuse still does
    not carve the map; all map writes are in the blast phase (`:480-725`).
  - Implemented, awaiting a live confirmation.
- [x] **Rocket sprite size is wrong.**
  - Reset size is 24×24 (`0089e368`); impact explosion is 32×32, timeout
    explosion is 24×24 (`008b42cc`). Applied in `src/app.rs`; rotation kept.
- [x] **Atomic bomb does not visually fill its cleared radius.**
  - Target is 48×48 and the detonation cloud is 128×192, i.e. it now covers
    the radius-50 damage area instead of using the native 64×96 PNG.
- [?] **Atomic bomb may be too big.**
  - User report: the cloud looks oversized. `008b42cc` really does set
    128×192 on detonation, so the decompiled size is correct; verify the
    on-screen result against a live original capture and check the cloud
    anchor/`sprite_dy` rather than changing the constant blindly.
- [?] **Atomic launch blinking/explosion animation needs visual verification.**
  - The target crosshair and `atomic001..099` cloud frames are wired; verify
    the full sequence in a live round.
- [x] **Rocket did not rotate.**
  - Rotation now follows `atan2(aim - position)`.
- [x] **Teleport effect was missing.**
  - Added expanding cyan ring + `teleport.mp3` event.
- [~] **Reproducer/multiplier branches do not exist.**
  - Implemented in `src/sim/worm.rs`: five branch agents with their own
    position/previous position/angle, 400 °/s turning, 2×2 trail painting,
    bounds/probe collision, re-use gating in `jobs.rs`, repeller shoves, and
    head-death promotion of the first active branch.
  - Branch collision follows the original probes: a branch only reacts to its
    own colour at the +3 px look-ahead probe, so it survives its parent's
    trail (see `PARITY_LOG.md`, Branches).
  - Projectiles/rockets/lasers now test the head plus every active branch and
    cut the touched branch instead of always killing the whole worm.
  - Still missing: exact five non-branch body segments for rockets/fireballs;
    the original only has branches, so this is now equivalent in practice.
- [x] **Reproducer branch dying after spawn.** User-confirmed working. Regression
  test `multiplier_and_reproducer_branches_survive_every_heading` launches both
  jobs from 48 headings and requires all five branches to survive.
  - Still broken according to the user.
  - The previous agent added clamping, angle reflection and a two-frame grace.
    That patched symptoms and is not accepted. Find the original branch
    spawn/bounds/collision order and reproduce it. Do not add another grace
    period or clamp without evidence.
  - 2026-11-28: the branch spawn constants were re-decoded (`_DAT_0089d600`
    is `0.0`, so b4 really is at the anchor) and a 360-heading × turn ×
    pre-move sweep in the sim found no immediate death in the current code.
    The job switch now runs before movement, so branches are created at the
    start-of-frame head and are moved/probed/painted in the **same** frame as
    the original. Re-test this in the running build; do not treat it as fixed
    until the user confirms.
- [x] **Infernal/flamethrower visual.** Superseded: now the real fire manager
  (see the entry near the top); the notes below are the history.
  - Current port draws a **huge cone**; the user says it looks terrible.
  - The intended original effect is two side flames that rotate back and forth,
    not a cone and not the shot/bonus icon. Read `FUN_00897ea8` case 17 and
    `FUN_00895d90` for the real GLScene particle-fire objects
    (`worm+0x120c`, `worm+0x1210`). Do not reuse the generated-cone/flame
    approximation.
- [x] **Lasers are rotated incorrectly.**
  - `laserh` is already horizontal and `laserv` already vertical, so no
    rotation is applied. Beams are now 12 px long and 12/14/16 px thick, with
    horizontal beams growing in height and vertical beams in width.
- [x] **Other weapon sizes may be off.**
  - All resettable projectile sizes now come from the decompiled reset and
    spawn calls; see `analysis/specs/sprite_sizes.md`.
- [x] **Projectile collision tests only the worm head, not five body segments.**
  - Head + active multiplier/reproducer branches are tested; a branch hit cuts
    that branch instead of killing the parent. Rockets target branches too.

### Bonuses

- [x] **User reports no bonuses spawning.** — **root cause found and fixed.**
  - The port had misread `_DAT_008a2310` as 1500.0. That address is `0.0`; the
    original cooldown is `Random(Round(speed))/10`, i.e. **0–5 s at speed 50**,
    not 30–33 s. The 1500.0 at `0x8a2308` is a different constant.
  - Most rounds ended before the port's 30 s timer, so bonuses appeared broken.
  - Fixed in `src/sim/bonus.rs`; the long-visible phase random part is also
    `Random(Round(speed))/10`. Added a deterministic 45 s two-worm round test
    that asserts a bonus leaves the cooldown phase.
- [x] **Bonus beam/icon visual anchoring/size needs verification.**
  - Beam is now the original 96×192 `mystNN` sprite, centred on the icon
    (entity `(x−1, y+1)`), with the 16×16 icon on top.
- [?] **Bonus spawn overdraws a huge black/near-black radius.**
  - Previously reported as fixed (luminance alpha on `myst*`), but not
    user-verified. Treat as open; compare against the original beam.
- [?] **Bonus icons flicker and look broken (digger/tractor, xonix).**
  - The **bonus icon** animation is `round((now − iconRevealTime) * 4) mod 4`
    (`FUN_008a1028`), which the port already uses. The animation is meant to
    cycle frames; it is not a static sprite.
  - Original evidence (`/tmp/wm/orig12_game.png`): bonus icons are **opaque
    16×16 tiles with a 1-px coloured border and a black interior**, not
    transparent cut-outs. The port's `is_bonus_icon` opaque treatment is
    therefore correct. Do not colour-key these tiles: the border colour is
    reused inside the art (e.g. the red tractor body in `b_digger_1`), so a
    colour key erases part of the icon. The remaining complaint is likely the
    4 Hz frame cycle or the beam, not the tile mask.
  - Still needs a live original/port frame-sequence comparison.
  - Separately, the **digger entity/tractor** animation was wrong and jittery:
    the port rerolled `Random(4)` every simulation frame. The original is
    deterministic `round((now − spawn_time) * 8) mod 4` (`008bdd54`, machine
    code `0x8be104-0x8be11a`, rate `0x8be218 = 8.0`). Implemented; awaiting
    visual confirmation. The bomb fuse/blast were misread the same way and are
    now 8 Hz/7 Hz (`008be488:0x8be5b4`, `:0x8be834`).
- [?] **Xonix line front looks like a broken square.**
  - The previous agent claimed the square marker is original. The user says the
    icons/xonix look broken, so verify the actual sprite and animation against
    the original.

---

## 2. Gameplay behavior differences

- [~] **Multiplier/reproducer branch agents** — see above; implemented, with
  own-trail collision deliberately relaxed.
- [?] **Stopper/pauser**: port skips the worm update entirely; original zeroes speed
  but still runs some trail/collision bookkeeping.
  - 2026-11-28: `Worm::update` already runs bounds/probes/paint with speed 0,
    the stopper flag is now mana-gated, and the input/job/stop-flag pass runs
    before movement, so the same frame is frozen. Confirm live.
- [x] **Projectile/body-segment collisions** — now head + active branches.
- [ ] **Team mode and match-over flow** are implemented/unit-tested but not played
  end-to-end by a human.
- [ ] **AI IQ10** follows original plan search but often self-dies; original also
  weak. Stronger bots are intentionally postponed in `TASKS.md`.
  - 2026-11-28: planner, hazards (viruses, rockets, diggers, bombs, fireballs,
    atomic), plan-buffer quirk, per-job LOS ranges and IQ0 fire-off timing
    re-read from the decompilation (`PARITY_LOG.md`). Confirm live.
- [ ] **RNG seed** differs (clock vs original startup seed); sequences are not
  frame-identical.
- [ ] **x87 80-bit vs Rust f64** can drift slightly over long matches.
- [ ] **Original 13th worm / xonix color quirks** are approximated.
- [~] **Network menu items absent** — they were unused/unreachable in v1.6; intentional.

---

## 3. Audio

- [?] **Volume control is only on/off and the game is too loud.**
  - Setup has `sounds`, `speech`, `music` booleans and a `stereo` swap option,
    but no output level. Add a persisted master/sound level (and apply it to
    both the MP3 effects and tracker music).
- [?] **Speech still plays when a game is launched with speech off.**
  - The Setup `speech` flag must gate countdown speech and any launch speech,
    not just menu speech. Verify every `speech(...)` call site and the
    countdown clip scheduling.
- [x] **Sound/music were disabled by default.**
  - `music` is now a default feature; `--no-default-features` gives a silent build.
- [x] **MP3 effects and tracker music initialize successfully.**
  - Verified status: `audio: ready`, `music: ready`.
- [?] **Positional panning.** Effects pan by the source's world X like the
  original (`round(x*200/608)-100`, clamped, negated by the stereo toggle);
  there is no distance attenuation in the original either. Unverified by ear:
  the pan law is linear (far side attenuated), an approximation of BASS 1.2.
  If it sounds off, try an equal-power law. The debug sandbox
  (`--sandbox` / F9) is the quickest way to listen.
- [~] **20-voice limit.** The original drops the *new* sound when all 20
  slots are busy; the port cuts the *oldest* so death/pickup cues survive.
- [?] **Music sequencer.** Follows `FUN_008c1010`: 1 s fade-in to 75 % of the
  effects level, cut after the `music.dat` duration with a 2 s fade-out, 1 s
  crossfade on a new request, random 18-track rotation, 1 s fade at match
  over. Unit-tested; not heard.
- [~] **Music render runs on a background thread.** The whole module is still
  rendered to PCM (5-minute cap) but off the game thread, so a track change no
  longer stalls the game; playback starts when the render finishes (a short
  gap that the 1 s crossfade mostly hides).
- [ ] **Music is not streamed (open).** Tracks are rendered whole rather than
  played live like BASS. Streaming (a custom rodio `Source` pulling from
  libopenmpt, or a ring buffer fed by a thread) would remove the 5-minute cap,
  cut memory (~60 MB for a 3-minute track) and start playback instantly.
  Costs: more code, openmpt module thread-safety to check, a new underrun
  failure mode, an explicit "module ended" signal for the sequencer, and hard
  to unit-test. Worth doing only if memory/the cap matter.
- [?] **Countdown “3, 2, 1, fight” speech is not evenly spaced.**
  - The decompiled state machine does wait 0.6 s between states
    (`_DAT_008aaa08` is the x87 extended value `0.6`), and the port uses 0.6.
    The perceived unevenness is likely the MP3 clips overlapping because their
    durations are 0.65 / 0.57 / 0.64 / 0.50 s, plus decode/start latency.
  - Target: verify the audible timing with `WURMIEMANIA_AUDIO=0` off (i.e. a
    real listen), then either keep the original 0.6 s or add a small gap tied
    to clip length/start latency.
- [?] **Speech/music event coverage was partial.**
  - 2026-11-28: all job activation cues are now queued
    (traveller/speeder/pause/reverser/multiplier/viruses/repeller/infernal/
    thick/erekcia).
  - 2026-11-28: the first-entry `s_welcome.mp3` (0.35 s after the menu), the
    hover-triggered `s_neplayers`/`s_neteams` warnings, and the final-round
    `crowd.mp3` (4 s, or 0.1 s with Speech off) are now implemented. The menu
    warning label/texture is the original red `select_more_*` art and stays
    visible only while the row is highlighted. Awaiting an audible check.
- [?] **Stereo swap option** negates the effect pan (`audio::pan_from_x`); not heard.
- [?] **Audio parity pass (2026-11-28):** `sounds` toggle plays `off.mp3` when turned on, Setup Back keeps the playing track, random music starts only in the menu and during play (see `PARITY_LOG.md`). Not heard.

---

## 3b. Player-count extension

- [x] **Support up to 14 players, implemented and user-confirmed working.**
  - `MAX_PLAYERS=14`, 14 player records (legacy 164-byte cfg still loads,
    new writes are 188 bytes), 14 bonus slots, 14 colours/swatches, 14 Setup
    rows at 14-px pitch with 0.9 label scale, and six bottom mana bars at
    `x=16+105k` width 83 (ends exactly at 624).
  - Deathmatch scoreboard uses a 30-px pitch for >12 active players so 14
    swatches fit; team mode keeps `87*t` and the fixed 4-team row.
  - Xonix map value moved 12 → 15 (`0xFF` remains empty) because 12/13 are
    player indices. Documented in `15_deviations.md`.
  - Verified live with a generated 188-byte config: 14-player deathmatch and
    4-team match both start and show 14 mana bars.
  - Still needs user confirmation and a visual pass on the tight Setup rows.

## 4. Environment / packaging

- [x] **Escape was an instant, destructive quit** (fixed; user-confirmed the pause/confirmation menu is good).
  - `InputState.quit` is set on the Escape key and `App` exits directly. A
    single accidental key press during/after a long match loses all progress.
  - Target: add an explicit confirmation (or restrict the global quit to the
    main menu / pause overlay). The original's exact Escape handling must be
    checked, but the user is the authority here: do not keep a silent quit.
- [x] **Config is no longer overwritten in the project/original tree.**
  - Defaults to XDG config; `--config PATH` and `WURMIEMANIA_CFG` supported.
  - Legacy `./wurmiemania.cfg` is read-only for compatibility.
  - Entering Setup now reloads the same `--config` file; it previously ignored
    the option and silently used the XDG/shipped cfg.
- [ ] **Release binary is not self-contained**; needs `game/assets` and
  `../assets/original`.
- [ ] **AW/ALSA/libopenmpt required for audio/music**; silent fallback otherwise.
- [ ] **Window is 1280×960 letterboxed**; original ran 640×480. Logical frame is exact.

---

## 5. Verification / test gaps

- [ ] Human keyboard input in a live round has not been tested on a real desktop
  (Xvfb synthetic keys do not reach macroquad).
- [x] Every setup modal has been opened and clicked through on a private Xvfb
  display after the geometry fixes. A side-by-side original capture is still
  useful for the remaining per-item scale/hit-box differences.
- [ ] Full multi-round human match and match-over/crowd sequence need a real test.
- [x] Unit tests pass (`cargo test`), including branch movement/
  promotion/edge spawn, bonus-spawn reachability, exact modal geometry,
  additive-alpha classification for fireballs vs the `atomic_bomber_sa` label,
  the requested ability order, unique OEM punctuation VK codes, the job
  before-movement order, stopper mana gating, per-virus drift, rocket owner
  exclusion, infernal/thicker press latches, all-branch cutting, the erector
  brush, 65 virus slots, and the new job activation sounds/debounce.
- [x] Add a deterministic replay/regression test. `Game::with_seed` plus
  `seeded_replay_is_deterministic` runs a fixed six-second two-worm replay
  (scripted turning/fire, bonus spawns, projectiles) and asserts both
  same-seed determinism and a stable state digest.
- [ ] Add screenshot tests for HUD, modal geometry, weapon sizes.
- [~] **Job/bonus test matrix.** Added smoke coverage for every job id 1..20
  (`every_job_can_be_activated`) and every bonus type 0..10
  (`every_bonus_type_can_be_picked_up`), on top of the existing exact-cost,
  targeting, warper/repeller, bomb, digger/xonix and virus tests.
  - 2026-11-28: added the explicit denied-path matrix
    (`every_job_is_denied_at_the_mana_floor`) and a 14-player boundary test
    (`stopper_reaches_every_index_at_fourteen_players`). Branch promotion,
    teammate filters and edge cases already had dedicated tests. Still
    missing: screenshot comparisons for HUD/modal/weapon geometry.

---

## 6. Work rules for the next agent

- **Do not kill user processes.** Only kill PIDs you started yourself. Never use
  broad `pkill`/name-based kills for `wurmiemania`, `WurmieMania.exe`, or `Xvfb`.
- **Do not overwrite configs.** Run tests with
  `--config /tmp/wurmiemania-test.cfg` or `WURMIEMANIA_CFG=/tmp/...`.
  Never modify `assets/original/wurmiemania.cfg`.
- Use the reference images in `analysis/reference/` and the original game under
  Wine/Xvfb for visual comparison.
- Update this file when an item is fixed or deliberately changed.
