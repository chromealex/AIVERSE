import sys;sys.path.insert(0,'@WORK@')
import sp131
import json,random,os,sys,glob,shutil,re
seed,n=int(sys.argv[1]),int(sys.argv[2]);out=sys.argv[3];R=random.Random(seed)
skip=set((os.environ.get('SKIP','')+' '+open('@WORK@/skip129.txt').read()).split());soft=set(open('@WORK@/soft129.txt').read().split());only=os.environ.get('ONLY','').split()
def J(p): return json.loads(re.sub(r'(?m)(^|[\s,{\[}\]])//.*$',r'\1',open(p).read()))
base=os.path.expanduser('~/.nemi/packages/templates')
def ok(t):
    try: J(t+'/game.json');return True
    except Exception: return False
T=[t for t in sorted(os.path.dirname(p) for p in glob.glob(base+'/*/game.json')) if ok(t)]
if os.environ.get('TPL'): T=[t for t in T if os.path.basename(t) in os.environ['TPL'].split()]
O=[]
for l in open('@WORK@/tools129.txt'):
    g,name,needs,sch=l.rstrip('\n').split('\t')
    if name in skip or (only and g not in only and name not in only): continue
    if name in soft and not only: continue
    try:s=json.loads(sch)
    except Exception: continue
    O.append((g,name,s))
CORE=[o for o in O if o[0] in('map','objects')]
words=['one','two','Имя','a b','','x1','grass','wood','a.b','../x','z/y']
class P: pass
def num(p,c,integer):
    lo=p.get('minimum',-2);hi=p.get('maximum',c.w+3)
    q=R.random()
    if q<.06: v=R.choice([-1,0,100000,-7])
    else: v=R.uniform(lo,hi) if isinstance(lo,(int,float)) and isinstance(hi,(int,float)) and hi>=lo else R.uniform(-2,40)
    return int(v) if integer or R.random()<.4 else round(v,R.choice([1,2,3]))
def text(k,c):
    k=k.lower();q=R.random()
    if q<.08: return R.choice(words)
    if k in('type','unit','structure','unittype') : return R.choice(c.types or ['t'])
    if k in('id','target','entity'): return R.choice(c.ids+['e1','e2','new'])
    if 'resource' in k: return R.choice(c.res or ['gold'])
    if k in('letter',): return R.choice('ABCDab?')
    if k=='kind': return R.choice(['ground','water','blocked','nobuild','shallow','ramp','rock','road','d','.','cliff'])
    if k in('file','map'): return R.choice(c.maps+['maps/n1.json','maps/n2.json'])
    if k=='path': return R.choice(['name','size','players.0.name','entities.0','extra.note','entities.0.x','note','world.kind','view.sun','players'])
    return R.choice(words)
def val(k,p,c,d=0):
    if R.random()<.03: return R.choice([None,5,"x",[],{},True,-1.5])
    if 'enum' in p: return R.choice(p['enum'])
    t=p.get('type')
    if isinstance(t,list): t=R.choice(t)
    if k in('rect',): 
        x,y=R.randint(-1,c.w),R.randint(-1,c.h);return [x,y,x+R.randint(-1,8),y+R.randint(-1,8)]
    if k=='circle': return [R.randint(0,c.w),R.randint(0,c.h),R.choice([0,1,2,3.5,5])]
    if t in('integer',): 
        if k in('owner','player','slot'): return R.randint(-1,4)
        if k in('index',): return R.randint(0,9)
        if k in('width','height'): return R.choice([8,16,20,33,48,1,0])
        return num(p,c,True)
    if t=='number': return num(p,c,False)
    if t=='boolean': return R.random()<.5
    if t=='string': return text(k,c)
    if t=='array':
        if d>3: return []
        lo=p.get('minItems',0);hi=p.get('maxItems',max(lo,R.choice([2,2,3,4])))
        return [val(k[:-1] if k.endswith('s') else k,p.get('items') or {},c,d+1) for _ in range(R.randint(min(lo,hi),max(lo,hi)))]
    if t=='object':
        if p.get('properties') : return args(p,c,d+1)
        return {R.choice(['x','z','owner','type','name','note','garrison','amount','id','angle']):R.choice([1,3.5,'a',2,R.choice(c.types or ['t']),None]) for _ in range(R.randint(0,3))}
    return R.choice([1,2.5,'t',True,[1,2],{'a':{'b':1}},None,R.choice(c.ids or ['e'])])
