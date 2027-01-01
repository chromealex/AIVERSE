cd @WORK@/fl; S=@REPO@; F="-std=c++20 -O2 -DNDEBUG -w -I. -I$S -I$S/engine/render -I$S/third_party -I$S/third_party/imgui -I$S/libraries/include"
g++ $F -c main.cpp -o zo/main.o 2>&1 | grep error | head -20 | cut -c1-250 &
g++ $F -c $S/engine/render/fledge/FlatDraw.cpp -o zo/f.o 2>&1 | grep error | head | cut -c1-250 &
g++ $F -c $S/engine/render/ImGuiLayer.cpp -o zo/g.o 2>&1 | grep error | head | cut -c1-250 & wait
g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all zo/*.o ../u2/zo/DeviceDoor.o ../sv/o/n_Fixed.o @BUILD@/libnemi_imgui.a ../gx/o_gcc/{fdg,gpu,c_off}.o -lm -lpthread -o t 2>&1 | grep -v warning | head -5 | cut -c1-200
