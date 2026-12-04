#!/usr/bin/env python3
"""Packs Data/Animations/**/*.ani into one file (animations.pak).

The 3DS build opens ~70 animation files the first time the overworld loads and
every open on the SD card costs ~20 ms. With the pack they are read from one
already-open file. The game falls back to the loose .ani files when the pack
is missing or does not list a file.

usage: pack_animations.py <game dir containing Data/> <out animations.pak>
Install as sdmc:/3ds/ladxhd/cache/animations.pak (next to textures.pak).
Re-run after changing any .ani file.

Format (little endian): magic "LAANIPK1", u32 count, u32 indexBytes, then per
entry: u16 nameLen, name (lower case, '/' separators, "data/animations/..."),
u32 offset (from the start of the file), u32 size; then the file bytes.
"""
import os, struct, sys

def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    root, out = sys.argv[1], sys.argv[2]
    base = os.path.join(root, "Data", "Animations")
    files = []
    for d, _, names in os.walk(base):
        for n in names:
            if n.lower().endswith(".ani"):
                full = os.path.join(d, n)
                rel = os.path.relpath(full, root).replace(os.sep, "/").lower()
                files.append((rel, full))
    files.sort()
    index = b""
    blobs = []
    sizes = []
    for rel, full in files:
        data = open(full, "rb").read()
        blobs.append(data); sizes.append(len(data))
    index_bytes = sum(2 + len(rel.encode("utf-8")) + 8 for rel, _ in files)
    offset = 16 + index_bytes
    for (rel, _), size in zip(files, sizes):
        name = rel.encode("utf-8")
        index += struct.pack("<H", len(name)) + name + struct.pack("<II", offset, size)
        offset += size
    with open(out, "wb") as f:
        f.write(b"LAANIPK1" + struct.pack("<II", len(files), len(index)))
        f.write(index)
        for b in blobs:
            f.write(b)
    print(f"{len(files)} files, {offset} bytes -> {out}")

if __name__ == "__main__":
    main()
