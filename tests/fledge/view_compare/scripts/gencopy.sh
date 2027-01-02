cd @REPO@/engine/fledge/generated; for f in *; do cmp -s $f @REPO@/engine/fledge/generated/$f || { cp $f @REPO@/engine/fledge/generated/$f; echo $f; }; done
