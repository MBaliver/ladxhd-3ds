#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
SEND="${SEND:-$HOME/.local/bin/3ds-send}"
DEFAULT_ASSETS_SRC="$HOME/Downloads/Links Awakening DX HD v2.0.6 [Linux - x86-64]/Link's Awakening DX HD v2.0.6 [Linux x86-64 - OpenGL]"
ASSETS_SRC="${ASSETS_SRC:-$DEFAULT_ASSETS_SRC}"
REMOTE_BASE="/3ds/ladxhd"

# Pre-converted sound effects (tools/mksfxpack.cpp). SFXPACK=0 skips it.
SFXPACK="${SFXPACK:-$ROOT/out/SoundEffects.pack}"
HOST_CXX="${HOST_CXX:-g++}"

DO_BUILD=0
DO_ASSETS=0
DO_SFXPACK_ONLY=0
DO_TEXPACK=0
DO_ANIPACK=0
DO_MAPPACK=0
# Pre-converted textures (tools/texpack_tool.cpp) and animations (tools/pack_animations.py).
TEXPACK_LOCAL="${TEXPACK_OUT:-$ROOT/out/textures.pak}"
ANIPACK_LOCAL="${ANIPACK_OUT:-$ROOT/out/animations.pak}"
# Map files in one pack (tools/pack_maps.py): no SD open per map load.
MAPPACK_LOCAL="${MAPPACK_OUT:-$ROOT/out/maps.pak}"

usage() {
    cat <<EOF
Usage: $(basename "$0") [options]

Deploy ladxhd3ds to a 3DS over Wi-Fi via 3dsDL.

Options:
  --build          Build ladxhd3ds.3dsx first (make -f Makefile.3ds -j\$(nproc))
  --assets, --full Sync ladxhd3ds.3dsx AND Data/ + Content/ assets to $REMOTE_BASE,
                   plus the generated sound, texture (v2) and animation packs
  --texpack        Generate the v2 texture pack from ASSETS_SRC (tools/make_texpack.sh)
                   and upload it to $REMOTE_BASE/cache/textures.pak, without
                   re-syncing the other assets (--assets includes this step).
                   Rerun after changing any asset.
  --anipack        Generate animations.pak from ASSETS_SRC (tools/pack_animations.py)
                   and upload it to $REMOTE_BASE/cache/animations.pak, without
                   re-syncing the other assets (--assets includes this step).
                   Rerun after changing any .ani file.
  --mappack        Generate maps.pak from ASSETS_SRC (tools/pack_maps.py) and upload
                   it to $REMOTE_BASE/cache/maps.pak (--assets includes this step).
                   Rerun after changing any map file.
  --sfxpack        Only (re)generate the sound effect pack locally and exit (no 3DS needed)
  -h, --help       Show this help message

Environment:
  H                3DS host/IP (default: 3ds.local, fallback: 192.168.68.127)
  SEND             Path to 3ds-send (default: ~/.local/bin/3ds-send)
  ASSETS_SRC       Path to Link's Awakening DX HD directory containing Data/ and Content/
  SFXPACK          Where the sound effect pack is generated (default: out/SoundEffects.pack);
                   SFXPACK=0 skips it (the game then loads the .xnb sound effects, slower)
  TEXPACK_OUT      Where the texture pack is generated (default: out/textures.pak)
  ANIPACK_OUT      Where the animation pack is generated (default: out/animations.pak)
  MAPPACK_OUT      Where the map pack is generated (default: out/maps.pak)
  HOST_CXX         Host C++ compiler used to build tools/mksfxpack.cpp (default: g++)
EOF
}

while [ $# -gt 0 ]; do
    case "$1" in
        --build)
            DO_BUILD=1
            shift
            ;;
        --assets|--full)
            DO_ASSETS=1
            DO_TEXPACK=1
            DO_ANIPACK=1
            DO_MAPPACK=1
            shift
            ;;
        --texpack)
            DO_TEXPACK=1
            shift
            ;;
        --anipack)
            DO_ANIPACK=1
            shift
            ;;
        --mappack)
            DO_MAPPACK=1
            shift
            ;;
        --sfxpack)
            DO_SFXPACK_ONLY=1
            shift
            ;;
        -h|--help)
            usage
            exit 0
            ;;
        *)
            echo "Unknown option: $1" >&2
            usage >&2
            exit 1
            ;;
    esac
