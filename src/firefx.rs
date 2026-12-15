//! Port of GLScene's `TGLFireFXManager` / `TGLBFireFX` as the infernal job
//! uses it. The original game links the GLScene unit, so the full algorithm is
//! in the decompilation:
//!
//! * constructor `TGLFireFXManager_Create` (defaults), configured per worm in
//!   `TForm1.FormCreate`;
//! * per-frame `Progress` `TGLFireFXManager.Progress` → `CalcFire` `TGLFireFXManager.CalcFire`;
//! * `TGLBFireFX.Render` with the particle fan `TGLFireFXManager_Render`.
//!
//! Values that matter (see `analysis/behaviour/06_jobs.md`): `ParticleSize=7`,
//! `FireRadius=5`, `FireBurst=8`, `FireDensity=1`, `FireCrown=0`,
//! `ParticleLife=3`, `ParticleInterval=0.1`, `UseInterval`, **`MaxParticles=48`**
//! (`TGLFireFXManager_SetMaxParticles(manager, 0x30)`), `FireDir=(0,0.5,0)`, `InitialDir=(0,1,0)`,
//! inner colour yellow, outer colour red (manager A) or green (manager B).
//!
//! Particles are stored in the owner's local space (the manager has no
//! `Reference` object), so a whole cloud follows its flame sprite. The logic is
//! free of any graphics code so it can be unit tested.

pub const MAX_PARTICLES: usize = 0x30;
pub const PARTICLE_SIZE: f32 = 7.0;
pub const FIRE_RADIUS: f32 = 5.0;
pub const FIRE_BURST: f32 = 8.0;
pub const FIRE_DENSITY: f32 = 1.0;
pub const FIRE_CROWN: f32 = 0.0;
pub const PARTICLE_LIFE: f32 = 3.0;
pub const PARTICLE_INTERVAL: f32 = 0.1;
pub const FIRE_DIR: [f32; 3] = [0.0, 0.5, 0.0];
pub const INITIAL_DIR: [f32; 3] = [0.0, 1.0, 0.0];
pub const INNER_COLOR: [f32; 3] = [1.0, 1.0, 0.0];
pub const OUTER_RED: [f32; 3] = [1.0, 0.0, 0.0];
pub const OUTER_GREEN: [f32; 3] = [0.0, 1.0, 0.0];

#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Particle {
    /// Local position; `y` is up (GLScene convention).
    pub pos: [f32; 3],
    pub speed: [f32; 3],
    pub alpha: f32,
    pub time_to_live: f32,
    pub life_length: f32,
}

impl Particle {
    /// Centre alpha used by `TGLBFireFX.Render`: the rim of the
    /// fan always has alpha 0.
    pub fn render_alpha(&self) -> f32 {
        self.alpha * self.time_to_live / (self.life_length * self.life_length)
    }
}

#[derive(Clone, Debug)]
pub struct FireFx {
    pub particles: Vec<Particle>,
    interval_delta: f32,
    /// `Disabled` property (`+0x78`): stops emission only; live particles keep
    /// ageing and drawing.
    pub disabled: bool,
    /// World position of the owning flame sprite (playfield pixels). It only
    /// changes while the infernal is active, so a released flame burns out
    /// where it was.
    pub anchor: (f64, f64),
    rng: u32,
}

impl FireFx {
    pub fn new(seed: u32) -> Self {
        FireFx {
            particles: Vec::with_capacity(MAX_PARTICLES),
            interval_delta: 0.0,
            disabled: true,
            anchor: (0.0, 0.0),
            rng: seed.wrapping_mul(2_654_435_761).wrapping_add(1) | 1,
        }
    }

    /// `TGLFireFXManager.ClearParticles`: drop every particle.
    pub fn clear(&mut self) {
        self.particles.clear();
        self.interval_delta = 0.0;
    }

    fn random(&mut self) -> f32 {
        // xorshift32 mapped to [0, 1)
        let mut x = self.rng;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        self.rng = x;
        (x >> 8) as f32 / (1u32 << 24) as f32
    }

    /// `TGLFireFXManager.Progress`: the effect runs at `(|FireBurst| + 1)`
    /// times real time (`TGLFireFXManager.Progress`).
    pub fn step(&mut self, frame_dt: f32) {
        self.calc_fire((FIRE_BURST.abs() + 1.0) * frame_dt);
    }

