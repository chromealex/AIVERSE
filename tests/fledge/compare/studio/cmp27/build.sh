cp $NEMI_COMPARE/cmp27/try27.fdg $NEMI_TREE/engine/fledge/; cd $NEMI_TREE/engine/fledge
fledge build --release --lib static try27.fdg -o $NEMI_COMPARE/cmp27/libtry27.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try27.h $NEMI_COMPARE/cmp27/ 2>/dev/null; rm -f try27.fdg
