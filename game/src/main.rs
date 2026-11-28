//! WurmieMania Rust port — window entry point.
//!
//! The game always renders into a logical 640x480 render target and then
//! letterboxes that target into the OS window. That matches the original
//! fixed-resolution frame and keeps all game coordinates independent of the
//! window size.

use macroquad::miniquad::conf::Conf;
use macroquad::prelude::{
    clear_background, draw_texture_ex, next_frame, render_target, screen_height, screen_width,
    set_camera, set_default_camera, Camera2D, DrawTextureParams, FilterMode, Rect, Vec2, BLACK,
    WHITE,
};

use wurmiemania::app::{clear_frame, App};
use wurmiemania::config;

fn window_conf() -> Conf {
    Conf {
        window_title: config::WINDOW_TITLE.to_string(),
        window_width: config::DEFAULT_WINDOW_WIDTH,
        window_height: config::DEFAULT_WINDOW_HEIGHT,
        high_dpi: true,
        window_resizable: true,
        ..Default::default()
    }
}

#[macroquad::main(window_conf)]
async fn main() -> anyhow::Result<()> {
    let target = render_target(config::FRAME_WIDTH, config::FRAME_HEIGHT);
    target.texture.set_filter(FilterMode::Linear);

    let mut camera = Camera2D::from_display_rect(Rect::new(
        0.0,
        0.0,
        config::FRAME_WIDTH as f32,
        config::FRAME_HEIGHT as f32,
    ));
    camera.render_target = Some(target.clone());

    let mut config_path: Option<std::path::PathBuf> = None;
    let mut sandbox = false;
    let args: Vec<String> = std::env::args().skip(1).collect();
    let mut i = 0;
    while i < args.len() {
        match args[i].as_str() {
            "--config" => {
                i += 1;
                if i >= args.len() {
                    anyhow::bail!("--config requires a path");
                }
                config_path = Some(std::path::PathBuf::from(&args[i]));
            }
            "--sandbox" => sandbox = true,
            "--help" | "-h" => {
                println!(
                    "wurmiemania [--config PATH] [--sandbox]\n\n  --config PATH   read/write settings at PATH instead of the XDG config dir\n  --sandbox       start in the debug test level (also F9 on the main menu)"
                );
                return Ok(());
            }
            value if value.starts_with("--config=") => {
                config_path = Some(std::path::PathBuf::from(&value["--config=".len()..]));
            }
            _ => {}
        }
        i += 1;
    }

    let mut app = App::new(config_path)?;
    if sandbox {
        app.start_sandbox();
    }

    // Debug hook: `WURMIEMANIA_SCREENSHOT=out.png` opens the setup screen,
    // saves the logical 640x480 frame after a few frames, and exits.
    let screenshot_path = std::env::var_os("WURMIEMANIA_SCREENSHOT").map(std::path::PathBuf::from);
    if screenshot_path.is_some() {
        app.debug_open_setup();
    }
    let mut frame_no = 0u32;

    loop {
        app.tick();
        if app.should_quit() {
            break;
        }

        // --- Logical 640x480 frame -------------------------------------
        set_camera(&camera);
        clear_frame();
        app.draw();

        // --- Letterboxed presentation ----------------------------------
        set_default_camera();
        clear_background(BLACK);

        let scale = (screen_width() / config::FRAME_WIDTH as f32)
            .min(screen_height() / config::FRAME_HEIGHT as f32);
        let width = config::FRAME_WIDTH as f32 * scale;
        let height = config::FRAME_HEIGHT as f32 * scale;
        draw_texture_ex(
            &target.texture,
            (screen_width() - width) * 0.5,
            (screen_height() - height) * 0.5,
            WHITE,
            DrawTextureParams {
                dest_size: Some(Vec2::new(width, height)),
                flip_y: true,
                ..Default::default()
            },
        );

        frame_no += 1;
        if let Some(path) = &screenshot_path {
            if frame_no == 8 {
                let data = target.texture.get_texture_data();
                // Render-target textures come back vertically flipped.
                let (w, h) = (data.width as u32, data.height as u32);
                let mut img = image::RgbaImage::from_raw(w, h, data.bytes)
                    .ok_or_else(|| anyhow::anyhow!("unexpected screenshot buffer size"))?;
                image::imageops::flip_vertical_in_place(&mut img);
                img.save(path)?;
                break;
            }
        }

        next_frame().await;
    }

    Ok(())
}
