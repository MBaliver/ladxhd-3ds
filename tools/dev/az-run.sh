#!/bin/sh
# Launch Azahar on an isolated environment with the given .3dsx.
# usage: az-run.sh <envdir> <3dsx> [display|desktop] [gdbport] [scenario]
#   display : ":98" etc. -> headless on that Xvfb (started if missing); "desktop" -> the user's screen
#   gdbport : if given, Azahar waits for gdb; this script releases it (attach+detach) after start
#   scenario: written to sdmc:/3ds/ladxhd/scenario.txt ("world" = load save slot 0; else a dual_screen scenario)
. "$(dirname "$0")/env.sh"
AZ=$1; X=$2; D=${3:-desktop}; PORT=$4; SC=$5
L="$AZ/data/azahar-emu/sdmc/3ds/ladxhd"
for p in $(pgrep -f "azahar .*$AZ/ladxhd3ds.3dsx"); do kill -9 $p; done     # only OUR instance
cp "$X" "$AZ/ladxhd3ds.3dsx"; rm -f "$L/memlog.txt"
if [ -n "$SC" ]; then echo "$SC" > "$L/scenario.txt"; else rm -f "$L/scenario.txt"; fi
G=""; [ -n "$PORT" ] && G="-g $PORT"
if [ "$D" = desktop ]; then
  setsid flatpak run --filesystem="$AZ" --command=sh org.azahar_emu.Azahar -c \
    "export XDG_CONFIG_HOME=$AZ/config XDG_DATA_HOME=$AZ/data SDL_JOYSTICK_HIDAPI=0; exec azahar $G $AZ/ladxhd3ds.3dsx" > "$AZ/azahar.log" 2>&1 &
else
  pgrep -f "Xvfb $D " >/dev/null || { setsid Xvfb $D -screen 0 1100x900x24 -nolisten tcp >/dev/null 2>&1 & sleep 1; }
  DISPLAY=$D WAYLAND_DISPLAY= setsid flatpak run --nosocket=wayland --socket=x11 --filesystem="$AZ" --command=sh org.azahar_emu.Azahar -c \
    "export XDG_CONFIG_HOME=$AZ/config XDG_DATA_HOME=$AZ/data QT_QPA_PLATFORM=xcb SDL_JOYSTICK_HIDAPI=0 SDL_AUDIODRIVER=dummy; exec azahar $G $AZ/ladxhd3ds.3dsx" > "$AZ/azahar.log" 2>&1 &
fi
[ -z "$PORT" ] && { echo started; exit 0; }
for i in $(seq 1 30); do
  sleep 1
  ss -ltn | grep -q ":$PORT " && { echo "gdb stub listening on $PORT after ${i}s (Azahar waits for gdb; use gdb-catch.sh or release with: $GDB -q -batch -ex 'target remote localhost:$PORT' -ex detach <elf>)"; exit 0; }
done
echo "gdb port never opened"; tail -5 "$AZ/azahar.log"; exit 1
