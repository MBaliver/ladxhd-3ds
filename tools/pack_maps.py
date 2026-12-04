#!/usr/bin/env python3
"""Packs the map files into one file (maps.pak).

On the 3DS, opening a file in Data/Maps (263 entries) costs 70-90 ms on the
real console before a single byte is read. A house load opened 2 files
(.map + .map.data, ~150 ms of its ~220 ms) and an overworld load 3. With the
pack, the files are read from one file that the game opens once and keeps open.
The game falls back to the loose files when the pack is missing or does not
list a file.

Packed: Data/Maps/*.map, Data/Maps/*.map.data, Data/Maps/Tilesets/*.txt and
Data/*.data (music grids). PNGs are not packed: textures.pak serves them.

Entries of 8 KB or more that LZ4 shrinks by 20%+ are stored as "LZ4M" + u32
raw size + LZ4 block (mappack.cpp decodes them).

Also packed (2026-12-03): Content/**/*.xnb except Content/SoundEffects (served
by SoundEffects.pack). For an XNB whose pixels textures.pak already holds, only
the bytes around them are stored, as "XGAP" + u32 gapBegin + u32 gapLen + u32
srcSize + head + tail; the game rebuilds the file with a zero-filled gap (the
same buffer readXnbFile makes from two partial reads). Other XNBs up to 512 KB
are stored whole. This saves the SD open of every XNB at boot.

usage: pack_maps.py <game dir containing Data/> <out maps.pak> [textures.pak]
Install as sdmc:/3ds/ladxhd/cache/maps.pak (next to textures.pak).
Re-run after changing any map file.

Format (little endian, same layout as animations.pak): magic "LAMAPPK1",
u32 count, u32 indexBytes, then per entry: u16 nameLen, name (lower case,
'/' separators, relative to the game dir, e.g. "data/maps/overworld.map"),
u32 offset (from the start of the file), u32 size; then the file bytes.
"""
import os, struct, sys


def wanted(rel):
    parts = rel.split("/")
    if len(parts) == 2 and parts[1].endswith(".data"):          # data/musicoverworld.data
        return True
    if len(parts) == 3 and parts[1] == "maps":                  # data/maps/x.map(.data)
        return parts[2].endswith(".map") or parts[2].endswith(".map.data")
    if len(parts) == 4 and parts[1] == "maps" and parts[2] == "tilesets":
        return parts[3].endswith(".txt")
    return False


def lz4_block(data):
    """LZ4 block format (greedy, 4-byte hash), decoded by texpack::lz4Decode."""
    n = len(data)
    out = bytearray()
    table = {}
    anchor = i = 0

    def emit(lit, match_len, offset):
        tl = min(len(lit), 15)
        tm = 0 if match_len is None else min(match_len - 4, 15)
        out.append((tl << 4) | tm)
        if len(lit) >= 15:
            r = len(lit) - 15
            while r >= 255:
                out.append(255); r -= 255
            out.append(r)
        out.extend(lit)
        if match_len is None:
            return
        out.extend(struct.pack("<H", offset))
        if match_len - 4 >= 15:
            r = match_len - 4 - 15
            while r >= 255:
                out.append(255); r -= 255
            out.append(r)

    limit = n - 12
    while i < limit:
        key = data[i:i + 4]
        cand = table.get(key)
        table[key] = i
        if cand is not None and i - cand <= 65535:
            m = 4
            maxm = n - 5 - i
            while m < maxm and data[cand + m] == data[i + m]:
                m += 1
            emit(data[anchor:i], m, i - cand)
            i += m
            anchor = i
            continue
        i += 1
    emit(data[anchor:], None, 0)
    return bytes(out)


def lz4_unblock(src, size):
    out = bytearray(); ip = 0
    while ip < len(src):
        t = src[ip]; ip += 1
        lit = t >> 4
        if lit == 15:
            while True:
                b = src[ip]; ip += 1; lit += b
                if b != 255: break
        out += src[ip:ip + lit]; ip += lit
        if ip >= len(src): break
        off = src[ip] | (src[ip + 1] << 8); ip += 2
        m = (t & 15) + 4
        if (t & 15) == 15:
            while True:
                b = src[ip]; ip += 1; m += b
                if b != 255: break
        for _ in range(m):
            out.append(out[-off])
    assert len(out) == size
    return bytes(out)


