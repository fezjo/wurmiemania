//! Parsers for the original CRLF-delimited `*.dat` configuration files.
//!
//! The DAT files are not INI files: they are flat sequences of values, one
//! value per CRLF-terminated line. The meaning of each position is fixed by
//! the original Delphi code. This module turns them into typed structs so the
//! rest of the Rust port never has to index raw string slices.
//!
//! Layouts recovered from the distribution:
//!
//! | file              | fields per record | layout                                   |
//! |-------------------|-------------------|------------------------------------------|
//! | `keys.dat`        | 2                 | `virtual_key_code`, `name`               |
//! | `menu_items.dat`  | 3                 | `name`, `x`, `y`                         |
//! | `sounds.dat`      | 2                 | `id`, `file`                             |
//! | `preload.dat`     | 2                 | `texture_name`, `package_name`           |
//! | `music.dat`       | 6                 | `id`, `file`, `param1`, `param2`, `seconds`, `blank` |
//!
//! `music.dat` records end with an empty line. The final record in the
//! distributed file has no trailing newline, so the parser pads the last
//! record when needed.

use std::fs;
use std::path::Path;

use anyhow::{bail, Context, Result};
use serde::{Deserialize, Serialize};

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct KeyBinding {
    /// Windows virtual-key code as written in the original file.
    pub code: u32,
    /// Internal name such as `a`, `f1`, `kleft`, or `num0`.
    pub name: String,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct MenuItem {
    /// Label texture stem, for example `press_a_key`.
    pub name: String,
    pub x: i32,
    pub y: i32,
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
    /// Meaning not yet confirmed. Values observed: 1 or 2.
    pub param1: u32,
    /// Meaning not yet confirmed. Values observed: 2 or 3.
    pub param2: u32,
    /// Track length in seconds according to the original file.
    pub duration_secs: u32,
    /// Trailing blank field; preserved so the round-trip layout is visible.
    pub reserved: String,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct PreloadEntry {
    /// Texture stem, for example `logo` or `cherry1`.
    pub name: String,
    /// Original GLScene texture package, for example `GLMLshots`.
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

    /// Find the MP3 file associated with a numeric sound id.
    pub fn sound_file(&self, id: u32) -> Option<&str> {
        self.sounds
            .iter()
            .find(|sound| sound.id == id)
            .map(|sound| sound.file.as_str())
    }

    /// Find a sound record by its MP3 file name.
    pub fn sound_by_file(&self, file: &str) -> Option<&SoundDef> {
        self.sounds.iter().find(|sound| sound.file == file)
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

/// Split CRLF text into records of `fields_per_record` non-empty lines.
/// A final short record is padded only when `pad_last` is true (used by
/// `music.dat`, whose final blank separator is absent).
fn records(text: &str, fields_per_record: usize, pad_last: bool) -> Result<Vec<Vec<String>>> {
    let mut lines: Vec<String> = text
        .lines()
        .map(|line| line.trim_end_matches('\r').to_string())
        .collect();

    // Remove a single trailing empty line, if present. Internal empty lines
    // are significant (music.dat uses one as the record terminator).
    if lines.last().is_some_and(|line| line.is_empty()) {
        lines.pop();
    }

    if !pad_last && lines.len() % fields_per_record != 0 {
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
            x: parse_i32(&record[1], "menu x")?,
            y: parse_i32(&record[2], "menu y")?,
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
        // A padded record that is entirely blank is an artifact of the final
        // separator; skip it.
        if record.iter().all(|field| field.is_empty()) {
            continue;
        }
        out.push(MusicDef {
            id: parse_u32(&record[0], "music id")?,
            file: record[1].clone(),
            param1: parse_u32(&record[2], "music param1")?,
            param2: parse_u32(&record[3], "music param2")?,
            duration_secs: parse_u32(&record[4], "music duration")?,
            reserved: record[5].clone(),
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
        assert_eq!((items[1].x, items[1].y), (106, 18));
    }

    #[test]
    fn parses_music_without_final_blank() {
        let text = "1\r\ntrack.xm\r\n2\r\n3\r\n42\r\n\r\n2\r\ntrack2.mod\r\n1\r\n2\r\n47";
        let music = parse_music(text).unwrap();
        assert_eq!(music.len(), 2);
        assert_eq!(music[0].file, "track.xm");
        assert_eq!(music[0].duration_secs, 42);
        assert_eq!(music[1].file, "track2.mod");
        assert_eq!(music[1].reserved, "");
    }

    #[test]
    fn rejects_truncated_pairs() {
        assert!(parse_keys("65\r\na\r\n66\r\n").is_err());
    }
}
