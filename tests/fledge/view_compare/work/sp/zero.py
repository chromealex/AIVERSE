p='@WORK@/mini/patched.c';s=open(p).read()
a="""    tn_arr *a = tn_arr_new(n, size, line);
    if (n) memcpy(a->p, x, (size_t)size);
"""
assert a in s
s=s.replace(a,"""    tn_arr *a = tn_arr_new(n, size, line);
    int64_t z = 0;
    while (z < size && !((const char *)x)[z]) z++;
    if (z == size) { if (n) memset(a->p, 0, (size_t)(n * size)); return a; }
    if (n) memcpy(a->p, x, (size_t)size);
""");open(p,'w').write(s)