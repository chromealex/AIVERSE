#!/bin/bash
# cmpo.sh [N]: only relink/compile tests with TRACE and show the first difference
. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
cd $HERE/prisma
for w in old new; do T=$WORK/pcalls_${w}clang++; [ $w = old ] && S=$OLD FD=$WORK/allfdg_old.o || { S=$REPO; FD=$WORK/allfdg.o; }
( [ -x $T/tr ] && [ -z "$RELINK" ] && [ $T/tr -nt $FD ] && exit; mkdir -p $T/x; sed "s/^int nemiMain(/int main(/; /platform\/Platform.h/d" $REPO/tests/fledge/prisma_calls.cpp | sed "s/word(d.label, d.linearTarget, d.glslFragment != nullptr);/word(d.label, d.linearTarget, d.glslFragment != nullptr), add(d.glslFragment), add(d.msl), add(d.glslVertex);/" > $T/x/t.cpp; cp $REPO/tests/fledge/recorder.h $REPO/tests/fledge/relief_receivers.h $T/x/
python3 - $T/x/recorder.h <<'P'
import sys
p=sys.argv[1];s=open(p).read()
s=s.replace('void add(const void* data, size_t size) {','void add(const void* data, size_t size) {\n if (getenv("TR")) for (size_t i = 0; i + 4 <= size; i += 4) { float f; memcpy(&f, (const char*)data + i, 4); std::printf(" %.9g", f); }')
s=s.replace('void add(uint64_t v) { add(&v, 8); }','void raw(const void* d, size_t n) { const auto* p = (const uint8_t*)d; for (size_t i = 0; i < n; ++i) digest = (digest ^ p[i]) * 16777619u; }\nvoid add(uint64_t v) { if (getenv("TR")) std::printf(" %llu", (unsigned long long)v); raw(&v, 8); }')
s=s.replace('void add(const char* s) { add(s ?','void add(const char* s) { if (getenv("TR")) std::printf("\\n%s", s ? s : "-"); raw(s ?')
open(p,'w').write(s)
P
clang++ -std=c++20 -O1 -w -I$S -I$S/libraries/include -I$S/third_party/lua -I$S/third_party -c $T/x/t.cpp -o $T/x/t.o && clang++ $T/x/t.o $T/Prisma.o $T/*.x.o $FD -Wl,-z,muldefs -Wl,--start-group $(ls $BUILD/libnemi_*.a) -Wl,--end-group -lm -lpthread -ldl -o $T/tr ) & done; wait
for w in old new; do TR=1 STEPS=1 timeout 100 $WORK/pcalls_${w}clang++/tr ${1:-1} $2 | md5sum > $WORK/tr_$w.txt 2>/dev/null & done; wait
wc -l $WORK/tr_old.txt $WORK/tr_new.txt | head -2; n=$(cmp $WORK/tr_old.txt $WORK/tr_new.txt | sed 's/.*line //'); [ -z "$n" ] && { echo EQUAL; exit; }
echo "first at line $n"; for w in old new; do echo "== $w"; sed -n "$((n>4?n-4:1)),$((n+5))p" $WORK/tr_$w.txt | cut -c1-260; done
