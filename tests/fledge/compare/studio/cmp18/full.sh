B=$NEMI_BUILD; o=$1; shift
g++ -o $o "$@" StudioAssetCatalog.o EditorOps.o edf.o fdg.o -Wl,--allow-multiple-definition -Wl,--start-group $NEMI_COMPARE/glue.a $(ls $B/lib*.a | grep -v "editor_fledge\|nemi_fledge.a") -Wl,--end-group -lsqlite3 -lpthread -ldl -lz -lcrypto 2>&1 | grep -E "undefined ref" | sed 's/.*undefined/undefined/' | sort | uniq -c | sort -rn | head -${N:-25}
