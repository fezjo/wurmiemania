//! Headless match runner used to measure CPU opponents against each other.
//!
//! No display, no audio: whole seeded matches are played through
//! `Game::update` at a fixed 60 Hz and the results are tallied per player
//! kind. Rerun with `cargo run --release --bin ai_arena -- --help`.

use crate::sim::ai_smart::stats::{Observer, SideStats};
use crate::sim::settings::{CpuStyle, Personality, PlayerKind, PlayerSetup, Settings};
use crate::sim::{Game, InputSnapshot, MatchMode, Phase, MAX_PLAYERS};

const FRAME: f64 = 1.0 / 60.0;

#[derive(Debug, Clone)]
pub struct ArenaConfig {
    /// Rounds to play in total (rounded up to whole matches of 10).
    pub rounds: u32,
    pub seed: u32,
    pub challenger: PlayerKind,
    pub opponent: PlayerKind,
    /// Personality and difficulty when a side is [`PlayerKind::Cpu`].
    pub challenger_style: CpuStyle,
    pub opponent_style: CpuStyle,
    /// Challenger worms; the free-for-all has `per_side + opponents` worms
    /// (1 vs 1, 2 vs 2, 1 vs 3 ...).
    pub per_side: usize,
    pub opponents: usize,
    pub challenger_job: u8,
    pub opponent_job: u8,
    pub bonuses: bool,
    pub threads: usize,
    /// A round that lasts longer than this (game seconds) is called a draw
    /// and ends its match early.
    pub round_cap_s: f64,
    /// Constant game speed in px/s (one of the setup menu's choices).
    pub speed: u32,
}

impl Default for ArenaConfig {
    fn default() -> Self {
        Self {
            rounds: 300,
            seed: 1,
            challenger: PlayerKind::Cpu,
            opponent: PlayerKind::CpuIq10,
            challenger_style: CpuStyle::new(Personality::Balanced, CpuStyle::DEFAULT_DIFFICULTY),
            opponent_style: CpuStyle::new(Personality::Balanced, CpuStyle::DEFAULT_DIFFICULTY),
            per_side: 1,
            opponents: 1,
            challenger_job: 6,
            opponent_job: 6,
            bonuses: true,
            threads: 8,
            round_cap_s: 120.0,
            speed: 50,
        }
    }
}

#[derive(Debug, Clone, Default)]
pub struct ArenaReport {
    pub rounds: u32,
    pub challenger_wins: u32,
    pub opponent_wins: u32,
    pub draws: u32,
    /// Summed seconds each side's worms survived into the round.
    pub challenger_survival: f64,
    pub opponent_survival: f64,
    pub challenger_worms: u32,
    pub opponent_worms: u32,
    pub round_seconds: f64,
    /// Deaths of challenger and opponent worms by cause: border, own trail,
    /// another trail, a shot (a killer fireball within 40 px), unknown.
    pub challenger_deaths: [u32; 5],
    pub opponent_deaths: [u32; 5],
    /// Deaths by the search-family behaviour that made the last decision
    /// (roam, fill, duel); meaningless for other CPU families.
    pub challenger_state_deaths: [u32; 3],
    pub opponent_state_deaths: [u32; 3],
    /// Challenger share of the contested field (two-source flood fill on 4 px
    /// blocks) summed over rounds, and the number of rounds measured, at 8 s,
    /// 15 s and 25 s into a round.
    pub share_sum: [f64; 3],
    pub share_n: [u32; 3],
    /// Shots, weapon deaths, pickups and mana per side (challenger, opponent).
    pub stats: [SideStats; 2],
}

/// What lies just ahead of a worm's head: 0 border, 1 its own trail, 2
/// another trail, 3 a killer fireball close by, 4 nothing. Judged one frame
/// before a death, since the game resets the field when a round ends.
fn ahead_cause(game: &Game, i: usize) -> usize {
    use crate::sim::grid::EMPTY;
    let w = &game.worms[i];
    let own = i as u8;
    let (sin, cos) = w.heading.to_radians().sin_cos();
    if game
        .entities
        .killer_fireballs
        .iter()
        .any(|f| f.owner != i && (f.x - w.x).hypot(f.y - w.y) < 40.0)
    {
        return 3;
    }
    for d in 1..=5 {
        let (x, y) = (w.x + f64::from(d) * cos, w.y + f64::from(d) * sin);
        let (rx, ry) = (x.round_ties_even() as i32, y.round_ties_even() as i32);
        if !(1..=606).contains(&rx) || !(1..=406).contains(&ry) {
            return 0;
        }
        let other = [(rx, ry), (rx - 1, ry), (rx, ry - 1), (rx - 1, ry - 1)]
            .iter()
            .any(|&(cx, cy)| {
                let v = game.grid.get(cx, cy);
                v != EMPTY && v != own
            });
        if other {
            return 2;
        }
        let ahead = game.grid.get(
            (x - 1.0 + 3.0 * cos).round_ties_even() as i32,
            (y - 1.0 + 3.0 * sin).round_ties_even() as i32,
        );
        if ahead == own {
            return 1;
        }
    }
    4
}

/// Free area (in 4 px blocks, a block is free when all 16 cells are empty)
/// reachable from the head's block; the diagnostics of `AI_SEAL`.
fn region_blocks(grid: &crate::sim::grid::Grid, x: f64, y: f64) -> u32 {
    use crate::sim::grid::{EMPTY, GRID_H, GRID_W};
    let (bw, bh) = (GRID_W / 4, GRID_H / 4);
    let free = |bx: usize, by: usize| {
        (0..4).all(|dy| {
            (0..4).all(|dx| grid.get((bx * 4 + dx) as i32, (by * 4 + dy) as i32) == EMPTY)
        })
    };
    let start = (
        (x.max(0.0) as usize / 4).min(bw - 1),
        (y.max(0.0) as usize / 4).min(bh - 1),
    );
    let mut seen = vec![false; bw * bh];
    seen[start.1 * bw + start.0] = true;
    let mut stack = vec![start];
    let mut n = 0u32;
    while let Some((bx, by)) = stack.pop() {
        n += 1;
        for (nx, ny) in [
            (bx.wrapping_sub(1), by),
            (bx + 1, by),
            (bx, by.wrapping_sub(1)),
            (bx, by + 1),
        ] {
            if nx < bw && ny < bh && !seen[ny * bw + nx] && free(nx, ny) {
                seen[ny * bw + nx] = true;
                stack.push((nx, ny));
            }
        }
    }
    n
}