done

# Sound effect pack: Content/SoundEffects/*.xnb (21 MB of 48 kHz PCM) converted
# to one 2.7 MB DSP-ADPCM file the 3DS loads with a single read. The runtime
# falls back to the XNBs when the pack is missing, so failure here is not fatal.
build_sfxpack() {
    local tool="$ROOT/build/mksfxpack"
    local src="$ROOT/tools/mksfxpack.cpp"
    local hdr="$ROOT/runtime/sfxpack.h"
    local sounds="$ASSETS_SRC/Content/SoundEffects"

    if [ ! -d "$sounds" ]; then
        echo "Sound pack: $sounds not found" >&2
        return 1
    fi
    if [ ! -x "$tool" ] || [ "$src" -nt "$tool" ] || [ "$hdr" -nt "$tool" ]; then
        if ! command -v "$HOST_CXX" >/dev/null 2>&1; then
            echo "Sound pack: host compiler '$HOST_CXX' not found" >&2
            return 1
        fi
        echo "Building tools/mksfxpack..."
        mkdir -p "$ROOT/build"
        "$HOST_CXX" -O2 -std=c++17 -I"$ROOT/runtime" "$src" -o "$tool" || return 1
    fi
    if [ ! -f "$SFXPACK" ] || [ "$tool" -nt "$SFXPACK" ] ||
       [ -n "$(find "$sounds" -maxdepth 1 -iname '*.xnb' -newer "$SFXPACK" -print -quit)" ]; then
        echo "Generating $SFXPACK..."
        mkdir -p "$(dirname "$SFXPACK")"
        "$tool" --quiet --report "${SFXPACK%.pack}.report.tsv" "$sounds" "$SFXPACK" || return 1
    else
        echo "Sound pack is up to date: $SFXPACK"
    fi
}

if [ "$DO_SFXPACK_ONLY" -eq 1 ]; then
    if [ "$SFXPACK" = "0" ]; then
        echo "SFXPACK=0: nothing to do" >&2
        exit 1
    fi
    build_sfxpack
    echo "Copy it to the SD card as $REMOTE_BASE/Content/SoundEffects.pack (or run: $0 --assets)"
    exit 0
fi

H="${H:-3ds.local}"
getent hosts "$H" >/dev/null 2>&1 || H=192.168.68.127
export H

if [ "$DO_BUILD" -eq 1 ]; then
    echo "Building ladxhd3ds.3dsx..."
    make -C "$ROOT" -f Makefile.3ds -j"$(nproc)"
fi

if [ ! -f "$ROOT/ladxhd3ds.3dsx" ]; then
    echo "Error: $ROOT/ladxhd3ds.3dsx not found. Run with --build or 'make -f Makefile.3ds' first." >&2
    exit 1
fi

if [ ! -x "$SEND" ]; then
    echo "Error: 3ds-send not executable at $SEND" >&2
    exit 1
fi

# The Homebrew Launcher only lists a folder as an app when the .3dsx has the
# folder's name: /3ds/ladxhd/ladxhd.3dsx (the game reads its assets from /3ds/ladxhd).
echo "Uploading ladxhd3ds.3dsx to $H:$REMOTE_BASE/ladxhd.3dsx..."
"$SEND" "$ROOT/ladxhd3ds.3dsx" "$REMOTE_BASE/ladxhd.3dsx"

if [ "$DO_ASSETS" -eq 0 ] && [ "$DO_TEXPACK" -eq 0 ] && [ "$DO_ANIPACK" -eq 0 ] && [ "$DO_MAPPACK" -eq 0 ]; then
    echo ""
    echo "Reminder: If Data/ and Content/ are not on your 3DS SD card yet ($REMOTE_BASE/{Data,Content}),"
    echo "run: $0 --assets"
    exit 0
