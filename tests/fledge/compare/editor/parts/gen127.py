import json,random,os,sys,glob,shutil
seed,n=int(sys.argv[1]),int(sys.argv[2]);out=sys.argv[3];R=random.Random(seed)
import re
def J(p):
    t=open(p).read()
    return json.loads(re.sub(r'(?m)(^|[\s,{\[}\]])//.*$',r'\1',t))
base=os.path.expanduser('~/.nemi/packages/templates')
def ok(t):
    try: J(t+'/game.json');return True
    except Exception: return False
T=[t for t in sorted(os.path.dirname(p) for p in glob.glob(base+'/*/game.json')) if ok(t)]
root=f'@WORK@/c127/{seed}';cs=[]
for i in range(n):
    t=T[i%len(T)] if i<len(T) else R.choice(T);dirs=root+f'/{i}'
    man=J(t+'/game.json');rules=man.get('rules','rules.json')
    split=R.random()<.5
    for suf in ('a','b'):
        d=dirs+suf;os.makedirs(d+'/maps')
        shutil.copy(t+'/game.json',d)
        shutil.copy(t+'/'+rules,d+'/'+rules)
        for x in glob.glob(t+'/rules*/**/*.json',recursive=True)+glob.glob(t+'/*.json'):
            r=os.path.relpath(x,t);os.makedirs(os.path.dirname(d+'/'+r) or d,exist_ok=True);shutil.copy(x,d+'/'+r)
    try: doc=J(t+'/'+rules)
    except Exception: doc=None
    files=['game.json',rules]
    if doc and split and 'include' not in doc:
        ks=[k for k in doc if isinstance(doc[k],(dict,list))];R.shuffle(ks)
        part={k:doc.pop(k) for k in ks[:2]}
        half=None
        if len(ks)>2 and isinstance(doc[ks[2]],dict) and len(doc[ks[2]])>1:
            a=list(doc[ks[2]].items());half={ks[2]:dict(a[len(a)//2:])};doc[ks[2]]=dict(a[:len(a)//2])
        if half: part.update(half)
        doc['include']=['rules/part.json'];files.append('rules/part.json')
        for suf in ('a','b'):
            os.makedirs(dirs+suf+'/rules',exist_ok=True)
            json.dump(part,open(dirs+suf+'/rules/part.json','w'),ensure_ascii=False,indent=R.choice([None]))
            json.dump(doc,open(dirs+suf+'/'+rules,'w'),ensure_ascii=False)
    keys=list((doc or {}).keys())
    types=doc.get('types') if doc else None
    tn=list(types)[:4] if isinstance(types,dict) else []
    st=[]
    lab=lambda:R.choice(['one','two','Поменяли число','x'*300,'ж'*200,'one',''])
    val=lambda:R.choice([1,2.5,"t",True,[1,2],{"a":{"b":1}}])
    for _ in range(R.randint(3,30)):
        q=R.random()
        if q<.22: st.append(['rules',R.choice(['zz','zz.a','yy.b.c']+[f'types.{x}.note' for x in tn]),val()]);  
        elif q<.26: st.append(['rules','encounters',R.choice([5,{}])])
        elif q<.36: st.append(['game',R.choice(['title2','store.price','name']),R.choice(["a","b",3])])
        elif q<.38: st.append(['game',R.choice(['rules','maps','module']),R.choice(["rules.json",[],"game","rules/part.json"])])
        elif q<.40: st.append(['norules',R.choice(keys or ['a'])])
        elif q<.42: st.append(['nogame',R.choice(['maps','name','title2'])])
        elif q<.60: st.append(['save',lab()])
        elif q<.63: st.append(['savenew',lab(),'{"a":1}'])
        elif q<.75: st.append(['savegame',lab()])
        elif q<.84: st.append(['undo'])
        elif q<.90: st.append(['redo'])
        elif q<.92: st.append(['stale'])
        elif q<.93: st.append(['reload'])
        elif q<.94: st+=[[R.choice(['dirty','dirtygame'])],['staged']]
        elif q<.945: st.append(['dirty'])
        elif q<.96: st+=[['hurt',R.randrange(9990),R.choice('0a"}5')],['open']]
        elif q<.98: st.append(['open'])
        elif q<.99: st.append(['touch',R.choice(files)])
        else: st.append(['rmnew'])
    cs.append(json.dumps({'dir':dirs,'steps':st}))
open(out,'w').write('\n'.join(cs)+'\n')