/// Centre of a block of the largest free region that does not contain
/// `(x, y)`: where an enemy of a sealed-in worm would be.
fn far_region_block(grid: &crate::sim::grid::Grid, x: f64, y: f64) -> Option<(f64, f64)> {
    use crate::sim::grid::{EMPTY, GRID_H, GRID_W};
    let (bw, bh) = (GRID_W / 4, GRID_H / 4);
    let free = |bx: usize, by: usize| {
        (0..4).all(|dy| {
            (0..4).all(|dx| grid.get((bx * 4 + dx) as i32, (by * 4 + dy) as i32) == EMPTY)
        })
    };
    let mine = (
        (x.max(0.0) as usize / 4).min(bw - 1),
        (y.max(0.0) as usize / 4).min(bh - 1),
    );
    let mut label = vec![0u32; bw * bh];
    let mut next = 1;
    for sy in 0..bh {
        for sx in 0..bw {
            if label[sy * bw + sx] != 0 || !free(sx, sy) {
                continue;
            }
            let id = next;
            next += 1;
            label[sy * bw + sx] = id;
            let mut stack = vec![(sx, sy)];
            while let Some((bx, by)) = stack.pop() {
                for (nx, ny) in [
                    (bx.wrapping_sub(1), by),
                    (bx + 1, by),
                    (bx, by.wrapping_sub(1)),
                    (bx, by + 1),
                ] {
                    if nx < bw && ny < bh && label[ny * bw + nx] == 0 && free(nx, ny) {
                        label[ny * bw + nx] = id;
                        stack.push((nx, ny));
                    }
                }
            }
        }
    }
    let mut sizes = vec![0usize; next as usize];
    let mut firsts = vec![None; next as usize];
    for by in 0..bh {
        for bx in 0..bw {
            let l = label[by * bw + bx] as usize;
            if l != 0 {
                sizes[l] += 1;
                firsts[l].get_or_insert((bx, by));
            }
        }
    }
    let skip = label[mine.1 * bw + mine.0] as usize;
    (1..next as usize)
        .filter(|&l| l != skip)
        .max_by_key(|&l| sizes[l])
        .and_then(|l| firsts[l])
        .map(|(bx, by)| (bx as f64 * 4.0 + 2.0, by as f64 * 4.0 + 2.0))
}

/// `AI_SEAL_SAVE=dir`: store the raster and the worm of a freshly sealed
/// challenger, a real pocket for `pocket_files`.
fn save_pocket(dir: &std::path::Path, game: &Game, i: usize) {
    use std::sync::atomic::{AtomicU32, Ordering};
    static COUNTER: AtomicU32 = AtomicU32::new(0);
    let w = &game.worms[i];
    let mut bytes = Vec::with_capacity(33 + game.grid.cells().len());
    bytes.push(i as u8);
    for v in [w.x, w.y, w.heading, w.speed] {
        bytes.extend_from_slice(&v.to_le_bytes());
    }
    bytes.extend_from_slice(game.grid.cells());
    let _ = std::fs::create_dir_all(dir);
    let k = COUNTER.fetch_add(1, Ordering::Relaxed);
    let _ = std::fs::write(
        dir.join(format!("pocket_{}_{k:03}.bin", std::process::id())),
        bytes,
    );
}

/// Replay saved pockets (see `save_pocket`) with a lone worm of `kind` and
/// report `(name, seconds lived, seconds a perfect 4 px lane fill would last)`.
pub fn pocket_files(
    kind: PlayerKind,
    job: Option<u8>,
    dir: &std::path::Path,
    cap_s: f64,
) -> Vec<(String, f64, f64)> {
    let mut names: Vec<_> = std::fs::read_dir(dir)
        .map(|d| d.filter_map(|e| e.ok()).map(|e| e.path()).collect())
        .unwrap_or_default();
    names.sort();
    let threads = 8usize;
    let chunk = names.len().div_ceil(threads).max(1);
    let mut out: Vec<(String, f64, f64)> = Vec::new();
    std::thread::scope(|sc| {
        let handles: Vec<_> = names
            .chunks(chunk)
            .map(|part| {
                sc.spawn(move || {
                    part.iter()
                        .filter_map(|p| match job {
                            Some(job) => replay_pocket_game(kind, job, p, cap_s),
                            None => replay_pocket(kind, p, cap_s),
                        })
                        .collect::<Vec<_>>()
                })
            })
            .collect();
        for h in handles {
            out.extend(h.join().unwrap());
        }
    });
    out
}

/// A saved pocket played inside a real [`Game`] with a lone worm of `kind` and
/// job `job`, so its ability (a fireball that digs out of a trail, ...) works.
fn replay_pocket_game(
    kind: PlayerKind,
    job: u8,
    path: &std::path::Path,
    cap_s: f64,
) -> Option<(String, f64, f64)> {
    let bytes = std::fs::read(path).ok()?;
    if bytes.len() < 33 + crate::sim::grid::GRID_LEN {
        return None;
    }
    let f = |o: usize| f64::from_le_bytes(bytes[o..o + 8].try_into().unwrap());
    let (index, x, y, heading, speed) = (bytes[0] as usize, f(1), f(9), f(17), f(25));
    let mut saved = crate::sim::grid::Grid::new();
    saved
        .cells_mut()
        .copy_from_slice(&bytes[33..33 + crate::sim::grid::GRID_LEN]);
    let blocks = region_blocks(&saved, x, y);
    let t = play_pocket(kind, job, &saved, (index, x, y, heading, speed), cap_s);
    let cap = f64::from(blocks) * 16.0 / 4.0 / speed.max(1.0);
    Some((path.file_name()?.to_string_lossy().into_owned(), t, cap))
}

