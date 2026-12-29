#!/bin/bash
# rcalls.sh CXX old|new [FLAGS]: the calls of Renderer3D; Renderer3D*.cpp are compiled here, all else from bc
. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
R=$REPO; X=$1; W=$2; shift 2; [ $W = old ] && S=$OLD || S=$R; T=$WORK/rcalls_$W$X; mkdir -p $T
sed "s/^int nemiMain(/int main(/; /platform\/Platform.h/d" $R/tests/fledge/renderer_calls.cpp > $T/t.cpp; cp $R/tests/fledge/recorder.h $T/
F="-std=c++20 -O1 -ffp-contract=off -fno-math-errno -w -I$S -I$S/libraries/include -I$S/third_party/lua -I$S/third_party $*"
export X F T
one() { o=$T/$(basename $1 .cpp).o; d=$T/$(basename $1 .cpp).k; k=$( { echo "$F"; $X $F -MM $1 2>/dev/null | tr ' \\' '\n\n' | grep / | sort -u | xargs cat; } | md5sum); [ -f $o ] && [ "$k" = "$(cat $d 2>/dev/null)" ] && exit 0; rm -f $o; $X $F -c $1 -o $o 2>&1 | grep -E "error|Error" | head -5; [ -f $o ] && echo "$k" > $d; }
export -f one
ls $T/t.cpp $S/engine/render/Renderer3D*.cpp $(cd $S; for g in $(cat $HERE/rglue.txt 2>/dev/null); do [ -f $g ] && echo $S/$g; done) | xargs -P 4 -I{} bash -c 'one {}'
FD=$WORK/allfdg.o; [ $W = old ] && FD=${OLDFDG:-$WORK/allfdg.o}
$X $T/*.o $WORK/rsup.a $FD -Wl,-z,muldefs -Wl,--start-group $(ls $BUILD/libnemi_*.a) -Wl,--end-group -lm -lpthread -ldl -o $T/t 2>&1 | grep -E 'undefined|error|cannot' | sort -u | head -12
