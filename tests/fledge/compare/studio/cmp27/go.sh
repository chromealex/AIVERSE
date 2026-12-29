cd $NEMI_COMPARE/cmp27
bash ../next/cc.sh -O1 -I$PWD -c $PWD/cmp.cpp -o $PWD/cmp.o 2>&1 | grep -E " error |error:" | head -20
c++ -o cmp cmp.o -Wl,--unresolved-symbols=ignore-all o/*.o p/*.o libtry27.a -Wl,--gc-sections -lm -lpthread -ldl 2>&1 | head