/// Play a lone worm (`pose` = slot, x, y, heading, speed) on `saved` inside a
/// real game until it dies or `cap_s` seconds pass; the seconds it lived. A
/// second worm without a firing job, in the biggest other region, keeps the
/// round going (and is revived when it dies).
pub fn play_pocket(
    kind: PlayerKind,
    job: u8,
    saved: &crate::sim::grid::Grid,
    pose: (usize, f64, f64, f64, f64),
    cap_s: f64,
) -> f64 {
    let (index, x, y, heading, speed) = pose;
    let mut settings = Settings::default();
    settings.bonuses = false;
    settings.constant_speed = true;
    settings.constant_speed_index = crate::sim::settings::SPEED_OPTIONS
        .iter()
        .position(|&s| s == speed as u32)
        .unwrap_or(2) as u8;
    for p in settings.players.iter_mut() {
        p.kind = PlayerKind::Off;
    }
    settings.players[index] = PlayerSetup::new(kind, job, 0, 0, 0, 1);
    let dummy = (index + 1) % MAX_PLAYERS;
    settings.players[dummy] = PlayerSetup::new(PlayerKind::Cpu, 19, 0, 0, 0, 2);
    let mut game = Game::with_seed(settings, 1);
    game.start_match(MatchMode::Deathmatch);
    let input = InputSnapshot::default();
    for _ in 0..2000 {
        if matches!(game.phase, Phase::Playing) {
            break;
        }
        game.update(FRAME, &input);
    }
    game.grid.cells_mut().copy_from_slice(saved.cells());
    let mut worm = game.worms[index].clone();
    worm.spawn(&mut game.grid, x, y, heading);
    worm.speed = speed;
    game.worms[index] = worm;
    let (dx, dy) = far_region_block(saved, x, y).unwrap_or((4.0, 4.0));
    let mut other = game.worms[dummy].clone();
    other.spawn(&mut game.grid, dx, dy, 0.0);
    game.worms[dummy] = other;
    let t0 = game.game_time;
    let mut t = 0.0;
    while t < cap_s {
        game.update(FRAME, &input);
        t = game.game_time - t0;
        if std::env::var_os("POCKET_DEBUG").is_some() && !game.worms[index].alive {
            let w = &game.worms[index];
            eprintln!(
                "pocket worm died at ({:.1},{:.1}) hd {:.0} t {t:.2} phase {:?}",
                w.x, w.y, w.heading, game.phase
            );
        }
        if !matches!(game.phase, Phase::Playing) {
            // The round ended. If the other worm died, play on: revive it.
            match game.last_result.as_ref() {
                Some(r) if r.winner == Some(index) => {
                    game.phase = Phase::Playing;
                    game.remaining_games = 10;
                    let mut other = game.worms[dummy].clone();
                    other.active = true;
                    other.alive = true;
                    other.spawn(&mut game.grid, dx, dy, 0.0);
                    game.worms[dummy] = other;
                }
                _ => {
                    if std::env::var_os("POCKET_DEBUG").is_some() {
                        eprintln!("round ended at t {t:.2}: result {:?}; worms ({:.0},{:.0}) ({:.0},{:.0})", game.last_result, game.worms[index].x, game.worms[index].y, game.worms[dummy].x, game.worms[dummy].y);
                    }
                    break;
                }
            }
        }
    }
    t
}

/// One saved pocket with a lone worm: `(name, seconds lived, perfect-fill seconds)`.
/// `AI_VIDEO=file.mp4` records the replay (use a directory with one pocket).
fn replay_pocket(
    kind: PlayerKind,
    path: &std::path::Path,
    cap_s: f64,
) -> Option<(String, f64, f64)> {
    use crate::sim::ai::{self, AiWorld};
    use crate::sim::bonus::BonusSlot;
    use crate::sim::entities::Entities;
    use crate::sim::grid::Grid;
    use crate::sim::rng::DelphiRng;
    use crate::sim::worm::physics_dt;

    let bytes = std::fs::read(path).ok()?;
    if bytes.len() < 33 + crate::sim::grid::GRID_LEN {
        return None;
    }
    let f = |o: usize| f64::from_le_bytes(bytes[o..o + 8].try_into().unwrap());
    let (index, x, y, heading, speed) = (bytes[0] as usize, f(1), f(9), f(17), f(25));
    let mut grid = Grid::new();
    grid.cells_mut()
        .copy_from_slice(&bytes[33..33 + crate::sim::grid::GRID_LEN]);
    let blocks = region_blocks(&grid, x, y);
    let setup = PlayerSetup::new(kind, 0, 0, 0, 0, 1);
    let mut worm = crate::sim::worm::Worm::from_setup(index, &setup, 0x00ff00);
    worm.spawn(&mut grid, x, y, heading);
    worm.speed = speed;
    let mut rng = DelphiRng::new(1);
    ai::init_iq0_timers(&mut worm, 0.0, &mut rng);
    let mut plan_brains = crate::sim::ai_plan::PlanBrains::default();
    let ents = Entities::new();
    let bonuses: Vec<BonusSlot> = Vec::new();
    let mut video = std::env::var_os("AI_VIDEO").and_then(|f| {
        std::process::Command::new("ffmpeg")
            .args([
                "-y",
                "-loglevel",
                "error",
                "-f",
                "rawvideo",
                "-pix_fmt",
                "rgb24",
                "-s",
                "608x408",
                "-r",
                "30",
                "-i",
                "-",
            ])
            .args([
                "-vf",
                "scale=1216:816:flags=neighbor",
                "-pix_fmt",
                "yuv420p",
            ])
            .arg(f)
            .stdin(std::process::Stdio::piped())
            .spawn()
            .ok()
    });
    let (mut t, mut frame_no) = (0.0, 0u32);
    while worm.alive && t < cap_s {
        let snapshot = [worm.clone()];
        let world = AiWorld {
            grid: &grid,
            worms: &snapshot,
            entities: &ents,
            bonuses: &bonuses,
            team_mode: false,
            scale: speed,
        };
        if kind.is_plan() {
            crate::sim::ai_plan::update(&mut plan_brains, &mut worm, &world, t);
        } else {
            ai::update_cpu(&mut worm, &world, t, &mut rng);
        }
        worm.update(&mut grid, physics_dt(FRAME));
        t += FRAME;
        frame_no += 1;
        if frame_no % 4 == 0 {
            if let Some(stdin) = video.as_mut().and_then(|c| c.stdin.as_mut()) {
                use std::io::Write;
                let _ = stdin.write_all(&video_frame(&grid, index, worm.x, worm.y));
            }
        }
    }
    if let Some(mut child) = video.take() {
        drop(child.stdin.take());
        let _ = child.wait();
    }
    let cap = f64::from(blocks) * 16.0 / 4.0 / speed.max(1.0);
    Some((path.file_name()?.to_string_lossy().into_owned(), t, cap))
}

