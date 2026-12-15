//! Close-range duels as a simultaneous-move game.
//!
//! Both heads commit to a macro plan (a string of steering commands). My
//! candidate plans come from the beam; the enemy's are a small set of
//! replies: straight on, early turns either way, and two reactive pursuers
//! that steer at me or at where I am going. Every pair is played out
//! frame by frame on the raster with both trails painted, so head-on
//! meetings and cut-offs resolve by exact timing, not by a guess. The value
//! of a pair is a win or loss when someone dies, otherwise Voronoi
//! territory (cells I reach first minus cells the enemy reaches first) at
//! the end. A plan is worth a blend of its worst case and its mean over the
//! enemy replies; the `caution` knob sets the blend.

use super::lattice::Lattice;
use super::sim::{Dyn, Env, Mover, Overlay};

const BIG: f64 = 100_000.0;
/// Enemy replies: straight, turn for 1, 2 or 4 macro steps either way,
/// chase, cut off.
pub const REPLIES: usize = 9;

#[derive(Debug, Clone, Copy)]
pub struct DuelCfg {
    /// Macro steps played out.
    pub steps: usize,
    /// 1.0 = judge a plan by its worst reply, 0.0 = by the mean reply.
    pub caution: f64,
    /// Weight of the enemy's territory against mine.
    pub aggression: f64,
    /// Other enemies still alive after this one would be gone.
    pub others_alive: bool,
}

#[derive(Default)]
pub struct Duel {
    trail_me: Vec<u32>,
    trail_en: Vec<u32>,
}

fn reply_dir(reply: usize, step: usize, me: &Mover, en: &Mover) -> i8 {
    let turn_for = |dir: i8, n: usize| if step < n { dir } else { 0 };
    match reply {
        0 => 0,
        1 => turn_for(-1, 1),
        2 => turn_for(-1, 2),
        3 => turn_for(-1, 4),
        4 => turn_for(1, 1),
        5 => turn_for(1, 2),
        6 => turn_for(1, 4),
        _ => {
            // Chase my head, or cut in front of it.
            let lead = if reply == 8 { 0.5 } else { 0.0 };
            let (s, c) = me.heading.to_radians().sin_cos();
            let (tx, ty) = (me.x + c * me.speed * lead, me.y + s * me.speed * lead);
            let bearing = (ty - en.y).atan2(tx - en.x).to_degrees();
            let diff = (bearing - en.heading + 540.0).rem_euclid(360.0) - 180.0;
            if diff.abs() < 12.0 {
                0
            } else if diff > 0.0 {
                1
            } else {
                -1
            }
        }
    }
}

impl Duel {
    /// Value of every plan in `plans` against the enemy `en`. `others` are
    /// quick-lattice cells of the remaining enemy heads. The lattice must be
    /// the 8 px one.
    #[allow(clippy::too_many_arguments)]
    pub fn values(
        &mut self,
        ov: &mut Overlay,
        env_me: &Env,
        env_en: &Env,
        quick: &mut Lattice,
        me: Mover,
        en: Mover,
        others: &[(u32, usize)],
        plans: &[&[i8]],
        dy: &Dyn,
        cfg: &DuelCfg,
        out: &mut Vec<f64>,
    ) {
        out.clear();
        for plan in plans {
            let (mut worst, mut sum) = (f64::INFINITY, 0.0);
            for reply in 0..REPLIES {
                let v = self.play(
                    ov, env_me, env_en, quick, me, en, others, plan, reply, dy, cfg,
                );
                worst = worst.min(v);
                sum += v;
            }
            let mean = sum / REPLIES as f64;
            out.push(cfg.caution * worst + (1.0 - cfg.caution) * mean);
        }
    }

