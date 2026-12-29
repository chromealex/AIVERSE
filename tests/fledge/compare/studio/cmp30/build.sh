D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp30/try30.fdg $D/; cd $D
fledge build --release --lib static try30.fdg -o $NEMI_COMPARE/cmp30/libtry30.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try30.h $NEMI_COMPARE/cmp30/ 2>/dev/null; rm -f try30.fdg