def args(s,c,d=0):
    r={}
    req=s.get('required',[])
    for k,p in s.get('properties',{}).items():
        if k in req and R.random()<.97 or R.random()<.35: r[k]=val(k,p if isinstance(p,dict) else {},c,d)
    P_=s.get('properties',{})
    if 'rect' in P_ and 'circle' in P_ and not('rect' in r or 'circle' in r) and R.random()<.95:
        k=R.choice(['rect','circle']);r[k]=val(k,P_[k],c)
    if R.random()<.02: r['zz']=1
    return r
import struct
def i16(v): return struct.pack('<%dh'%len(v),*v)
def mutate(t,c,dirs):
    if not c.maps: return
    man=J(dirs+'a/game.json');rf=man.get('rules','rules.json')
    def put(f,b):
        for x in 'ab':
            os.makedirs(os.path.dirname(dirs+x+'/'+f) or '.',exist_ok=True);open(dirs+x+'/'+f,'wb').write(b)
    try: r=J(dirs+'a/'+rf);m=J(dirs+'a/'+c.maps[0])
    except Exception: return
    if not isinstance(m,dict): return
    q=R.random()
    if q<.75:
        cl=R.choice([{}, {'classes':[]}])
        r['terrain']={'model':R.choice(['heightfield']*4+['levels']),**R.choice([{},{'maxSlope':{'ground':R.choice([.2,.5,1,.05])}},{'maxSlope':{'ground':.4,'sand':R.choice([.1,.9])},'buildSlope':R.choice([.05,.3,.6])},{'buildSlope':.1}])}
        for k,v in (r.get('types') or {}).items():
            if isinstance(v,dict) and R.random()<.2: v['maxSlope']=R.choice([.1,.3,.8,2])
            if isinstance(v,dict) and R.random()<.05: v['layer']=R.choice(['naval','air','ground','amphibious'])
        if R.random()<.3: r['levelHeight']=R.choice([1,.7,2.5])
        put(rf,json.dumps(r).encode())
    T=m.setdefault('terrain',{}) if 'world' not in m else {}
    w,h=c.w,c.h
    if 'world' not in m and w<100 and isinstance(T,dict):
        a=R.choice([1,3,8,20])
        if R.random()<.7:
            v=[int(a*(1+__import__('math').sin(x*.7+seed)*__import__('math').cos(y*.5)))+R.choice([0,0,0,1]) for y in range(h+1) for x in range(w+1)]
            T.pop('cornersFile',None);T['corners']=v
        elif R.random()<.5: T.pop('corners',None);T.pop('cornersFile',None)
        if R.random()<.4:
            k=R.choice([1,2,4]);put('maps/dd.r16',i16([R.choice([0,0,0,0,0,3,-5,9]) + (a if R.random()<.5 else 0) for _ in range((w*k+1)*(h*k+1))]));T['detail']={'file':'maps/dd.r16','scale':k}
        if R.random()<.3: m['fields']=[{'resource':R.choice(c.res+['ore','zz']),'center':[5,5],'radius':2}]
        if R.random()<.2: m['heights']=[R.choice([0,0,5,-7]) for _ in range(w*h)]
        if R.random()<.3: T['rects']=[{'type':R.choice(['water','cliff','blocked','ramp','#']),'rect':[R.randint(0,w),R.randint(0,h),R.randint(0,w),R.randint(0,h)]} for _ in range(3)]
    if 'world' in m:
        for b in m['world'].get('bodies',[]):
            fs=b.get('faceSize',0)
            if isinstance(fs,int) and 0<fs<65 and R.random()<.5:
                T2=b.setdefault('terrain',{});T2.pop('corners',None);T2['cornersFile']='maps/pp.r16';put('maps/pp.r16',i16([R.choice([0,0,0,0,0,0,0,0,0,0,4]) for _ in range(6*(fs+1)**2)]))
        for e in m.get('entities',[]):
            if R.random()<.1 and isinstance(e.get('at'),dict): e['at'][R.choice(['face','x','y','body'])]=R.choice([-1,3,7,900,'zz',2.5])
            elif R.random()<.03: e.pop('at',None)
    es=m.setdefault('entities',[])
    if isinstance(es,list) and 'world' not in m:
        for j in range(R.randint(0,25)):
            es.append({'type':R.choice(c.types+['zz']) if R.random()<.97 else 'qq','pos':[round(R.uniform(-2 if R.random()<.05 else 0,w),R.choice([0,1,3])),round(R.uniform(0,h),2)],'owner':R.choice([1,2,0,-1,1,2,9]) ,**R.choice([{},{},{'id':'n%d'%R.randint(0,40)}])})
    ps=m.get('players')
    if isinstance(ps,list) and ps:
        if R.random()<.2: del ps[1:]
        if R.random()<.2 and isinstance(ps[-1],dict): ps[-1]['faction']=R.choice(['zz','a'])
        if R.random()<.1 and isinstance(ps[-1],dict): ps[-1]['waves']=True
        if R.random()<.2 and isinstance(ps[0],dict): ps[0].pop('start',None)
    if R.random()<.05: m['roadsOnly']=True
    put(c.maps[0],json.dumps(m,ensure_ascii=False).encode())
