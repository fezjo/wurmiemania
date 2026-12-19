//! Online latency monitor: a rolling history of round-trip times per
//! computer, and the overlay that graphs it (toggled from the command
//! palette). The host sees every computer; a client sees only itself.

use macroquad::prelude::*;
use std::collections::VecDeque;

use crate::font::Font;

/// Samples kept per computer (one per ping, about two a second: a minute).
pub const HISTORY: usize = 120;
/// A reply later than this counts as lost.
pub const LOSS_AFTER: f64 = 1.5;
/// No new sample for this long: the connection looks stalled.
const STALE_AFTER: f64 = 2.5;

/// Round-trip history of one computer. `None` is a lost ping.
#[derive(Clone, Debug, Default)]
pub struct Series {
    samples: VecDeque<Option<f32>>,
    /// Frame clock of the last sample (0 before the first).
    pub updated: f64,
}

#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Stats {
    pub last: Option<f32>,
    pub avg: f32,
    pub max: f32,
    /// Mean change between consecutive answered pings.
    pub jitter: f32,
    pub lost: usize,
    pub total: usize,
}

impl Series {
    pub fn push(&mut self, now: f64, ms: Option<f32>) {
        self.samples.push_back(ms);
        while self.samples.len() > HISTORY {
            self.samples.pop_front();
        }
        self.updated = now;
    }

    pub fn samples(&self) -> impl Iterator<Item = Option<f32>> + '_ {
        self.samples.iter().copied()
    }

    pub fn is_empty(&self) -> bool {
        self.samples.is_empty()
    }

    pub fn stalled(&self, now: f64) -> bool {
        self.updated > 0.0 && now - self.updated > STALE_AFTER
    }

    pub fn stats(&self) -> Stats {
        let mut stats = Stats {
            total: self.samples.len(),
            ..Stats::default()
        };
        let mut sum = 0.0;
        let mut answered = 0usize;
        let mut prev: Option<f32> = None;
        let mut jitter_sum = 0.0;
        let mut jitter_n = 0usize;
        for sample in &self.samples {
            match sample {
                Some(ms) => {
                    sum += ms;
                    answered += 1;
                    stats.max = stats.max.max(*ms);
                    if let Some(p) = prev {
                        jitter_sum += (ms - p).abs();
                        jitter_n += 1;
                    }
                    prev = Some(*ms);
                }
                None => stats.lost += 1,
            }
        }
        if answered > 0 {
            stats.avg = sum / answered as f32;
        }
        if jitter_n > 0 {
            stats.jitter = jitter_sum / jitter_n as f32;
        }
        stats.last = self.samples.back().copied().flatten();
        stats
    }
}

#[derive(Default)]
pub struct LatencyMonitor {
    pub visible: bool,
    /// This computer's own round trip to the host (clients only).
    pub local: Series,
    /// Host side: what each computer reported, by peer id.
    pub peers: Vec<(u32, Series)>,
}

impl LatencyMonitor {
    pub fn record_local(&mut self, now: f64, ms: Option<f32>) {
        self.local.push(now, ms);
    }

    pub fn record_peer(&mut self, peer: u32, now: f64, ms: Option<f32>) {
        match self.peers.iter_mut().find(|(id, _)| *id == peer) {
            Some((_, series)) => series.push(now, ms),
            None => {
                let mut series = Series::default();
                series.push(now, ms);
                self.peers.push((peer, series));
                self.peers.sort_by_key(|(id, _)| *id);
            }
        }
    }

    pub fn forget_peer(&mut self, peer: u32) {
        self.peers.retain(|(id, _)| *id != peer);
    }

    /// Forget all history (a new match, or the connection ended). Keeps the
    /// overlay switch.
    pub fn reset(&mut self) {
        self.local = Series::default();
        self.peers.clear();
    }
}

/// Colour of a round trip: green is comfortable, red hurts.
pub fn quality_color(ms: f32) -> Color {
    if ms < 60.0 {
        Color::new(0.35, 0.9, 0.45, 1.0)
    } else if ms < 120.0 {
        Color::new(1.0, 0.82, 0.25, 1.0)
    } else {
        Color::new(1.0, 0.38, 0.32, 1.0)
    }
}

/// Top of the graph's scale: at least 100 ms, in steps of 50.
pub fn graph_ceiling(max: f32) -> f32 {
    ((max / 50.0).ceil() * 50.0).max(100.0)
}

/// One computer's line in the overlay.
pub struct Row<'a> {
    pub label: String,
    /// Colours of the worms it plays.
    pub swatches: Vec<[u8; 3]>,
    /// `None`: no graph (the host's own computer has no latency).
    pub series: Option<&'a Series>,
    /// Extra text for the second line (e.g. the playing-ahead lead).
    pub note: String,
}

