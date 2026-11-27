//! Asset preparation tool.
//!
//! Converts the extracted original BMPs into PNGs under `game/assets/`,
//! preserving 24-bit RGB exactly, and writes `assets/manifest.ron` with
//! dimensions, original bit depth, alpha/colour-key metadata, and glyph
//! metrics. It also parses and validates the DAT files through the typed
//! `dat` module.
//!
//! Usage (from `game/`):
//!
//! ```text
//! cargo run --bin prepare_assets
//! cargo run --bin prepare_assets -- --source ../assets/original --out assets
//! ```

use std::collections::{BTreeMap, HashMap};
use std::fs;
use std::path::{Path, PathBuf};

use anyhow::{bail, Context, Result};
use image::{ImageFormat, RgbImage, RgbaImage};

use wurmiemania::assets::{AssetEntry, AssetManifest, FrameInfo, GlyphMeta, ManifestStats};
use wurmiemania::bmp::Bitmap;
use wurmiemania::dat::DatBundle;
use wurmiemania::font::glyph_char_for_stem;

fn main() -> Result<()> {
    let options = Options::parse()?;
    if options.help {
        print_help();
        return Ok(());
    }

    if !options.source.is_dir() {
        bail!(
            "source directory does not exist: {}",
            options.source.display()
        );
    }
    fs::create_dir_all(&options.out)
        .with_context(|| format!("creating {}", options.out.display()))?;

    for category in ["gfx", "items"] {
        let dir = options.out.join(category);
        if dir.exists() {
            fs::remove_dir_all(&dir).with_context(|| format!("cleaning {}", dir.display()))?;
        }
        fs::create_dir_all(&dir).with_context(|| format!("creating {}", dir.display()))?;
    }

    // Parse the DAT files through the same typed loader the game uses. This
    // validates the record layout and gives us useful cross-reference checks.
    let dat_dir = options.source.join("dat");
    let data = DatBundle::load(&dat_dir)
        .with_context(|| format!("loading DAT files from {}", dat_dir.display()))?;
    println!("DAT: {}", data.summary());

    let mut entries = Vec::new();
    let mut stats = ManifestStats::default();
    let mut key_histogram: HashMap<String, u32> = HashMap::new();

    for (category, subdir) in [("gfx", "gfx"), ("items", "items")] {
        let source_dir = options.source.join(subdir);
        let mut files = bmp_files(&source_dir)?;
        files.sort();
        println!("{category}: {} BMP files", files.len());

        for (index, path) in files.iter().enumerate() {
            let stem = path
                .file_stem()
                .and_then(|value| value.to_str())
                .with_context(|| format!("non-UTF-8 file name: {}", path.display()))?
                .to_string();
            let bytes = fs::read(path).with_context(|| format!("reading {}", path.display()))?;
            let bitmap = wurmiemania::bmp::decode(&bytes)
                .with_context(|| format!("decoding {}", path.display()))?;

            let has_alpha = bitmap.source_bpp == 32 && bitmap.alpha_used;
            // Solid images (the cRRGGBB_sa player-colour swatches and the
            // blank frame) must stay opaque: keying their top-left colour
            // would erase the whole image.
            let color_key = if has_alpha || bitmap.is_solid() {
                None
            } else {
                Some(bitmap.top_left_rgb())
            };

            let png_relative = format!("{category}/{stem}.png");
            let png_path = options.out.join(&png_relative);
            if has_alpha {
                save_rgba(&png_path, &bitmap)?;
            } else {
                save_rgb(&png_path, &bitmap)?;
            }

            let glyph = if category == "items" {
                make_glyph(&stem, &bitmap)
            } else {
                None
            };
            let label = category == "items" && has_alpha && glyph.is_none();

            if category == "gfx" {
                if let Some([r, g, b]) = color_key {
                    let key = format!("#{r:02X}{g:02X}{b:02X}");
                    *key_histogram.entry(key).or_insert(0) += 1;
                }
            }

            if category == "gfx" {
                stats.gfx_count += 1;
            } else {
                stats.item_count += 1;
                if has_alpha {
                    stats.items_with_alpha += 1;
                } else {
                    stats.items_without_alpha += 1;
                }
            }

            entries.push(AssetEntry {
                name: stem,
                category: category.to_string(),
                png: png_relative,
                width: bitmap.width,
                height: bitmap.height,
                source_bpp: bitmap.source_bpp,
                has_alpha,
                color_key,
                glyph,
                label,
            });

            if (index + 1) % 50 == 0 {
                println!("  {}/{}", index + 1, files.len());
            }
        }
    }

    let mut color_key_histogram: Vec<(String, u32)> = key_histogram.into_iter().collect();
    color_key_histogram.sort_by(|a, b| b.1.cmp(&a.1).then_with(|| a.0.cmp(&b.0)));
    stats.color_key_histogram = color_key_histogram;

    let missing_sounds = check_missing(
        &options.source.join("snd"),
        data.sounds.iter().map(|sound| sound.file.as_str()),
    );
    let missing_music = check_missing(
        &options.source.join("music"),
        data.music.iter().map(|music| music.file.as_str()),
    );
    let gfx_stems: std::collections::HashSet<&str> = entries
        .iter()
        .filter(|entry| entry.category == "gfx")
        .map(|entry| entry.name.as_str())
        .collect();
    let missing_preload: Vec<&str> = data
        .preload
        .iter()
        .map(|entry| entry.name.as_str())
        .filter(|name| !gfx_stems.contains(name))
        .collect();

    println!(
        "cross-reference: {} missing sound files, {} missing music files; {} preload names have no exact gfx stem (preload uses GLScene object names, so this is expected)",
        missing_sounds.len(),
        missing_music.len(),
        missing_preload.len()
    );
    if !missing_sounds.is_empty() {
        println!("  missing sounds: {missing_sounds:?}");
    }
    if !missing_music.is_empty() {
        println!("  missing music: {missing_music:?}");
    }
    if !missing_preload.is_empty() {
        let sample = &missing_preload[..missing_preload.len().min(12)];
        println!(
            "  first preload names without an exact gfx stem: {sample:?}{}",
            if missing_preload.len() > sample.len() {
                " ..."
            } else {
                ""
            }
        );
    }

    let notes = vec![
        "gfx/*.bmp are all uncompressed 24-bit BI_RGB. Their transparency colour is the top-left pixel; most are #000000, but some sprites use red or cyan so their black outlines stay visible. The PNGs preserve the original RGB exactly and the manifest stores the key. Fully solid images are left opaque because a colour key would erase them.".to_string(),
        "items/*.bmp are 24-bit or 32-bit BI_RGB. The 32-bit files store meaningful non-premultiplied alpha in the fourth byte even though BI_RGB does not define alpha; those PNGs are written as RGBA. The alpha channel contains 0, 255, and antialiased values. The 24-bit cRRGGBB_sa colour swatches are solid and therefore stored opaque.".to_string(),
        "items/*_sa.bmp are individual pre-rendered text images, not a packed atlas. Single-character files map to UPPERCASE glyphs (a_sa contains `A`); multi-character files are labels such as press_a_key.".to_string(),
        "Glyph advances and the original font metrics were not shipped; `advance` is estimated from the tight alpha bbox. Unsupported characters fall back to macroquad's built-in font.".to_string(),
        format!("DAT: {}", data.summary()),
        format!(
            "Cross-reference: {} missing sounds, {} missing tracker modules. preload.dat names are GLScene object names, not always direct gfx stems, so {} names without an exact BMP match is expected.",
            missing_sounds.len(),
            missing_music.len(),
            missing_preload.len()
        ),
    ];

    let manifest = AssetManifest {
        format_version: 1,
        generated_by: "prepare_assets (WurmieMania Rust port)".to_string(),
        source: fs::canonicalize(&options.source)
            .unwrap_or_else(|_| options.source.clone())
            .display()
            .to_string(),
        frame: FrameInfo::original(),
        notes,
        stats,
        entries,
    };

    let manifest_path = options.out.join("manifest.ron");
    let pretty = ron::ser::PrettyConfig::default()
        .new_line("\n".to_string())
        .indentor("  ".to_string());
    let text =
        ron::ser::to_string_pretty(&manifest, pretty).context("serializing asset manifest")?;
    fs::write(&manifest_path, text)
        .with_context(|| format!("writing {}", manifest_path.display()))?;

    println!(
        "wrote {} ({} entries) to {}",
        manifest_path.display(),
        manifest.entries.len(),
        options.out.display()
    );
    Ok(())
}

