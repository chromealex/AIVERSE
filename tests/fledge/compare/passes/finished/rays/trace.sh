#!/bin/bash
# trace.sh: first difference of each of the three parts
. "$(dirname "${BASH_SOURCE[0]}")/../../env.sh"
T=$WORK/rays_clang++; R=$REPO; O=$OLD
python3 - <<'P'
t=open('$REPO/tests/fledge/ray_passes.cpp').read()
t=t.replace("void add(uint64_t v) { add(&v, 8); }","void add(uint64_t v) { std::printf(\"%llu\\n\",(unsigned long long)v); add(&v, 8); }")
t=t.replace("void add(const char* s) { add(","void add(const char* s) { std::printf(\"\\n%s \",s?s:\"-\"); add(")
t=t.replace("""    const auto* p = static_cast<const uint8_t*>(data);
    for (""","""    const auto* p = static_cast<const uint8_t*>(data);
    if (size>8 && size<4000) { std::printf("bytes"); for (size_t i=0;i+4<=size;i+=4) { float f; uint32_t u; std::memcpy(&f,p+i,4); std::memcpy(&u,p+i,4); std::printf(" %g/%x",f,u);} std::printf("\\n"); }
    for (""",1)
t=t.replace('check("mirrors", mirrors(), 0);','const char* w=getenv("PART"); if(*w==\'m\') check("mirrors", mirrors(), 0);').replace('check("smooths"','if(*w==\'s\') check("smooths"').replace('check("poses"','if(*w==\'p\') check("poses"')
open('$WORK/trace.cpp','w').write(t)
P
F="-std=c++20 -O1 -ffp-contract=off -fno-math-errno -w"
for s in n o; do D=$R; [ $s = o ] && D=$O; (clang++ $F -I$D -c $WORK/trace.cpp -o $T/${s}tr.o; clang++ $T/${s}tr.o $T/${s}RtDeform.o $T/${s}RtDenoise.o $T/${s}RtReflections.o $T/${s}RtMaterials.o $WORK/allfdg.o -Wl,-z,muldefs -Wl,--start-group $(ls $BUILD/libnemi_*.a) -Wl,--end-group -lm -lpthread -ldl -o $T/${s}tr) & done; wait
for p in ${1:-m s p}; do echo "== $p"; for s in n o; do PART=$p $T/${s}tr | head -c 900000000 > $WORK/tr_$s$p & done; wait; python3 - $p <<'P'
import sys
p=sys.argv[1]; a=open('$WORK/tr_n'+p).read().split('\n'); b=open('$WORK/tr_o'+p).read().split('\n')
for i,(x,y) in enumerate(zip(a,b)):
    if x!=y:
        print("line",i,"of",len(a),len(b)); print("\n".join(l[:200] for l in a[max(0,i-14):i]))
        xs,ys=x.split(),y.split()
        print("NEW",[(k,q) for k,(q,r) in enumerate(zip(xs,ys)) if q!=r][:12],x[:200] if len(xs)!=len(ys) else ""); print("OLD",[(k,r) for k,(q,r) in enumerate(zip(xs,ys)) if q!=r][:12],y[:200] if len(xs)!=len(ys) else ""); print("\n".join("n "+l[:100] for l in a[i+1:i+6])); print("\n".join("o "+l[:100] for l in b[i+1:i+6])); break
else: print("same")
P
done
