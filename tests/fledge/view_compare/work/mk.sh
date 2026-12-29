FL="-std=c++20 -O3 -DNDEBUG -fno-fast-math -w"; N=@REPO@
(cd $N; FLEDGE=@FLEDGE@ python3 tools/fledge/generate.py nemi_fdg | cut -c1-1500|tail -1; cd ../fz; gcc -O3 -DNDEBUG -fno-fast-math -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c $N/engine/fledge/generated/nemi_fdg.c -o fdg.o)&
g++ $FL -Dnemi=oldnemi -Ioldinc -I$N/libraries/include -c ff_old.cpp -o ff_old.o &
g++ $FL -Wall -Wextra -I$N -I$N/libraries/include -c $N/engine/fx/FxEffect.cpp -o n_FxEffect.o & 
g++ $FL -c ff.cpp -o ff.o & wait
g++ $FL -I$N -I$N/libraries/include -c ff_new.cpp -o ff_new.o
g++ crc.cpp ff.o ff_old.o ff_new.o o_*.o n_*.o fdg.o -lpthread -lm -o ff
