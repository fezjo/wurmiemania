//! Main-menu welcome marquee (`ProcessIntroText`, see doc 03 section 13).
//!
//! The original scrolls 81 single-letter sprites at 100 px/s, which leaves
//! uneven gaps between letters. The port scrolls the same text at the same
//! speed and start/restart positions, but lays it out with the dynamic font
//! (word by word, so no texture gets huge).

use std::cell::RefCell;

use macroquad::prelude::Color;

use crate::font::Font;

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

const FIRST_X: f32 = 650.0;
const SPEED: f64 = 100.0;
/// The original restarts the text when its last glyph is left of this x.
const RESTART_X: f32 = 100.0;
/// The original letters are the cyan 32x32 glyph sprites stretched to
/// 1.05 x 0.8 of their size (cap height ~11 px, baseline at y = 400) and
/// advance 0.8 x the table width, which makes the whole text 7.5 % wider than
/// the dynamic font at its natural size.
const SCALE_X: f32 = 1.075;
const SCALE_Y: f32 = 0.8;
/// The dynamic label's baseline is 14 rows below its top.
const TOP_Y: f32 = 400.0 - 14.0 * SCALE_Y;
const CYAN: Color = Color::new(0.0, 1.0, 1.0, 1.0);

pub struct Marquee {
    /// Pixels scrolled since the text started at `FIRST_X`.
    offset: f64,
    /// `(x relative to the text start, word)` and the total width, built on
    /// the first draw (it needs the font to measure).
    layout: RefCell<Option<(Vec<(f32, String)>, f32)>>,
}

impl Marquee {
    pub fn new() -> Self {
        Self {
            offset: 0.0,
            layout: RefCell::new(None),
        }
    }

    pub fn step(&mut self, dt: f64) {
        self.offset += dt * SPEED;
        if let Some((_, width)) = self.layout.borrow().as_ref() {
            if FIRST_X as f64 + *width as f64 - self.offset < RESTART_X as f64 {
                self.offset = 0.0;
            }
        }
    }

    fn build(font: &Font) -> (Vec<(f32, String)>, f32) {
        let upper = TEXT.to_uppercase();
        let mut words = Vec::new();
        let mut start = 0;
        for (i, ch) in upper.char_indices().chain([(upper.len(), ' ')]) {
            if ch == ' ' {
                if i > start {
                    let x = font.measure_text_dyn(&upper[..start], SCALE_X);
                    words.push((x, upper[start..i].to_string()));
                }
                start = i + 1;
            }
        }
        let width = font.measure_text_dyn(&upper, SCALE_X);
        (words, width)
    }

    pub fn draw(&self, font: &Font) {
        let mut layout = self.layout.borrow_mut();
        let (words, _) = layout.get_or_insert_with(|| Self::build(font));
        let origin = FIRST_X - self.offset as f32;
        for (x, word) in words.iter() {
            let wx = origin + x;
            if wx > 640.0 || wx < -300.0 {
                continue;
            }
            font.draw_text_xy(word, wx, TOP_Y, SCALE_X, SCALE_Y, CYAN);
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

    #[test]
    fn text_has_the_original_length() {
        assert_eq!(TEXT.len(), 0x447);
    }

    #[test]
    fn describes_every_marquee_job() {
        use crate::sim::settings::Job;
        let text = TEXT.to_uppercase();
        for job in Job::MENU_ORDER {
            if job == Job::Random {
                continue;
            }
            let description = job
                .description()
                .unwrap_or_else(|| panic!("{job:?} has no description"))
                .to_uppercase();
            assert!(
                text.contains(&description),
                "{job:?} description is not in the marquee: {description}"
            );
        }
    }

    #[test]
    fn scrolls_at_100_px_per_second() {
        let mut m = Marquee::new();
        m.step(1.5);
        assert!((m.offset - 150.0).abs() < 1e-9);
    }

    #[test]
    fn restarts_when_the_end_is_left_of_100() {
        let mut m = Marquee::new();
        *m.layout.borrow_mut() = Some((Vec::new(), 1000.0));
        m.offset = 1549.0;
        m.step(0.0);
        assert_eq!(m.offset, 1549.0);
        m.offset = 1551.0;
        m.step(0.0);
        assert_eq!(m.offset, 0.0);
    }
}
