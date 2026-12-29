#!/bin/bash
# Metal for Linux without Apple's headers: objects, counts of references and queues that are only pretended. Needs clang++ with Objective-C.
#   build.sh EMPTY_FOLDER TEST_OBJECTS_AND_LIBRARIES...
# The rest are objects of the tests that define runMetalDevice (tests/render), and libnemi_fledge.a.
set -e
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../../../.." && pwd); out=$1; shift
cp "$here"/*.cpp "$here"/mock.h "$here"/gen.py "$out"/; mkdir -p "$out/inc"
printf '#pragma once\n#define TARGET_OS_IPHONE 0\n#define TARGET_OS_SIMULATOR 0\n#define TARGET_OS_OSX 1\n' > "$out/inc/TargetConditionals.h"
cd "$out"; python3 "$here/gen.py"; python3 "$here/mockfix.py" "$root/engine/gfx/metal/fledge/generated/nemi_metal_fdg.c" new.c
gcc -std=gnu11 -D_GNU_SOURCE -O1 -g -w -c new.c -o fdg.o
for f in mock messages.gen main more objcstub content; do g++ -std=c++20 -g -O1 -w -I"$root" -c $f.cpp -o $f.o; done
clang++ -std=c++20 -g -O1 -x objective-c++ -fobjc-arc -fobjc-runtime=gnustep-2.0 -Iinc -I"$root" -c "$root/engine/gfx/metal/fledge/MetalDevice.mm" -o dev.o
g++ -g -rdynamic main.o more.o dev.o mock.o messages.gen.o fdg.o objcstub.o content.o "$@" -lcrypto -ldl -lpthread -o mt
