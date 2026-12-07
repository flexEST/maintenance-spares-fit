#!/bin/sh
set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -pedantic fit.cpp -o "$tmp/fit"
run(){ rc=0; "$tmp/fit" "$2" >"$tmp/out" 2>"$tmp/err" || rc=$?; test "$rc" -eq "$1"; }
run 1 examples/workshop.txt
grep -qx 'TOTAL priority=12 selected=2 deferred=2' "$tmp/out"
grep -qx 'DEFER compressor reason=allocated_elsewhere missing=belt:2' "$tmp/out"
grep -qx 'DEFER old_pump reason=initial_stock_shortfall missing=seal:1' "$tmp/out"
cp "$tmp/out" "$tmp/first"
awk '{a[NR]=$0} END{for(i=NR;i;i--)print a[i]}' examples/workshop.txt > "$tmp/in"
run 1 "$tmp/in"; cmp "$tmp/first" "$tmp/out"
printf 'stock x 2\njob a 1 x=1\njob b 3 x=1\n' > "$tmp/in"
run 0 "$tmp/in"; grep -qx 'LEFT x=0' "$tmp/out"
printf 'stock x 0\njob a 1 x=1\n' > "$tmp/in"
run 1 "$tmp/in"; grep -qx 'TOTAL priority=0 selected=0 deferred=1' "$tmp/out"
printf 'stock x 2\njob a 6 x=2\njob b 3 x=1\njob c 3 x=1\n' > "$tmp/in"
run 1 "$tmp/in"; grep -qx 'TOTAL priority=6 selected=2 deferred=1' "$tmp/out"
printf 'stock x 1\njob z 3 x=1\njob a 3 x=1\n' > "$tmp/in"
run 1 "$tmp/in"; grep -qx 'SELECT a priority=3' "$tmp/out"
printf 'job a 1 x=1\n' > "$tmp/in"
run 2 "$tmp/in"; grep -q 'undeclared part' "$tmp/err"
printf 'stock x 2\njob a 1 x=1 x=1\n' > "$tmp/in"
run 2 "$tmp/in"; grep -q 'repeated part' "$tmp/err"
echo '8 CLI scenarios passed.'
