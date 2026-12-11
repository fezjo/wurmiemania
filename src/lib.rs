//! WurmieMania Rust port — shared library.
//!
//! Behaviour is specified by `analysis/behaviour/`; the game rules live in `sim`.

pub mod app;
pub mod assets;
pub mod audio;
pub mod bmp;
pub mod clock;
pub mod config;
pub mod cooper;
pub mod dat;
pub mod firefx;
pub mod font;
pub mod keyboard;
pub mod label_text;
pub mod job_icons;
pub mod join;
pub mod keymap;
pub mod marquee;
pub mod music;
pub mod previews;
pub mod render;
pub mod source;
pub mod sim;
pub mod ui;
#[cfg(target_arch = "wasm32")]
pub mod web;