/// RGB frame of the raster: own trail green, others grey, the head white.
fn video_frame(grid: &crate::sim::grid::Grid, own: usize, hx: f64, hy: f64) -> Vec<u8> {
    use crate::sim::grid::{EMPTY, GRID_LEN, GRID_W};
    let mut rgb = Vec::with_capacity(GRID_LEN * 3);
    for &c in grid.cells() {
        rgb.extend_from_slice(&if c == EMPTY {
            [10, 10, 14]
        } else if c as usize == own {
            [60, 200, 90]
        } else {
            [150, 150, 160]
        });
    }
    for dy in -2..=2 {
        for dx in -2..=2 {
            let (x, y) = (hx as i32 + dx, hy as i32 + dy);
            if (0..GRID_W as i32).contains(&x) && (0..(GRID_LEN / GRID_W) as i32).contains(&y) {
                let o = (y as usize * GRID_W + x as usize) * 3;
                rgb[o..o + 3].copy_from_slice(&[255, 255, 255]);
            }
        }
    }
    rgb
}

/// Half-resolution RGB frame of a whole round: challenger trails green,
/// the others red, heads white.
fn round_frame(game: &Game, is_challenger: &[bool; MAX_PLAYERS], n: usize) -> Vec<u8> {
    use crate::sim::grid::{EMPTY, GRID_H, GRID_W};
    let (w, h) = (GRID_W / 2, GRID_H / 2);
    let mut rgb = vec![0u8; w * h * 3];
    let cells = game.grid.cells();
    for y in 0..h {
        for x in 0..w {
            let mut c = EMPTY;
            for (dx, dy) in [(0, 0), (1, 0), (0, 1), (1, 1)] {
                let v = cells[(y * 2 + dy) * GRID_W + x * 2 + dx];
                if v != EMPTY {
                    c = v;
                }
            }
            let px = if c == EMPTY {
                [10, 10, 14]
            } else if is_challenger.get(c as usize).copied().unwrap_or(false) {
                [60, 200, 90]
            } else {
                [220, 70, 70]
            };
            rgb[(y * w + x) * 3..(y * w + x) * 3 + 3].copy_from_slice(&px);
        }
    }
    for wm in game.worms.iter().take(n).filter(|wm| wm.active && wm.alive) {
        for dy in -1..=1 {
            for dx in -1..=1 {
                let (x, y) = (wm.x as i32 / 2 + dx, wm.y as i32 / 2 + dy);
                if (0..w as i32).contains(&x) && (0..h as i32).contains(&y) {
                    let o = (y as usize * w + x as usize) * 3;
                    rgb[o..o + 3].copy_from_slice(&[255, 255, 255]);
                }
            }
        }
    }
    // Projectiles and area effects, so a death by shot is visible.
    let mut mark = |x: f64, y: f64, r: i32, col: [u8; 3]| {
        for dy in -r..=r {
            for dx in -r..=r {
                let (px, py) = (x as i32 / 2 + dx, y as i32 / 2 + dy);
                if (0..w as i32).contains(&px) && (0..h as i32).contains(&py) {
                    let o = (py as usize * w + px as usize) * 3;
                    rgb[o..o + 3].copy_from_slice(&col);
                }
            }
        }
    };
    let en = &game.entities;
    for f in &en.killer_fireballs {
        mark(f.x, f.y, 3, [255, 140, 0]);
    }
    for f in &en.fireballs {
        mark(f.x, f.y, 2, [255, 200, 0]);
    }
    for b in &en.bullets {
        mark(b.x, b.y, 1, [255, 255, 0]);
    }
    for r in &en.rockets {
        mark(r.x, r.y, 2, [255, 0, 255]);
    }
    for l in &en.lasers {
        for b in &l.beams {
            mark(b.x, b.y, 2, [0, 220, 255]);
        }
    }
    for a in &en.atomics {
        mark(a.x, a.y, 5, [255, 0, 255]);
    }
    for b in &en.bombs {
        mark(b.x, b.y, 3, [255, 80, 80]);
    }
    for v in &en.viruses {
        mark(v.x, v.y, 0, [200, 255, 0]);
    }
    rgb
}

fn write_round_video(dir: &std::path::Path, frames: &[Vec<u8>], label: &str) {
    use std::io::Write;
    use std::sync::atomic::{AtomicU32, Ordering};
    static COUNTER: AtomicU32 = AtomicU32::new(0);
    let k = COUNTER.fetch_add(1, Ordering::Relaxed);
    let max: u32 = std::env::var("AI_VIDEO_MAX")
        .ok()
        .and_then(|v| v.parse().ok())
        .unwrap_or(6);
    if k >= max || frames.is_empty() {
        return;
    }
    let _ = std::fs::create_dir_all(dir);
    let file = dir.join(format!("round_{label}.mp4"));
    let child = std::process::Command::new("ffmpeg")
        .args([
            "-y",
            "-loglevel",
            "error",
            "-f",
            "rawvideo",
            "-pix_fmt",
            "rgb24",
            "-s",
            "304x204",
            "-r",
            "30",
            "-i",
            "-",
        ])
        .args(["-vf", "scale=912:612:flags=neighbor", "-pix_fmt", "yuv420p"])
        .arg(file)
        .stdin(std::process::Stdio::piped())
        .spawn();
    if let Ok(mut child) = child {
        if let Some(stdin) = child.stdin.as_mut() {
            for f in frames {
                let _ = stdin.write_all(f);
            }
        }
        drop(child.stdin.take());
        let _ = child.wait();
    }
}

/// Challenger share of the cells reached first (two-source flood fill on 4 px
/// blocks, simultaneous layers); `None` unless both sides have a live worm.
fn field_share(game: &Game, is_challenger: &[bool; MAX_PLAYERS], n: usize) -> Option<f64> {
    use crate::sim::grid::{EMPTY, GRID_H, GRID_W};
    let (bw, bh) = (GRID_W / 4, GRID_H / 4);
    let free = |bx: usize, by: usize| {
        (0..4).all(|dy| {
            (0..4).all(|dx| game.grid.get((bx * 4 + dx) as i32, (by * 4 + dy) as i32) == EMPTY)
        })
    };
    let mut owner = vec![0u8; bw * bh]; // 0 free-unseen, 1 challenger, 2 opponent
    let mut frontier: Vec<(usize, usize, u8)> = Vec::new();
    for i in 0..n {
        let w = &game.worms[i];
        if !(w.active && w.alive) {
            continue;
        }
        let side = if is_challenger[i] { 1u8 } else { 2u8 };
        let b = (
            (w.x.max(0.0) as usize / 4).min(bw - 1),
            (w.y.max(0.0) as usize / 4).min(bh - 1),
        );
        if owner[b.1 * bw + b.0] == 0 {
            owner[b.1 * bw + b.0] = side;
            frontier.push((b.0, b.1, side));
        }
    }
    if !frontier.iter().any(|f| f.2 == 1) || !frontier.iter().any(|f| f.2 == 2) {
        return None;
    }
    let (mut mine, mut theirs) = (0u32, 0u32);
    while !frontier.is_empty() {
        let mut next = Vec::new();
        for &(bx, by, side) in &frontier {
            if side == 1 {
                mine += 1;
            } else {
                theirs += 1;
            }
            for (nx, ny) in [
                (bx.wrapping_sub(1), by),
                (bx + 1, by),
                (bx, by.wrapping_sub(1)),
                (bx, by + 1),
            ] {
                if nx < bw && ny < bh && owner[ny * bw + nx] == 0 && free(nx, ny) {
                    owner[ny * bw + nx] = side;
                    next.push((nx, ny, side));
                }
            }
        }
        frontier = next;
    }
    Some(f64::from(mine) / f64::from((mine + theirs).max(1)))
}

