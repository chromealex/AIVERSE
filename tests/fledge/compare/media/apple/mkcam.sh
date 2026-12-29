cd ${WORK}/ap; R=${REPO}; F=${FLEDGE}
rm -rf e; mkdir -p e/engine/system/fledge/generated e/engine/video/apple e/engine/grpc; cp $R/engine/system/fledge/*.{fdg,c,h,toml} e/engine/system/fledge/; cp native.fdg tls_apple.fdg camera_apple.fdg codecs_apple.fdg AppleCalls.c e/engine/system/fledge/
cp $R/engine/grpc/{Tls,Grpc}.h new/TlsApple.cpp e/engine/grpc/
cp new/CameraApple.cpp e/engine/video/apple/; cp $R/engine/video/*.h e/engine/video/
sed -i '0,/^use codecs_android/s//use codecs_android\nuse codecs_apple\nuse tls_apple\nuse camera_apple/' e/engine/system/fledge/nemi_system_fdg.fdg; cat exports.txt exports_tls.txt exports_cam.txt >> e/engine/system/fledge/nemi_system_fdg.fdg
$F build --release --lib static e/engine/system/fledge/nemi_system_fdg.fdg -o l.a --emit-c g.c | cut -c1-1500; cp nemi_system_fdg.h e/engine/system/fledge/generated/
W="-std=c++20 -O2 -Wall -Wextra -Ie -I$R -I$R/libraries/include"
gcc -std=gnu11 -O2 -fwrapv -fno-math-errno -fno-trapping-math -ffp-contract=off -fno-strict-aliasing -w -c g.c -o g.o & gcc -O2 -Wall -c AppleCalls.c -o ac.o & g++ $W -c apple_camera.cpp -o ct.o & g++ $W -c played_avfoundation.cpp -o cp.o & wait
g++ $W -I$R/engine/video/apple -c e/engine/video/apple/CameraApple.cpp -o cn.o & g++ $W -w -c old_camera.cpp -o co.o & wait
objcopy -w -L "tn_*" g.o
for k in o n; do g++ -Wl,--allow-multiple-definition -rdynamic -o cam$k ct.o cp.o c$k.o g.o ac.o sh.o nc.o -Wl,--start-group ${WORK}/apl/*.a -Wl,--end-group -lm -lpthread -ldl 2>&1 | grep -E "undefined|multiple" | sort -u | head -8; done