fi

for dir in Data Content; do
    if [ ! -d "$ASSETS_SRC/$dir" ]; then
        echo "Error: Asset directory not found: $ASSETS_SRC/$dir" >&2
        exit 1
    fi
done

SYNC_TOPS=""
if [ "$DO_ASSETS" -eq 1 ]; then
    SYNC_TOPS="Data,Content"
fi

TEXPACK_UPLOAD=""
if [ "$DO_TEXPACK" -eq 1 ]; then
    # Pre-converted textures (v2): cuts texture loading at boot from seconds to a fraction.
    # The game runs without it (it then decodes the PNG/XNB files as before).
    echo "Generating texture pack $TEXPACK_LOCAL..."
    bash "$ROOT/tools/make_texpack.sh" "$ASSETS_SRC" "$TEXPACK_LOCAL"
    TEXPACK_UPLOAD="$TEXPACK_LOCAL"
fi

ANIPACK_UPLOAD=""
if [ "$DO_ANIPACK" -eq 1 ]; then
    echo "Generating animation pack $ANIPACK_LOCAL..."
    mkdir -p "$(dirname "$ANIPACK_LOCAL")"
    python3 "$ROOT/tools/pack_animations.py" "$ASSETS_SRC" "$ANIPACK_LOCAL"
    ANIPACK_UPLOAD="$ANIPACK_LOCAL"
fi

MAPPACK_UPLOAD=""
if [ "$DO_MAPPACK" -eq 1 ]; then
    echo "Generating map pack $MAPPACK_LOCAL..."
    # textures.pak tells which XNB bytes the game never reads (they are left out of the pack)
    python3 "$ROOT/tools/pack_maps.py" "$ASSETS_SRC" "$MAPPACK_LOCAL" "$TEXPACK_LOCAL"
    MAPPACK_UPLOAD="$MAPPACK_LOCAL"
fi

SFXPACK_UPLOAD=""
if [ "$DO_ASSETS" -eq 1 ] && [ "$SFXPACK" != "0" ]; then
    if build_sfxpack; then
        SFXPACK_UPLOAD="$SFXPACK"
    else
        echo "Warning: sound effect pack not generated; the game will load the .xnb sound effects instead." >&2
    fi
fi

echo "Syncing ${SYNC_TOPS:+$SYNC_TOPS assets and }generated packs to $H:$REMOTE_BASE..."
python3 - "$H" "$ASSETS_SRC" "$REMOTE_BASE" "$SFXPACK_UPLOAD" "$SYNC_TOPS" "$TEXPACK_UPLOAD" "$ANIPACK_UPLOAD" "$MAPPACK_UPLOAD" <<'PYEOF'
import http.client
import json
import os
import sys
import time
import urllib.parse
import zlib

host = sys.argv[1]
assets_src = sys.argv[2]
remote_base = sys.argv[3].rstrip("/")
HEADERS = {"X-Requested-With": "3dsDL"}


class Client:
    def __init__(self, host_addr: str) -> None:
        self.host = host_addr
        self.conn: http.client.HTTPConnection | None = None

    def _connect(self, timeout: int = 60) -> http.client.HTTPConnection:
        if self.conn is not None:
            self.conn.close()
        self.conn = http.client.HTTPConnection(self.host, timeout=timeout)
        return self.conn

    def request(
        self,
        method: str,
        path: str,
        body: bytes | str | None = None,
        extra_headers: dict[str, str] | None = None,
        timeout: int = 60,
    ) -> tuple[int, bytes]:
        headers = dict(HEADERS)
        if extra_headers:
            headers.update(extra_headers)
        if isinstance(body, str):
            body = body.encode("utf-8")

        last_err: Exception | None = None
        for attempt in range(3):
            try:
                conn = self.conn if (self.conn is not None and attempt == 0) else self._connect(timeout)
                conn.timeout = timeout
                if conn.sock is not None:
                    conn.sock.settimeout(timeout)
                conn.request(method, path, body=body, headers=headers)
                resp = conn.getresponse()
                data = resp.read()
                if resp.getheader("Connection", "").lower() == "close":
                    self.conn.close()
                    self.conn = None
                return resp.status, data
            except (http.client.HTTPException, OSError) as exc:
                last_err = exc
                if self.conn is not None:
                    self.conn.close()
                    self.conn = None
                if attempt < 2:
                    time.sleep(0.5)
        raise RuntimeError(f"HTTP {method} {path} failed: {last_err}") from last_err


