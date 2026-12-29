D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp37/try37.fdg $D/; cd $D
fledge build --release --lib static try37.fdg -o $NEMI_COMPARE/cmp37/libtry37.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try37.h $NEMI_COMPARE/cmp37/ 2>/dev/null; rm -f try37.fdg
