cd $NEMI_COMPARE/cmp41
c++ -o cmp cmp.o o/*.o ../cmp30/o/*.o p_*.o ed.o libtry41.a -fuse-ld=bfd -ffunction-sections -Wl,--gc-sections -lm -lpthread -ldl 2>&1 | grep undefined | sort | uniq -c | sort -rn | head -${1:-15}
