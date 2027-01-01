# cc.sh SRC OUT: compiles a file of nemi_editor_core with the tree ${W:-@OLD@}
cd @BUILD@; C=$(ninja -t commands nemi_editor_core | grep -- "-c .*/apps/editor/core/FledgeOps.cpp\$" | tail -1)
A=$(echo "$C" | sed 's/ -MD.*//; s/^[^ ]*ccache //; s#@SOURCE@#${W:-@OLD@}#g; s/ -g / /')
cd ${W:-@OLD@}; eval $A -o $2 -c ${W:-@OLD@}/$1 2>&1 | grep -E "error|warning" -A3 | head -40
