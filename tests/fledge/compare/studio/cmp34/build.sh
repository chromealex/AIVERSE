D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp34/try34.fdg $D/; cd $D
fledge build --release --lib static try34.fdg -o $NEMI_COMPARE/cmp34/libtry34.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try34.h $NEMI_COMPARE/cmp34/ 2>/dev/null; rm -f try34.fdg
