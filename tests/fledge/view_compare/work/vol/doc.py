import json,random,subprocess,sys,copy,glob
S='@REPO@/examples/spectrafx/'
def run(lines):
    r=subprocess.run(['./doc'],input='\n'.join(lines)+'\n',capture_output=True,text=True)
    o=r.stdout.split('\n')[:-1]
    if len(o)!=2*len(lines): print('CRASH',r.returncode,len(o),r.stderr[-300:]); sys.exit(1)
    return list(zip(o[::2],o[1::2]))
def split(s):
    # a graph's answer: flags, documents and text
    d=json.JSONDecoder(); out=[]; i=0
    while i<len(s):
        if s[i]=='{': v,j=d.raw_decode(s,i); out.append(v); i=j
        else:
            j=s.find('{',i); j=len(s) if j<0 else j; out.append([x for x in s[i:j].replace('|',' ').split()]); i=j
    return out
import struct
def f32(x):
    try: return struct.unpack('f',struct.pack('f',float(x)))[0]
    except: return x
def same(a,b):
    if isinstance(a,dict) and isinstance(b,dict): return a.keys()==b.keys() and all(same(a[k],b[k]) for k in a)
    if isinstance(a,list) and isinstance(b,list): return len(a)==len(b) and all(map(same,a,b))
    if isinstance(a,(int,float)) and isinstance(b,(int,float)) and not isinstance(a,bool) and not isinstance(b,bool): return f32(a)==f32(b)
    return a==b
def where(a,b,p=''):
    if isinstance(a,dict) and isinstance(b,dict):
        for k in {**a,**b}:
            if k not in a or k not in b: return p+'.'+k+(' only new' if k in b else ' only old')
            if not same(a[k],b[k]): return where(a[k],b[k],p+'.'+k)
    if isinstance(a,list) and isinstance(b,list):
        for i,(x,y) in enumerate(zip(a,b)):
            if not same(x,y): return where(x,y,p+f'[{i}]')
    return f'{p}: {a!r:.80} / {b!r:.80}'
names=['fire','smoke','explosion','fog','cloud','magic','fire_fronts','fire_tongues','nothing']
P=run(['p'+n for n in names])
for n,(a,b) in zip(names,P): print(n,'same' if (a==b=='!') or same(json.loads(a),json.loads(b)) else where(json.loads(a),json.loads(b)))
fields=[json.loads(b) for a,b in P[:6]]
small=copy.deepcopy(fields[1])
gases=[json.load(open(f)) for f in glob.glob(S+'volumes/*.json')]
graphs=[json.load(open(S+f)) for f in ['moving_smoke_trail.vfx.json','fire_smoke_v2.vfx.json']]
def withfield(g,doc):
    g=copy.deepcopy(g);g['nodes'].append({'id':'fn','type':'FunctionalVolumeOutput','properties':doc,'position':[1,2]});g['outputs'].append('fn');return g
graphs+= [{'version':2,'nodes':[{'id':'fn','type':'FunctionalVolumeOutput','properties':small}],'links':[],'outputs':['fn']}]
graphs+= [withfield(g,small) for g in graphs[:2]]
def leaves(t,p=()):
    yield p,t
    if isinstance(t,dict):
        for k,v in t.items(): yield from leaves(v,p+(k,))
    elif isinstance(t,list):
        for i,v in enumerate(t): yield from leaves(v,p+(i,))
R=random.Random(int(sys.argv[1]))
def mutate(t):
    t=copy.deepcopy(t)
    for _ in range(R.choice([0,1,1,1,2,4])):
        ls=[(p,v) for p,v in leaves(t) if p]
        p,v=R.choice(ls); o=t
        for k in p[:-1]: o=o[k]
        k=p[-1]; q=R.random()
        if isinstance(v,(int,float)) and not isinstance(v,bool) and q<.8:
            o[k]=R.choice([0,-v,v*2,v*.5,v+1,v-1,1,-1,.5,1e-4,.01,2,3,4,8,16,16.0000001,16.1,100,1000,1e6,1e30,1e39,4294967295,4294967296,R.uniform(-2,20),R.randint(0,40)])
        elif q<.25: 
            if isinstance(o,dict): del o[k]
            else: o.pop(k)
        elif q<.4 and isinstance(o,list): o.append(copy.deepcopy(v))
        elif q<.6 and isinstance(o,dict): o[R.choice(['extra','duration','period','lights','impulse','mode','obstacle','attachment','physisWindResponse','smokeDetail','position','particleDrag','rise','seed','densityTexture'])]=R.choice([1,0,.5,'x','world','trail','content/a.sdfbin','impulse',[1,2,3],{},True,None])
        elif isinstance(v,str): o[k]=R.choice(['','ellipsoid','box','impulse','continuous','follow','sheet','isoFront','fn','spawn','sphere','capsule','content/x.spvt'])
        elif isinstance(v,bool): o[k]=R.choice([not v,1,0,None])
        else: o[k]=R.choice([None,0,'a',[],{},[1,2],True])
    return t
n=int(sys.argv[2]); lines=[]
for i in range(n):
    k=R.choice('ffggvv'); lines.append(k+json.dumps(mutate(R.choice({'f':fields,'g':gases,'v':graphs}[k])),separators=(',',':')))
from collections import Counter
C=Counter(); ex={}; ok=0; both=0
for l,(a,b) in zip(lines,run(lines)):
    if a==b: ok+=1; both+=a!='!'; continue
    if a[0]=='!' or b[0]=='!': w=l[0]+(' only new takes it' if a[0]=='!' else ' only old takes it')
    elif same(split(a),split(b)): ok+=1;both+=1; continue
    else: w=l[0]+' '+where(split(a),split(b))
    C[w]+=1; ex.setdefault(w,[]).append(l)
print(n,'equal',ok,'taken',both,C.most_common(20)); json.dump(ex,open('ex%s.json'%sys.argv[1],'w'))
