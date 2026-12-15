//! Stage timers of the search family, for finding where a decision's time
//! goes. Off unless `AI_PROF=1`; `ai_arena` prints the table at the end.

use std::sync::atomic::{AtomicU64, Ordering};
use std::sync::OnceLock;
use std::time::Instant;

#[derive(Clone, Copy)]
pub(super) enum Stage {
    Lattice,
    Prepare,
    Beam,
    Roam,
    Duel,
    Fill,
    Jobs,
}

const NAMES: [&str; 7] = ["lattice", "prepare", "beam", "roam", "duel", "fill", "jobs"];
static NANOS: [AtomicU64; 7] = [const { AtomicU64::new(0) }; 7];
static CALLS: AtomicU64 = AtomicU64::new(0);
static DISCS: AtomicU64 = AtomicU64::new(0);
static FOES: AtomicU64 = AtomicU64::new(0);

fn enabled() -> bool {
    static ON: OnceLock<bool> = OnceLock::new();
    *ON.get_or_init(|| std::env::var_os("AI_PROF").is_some())
}

/// Time until dropped goes to `stage`.
pub(super) struct Span(Option<(Stage, Instant)>);

pub(super) fn span(stage: Stage) -> Span {
    Span(enabled().then(|| (stage, Instant::now())))
}

pub(super) fn decision() {
    if enabled() {
        CALLS.fetch_add(1, Ordering::Relaxed);
    }
}

/// Sizes of the hazard and foe lists of one decision.
pub(super) fn sizes(discs: usize, foes: usize) {
    if enabled() {
        DISCS.fetch_add(discs as u64, Ordering::Relaxed);
        FOES.fetch_add(foes as u64, Ordering::Relaxed);
    }
}

impl Drop for Span {
    fn drop(&mut self) {
        if let Some((stage, t0)) = self.0 {
            NANOS[stage as usize].fetch_add(t0.elapsed().as_nanos() as u64, Ordering::Relaxed);
        }
    }
}

/// The table of `AI_PROF=1`: total and per-decision time of every stage.
pub fn report() -> String {
    if !enabled() {
        return String::new();
    }
    let calls = CALLS.load(Ordering::Relaxed).max(1) as f64;
    let total: u64 = NANOS.iter().map(|n| n.load(Ordering::Relaxed)).sum();
    let mut out = format!(
        "ai_plan: {} decisions, {:.0} ms total\n",
        calls as u64,
        total as f64 / 1e6
    );
    out.push_str(&format!(
        "  mean hazard discs {:.1}, foes {:.1} per decision\n",
        DISCS.load(Ordering::Relaxed) as f64 / calls,
        FOES.load(Ordering::Relaxed) as f64 / calls
    ));
    for (name, n) in NAMES.iter().zip(&NANOS) {
        let ns = n.load(Ordering::Relaxed) as f64;
        out.push_str(&format!(
            "  {name:8} {:7.0} ms  {:6.1} us/decision  {:4.1}%\n",
            ns / 1e6,
            ns / 1e3 / calls,
            100.0 * ns / total.max(1) as f64
        ));
    }
    out
}
