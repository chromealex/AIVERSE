#!/bin/bash
# all files; needs ast/setup.pkl (made by the first run)
cd "$(dirname "$0")"
[ -f ast/setup.pkl ] || python3 tool/c2f.py bitset >/dev/null || exit 1
xargs -P4 -n3 python3 -W ignore tool/c2f.py < files.txt > log.txt 2>&1
ls ast/viewp_*.json 2>/dev/null | wc -l
grep -v ' 0 todo' log.txt | cut -c1-${1:-250}