fn dump_raster(grid: &crate::sim::grid::Grid, heads: &[(f64, f64)], who: usize, t: f64) {
    use crate::sim::grid::EMPTY;
    eprintln!("--- worm {who} died at {t:.1} s ---");
    for by in 0..51 {
        let mut line = String::new();
        for bx in 0..76 {
            let mut ch = '.';
            'cell: for dy in 0..8 {
                for dx in 0..8 {
                    let v = grid.get((bx * 8 + dx) as i32, (by * 8 + dy) as i32);
                    if v != EMPTY {
                        ch = if v as usize == who { '#' } else { 'o' };
                        break 'cell;
                    }
                }
            }
            for (k, &(hx, hy)) in heads.iter().enumerate() {
                if (hx / 8.0) as usize == bx && (hy / 8.0) as usize == by {
                    ch = if k == who { '@' } else { 'X' };
                }
            }
            line.push(ch);
        }
        eprintln!("{line}");
    }
}

impl ArenaReport {
    fn merge(&mut self, o: &ArenaReport) {
        self.rounds += o.rounds;
        self.challenger_wins += o.challenger_wins;
        self.opponent_wins += o.opponent_wins;
        self.draws += o.draws;
        self.challenger_survival += o.challenger_survival;
        self.opponent_survival += o.opponent_survival;
        self.challenger_worms += o.challenger_worms;
        self.opponent_worms += o.opponent_worms;
        self.round_seconds += o.round_seconds;
        for k in 0..5 {
            self.challenger_deaths[k] += o.challenger_deaths[k];
            self.opponent_deaths[k] += o.opponent_deaths[k];
        }
        for k in 0..3 {
            self.share_sum[k] += o.share_sum[k];
            self.share_n[k] += o.share_n[k];
            self.challenger_state_deaths[k] += o.challenger_state_deaths[k];
            self.opponent_state_deaths[k] += o.opponent_state_deaths[k];
        }
        for k in 0..2 {
            self.stats[k].merge(&o.stats[k]);
        }
    }

    /// Challenger wins over decided rounds and a 95% normal interval.
    pub fn decided_win_rate(&self) -> (f64, f64) {
        let n = f64::from(self.challenger_wins + self.opponent_wins);
        if n == 0.0 {
            return (0.5, 0.0);
        }
        let p = f64::from(self.challenger_wins) / n;
        (p, 1.96 * (p * (1.0 - p) / n).sqrt())
    }

    pub fn summary(&self, cfg: &ArenaConfig) -> String {
        let r = f64::from(self.rounds.max(1));
        let (p, ci) = self.decided_win_rate();
        format!(
            "{:?} vs {:?} ({} v {}, jobs {} / {}, bonuses {}): {} rounds\n  \
             challenger wins {} ({:.1}%), opponent wins {} ({:.1}%), draws {} ({:.1}%)\n  \
             challenger win rate over decided rounds {:.1}% +- {:.1}%\n  \
             mean survival: challenger {:.1} s, opponent {:.1} s; mean round {:.1} s\n  \
             deaths [border, own, other trail, shot, unknown]: challenger {:?}, opponent {:?}\n  \
             deaths by behaviour [roam, fill, duel]: challenger {:?}, opponent {:?}\n  \
             challenger field share at 8 / 15 / 25 s: {:.1}% / {:.1}% / {:.1}%\n{}\n{}",
            cfg.challenger,
            cfg.opponent,
            cfg.per_side,
            cfg.opponents,
            cfg.challenger_job,
            cfg.opponent_job,
            cfg.bonuses,
            self.rounds,
            self.challenger_wins,
            100.0 * f64::from(self.challenger_wins) / r,
            self.opponent_wins,
            100.0 * f64::from(self.opponent_wins) / r,
            self.draws,
            100.0 * f64::from(self.draws) / r,
            100.0 * p,
            100.0 * ci,
            self.challenger_survival / f64::from(self.challenger_worms.max(1)),
            self.opponent_survival / f64::from(self.opponent_worms.max(1)),
            self.round_seconds / r,
            self.challenger_deaths,
            self.opponent_deaths,
            self.challenger_state_deaths,
            self.opponent_state_deaths,
            100.0 * self.share_sum[0] / f64::from(self.share_n[0].max(1)),
            100.0 * self.share_sum[1] / f64::from(self.share_n[1].max(1)),
            100.0 * self.share_sum[2] / f64::from(self.share_n[2].max(1)),
            self.stats[0].lines("challenger", r, f64::from(self.challenger_worms)),
            self.stats[1].lines("opponent  ", r, f64::from(self.opponent_worms)),
        )
    }
}

const ROUNDS_PER_MATCH: u32 = 10;

