cd $NEMI_COMPARE/cmp25; bash ../next/cc.sh -O1 $3 -I$PWD -c $PWD/$1.cpp -o $PWD/$2 2>&1 | grep -E "error|required from here" | head -20
