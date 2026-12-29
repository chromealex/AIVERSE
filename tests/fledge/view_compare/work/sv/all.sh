S=@REPO@; F="-std=c++20 -O1 -DNDEBUG -w -fno-access-control"; cd @WORK@/sv
N="-I$S -I$S/third_party -I$S/libraries/include"; O="-Dnemi=oldn -Iold $N"
L=""; for f in $S/engine/fx/*.cpp $S/engine/fx/fledge/*.cpp $S/engine/compute/fledge/DeviceDoor.cpp $S/engine/gfx/fledge/GpuShares.cpp $S/engine/data/Json.cpp $S/engine/core/Fixed.cpp $S/engine/render/fledge/ShaderGraph.cpp $S/engine/render/ShaderGraph.cpp; do [ -f $f ] && L="$L $f"; done
for f in $L; do b=$(basename $f .cpp); echo "g++ $F $N -c $f -o o/n_$b.o"; case $b in SceneVolumes|SharedFields) ;; *) echo "g++ $F $O -c $f -o o/o_$b.o";; esac; done | xargs -P4 -d'\n' -n1 bash -c '$0 2>&1 | grep "error" | head -3 | cut -c1-250'
echo end