/// Panel width in its own units (one unit is one pixel of the 640x480 frame
/// at the panel's scale).
pub const PANEL_W: f32 = 176.0;
const PAD: f32 = 6.0;
const TITLE_H: f32 = 19.0;
const ROW_H: f32 = 50.0;
/// A row without a graph (the host's own computer).
const PLAIN_ROW_H: f32 = 20.0;
const GRAPH_H: f32 = 20.0;

fn row_height(row: &Row) -> f32 {
    if row.series.is_some() {
        ROW_H
    } else {
        PLAIN_ROW_H
    }
}

pub fn panel_height(rows: &[Row]) -> f32 {
    TITLE_H + rows.iter().map(row_height).sum::<f32>() + 3.0
}

/// Where the panel goes, in window pixels.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Placement {
    pub x: f32,
    pub y: f32,
    /// Window pixels per panel unit.
    pub scale: f32,
}

/// One layout for every window. The panel scales with the game frame and
/// sits in the margin beside it when the window is wide enough. When it is
/// not, it slides over the frame's right edge by just what is missing (and
/// then below the score line, clear of the mana bars).
pub fn placement_in(screen_w: f32, screen_h: f32) -> Placement {
    let frame = (screen_w / 640.0).min(screen_h / 480.0);
    let scale = (frame * 0.85).max(1.0);
    let frame_w = 640.0 * frame;
    let frame_x = (screen_w - frame_w) / 2.0;
    let frame_y = (screen_h - 480.0 * frame) / 2.0;
    let bar = frame_x.max(0.0);
    let width = PANEL_W * scale;
    if bar >= width + 8.0 {
        return Placement {
            x: frame_x + frame_w + 4.0,
            y: frame_y,
            scale,
        };
    }
    // Hug the window edge when there is a margin; with none, stay clear of
    // the mana bars at the frame's edge.
    let clear = 14.0 * frame;
    let t = (bar / clear).min(1.0);
    let gap = clear * (1.0 - t) + 4.0 * t;
    Placement {
        x: frame_x + frame_w + bar - gap - width,
        y: frame_y + 60.0 * frame,
        scale,
    }
}

pub fn placement() -> Placement {
    placement_in(screen_width(), screen_height())
}

pub fn draw(font: &Font, title: &str, rows: &[Row], now: f64, x: f32, y: f32) {
    let h = panel_height(rows);
    draw_rectangle(x, y, PANEL_W, h, Color::new(0.03, 0.03, 0.05, 0.88));
    draw_rectangle_lines(x, y, PANEL_W, h, 1.0, Color::new(1.0, 0.85, 0.2, 0.6));
    font.draw_text_dyn(title, x + PAD, y + 3.0, 0.42, Color::new(1.0, 0.85, 0.2, 1.0));
    let mut ry = y + TITLE_H;
    for row in rows {
        draw_line(
            x + 3.0,
            ry,
            x + PANEL_W - 3.0,
            ry,
            1.0,
            Color::new(1.0, 1.0, 1.0, 0.08),
        );
        draw_row(font, row, now, x, ry + 3.0);
        ry += row_height(row);
    }
}

fn draw_row(font: &Font, row: &Row, now: f64, panel_x: f32, y: f32) {
    let dim = Color::new(0.68, 0.68, 0.74, 1.0);
    let bad = quality_color(999.0);
    let x = panel_x + PAD;
    let right = panel_x + PANEL_W - PAD;
    let mut label_x = x;
    for &c in &row.swatches {
        draw_rectangle(label_x, y + 3.0, 7.0, 7.0, Color::from_rgba(c[0], c[1], c[2], 255));
        label_x += 9.0;
    }
    if !row.swatches.is_empty() {
        label_x += 2.0;
    }
    font.draw_text_dyn(&row.label, label_x, y, 0.42, WHITE);
    let Some(series) = row.series else {
        let w = font.measure_text_dyn(&row.note, 0.36);
        font.draw_text_dyn(&row.note, right - w, y + 1.0, 0.36, dim);
        return;
    };
    let stats = series.stats();
    let stalled = series.stalled(now);
    let (big, color) = match (stats.last, stalled) {
        (_, true) => ("--".to_string(), bad),
        (Some(ms), false) => (format!("{ms:.0}"), quality_color(ms)),
        (None, false) => ("--".to_string(), dim),
    };
    // Current value, large, at the right of the name line.
    let big_w = font.measure_text_dyn(&big, 0.62);
    font.draw_text_dyn(&big, right - big_w, y - 4.0, 0.62, color);
    draw_graph(series, x, y + 14.0, right - x, GRAPH_H, stats.max, stalled);
    let line = y + 14.0 + GRAPH_H + 3.0;
    font.draw_text_dyn(
        &format!("avg {:.0}  jit {:.0}  max {:.0}", stats.avg, stats.jitter, stats.max),
        x,
        line,
        0.34,
        dim,
    );
    let (tail, tail_color) = if stats.lost > 0 {
        (format!("lost {}/{}", stats.lost, stats.total), bad)
    } else {
        (row.note.clone(), dim)
    };
    let w = font.measure_text_dyn(&tail, 0.34);
    font.draw_text_dyn(&tail, right - w, line, 0.34, tail_color);
}

