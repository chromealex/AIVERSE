cd $NEMI_COMPARE/cmp36
c++ -o cmp cmp.o o/*.o ../cmp30/o/*.o ../cmp30/p/*.o libtry36.a -ffunction-sections -Wl,--gc-sections -lm -lsqlite3 -lpthread -ldl 2>&1 | grep undefined | sort | uniq -c | sort -rn | head -${1:-15}