/// Play one match of [`ROUNDS_PER_MATCH`] rounds. `index` picks the seed and
/// swaps which slots the two sides use.
pub fn play_match(cfg: &ArenaConfig, index: u32) -> ArenaReport {
    let mut settings = Settings::default();
    settings.bonuses = cfg.bonuses;
    settings.start_position = 3;
    settings.constant_speed = true;
    settings.constant_speed_index = crate::sim::settings::SPEED_OPTIONS
        .iter()
        .position(|&s| s == cfg.speed)
        .unwrap_or(2) as u8;
    settings.game_count_index = 1; // 10 rounds
    for p in settings.players.iter_mut() {
        p.kind = PlayerKind::Off;
    }
    let n = cfg.per_side + cfg.opponents;
    assert!(n <= MAX_PLAYERS);
    // Alternate which side takes the even slots from match to match.
    let flip = index % 2 == 1;
    let mut is_challenger = [false; MAX_PLAYERS];
    for slot in 0..n {
        // Spread the challengers evenly over the slots; odd matches mirror the
        // seating.
        let k = if flip { n - 1 - slot } else { slot };
        let challenger = (k + 1) * cfg.per_side / n > k * cfg.per_side / n;
        is_challenger[slot] = challenger;
        let (kind, job, style) = if challenger {
            (cfg.challenger, cfg.challenger_job, cfg.challenger_style)
        } else {
            (cfg.opponent, cfg.opponent_job, cfg.opponent_style)
        };
        let mut setup = PlayerSetup::new(kind, job, 0, 0, 0, slot as u8 + 1);
        if kind == PlayerKind::Cpu {
            setup.set_cpu_style(style);
        }
        settings.players[slot] = setup;
    }

    let mut game = Game::with_seed(settings, cfg.seed.wrapping_add(index.wrapping_mul(7919)));
    game.start_match(MatchMode::Deathmatch);
    let input = InputSnapshot::default();
    let mut report = ArenaReport::default();

    let mut alive_prev = [false; MAX_PLAYERS];
    let mut play_start = 0.0;
    let mut round_died: Vec<(usize, f64)> = Vec::new();
    let mut prev_phase = game.phase;
    let mut forced_draw = false;
    let mut cause_prev = [4usize; MAX_PLAYERS];
    let mut state_prev = [0usize; MAX_PLAYERS];
    // `AI_ROUND_VIDEO=dir`: keep the first rounds in which a challenger died
    // while filling as half-resolution videos (challenger green, others red).
    let video_dir = std::env::var_os("AI_ROUND_VIDEO");
    let mut rframes: Vec<Vec<u8>> = Vec::new();
    let mut lost_fill = false;
    let mut sim_frame = 0u32;
    let mut shared = [false; 3];
    let mut round_no = 0u32;
    // `AI_SEAL=1`: when a challenger first fills (is sealed in), record its
    // region and the biggest enemy region; print both at its death.
    let seal_diag = std::env::var_os("AI_SEAL").is_some();
    let mut sealed_at: [Option<(f64, u32, u32)>; MAX_PLAYERS] = [None; MAX_PLAYERS];
    let mut sealed_first: [Option<(f64, u32, u32)>; MAX_PLAYERS] = [None; MAX_PLAYERS];
    // `AI_DUMP=1`: print the raster before every challenger own-trail death.
    let dump = std::env::var_os("AI_DUMP").is_some();
    let mut last_grid = game.grid.clone();
    let mut last_heads: Vec<(f64, f64)> = Vec::new();
    let mut last_dbg = [[0.0f64; 5]; MAX_PLAYERS];
    let mut observer = Observer::new(&is_challenger, n);
    loop {
        if dump {
            last_grid = game.grid.clone();
            last_heads = (0..n).map(|i| (game.worms[i].x, game.worms[i].y)).collect();
            for (i, d) in last_dbg.iter_mut().enumerate().take(n) {
                *d = game.plan_debug(i);
            }
        }
        for (i, c) in cause_prev.iter_mut().enumerate().take(n) {
            if game.worms[i].active && game.worms[i].alive {
                *c = ahead_cause(&game, i);
                state_prev[i] = game.plan_behaviour(i);
                if seal_diag && is_challenger[i] && state_prev[i] != 1 {
                    // Left (or never entered) fill: a later seal is a new one.
                    sealed_first[i] = None;
                    sealed_at[i] = None;
                }
                if seal_diag
                    && is_challenger[i]
                    && state_prev[i] == 1
                    && (game.game_time - play_start) > 0.5
                    && sealed_at[i].is_none_or(|(t, _, _)| game.game_time - play_start - t >= 0.5)
                {
                    let mine = region_blocks(&game.grid, game.worms[i].x, game.worms[i].y);
                    let theirs = (0..n)
                        .filter(|&j| j != i && is_challenger[j] != is_challenger[i])
                        .filter(|&j| game.worms[j].active && game.worms[j].alive)
                        .map(|j| region_blocks(&game.grid, game.worms[j].x, game.worms[j].y))
                        .max()
                        .unwrap_or(0);
                    sealed_at[i] = Some((game.game_time - play_start, mine, theirs));
                    if sealed_first[i].is_none() {
                        if let Some(dir) = std::env::var_os("AI_SEAL_SAVE") {
                            if mine < 4000 && theirs > 3 * mine {
                                save_pocket(std::path::Path::new(&dir), &game, i);
                            }
                        }
                        sealed_first[i] = sealed_at[i];
                    }
                }
            }
        }
        let observing = matches!(game.phase, Phase::Playing);
        if observing {
            observer.before(&game);
        }
        game.update(FRAME, &input);
        let phase = game.phase;
        let in_round = matches!(phase, Phase::Playing);
        if observing && in_round {
            observer.after(&game);
        }
        if in_round {
            let t = game.game_time - play_start;
            for (k, at) in [8.0, 15.0, 25.0].into_iter().enumerate() {
                if !shared[k] && t >= at {
                    shared[k] = true;
                    if let Some(share) = field_share(&game, &is_challenger, n) {
                        report.share_sum[k] += share;
                        report.share_n[k] += 1;
                    }
                }
            }
        }
        if in_round && !matches!(prev_phase, Phase::Playing) {
            play_start = game.game_time;
            round_died.clear();
            rframes.clear();
            lost_fill = false;
            shared = [false; 3];
            round_no += 1;
            sealed_at = [None; MAX_PLAYERS];
            sealed_first = [None; MAX_PLAYERS];
            for (i, a) in alive_prev.iter_mut().enumerate() {
                *a = game.worms[i].active && game.worms[i].alive;
            }
        }
        if in_round && !forced_draw && game.game_time - play_start > cfg.round_cap_s {
            // Too long: end the round as a draw through the normal path.
            forced_draw = true;
            for w in game.worms.iter_mut() {
                w.die();
            }
        }
        if video_dir.is_some() && in_round {
            sim_frame += 1;
            if sim_frame % 4 == 0 {
                rframes.push(round_frame(&game, &is_challenger, n));
            }
        }
        let ended = matches!(phase, Phase::RoundOver | Phase::MatchOver)
            && matches!(prev_phase, Phase::Playing);
        let final_winner = game.last_result.as_ref().and_then(|r| r.winner);
        if in_round || matches!(prev_phase, Phase::Playing) {
            for i in 0..n {
                // The game resets the field on the frame a round ends, so the
                // last deaths are read off the winner instead.
                let alive = if ended {
                    final_winner == Some(i)
                } else {
                    game.worms[i].active && game.worms[i].alive
                };
                if alive_prev[i] && !alive {
                    round_died.push((i, game.game_time - play_start));
                    if !forced_draw {
                        observer.death(i);
                        if seal_diag && is_challenger[i] {
                            let t = game.game_time - play_start;
                            let sp = crate::sim::ai_smart::move_speed(&game.worms[i]);
                            let (ts, mine, theirs) = sealed_at[i].unwrap_or((f64::NAN, 0, 0));
                            // seconds a perfect 4 px lane fill of `mine` blocks lasts
                            let cap = f64::from(mine) * 16.0 / 4.0 / sp.max(1.0);
                            let (t1, m1, e1) = sealed_first[i].unwrap_or((f64::NAN, 0, 0));
                            let cap1 = f64::from(m1) * 16.0 / 4.0 / sp.max(1.0);
                            eprintln!(
                                "SEAL state={} t_death={:.1} first[t={:.1} mine={} theirs={} cap_s={:.1}] last[t={:.1} mine={} theirs={}] lived_after_first={:.1} cap_last={:.1}",
                                state_prev[i], t, t1, m1, e1, cap1, ts, mine, theirs, t - t1, cap
                            );
                        }
                        if dump && is_challenger[i] {
                            if std::env::var_os("AI_DUMP_MAP").is_some() && cause_prev[i] == 1 {
                                dump_raster(
                                    &last_grid,
                                    &last_heads,
                                    i,
                                    game.game_time - play_start,
                                );
                            }
                            eprintln!(
                                "death cause {} at {:.1} s, last decision [mode, mine, theirs, path px, duel value]: {:?}",
                                cause_prev[i],
                                game.game_time - play_start,
                                last_dbg[i]
                            );
                        }
                        if is_challenger[i] {
                            report.challenger_deaths[cause_prev[i]] += 1;
                            lost_fill |= state_prev[i] == 1;
                            report.challenger_state_deaths[state_prev[i]] += 1;
                        } else {
                            report.opponent_deaths[cause_prev[i]] += 1;
                            report.opponent_state_deaths[state_prev[i]] += 1;
                        }
                    }
                }
                alive_prev[i] = alive;
            }
        }
        if ended {
            if let (Some(dir), true) = (
                video_dir.as_ref(),
                lost_fill || std::env::var_os("AI_VIDEO_ALL").is_some(),
            ) {
                write_round_video(
                    std::path::Path::new(dir),
                    &rframes,
                    &format!("m{index}r{round_no}"),
                );
            }
            let length = game.game_time - play_start;
            report.rounds += 1;
            report.round_seconds += length;
            // Everyone who never died survived to the end of the round.
            for i in 0..n {
                let t = round_died
                    .iter()
                    .find(|(d, _)| *d == i)
                    .map_or(length, |&(_, t)| t);
                if is_challenger[i] {
                    report.challenger_survival += t;
                    report.challenger_worms += 1;
                } else {
                    report.opponent_survival += t;
                    report.opponent_worms += 1;
                }
            }
            let winner = if forced_draw {
                None
            } else {
                game.last_result.as_ref().and_then(|r| r.winner)
            };
            match winner {
                Some(w) if is_challenger[w] => report.challenger_wins += 1,
                Some(_) => report.opponent_wins += 1,
                None => report.draws += 1,
            }
            forced_draw = false;
        }
        prev_phase = phase;
        if phase == Phase::MatchOver {
            break;
        }
    }
    report.stats = observer.sides;
    report
}