client = Client(host)


def authorize() -> None:
    try:
        status, _ = client.request("GET", "/api/list?path=%2F", timeout=5)
    except Exception as exc:
        print(f"3dsDL not reachable at {host}: {exc}", file=sys.stderr)
        sys.exit(1)
    if status >= 500:
        print(f"3dsDL error at {host} (HTTP {status})", file=sys.stderr)
        sys.exit(1)

    for i in range(60):
        _, raw = client.request("GET", "/api/status", timeout=5)
        text = raw.decode("utf-8", errors="replace")
        if '"access":"allowed"' in text:
            return
        if '"access":"denied"' in text:
            print("Denied on the 3DS (reopen 3dsDL)", file=sys.stderr)
            sys.exit(1)
        if i == 0:
            print("Choose Allow on the 3DS...", file=sys.stderr)
        time.sleep(2)
    print("Timed out waiting for Allow", file=sys.stderr)
    sys.exit(1)


created_dirs: set[str] = set()


def ensure_dir(remote_dir: str) -> None:
    cur = ""
    for part in remote_dir.strip("/").split("/"):
        if not part:
            continue
        cur += "/" + part
        if cur in created_dirs:
            continue
        form = urllib.parse.urlencode({"path": cur})
        client.request(
            "POST",
            "/api/folder",
            body=form,
            extra_headers={"Content-Type": "application/x-www-form-urlencoded"},
            timeout=10,
        )
        created_dirs.add(cur)


def post_hash(remote_dir: str, names_val: str) -> dict[str, str]:
    form = urllib.parse.urlencode({"path": remote_dir, "names": names_val})
    status, raw = client.request(
        "POST",
        "/api/hash",
        body=form,
        extra_headers={"Content-Type": "application/x-www-form-urlencoded"},
        timeout=60,
    )
    if status != 200:
        return {}
    try:
        parsed = json.loads(raw.decode("utf-8"))
        hashes = parsed.get("hashes", {})
        if isinstance(hashes, dict):
            return {str(k): str(v).lower() for k, v in hashes.items()}
    except Exception:
        pass
    return {}


def get_remote_hashes(remote_dir: str, filenames: list[str]) -> dict[str, str]:
    if not filenames:
        return {}
    if len(filenames) == 1:
        return post_hash(remote_dir, filenames[0])

    hashes: dict[str, str] = {}
    # Try newline-separated batching first
    batch_size = 64
    for i in range(0, len(filenames), batch_size):
        chunk = filenames[i : i + batch_size]
        res = post_hash(remote_dir, "\n".join(chunk))
        hashes.update(res)

    if hashes:
        return hashes

    # Check if the directory actually contains any of these files before falling back
    list_status, list_raw = client.request(
        "GET",
        f"/api/list?path={urllib.parse.quote(remote_dir, safe='')}",
        timeout=15,
    )
    if list_status == 200:
        list_text = list_raw.decode("utf-8", errors="replace")
        if not any(name in list_text for name in filenames):
            return {}

    # Try comma-separated batching, then per-file fallback
    for i in range(0, len(filenames), batch_size):
        chunk = filenames[i : i + batch_size]
        res = post_hash(remote_dir, ",".join(chunk))
        hashes.update(res)
    if hashes:
        return hashes

    for name in filenames:
        hashes.update(post_hash(remote_dir, name))
    return hashes


