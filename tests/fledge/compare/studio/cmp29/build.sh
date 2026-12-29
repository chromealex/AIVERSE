D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp29/try29.fdg $D/; cd $D
fledge build --release --lib static try29.fdg -o $NEMI_COMPARE/cmp29/libtry29.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try29.h $NEMI_COMPARE/cmp29/ 2>/dev/null; rm -f try29.fdg
