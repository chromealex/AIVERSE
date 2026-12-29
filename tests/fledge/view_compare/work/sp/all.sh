cd @WORK@; N=@REPO@; FL="-std=c++20 -O3 -DNDEBUG -fno-fast-math -w -Wfatal-errors"
[ -z "$1" ] && { python3 mini.py; gcc -O3 -DNDEBUG -fno-fast-math -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c mini/nemi_fdg.c -o sp/fdg.o; bash sp/gh.sh; }
g++ $FL -I$N -I$N/libraries/include -c $N/engine/spine/SpineSkeleton.cpp -o sp/new_impl.o &
g++ $FL -I$N -I$N/libraries/include -c sp/new.cpp -o sp/new.o &
[ -f sp/o1.o ] || { g++ $FL -Dnemi=oldnemi -Ioldinc -I$N/libraries/include -c @REPO@/engine/spine/SpineData.cpp -o sp/o1.o; g++ $FL -Dnemi=oldnemi -Ioldinc -I$N/libraries/include -c @REPO@/engine/spine/SpineSkeleton.cpp -o sp/o2.o; }
g++ $FL -Dnemi=oldnemi -Ioldinc -I@REPO@ -I$N/libraries/include -c sp/old.cpp -o sp/old.o & g++ $FL -c sp/main.cpp -o sp/main.o & wait
g++ sp/*.o so/o_Json.o so/o_Fixed.o -lm -lpthread -o sp/cmp
