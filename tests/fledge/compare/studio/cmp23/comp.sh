W=$NEMI_TREE; O=$NEMI_COMPARE/cmp23/o
for f in "$@"; do echo $f; done | xargs -P4 -I{} bash -c 'bash $NEMI_COMPARE/next/cc.sh -O1 -ffunction-sections -fdata-sections -c '$W'/{} -o '$O'/$(echo {} | tr / _).o 2>&1 | grep -E "error" | head -5'
