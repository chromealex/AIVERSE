cd $NEMI_COMPARE/cmp30
c++ -o cmp cmp.o o/*.o p/*.o libtry30.a -ffunction-sections -Wl,--gc-sections -lm -lpthread -ldl 2>&1 | grep undefined | sort | uniq -c | sort -rn | head -${1:-15}
