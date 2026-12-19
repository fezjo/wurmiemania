//! The About screen: credits, the rules, and one entry per job and bonus
//! (with the tricks that the original help file never mentioned).
//!
//! Pure data plus a text-wrapping drawer; `app.rs` owns the page index and
//! the input handling.

use std::sync::OnceLock;

use macroquad::prelude::*;

use crate::font::Font;
use crate::sim::settings::Job;

pub const PANEL: (f32, f32, f32, f32) = (20.0, 12.0, 600.0, 456.0);
const TEXT_X: f32 = 36.0;
const TEXT_W: f32 = 568.0;
const ITEM_TEXT_X: f32 = 64.0;
const ITEM_TEXT_W: f32 = 540.0;
const BODY_SCALE: f32 = 0.6;
const LINE_H: f32 = 14.0;
const TOP: f32 = 70.0;

const TAB_Y: f32 = 20.0;
const FOOT_Y: f32 = 446.0;

const GREEN: Color = Color::new(0.35, 0.9, 0.47, 1.0);
const GOLD: Color = Color::new(1.0, 0.85, 0.1, 1.0);
const CYAN: Color = Color::new(0.0, 0.95, 1.0, 1.0);
const WHITE_TXT: Color = Color::new(0.95, 0.95, 0.95, 1.0);
const DIM: Color = Color::new(0.6, 0.6, 0.6, 1.0);

