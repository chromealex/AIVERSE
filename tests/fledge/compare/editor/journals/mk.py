import json,sys,os,shutil
f,base=sys.argv[1:3];shutil.rmtree(base,ignore_errors=True)
for i,l in enumerate(open(f)):
    c=json.loads(l);r=f'{base}/{i}/p';os.makedirs(r)
    for d in c['dirs']: os.makedirs(r+'/'+d,exist_ok=True)
    for p,(t,m) in c['files'].items():
        os.makedirs(os.path.dirname(r+'/'+p),exist_ok=True);open(r+'/'+p,'w').write(t);os.chmod(r+'/'+p,m)
    for a,b in c['links']:
        if not os.path.lexists(r+'/'+a): os.symlink(b,r+'/'+a)
