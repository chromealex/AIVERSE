# compares two dumps line by line with a tolerance; prints the first difference of each file
import sys,re,collections
def files(p):
    out=collections.OrderedDict();cur=None
    for l in open(p,encoding='utf8',errors='surrogateescape').read().split('\n'):
        if l.startswith('FILE '): cur=out[l]=[]
        elif cur is not None and l: cur.append(l)
    return out
tol=float(sys.argv[3]) if len(sys.argv)>3 else 2e-6
def num(t):
    try: return float(t)
    except ValueError: return None
def same(a,b):
    if a==b: return True
    if a.startswith('error|') and b.startswith('error|'): return True
    x=re.split('([ |])',a);y=re.split('([ |])',b)
    if len(x)!=len(y): return False
    if a[:2]=='v|' and x[-9]=='5':
        k=len(x)-15; x=x[:k]+x[-8:]; y=y[:k]+y[-8:]
    for s,t in zip(x,y):
        if s==t: continue
        u,v=num(s),num(t)
        if u is None or v is None: return False
        if u!=u and v!=v: continue
        if not abs(u-v)<=tol*max(1,abs(u),abs(v)): return False
    if x[0]=='q' and 0: pass
    return True
A,B=files(sys.argv[1]),files(sys.argv[2])
bad=0;kinds=collections.Counter();err=collections.Counter()
for f in A:
    a,b=A[f],B.get(f)
    if b is None: print('missing',f); bad+=1; continue
    ea=any(l.startswith('error|') for l in a); eb=any(l.startswith('error|') for l in b)
    if ea: err['refused']+=1
    else: err['read']+=1
    if ea and eb: continue
    d=None
    for i in range(max(len(a),len(b))):
        s=a[i] if i<len(a) else '<end>'; t=b[i] if i<len(b) else '<end>'
        if not same(s,t): d=(i,s,t); break
    if d:
        bad+=1; kinds[re.split('[| ]',d[1])[0]+'/'+re.split('[| ]',d[2])[0]]+=1
        if bad<=int(sys.argv[4]) if len(sys.argv)>4 else bad<=12: print(f,'line',d[0]); print('  old',d[1][:300]); print('  new',d[2][:300])
print(len(A),'files',dict(err),'different',bad,dict(kinds))
