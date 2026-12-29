cd @WORK@; OVER=@WORK@/tc/over EXTRA=@WORK@/tc/extra.fdg ONLY='view_tree view_extra' bash gx/few.sh 2>&1 | grep -v "^few" | cut -c1-1500; cd tc
cp ../few/nemi_fdg*.h inc/engine/fledge/generated/; F="-std=c++20 -O2 -DNDEBUG -w -include inc/engine/fledge/generated/nemi_fdg.h -Iinc -I@REPO@ -I@REPO@/libraries/include"
for q in main up; do g++ $F -c $q.cpp -o $q.o 2>&1 | grep error | head | cut -c1-250 & done; wait
g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all main.o up.o ../ul/o_new/gpu.o ../sv/o/n_Json.o ../sv/o/n_Fixed.o ../few/fdg.o ../gx/o_gcc/c_off.o -lm -lpthread -o t 2>&1 | grep -v warning | head -5; ./t 0 500 | tail -12
