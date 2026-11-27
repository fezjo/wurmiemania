//! Delphi-compatible pseudo-random generator.
//!
//! The original uses the Delphi RTL `Random` LCG:
//!
//! ```text
//! seed = seed * 0x08088405 + 1
//! result = (u64(seed) * u64(range)) >> 32
//! ```
//!
//! The seed is a 32-bit global. The game does not expose it, so the port uses
//! the same algorithm with a seed derived from the clock unless a fixed seed
//! is requested.

#[derive(Debug, Clone)]
pub struct DelphiRng {
    seed: u32,
}

impl DelphiRng {
    pub fn new(seed: u32) -> Self {
        Self { seed }
    }

    pub fn from_time() -> Self {
        let now = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH)
            .unwrap_or_default();
        Self::new(now.subsec_nanos() ^ now.as_secs() as u32 ^ 0x9e37_79b9)
    }

    /// Equivalent to Delphi `Random(range)`, returning 0..range-1.
    pub fn range(&mut self, range: u32) -> u32 {
        if range == 0 {
            return 0;
        }
        self.seed = self.seed.wrapping_mul(0x0808_8405).wrapping_add(1);
        ((self.seed as u64 * range as u64) >> 32) as u32
    }

    /// Delphi `Random(2) == 0` with a boolean result.
    pub fn bool(&mut self) -> bool {
        self.range(2) == 0
    }

    /// Uniform float in [0, 1). Not part of the original but useful for
    /// presentation-only randomness.
    pub fn f32(&mut self) -> f32 {
        self.range(1 << 24) as f32 / (1u32 << 24) as f32
    }

    pub fn shuffle<T>(&mut self, slice: &mut [T]) {
        if slice.len() < 2 {
            return;
        }
        for i in (1..slice.len()).rev() {
            let j = self.range(i as u32 + 1) as usize;
            slice.swap(i, j);
        }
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
    fn range_is_bounded() {
        let mut rng = DelphiRng::new(123);
        for _ in 0..1000 {
            assert!(rng.range(20) < 20);
        }
    }
}
