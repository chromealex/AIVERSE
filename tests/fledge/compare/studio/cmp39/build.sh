D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp39/try39.fdg $D/; cd $D
fledge build --release --lib static try39.fdg -o $NEMI_COMPARE/cmp39/libtry39.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try39.h $NEMI_COMPARE/cmp39/ 2>/dev/null; rm -f try39.fdg