def texpack_gaps(path):
    """key -> (srcSize, gapBegin, gapEnd) for the XNB entries of textures.pak."""
    gaps = {}
    with open(path, "rb") as f:
        head = f.read(32)
        if head[:8] != b"LADXTPK1":
            return gaps
        count, index_bytes = struct.unpack_from("<II", head, 12)
        idx = f.read(index_bytes)
    p = 0
    for _ in range(count):
        (n,) = struct.unpack_from("<H", idx, p); p += 2
        key = idx[p:p + n].decode("utf-8"); p += n
        src_size, _crc, w, h, _pw, _ph, _fmt, _dx, _dy, kind, _off, _cs, _rs, data_off = struct.unpack_from("<IIHHHHBBBBIIII", idx, p)
        p += 36
        if kind == 1:
            gaps[key] = (src_size, data_off, data_off + w * h * 4)
        elif kind == 2:
            gaps[key] = (src_size, data_off, src_size)
    return gaps


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__)
    root, out = sys.argv[1], sys.argv[2]
    gaps = texpack_gaps(sys.argv[3]) if len(sys.argv) == 4 else {}
    files = []
    for d, _, names in os.walk(os.path.join(root, "Data")):
        for n in names:
            full = os.path.join(d, n)
            rel = os.path.relpath(full, root).replace(os.sep, "/").lower()
            if wanted(rel):
                files.append((rel, full))
    xnb_gap = xnb_whole = 0
    for d, _, names in os.walk(os.path.join(root, "Content")):
        for n in names:
            full = os.path.join(d, n)
            rel = os.path.relpath(full, root).replace(os.sep, "/").lower()
            if not rel.endswith(".xnb") or rel.startswith("content/soundeffects/"):
                continue
            files.append((rel, full))
    files.sort()
    blobs = []
    for rel, full in files:
        data = open(full, "rb").read()
        if rel.endswith(".xnb"):
            g = gaps.get(rel)
            if g and g[0] == len(data) and 0 <= g[1] <= g[2] <= len(data):
                data = b"XGAP" + struct.pack("<III", g[1], g[2] - g[1], len(data)) + data[:g[1]] + data[g[2]:]
                xnb_gap += 1
            elif len(data) <= 512 * 1024:
                xnb_whole += 1
            else:
                data = None
        blobs.append(data)
    files = [f for f, b in zip(files, blobs) if b is not None]
    blobs = [b for b in blobs if b is not None]
    # Big entries go in LZ4 ("LZ4M" + u32 size + block): the overworld map is 438 KB of
    # text, and reading it from the SD cost more than decoding it.
    packed_lz4 = 0
    for k, b in enumerate(blobs):
        if len(b) >= 8192:
            c = lz4_block(b)
            if len(c) + 8 < len(b) * 0.8:
                assert lz4_unblock(c, len(b)) == b
                blobs[k] = b"LZ4M" + struct.pack("<I", len(b)) + c
                packed_lz4 += 1
    print(f"lz4: {packed_lz4} entries")
    print(f"xnb: {xnb_gap} around pack pixels, {xnb_whole} whole")
    index_bytes = sum(2 + len(rel.encode("utf-8")) + 8 for rel, _ in files)
    offset = 16 + index_bytes
    index = b""
    for (rel, _), data in zip(files, blobs):
        name = rel.encode("utf-8")
        index += struct.pack("<H", len(name)) + name + struct.pack("<II", offset, len(data))
        offset += len(data)
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    with open(out, "wb") as f:
        f.write(b"LAMAPPK1" + struct.pack("<II", len(files), len(index)))
        f.write(index)
        for b in blobs:
            f.write(b)
    print(f"{len(files)} files, {offset} bytes -> {out}")


if __name__ == "__main__":
    main()
