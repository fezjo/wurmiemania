#!/usr/bin/env python3
"""Pack the small runtime assets into one file for the browser build.

usage: pack_bundle.py ASSETS_DIR OUT_FILE

Everything under ASSETS_DIR except music/ and snd/ (the browser fetches those
by URL) goes into OUT_FILE as repeated records:
    u16 name_len, name (utf-8, '/' separated), u32 data_len, data    (little endian)
src/source.rs unpacks it.
"""
import os
import struct
import sys

SKIP_DIRS = {"music", "snd"}


def main() -> None:
    root, out = sys.argv[1], sys.argv[2]
    count = 0
    with open(out, "wb") as f:
        for dirpath, dirnames, filenames in os.walk(root):
            rel_dir = os.path.relpath(dirpath, root)
            if rel_dir == ".":
                dirnames[:] = sorted(d for d in dirnames if d not in SKIP_DIRS)
            else:
                dirnames.sort()
            for name in sorted(filenames):
                rel = os.path.normpath(os.path.join(rel_dir, name)).replace(os.sep, "/")
                if rel == os.path.basename(out):
                    continue
                with open(os.path.join(dirpath, name), "rb") as g:
                    data = g.read()
                key = rel.encode("utf-8")
                f.write(struct.pack("<H", len(key)) + key + struct.pack("<I", len(data)) + data)
                count += 1
    print(f"packed {count} files into {out} ({os.path.getsize(out)} bytes)")


if __name__ == "__main__":
    main()
