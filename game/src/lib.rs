//! WurmieMania Rust port — shared library.
//!
//! This crate intentionally keeps game *rules* out of the infrastructure
//! modules for now. See `analysis/specs/` for the game-logic specifications
//! that will be implemented on top of this scaffold.

pub mod app;
pub mod assets;
pub mod audio;
pub mod bmp;
pub mod config;
pub mod cooper;
pub mod dat;
pub mod firefx;
pub mod font;
pub mod input;
pub mod keyboard;
pub mod label_text;
pub mod keymap;
pub mod music;
pub mod playfield;
pub mod previews;
pub mod render;
pub mod sim;
pub mod ui;
