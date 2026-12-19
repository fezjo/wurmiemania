//! Records which commit this build was made from, so the game can show it
//! (Advanced settings, About) and a player can tell whether the page or the
//! program they run is the newest one.

use std::process::Command;

fn git(args: &[&str]) -> Option<String> {
    let out = Command::new("git").args(args).output().ok()?;
    out.status
        .success()
        .then(|| String::from_utf8_lossy(&out.stdout).trim().to_string())
}

fn main() {
    let hash = git(&["rev-parse", "--short=7", "HEAD"]).unwrap_or_else(|| "unknown".into());
    // Uncommitted changes to tracked files: the build is not exactly that commit.
    let dirty = git(&["status", "--porcelain", "--untracked-files=no"]).is_some_and(|s| !s.is_empty());
    // The commit's time in UTC, to the minute.
    let date = Command::new("git")
        .env("TZ", "UTC")
        .args(["log", "-1", "--format=%cd", "--date=format-local:%Y-%m-%d %H:%M UTC"])
        .output()
        .ok()
        .filter(|o| o.status.success())
        .map(|o| String::from_utf8_lossy(&o.stdout).trim().to_string())
        .unwrap_or_default();
    println!(
        "cargo:rustc-env=WM_BUILD_HASH={hash}{}",
        if dirty { "+" } else { "" }
    );
    println!("cargo:rustc-env=WM_BUILD_DATE={date}");
    // Rebuild the stamp when the checked-out commit changes.
    if let Some(dir) = git(&["rev-parse", "--git-dir"]) {
        println!("cargo:rerun-if-changed={dir}/HEAD");
        if let Some(reference) = git(&["symbolic-ref", "-q", "HEAD"]) {
            println!("cargo:rerun-if-changed={dir}/{reference}");
        }
        println!("cargo:rerun-if-changed={dir}/packed-refs");
    }
    println!("cargo:rerun-if-changed=build.rs");
}
