cp $NEMI_COMPARE/cmp28/try28.fdg $NEMI_TREE/engine/fledge/; cd $NEMI_TREE/engine/fledge
fledge build --release --lib static try28.fdg -o $NEMI_COMPARE/cmp28/libtry28.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try28.h $NEMI_COMPARE/cmp28/ 2>/dev/null; rm -f try28.fdg
