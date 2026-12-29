import sys,re,collections
sys.argv=[sys.argv[0]]+sys.argv[1:]
def rd(p):
    o={};k=None
    for l in open(p,encoding='utf8',errors='surrogateescape').read().split('\n'):
        if l.startswith('== '): k=l;o[k]=[]
        elif k: o[k].append(l)
    return o
import json
def nm(l):
    if l[:1]=='{':
        try:
            j=json.loads(l,parse_int=float)
            w=j.get('world')
            for q in (w.get('bodies') or [] if isinstance(w,dict) else []):
                t=q.get('terrain') if isinstance(q,dict) else None
                if isinstance(t,dict):
                    t.pop('cornersBlob',None)
                    if isinstance(t.get('detail'),dict): t['detail'].pop('blob',None)
            return json.dumps(j)
        except Exception: pass
    return l
a,b=rd(sys.argv[1]),rd(sys.argv[2]);C=collections.Counter();msg=collections.Counter();ex={}
for k in a:
    x=[nm(l) for l in a[k]];y=[nm(l) for l in b.get(k,['none'])]
    if x==y: C['same '+('warn' if x and len(x[0])>2 else 'restored')]+=1
    elif x[1:]==y[1:]: C['only message']+=1;msg[(x[0][:70],y[0][:70])]+=1
    else:
        C['DIFFERENT']+=1
        t=next(((lambda i:(p[max(0,i-90):i+90],q[max(0,i-90):i+90]))(next((i for i,(c,d) in enumerate(zip(p,q)) if c!=d),0))) for p,q in zip(x+['<end>'],y+['<end>']) if p!=q); ex.setdefault(t[0],(k,t))
print(dict(C));[print(n,m) for m,n in msg.most_common(12)];[print(v) for v in list(ex.values())[:6]]
