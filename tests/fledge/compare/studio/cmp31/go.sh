cd $NEMI_COMPARE/cmp31
c++ -o cmp cmp.o ../cmp30/o/*.o ../cmp30/p/*.o libtry31.a -ffunction-sections -Wl,--gc-sections -lm -lpthread -ldl 2>&1 | grep undefined | sort | uniq -c | sort -rn | head -${1:-15}
