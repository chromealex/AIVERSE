cd @WORK@; N=@REPO@; FL="-std=c++20 -O3 -DNDEBUG -fno-fast-math -w -Wfatal-errors"
g++ $FL -Dnemi=oldnemi -Ioldp -Ioldinc -Ioldinc/engine/fx -I$N/libraries/include -c draw_old.cpp -o dr/draw_old.o & g++ $FL -I$N -I$N/libraries/include -c draw_new.cpp -o dr/draw_new.o & g++ $FL -Dnemi=oldnemi -Ioldp -Ioldinc -Ioldinc/engine/fx -I$N/libraries/include -c oldp/FxRender.cpp -o oldp/FxRender.o & wait