    /// `CalcFire` (`TGLFireFXManager.CalcFire`).
    pub fn calc_fire(&mut self, dt: f32) {
        // Age, integrate (speed first, then position) and drop dead particles
        // by swapping in the last one, as the original does.
        let mut i = 0;
        while i < self.particles.len() {
            self.particles[i].time_to_live -= dt;
            if self.particles[i].time_to_live > 0.0 {
                let p = &mut self.particles[i];
                for ((speed, pos), dir) in p.speed.iter_mut().zip(&mut p.pos).zip(FIRE_DIR) {
                    *speed += dir * dt;
                    *pos += *speed * dt;
                }
                i += 1;
            } else {
                self.particles.swap_remove(i);
            }
        }
        if self.disabled {
            return;
        }
        // UseInterval = true: at most one particle per step, when the
        // accumulated interval exceeds 1; the fraction is kept.
        self.interval_delta += dt / PARTICLE_INTERVAL;
        if self.interval_delta > 1.0 {
            let frac = self.interval_delta.fract();
            if self.particles.len() < MAX_PARTICLES {
                let particle = self.spawn();
                self.particles.push(particle);
            }
            self.interval_delta = frac;
        }
    }

    fn spawn(&mut self) -> Particle {
        let x = (self.random() * 2.0 - 1.0) * FIRE_RADIUS;
        let y = (self.random() * 2.0 - 1.0) * FIRE_RADIUS;
        let z = (self.random() * 2.0 - 1.0) * FIRE_RADIUS + FIRE_CROWN;
        // Rotate around the Y axis by a random angle (`GLScene_RotateVector`).
        let angle = std::f32::consts::PI * self.random() * 2.0;
        let (s, c) = angle.sin_cos();
        let rx = s * z + c * x;
        let rz = c * z - s * x;
        let life = (self.random() * 0.5 + 0.5) * PARTICLE_LIFE;
        Particle {
            pos: [rx, y, rz],
            speed: INITIAL_DIR,
            alpha: FIRE_DENSITY,
            time_to_live: life,
            life_length: life,
        }
    }
}

/// Fan vertices of one particle relative to its centre, in the original's
/// order: seven rim points forming a closed hexagon (`TGLFireFXManager_Render`).
pub fn fan_rim(size: f32) -> [[f32; 2]; 7] {
    let (vx, vy) = (size, size);
    [
        [-vx, 0.0],
        [-vx * 0.5, vy],
        [vx * 0.5, vy],
        [vx, 0.0],
        [vx * 0.5, -vy],
        [-vx * 0.5, -vy],
        [-vx, 0.0],
    ]
}

#[cfg(test)]
mod tests {
    use super::*;

    fn run(fx: &mut FireFx, seconds: f32, fps: f32) {
        let steps = (seconds * fps) as usize;
        for _ in 0..steps {
            fx.step(1.0 / fps);
        }
    }

    #[test]
    fn disabled_emitter_never_spawns() {
        let mut fx = FireFx::new(1);
        run(&mut fx, 1.0, 60.0);
        assert!(fx.particles.is_empty());
    }

    #[test]
    fn enabled_emitter_reaches_a_bounded_steady_state() {
        let mut fx = FireFx::new(2);
        fx.disabled = false;
        run(&mut fx, 2.0, 60.0);
        assert!(!fx.particles.is_empty());
        assert!(fx.particles.len() <= MAX_PARTICLES);
        // One particle per 60 Hz frame, lifetime 1.5..3 sim seconds at 9x:
        // roughly 10..30 live particles.
        assert!(
            (8..=40).contains(&fx.particles.len()),
            "{}",
            fx.particles.len()
        );
    }

    #[test]
    fn particles_rise_and_fade() {
        let mut fx = FireFx::new(3);
        fx.disabled = false;
        run(&mut fx, 1.0, 60.0);
        for p in &fx.particles {
            assert!(p.speed[1] >= 1.0 - 1e-4);
            assert!(p.render_alpha() >= 0.0);
            assert!(p.pos[1] <= FIRE_RADIUS + 6.0);
            assert!(p.pos[0].abs() <= FIRE_RADIUS * 1.5);
        }
    }

