g++ -o cmpw [A-Z]*.o w/*.o cmpw.o bw.o br.o fdg.o -Wl,--start-group $NEMI_BUILD/libnemi_engine.a -Wl,--end-group -lpthread -ldl -lz 2>&1 | grep -o "undefined ref.*" | sort -u| head -30
