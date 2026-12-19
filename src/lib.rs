//! WurmieMania Rust port — shared library.
//!
//! Behaviour is specified by `analysis/behaviour/`; the game rules live in `sim`.

pub mod about;
pub mod app;
pub mod assets;
pub mod audio;
pub mod bmp;
pub mod clock;
pub mod command_palette;
pub mod config;
pub mod cooper;
pub mod dat;
pub mod firefx;
pub mod font;
pub mod job_icons;
pub mod join;
pub mod keyboard;
pub mod keymap;
pub mod label_text;
pub mod latency;
pub mod marquee;
pub mod music;
pub mod net;
pub mod net_bridge;
pub mod online;
pub mod previews;
pub mod render;
#[cfg(not(target_arch = "wasm32"))]
pub mod signal_server;
pub mod sim;
pub mod source;
pub mod ui;
#[cfg(target_arch = "wasm32")]
pub mod web;
