//! WurmieMania Rust port — window entry point.
//!
//! The game always renders into a logical 640x480 render target and then
//! letterboxes that target into the OS window. That matches the original
//! fixed-resolution frame and keeps all game coordinates independent of the
//! window size.

// No console window next to the game on Windows release builds.
#![cfg_attr(all(windows, not(debug_assertions)), windows_subsystem = "windows")]

use macroquad::miniquad::conf::Conf;
use macroquad::prelude::{
    clear_background, draw_texture_ex, next_frame, render_target, screen_height, screen_width,
    set_camera, set_default_camera, Camera2D, DrawTextureParams, FilterMode, Rect, Vec2, BLACK,
    WHITE,
};

use wurmiemania::app::{clear_frame, App};
use wurmiemania::config;

fn window_conf() -> Conf {
    let mut conf = Conf {
        window_title: config::WINDOW_TITLE.to_string(),
        window_width: config::DEFAULT_WINDOW_WIDTH,
        window_height: config::DEFAULT_WINDOW_HEIGHT,
        high_dpi: true,
        window_resizable: true,
        ..Default::default()
    };
    // A requested frame cap also means "do not let driver vsync decide the
    // pacing"; the main loop sleeps to the requested rate instead.
    if frame_cap_setting().is_some() {
        conf.platform.swap_interval = Some(0);
    }
    conf
}

/// `WURMIEMANIA_FPS` overrides the display's vsync pacing.
///
/// * unset: leave vsync alone
/// * `0`: disable vsync and run uncapped
/// * positive value: disable vsync and cap the frame rate to that value
fn frame_cap_setting() -> Option<f64> {
    let value = std::env::var("WURMIEMANIA_FPS").ok()?;
    match value.trim().parse::<f64>() {
        Ok(fps) if fps >= 0.0 => Some(fps),
        _ => {
            eprintln!("WURMIEMANIA_FPS must be a non-negative number; ignoring {value:?}");
            None
        }
    }
}

fn main() {
    // Dedicated signalling server: no window, no assets.
    #[cfg(not(target_arch = "wasm32"))]
    {
        let args: Vec<String> = std::env::args().skip(1).collect();
        if let Some(at) = args.iter().position(|a| a == "--signal-server") {
            let bind = args.get(at + 1).filter(|a| !a.starts_with("--"));
            let bind = bind.map(String::as_str).unwrap_or("0.0.0.0:8787");
            let addr: std::net::SocketAddr = match bind.parse() {
                Ok(addr) => addr,
                Err(_) => {
                    eprintln!("--signal-server takes host:port, e.g. 0.0.0.0:8787");
                    std::process::exit(2);
                }
            };
            if let Err(err) = wurmiemania::signal_server::run_dedicated(addr) {
                eprintln!("signalling server failed: {err}");
                std::process::exit(1);
            }
            return;
        }
    }
    macroquad::Window::from_config(window_conf(), async {
        if let Err(err) = game_main().await {
            eprintln!("{err:#}");
        }
    });
}

