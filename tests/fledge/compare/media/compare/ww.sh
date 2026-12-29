cd ${WORK}/sys; R=${REPO}; C="x86_64-w64-mingw32-g++-posix -std=c++20 -DNOMINMAX -DWIN32_LEAN_AND_MEAN -DUNICODE -I$R -I$R/libraries/include"; mkdir -p w
I="$C -Iinew"
$C -O1 -c fake.cpp -o w/fake.o 2>&1 | grep -E "error" | head & $C -O1 -DGLSTUB -c winw.cpp -o w/win.o 2>&1 | grep error | head &
[ -f w/old.o ] || $C -O2 -c $R/engine/platform/windows/PlatformWin32.cpp -o w/old.o 2>&1 | grep error & wait
$C -O2 -Wall -Wextra -Iinew -isystem inew -c inew/engine/platform/windows/PlatformWin32.cpp -o w/new.o 2>&1 | grep -E "error|warning" | head &
for f in SocketHost NativeCall; do x86_64-w64-mingw32-gcc -O2 -Wall -c inew/engine/system/fledge/$f.c -o w/$f.o & done
[ w/g.o -nt inew/engine/system/fledge/generated/nemi_system_fdg.c ] || { x86_64-w64-mingw32-gcc -std=gnu11 -O2 -fwrapv -fno-strict-aliasing -w -c inew/engine/system/fledge/generated/nemi_system_fdg.c -o w/g.o; x86_64-w64-mingw32-objcopy -w -L "tn_*" w/g.o; } & wait
L="-lopengl32 -lgdi32 -luser32 -lshell32 -lws2_32 -static"
x86_64-w64-mingw32-g++-posix w/win.o w/fake.o w/old.o -o w/old.exe $L 2>&1 | grep -o "undefined.*\|multiple.*" | sort -u | head
x86_64-w64-mingw32-g++-posix w/win.o w/fake.o w/new.o w/g.o w/SocketHost.o w/NativeCall.o -o w/new.exe $L 2>&1 | grep -o "undefined.*\|multiple.*" | sort -u | head
ls -la w/*.exe