/// Play `cfg.rounds` rounds, matches spread over `cfg.threads` threads. The
/// result does not depend on the thread count.
pub fn run(cfg: &ArenaConfig) -> ArenaReport {
    let matches = cfg.rounds.div_ceil(ROUNDS_PER_MATCH);
    let threads = cfg.threads.clamp(1, matches.max(1) as usize);
    let mut parts: Vec<ArenaReport> = vec![ArenaReport::default(); matches as usize];
    std::thread::scope(|scope| {
        let chunk = (matches as usize).div_ceil(threads);
        for (c, slice) in parts.chunks_mut(chunk).enumerate() {
            scope.spawn(move || {
                for (k, part) in slice.iter_mut().enumerate() {
                    *part = play_match(cfg, (c * chunk + k) as u32);
                }
            });
        }
    });
    let mut total = ArenaReport::default();
    for p in &parts {
        total.merge(p);
    }
    total
}

/// How a lone worm fares: nobody else can kill it, so every death is its own
/// crash into a wall or into its own trail.
#[derive(Debug, Clone, Default)]
pub struct SoloReport {
    pub rounds: u32,
    pub deaths: u32,
    /// Mean seconds survived, capped at `cap_s`.
    pub mean_survival: f64,
}

impl SoloReport {
    pub fn summary(&self, kind: PlayerKind, cap_s: f64) -> String {
        format!(
            "{kind:?} alone: {} rounds, {:.1} s mean survival (cap {cap_s} s), {:.1} self-kills per 100 rounds",
            self.rounds,
            self.mean_survival,
            100.0 * f64::from(self.deaths) / f64::from(self.rounds.max(1)),
        )
    }
}

/// Run `rounds` solo rounds of one CPU kind on an empty field.
pub fn solo(
    kind: PlayerKind,
    job: u8,
    rounds: u32,
    seed: u32,
    speed: f64,
    cap_s: f64,
) -> SoloReport {
    let threads = 16usize.min(rounds.max(1) as usize);
    let per = (rounds as usize).div_ceil(threads) as u32;
    let mut parts = vec![(0u32, 0.0f64); threads];
    std::thread::scope(|scope| {
        for (c, part) in parts.iter_mut().enumerate() {
            scope.spawn(move || {
                let from = c as u32 * per;
                let to = (from + per).min(rounds);
                *part = solo_range(kind, job, from..to, seed, speed, cap_s);
            });
        }
    });
    let deaths: u32 = parts.iter().map(|p| p.0).sum();
    let total: f64 = parts.iter().map(|p| p.1).sum();
    SoloReport {
        rounds,
        deaths,
        mean_survival: total / f64::from(rounds.max(1)),
    }
}

