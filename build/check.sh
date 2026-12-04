#!/bin/sh
# syntax-check all generated units, print grouped errors
cd ~/Downloads/ladxhd-3ds
rm -f build/log/*.log
ls gen/part*.cpp gen/statics.cpp gen/reflection.cpp gen/strings.cpp | xargs -P 16 -I{} sh -c 'g++ -std=c++20 -fwrapv -fsyntax-only -fmax-errors=300 -Iruntime -Igen {} > build/log/$(basename {}).log 2>&1'
cat build/log/*.log | grep -E "error:" | sed 's/^[^:]*:[0-9]*:[0-9]*: //' | sed 's/‘[^’]*’/X/g' | sort | uniq -c | sort -rn | head -30
echo TOTAL $(cat build/log/*.log | grep -c "error:")
