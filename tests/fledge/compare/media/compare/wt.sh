cd ${REPO}; R=$PWD; W=${WORK}/sys
sh ${WORK}/sys/gen.sh > /dev/null
g++ -std=c++20 -Wall -Wextra -I. -Ilibraries/include tests/fledge/window.cpp $W/g.o $W/SocketHost.o $W/NativeCall.o -o $W/wt -lX11 -lm 2>&1 | grep -E "error|warning"
$W/wt; Xvfb :96 >/dev/null 2>&1 & X=$!; sleep 1; DISPLAY=:96 $W/wt; 
x86_64-w64-mingw32-g++-posix -std=c++20 -Wall -Wextra -I. -Ilibraries/include tests/fledge/window.cpp $W/w/g.o $W/w/SocketHost.o $W/w/NativeCall.o -o $W/w/wt.exe -static -lws2_32 -lgdi32 2>&1 | grep -E "error|warning"
cd $W/w; env -i HOME=${WORK}/wh71 PATH=/usr/bin:/bin WINEDEBUG=-all DISPLAY=:96 timeout 40 wine wt.exe; kill $X
