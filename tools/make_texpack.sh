#!/usr/bin/env bash
# Builds tools/texpack_tool (if missing or older than its sources) and generates the
# pre-converted texture pack for the 3DS runtime. See tools/texpack_tool.cpp.
#
#   tools/make_texpack.sh [GAME_DIR [OUT_PAK]]
#
#   GAME_DIR  folder holding Data/ (default: $ASSETS_SRC, else the path used by install_3ds.sh)
#   OUT_PAK   output file (default: <project>/out/textures.pak)
#
# Copy the result to sdmc:/3ds/ladxhd/cache/textures.pak (install_3ds.sh --assets
# or --texpack does both steps). Extra arguments after OUT_PAK go to
# `texpack_tool build` (e.g. --all-languages).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEFAULT_ASSETS_SRC="$HOME/Downloads/Links Awakening DX HD v2.0.6 [Linux - x86-64]/Link's Awakening DX HD v2.0.6 [Linux x86-64 - OpenGL]"
GAME_DIR="${1:-${ASSETS_SRC:-$DEFAULT_ASSETS_SRC}}"
OUT_PAK="${2:-$ROOT/out/textures.pak}"
[ $# -gt 2 ] && shift 2 || shift $#

TOOL="${TEXPACK_TOOL:-$ROOT/build/texpack_tool}"
SRCS=("$ROOT/tools/texpack_tool.cpp" "$ROOT/runtime/texpack.cpp" "$ROOT/runtime/texpack.h")
rebuild=0
[ -x "$TOOL" ] || rebuild=1
for s in "${SRCS[@]}"; do
    [ "$rebuild" -eq 0 ] && [ "$s" -nt "$TOOL" ] && rebuild=1
done
if [ "$rebuild" -eq 1 ]; then
    mkdir -p "$(dirname "$TOOL")"
    # shellcheck disable=SC2046
    "${CXX:-g++}" -std=c++20 -O2 -DTEXPACK_TOOL -I"$ROOT/runtime" \
        "$ROOT/tools/texpack_tool.cpp" "$ROOT/runtime/texpack.cpp" \
        $(pkg-config --cflags --libs libpng) -o "$TOOL"
fi

"$TOOL" build "$GAME_DIR" "$OUT_PAK" "$@"
"$TOOL" verify "$GAME_DIR" "$OUT_PAK"
