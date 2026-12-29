D=$NEMI_TREE/apps/editor/fledge; cp $NEMI_COMPARE/cmp33/try33.fdg $D/; cd $D
fledge build --release --lib static try33.fdg -o $NEMI_COMPARE/cmp33/libtry33.a 2>&1 | grep -v '"ok":true' | head -c 2500
mv -f try33.h $NEMI_COMPARE/cmp33/ 2>/dev/null; rm -f try33.fdg
