# b.sh old|new : one program of the driver over the old or the new layer
cd @WORK@/ul; w=$1; S=@REPO@; X=$S; H=hn; G=few; [ $w = old ] && { X=@REPO@; H=ho; G=few_old; }
cp ../$G/nemi_fdg*.h $H/engine/fledge/generated/
F="-std=c++20 -O2 -DNDEBUG -DRMLUI_STATIC_LIB -w -fno-access-control -include $PWD/src/clock.h -include $H/engine/fledge/generated/nemi_fdg.h"; [ $w = old ] && F="$F -Ioldtree -Ioldtree/engine/ui -DOLD"
F="$F -I$X -I$X/engine/ui -I$X/third_party -I$X/libraries/include -I$X/third_party/rmlui/Include -I$(dirname $(find $S/third_party -name lauxlib.h|head -1))"
L="$X/engine/ui/UiLayer.cpp $X/engine/ui/fledge/Tree.cpp $X/engine/ui/fledge/Interface.cpp "; [ $w = old ] && L="oldtree/engine/ui/UiLayer.cpp oldtree/engine/ui/UiKeyboard.cpp oldtree/engine/ui/fledge/KeyboardFile.cpp oldtree/engine/ui/fledge/Interface.cpp oldtree/engine/ui/fledge/Tree.cpp $X/engine/platform/input/InputFlow.cpp $X/engine/platform/input/InputFile.cpp $X/engine/platform/input/InputDevices.cpp"
for f in $L src/stub.cpp src/drive.cpp; do echo $f; done | xargs -P4 -I{} sh -c "o=o_$w/\$(basename {} .cpp).o; g++ $F -c {} -o \$o 2>&1 | grep -E 'error' | head -8 | cut -c1-240"
gcc -O2 -w -I$X -c $X/engine/fledge/gpu.c -o o_$w/gpu.o
g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=${U:-ignore-all} o_$w/*.o ../sv/o/n_Json.o ../sv/o/n_Fixed.o @BUILD@/libnemi_rmlui.a ../$G/fdg.o ../gx/o_gcc/c_off.o -lm -lpthread -o t_$w 2>&1 | grep -v warning | head -${N:-5} | cut -c1-200