fn draw_graph(series: &Series, x: f32, y: f32, w: f32, h: f32, max: f32, stalled: bool) {
    let ceiling = graph_ceiling(max);
    draw_rectangle(x, y, w, h, Color::new(0.0, 0.0, 0.0, 0.45));
    // Reference lines at the 60 and 120 ms colour boundaries, when in range.
    for mark in [60.0f32, 120.0] {
        if mark < ceiling {
            let ly = y + h - h * mark / ceiling;
            draw_line(x, ly, x + w, ly, 1.0, Color::new(1.0, 1.0, 1.0, 0.1));
        }
    }
    let step = w / (HISTORY - 1) as f32;
    let count = series.samples().count();
    let x0 = x + w - count.saturating_sub(1) as f32 * step;
    let mut prev: Option<(f32, f32, f32)> = None;
    for (i, sample) in series.samples().enumerate() {
        let sx = x0 + i as f32 * step;
        match sample {
            Some(ms) => {
                let sy = y + h - (h - 1.0) * (ms / ceiling).min(1.0) - 0.5;
                if let Some((px, py, pms)) = prev {
                    draw_line(px, py, sx, sy, 1.3, quality_color((ms + pms) / 2.0));
                }
                prev = Some((sx, sy, ms));
            }
            None => {
                // A lost ping: a red tick on the floor and a broken line.
                draw_line(sx, y + h - 6.0, sx, y + h, 1.5, quality_color(999.0));
                prev = None;
            }
        }
    }
    if let Some((px, py, ms)) = prev {
        let dot = if stalled { quality_color(999.0) } else { quality_color(ms) };
        draw_circle(px, py, 1.8, dot);
    }
    draw_rectangle_lines(x, y, w, h, 1.0, Color::new(1.0, 1.0, 1.0, 0.15));
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn stats_cover_average_max_jitter_and_loss() {
        let mut s = Series::default();
        for (i, v) in [Some(20.0), Some(40.0), None, Some(30.0)].into_iter().enumerate() {
            s.push(i as f64, v);
        }
        let st = s.stats();
        assert_eq!(st.last, Some(30.0));
        assert_eq!(st.avg, 30.0);
        assert_eq!(st.max, 40.0);
        assert_eq!(st.lost, 1);
        assert_eq!(st.total, 4);
        // |40-20| and |30-40| (a loss does not break the pairing).
        assert_eq!(st.jitter, 15.0);
    }

    #[test]
    fn history_is_bounded_and_stall_is_detected() {
        let mut s = Series::default();
        for i in 0..HISTORY + 20 {
            s.push(i as f64 * 0.5 + 1.0, Some(10.0));
        }
        assert_eq!(s.samples().count(), HISTORY);
        let last = s.updated;
        assert!(!s.stalled(last + 1.0));
        assert!(s.stalled(last + 5.0));
        assert!(!Series::default().stalled(100.0));
    }

    #[test]
    fn peers_are_kept_sorted_and_forgotten() {
        let mut m = LatencyMonitor::default();
        m.record_peer(5, 1.0, Some(10.0));
        m.record_peer(2, 1.0, Some(20.0));
        m.record_peer(5, 2.0, None);
        assert_eq!(m.peers.iter().map(|(id, _)| *id).collect::<Vec<_>>(), vec![2, 5]);
        assert_eq!(m.peers[1].1.stats().lost, 1);
        m.forget_peer(2);
        assert_eq!(m.peers.len(), 1);
        m.visible = true;
        m.reset();
        assert!(m.visible && m.peers.is_empty() && m.local.is_empty());
    }

    #[test]
    fn panel_sits_in_the_margin_or_overlaps_only_what_is_missing() {
        // 16:9: bars of 240 px, a 337 px panel: it hangs over the frame by
        // the missing ~100 px, not by its whole width.
        let p = placement_in(1920.0, 1080.0);
        let width = PANEL_W * p.scale;
        let overlap = 1680.0 - p.x;
        assert!((overlap - 100.6).abs() < 1.0, "{overlap}");
        assert!(p.x + width <= 1920.0);
        // Ultrawide: wholly in the margin, level with the frame's top.
        let p = placement_in(2560.0, 1080.0);
        assert_eq!((p.x, p.y), (2004.0, 0.0));
        // No margin at all: inside, clear of the right-hand mana bars.
        let p = placement_in(1280.0, 960.0);
        assert!((p.x + PANEL_W * p.scale - (1280.0 - 28.0)).abs() < 0.01);
        assert!(p.y > 0.0);
    }

    #[test]
    fn graph_scale_steps_by_fifty_from_a_hundred() {
        assert_eq!(graph_ceiling(30.0), 100.0);
        assert_eq!(graph_ceiling(101.0), 150.0);
    }
}
