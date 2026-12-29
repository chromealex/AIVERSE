cd $NEMI_COMPARE/cmp29
c++ -o cmp cmp.o -Wl,--unresolved-symbols=ignore-all o/*.o p/*.o ../cmp28/p/*.o ../cmp28/o/GamepadCommon.cpp.o ../cmp27/o/Fixed.cpp.o libtry29.a -Wl,--gc-sections -lm -lpthread -ldl 2>&1 | head
