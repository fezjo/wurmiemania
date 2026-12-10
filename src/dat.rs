//! Parsers for the five CRLF-delimited data files (`02_config_data_assets.md`):
//! one value per line, fixed field order per record.
//!
//! | file             | lines per record | fields                                       |
//! |------------------|------------------|----------------------------------------------|
//! | `keys.dat`       | 2                | key code, name                               |
//! | `menu_items.dat` | 3                | name, width, height                          |
//! | `sounds.dat`     | 2                | id, file                                     |
//! | `preload.dat`    | 2                | texture name, material library               |
//! | `music.dat`      | 6                | id, file, fade-in, fade-out, duration, blank |
//!
//! The last `music.dat` record has no trailing blank line, so the parser pads it.

use std::fs;
use std::path::Path;

use anyhow::{bail, Context, Result};
use serde::{Deserialize, Serialize};

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct KeyBinding {
    /// Key code as written in the file (ASCII for punctuation, see `15_deviations.md`).
    pub code: u32,
    /// Display name such as `a`, `f1`, `kleft`, or `num0`.
    pub name: String,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct MenuItem {
    /// Label texture stem, for example `press_a_key`.
    pub name: String,
    pub width: i32,
    pub height: i32,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct SoundDef {
    pub id: u32,
    pub file: String,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct MusicDef {
    pub id: u32,
    pub file: String,
    /// Seconds of the volume slide up when the track starts.
    pub fade_in: u32,
    /// Seconds of the slide down at the end.
    pub fade_out: u32,
    /// Seconds after which the track is cut and faded out.
    pub duration_secs: u32,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct PreloadEntry {
    /// Texture name, for example `logo` or `cherry1`.
    pub name: String,
    /// Material library, for example `GLMLshots`.
    pub package: String,
}

#[derive(Debug, Clone, Default)]
pub struct DatBundle {
    pub keys: Vec<KeyBinding>,
    pub menu_items: Vec<MenuItem>,
    pub sounds: Vec<SoundDef>,
    pub music: Vec<MusicDef>,
    pub preload: Vec<PreloadEntry>,
}

impl DatBundle {
    /// Load all five DAT files from a directory (normally `assets/original/dat`).
    pub fn load(dat_dir: &Path) -> Result<Self> {
        Ok(Self {
            keys: parse_keys(&read_dat(&dat_dir.join("keys.dat"))?).context("parsing keys.dat")?,
            menu_items: parse_menu_items(&read_dat(&dat_dir.join("menu_items.dat"))?)
                .context("parsing menu_items.dat")?,
            sounds: parse_sounds(&read_dat(&dat_dir.join("sounds.dat"))?)
                .context("parsing sounds.dat")?,
            music: parse_music(&read_dat(&dat_dir.join("music.dat"))?)
                .context("parsing music.dat")?,
            preload: parse_preload(&read_dat(&dat_dir.join("preload.dat"))?)
                .context("parsing preload.dat")?,
        })
    }

    /// Human-readable summary used by the debug HUD.
    pub fn summary(&self) -> String {
        format!(
            "dat: {} keys, {} menu, {} sounds, {} music, {} preload",
            self.keys.len(),
            self.menu_items.len(),
            self.sounds.len(),
            self.music.len(),
            self.preload.len()
        )
    }
}

fn read_dat(path: &Path) -> Result<String> {
    fs::read_to_string(path).with_context(|| format!("reading {}", path.display()))
}

/// Split CRLF text into records of `fields_per_record` lines. A short final
/// record is padded only when `pad_last` is true (`music.dat`).
fn records(text: &str, fields_per_record: usize, pad_last: bool) -> Result<Vec<Vec<String>>> {
    let mut lines: Vec<String> = text
        .lines()
        .map(|line| line.trim_end_matches('\r').to_string())
        .collect();

    // Internal empty lines are significant (`music.dat` record terminator).
    if lines.last().is_some_and(|line| line.is_empty()) {
        lines.pop();
    }

    if !pad_last && !lines.len().is_multiple_of(fields_per_record) {
        bail!(
            "expected a multiple of {fields_per_record} fields, found {} lines",
            lines.len()
        );
    }

    let mut out = Vec::new();
    for chunk in lines.chunks(fields_per_record) {
        let mut record = chunk.to_vec();
        if pad_last {
            while record.len() < fields_per_record {
                record.push(String::new());
            }
        }
        out.push(record);
    }
    Ok(out)
}

fn parse_u32(value: &str, what: &str) -> Result<u32> {
    value
        .trim()
        .parse::<u32>()
        .with_context(|| format!("invalid {what}: {value:?}"))
}

fn parse_i32(value: &str, what: &str) -> Result<i32> {
    value
        .trim()
        .parse::<i32>()
        .with_context(|| format!("invalid {what}: {value:?}"))
}

pub fn parse_keys(text: &str) -> Result<Vec<KeyBinding>> {
    let mut out = Vec::new();
    for record in records(text, 2, false)? {
        out.push(KeyBinding {
            code: parse_u32(&record[0], "key code")?,
            name: record[1].clone(),
        });
    }
    Ok(out)
}

pub fn parse_menu_items(text: &str) -> Result<Vec<MenuItem>> {
    let mut out = Vec::new();
    for record in records(text, 3, false)? {
        out.push(MenuItem {
            name: record[0].clone(),
            width: parse_i32(&record[1], "menu width")?,
            height: parse_i32(&record[2], "menu height")?,
        });
    }
    Ok(out)
}

pub fn parse_sounds(text: &str) -> Result<Vec<SoundDef>> {
    let mut out = Vec::new();
    for record in records(text, 2, false)? {
        out.push(SoundDef {
            id: parse_u32(&record[0], "sound id")?,
            file: record[1].clone(),
        });
    }
    Ok(out)
}

pub fn parse_music(text: &str) -> Result<Vec<MusicDef>> {
    let mut out = Vec::new();
    for record in records(text, 6, true)? {
        if record.iter().all(|field| field.is_empty()) {
            continue;
        }
        out.push(MusicDef {
            id: parse_u32(&record[0], "music id")?,
            file: record[1].clone(),
            fade_in: parse_u32(&record[2], "music fade-in")?,
            fade_out: parse_u32(&record[3], "music fade-out")?,
            duration_secs: parse_u32(&record[4], "music duration")?,
        });
    }
    Ok(out)
}

pub fn parse_preload(text: &str) -> Result<Vec<PreloadEntry>> {
    let mut out = Vec::new();
    for record in records(text, 2, false)? {
        out.push(PreloadEntry {
            name: record[0].clone(),
            package: record[1].clone(),
        });
    }
    Ok(out)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn parses_keys_with_crlf() {
        let keys = parse_keys("65\r\na\r\n66\r\nb\r\n").unwrap();
        assert_eq!(keys.len(), 2);
        assert_eq!(
            keys[0],
            KeyBinding {
                code: 65,
                name: "a".into()
            }
        );
        assert_eq!(
            keys[1],
            KeyBinding {
                code: 66,
                name: "b".into()
            }
        );
    }

    #[test]
    fn parses_menu_items() {
        let items = parse_menu_items("empty\r\n16\r\n16\r\npress_a_key\r\n106\r\n18\r\n").unwrap();
        assert_eq!(items.len(), 2);
        assert_eq!(items[1].name, "press_a_key");
        assert_eq!((items[1].width, items[1].height), (106, 18));
    }

    #[test]
    fn parses_music_without_final_blank() {
        let text = "1\r\ntrack.xm\r\n2\r\n3\r\n42\r\n\r\n2\r\ntrack2.mod\r\n1\r\n2\r\n47";
        let music = parse_music(text).unwrap();
        assert_eq!(music.len(), 2);
        assert_eq!(music[0].file, "track.xm");
        assert_eq!(music[0].duration_secs, 42);
        assert_eq!(music[1].file, "track2.mod");
        assert_eq!(music[1].duration_secs, 47);
    }

    #[test]
    fn shipped_files_have_original_record_counts() {
        let dir = crate::config::original_root().join("dat");
        if !dir.is_dir() {
            return;
        }
        let d = DatBundle::load(&dir).unwrap();
        assert_eq!(
            (
                d.keys.len(),
                d.menu_items.len(),
                d.sounds.len(),
                d.music.len(),
                d.preload.len()
            ),
            (93, 234, 42, 20, 176)
        );
    }

    #[test]
    fn rejects_truncated_pairs() {
        assert!(parse_keys("65\r\na\r\n66\r\n").is_err());
    }
}
