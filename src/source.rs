//! Where file bytes come from.
//!
//! Native builds read straight from the disk (and the settings file is an
//! ordinary file). The browser has no filesystem, so there:
//!
//! * everything under the asset root (`assets/...`) comes from one in-memory
//!   bundle, `assets/bundle.bin`, fetched once at startup by [`init`];
//! * any other path (the user's settings file) lives in the browser's
//!   `localStorage`, keyed by the path string.
//!
//! Callers keep using ordinary paths (`config::assets_root().join(...)`), so
//! the rest of the game does not know which world it runs in. Sound effects
//! and music are not in the bundle: the web audio backend fetches them by URL.

#[cfg(not(target_arch = "wasm32"))]
mod native {
    use std::io;
    use std::path::Path;

    pub fn read(path: &Path) -> io::Result<Vec<u8>> {
        std::fs::read(path)
    }

    pub fn read_to_string(path: &Path) -> io::Result<String> {
        std::fs::read_to_string(path)
    }

    pub fn write(path: &Path, bytes: &[u8]) -> io::Result<()> {
        std::fs::write(path, bytes)
    }

    pub fn is_file(path: &Path) -> bool {
        path.is_file()
    }

    /// Names of the files directly inside `dir` (empty when it is missing).
    pub fn list_files(dir: &Path) -> Vec<String> {
        let Ok(entries) = std::fs::read_dir(dir) else {
            return Vec::new();
        };
        entries
            .flatten()
            .filter_map(|e| e.file_name().into_string().ok())
            .collect()
    }
}

#[cfg(not(target_arch = "wasm32"))]
pub use native::{is_file, list_files, read, read_to_string, write};

#[cfg(target_arch = "wasm32")]
pub use web::{init, is_file, list_files, read, read_to_string, write};

#[cfg(target_arch = "wasm32")]
mod web {
    use std::collections::HashMap;
    use std::io;
    use std::path::Path;
    use std::sync::Mutex;

    use crate::config;

    static BUNDLE: Mutex<Option<HashMap<String, Vec<u8>>>> = Mutex::new(None);

    extern "C" {
        /// Returns the value length, or -1 when the key is absent. Copies at
        /// most `cap` bytes to `out`.
        fn wm_storage_get(key: *const u8, key_len: usize, out: *mut u8, cap: usize) -> i32;
        fn wm_storage_set(key: *const u8, key_len: usize, val: *const u8, val_len: usize);
    }

    fn key(path: &Path) -> String {
        path.to_string_lossy().replace('\\', "/")
    }

    /// `Some(relative name)` when the path is inside the asset root.
    fn asset_key(path: &Path) -> Option<String> {
        let k = key(path);
        let root = key(&config::assets_root());
        k.strip_prefix(&format!("{root}/")).map(str::to_string)
    }

    /// Fetch and unpack `assets/bundle.bin`: repeated records of
    /// `u16 name_len, name, u32 data_len, data` (little endian).
    pub async fn init() -> anyhow::Result<()> {
        let url = format!("{}/bundle.bin", key(&config::assets_root()));
        let bytes = macroquad::file::load_file(&url)
            .await
            .map_err(|e| anyhow::anyhow!("fetching {url}: {e}"))?;
        let mut files = HashMap::new();
        let mut at = 0usize;
        while at < bytes.len() {
            let mut take = |n: usize| -> anyhow::Result<&[u8]> {
                let s = bytes
                    .get(at..at + n)
                    .ok_or_else(|| anyhow::anyhow!("truncated bundle"))?;
                at += n;
                Ok(s)
            };
            let nl = u16::from_le_bytes(take(2)?.try_into()?) as usize;
            let name = String::from_utf8(take(nl)?.to_vec())?;
            let dl = u32::from_le_bytes(take(4)?.try_into()?) as usize;
            files.insert(name, take(dl)?.to_vec());
        }
        *BUNDLE.lock().unwrap() = Some(files);
        Ok(())
    }

    fn not_found(path: &Path) -> io::Error {
        io::Error::new(
            io::ErrorKind::NotFound,
            format!("{}: not found", path.display()),
        )
    }

    pub fn read(path: &Path) -> io::Result<Vec<u8>> {
        if let Some(name) = asset_key(path) {
            let guard = BUNDLE.lock().unwrap();
            return guard
                .as_ref()
                .and_then(|b| b.get(&name))
                .cloned()
                .ok_or_else(|| not_found(path));
        }
        let k = key(path);
        let mut buf = vec![0u8; 64 * 1024];
        let n = unsafe { wm_storage_get(k.as_ptr(), k.len(), buf.as_mut_ptr(), buf.len()) };
        if n < 0 {
            return Err(not_found(path));
        }
        let n = n as usize;
        if n > buf.len() {
            buf = vec![0u8; n];
            unsafe { wm_storage_get(k.as_ptr(), k.len(), buf.as_mut_ptr(), buf.len()) };
        }
        buf.truncate(n);
        Ok(buf)
    }

    pub fn read_to_string(path: &Path) -> io::Result<String> {
        String::from_utf8(read(path)?).map_err(|e| io::Error::new(io::ErrorKind::InvalidData, e))
    }

    pub fn write(path: &Path, bytes: &[u8]) -> io::Result<()> {
        if asset_key(path).is_some() {
            return Err(io::Error::new(
                io::ErrorKind::PermissionDenied,
                "assets are read-only",
            ));
        }
        let k = key(path);
        unsafe { wm_storage_set(k.as_ptr(), k.len(), bytes.as_ptr(), bytes.len()) };
        Ok(())
    }

    pub fn is_file(path: &Path) -> bool {
        read(path).is_ok()
    }

    pub fn list_files(dir: &Path) -> Vec<String> {
        let prefix = match asset_key(dir) {
            Some(rel) => format!("{rel}/"),
            None => return Vec::new(),
        };
        let guard = BUNDLE.lock().unwrap();
        guard
            .as_ref()
            .map(|b| {
                b.keys()
                    .filter_map(|k| k.strip_prefix(&prefix))
                    .filter(|rest| !rest.contains('/'))
                    .map(str::to_string)
                    .collect()
            })
            .unwrap_or_default()
    }
}
