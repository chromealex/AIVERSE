cd ${WORK}/ap; R=${REPO}; F=${FLEDGE}
rm -rf e; mkdir -p e/engine/system/fledge/generated e/engine/video/apple; cp $R/engine/system/fledge/*.{fdg,c,h,toml} e/engine/system/fledge/; cp native.fdg codecs_apple.fdg AppleCalls.c e/engine/system/fledge/
cp new/SystemCodec.h e/engine/video/; cp new/Video*.cpp e/engine/video/apple/
sed -i '0,/^use codecs_android/s//use codecs_android\nuse codecs_apple/' e/engine/system/fledge/nemi_system_fdg.fdg; cat exports.txt >> e/engine/system/fledge/nemi_system_fdg.fdg
$F build --release --lib static e/engine/system/fledge/nemi_system_fdg.fdg -o l.a --emit-c g.c | cut -c1-900; cp nemi_system_fdg.h e/engine/system/fledge/generated/
W="-std=c++20 -O2 -Wall -Wextra -Ie -I$R -I$R/libraries/include"
gcc -std=gnu11 -O2 -fwrapv -fno-math-errno -fno-trapping-math -ffp-contract=off -fno-strict-aliasing -w -c g.c -o g.o & gcc -O2 -Wall -c AppleCalls.c -o ac.o & gcc -O2 -w -c $R/engine/system/fledge/SocketHost.c -o sh.o & g++ $W -c played_apple.cpp -o p.o & wait
g++ $W -c apple_codecs.cpp -o t.o & g++ $W -c e/engine/video/apple/VideoCodecApple.cpp -o n1.o & g++ $W -c e/engine/video/apple/VideoEncoderApple.cpp -o n2.o & gcc -O2 -c $R/engine/system/fledge/NativeCall.c -o nc.o & wait
[ -f o2.o ] || { g++ $W -w -Istub -include ${REPO}/engine/video/VideoCodecPlatform.h -c $R/engine/video/apple/VideoCodecApple.cpp -o o1.o & g++ $W -w -Istub -c $R/engine/video/apple/VideoEncoderApple.cpp -o o2.o & wait; }
objcopy -w -L "tn_*" g.o
C="t.o p.o g.o ac.o sh.o nc.o -Wl,--start-group ${WORK}/apl/*.a -Wl,--end-group"
for k in o n; do g++ -Wl,--allow-multiple-definition -rdynamic -o $k$k $k?.o $C -lm -lpthread -ldl 2>&1 | grep -E "undefined|multiple" | sort -u | head -8; done
