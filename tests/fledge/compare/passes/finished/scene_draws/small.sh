#!/bin/bash
# small.sh "MODULES" "EXPORT REGEX": $WORK/r3small.o with only these exports
. "$(dirname "${BASH_SOURCE[0]}")/../../env.sh"
cd $REPO/engine/fledge
python3 - "$1" "$2" <<'P'
import re,sys
s=open('exports/render.fdg').read(); out=["use "+m for m in sys.argv[1].split()]+[""]
for p in s.split("\n\n"):
    if re.match(r"(//.*\n)*@export\(nemi_fdg_("+sys.argv[2]+r")\)", p): out.append(p)
open('zz_r3.fdg','w').write("\n".join(out)+"\n")
P
fledge build --release --lib static zz_r3.fdg -o $WORK/libr3.a | head -c 600; rm -f zz_r3.fdg
rm -rf $WORK/sr; mkdir -p $WORK/sr; cd $WORK/sr; ar x $WORK/libr3.a; ld -r -o all.o *.o; objcopy -w --keep-global-symbol='nemi_fdg_*' all.o $WORK/r3small.o; nm -g $WORK/r3small.o | grep -c ' T '
