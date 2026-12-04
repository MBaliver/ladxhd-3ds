#!/bin/sh
# Diff a working copy against its pristine/ (runtime, gen, tools, install_3ds.sh), including new files.
# usage: mkpatch.sh <copy-dir> <out.patch>     apply in the project root with: patch -p1 < out.patch
W=$1; OUT=$2; : > "$OUT"; cd "$W" || exit 1
for sub in runtime gen tools install_3ds.sh; do
  diff -rq "pristine/$sub" "$sub" 2>/dev/null | grep -v '\.orig\|\.rej\|~' | while read -r l; do
    case "$l" in
      Files*) f=$(echo "$l" | awk '{print $4}'); diff -u --label "a/$f" --label "b/$f" "pristine/$f" "$f";;
      "Only in $sub"*) d=$(echo "$l" | sed 's/^Only in \([^:]*\): .*/\1/'); n=$(echo "$l" | sed 's/^Only in [^:]*: //')
                       [ -f "$d/$n" ] && diff -u --label "a/$d/$n" --label "b/$d/$n" /dev/null "$d/$n";;
    esac
  done
done >> "$OUT"
echo "$OUT: $(grep -c '^+++ ' "$OUT") files; check there are no '-' lines removing code you did not write"
