//! Main-menu welcome marquee (`ProcessIntroText`, see doc 03 section 13).
//!
//! The original keeps 81 glyph sprites; one new glyph spawns whenever the
//! most recent one has scrolled left of x = 640, and every glyph moves at
//! 100 px/s. Sprite positions are centres, `menu_items.dat` supplies the
//! per-letter metrics.

use macroquad::prelude::WHITE;

use crate::font::Font;
use crate::ui::LabelSizes;

/// The eight welcome strings of `FormCreate` (`TForm1.FormCreate`), concatenated.
const TEXT: &str = concat!(
    "                                 ",
    "welcome to wurmiemania the ultimate worms deathmatch experience           click the setup menu item to prepare your worms           click one of the deathmatch menu items to start the game           good luck",
    "you can use the following worms       traveller can go through another worms     speeder can go faster     stopper can stop other players     warper can teleport itself from the edge of the screen     reverser ",
    "can move from its tail   killer can shoot a fireball     laser shooter can shoot four laser fires     multiplier and reproducer can multiply themselves     virus infester can unleash viruses     repeller can repell ",
    "other players     rocket launcher can launch a rocket which pursues the enemy     atomic bomber can fire an atomic bomb     erector can interconnect the starting position with the current position     teleporter can teleport ",
    "itself to a random location     shooter can fire seven shots",
    "     infernal can use infernal fire     thicker can become thick",
    "     pauser can stop itself     virus controller can unleash and control viruses",
);

const SLOTS: usize = 81;
const SPAWN_X: f32 = 640.0;
const FIRST_X: f32 = 650.0;
const SPEED: f64 = 100.0;
const REMOVE_X: f32 = -40.0;
const BASELINE_Y: f32 = 400.0;
const SIZE_FACTOR: f32 = 1.6;
const SPACE_ADVANCE: f32 = 9.0;
const DEFAULT_ADVANCE: f32 = 5.0;

#[derive(Clone, Copy, Default)]
struct Slot {
    used: bool,
    x: f32,
    y: f32,
    ch: char,
    w: f32,
    h: f32,
}

pub struct Marquee {
    slots: [Slot; SLOTS],
    /// Next character of `TEXT` to spawn.
    next: usize,
    /// Slot of the most recently spawned glyph.
    last: usize,
    /// Advance of the most recently spawned glyph.
    advance: f32,
}

fn kerning(ch: char) -> f32 {
    match ch {
        'i' => -5.0,
        'j' => -4.0,
        'k' => 3.0,
        _ => 0.0,
    }
}

impl Marquee {
    /// State `0x28` seeds slot 0 with an invisible space at x = 600.
    pub fn new() -> Self {
        let mut slots = [Slot::default(); SLOTS];
        slots[0] = Slot {
            used: true,
            x: 600.0,
            y: BASELINE_Y,
            ch: ' ',
            ..Slot::default()
        };
        Self {
            slots,
            next: 0,
            last: 0,
            advance: 0.0,
        }
    }

    /// One `ProcessIntroText` frame: spawn at most one glyph, then scroll.
    pub fn step(&mut self, sizes: &LabelSizes, dt: f64) {
        let text = TEXT.as_bytes();
        if self.next < text.len() {
            if self.slots[self.last].x < SPAWN_X {
                if let Some(free) = self.slots.iter().position(|s| !s.used) {
                    self.spawn(free, text[self.next] as char, sizes);
                }
            }
        } else if self.slots[self.last].x < SPEED as f32 {
            self.next = 0;
        }
        let dx = dt * SPEED;
        for slot in self.slots.iter_mut().filter(|s| s.used) {
            slot.x = (slot.x as f64 - dx) as f32;
            if slot.x < REMOVE_X {
                slot.used = false;
            }
        }
    }

