# Syntax of the files that differ from the shared branch, and of those that include a changed header.
import random,json,subprocess,re,sys,os,shlex
from concurrent.futures import ThreadPoolExecutor
R=__import__('os').path.expandvars('${REPO}'); O=__import__('os').path.expandvars('${REPO}')
ch=subprocess.run(['git','-C',R,'diff','--cached','--name-only','--diff-filter=d','origin/claude/project-thread-85kgdi'],capture_output=True,text=True).stdout.split()
ch=[c for c in ch if 'generated' not in c]
hs={os.path.basename(c) for c in ch if c.endswith('.h')}
db={}
for e in [e for e in json.load(open(__import__('os').path.expandvars('${WORK}/compdb.json'))) if ' -c ' in e['command'] and e['file'].startswith(O)]: db.setdefault(e['file'].replace(O,R),e)
pat=re.compile(r'#include "[^"]*?([^/"]+)"')
want=set()
for f in db:
    if not f.startswith(R+'/') or 'generated' in f or not os.path.exists(f): continue
    rel=f[len(R)+1:]
    if rel in ch or f.endswith('.cpp') and set(pat.findall(open(f,errors='replace').read()))&hs: want.add(f)
like=[(c,d) for c,d in [('engine/net/NetEnd.cpp','engine/net/Loopback.cpp'),('engine/voice/fledge/VoiceEnds.cpp','engine/voice/fledge/VoiceNet.cpp')]]
jobs=[]
for f in sorted(want): jobs.append((f,db[f]['command'],f))
have=set(want)
for c,d in like:
    if R+'/'+c not in have: jobs.append((R+'/'+c,db[R+'/'+d]['command'],R+'/'+d))
random.seed(1); random.shuffle(jobs); print(len(jobs),'files; changed but not in the build:',[c for c in ch if c.endswith(('.cpp','.mm','.c')) and R+'/'+c not in db])
def run(j):
    f,cmd,src=j
    a=shlex.split(cmd.replace(O,R)); a=[x for x in a if x!='ccache']
    i=a.index('-o'); a=a[:i]+a[i+2:]; a[a.index('-c')]='-fsyntax-only'; a=[f if x==src else x for x in a]
    p=subprocess.run(a,capture_output=True,text=True,cwd=__import__('os').path.expandvars('${WORK}/build')); return f,p.returncode,p.stderr
bad=0
with ThreadPoolExecutor(4) as ex:
    for f,rc,err in ex.map(run,jobs):
        if rc: bad+=1; print('BAD',f[len(R)+1:]); print('\n'.join([l for l in err.split('\n') if 'error' in l][:5]))
print('bad',bad)
