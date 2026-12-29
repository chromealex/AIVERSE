D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp41/try41.fdg $D/; cd $D
fledge build --release --lib static try41.fdg -o $NEMI_COMPARE/cmp41/libtry41.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try41.h $NEMI_COMPARE/cmp41/ 2>/dev/null; rm -f try41.fdg