    #[allow(clippy::too_many_arguments)]
    fn play(
        &mut self,
        ov: &mut Overlay,
        env_me: &Env,
        env_en: &Env,
        quick: &mut Lattice,
        mut me: Mover,
        mut en: Mover,
        others: &[(u32, usize)],
        plan: &[i8],
        reply: usize,
        dy: &Dyn,
        cfg: &DuelCfg,
    ) -> f64 {
        ov.fresh();
        self.trail_me.clear();
        self.trail_en.clear();
        let (mut me_dead, mut en_dead): (Option<usize>, Option<usize>) = (None, None);
        for step in 0..cfg.steps {
            let my_dir = plan.get(step).copied().unwrap_or(0);
            let en_dir = reply_dir(reply, step, &me, &en);
            let t0 = step as f64 * dy.tau;
            for k in 0..dy.nsub {
                let t = t0 + (k + 1) as f64 * dy.dt;
                let at = step * dy.nsub + k;
                if me_dead.is_none()
                    && !me.sub_step(ov, env_me, my_dir, dy, t, Some(&mut self.trail_me))
                {
                    me_dead = Some(at);
                }
                if en_dead.is_none()
                    && !en.sub_step(ov, env_en, en_dir, dy, t, Some(&mut self.trail_en))
                {
                    en_dead = Some(at);
                }
            }
            if me_dead.is_some() || en_dead.is_some() {
                break;
            }
        }
        match (me_dead, en_dead) {
            (Some(a), Some(b)) if a == b => -BIG * 0.25,
            (Some(a), Some(b)) if b < a => BIG - b as f64,
            (Some(a), _) => -BIG + a as f64,
            (None, Some(b)) => {
                if cfg.others_alive {
                    BIG / 3.0 - b as f64
                } else {
                    BIG - b as f64
                }
            }
            (None, None) => {
                quick.begin();
                quick.mark_raster(&self.trail_me);
                quick.mark_raster(&self.trail_en);
                let mut foes: Vec<(u32, usize)> = vec![(quick.cell_of(en.x, en.y), 0)];
                foes.extend_from_slice(others);
                let s = quick.voronoi_core(quick.cell_of(me.x, me.y), 0, &foes);
                quick.end();
                f64::from(s.mine) - cfg.aggression * f64::from(s.theirs)
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::grid::Grid;

    fn setup(grid: &Grid) -> (Overlay, Lattice, Lattice) {
        let mut fine = Lattice::new(4);
        fine.rebuild(grid.cells(), 0.0);
        let mut quick = Lattice::new(8);
        quick.rebuild_from(&fine);
        (Overlay::default(), fine, quick)
    }

    const CFG: DuelCfg = DuelCfg {
        steps: 10,
        caution: 0.5,
        aggression: 1.0,
        others_alive: false,
    };

    #[test]
    fn a_head_on_course_is_worth_less_than_turning_away() {
        let grid = Grid::new();
        let (mut ov, _fine, mut quick) = setup(&grid);
        let dy = Dyn::for_speed(50.0);
        let env = Env::new(grid.cells(), &[], &[]);
        let me = Mover::new(280.0, 200.0, 0.0, 50.0, 0, 0, &[]);
        let en = Mover::new(330.0, 200.0, 180.0, 50.0, 1, 1, &[]);
        let straight = [0i8; 10];
        let away = [-1i8, -1, -1, -1, 0, 0, 0, 0, 0, 0];
        let mut d = Duel::default();
        let mut out = Vec::new();
        d.values(
            &mut ov,
            &env,
            &env,
            &mut quick,
            me,
            en,
            &[],
            &[&straight, &away],
            &dy,
            &CFG,
            &mut out,
        );
        assert!(out[0] < 0.0, "driving into the enemy must lose: {out:?}");
        assert!(out[1] > out[0], "{out:?}");
    }

    #[test]
    fn an_enemy_that_drives_into_the_wall_is_a_win() {
        let grid = Grid::new();
        let (mut ov, _fine, mut quick) = setup(&grid);
        let dy = Dyn::for_speed(50.0);
        let env = Env::new(grid.cells(), &[], &[]);
        let me = Mover::new(200.0, 200.0, 0.0, 50.0, 0, 0, &[]);
        let en = Mover::new(596.0, 200.0, 0.0, 50.0, 1, 1, &[]);
        let mut d = Duel::default();
        let mut out = Vec::new();
        let cfg = DuelCfg {
            caution: 0.0,
            ..CFG
        };
        let plan = [0i8; 10];
        // Only the straight reply dies at the wall; the mean must still beat
        // a plain territory score.
        d.values(
            &mut ov,
            &env,
            &env,
            &mut quick,
            me,
            en,
            &[],
            &[&plan],
            &dy,
            &cfg,
            &mut out,
        );
        assert!(out[0] > 0.0);
    }
}
