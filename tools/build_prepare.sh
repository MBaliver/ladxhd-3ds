#!/usr/bin/env bash
# Builds the single-file SD preparer (tools/prepare_sd.cpp) with the host compiler.
#   tools/build_prepare.sh [output file]     default: build/prepare_sd
# Needs g++, pkg-config and libpng. On Windows run it in an MSYS2 UCRT64 shell
# (STATIC=1 links everything in, so the .exe runs on any PC).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
OUT="${1:-$ROOT/build/prepare_sd}"
OBJ="$ROOT/build/prep"
CXX="${CXX:-g++}"
# _USE_MATH_DEFINES: M_PI under strict ISO C++ on MinGW
FLAGS=(-std=c++20 -O2 -D_USE_MATH_DEFINES -I"$ROOT/runtime")
PKG=(pkg-config)
LINK=()
if [ "${STATIC:-0}" = 1 ]; then
    PKG=(pkg-config --static)
    LINK=(-static)
fi
mkdir -p "$OBJ" "$(dirname "$OUT")"
# shellcheck disable=SC2046
"$CXX" "${FLAGS[@]}" -Dmain=mksfxpack_main -c "$ROOT/tools/mksfxpack.cpp" -o "$OBJ/sfx.o"
"$CXX" "${FLAGS[@]}" -DTEXPACK_TOOL -Dmain=texpack_tool_main $("${PKG[@]}" --cflags libpng) -c "$ROOT/tools/texpack_tool.cpp" -o "$OBJ/tex.o"
"$CXX" "${FLAGS[@]}" -DTEXPACK_TOOL -c "$ROOT/runtime/texpack.cpp" -o "$OBJ/texpack.o"
"$CXX" "${FLAGS[@]}" -Wall -Wextra -c "$ROOT/tools/prepare_sd.cpp" -o "$OBJ/prep.o"
EXTRA=()
[ -n "${RES_OBJ:-}" ] && EXTRA=("$RES_OBJ")
"$CXX" "${LINK[@]}" "$OBJ/sfx.o" "$OBJ/tex.o" "$OBJ/texpack.o" "$OBJ/prep.o" "${EXTRA[@]}" $("${PKG[@]}" --libs libpng) -o "$OUT"
echo "built $OUT"