#[derive(Clone, Copy)]
pub enum Icon {
    None,
    Job(Job),
    Sprite(&'static str),
}

/// One block on a page: an optional icon, a heading, an optional cost line,
/// a description and an optional tip.
pub struct Item {
    pub icon: Icon,
    pub name: &'static str,
    pub cost: &'static str,
    pub body: &'static str,
    pub tip: &'static str,
}

const fn item(
    icon: Icon,
    name: &'static str,
    cost: &'static str,
    body: &'static str,
    tip: &'static str,
) -> Item {
    Item {
        icon,
        name,
        cost,
        body,
        tip,
    }
}

const fn job(
    j: Job,
    name: &'static str,
    cost: &'static str,
    body: &'static str,
    tip: &'static str,
) -> Item {
    item(Icon::Job(j), name, cost, body, tip)
}

const fn bonus(
    sprite: &'static str,
    name: &'static str,
    body: &'static str,
    tip: &'static str,
) -> Item {
    item(Icon::Sprite(sprite), name, "", body, tip)
}

const fn text(name: &'static str, body: &'static str) -> Item {
    item(Icon::None, name, "", body, "")
}

#[derive(Clone, Copy, PartialEq, Eq)]
pub enum Section {
    About,
    Rules,
    Jobs,
    Bonuses,
}

impl Section {
    const ALL: [(Section, &'static str); 4] = [
        (Section::About, "About"),
        (Section::Rules, "Rules"),
        (Section::Jobs, "Jobs"),
        (Section::Bonuses, "Bonuses"),
    ];
}

pub struct Page {
    pub section: Section,
    pub title: String,
    pub items: Vec<&'static Item>,
}

/// Jobs shown on one About page.
const JOBS_PER_PAGE: usize = 5;

const ABOUT_ITEMS: &[Item] = &[
    text(
        "The game",
        "WurmieMania is a freeware worm deathmatch by Michael Farkas (2005). \
         Steer your worm, leave a trail, make everybody else crash. This is a \
         remake of version 1.6 that plays the way the original does and uses its \
         sprites, sounds and music. It adds online play, per-keyboard input, \
         auto-join and a sandbox level.",
    ),
    text(
        "Credits",
        concat!(
            "Design, graphics and programming of the original: Michael Farkas. \
             The original used GLScene, Bass and Unrar; its music comes from \
             chiptunes.org. Remake: fezjo, written in Rust. Source and downloads: \
             github.com/fezjo/wurmiemania. This build: commit ",
            env!("WM_BUILD_HASH"),
            ", ",
            env!("WM_BUILD_DATE"),
            "."
        ),
    ),
    text(
        "Licence",
        "The original game is freeware: copy it and use it freely, but do not \
         charge for it. The remake's source code is AGPL-3.0-or-later; the \
         original assets belong to their authors and are not relicensed.",
    ),
    text(
        "Keys",
        "F1 opens the command palette (start the sandbox, quit), F2 opens Setup \
         from anywhere, F3 starts auto-join (everybody taps their three keys), F8 \
         opens the advanced settings (bot speed-up and a few original-game \
         rules) wherever F2 works, F9 on the main menu starts the sandbox \
         test level. Esc goes back, closes a \
         popup, or pauses a match. Left and right arrow keys turn the pages here.",
    ),
];

const RULES_PLAY: &[Item] = &[
    text(
        "The goal",
        "Your worm never stops moving. Hit the screen edge or any trail (yours too) \
         and it dies. The last worm alive wins the round and scores a point; if the \
         last ones die at the same moment nobody scores. In team games the last team \
         standing scores. A match is the number of rounds chosen in Setup; after each \
         round every human presses fire to start the next one.",
    ),
    text(
        "Three keys",
        "Left and right turn while held: a full circle takes 0.9 s and is about 15 px \
         across at speed 50 (wider when faster). Fire uses your job. Pick three keys \
         side by side, for example J K L.",
    ),
    text(
        "Mana",
        "Everybody starts each round with a full mana bar of 80, and it is full again \
         next round, so use it. Only hearts and cherries refill it, poison drains it. \
         Hold-down jobs drain while held (40 per second lasts 2 s); one-shot jobs cost \
         a fixed amount per press (40 per press gives two). A press that cannot fire, \
         for example while your last shot is still flying, costs nothing.",
    ),
    text(
        "The countdown",
        "Worms already crawl during GET READY and 3-2-1, at under a third of normal \
         speed (about 40 px in all), and can die there. Nobody can steer or fire \
         until GO!, so look where you are heading and be ready to turn. With \
         Surprise positions (Setup) nothing is drawn until GO!, so nobody knows \
         where the others start.",
    ),
];

const RULES_ARENA: &[Item] = &[
    text(
        "The arena",
        "The field is 608 x 408 px and a trail is 2 px wide. At the default speed 50 a \
         worm moves 50 px per second: it crosses the field in about 12 s (8 s top to \
         bottom). Numbers on these pages are for speed 50. Trails stay until something \
         erases them (shots, flames, viruses, diggers, bombs, the atomic blast, the \
         erector, a teleport), so the arena keeps shrinking.",
    ),
    text(
        "Speeds",
        "Weapons keep pace with the game speed: the killer's fireball flies at 3x worm \
         speed, shooter shots and lasers 2x, bonus fireballs 1.4x, rockets only 0.8x, \
         diggers and xonix lines 0.6x. Fuses and bonus timers get shorter in a faster \
         game; the speed bonuses always last 5 s. Your own speed bonus or speeder does \
         not make your weapons faster.",
    ),
    text(
        "Bonuses",
        "With Bonus ON there is at most one box per player on the field. A light beam \
         marks a new one, and it can be taken as soon as its icon appears. It stays \
         15-20 s, then blinks for about 2 s (still takeable) and vanishes; a fresh box \
         follows within 3 s. Drive your head or any part of a split worm over it. \
         Boxes land anywhere, even on top of trails.",
    ),
];

const RULES_SETUP: &[Item] = &[
    text(
        "Players and teams",
        "Every colour is Human, a computer player or Off. CPU iq 0 and iq 10 are the \
         original's computer worms; cpu is the remake's own, with a personality and a \
         difficulty from novice to expert (novice and easy never use their job). For a \
         team game use at least two teams. Team mates get no bonus fireballs or bombs, \
         are not frozen by a stopper and not chased by rockets; everything else (shots, \
         flames, viruses, blasts, diggers) hurts them, and a repeller pushes them.",
    ),
    text(
        "The original CPU",
        "Iq 0 wanders at random and fires at random. Iq 10 plans a short path and dodges \
         viruses, rockets, bombs, diggers, bonus fireballs and atomic marks, but not \
         killer fireballs, shots, lasers or xonix lines. It fires rockets and splits the \
         moment it can, and takes only boxes it passes right by, never poison or speed \
         boxes.",
    ),
    text(
        "Speed and start",
        "Speed is constant, or accelerating: it moves from the start value to the end \
         value over the first ten seconds, countdown included. Into the middle means an \
         instant fight, away from the middle a slow start, circle and race are calm \
         openings, random keeps worms at least 100 px apart.",
    ),
    text(
        "Rules of thumb",
        "Do not fire your mana away early: only hearts and cherries bring it back. A job \
         set to Random is rolled again every round, and a small icon by your mana bar \
         shows what you got. Late in a round the worm with more free space wins: fill \
         space calmly instead of racing into corners.",
    ),
];

/// One entry per job (20, Random excluded), in any order: the Jobs pages
/// are laid out from `Job::MENU_ORDER`.
const JOB_ITEMS: &[Item] = &[
    job(
        Job::Killer,
        "Killer",
        "20 per fireball (4)",
        "Fires a fireball straight ahead at 3x worm speed. It burns an 11 px tunnel \
         through every trail and kills every worm in its way (not you) until it leaves \
         the screen.",
        "One at a time, so aim at a near edge to reload sooner. Clears even a wall at point blank.",
    ),
    job(
        Job::Shooter,
        "Shooter",
        "40 per press (2)",
        "Seven shots over 1.4 s at 2x worm speed, cutting narrow tunnels and killing what they hit.",
        "Each shot leaves the way you face at that moment: steer during the burst to \
         spray a fan. No new burst until the last shot is off the screen.",
    ),
    job(
        Job::LaserShooter,
        "Laser shooter",
        "20 per press (4)",
        "Four laser tips fly up, down, left and right at 2x worm speed, cutting 5 px \
         lines to the screen edges and killing worms they touch.",
        "The cross ignores your heading: fire when an enemy is level with you. The next \
         cross waits until all four tips are off the screen (up to 6 s).",
    ),
    job(
        Job::Infernal,
        "Infernal",
        "40 per second (2 s)",
        "While held, two flames circle your head, burning away the trails around you and \
         killing any other worm they touch, team mates too.",
        "Each press starts both flames in front of you, so a tap just before a line \
         burns a gap in it. Each new tap re-aims them.",
    ),
    job(
        Job::RocketLauncher,
        "Rocket launcher",
        "40 per rocket (2)",
        "Homes in on the nearest other worm or split part, flying over trails at only 0.8x worm speed.",
        "A worm running straight escapes; one that turns or is boxed in does not. Skips \
         anti-rocket worms and, in team games, your team. One rocket at a time.",
    ),
    job(
        Job::AtomicBomber,
        "Atomic bomber",
        "40 per bomb (2)",
        "Drops a target where you are. 1.2 s later everything within 50 px dies, you \
         too, and the trails there are wiped; the cloud stays deadly for 2.5 s.",
        "Drive straight away at once: you get about 60 px, just enough. Turning or a \
         slow down costs that margin; a speed up makes it easy.",
    ),
    job(
        Job::Repeller,
        "Repeller",
        "20 per second (4 s)",
        "While held, other worms are pushed straight away from you without turning: as \
         fast as a worm moves at 20 px, a tenth of that at 100 px.",
        "Shove a passing enemy sideways into a trail or the edge. Team mates are pushed \
         too; worms frozen by a stopper are not.",
    ),
    job(
        Job::Teleporter,
        "Teleporter",
        "40 per press (2)",
        "You jump to a random spot, facing a random way, and an 80 px hole is cleared around you.",
        "You get about 40 px of free run in any direction, so turn at once if needed. \
         The hole erases other trails too and can free a trapped enemy.",
    ),
    job(
        Job::Traveller,
        "Traveller",
        "50 per second (1.6 s)",
        "While held you pass through every trail and xonix line; the edge and weapons still kill you.",
        "Let go only in open space: releasing (or running dry) on a line kills you. A \
         full bar is about 80 px of ghosting; a speed up bonus doubles it.",
    ),
    job(
        Job::Warper,
        "Warper",
        "50 per second (1.6 s)",
        "While held the screen edge does not kill you: you come out on the opposite side.",
        "You pay only while holding, so press just before the edge: a quick press costs \
         about 10 mana. A trail on the other side still kills you.",
    ),
    job(
        Job::Speeder,
        "Speeder",
        "35 per second (2.3 s)",
        "While held you move twice as fast: cut in front of enemies and close boxes.",
        "Turning does not speed up, so your turning circle doubles. With a speed up bonus \
         you reach 4x; it also cancels a slow down and outruns rockets.",
    ),
    job(
        Job::Stopper,
        "Stopper",
        "70 per second (1.1 s)",
        "While held every other worm stops dead and cannot turn; team mates keep moving.",
        "Frozen worms can still use their jobs, and shots and viruses keep flying. Use \
         short presses at the key moment, for example to cut across a path.",
    ),
    job(
        Job::Pauser,
        "Pauser",
        "5 per second (16 s)",
        "While held your worm stands still and cannot turn. When you let go it carries \
         on the same way.",
        "Only you stop: wait for a gap while the others fill the arena. Weapons still hit \
         you, a repeller still pushes you, and a still worm is easy prey for rockets.",
    ),
    job(
        Job::VirusInfester,
        "Virus infester",
        "80 per batch (1)",
        "Releases 16 viruses that eat trails and kill other worms they touch. The swarm \
         drifts to the screen centre over about 40 s, spreading out.",
        "Your own viruses never hurt you; team mates' do, and yours hurt them. Each heart \
         buys another batch, up to 64 viruses at once.",
    ),
    job(
        Job::VirusController,
        "Virus controller",
        "80 per batch, 40 per switch",
        "Releases 24 viruses that roam like the infester's. Press again to switch them \
         between roaming and slowly following you (1/5 worm speed).",
        "From a full bar you cannot switch: that needs a cherry or heart first. A new \
         batch only once all 24 are gone. Same team rules as the infester.",
    ),
    job(
        Job::Multiplier,
        "Multiplier",
        "40 per press (2)",
        "Four extra worms split off at wide angles, two forwards and two backwards; the \
         first split also starts one from your start point.",
        "You live while any part lives. All parts turn with your keys and any can take \
         bonuses. No new split until only one part is left.",
    ),
    job(
        Job::Reproducer,
        "Reproducer",
        "40 per press (2)",
        "Four wing-worms appear 25 and 50 px to each side, all heading your way: a row \
         of five, 100 px wide. The first use also starts one from your start point.",
        "Make room first: a wing born on a trail or off the screen dies at once. The row \
         cuts the arena in two. One part alive is enough.",
    ),
    job(
        Job::Reverser,
        "Reverser",
        "10 per press (8)",
        "Your head jumps to the other end of your trail and runs on out of it.",
        "Early on that end is your start point, so check it first. A second press takes \
         you back to where you pressed, heading the same way.",
    ),
    job(
        Job::Erector,
        "Erector",
        "20 per press (4)",
        "Wipes your whole trail, then draws a straight wall from your start point to your head.",
        "Instant cleanup when boxed in, and the wall can slice the arena or an enemy's \
         path. Do not press while heading back towards your start.",
    ),
    job(
        Job::Thicker,
        "Thicker",
        "10 per second (8 s)",
        "Swells to a 32 px wide band in 1.5 s while held, and shrinks back as slowly, still painting.",
        "The shrinking is free, and only your trail is wide, not your head. You cannot \
         U-turn while thick: the band is wider than your turning circle.",
    ),
];

const BONUSES_MANA: &[Item] = &[
    bonus(
        "heart1",
        "Heart",
        "Adds 80 mana, a full bar.",
        "There is no ceiling, so take hearts even when full: a stock above 80 survives a \
         poison and pays for extra shots or virus batches. Every round starts at 80 \
         again, so spend the stock before the round ends.",
    ),
    bonus(
        "cherry1",
        "Cherry",
        "Adds 40 mana, half a bar.",
        "Same rules as the heart. 40 is exactly one rocket, atomic bomb, teleport, split, \
         shooter burst or virus switch.",
    ),
    bonus(
        "poison1",
        "Poison",
        "Takes 80 mana, a full bar (never below empty).",
        "Check the icon before you dive for it. With an empty bar it costs nothing, and \
         taking it frees the spot for a new box within 3 s. A stock above 80 keeps the \
         rest.",
    ),
    bonus(
        "fire1",
        "Fireball",
        "Sends one fireball from you at every enemy worm and split part, aimed where it \
         is at that moment. They fly straight at 1.4x worm speed (half the killer's \
         speed), burn a tunnel and kill whoever they touch, except you.",
        "They do not steer: a nearby or boxed-in enemy is hit, a distant moving one can \
         simply drive out of the way. Team mates are not aimed at, but one passing \
         through them kills them.",
    ),
];

const BONUSES_SPEED: &[Item] = &[
    bonus(
        "bomb1",
        "Bomb attack",
        "Drops a bomb 100 px in front of every enemy worm and split part. Touching it \
         kills; after 2 s it explodes in a plus-shaped blast about 50 px across that \
         kills and clears trails.",
        "An enemy that keeps going straight arrives just as it blows, so it must turn. \
         Bombs belong to nobody: they hurt you and your team mates too.",
    ),
    bonus(
        "b_up_1",
        "Speed up",
        "Doubles your speed for 5 s, whatever the game speed.",
        "Another speed box restarts the 5 s, a slow down replaces it. With the speeder \
         you reach 4x, and a traveller or warper press takes you twice as far. Your \
         turning circle doubles too.",
    ),
    bonus(
        "b_down_1",
        "Slow down",
        "Halves your speed for 5 s.",
        "Not all bad: you turn twice as tight and have twice the time to react, handy \
         when boxed in. A speeder cancels it. Never drop an atomic bomb while slowed: \
         you cannot get out of the blast.",
    ),
    bonus(
        "b_digger_1",
        "Digger",
        "A digger crosses the screen from left to right along a random row at 0.6x worm \
         speed (about 20 s), clearing a strip about 17 px tall.",
        "It never hurts you but kills every other worm it meets, team mates too, so keep \
         out of its row. The strip it leaves is a free road for everybody.",
    ),
];

const BONUSES_SPECIAL: &[Item] = &[
    bonus(
        "b_xonix_1",
        "Xonix",
        "An unseen xonix draws a thin white line from the left edge to the right along a \
         random row, at 0.6x worm speed (about 20 s to cross).",
        "The line is a wall for everybody, you included, but ahead of its tip you can \
         still cross. Shots and blasts cut it, and a traveller passes through.",
    ),
    bonus(
        "b_no_rocket_1",
        "Anti-rocket",
        "Rockets stop chasing you for the rest of the round.",
        "A rocket chasing someone else still kills you if it flies into you. Anti boxes \
         never appear with 2 or 3 players; with 4 or 5 at most one per round is taken.",
    ),
    bonus(
        "b_no_virus_1",
        "Anti-virus",
        "Viruses cannot hurt you or your split parts for the rest of the round.",
        "Drive straight through any swarm, a virus controller's included. They still eat \
         the trails around you. Rare, like the anti-rocket.",
    ),
];

/// The About pages: fixed pages plus the Jobs pages, which follow
/// `Job::MENU_ORDER` (the single definition of the job order).
pub fn pages() -> &'static [Page] {
    static PAGES: OnceLock<Vec<Page>> = OnceLock::new();
    PAGES.get_or_init(build_pages)
}

fn fixed(section: Section, title: &str, items: &'static [Item]) -> Page {
    Page {
        section,
        title: title.to_string(),
        items: items.iter().collect(),
    }
}

fn job_item(j: Job) -> Option<&'static Item> {
    JOB_ITEMS
        .iter()
        .find(|it| matches!(it.icon, Icon::Job(k) if k == j))
}

