//! Delphi-compatible pseudo-random generator.
//!
//! The original uses the Delphi RTL `Random` LCG:
//!
//! ```text
//! seed = seed * 0x08088405 + 1
//! result = (u64(seed) * u64(range)) >> 32
//! ```
//!
//! The seed is a 32-bit global (`0x8c2008`) set from the clock; the port seeds
//! from the clock too.

#[derive(Debug, Clone)]
pub struct DelphiRng {
    seed: u32,
}

impl DelphiRng {
    pub fn new(seed: u32) -> Self {
        Self { seed }
    }

    pub fn from_time() -> Self {
        // `SystemTime::now` panics on wasm32-unknown-unknown; miniquad's clock works everywhere.
        #[cfg(target_arch = "wasm32")]
        let now = std::time::Duration::from_secs_f64(macroquad::miniquad::date::now());
        #[cfg(not(target_arch = "wasm32"))]
        let now = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH)
            .unwrap_or_default();
        Self::new(now.subsec_nanos() ^ now.as_secs() as u32 ^ 0x9e37_79b9)
    }

    /// Delphi `Random(range)` (`Random(n)`): always advances the seed, so
    /// `range(0)` returns 0 and still consumes a step.
    pub fn range(&mut self, range: u32) -> u32 {
        self.seed = self.seed.wrapping_mul(0x0808_8405).wrapping_add(1);
        ((self.seed as u64 * range as u64) >> 32) as u32
    }

    pub fn seed(&self) -> u32 {
        self.seed
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn produces_expected_sequence_for_zero_seed() {
        let mut rng = DelphiRng::new(0);
        // seed=1 -> 0, seed=0x08088406 -> ...
        assert_eq!(rng.range(10), 0);
        assert_eq!(rng.seed(), 1);
        assert_eq!(rng.range(10), 0);
        assert_eq!(rng.seed(), 0x0808_8406);
    }

    #[test]
    fn range_zero_returns_zero_and_advances_the_seed() {
        let mut rng = DelphiRng::new(0);
        assert_eq!(rng.range(0), 0);
        assert_eq!(rng.seed(), 1);
    }

    #[test]
    fn range_is_bounded() {
        let mut rng = DelphiRng::new(123);
        for _ in 0..1000 {
            assert!(rng.range(20) < 20);
        }
    }
}
