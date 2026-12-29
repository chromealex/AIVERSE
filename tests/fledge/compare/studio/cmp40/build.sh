D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp40/try40.fdg $D/; cd $D
fledge build --release --lib static try40.fdg -o $NEMI_COMPARE/cmp40/libtry40.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try40.h $NEMI_COMPARE/cmp40/ 2>/dev/null; rm -f try40.fdg