root=f"@WORK@/c129/{seed}";cs=[]
for i in range(n):
    t=T[(seed*7+i)%len(T)];dirs=root+f'/{i}';man=J(t+'/game.json');rf=man.get('rules','rules.json')
    for suf in('a','b'):
        d=dirs+suf;os.makedirs(d)
        for x in glob.glob(t+'/**/*.json',recursive=True)+glob.glob(t+'/**/*.json.*',recursive=True)+glob.glob(t+'/**/*.fdg',recursive=True)+glob.glob(t+'/**/*.lua',recursive=True)+glob.glob(t+'/**/*.bin',recursive=True):
            r=os.path.relpath(x,t)
            if os.path.isfile(x) and os.path.getsize(x)<3000000: os.makedirs(os.path.dirname(d+'/'+r) or d,exist_ok=True);shutil.copy(x,d+'/'+r)
    c=P();c.types=[];c.res=[];c.maps=[];c.ids=[];c.w=c.h=32
    try:
        r=J(t+'/'+rf);c.types=[k for k in (r.get('types') or {})][:12];c.res=[k for k in (r.get('resources') or {})]
        for f in r.get('include',[]):
            try: c.types+=[k for k in (J(t+'/'+f).get('types') or {})][:8]
            except Exception: pass
    except Exception: pass
    for m in man.get('maps') or []:
        f=m.get('file') if isinstance(m,dict) else m
        if f: c.maps.append(f)
    try:
        m=J(t+'/'+c.maps[0]);c.ids=[e['id'] for e in m.get('entities',[]) if isinstance(e,dict) and isinstance(e.get('id'),str)][:10]
        z=m.get('size');c.w,c.h=(z if isinstance(z,list) else [32,32])
    except Exception: pass
    calls=[]
    if os.environ.get('MUT'): mutate(t,c,dirs)
    if c.maps and R.random()<.9 and 'map_open' not in skip: calls.append(['map_open',{'file':c.maps[0]},'mcp'])
    for _ in range(R.randint(5,25)):
        q=R.random()
        if q<.05: calls.append(['undo project',{},'']);continue
        if os.environ.get('MUT') and R.random()<.2: calls.append(['map_validate',{},'mcp']);continue
        g,name,s=R.choice(CORE if q<.45 and CORE else O)
        a=args(s,c)
        z=sp131.make(R,name,c,t) if R.random()<.93 else None
        if z is not None: a=z
        if name=='entity_place' and isinstance(a.get('id'),str): c.ids.append(a['id'])
        calls.append([name,a,R.choice(['mcp','user'])])
    cs.append({'dir':dirs,'calls':calls})
open(out,'w').write('\n'.join(json.dumps(c,ensure_ascii=False) for c in cs)+'\n')
