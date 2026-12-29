#!/bin/bash
# build.sh: the C library (scalar and SSE) once, then the scenes, the fuzz and the numbers of the package's tests for C and Fledge
set -e; . "$(dirname "$0")/common.sh"
CC="gcc -std=gnu17 -O2 -DNDEBUG -ffp-contract=off -I$B/include -I$B/src"; export CC
for k in none sse; do [ -f libc_$k.a ] && continue; mkdir -p o_$k; f=""; [ $k = none ] && f=-DBOX3D_DISABLE_SIMD
ls "$B"/src/*.c | xargs -P4 -I{} sh -c "$CC $f -c '{}' -o o_$k/\$(basename '{}').o"; ar rcs libc_$k.a o_$k/*.o; done
for k in none sse; do for p in scenes pack; do $CC -I"$HERE" "$HERE/$p.c" libc_$k.a -lm -lpthread -o ${p}_$k & done; done
$CC -I"$HERE" "$HERE/fuzz.c" libc_none.a -lm -lpthread -o fuzz_none & wait
rm -f pkg/*.fdg; cp "$PACKAGE"/*.fdg "$HERE"/*.fdg pkg/
for p in scenes fuzz; do "$FLEDGE" build pkg/$p.fdg --release | head -c 600; mv $p ${p}_fdg; done
