#!/bin/sh
# Attach gdb to an Azahar started with -g <port>, let the game run, and log backtraces of
# std::bad_alloc, KeyNotFoundException, unhandled exceptions (reportFatal) and signals.
# usage: gdb-catch.sh <port> <elf> <logfile>      (run in background; it exits when the target dies)
. "$(dirname "$0")/env.sh"
PORT=$1; ELF=$2; LOG=$3
TI=$(/opt/devkitpro/devkitARM/bin/arm-none-eabi-nm -C "$ELF" | grep "R typeinfo for std::bad_alloc$" | cut -d' ' -f1)
S=$(mktemp); cat > $S <<G
set pagination off
set confirm off
target remote localhost:$PORT
break __cxa_throw if \$r1 == 0x$TI
break System::throwKeyNotFound
break main.cpp:17
commands 1-3
  bt 45
end
continue
bt 45
continue
bt 45
continue
G
$GDB -q -batch -x $S "$ELF" > "$LOG" 2>&1; rm -f $S
