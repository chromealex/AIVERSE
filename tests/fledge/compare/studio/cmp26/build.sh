cp $NEMI_COMPARE/cmp26/try26.fdg $NEMI_TREE/engine/fledge/; cd $NEMI_TREE/engine/fledge
fledge build --release --lib static try26.fdg -o $NEMI_COMPARE/cmp26/libtry26.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try26.h $NEMI_COMPARE/cmp26/ 2>/dev/null; rm -f try26.fdg
