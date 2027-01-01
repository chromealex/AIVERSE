D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp36/try36.fdg $D/; cd $D
fledge build --release --lib static try36.fdg -o $NEMI_COMPARE/cmp36/libtry36.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try36.h $NEMI_COMPARE/cmp36/ 2>/dev/null; rm -f try36.fdg
