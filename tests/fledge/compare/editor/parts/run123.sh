cd @WORK@; for x in aa ab ac; do (for w in ${WH:-old new}; do timeout 100 ./fz123.$w ${1:-1500} $(cat l123.$x) > r123.$w.$x 2>e123.$w.$x; echo "$w $x exit $?"; done) & done; wait
for x in aa ab ac; do wc -l < r123.old.$x; diff -a r123.old.$x r123.new.$x | grep -ac "^<"; done
