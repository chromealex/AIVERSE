# fzl.sh SRC OUT TREE OBJS... : compile a program against TREE, link with nemi_editor_core
S=$1; O=$2; export W=$3; shift 3; cd @BUILD@
cp $S $W/apps/editor/zz_fz.cpp; bash @WORK@/ccnew.sh apps/editor/zz_fz.cpp $O.o; rm $W/apps/editor/zz_fz.cpp
R=$(ninja -t commands nemi_editor_scene_adapter_tests | tail -1 | sed 's/^: && //; s/ && :.*$//; s/-Wl,--dependency-file[^ ]*//')
R=$(echo "$R" | sed "s#CMakeFiles/nemi_editor_scene_adapter_tests.dir/[^ ]*scene_entity_adapter_tests.cpp.o#$O.o $*#; s# -o nemi_editor_scene_adapter_tests# -o $O#")
cd @BUILD@; eval $R -Wl,-z,muldefs 2>&1 | grep -E "undefined|error" | sort -u | head
