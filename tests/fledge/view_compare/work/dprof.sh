cd @WORK@; valgrind --tool=callgrind --callgrind-out-file=cd.out dr/sim ${1:-0} ${2:-3} ${3:-0} s 2>&1 | tail -1; callgrind_annotate cd.out | sed -n '25,60p' | cut -c1-140
