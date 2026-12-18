#!/usr/bin/env bash
# Build the browser version into web/dist (static files, ready to host).
#
#   web/build.sh            # release build
#
# Needs: rustup target wasm32-unknown-unknown, python3. See docs/WEB.md.
# All URLs in the output are relative, so it works at a site root and in a sub-path.
set -euo pipefail

here="$(cd "$(dirname "$0")" && pwd)"
crate="$(cd "$here/.." && pwd)"
dist="$here/dist"

cd "$crate"
# The wm_* functions (audio, storage) are provided by wurmiemania.js at load time. Newer
# rustc versions no longer let wasm32-unknown-unknown leave symbols undefined, so say so.
RUSTFLAGS="${RUSTFLAGS:-} -C link-arg=--import-undefined" \
    cargo build --release --target wasm32-unknown-unknown --bin wurmiemania

mkdir -p "$dist"
find "$dist" -mindepth 1 -delete
mkdir -p "$dist/assets"

cp "${CARGO_TARGET_DIR:-$crate/target}/wasm32-unknown-unknown/release/wurmiemania.wasm" "$dist/"
cp "$here/index.html" "$here/wurmiemania.js" "$here/favicon.png" "$dist/"

# miniquad's JS runtime (gl.js) ships inside the crate; the version is pinned by Cargo.lock.
# macroquad's mq_js_bundle.js is not needed: it only adds quad-snd/quad-net plugins we do not use,
# and wurmiemania.js provides audio and storage.
mq_manifest="$(cargo metadata --format-version 1 --locked \
    | python3 -c 'import json,sys
for p in json.load(sys.stdin)["packages"]:
    if p["name"] == "miniquad":
        print(p["manifest_path"])')"
cp "$(dirname "$mq_manifest")/js/gl.js" "$dist/"

# Small assets: one bundle file. Sounds and music: served as they are.
python3 "$here/pack_bundle.py" "$crate/assets" "$dist/assets/bundle.bin"
cp -r "$crate/assets/snd" "$crate/assets/music" "$dist/assets/"

# Browsers cache static files with no headers; stamp the URLs so a new build is always fetched.
stamp="$(date +%s)"
sed -i "s|gl.js\"|gl.js?v=$stamp\"|; s|wurmiemania.js\"|wurmiemania.js?v=$stamp\"|; s|load(\"wurmiemania.wasm\")|load(\"wurmiemania.wasm?v=$stamp\")|" "$dist/index.html"

echo "web build ready in $dist"
du -sh "$dist"
