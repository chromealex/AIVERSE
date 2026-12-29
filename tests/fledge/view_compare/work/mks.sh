N=@REPO@; FL="-std=c++20 -O3 -DNDEBUG -fno-fast-math -w -Wfatal-errors"; O="-Dnemi=oldnemi -Ioldinc -I$N/libraries/include"; I="-I$N -I$N/libraries/include"
mkdir -p so; 
if [ "$1" = all ]; then
 g++ $FL $O -c oldemit.cpp -o so/o_emit.o & g++ $FL $O -c oldinc/engine/fx/ParticleSystem.cpp -o so/o_ps.o & g++ $FL $O -c oldinc/engine/fx/FxRender.cpp -o so/o_render.o & wait
 [ -f oldinc/engine/fx/FxMeshes.cpp ] && g++ $FL $O -c oldinc/engine/fx/FxMeshes.cpp -o so/o_meshes.o &
 g++ $FL $O -c sim_old.cpp -o so/sim_old.o & g++ $FL -c sim.cpp -o so/sim.o & wait
fi
gcc -O3 -DNDEBUG -fno-fast-math -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c $N/engine/fledge/generated/nemi_fdg.c -o so/fdg.o &
for f in fx/ParticleSystem fx/FxRender fx/FxEffect; do g++ $FL $I -c $N/engine/$f.cpp -o so/n_$(basename $f).o & done; wait
for f in fledge/Particles fledge/EffectFile fledge/ParticleShapes; do g++ $FL $I -c $N/engine/$f.cpp -o so/n_$(basename $f).o & done; g++ $FL $I -c sim_new.cpp -o so/sim_new.o & wait
