#!/usr/bin/env bash
# Checks that the texture pack is byte-identical to what the runtime's PNG path
# produces on the 3DS, using the real functions copied out of runtime/plat_3ds.cpp
# and runtime/xna.cpp (see tools/texpack_selftest.cpp for what is compared).
#
#   tools/texpack_selftest.sh [GAME_DIR [PAK]]
#
# Rerun after any change to texCreateFmt/texUpload/texDownload, texfmt.h or decodePngRGBA; if
# it fails, update runtime/texpack.cpp (layoutFor/encodeTexels/decodeTexels) to
# match and rebuild the pack.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEFAULT_ASSETS_SRC="$HOME/Downloads/Links Awakening DX HD v2.0.6 [Linux - x86-64]/Link's Awakening DX HD v2.0.6 [Linux x86-64 - OpenGL]"
GAME_DIR="${1:-${ASSETS_SRC:-$DEFAULT_ASSETS_SRC}}"
PAK="${2:-$ROOT/out/textures.pak}"
WORK="$ROOT/build/texpack_selftest"
mkdir -p "$WORK"

# Copies top-level definitions verbatim: from the line starting with each given
# prefix up to the first line that closes it at column 0 ("}" or "};").
extract() {
    python3 - "$@" <<'PYEOF'
import sys
src, out, prefixes = sys.argv[1], sys.argv[2], sys.argv[3:]
lines = open(src, encoding="utf-8").read().split("\n")
chunks = []
for prefix in prefixes:
    starts = [i for i, l in enumerate(lines) if l.startswith(prefix)]
    if len(starts) != 1:
        sys.exit(f"texpack_selftest: expected exactly one '{prefix}' in {src}, found {len(starts)}")
    i = starts[0]
    j = next((k for k in range(i, len(lines)) if lines[k] in ("}", "};")), None)
    if j is None:
        sys.exit(f"texpack_selftest: no end found for '{prefix}' in {src}")
    chunks.append(f"// ---- {src}:{i + 1}-{j + 1}\n" + "\n".join(lines[i:j + 1]) + "\n")
open(out, "w", encoding="utf-8").write("\n".join(chunks))
PYEOF
}

extract "$ROOT/runtime/plat_3ds.cpp" "$WORK/texpack_selftest_plat.inc" \
    "struct Tex {" \
    "int nextPow2(int v) {" \
    "inline uint32_t mortonTexelIndex(" \
    "GPU_TEXCOLOR toGpuFormat(" \
    "bool allocTexStorage(" \
    "Tex* newTex(" \
    "texfmt::Format defaultTexFormat(" \
    "Tex* texCreateFmt(" \
    "inline uint32_t mortonSpread3(" \
    "template <int F>" \
    "template<class T>" \
    "void extendEdges(" \
    "void texUpload(Tex* t, " \
    "void texDownload(Tex* t, " \
    "bool texLockRaw(" \
    "void texUnlockRaw("
extract "$ROOT/runtime/xna.cpp" "$WORK/texpack_selftest_png.inc" \
    "struct PngMemReader {" \
    "void pngReadCallback(" \
    "bool decodePngRGBA("

# shellcheck disable=SC2046
"${CXX:-g++}" -std=c++20 -O2 -DTEXPACK_TOOL -I"$ROOT/runtime" -I"$WORK" \
    "$ROOT/tools/texpack_selftest.cpp" "$ROOT/runtime/texpack.cpp" \
    $(pkg-config --cflags --libs libpng) -o "$WORK/texpack_selftest"

"$WORK/texpack_selftest" "$GAME_DIR" "$PAK"
