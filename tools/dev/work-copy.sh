#!/bin/sh
# Make an isolated working copy of the project for a parallel task (keeps a pristine/ for diffs),
# plus a muted headless Azahar environment in <copy>/az.
# usage: work-copy.sh <name>     -> $DEV/agents/<name>
. "$(dirname "$0")/env.sh"
W="$DEV/agents/$1"; mkdir -p "$W/pristine"; cd "$PROJ"
cp -a --reflink=auto gen runtime overrides tools docs Makefile.3ds install_3ds.sh build build-3ds assets-out "$W/"
cp -a runtime gen tools install_3ds.sh "$W/pristine/"
"$(dirname "$0")/az-make-env.sh" "$W/az"
echo "copy ready: $W"
