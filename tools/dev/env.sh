# Common paths for the dev scripts. Source it: . tools/dev/env.sh
PROJ=${PROJ:-$HOME/Downloads/ladxhd-3ds}
DEV=${DEV:-$HOME/.cache/ladxhd-3ds}            # durable work area (never /tmp: a reboot wipes it)
GAME="${GAME:-$HOME/Downloads/Links Awakening DX HD v2.0.6 [Linux - x86-64]/Link's Awakening DX HD v2.0.6 [Linux x86-64 - OpenGL]}"
AZREAL=$HOME/.var/app/org.azahar_emu.Azahar     # the user's real Azahar (read-only source of nand/sysdata/config)
GDB=/opt/devkitpro/devkitARM/bin/arm-none-eabi-gdb
export DEVKITPRO=/opt/devkitpro DEVKITARM=/opt/devkitpro/devkitARM
