import sys,json,collections
def norm(l):
    if l.startswith('missing terrain.detail.splat'): return 'missing '
    if l[:1]=='{':
        try: 
            j=json.loads(l,parse_float=float,parse_int=float)
            if isinstance(j.get('terrain'),dict): j['terrain'].pop('cornersBlob',None)
            return json.dumps(j)
        except Exception: pass
    return l
def rd(p):
    o=collections.OrderedDict();k=None
    for l in open(p,encoding='utf8',errors='surrogateescape').read().split('\n'):
        if l.startswith('== '): k=l;o[k]=[]
        elif k: o[k].append(norm(l))
    return o
a,b=rd(sys.argv[1]),rd(sys.argv[2]);bad=0
print(len(a),len(b),sum(v[0].startswith('!') for v in a.values()),'refused')
for k in a:
    if a[k]!=b.get(k) and not (a[k][0][:1]=='!' and (b.get(k) or [' '])[0][:1]=='!'and 'world body' in a[k][0]):
        bad+=1
        if bad<=int(sys.argv[3]):
            y=b.get(k) or []
            for i,(p,q) in enumerate(zip(a[k]+['<end>'],y+['<end>'])):
                if p!=q:
                    j=next((j for j,(c,d) in enumerate(zip(p,q)) if c!=d),min(len(p),len(q)));print(k,i,'\n  old',p[max(0,j-60):j+100],'\n  new',q[max(0,j-60):j+100]);break
print('different',bad)
