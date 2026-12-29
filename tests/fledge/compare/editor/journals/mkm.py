import json,sys,os,shutil
f,base=sys.argv[1:3];shutil.rmtree(base,ignore_errors=True)
for i,l in enumerate(open(f)):
    c=json.loads(l);r=f'{base}/{i}/p';os.makedirs(r+'/maps')
    for d in c['dirs']:
        os.makedirs(r+'/'+d,exist_ok=True)
    for p,t in c['files'].items():
        os.makedirs(os.path.dirname(r+'/'+p),exist_ok=True);open(r+'/'+p,'wb').write(bytes.fromhex(t))
    for a,b in c['links']:
        p=r+'/'+a
        if os.path.isdir(p) and not os.path.islink(p): shutil.rmtree(p)
        elif os.path.lexists(p): os.remove(p)
        os.makedirs(os.path.dirname(p),exist_ok=True) if not os.path.exists(os.path.dirname(p)) else 0
        if os.path.isdir(os.path.dirname(p)): os.symlink(r+'/'+b,p)
