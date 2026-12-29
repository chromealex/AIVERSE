#!/bin/bash
# glue.sh <out.a> [list of files]: the C++ of the worktree at -O0; a file is made again when it or a file it includes is newer
W=$NEMI_TREE; K=$NEMI_COMPARE/glue; mkdir -p $K; export W K
one(){ f=$1; o=$K/$(echo $f | tr '/' '_').o
 if [ -f $o ] && [ -f $o.d ]; then new=0; for h in $(sed 's/^[^:]*://;s/\\$//' $o.d); do [ $h -nt $o ] && { new=1; break; }; done; [ $new = 0 ] && return; fi
 bash $NEMI_COMPARE/next/cc.sh -O0 -w -MMD -MF $o.d -c $W/$f -o $o 2> $o.err || { rm -f $o; echo "FAIL $f"; }; }
export -f one
cd $W; { find engine -name '*.cpp' | grep -vE "engine/(platform|xr|grpc|net/grpc)/|/tests?/|[Ww]in|Android|Metal|Web|Apple"; ls apps/studio-native/StudioAssetCatalog.cpp; ls apps/editor/core/*.cpp apps/editor/fledge/*.cpp; } | nice xargs -P${P:-3} -I{} bash -c 'one {}'
rm -f $1; find $K -name '*.o' | xargs ar rcs $1; echo made
