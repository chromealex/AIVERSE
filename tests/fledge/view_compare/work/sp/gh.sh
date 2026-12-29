cp @WORK@/mini/nemi_fdg.h @WORK@/sp/ ; cp @WORK@/mini/nemi_fdg.h @REPO@/engine/fledge/generated/nemi_fdg.h
cd @WORK@; cp mini/nemi_fdg.c mini/patched.c; patch -s mini/patched.c calls.patch; python3 sp/zero.py; gcc -O3 -DNDEBUG -fno-fast-math -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c mini/patched.c -o sp/fdg.o
