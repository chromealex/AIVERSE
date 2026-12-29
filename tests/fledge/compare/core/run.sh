#!/bin/bash
# run.sh water|surfaces FROM TO: random scenes in the old C++ of the renderer and in Fledge, on two devices that write down every call.
# FLEDGE: the compiler of engine/fledge/generated/VERSION. OLD: a worktree that still has the C++. LIBS: a build of it, only its libraries are taken.
set -e
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../../.." && pwd); name=$1; work=${WORK:-$(mktemp -d)}
mkdir -p "$work/fdg"
cp -rL "$root"/engine/fledge/*.fdg "$root"/engine/fledge/fledge.* "$root"/engine/fledge/*.c "$work/fdg/" 2>/dev/null || true
cp "$root"/tests/fledge/modules/*.fdg "$root"/tests/fledge/modules/*.c "$here/$name"/*.fdg "$work/fdg/"
(cd "$work/fdg" && "$FLEDGE" build --release --lib shared "${name}_compare.fdg" -o "$work/w.so")
flags="-std=c++20 -O1 -ffp-contract=off -fno-math-errno -w -I$OLD -I$OLD/libraries/include -I$OLD/third_party/lua -I$OLD/third_party"
g++ $flags -c "$here/$name/t.cpp" -o "$work/t.o"
g++ $flags -c "$OLD/engine/compute/fledge/DeviceDoor.cpp" -o "$work/door.o"
g++ -rdynamic "$work/t.o" "$work/door.o" -Wl,--start-group "$LIBS"/libnemi_{fledge,engine,models,macro,system,shader_graph,pack,gfx_cpu}.a -Wl,--end-group \
	-Wl,--gc-sections -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all -lm -lpthread -ldl -o "$work/t"
"$work/t" "$2" "$3" "$work/w.so"