async fn game_main() -> anyhow::Result<()> {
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
                    "wurmiemania [--config PATH] [--sandbox] [--signal-server [HOST:PORT]]\n\n  --signal-server run only the online signalling server (default 0.0.0.0:8787), no window\n  --config PATH   read/write settings at PATH instead of the default user config location\n  --sandbox       start in the debug test level (also F9 on the main menu)\n\nEnvironment:\n  WURMIEMANIA_FPS=N   disable vsync and cap at N fps (0 = uncapped)\n  WURMIEMANIA_PROF=1  print per-second frame timing"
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

    #[cfg(target_arch = "wasm32")]
    load_web_assets().await;

    let mut app = App::new(config_path)?;
    if sandbox {
        app.start_sandbox();
    }

    // Debug hook: `WURMIEMANIA_SCREENSHOT=out.png` opens the setup screen,
    // saves the logical 640x480 frame after a few frames, and exits.
    let screenshot_path = std::env::var_os("WURMIEMANIA_SCREENSHOT").map(std::path::PathBuf::from);
    if screenshot_path.is_some() {
        let screen = std::env::var("WURMIEMANIA_SCREENSHOT_SCREEN").unwrap_or_default();
        if screen == "about" {
            app.debug_open_about();
        } else if screen == "palette" {
            app.debug_open_palette();
        } else if screen == "pause" {
            app.debug_open_pause();
        } else if screen == "latency" || screen == "latency_client" {
            app.debug_open_latency(screen == "latency");
        } else if screen == "match" {
            app.debug_open_match();
        } else if screen == "online" || screen == "online_client" {
            app.debug_open_online(screen == "online");
        } else if screen == "volume_popup" {
            app.debug_open_volume_popup();
        } else if screen == "advanced" {
            app.debug_open_advanced();
        } else if screen == "online_menu" {
            app.debug_open_online_menu();
        } else if screen == "menu" {
            // The main menu is where the app starts.
        } else if screen == "join" {
            app.debug_open_join();
        } else {
            app.debug_open_setup();
        }
    }
    let mut frame_no = 0u32;
    let screenshot_frame: u32 = std::env::var("WURMIEMANIA_SCREENSHOT_FRAME")
        .ok()
        .and_then(|v| v.parse().ok())
        .unwrap_or(8);

    let prof = std::env::var_os("WURMIEMANIA_PROF").is_some();
    let mut stats = FrameStats::default();
    let frame_period = frame_cap_setting()
        .filter(|fps| *fps > 0.0)
        .map(|fps| std::time::Duration::from_secs_f64(1.0 / fps));
    let mut next_frame_at = wurmiemania::clock::Instant::now();

    loop {
        let t0 = wurmiemania::clock::Instant::now();
        app.tick();
        if app.should_quit() {
            break;
        }
        let t1 = wurmiemania::clock::Instant::now();

        // --- Logical 640x480 frame -------------------------------------
        set_camera(&camera);
        clear_frame();
        app.draw();
        let t2 = wurmiemania::clock::Instant::now();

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

        // Debug overlays that live in the window margin, outside the frame.
        app.draw_latency_beside();

        frame_no += 1;
        if let Some(path) = &screenshot_path {
            if frame_no == screenshot_frame && std::env::var_os("WURMIEMANIA_SCREENSHOT_WINDOW").is_some() {
                // The whole window (debug overlays drawn beside the frame).
                macroquad::prelude::get_screen_data().export_png(&path.to_string_lossy());
                break;
            }
            if frame_no == screenshot_frame {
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

        let t3 = wurmiemania::clock::Instant::now();
        next_frame().await;
        if let Some(period) = frame_period {
            next_frame_at += period;
            let now = wurmiemania::clock::Instant::now();
            if next_frame_at > now {
                std::thread::sleep(next_frame_at - now);
            } else if now.duration_since(next_frame_at) > period {
                // More than a frame behind: drop the backlog instead of
                // sprinting through several frames to catch up.
                next_frame_at = now;
            }
        }
        if prof {
            stats.add(
                (t1 - t0).as_secs_f64(),
                (t2 - t1).as_secs_f64(),
                (t3 - t2).as_secs_f64(),
                t3.elapsed().as_secs_f64(),
            );
        }
    }

    Ok(())
}

/// Opt-in per-second frame timing (`WURMIEMANIA_PROF=1`), in milliseconds:
/// average/max for `tick`, `draw` (incl. letterbox), and the present wait.
#[derive(Default)]
struct FrameStats {
    since: Option<wurmiemania::clock::Instant>,
    frames: u32,
    sum: [f64; 4],
    max: [f64; 4],
}

impl FrameStats {
    fn add(&mut self, tick: f64, draw: f64, blit: f64, present: f64) {
        let since = *self
            .since
            .get_or_insert_with(wurmiemania::clock::Instant::now);
        self.frames += 1;
        for (i, v) in [tick, draw, blit, present].into_iter().enumerate() {
            self.sum[i] += v;
            self.max[i] = self.max[i].max(v);
        }
        if since.elapsed().as_secs_f64() >= 1.0 {
            let n = self.frames as f64;
            let f = |i: usize| (self.sum[i] / n * 1e3, self.max[i] * 1e3);
            let (t, d, b, p) = (f(0), f(1), f(2), f(3));
            eprintln!(
                "prof: {} fps | tick {:.2}/{:.1} draw {:.2}/{:.1} blit {:.2}/{:.1} present {:.2}/{:.1} ms (avg/max)",
                self.frames, t.0, t.1, d.0, d.1, b.0, b.1, p.0, p.1
            );
            *self = Self::default();
        }
    }
}

/// Browser only: show a loading screen while the asset bundle downloads, and
/// an error message (forever) if it cannot be fetched.
#[cfg(target_arch = "wasm32")]
async fn load_web_assets() {
    use macroquad::prelude::{draw_text, next_frame};
    let message = |text: &str| {
        clear_background(BLACK);
        let size = 32.0;
        let w = macroquad::text::measure_text(text, None, size as u16, 1.0).width;
        draw_text(
            text,
            (screen_width() - w) * 0.5,
            screen_height() * 0.5,
            size,
            WHITE,
        );
    };
    message("Loading WurmieMania...");
    // Present one frame first: the fetch below only resolves between frames.
    next_frame().await;
    message("Loading WurmieMania...");
    if let Err(err) = wurmiemania::source::init().await {
        loop {
            message(&format!("Could not load the game: {err:#}"));
            next_frame().await;
        }
    }
}
