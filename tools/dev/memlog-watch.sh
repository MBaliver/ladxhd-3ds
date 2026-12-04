#!/bin/sh
# Follow the game's own log on an emulator SD and show only the interesting lines.
# usage: memlog-watch.sh <envdir> [extra-regex]
#   tags: [boot] phase times, [perf] per-frame costs (every 120 frames), [mem] heap/GC, [maplod] map
#   load breakdown, [audio]/[music]/[mixer] audio health, [texpack]/[sfx] packs, [slowobj]/[slowio], [zones]
M="$1/data/azahar-emu/sdmc/3ds/ladxhd/memlog.txt"
tail -n +1 -F "$M" | grep --line-buffered -E "\[boot\] LoadContentThreaded|EMERGENCY|\[maplod\] [a-z0-9_]+\.map|underruns=[1-9]|${2:-^$}"
