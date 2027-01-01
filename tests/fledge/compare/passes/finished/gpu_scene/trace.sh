#!/bin/bash
# trace.sh TEST PART(function name): first difference of the calls
. "$(dirname "${BASH_SOURCE[0]}")/../../env.sh"
R=$REPO; T=$WORK/gstr; mkdir -p $T/tests/fledge
python3 - $1 $2 <<'P'
import sys,re
t=open('$REPO/tests/fledge/recorder.h').read()
t=t.replace("void add(uint64_t v) { add(&v, 8); }","void add(uint64_t v) { std::printf(\"%llu\\n\",(unsigned long long)v); add(&v, 8); }")
t=t.replace("void add(const char* s) { add(","void add(const char* s) { std::printf(\"\\n%s \",s?s:\"-\"); add(")
t=t.replace("    const auto* p = static_cast<const uint8_t*>(data);\n    for (","    const auto* p = static_cast<const uint8_t*>(data);\n    if (size>8 && size<4000) { std::printf(\"bytes\"); for (size_t i=0;i+4<=size;i+=4) { uint32_t u; std::memcpy(&u,p+i,4); std::printf(\" %x\",u);} std::printf(\"\\n\"); }\n    for (",1)
open('$WORK/gstr/tests/fledge/recorder.h','w').write(t)
t=open(f'$REPO/tests/fledge/{sys.argv[1]}.cpp').read()
t=re.sub(r'    check\("(\w+)"[^\n]*\n',lambda m:m[0] if m[1]==sys.argv[2] else "",t)
open('$WORK/gstr/t.cpp','w').write(t.replace('"tests/fledge/recorder.h"','"$WORK/gstr/tests/fledge/recorder.h"'))
P
N=trace; SRC=$T/t.cpp LINES_MAX=0 $HERE/finished/gpu_scene/cmp.sh trace clang++
python3 - <<'P'
from itertools import zip_longest
a=open('$WORK/gs_traceclang++/n.txt'); b=open('$WORK/gs_traceclang++/o.txt'); last=[]
for i,(x,y) in enumerate(zip_longest(a,b,fillvalue='END')):
    if x!=y:
        print("line",i); print("".join(last[-22:]))
        xs,ys=x.split(),y.split(); d=[k for k in range(max(len(xs),len(ys))) if xs[k:k+1]!=ys[k:k+1]]
        print("NEW",x[:300],"\nOLD",y[:300],"\nwords",d[:12],[xs[k:k+1] for k in d[:12]],[ys[k:k+1] for k in d[:12]])
        print("n+","".join(a.readline()[:120] for _ in range(6))); print("o+","".join(b.readline()[:120] for _ in range(6))); break
    last.append(x[:200] if len(x)<200 else x[:200]+"\n"); last=last[-24:]
else: print("same",i)
P