fn build_pages() -> Vec<Page> {
    let mut pages = vec![
        fixed(Section::About, "WurmieMania", ABOUT_ITEMS),
        fixed(Section::Rules, "How to play", RULES_PLAY),
        fixed(Section::Rules, "Arena, speeds and bonuses", RULES_ARENA),
        fixed(Section::Rules, "Setup and tactics", RULES_SETUP),
    ];
    let jobs: Vec<&'static Item> = Job::MENU_ORDER
        .iter()
        .filter_map(|&j| job_item(j))
        .collect();
    let count = jobs.len().div_ceil(JOBS_PER_PAGE);
    for (n, chunk) in jobs.chunks(JOBS_PER_PAGE).enumerate() {
        pages.push(Page {
            section: Section::Jobs,
            title: format!("Jobs {}/{} (same order as in Setup)", n + 1, count),
            items: chunk.to_vec(),
        });
    }
    pages.push(fixed(Section::Bonuses, "Bonuses 1/3", BONUSES_MANA));
    pages.push(fixed(Section::Bonuses, "Bonuses 2/3", BONUSES_SPEED));
    pages.push(fixed(Section::Bonuses, "Bonuses 3/3", BONUSES_SPECIAL));
    pages
}

pub fn page_count() -> usize {
    pages().len()
}

