# checks against the small library: its header stands in for the generated one
N=@REPO@; cd @WORK@; rm -rf inc2; mkdir -p inc2; FL="-std=c++20 -O3 -DNDEBUG -fno-fast-math -w -Wfatal-errors"; I="-I$N -I$N/libraries/include"
for f in fx/ParticleSystem fx/FxRender fx/FxEffect; do g++ $FL $I -c $N/engine/$f.cpp -o so/n_$(basename $f).o & done; wait
for f in fledge/Particles fledge/EffectFile fledge/ParticleShapes; do g++ $FL $I -c $N/engine/$f.cpp -o so/n_$(basename $f).o & done; g++ $FL $I -c sim_new.cpp -o so/sim_new.o & wait
