cd $NEMI_TREE/engine/fledge && fledge build --release --lib static scene_try.fdg -o $NEMI_COMPARE/cmp25/libtry.a 2>&1 | grep -v '"ok":true' | head -c 1500 & 
cd $NEMI_COMPARE/cmp25; bash ../next/cc.sh -O1 -I$PWD -c $PWD/cmp.cpp -o $PWD/cmp.o 2>&1 | grep error; wait; bash link.sh; timeout 80 ./cmp $1 > out.txt; echo exit $?; grep -a "differ\|hurt" out.txt
