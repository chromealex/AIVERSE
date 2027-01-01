#!/bin/bash
# lnk.sh <out> <objs>
B=$NEMI_BUILD; o=$1; shift
g++ -o $o "$@" $NEMI_COMPARE/cmp15/fdg.o -Wl,--start-group $B/libnemi_engine.a $(ls $B/lib*.a | grep -v "editor\|nemi_engine.a\|nemi_fledge.a") -Wl,--end-group -Wl,--unresolved-symbols=ignore-all -Wl,--allow-multiple-definition -lsqlite3 -lpthread -ldl -lz 2>&1 | grep -E "error|multiple" | head
