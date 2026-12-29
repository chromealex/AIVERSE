cp $NEMI_COMPARE/cmp32/try32.fdg $NEMI_TREE/engine/fledge/; cd $NEMI_TREE/engine/fledge
fledge build --release --lib static try32.fdg -o $NEMI_COMPARE/cmp32/libtry32.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try32.h $NEMI_COMPARE/cmp32/ 2>/dev/null; rm -f try32.fdg
