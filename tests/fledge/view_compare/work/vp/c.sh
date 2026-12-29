S=@REPO@; F="-std=c++20 -O2 -DNDEBUG -w -fno-access-control"; N="-I$S -I$S/third_party"; O="-Dnemi=oldn -Iold -I$S -I$S/third_party"
mkdir -p o
one(){ g++ $F "$@" || echo FAIL $*; }
if [ -z "$RUNONLY" ]; then
one $O -c old/engine/fx/fledge/GpuGas.cpp -o o/o_gas.o & one $N -c $S/engine/fx/fledge/GpuGas.cpp -o o/n_gas.o & one $N -c $S/engine/fx/fledge/VolumePictures.cpp -o o/n_pic.o & wait
for x in engine/fx/EffectFlames engine/fx/EffectVolumes engine/compute/fledge/DeviceDoor engine/gfx/fledge/GpuShares engine/fx/fledge/VolumeFiles; do [ -f $S/$x.cpp ] || { echo no $x; continue; }; b=$(basename $x); [ -f o/n_$b.o ] || { one $N -c $S/$x.cpp -o o/n_$b.o & one $O -c $S/$x.cpp -o o/o_$b.o & }; done; wait
fi
one $O -DRUN=oldS -DCLOCK=oldT -c run.cpp -o o/o_run.o & one $N -DRUN=newS -DCLOCK=newT -c run.cpp -o o/n_run.o & wait
