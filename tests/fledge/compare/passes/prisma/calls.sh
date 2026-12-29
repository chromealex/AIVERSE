#!/bin/bash
# calls.sh CXX old|new [FLAGS]: the calls of PRISMA; objects of engine/render/Prisma*.cpp are made here, all else from bc
. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
R=$REPO; X=$1; W=$2; shift 2; [ $W = old ] && S=$OLD || S=$R; T=$WORK/pcalls_$W$X; mkdir -p $T
sed "s/^int nemiMain(/int main(/; /platform\/Platform.h/d" $R/tests/fledge/prisma_calls.cpp > $T/t.cpp; cp $R/tests/fledge/prisma_calls.cpp $T/t0.cpp; cp $R/tests/fledge/recorder.h $R/tests/fledge/relief_receivers.h $T/
[ -n "$TRACE" ] && sed -i 's#^void add(uint64_t v) {#void add(uint64_t v) { if (getenv("TR")) std::printf(" %llu", (unsigned long long)v);#; s#^void add(const char\* s) {#void add(const char* s) { if (getenv("TR")) std::printf("\\n%s", s ? s : "-");#; s#^void add(const void\* data, size_t size) {#void raw(const void* data, size_t size) { if (getenv("TR")) for (size_t i = 0; i + 4 <= size; i += 4) { float f; memcpy(\&f, (const char*)data + i, 4); std::printf(" %.9g", f); } }\n&#' $T/recorder.h
F="-std=c++20 -O1 -ffp-contract=off -fno-math-errno -w -I$S -I$S/libraries/include -I$S/third_party/lua -I$S/third_party $*"
( $X $F -c $T/t.cpp -o $T/t.o ) & ( $X $F -c $S/engine/render/Prisma.cpp -o $T/Prisma.o ) &
for f in ${EXTRA-engine/render/LocalFog.cpp engine/render/PhysicalSky.cpp engine/render/QualityGovernor.cpp engine/render/RtDenoise.cpp engine/render/RtReflections.cpp engine/render/WeatherVolumes.cpp engine/render/fledge/PrismaFrame.cpp engine/render/RtMaterials.cpp engine/gfx/fledge/GpuChoice.cpp} $([ $W = new ] && echo engine/render/fledge/PrismaStore.cpp engine/render/fledge/PrismaPasses.cpp engine/render/fledge/PrismaTogether.cpp engine/render/fledge/PrismaPicture.cpp engine/render/fledge/PrismaPrograms.cpp engine/render/PrismaCompositor.cpp engine/render/PrismaData.cpp); do ( $X $F -c $S/$f -o $T/$(basename $f .cpp).x.o ) & done; wait
[ -n "$ONLY" ] && true
FD=$WORK/allfdg.o; [ $W = old ] && FD=${OLDFDG:-$WORK/allfdg.o}
$X $T/t.o $T/Prisma.o $(ls $T/*.x.o 2>/dev/null) $FD -Wl,-z,muldefs -Wl,--start-group $(ls $BUILD/libnemi_*.a) -Wl,--end-group $L -lm -lpthread -ldl -o $T/t 2>&1 | grep -E 'undefined|error|cannot' | sort -u | head -8
