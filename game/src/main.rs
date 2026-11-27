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

    let mut app = App::new()?;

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

        next_frame().await;
    }

    Ok(())
}
