cd ${WORK}/srv/tr; python3 - <<'P'
s=open(__import__('os').path.expandvars('${WORK}/srv/lib/nemi_srv.c')).read()
s=s.replace("__attribute__((malloc)) TN void *tn_alloc(int64_t n) {\n    n = (n + 7) & ~(int64_t)7;\n    if (TN_LIKELY(n <= tn_end - tn_cur)) { void *p = tn_cur;","extern void srv_trace(long n, void*);\n__attribute__((malloc)) TN void *tn_alloc(int64_t n) {\n    n = (n + 7) & ~(int64_t)7;\n    if (TN_LIKELY(n <= tn_end - tn_cur)) { void *p = tn_cur; srv_trace(n, p);",1)
s=s.replace("{ void *p = s->cur; s->cur += n; TN_UNPOISON(p, n); return p; }","{ void *p = s->cur; s->cur += n; TN_UNPOISON(p, n); srv_trace(n, p); return p; }",1)
open('nemi_srv.c','w').write(s)
P
F="-O1 -g -fno-omit-frame-pointer -no-pie -w -I${REPO}"; gcc -std=gnu11 -fwrapv -fno-strict-aliasing $F -c nemi_srv.c -o g.o;objcopy --localize-symbol tn_prog_files g.o; g++ -std=c++20 $F leak.cpp trace.cpp g.o off.o ../new/engine/net/server/Server.cpp ${WORK}/build/libnemi_net.a ${WORK}/build/libnemi_engine.a ${WORK}/build/libnemi_fledge.a ${WORK}/build/libnemi_system.a -ldl -lm -o leak 2>&1 | grep -E "error|undefined|multiple" | head -3; python3 sh.py
