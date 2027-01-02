cd ${WORK}/srv && mkdir -p lib && ${FLEDGE} build --release --lib static nemi_srv.fdg -o lib/x.a --emit-c lib/nemi_srv.c | grep -v '"ok":true' | cut -c1-900
cd lib && gcc -std=gnu11 -O2 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c nemi_srv.c -o g.o && ls -la g.o *.h
