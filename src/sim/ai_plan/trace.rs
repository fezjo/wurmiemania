//! Debug output of the search family. Everything is off unless an environment
//! variable asks for it (read once), so the cost in play is one flag check.
//!
//! - `AI_TRACE=1`: one `TRACE` line per decision: time, worm, pose,
//!   behaviour, the driver's `dbg` values and the first 30 steering commands
//!   (`<` left, `-` straight, `>` right).
//! - `AI_TRACE_AT=<t>`: at the decision closest to time `t` (within 0.03 s;
//!   the clock of a round) print the 4 px raster around the worm (`@` me,
//!   `#` my trail, `o` others, `X` enemy heads), every scored leaf and the
//!   routes of the three best plans (`X` marks the step that collides).
//! - `AI_TRACE_SAVE=<file>`: with `AI_TRACE_AT`, also write the whole board in
//!   the fixture format of `fixtures/*.txt` (`y x0 x1 owner` runs), ready for
//!   a regression test.
//!
//! See `docs/DEV.md` for how these are used with `ai_arena`.

use std::fmt::Write as _;
use std::sync::OnceLock;

use super::behaviours::{Behaviour, Scratch};
use super::sim::{Dyn, Env, Mover};
use crate::sim::ai::AiWorld;
use crate::sim::grid::{EMPTY, GRID_H, GRID_W};
use crate::sim::worm::Worm;

struct Switches {
    trace: bool,
    at: Option<f64>,
    save: Option<std::path::PathBuf>,
}

fn switches() -> &'static Switches {
    static S: OnceLock<Switches> = OnceLock::new();
    S.get_or_init(|| Switches {
        trace: std::env::var_os("AI_TRACE").is_some(),
        at: std::env::var("AI_TRACE_AT")
            .ok()
            .and_then(|v| v.parse().ok()),
        save: std::env::var_os("AI_TRACE_SAVE").map(Into::into),
    })
}

fn commands(path: &[i8]) -> String {
    path.iter()
        .take(30)
        .map(|d| match d {
            -1 => '<',
            1 => '>',
            _ => '-',
        })
        .collect()
}

/// The `AI_TRACE` line of one decision.
pub(super) fn decision(worm: &Worm, now: f64, behaviour: Behaviour, dbg: &[f64; 5], path: &[i8]) {
    if !switches().trace {
        return;
    }
    eprintln!(
        "TRACE t={now:.2} w={} pos=({:.0},{:.0}) hd={:.0} {behaviour:?} dbg=[{:.0} {:.0} {:.0} {:.0} {:.0}] path={}",
        worm.index,
        worm.x,
        worm.y,
        worm.heading,
        dbg[0],
        dbg[1],
        dbg[2],
        dbg[3],
        dbg[4],
        commands(path)
    );
}

/// Is this the decision `AI_TRACE_AT` asks for?
pub(super) fn wants_dump(now: f64) -> bool {
    switches().at.is_some_and(|t| (now - t).abs() < 0.03)
}

/// The `AI_TRACE_AT` dump (see the module docs); call after the roam scoring.
#[allow(clippy::too_many_arguments)]
pub(super) fn dump_decision(
    s: &mut Scratch,
    now: f64,
    worm: &Worm,
    world: &AiWorld,
    hostile: &[&Worm],
    scored: &[(f64, u32)],
    env: &Env,
    discs: &[(f64, f64, f64)],
    dy: &Dyn,
) {
    eprintln!(
        "RASTER t={now:.2} pos=({:.0},{:.0}) hd={:.0}",
        worm.x, worm.y, worm.heading
    );
    let (cx, cy) = (worm.x as i32 / 4, worm.y as i32 / 4);
    let (x0, y0) = ((cx - 45).max(0), (cy - 30).max(0));
    for by in y0..(cy + 30).min(GRID_H as i32 / 4) {
        let mut line = String::new();
        for bx in x0..(cx + 45).min(GRID_W as i32 / 4) {
            let taken = |v: u8| v != EMPTY;
            let mut ch = '.';
            'cell: for dy in 0..4 {
                for dx in 0..4 {
                    let v = world.grid.get(bx * 4 + dx, by * 4 + dy);
                    if taken(v) {
                        ch = if v as usize == worm.index { '#' } else { 'o' };
                        break 'cell;
                    }
                }
            }
            if (bx, by) == (cx, cy) {
                ch = '@';
            }
            if hostile
                .iter()
                .any(|e| (e.x as i32 / 4, e.y as i32 / 4) == (bx, by))
            {
                ch = 'X';
            }
            line.push(ch);
        }
        eprintln!("{line}");
    }
    eprintln!("origin block ({x0}, {y0})");
    if let Some(file) = &switches().save {
        save_board(file, now, worm, hostile, world);
    }
    for (k, (score, leaf)) in scored.iter().enumerate() {
        let m = s.beam.mover(*leaf);
        eprintln!(
            "LEAF k={k} score={score:.0} end=({:.0},{:.0}) depth={} cost={:.2}",
            m.x,
            m.y,
            s.beam.depth(*leaf),
            s.beam.cost(*leaf)
        );
    }
    let speed = crate::sim::ai_smart::move_speed(worm);
    for (k, (_, leaf)) in scored.iter().take(3).enumerate() {
        let mut path = Vec::new();
        s.beam.path(*leaf, &mut path);
        s.ov.fresh();
        let mut m = Mover::new(
            worm.x,
            worm.y,
            worm.heading,
            speed,
            worm.index as u8,
            0,
            discs,
        );
        let mut line = format!("PATH k={k}:");
        for (i, d) in path.iter().enumerate() {
            let ok = m.macro_step(&mut s.ov, env, *d, dy, 0.0, None);
            if i % 2 == 1 || !ok {
                let _ = write!(
                    line,
                    " ({:.0},{:.0}){}",
                    m.x,
                    m.y,
                    if ok { "" } else { "X" }
                );
            }
            if !ok {
                break;
            }
        }
        eprintln!("{line}");
    }
    for e in hostile {
        eprintln!("ENEMY ({:.0},{:.0}) hd={:.0}", e.x, e.y, e.heading);
    }
}

/// Write the board as runs `y x0 x1 owner`, with the poses in the header.
fn save_board(file: &std::path::Path, now: f64, worm: &Worm, hostile: &[&Worm], world: &AiWorld) {
    let mut out = format!(
        "# t={now:.2} worm {} ({:.1},{:.1}) hd {:.1}",
        worm.index, worm.x, worm.y, worm.heading
    );
    for e in hostile {
        let _ = write!(
            out,
            "; enemy {} ({:.1},{:.1}) hd {:.1}",
            e.index, e.x, e.y, e.heading
        );
    }
    out.push('\n');
    for y in 0..GRID_H as i32 {
        let mut x = 0;
        while x < GRID_W as i32 {
            let v = world.grid.get(x, y);
            if v == EMPTY {
                x += 1;
                continue;
            }
            let start = x;
            while x + 1 < GRID_W as i32 && world.grid.get(x + 1, y) == v {
                x += 1;
            }
            let _ = writeln!(out, "{y} {start} {x} {v}");
            x += 1;
        }
    }
    if let Err(e) = std::fs::write(file, out) {
        eprintln!("AI_TRACE_SAVE: {e}");
    }
}
