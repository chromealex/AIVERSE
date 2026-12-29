cd $NEMI_COMPARE/cmp28; bash ../next/cc.sh -O1 -c $PWD/cmp.cpp -o $PWD/cmp.o 2>&1 | grep error: | head -8; bash go.sh
