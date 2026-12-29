# objs.sh <outdir> <flags> -- file...: compiles sources of the tree in parallel (2)
O=$1; F=$2; shift 3; mkdir -p $O; printf '%s\n' "$@" | xargs -P ${P:-3} -I{} sh -c 'f={}; o='$O'/$(basename $f).o; [ -e $o ] || bash $NEMI_COMPARE/next/cc.sh '"$F"' -ffunction-sections -fdata-sections -c $NEMI_TREE/$f -o $o 2>&1 | grep -E "error" | head -5'
