import re,sys
s=open(sys.argv[1]).read()
s=s.replace("#if defined(__APPLE__) && (defined(__aarch64__) || defined(__x86_64__))\n//","#if 1\n//")
i=s.index("TN void *tn_objc_take(void *o, int64_t own) {"); k=s.rindex("#if defined(__APPLE__)",0,i)
s=s[:k]+"#if 1"+s[k+len("#if defined(__APPLE__)"):]
s=re.sub(r'_(nemi_metal_fdg_(?:cb|objc)_\w+@GOTPCREL)',r'\1',s)
open(sys.argv[2],'w').write("#include <dlfcn.h>\n"+s)
