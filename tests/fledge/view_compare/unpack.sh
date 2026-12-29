#!/bin/sh
# Copies the programs of this folder into a folder to work in and puts real paths in: see README.md.
#   WORK=<empty folder> BUILD=<build folder of the engine> FLEDGE=<compiler> FLEDGE_REPO=<clone of chromealex/fledge> sh tests/fledge/view_compare/unpack.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$here/../../.." && pwd)
mkdir -p "$WORK"
cp -r "$here/work/." "$here/scripts" "$WORK/"
grep -rlE '@(REPO|WORK|BUILD|FLEDGE|FLEDGE_REPO|HOME)@' "$WORK" | while read -r f; do
	sed -i.bak -e "s#@REPO@#$REPO#g" -e "s#@WORK@#$WORK#g" -e "s#@BUILD@#${BUILD:-$WORK/build}#g" -e "s#@FLEDGE_REPO@#${FLEDGE_REPO:-$WORK/fledge}#g" \
		-e "s#@FLEDGE@#$FLEDGE#g" -e "s#@HOME@#$HOME#g" "$f"
	rm "$f.bak"
done
# Two objects that the programs link.
mkdir -p "$WORK/gx/o_gcc" "$WORK/sv/o" "$WORK/ow/o" "$WORK/ow/inc/engine/fledge/generated"
[ -f "${FLEDGE_REPO:-$WORK/fledge}/std/c.c" ] && gcc -O2 -w -c "${FLEDGE_REPO:-$WORK/fledge}/std/c.c" -o "$WORK/gx/o_gcc/c_off.o"
g++ -std=c++20 -O2 -DNDEBUG -w -I"$REPO" -I"$REPO/libraries/include" -c "$REPO/engine/core/Fixed.cpp" -o "$WORK/sv/o/n_Fixed.o"
