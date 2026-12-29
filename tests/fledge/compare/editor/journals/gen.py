import json,random,sys,os,hashlib
seed,n,out=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3];R=random.Random(seed)
mh='map-history-'+hashlib.sha256(b'map.json').hexdigest()+'.json';mh2='map-history-'+hashlib.sha256(b'maps/a.json').hexdigest()+'.json'
good=['game.json','rules.json','maps/a.json','maps/b.json','scripts/x.lua','scripts/deep/y.lua','ai/bot.json','content/a.b.meta','maps/.aiverse-cache/'+mh2,'.aiverse-cache/'+mh,'.aiverse-cache/project-history.json','.aiverse-cache/studio-asset-trash/0123456789abcdef01234567/asset.meta']
new=['maps/new.json','maps/n.r16','maps/sub/n.splat','scripts/n.lua','ai/n.json','ai-models/m.json','p.nemi','editor/inspectors/Unit_1.lua','.aiverse-cache/asset-history.json','.aiverse-cache/'+mh]
bad=['a\\b','c:x','../x','.git/config','.aiverse-save-1','x/.aiverse-cache/y','.aiverse-cache/z.json','lk.json','lkdir/a.json','new.txt','maps/n.txt','ai/b.c.json','ai/x/y.json','.nemi','editor/inspectors/a.b.lua','editor/inspectors/s/a.lua','maps','nowhere.json','ai/'+'q'*65+'.json','.aiverse-cache/studio-asset-trash/0123456789abcdef0123456g/asset.meta','maps/.aiverse-cache/map-history-12.json','content/.aiverse-cache/'+mh2,'editor/inspectors/.lua','nofolder/maps/x.json','maps/zz/x.json','.aiverse-cache/project-document.lock']
C=lambda:R.choice(['','a','bb\n','{"x":1}','Привет','z'*R.randint(1,3000),'q\x00w'])
J='.aiverse-cache/project-document-journal/'
with open(out,'w') as f:
  for i in range(n):
    files={p:[C(),R.choice([0o644,0o644,0o600,0o755,0o640,0o664])] for p in good if R.random()<.75}
    for p in new:
        if R.random()<.06: files[p]=[C(),0o644]
    dirs=['maps','maps/sub','scripts','ai','ai-models','editor/inspectors','.aiverse-cache','.git','x'];dirs=[d for d in dirs if R.random()<.93]
    now={p:v[0] for p,v in files.items()}
    links=[['lk.json','game.json'],['lkdir','maps']] if R.random()<.8 else []
    if R.random()<.03: links.append(['.aiverse-cache','maps']) if '.aiverse-cache' not in dirs and not any(p.startswith('.aiverse-cache') for p in files) else 0
    def edits():
        e=[]
        for _ in range(R.choice([0,1,1,2,3,5])):
            q=R.random()
            if q<.62 and now: p=R.choice(list(now));b=now[p];e.append([p,b if R.random()<.97 else C(),C() if R.random()<.85 else b,False])
            elif q<.95: e.append([R.choice(new),'' if R.random()<.98 else 'x',C(),True])
            else: e.append([R.choice(bad),C(),C(),R.random()<.5])
        if R.random()<.9: # no accidental twins
            s=set();e=[x for x in e if not(x[0] in s or s.add(x[0]))]
        return e
    ops=[]
    for _ in range(R.randint(1,3)):
        q=R.random()
        if q<.25: ops.append(['apply',edits()])
        elif q<.35: ops.append(['recover_all'])
        else:
            e=edits();ops.append(['open']);ops.append(['begin',e]);k=len(e)
            stop=R.choice([0,1,k,k,k,k+1])
            for j in range(stop):
                ops.append(['publish',j if R.random()<.97 else R.randint(-1,k+1)])
                if R.random()<.06: ops.append(R.choice([['write',R.choice(good+new),C()],['rm',R.choice(good+new)],['chmod',R.choice(good),R.choice([0o600,0o644,0o755])]]))
            if R.random()<.12: 
                s=J+R.choice(['0.before','0.after','1.after','pending.json','committed.json','publish.tmp','rolledback.json'])
                m=R.choice(['write','write','rm','link'])
                ops.append([m,s,R.choice([C(),'{"version":2,"files":[]}','{"version":3}','[]','{"version":1,"files":[{"path":"game.json"}]}'])] if m=='write' else ['rm',s] if m=='rm' else ['link',s,'../../game.json'])
            if R.random()<.55: ops.append(['commit'])
            if R.random()<.3: ops.append(['close']);ops.append(['open'] if R.random()<.3 else ['recover_all'])
            if R.random()<.6: ops.append(['recover'])
            ops.append(['close'])
        for o in ops[-1:]:
            if o[0]=='apply':
                for x in o[1]: now[x[0]]=x[2]
    f.write(json.dumps({'files':files,'dirs':dirs,'links':links,'ops':ops},ensure_ascii=False)+'\n')
