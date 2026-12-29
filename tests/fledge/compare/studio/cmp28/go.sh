cd $NEMI_COMPARE/cmp28
c++ -o cmp cmp.o -Wl,--unresolved-symbols=ignore-all o/*.o p/*.o libtry28.a -Wl,--gc-sections -lm -lpthread -ldl 2>&1 | head
