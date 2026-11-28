//! Port-only ability previews for the job picker.
//!
//! The original setup screen only lists job names. The user asked for a small
//! preview of what the highlighted ability does, using the screenshots from the
//! mirrored WurmieMania web site (`site/www.michalfarkas.net/wurmiemania/pics`).
//!
//! The PNGs are embedded so a release binary does not depend on the `site/`
//! tree. Abilities the site does not illustrate fall back to a neutral
//! "no preview" panel in the UI.

use std::collections::HashMap;

use anyhow::Result;
use macroquad::prelude::{FilterMode, Texture2D};

use crate::assets::texture_from_png_bytes;
use crate::sim::settings::Job;

/// `(job, embedded screenshot)` pairs. The site has no picture for the
/// movement/defensive jobs that are missing here; the picker shows a neutral
/// fallback for those.
const PREVIEWS: &[(Job, &[u8])] = &[
    (
        Job::Traveller,
        include_bytes!("../assets/custom/previews/walker.png"),
    ),
    (
        Job::Killer,
        include_bytes!("../assets/custom/previews/killer.png"),
    ),
    (
        Job::LaserShooter,
        include_bytes!("../assets/custom/previews/laser.png"),
    ),
    (
        Job::Infernal,
        include_bytes!("../assets/custom/previews/infernal.png"),
    ),
    (
        Job::RocketLauncher,
        include_bytes!("../assets/custom/previews/rocket.png"),
    ),
    (
        Job::AtomicBomber,
        include_bytes!("../assets/custom/previews/atomic.png"),
    ),
    (
        Job::Repeller,
        include_bytes!("../assets/custom/previews/repeller.png"),
    ),
    (
        Job::Teleporter,
        include_bytes!("../assets/custom/previews/teleporter.png"),
    ),
    (
        Job::VirusInfester,
        include_bytes!("../assets/custom/previews/virus.png"),
    ),
    (
        Job::VirusController,
        include_bytes!("../assets/custom/previews/viruses2.png"),
    ),
    (
        Job::Multiplier,
        include_bytes!("../assets/custom/previews/multiplier.png"),
    ),
    (
        Job::Reproducer,
        include_bytes!("../assets/custom/previews/reproducer.png"),
    ),
    (
        Job::Erector,
        include_bytes!("../assets/custom/previews/erector.png"),
    ),
    (
        Job::Shooter,
        include_bytes!("../assets/custom/previews/shooter.png"),
    ),
    (
        Job::Thicker,
        include_bytes!("../assets/custom/previews/thicker.png"),
    ),
];

pub struct PreviewAssets {
    textures: HashMap<Job, Texture2D>,
}

impl PreviewAssets {
    /// Decode every embedded preview. Must run inside an active macroquad
    /// context, like the rest of asset loading.
    pub fn load() -> Result<Self> {
        let mut textures = HashMap::new();
        for (job, bytes) in PREVIEWS {
            let sprite = texture_from_png_bytes(bytes)?;
            sprite.set_filter(FilterMode::Linear);
            textures.insert(*job, sprite.texture);
        }
        Ok(Self { textures })
    }

    pub fn get(&self, job: Job) -> Option<&Texture2D> {
        self.textures.get(&job)
    }

    pub fn contains(&self, job: Job) -> bool {
        self.textures.contains_key(&job)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn every_embedded_preview_decodes() {
        for (job, bytes) in PREVIEWS {
            let image = image::load_from_memory(bytes)
                .unwrap_or_else(|err| panic!("{job:?} preview does not decode: {err}"));
            assert!(image.width() > 0 && image.height() > 0, "{job:?}");
        }
    }

    #[test]
    fn previews_cover_the_illustrated_jobs() {
        let jobs: Vec<Job> = PREVIEWS.iter().map(|(job, _)| *job).collect();
        for job in [
            Job::Traveller,
            Job::Killer,
            Job::LaserShooter,
            Job::Infernal,
            Job::RocketLauncher,
            Job::AtomicBomber,
            Job::Repeller,
            Job::Teleporter,
            Job::VirusInfester,
            Job::VirusController,
            Job::Multiplier,
            Job::Reproducer,
            Job::Erector,
            Job::Shooter,
            Job::Thicker,
        ] {
            assert!(jobs.contains(&job), "{job:?} has no preview");
        }
    }

    #[test]
    fn abilities_without_site_art_are_left_to_the_neutral_fallback() {
        for job in [
            Job::Speeder,
            Job::Stopper,
            Job::Pauser,
            Job::Reverser,
            Job::Warper,
            Job::Random,
        ] {
            assert!(
                !PREVIEWS.iter().any(|(candidate, _)| *candidate == job),
                "{job:?} unexpectedly has a preview"
            );
        }
    }
}
