import random
class G:
    def __init__(s,seed): s.r=random.Random(seed); s.o=[]; s.n=0
    def p(s,*a):
        for x in a: s.o.append(str(int(x) if not isinstance(x,str) else x))
    def b(s,p=.5): return int(s.r.random()<p)
    def c(s,*a): return s.r.choice(a)
    def i(s,a,b): return s.r.randint(a,b)
    def big(s): return s.c(0,1,2**32-1,2**32,2**63,2**64-1,s.i(0,2**64-1))
    def facts(s): return s.i(0,63) if s.b(.97) else s.big()
    def e(s,bad=.03):
        if s.n==0 or s.b(bad): return -1
        return s.i(max(0,s.n-14),s.n-1)
    def damage(s,k):
        n=s.c(0,1,1,1,2); s.p(50,s.i(0,k-1),n)
        for _ in range(n): s.p(s.i(0,s.c(8,40,2000)),s.c(1,2,128,255,s.i(1,255)))
        s.p(s.c(0,0,0,1,s.i(1,30)))
    def write(s,f): open(f,'w').write('\n'.join(' '.join(s.o[i:i+40]) for i in range(0,len(s.o),40))+'\n')
