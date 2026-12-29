#!/bin/bash
# setup.sh [CXX]: what the comparisons of the renderer of scenes need, in $WORK: the tree of the old engine, its Fledge as one object, the objects of
# the old renderer and of what it calls (support.txt). What is there already is kept. See README.md.
. "$(dirname "$0")/env.sh"
export X=${1:-clang++}
if [ ! -d "$OLD/engine" ]; then mkdir -p "$OLD"; git -C "$REPO" archive "$OLD_COMMIT" | tar x -C "$OLD" || exit 1; fi
if [ ! -f "$WORK/allfdg_old.o" ]; then
	mkdir -p "$WORK/fdg_old"
	(cd "$OLD" && ls engine/fledge/generated/nemi_fdg*.c | xargs -P "$(nproc)" -I{} sh -c 'cc -std=gnu11 -O1 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -ffunction-sections -fdata-sections -w -I . -c {} -o "$WORK/fdg_old/$(basename {} .c).o"') || exit 1
	cc -r -o "$WORK/allfdg_old.o" "$WORK"/fdg_old/*.o
fi
export F="-std=c++20 -O1 -ffp-contract=off -fno-math-errno -ffunction-sections -fdata-sections -w -I$OLD -I$OLD/libraries/include -I$OLD/third_party/lua -I$OLD/third_party"
export R=$WORK/renderer_$X S=$WORK/support_$X; mkdir -p "$R" "$S"
one() { o=$2/$(echo "$1" | tr / _).o; [ -f "$o" ] || $X $F -c "$OLD/$1" -o "$o" 2>&1 | grep -E "error" | head -3; }
export -f one
(cd "$OLD" && ls engine/render/Renderer3D*.cpp) | xargs -P "$(nproc)" -I{} bash -c 'one {} "$R"'
xargs -a "$HERE/support.txt" -P "$(nproc)" -I{} bash -c 'one {} "$S"'
rm -f "$S.a"; ar rcs "$S.a" "$S"/*.o
echo "ready: $(ls "$R"/*.o | wc -l) objects of the renderer, $(ls "$S"/*.o | wc -l) of $(wc -l < "$HERE/support.txt") of what it calls"
