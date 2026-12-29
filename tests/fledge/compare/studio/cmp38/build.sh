D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp38/try38.fdg $D/; cd $D
fledge build --release --lib static try38.fdg -o $NEMI_COMPARE/cmp38/libtry38.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try38.h $NEMI_COMPARE/cmp38/ 2>/dev/null; rm -f try38.fdg