fn make_glyph(stem: &str, bitmap: &Bitmap) -> Option<GlyphMeta> {
    let ch = glyph_char_for_stem(stem)?;
    let (x, y, w, h) = bitmap.alpha_bbox(8)?;
    Some(GlyphMeta {
        ch,
        x,
        y,
        w,
        h,
        source_height: bitmap.height,
        // The original advance table is not in the distribution. A one-pixel
        // gap plus the tight bbox gives reasonable spacing for the scaffold.
        advance: w as f32 + 1.0,
    })
}

fn bmp_files(dir: &Path) -> Result<Vec<PathBuf>> {
    let mut out = Vec::new();
    for entry in fs::read_dir(dir).with_context(|| format!("listing {}", dir.display()))? {
        let path = entry?.path();
        if path
            .extension()
            .and_then(|value| value.to_str())
            .is_some_and(|ext| ext.eq_ignore_ascii_case("bmp"))
        {
            out.push(path);
        }
    }
    Ok(out)
}

fn save_rgb(path: &Path, bitmap: &Bitmap) -> Result<()> {
    let mut rgb = Vec::with_capacity(bitmap.width as usize * bitmap.height as usize * 3);
    for pixel in bitmap.rgba.chunks_exact(4) {
        rgb.extend_from_slice(&pixel[0..3]);
    }
    let image = RgbImage::from_raw(bitmap.width, bitmap.height, rgb)
        .with_context(|| format!("building RGB image for {}", path.display()))?;
    image
        .save_with_format(path, ImageFormat::Png)
        .with_context(|| format!("writing {}", path.display()))
}

