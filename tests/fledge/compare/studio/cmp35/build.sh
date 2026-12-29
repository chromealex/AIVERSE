D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp35/try35.fdg $D/; cd $D
fledge build --release --lib static try35.fdg -o $NEMI_COMPARE/cmp35/libtry35.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try35.h $NEMI_COMPARE/cmp35/ 2>/dev/null; rm -f try35.fdg
