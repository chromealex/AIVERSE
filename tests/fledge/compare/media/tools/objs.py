import os,re,subprocess
os.chdir(__import__('os').path.expandvars('${REPO}'))
files=subprocess.run(['git','ls-files','-co','--exclude-standard','*.cpp','*.h','*.mm','*.inl','*.hpp'],capture_output=True,text=True).stdout.split()
known=set(files);rev={}
for f in files:
    try:t=open(f,errors='ignore').read()
    except: continue
    for m in re.findall(r'^\s*#\s*include\s*"([^"]+)"',t,re.M):
        for c in [os.path.normpath(os.path.join(os.path.dirname(f),m))]+[d+m for d in ('','libraries/include/','engine/','games/')]:
            if c in known: rev.setdefault(c,[]).append(f);break
seen={'engine/platform/input/EnhancedInputCore.h','engine/platform/HapticsData.h','engine/fledge/ReflectBytes.h'};q=list(seen)
while q:
    for f in rev.get(q.pop(),[]):
        if f not in seen: seen.add(f);q.append(f)
src={f for f in seen if f.endswith('.cpp')}
b=open(__import__('os').path.expandvars('${WORK}/build/build.ninja')).read();out=[];left=set(src)
for m in re.finditer(r'^build (\S+\.o): \S*CXX_COMPILER\S* (\S+)',b,re.M):
    p=os.path.relpath(m[2],__import__('os').path.expandvars('${REPO}'))
    if p in src: 
        left.discard(p)
        out.append((p,m[1]))
one={}
for p,o in out: one.setdefault(p,o)
open(__import__('os').path.expandvars('${WORK}/objs.txt'),'w').write(' '.join(one.values()))
print(len(one),sorted(left))
