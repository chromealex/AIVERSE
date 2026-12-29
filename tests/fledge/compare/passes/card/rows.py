import re,sys
L=sys.stdin.read().split('\n')
for i,l in enumerate(L):
    if l.startswith('seed'): print(l[:400])
    if l.startswith('   OLD'):
        f=lambda x:[v.split() for v in re.findall(r'\{([^}]*)\}',x)]
        a,b=f(l),f(L[i+1]); print('  ',L[i-1])
        for k,(x,y) in enumerate(zip(a,b)):
            d=[(j//36,j%36,p,q) for j,(p,q) in enumerate(zip(x,y)) if p!=q]
            if d: print('    u',k,len(x),len(d),sorted({z[0] for z in d}),d[:6])
