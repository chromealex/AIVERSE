R=${REPO}; cd ${WORK}/sys; g++ -std=c++20 -O1 -Wall -Wextra -I$R -I$R/libraries/include -c $R/tests/fledge/linux_devices.cpp -o ld.o 2>&1 | grep -E "error|warning" | head
L="${WORK}/build/libnemi_video.a ${WORK}/build/libnemi_fledge.a"
g++ -rdynamic ld.o camOld.o GamepadLinux.old.o HapticsLinux.old.o $L -o ldOld -ldl 2>&1 | head -5
g++ -std=c++20 -O2 -I$R -c $R/engine/video/linux/CameraV4l2.cpp -o camNew.o; g++ -rdynamic ld.o camNew.o GamepadLinux.new.o HapticsLinux.new.o g.o SocketHost.o NativeCall.o $L -o ldNew -ldl -lm 2>&1 | head -5
timeout 40 ./ldOld x > o1; timeout 40 ./ldNew x > o2; tail -1 o1; tail -1 o2; diff o1 o2 | head; wc -l o1; ./ldNew; ./ldNew