fn save_rgba(path: &Path, bitmap: &Bitmap) -> Result<()> {
    let image = RgbaImage::from_raw(bitmap.width, bitmap.height, bitmap.rgba.clone())
        .with_context(|| format!("building RGBA image for {}", path.display()))?;
    image
        .save_with_format(path, ImageFormat::Png)
        .with_context(|| format!("writing {}", path.display()))
}

fn check_missing<'a>(dir: &Path, names: impl Iterator<Item = &'a str>) -> Vec<String> {
    let mut missing = BTreeMap::new();
    for name in names {
        if !dir.join(name).is_file() {
            missing.insert(name.to_string(), ());
        }
    }
    missing.into_keys().collect()
}

struct Options {
    source: PathBuf,
    out: PathBuf,
    help: bool,
}

impl Options {
    fn parse() -> Result<Self> {
        let defaults = PathBuf::from(env!("CARGO_MANIFEST_DIR"));
        let mut options = Self {
            source: defaults.join("../assets/original"),
            out: defaults.join("assets"),
            help: false,
        };

        let mut args = std::env::args().skip(1);
        while let Some(arg) = args.next() {
            match arg.as_str() {
                "--source" => {
                    let value = args.next().context("--source needs a value")?;
                    options.source = PathBuf::from(value);
                }
                "--out" => {
                    let value = args.next().context("--out needs a value")?;
                    options.out = PathBuf::from(value);
                }
                "--help" | "-h" => options.help = true,
                other => bail!("unknown argument {other:?}; use --help"),
            }
        }

        Ok(options)
    }
}

fn print_help() {
    println!(
        "prepare_assets — convert WurmieMania BMPs to PNG + manifest.ron\n\
         \n\
         Options:\n\
           --source <dir>   extracted original assets (default: ../assets/original)\n\
           --out <dir>      output assets directory (default: assets)\n\
           -h, --help       show this help"
    );
}
