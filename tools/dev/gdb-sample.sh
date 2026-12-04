#!/bin/sh
# Poor man's sampling profiler for the emulated main thread: attach/backtrace/detach N times.
# usage: gdb-sample.sh <port> <elf> <samples> <outfile>   then summarize the outfile by top frames.
. "$(dirname "$0")/env.sh"
PORT=$1; ELF=$2; N=${3:-60}; OUT=$4; : > "$OUT"
i=0; while [ $i -lt $N ]; do
  echo "=== sample $i" >> "$OUT"
  timeout 15 $GDB -q -batch -ex "set pagination off" -ex "target remote localhost:$PORT" -ex "bt 30" -ex detach "$ELF" 2>/dev/null | grep -E "^#" >> "$OUT"
  i=$((i+1)); sleep 0.4
done
echo "wrote $OUT"; echo "note: wall-clock sampling perturbs timing; prefer svcGetSystemTick zones (-DLADX_PROF_ZONES) for small costs"
