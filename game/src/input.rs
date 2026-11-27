//! Input edge detection, isolated from macroquad's global state.
//!
//! The rest of the app consumes an `InputState`, which keeps key handling in
//! one small module and makes it easy to add a replay/AI input source later.

use macroquad::prelude::{is_key_pressed, KeyCode};

#[derive(Debug, Default, Clone, Copy)]
pub struct InputState {
    pub quit: bool,
    pub toggle_asset_browser: bool,
    pub next_page: bool,
    pub previous_page: bool,
    pub toggle_audio: bool,
}

impl InputState {
    pub fn poll(&mut self) {
        self.quit = is_key_pressed(KeyCode::Escape);
        self.toggle_asset_browser = is_key_pressed(KeyCode::F1);
        self.next_page = is_key_pressed(KeyCode::Right)
            || is_key_pressed(KeyCode::PageDown)
            || is_key_pressed(KeyCode::Tab);
        self.previous_page = is_key_pressed(KeyCode::Left) || is_key_pressed(KeyCode::PageUp);
        self.toggle_audio = is_key_pressed(KeyCode::F2);
    }

    pub fn clear(&mut self) {
        *self = Self::default();
    }
}
