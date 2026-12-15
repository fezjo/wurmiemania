//! Beam search over macro steps (left, straight, right held for a few
//! frames), exact on the raster.
//!
//! Unlike a fixed set of manoeuvre programs, the search grows paths step by
//! step, so a path may weave, spiral or follow a wall for as long as the
//! depth allows. Paths are ranked by a cheap running cost (clearance
//! pressure, turning); the expensive judgement (territory, reachable area)
//! is applied to the best few leaves afterwards.

use super::lattice::Lattice;
use super::sim::{Dyn, Env, Mover, Overlay};

/// What the running cost rewards.
#[derive(Debug, Clone, Copy)]
pub struct Params {
    pub width: usize,
    pub depth: usize,
    /// Wanted clearance in lattice cells (1 = hugging the nearest trail).
    pub gap: f64,
    /// Cost per cell of deviation from `gap` (wall following).
    pub hug_w: f64,
    /// Cost per cell of missing clearance up to `open_cap` (stay in the open).
    pub open_w: f64,
    pub open_cap: f64,
    /// Cost of a steering command other than straight, and of changing it.
    pub turn_w: f64,
    pub switch_w: f64,
    /// At most this many beam slots per opening (the first steps taken), so
    /// the leaves stay different from each other.
    pub per_opening: usize,
}

#[derive(Clone, Copy)]
struct Node {
    m: Mover,
    parent: u32,
    dir: i8,
    depth: u16,
    tr0: u32,
    tr1: u32,
    cost: f64,
    /// The first few steering commands, packed in base 3.
    open: u16,
}

pub struct Beam {
    nodes: Vec<Node>,
    pool: Vec<u32>,
    level: Vec<u32>,
    next: Vec<(u64, f64, u32)>,
    pub leaves: Vec<u32>,
}

impl Default for Beam {
    fn default() -> Self {
        Self {
            nodes: Vec::new(),
            pool: Vec::new(),
            level: Vec::new(),
            next: Vec::new(),
            leaves: Vec::new(),
        }
    }
}

/// Steps whose commands identify an opening.
const OPENING: usize = 4;

fn key(m: &Mover) -> u64 {
    let kx = (m.x / 2.5) as u64;
    let ky = (m.y / 2.5) as u64;
    let kh = (m.heading / 20.0) as u64;
    (kx << 24) | (ky << 8) | kh
}

impl Beam {
    /// Grow the beam from `start`. Afterwards `leaves` holds the node ids of
    /// the deepest level reached, best (lowest cost) first.
    pub fn search(
        &mut self,
        ov: &mut Overlay,
        env: &Env,
        lat: &Lattice,
        start: Mover,
        dy: &Dyn,
        p: &Params,
    ) {
        self.nodes.clear();
        self.pool.clear();
        self.level.clear();
        self.leaves.clear();
        self.nodes.push(Node {
            m: start,
            parent: u32::MAX,
            dir: 0,
            depth: 0,
            tr0: 0,
            tr1: 0,
            cost: 0.0,
            open: 0,
        });
        self.level.push(0);
        self.leaves.push(0);
        let mut trail: Vec<u32> = Vec::with_capacity(64);
        for d in 0..p.depth {
            self.next.clear();
            let t0 = d as f64 * dy.tau;
            for li in 0..self.level.len() {
                let pid = self.level[li];
                let parent = self.nodes[pid as usize];
                let base = ov.new_gen();
                ov.base = base;
                let mut n = pid;
                while n != 0 {
                    let nd = &self.nodes[n as usize];
                    for k in nd.tr0..nd.tr1 {
                        ov.put(self.pool[k as usize] as usize, base, start.slot);
                    }
                    n = nd.parent;
                }
                for dir in [-1i8, 0, 1] {
                    ov.cur = ov.new_gen();
                    let mut m = parent.m;
                    trail.clear();
                    if !m.macro_step(ov, env, dir, dy, t0, Some(&mut trail)) {
                        continue;
                    }
                    let c = f64::from(lat.clear[lat.cell_of(m.x, m.y) as usize]);
                    let mut cost = parent.cost;
                    cost += p.hug_w * (c.min(8.0) - p.gap).abs();
                    cost += p.open_w * (p.open_cap - c.min(p.open_cap));
                    if dir != 0 {
                        cost += p.turn_w;
                    }
                    if dir != parent.dir {
                        cost += p.switch_w;
                    }
                    let tr0 = self.pool.len() as u32;
                    self.pool.extend_from_slice(&trail);
                    let id = self.nodes.len() as u32;
                    self.nodes.push(Node {
                        m,
                        parent: pid,
                        dir,
                        depth: (d + 1) as u16,
                        tr0,
                        tr1: self.pool.len() as u32,
                        cost,
                        open: if d < OPENING {
                            parent.open * 3 + (dir + 1) as u16
                        } else {
                            parent.open
                        },
                    });
                    self.next.push((key(&m), cost, id));
                }
            }
            if self.next.is_empty() {
                break;
            }
            self.next.sort_unstable_by(|a, b| {
                a.0.cmp(&b.0).then(a.1.total_cmp(&b.1)).then(a.2.cmp(&b.2))
            });
            self.next.dedup_by_key(|e| e.0);
            self.next
                .sort_unstable_by(|a, b| a.1.total_cmp(&b.1).then(a.2.cmp(&b.2)));
            self.level.clear();
            if p.per_opening >= p.width {
                self.next.truncate(p.width);
                self.level.extend(self.next.iter().map(|e| e.2));
            } else {
                // Best first, but no opening may take more than its share;
                // spare slots go to the best of the rest.
                let mut taken = [0usize; 81];
                let mut spare: Vec<u32> = Vec::new();
                for e in &self.next {
                    let o = self.nodes[e.2 as usize].open as usize;
                    if taken[o] < p.per_opening && self.level.len() < p.width {
                        taken[o] += 1;
                        self.level.push(e.2);
                    } else {
                        spare.push(e.2);
                    }
                }
                for id in spare {
                    if self.level.len() >= p.width {
                        break;
                    }
                    self.level.push(id);
                }
                let nodes = &self.nodes;
                self.level.sort_unstable_by(|a, b| {
                    nodes[*a as usize]
                        .cost
                        .total_cmp(&nodes[*b as usize].cost)
                        .then(a.cmp(b))
                });
            }
            self.leaves.clear();
            self.leaves.extend_from_slice(&self.level);
        }
    }

    pub fn cost(&self, node: u32) -> f64 {
        self.nodes[node as usize].cost
    }

    pub fn depth(&self, node: u32) -> usize {
        self.nodes[node as usize].depth as usize
    }

    pub fn mover(&self, node: u32) -> Mover {
        self.nodes[node as usize].m
    }

    /// Steering commands from the root to `node`.
    pub fn path(&self, node: u32, out: &mut Vec<i8>) {
        out.clear();
        let mut n = node;
        while n != 0 {
            out.push(self.nodes[n as usize].dir);
            n = self.nodes[n as usize].parent;
        }
        out.reverse();
    }

    /// Raster cells painted along the path to `node`.
    pub fn trail(&self, node: u32, out: &mut Vec<u32>) {
        out.clear();
        let mut n = node;
        while n != 0 {
            let nd = &self.nodes[n as usize];
            out.extend_from_slice(&self.pool[nd.tr0 as usize..nd.tr1 as usize]);
            n = nd.parent;
        }
    }
}