/// Which page opens when a section tab is clicked.
pub fn first_page_of(section: Section) -> usize {
    pages()
        .iter()
        .position(|p| p.section == section)
        .unwrap_or(0)
}

/// Tab rectangles `(section, x, y, w, h)`.
pub fn tab_rects(font: &Font) -> Vec<(Section, f32, f32, f32, f32)> {
    let mut x = TEXT_X;
    let mut out = Vec::new();
    for (section, name) in Section::ALL {
        let w = font.measure_text_dyn(name, 0.7) + 20.0;
        out.push((section, x, TAB_Y, w, 22.0));
        x += w + 6.0;
    }
    out
}

pub const PREV_BTN: (f32, f32, f32, f32) = (TEXT_X, FOOT_Y - 3.0, 110.0, 20.0);
pub const NEXT_BTN: (f32, f32, f32, f32) = (604.0 - 110.0, FOOT_Y - 3.0, 110.0, 20.0);
pub const BACK_BTN: (f32, f32, f32, f32) = (260.0, FOOT_Y - 3.0, 120.0, 20.0);

fn wrap(font: &Font, text: &str, width: f32, scale: f32) -> Vec<String> {
    let mut lines = Vec::new();
    let mut cur = String::new();
    for word in text.split_whitespace() {
        let trial = if cur.is_empty() {
            word.to_string()
        } else {
            format!("{cur} {word}")
        };
        if cur.is_empty() || font.measure_text_dyn(&trial, scale) <= width {
            cur = trial;
        } else {
            lines.push(std::mem::take(&mut cur));
            cur = word.to_string();
        }
    }
    if !cur.is_empty() {
        lines.push(cur);
    }
    lines
}

