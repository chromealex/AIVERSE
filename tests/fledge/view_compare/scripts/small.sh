# old against new of the small calls. F = compiler
cd @WORK@; N=@REPO@; FL="-std=c++20 -O3 -DNDEBUG -fno-fast-math -w"; I="-I$N -I$N/libraries/include -Imini"
F=${F:-/tmp/fledgeD} python3 mini.py || exit 1
mkdir -p sm; gcc -O3 -DNDEBUG -fno-fast-math -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c mini/nemi_fdg.c -o sm/fdg.o &
g++ $FL $I -c fz.cpp -o sm/fz.o & 
for f in fledge/Interface fledge/MapPicture fledge/ParticleShapes; do [ -f $N/engine/$f.cpp ] && g++ $FL $I -c $N/engine/$f.cpp -o sm/$(basename $f).o & done; wait
g++ sm/*.o old.o -lpthread -lm -o sm/run && bash /tmp/quiet.sh sm/run
