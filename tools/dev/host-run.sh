#!/bin/sh
# Run the Linux host build headless for N frames and dump both screens as PNGs.
# usage: host-run.sh <build-dir> <scenario> <frames> <outprefix> [VAR=value ...]
#   build-dir: a dir with ladxhd-host (e.g. $PROJ/build); uses a throwaway copy of build/save (scenarios SAVE the game)
. "$(dirname "$0")/env.sh"
BD=$1; SC=$2; FR=$3; OUT=$4; shift 4
pgrep -f "Xvfb :95 " >/dev/null || { setsid Xvfb :95 -screen 0 1100x900x24 -nolisten tcp >/dev/null 2>&1 & sleep 1; }
T=$(mktemp -d -p "$DEV"); cp -r "$BD/save" "$T/sv"
env "$@" DISPLAY=:95 SDL_AUDIODRIVER=dummy LADXHD_SAVE="$T/sv" LADXHD_TEST_SCENARIO="$SC" LADXHD_MAX_FRAMES=$FR \
  LADXHD_DUMP_BMP="$T/out.bmp" timeout 300 "$BD/ladxhd-host" > "$OUT.log" 2>&1
echo "exit=$?"
ffmpeg -y -loglevel error -i "$T/out.bmp" -vf "crop=400:240:0:0,scale=800:480:flags=neighbor" "$OUT-top.png"
ffmpeg -y -loglevel error -i "$T/out.bmp" -vf "crop=320:240:40:240,scale=640:480:flags=neighbor" "$OUT-bottom.png"
rm -rf "$T"; echo "wrote $OUT-top.png $OUT-bottom.png $OUT.log"
