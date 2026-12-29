D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp31/try31.fdg $D/; cd $D
fledge build --release --lib static try31.fdg -o $NEMI_COMPARE/cmp31/libtry31.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try31.h $NEMI_COMPARE/cmp31/ 2>/dev/null; rm -f try31.fdg
