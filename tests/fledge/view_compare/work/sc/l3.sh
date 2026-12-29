g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all leak.o sur.o ../gr/x/n_Json.o ../gr/x/n_Fixed.o try.o ../gx/o_gcc/{gpu,c_off}.o -lm -lpthread -o lk 2>&1 | grep -v warning | head
