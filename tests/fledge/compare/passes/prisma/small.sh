#!/bin/bash
# small.sh: $WORK/small.o with only the exports of post_frame and post_chain
. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
cd $REPO/engine/fledge
python3 - <<'P'
import re
s=open('exports/render.fdg').read()
out=["use post_frame","use post_chain","use post_cost","use post_effects","use post_passes","use post_view",""]
for part in s.split("\n\n"):
    if re.match(r"(//.*\n)*@export\(nemi_fdg_post_(scale_|lens_next|under|sun|compose|picture|meter|corners|mirrors|traced|movement|shutter|focus|together|adapt|screen|known|own_time|sizing|drawn|shift|phase)", part): out.append(part)
open('zz_small.fdg','w').write("\n".join(out)+"\n")
P
fledge build --release --lib static zz_small.fdg -o $WORK/libsmall.a | head -c 600; rm -f zz_small.fdg
rm -rf $WORK/sm; mkdir -p $WORK/sm; cd $WORK/sm; ar x $WORK/libsmall.a; ld -r -o all.o *.o; objcopy -w --keep-global-symbol='nemi_fdg_post_*' all.o $WORK/small.o; nm -g $WORK/small.o | grep -c ' T '