fn draw_button(font: &Font, rect: (f32, f32, f32, f32), label: &str, hot: bool, enabled: bool) {
    let (x, y, w, h) = rect;
    let c = if !enabled {
        DIM
    } else if hot {
        GOLD
    } else {
        WHITE_TXT
    };
    crate::ui::draw_frame(x, y, w, h, 1.0, c);
    let tw = font.measure_text_dyn(label, 0.6);
    font.draw_text_dyn(label, x + (w - tw) / 2.0, y + 2.0, 0.6, c);
}

fn in_rect(r: (f32, f32, f32, f32), mx: f32, my: f32) -> bool {
    mx > r.0 && mx < r.0 + r.2 && my > r.1 && my < r.1 + r.3
}

pub fn draw(font: &Font, page: usize, mouse: (f32, f32), gfx: &dyn Fn(&str) -> Option<Texture2D>) {
    let pages = pages();
    let page = page.min(pages.len() - 1);
    let p = &pages[page];
    draw_rectangle(0.0, 0.0, 640.0, 480.0, BLACK);
    crate::ui::draw_frame(
        PANEL.0,
        PANEL.1,
        PANEL.2,
        PANEL.3,
        1.0,
        Color::new(0.3, 0.3, 0.3, 1.0),
    );

    for (section, x, y, w, h) in tab_rects(font) {
        let active = section == p.section;
        let hot = in_rect((x, y, w, h), mouse.0, mouse.1);
        let name = Section::ALL.iter().find(|(s, _)| *s == section).unwrap().1;
        let c = if active {
            GOLD
        } else if hot {
            CYAN
        } else {
            WHITE_TXT
        };
        if active {
            crate::ui::draw_frame(x, y, w, h, 1.0, GOLD);
        }
        font.draw_text_dyn(name, x + 10.0, y + 2.0, 0.7, c);
    }
    let counter = format!("{}/{}", page + 1, pages.len());
    let cw = font.measure_text_dyn(&counter, 0.6);
    font.draw_text_dyn(&counter, 604.0 - cw, TAB_Y + 3.0, 0.6, DIM);

    font.draw_text_dyn(&p.title, TEXT_X, 46.0, 0.62, CYAN);

    let mut y = TOP;
    for it in &p.items {
        let has_icon = !matches!(it.icon, Icon::None);
        let (tx, tw) = if has_icon {
            (ITEM_TEXT_X, ITEM_TEXT_W)
        } else {
            (TEXT_X, TEXT_W)
        };
        match it.icon {
            Icon::Job(j) => crate::job_icons::draw_job_icon(j, TEXT_X + 4.0, y, WHITE),
            Icon::Sprite(name) => {
                if let Some(tex) = gfx(name) {
                    draw_texture_ex(
                        &tex,
                        TEXT_X + 4.0,
                        y,
                        WHITE,
                        DrawTextureParams {
                            dest_size: Some(Vec2::new(16.0, 16.0)),
                            ..Default::default()
                        },
                    );
                }
            }
            Icon::None => {}
        }
        font.draw_text_dyn(it.name, tx, y, 0.6, GOLD);
        if !it.cost.is_empty() {
            let cw = font.measure_text_dyn(it.cost, BODY_SCALE);
            font.draw_text_dyn(it.cost, tx + tw - cw, y + 2.0, BODY_SCALE, CYAN);
        }
        y += LINE_H + 4.0;
        for line in wrap(font, it.body, tw, BODY_SCALE) {
            font.draw_text_dyn(&line, tx, y, BODY_SCALE, WHITE_TXT);
            y += LINE_H;
        }
        if !it.tip.is_empty() {
            let full = format!("Tip: {}", it.tip);
            for line in wrap(font, &full, tw, BODY_SCALE) {
                font.draw_text_dyn(&line, tx, y, BODY_SCALE, GREEN);
                y += LINE_H;
            }
        }
        y += 8.0;
    }
    debug_assert!(
        y <= FOOT_Y + 8.0 || cfg!(not(debug_assertions)),
        "page {page} overflows"
    );

    draw_button(
        font,
        PREV_BTN,
        "< Previous",
        in_rect(PREV_BTN, mouse.0, mouse.1),
        page > 0,
    );
    draw_button(
        font,
        BACK_BTN,
        "Back (Esc)",
        in_rect(BACK_BTN, mouse.0, mouse.1),
        true,
    );
    draw_button(
        font,
        NEXT_BTN,
        "Next >",
        in_rect(NEXT_BTN, mouse.0, mouse.1),
        page + 1 < pages.len(),
    );
}

