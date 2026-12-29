g++ -o cmp [A-Z]*.o cmp.o br.o fdg.o -Wl,--start-group $NEMI_BUILD/libnemi_engine.a -Wl,--end-group -lpthread -ldl -lz