/// Returns `(deaths, summed survival seconds)` for the given rounds.
fn solo_range(
    kind: PlayerKind,
    job: u8,
    rounds: std::ops::Range<u32>,
    seed: u32,
    speed: f64,
    cap_s: f64,
) -> (u32, f64) {
    use crate::sim::ai::{self, AiWorld};
    use crate::sim::bonus::BonusSlot;
    use crate::sim::entities::Entities;
    use crate::sim::grid::Grid;
    use crate::sim::rng::DelphiRng;
    use crate::sim::worm::physics_dt;

    let (mut deaths, mut total) = (0u32, 0.0f64);
    let ents = Entities::new();
    let bonuses: Vec<BonusSlot> = Vec::new();
    for round in rounds {
        let mut rng = DelphiRng::new(seed.wrapping_add(round.wrapping_mul(7919)));
        let mut grid = Grid::new();
        let setup = PlayerSetup::new(kind, job, 0, 0, 0, 1);
        let mut worm = crate::sim::worm::Worm::from_setup(0, &setup, 0x00ff00);
        let (x, y) = (60.0 + rng.range(480) as f64, 60.0 + rng.range(290) as f64);
        worm.spawn(&mut grid, x, y, rng.range(360) as f64);
        worm.speed = speed;
        ai::init_iq0_timers(&mut worm, 0.0, &mut rng);
        let mut plan_brains = crate::sim::ai_plan::PlanBrains::default();
        let mut t = 0.0;
        while worm.alive && t < cap_s {
            let snapshot = [worm.clone()];
            let world = AiWorld {
                grid: &grid,
                worms: &snapshot,
                entities: &ents,
                bonuses: &bonuses,
                team_mode: false,
                scale: speed,
            };
            if kind.is_plan() {
                crate::sim::ai_plan::update(&mut plan_brains, &mut worm, &world, t);
            } else {
                ai::update_cpu(&mut worm, &world, t, &mut rng);
            }
            worm.update(&mut grid, physics_dt(FRAME));
            t += FRAME;
        }
        deaths += u32::from(!worm.alive);
        total += t;
    }
    (deaths, total)
}

/// Survival of a lone worm sealed in an empty `w` x `h` pocket (walls of
/// another colour), mean over `rounds` random starts: seconds, capped at
/// `cap_s`. A perfect space filler at 4 px lanes lives `w * h / 4 / speed`.
pub fn pocket(
    kind: PlayerKind,
    w: i32,
    h: i32,
    rounds: u32,
    seed: u32,
    speed: f64,
    cap_s: f64,
) -> f64 {
    use crate::sim::ai::{self, AiWorld};
    use crate::sim::bonus::BonusSlot;
    use crate::sim::entities::Entities;
    use crate::sim::grid::Grid;
    use crate::sim::rng::DelphiRng;
    use crate::sim::worm::physics_dt;

    let ents = Entities::new();
    let bonuses: Vec<BonusSlot> = Vec::new();
    let (x0, y0) = ((608 - w) / 2, (408 - h) / 2);
    let mut total = 0.0;
    for round in 0..rounds {
        let mut rng = DelphiRng::new(seed.wrapping_add(round.wrapping_mul(7919)));
        let mut grid = Grid::new();
        for k in 0..=w {
            for (x, y) in [(x0 + k, y0), (x0 + k, y0 + h)] {
                grid.set(x, y, 9);
                grid.set(x, y + 1, 9);
            }
        }
        for k in 0..=h {
            for (x, y) in [(x0, y0 + k), (x0 + w, y0 + k)] {
                grid.set(x, y, 9);
                grid.set(x + 1, y, 9);
            }
        }
        let setup = PlayerSetup::new(kind, 0, 0, 0, 0, 1);
        let mut worm = crate::sim::worm::Worm::from_setup(0, &setup, 0x00ff00);
        let (x, y) = (
            f64::from(x0) + 20.0 + rng.range((w - 40).max(1) as u32) as f64,
            f64::from(y0) + 20.0 + rng.range((h - 40).max(1) as u32) as f64,
        );
        worm.spawn(&mut grid, x, y, rng.range(360) as f64);
        worm.speed = speed;
        ai::init_iq0_timers(&mut worm, 0.0, &mut rng);
        let mut plan_brains = crate::sim::ai_plan::PlanBrains::default();
        let mut t = 0.0;
        while worm.alive && t < cap_s {
            let snapshot = [worm.clone()];
            let world = AiWorld {
                grid: &grid,
                worms: &snapshot,
                entities: &ents,
                bonuses: &bonuses,
                team_mode: false,
                scale: speed,
            };
            if kind.is_plan() {
                crate::sim::ai_plan::update(&mut plan_brains, &mut worm, &world, t);
            } else {
                ai::update_cpu(&mut worm, &world, t, &mut rng);
            }
            worm.update(&mut grid, physics_dt(FRAME));
            t += FRAME;
        }
        total += t;
    }
    total / f64::from(rounds.max(1))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_match_is_played_to_the_end_and_tallied() {
        let cfg = ArenaConfig {
            rounds: 10,
            threads: 1,
            ..ArenaConfig::default()
        };
        let r = play_match(&cfg, 0);
        assert_eq!(r.rounds, 10);
        assert_eq!(r.challenger_wins + r.opponent_wins + r.draws, 10);
        assert!(r.challenger_worms == 10 && r.opponent_worms == 10);
        assert!(r.round_seconds > 0.0);
    }

    #[test]
    fn a_lone_expert_does_not_kill_itself_but_iq0_does() {
        let expert = solo(PlayerKind::Cpu, 0, 3, 1, 50.0, 30.0);
        assert_eq!(expert.deaths, 0);
        let iq0 = solo(PlayerKind::CpuIq0, 0, 3, 1, 50.0, 30.0);
        assert!(iq0.deaths >= 2 && iq0.mean_survival < 30.0);
    }

    #[test]
    fn the_arena_is_deterministic_and_thread_count_independent() {
        let mut cfg = ArenaConfig {
            rounds: 20,
            seed: 5,
            threads: 1,
            challenger: PlayerKind::CpuIq10,
            opponent: PlayerKind::CpuIq0,
            ..ArenaConfig::default()
        };
        let a = run(&cfg);
        cfg.threads = 2;
        let b = run(&cfg);
        assert_eq!(a.challenger_wins, b.challenger_wins);
        assert_eq!(a.draws, b.draws);
        assert_eq!(a.round_seconds.to_bits(), b.round_seconds.to_bits());
    }

    /// The long measurement: `cargo test --release -- --ignored smart_vs`.
    #[test]
    #[ignore = "long evaluation; run with --release -- --ignored"]
    fn smart_vs_iq10_over_many_rounds() {
        let cfg = ArenaConfig {
            rounds: 300,
            ..ArenaConfig::default()
        };
        let r = run(&cfg);
        println!("{}", r.summary(&cfg));
        let (p, _) = r.decided_win_rate();
        assert!(p > 0.5, "smart should beat IQ10, got {p}");
    }
}
