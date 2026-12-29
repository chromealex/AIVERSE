# makes generated C of the scratch copy
cd ${WORK}/sys/inew/engine/system/fledge; F=${FLEDGE}; $F fmt *.fdg | grep -v '"formatted":\[\]'; mkdir -p generated
$F build --release --lib static nemi_system_fdg.fdg -o ${WORK}/sys/l.a --emit-c generated/nemi_system_fdg.c | cut -c1-600; mv generated/*.h ${WORK}/sys/h.h 2>/dev/null; [ -f ${WORK}/sys/nemi_system_fdg.h ] && cp ${WORK}/sys/nemi_system_fdg.h generated/ || cp ${WORK}/sys/h.h generated/nemi_system_fdg.h
cd ${WORK}/sys; FL="-std=gnu11 -O3 -fwrapv -fno-math-errno -fno-trapping-math -ffp-contract=off -fno-strict-aliasing -w"
gcc $FL -c inew/engine/system/fledge/generated/nemi_system_fdg.c -o g.o & for f in SocketHost NativeCall; do gcc -O2 -Wall -Wextra -c inew/engine/system/fledge/$f.c -o $f.o & done; wait
objcopy -w -L "tn_*" ${WORK}/sys/g.o