    fn spawn(&mut self, index: usize, ch: char, sizes: &LabelSizes) {
        // `lengthx`: advance and size factors from the metrics table.
        let (advance, mut wf, mut hf) = if ch == ' ' {
            (SPACE_ADVANCE, 1.0, 1.0)
        } else if let Some((w, h)) = sizes.get(ch.encode_utf8(&mut [0; 4])) {
            (0.8 * w - kerning(ch), w, h)
        } else {
            (DEFAULT_ADVANCE, 5.0, 5.0)
        };
        match ch {
            'q' => hf *= 0.85,
            'b' => hf *= 1.15,
            'd' => hf *= 1.1,
            _ => {}
        }
        let x = if self.next == 0 {
            FIRST_X
        } else {
            self.slots[self.last].x + self.advance + kerning(ch)
        };
        // Only 'b' keeps its +1 baseline shift (the 'd' branch resets to 400).
        let y = if ch == 'b' {
            BASELINE_Y + 1.0
        } else {
            BASELINE_Y
        };
        wf *= SIZE_FACTOR;
        hf *= SIZE_FACTOR;
        self.slots[index] = Slot {
            used: true,
            x,
            y,
            ch,
            w: wf,
            h: hf,
        };
        self.last = index;
        self.advance = advance;
        self.next += 1;
    }

    pub fn draw(&self, font: &Font) {
        for slot in self.slots.iter().filter(|s| s.used && s.ch != ' ') {
            font.draw_glyph_stretched(slot.ch, slot.x, slot.y, slot.w, slot.h, WHITE);
        }
    }
}

impl Default for Marquee {
    fn default() -> Self {
        Self::new()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn sizes() -> LabelSizes {
        LabelSizes::from_entries([
            ("w", (21.0, 16.0)),
            ("e", (15.0, 16.0)),
            ("b", (15.0, 14.0)),
        ])
    }

    #[test]
    fn text_has_the_original_length() {
        assert_eq!(TEXT.len(), 0x447);
    }

    #[test]
    fn first_glyph_spawns_at_650_and_the_next_waits_for_it_to_pass_640() {
        let s = sizes();
        let mut m = Marquee::new();
        m.step(&s, 0.0);
        assert_eq!(m.slots[m.last].x, FIRST_X);
        assert_eq!(m.next, 1);
        m.step(&s, 0.05);
        assert_eq!(m.next, 1);
        m.step(&s, 0.06);
        assert_eq!(m.next, 1);
        m.step(&s, 0.0);
        assert_eq!(m.next, 2);
    }

    #[test]
    fn spawn_x_uses_previous_advance_and_kerning() {
        let s = sizes();
        let mut m = Marquee::new();
        // Leading spaces: x = last.x + 9.0 each.
        m.step(&s, 0.0);
        m.slots[m.last].x = 600.0;
        m.step(&s, 0.0);
        assert_eq!(m.slots[m.last].x, 609.0);
        assert_eq!(kerning('i'), -5.0);
    }

    #[test]
    fn glyph_size_is_1_6_times_the_table_with_height_factors() {
        let s = sizes();
        let mut m = Marquee::new();
        m.spawn(1, 'b', &s);
        let b = m.slots[1];
        assert_eq!(b.y, 401.0);
        assert!((b.w - 24.0).abs() < 1e-4);
        assert!((b.h - 14.0 * 1.15 * 1.6).abs() < 1e-4);
    }

    #[test]
    fn glyphs_scroll_at_100_px_per_second_and_are_freed_below_minus_40() {
        let s = sizes();
        let mut m = Marquee::new();
        m.step(&s, 1.0);
        assert!(m.slots[0].x < 510.0 && m.slots[0].x > 499.0);
        m.slots[0].x = -39.9;
        m.step(&s, 0.0005);
        assert!(m.slots[0].used);
        m.step(&s, 0.002);
        assert!(!m.slots[0].used);
    }

    #[test]
    fn marquee_restarts_when_the_last_glyph_is_left_of_100() {
        let s = sizes();
        let mut m = Marquee::new();
        m.next = TEXT.len();
        m.slots[m.last].x = 150.0;
        m.step(&s, 0.0);
        assert_eq!(m.next, TEXT.len());
        m.slots[m.last].x = 99.0;
        m.step(&s, 0.0);
        assert_eq!(m.next, 0);
    }
}