    #[test]
    fn disabling_lets_existing_particles_burn_out() {
        let mut fx = FireFx::new(4);
        fx.disabled = false;
        run(&mut fx, 1.0, 60.0);
        fx.disabled = true;
        assert!(!fx.particles.is_empty());
        run(&mut fx, 1.0, 60.0);
        assert!(fx.particles.is_empty());
    }

    #[test]
    fn centre_alpha_matches_original_formula() {
        let p = Particle {
            pos: [0.0; 3],
            speed: [0.0; 3],
            alpha: 1.0,
            time_to_live: 1.5,
            life_length: 3.0,
        };
        assert!((p.render_alpha() - 1.5 / 9.0).abs() < 1e-6);
    }

    /// Software rasteriser of the same fans, used to eyeball the look against
    /// the original's job preview: `FIREFX_PNG=out.png cargo test --lib
    /// render_png -- --ignored`.
    #[test]
    #[ignore]
    fn render_png() {
        let Ok(path) = std::env::var("FIREFX_PNG") else {
            return;
        };
        const W: usize = 80;
        const H: usize = 60;
        let mut buf = vec![[0f32; 3]; W * H];
        let mut a = FireFx::new(7);
        let mut b = FireFx::new(8);
        a.disabled = false;
        b.disabled = false;
        for _ in 0..90 {
            a.step(1.0 / 60.0);
            b.step(1.0 / 60.0);
        }
        for (fx, anchor, outer) in [
            (&a, (30.0f32, 36.0f32), OUTER_RED),
            (&b, (32.0, 46.0), OUTER_GREEN),
        ] {
            for p in &fx.particles {
                let cx = anchor.0 + p.pos[0];
                let cy = anchor.1 - p.pos[1];
                let alpha = p.render_alpha().clamp(0.0, 1.0);
                let rim = fan_rim(PARTICLE_SIZE);
                for k in 0..6 {
                    let tri = [
                        ((cx, cy), (INNER_COLOR, alpha)),
                        ((cx + rim[k][0], cy - rim[k][1]), (outer, 0.0)),
                        ((cx + rim[k + 1][0], cy - rim[k + 1][1]), (outer, 0.0)),
                    ];
                    let (p0, p1, p2) = (tri[0].0, tri[1].0, tri[2].0);
                    let d = (p1.1 - p2.1) * (p0.0 - p2.0) + (p2.0 - p1.0) * (p0.1 - p2.1);
                    if d.abs() < 1e-6 {
                        continue;
                    }
                    for y in 0..H {
                        for x in 0..W {
                            let (px, py) = (x as f32 + 0.5, y as f32 + 0.5);
                            let l0 =
                                ((p1.1 - p2.1) * (px - p2.0) + (p2.0 - p1.0) * (py - p2.1)) / d;
                            let l1 =
                                ((p2.1 - p0.1) * (px - p2.0) + (p0.0 - p2.0) * (py - p2.1)) / d;
                            let l2 = 1.0 - l0 - l1;
                            if l0 < 0.0 || l1 < 0.0 || l2 < 0.0 {
                                continue;
                            }
                            let mut col = [0f32; 3];
                            let mut al = 0.0;
                            for (l, (_, (c, v))) in [l0, l1, l2].iter().zip(tri.iter()) {
                                for i in 0..3 {
                                    col[i] += l * c[i];
                                }
                                al += l * v;
                            }
                            for i in 0..3 {
                                buf[y * W + x][i] += col[i] * al;
                            }
                        }
                    }
                }
            }
        }
        let scale = 8usize;
        let mut img = image::RgbImage::new((W * scale) as u32, (H * scale) as u32);
        for y in 0..H * scale {
            for x in 0..W * scale {
                let c = buf[(y / scale) * W + x / scale];
                img.put_pixel(
                    x as u32,
                    y as u32,
                    image::Rgb([
                        (c[0].min(1.0) * 255.0) as u8,
                        (c[1].min(1.0) * 255.0) as u8,
                        (c[2].min(1.0) * 255.0) as u8,
                    ]),
                );
            }
        }
        img.save(path).unwrap();
    }
}
