#!/bin/bash
# Builds the comparison of trail_pass.fdg and cover_pass.fdg with Renderer3DMotion.cpp and Renderer3DReactive.cpp, with GCC and with Clang.
# `FLEDGE=... tests/fledge/compare/trail/build.sh OUT`, then `OUT/t-g++ 0 5000`: compares random scenes 0 to 5000. With NEMI_TRACE=1 in the
# environment every call of both sides is a line on stderr. `fledge fetch --locked` in engine/fledge has to have run once.
set -eo pipefail
H=$(cd "$(dirname "$0")" && pwd); R=$(cd "$H/../../../.." && pwd); mkdir -p "$1"; O=$(cd "$1" && pwd)
rm -rf "$O/modules" && mkdir "$O/modules" && cp "$R"/engine/fledge/*.fdg "$R"/engine/fledge/*.c "$R"/engine/fledge/fledge.* "$H/trail_game.fdg" "$O/modules/"
(cd "$O/modules" && "${FLEDGE:-fledge}" build --release --lib static trail_game.fdg -o "$O/libtrail.a" --emit-c "$O/trail_game.c")
sed -i '/^enum {/d' "$O/trail_game.h"
for CXX in g++ clang++; do
	jobs=()
	for f in "$H/t.cpp" "$R"/engine/render/Renderer3D{Motion,Reactive}.cpp "$R/engine/compute/fledge/DeviceDoor.cpp"; do
		$CXX -std=c++20 -O1 -fno-access-control -ffunction-sections -fdata-sections -DNDEBUG -fno-pie -ffp-contract=off -w -I"$O" -I"$R" -I"$R/engine" \
			-I"$R/libraries/include" -I"$R/third_party/stb" -c "$f" -o "$O/$CXX-$(basename "$f" .cpp).o" & jobs+=($!)
	done
	for j in "${jobs[@]}"; do wait "$j"; done
	# What the pass never reaches is not linked: no build of the engine is needed.
	$CXX "$O/$CXX"-*.o "$O/libtrail.a" -no-pie -Wl,--gc-sections -Wl,--unresolved-symbols=ignore-all -lpthread -ldl -lm -o "$O/t-$CXX"
done