def upload_file(local_path: str, remote_path: str, data: bytes, want_crc: str) -> str:
    remote_dir = os.path.dirname(remote_path)
    remote_name = os.path.basename(remote_path)
    ensure_dir(remote_dir)

    enc_path = urllib.parse.quote(remote_path, safe="")
    status, raw = client.request(
        "PUT",
        f"/api/file?path={enc_path}&replace=1",
        body=data,
        timeout=600,
    )
    if status < 200 or status >= 300:
        msg = raw.decode("utf-8", errors="replace")
        raise RuntimeError(f"Upload failed for {remote_path} (HTTP {status}): {msg}")

    got_map = post_hash(remote_dir, remote_name)
    got_crc = got_map.get(remote_name) or (next(iter(got_map.values())) if got_map else "")
    if got_crc != want_crc:
        raise RuntimeError(f"CRC MISMATCH {remote_path} ({want_crc} != {got_crc})")
    return got_crc


authorize()

dir_groups: list[tuple[str, list[tuple[str, str, str]]]] = []
total_files = 0
for top in tuple(t for t in sys.argv[5].split(",") if t):
    src_root = os.path.join(assets_src, top)
    for cur_dir, subdirs, files in os.walk(src_root):
        subdirs.sort()
        files.sort()
        if not files:
            continue
        rel_dir = os.path.relpath(cur_dir, assets_src)
        remote_dir = f"{remote_base}/{rel_dir.replace(os.sep, '/')}"
        entries = []
        for fname in files:
            local_path = os.path.join(cur_dir, fname)
            remote_path = f"{remote_dir}/{fname}"
            entries.append((fname, local_path, remote_path))
        dir_groups.append((remote_dir, entries))
        total_files += len(entries)

uploaded = 0
skipped = 0
idx = 0

for remote_dir, entries in dir_groups:
    ensure_dir(remote_dir)
    remote_hashes = get_remote_hashes(remote_dir, [e[0] for e in entries])

    for fname, local_path, remote_path in entries:
        idx += 1
        with open(local_path, "rb") as f:
            data = f.read()
        want_crc = f"{zlib.crc32(data) & 0xFFFFFFFF:08x}"
        have_crc = remote_hashes.get(fname, "")
        if have_crc == want_crc:
            skipped += 1
            print(f"[{idx}/{total_files}] SKIP {remote_path} ({want_crc})")
            continue
        got_crc = upload_file(local_path, remote_path, data, want_crc)
        uploaded += 1
        print(f"[{idx}/{total_files}] OK   {remote_path} ({got_crc})")

# Generated files that are not part of the game's own asset folders.
extra_files: list[tuple[str, str]] = []
if len(sys.argv) > 4 and sys.argv[4]:
    extra_files.append((sys.argv[4], f"{remote_base}/Content/SoundEffects.pack"))
if len(sys.argv) > 6 and sys.argv[6]:
    extra_files.append((sys.argv[6], f"{remote_base}/cache/textures.pak"))
if len(sys.argv) > 7 and sys.argv[7]:
    extra_files.append((sys.argv[7], f"{remote_base}/cache/animations.pak"))
if len(sys.argv) > 8 and sys.argv[8]:
    extra_files.append((sys.argv[8], f"{remote_base}/cache/maps.pak"))

for local_path, remote_path in extra_files:
    remote_dir = os.path.dirname(remote_path)
    fname = os.path.basename(remote_path)
    with open(local_path, "rb") as f:
        data = f.read()
    want_crc = f"{zlib.crc32(data) & 0xFFFFFFFF:08x}"
    ensure_dir(remote_dir)
    have_crc = get_remote_hashes(remote_dir, [fname]).get(fname, "")
    total_files += 1
    if have_crc == want_crc:
        skipped += 1
        print(f"[generated] SKIP {remote_path} ({want_crc})")
        continue
    got_crc = upload_file(local_path, remote_path, data, want_crc)
    uploaded += 1
    print(f"[generated] OK   {remote_path} ({got_crc})")

print(f"Asset sync complete: uploaded={uploaded}, skipped={skipped}, total={total_files}")
PYEOF
