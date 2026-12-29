# lnk.sh <out> <objects...>: with the library of the worktree
B=$NEMI_BUILD; F=$NEMI_COMPARE/cmp6; o=$1; shift
g++ -o $o "$@" $F/{EditorOps,StudioPanels,MarkupRecords,StudioTexts,ed,ResourceRepair}.o -Wl,--start-group $B/libnemi_engine.a $B/libnemi_fledge.a $(ls $B/lib*.a | grep -v "editor_fledge\|nemi_engine.a\|nemi_fledge.a\|editor_core") -Wl,--end-group -Wl,--unresolved-symbols=ignore-all $NEMI_BUILD/libnemi_editor_core.a -lsqlite3 -lpthread -ldl -lz 2>&1 | grep -E "undefined|multiple" | head