/// What a click on the About screen hit.
pub enum Hit {
    Prev,
    Next,
    Back,
    Section(Section),
}

pub fn hit(font: &Font, mx: f32, my: f32) -> Option<Hit> {
    if in_rect(PREV_BTN, mx, my) {
        return Some(Hit::Prev);
    }
    if in_rect(NEXT_BTN, mx, my) {
        return Some(Hit::Next);
    }
    if in_rect(BACK_BTN, mx, my) {
        return Some(Hit::Back);
    }
    tab_rects(font)
        .into_iter()
        .find(|&(_, x, y, w, h)| in_rect((x, y, w, h), mx, my))
        .map(|(s, ..)| Hit::Section(s))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn job_pages_follow_the_menu_order() {
        let listed: Vec<Job> = pages()
            .iter()
            .filter(|p| p.section == Section::Jobs)
            .flat_map(|p| p.items.iter())
            .map(|it| match it.icon {
                Icon::Job(j) => j,
                _ => panic!("non-job item on a Jobs page"),
            })
            .collect();
        assert_eq!(listed, Job::MENU_ORDER[..20].to_vec());
        assert_eq!(JOB_ITEMS.len(), 20);
    }

    #[test]
    fn job_pages_hold_at_most_five_jobs() {
        for p in pages().iter().filter(|p| p.section == Section::Jobs) {
            assert!(p.items.len() <= JOBS_PER_PAGE);
        }
    }
}
