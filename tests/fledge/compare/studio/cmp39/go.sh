cd $NEMI_COMPARE/cmp39
c++ -o cmp cmp.o o/*.o ../cmp30/o/*.o p_*.o ed.o libtry39.a -ffunction-sections -Wl,--gc-sections -lm -lpthread -ldl 2>&1 | grep undefined | sort | uniq -c | sort -rn | head -${1:-15}
