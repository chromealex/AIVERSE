# deletes memory guards around calls that give numbers (they free their own memory with the compiler of PR 89 and 103)
import re,sys,os
gen,root,out=sys.argv[1:4]
t=open(gen).read()
num=set(); allx=set()
for m in re.finditer(r'visibility\("default"\)\)\) [^\n;]*?\b(nemi_fdg_\w+)\([^\n]*\{\n(.*?)\n\}',t,re.S):
  allx.add(m[1])
  if 'tn_lib_enter(&fr' not in m[2] : num.add(m[1])
own={'nemi_fdg_keep','nemi_fdg_thread_end'}
tot=0
files=[]
for d in 'audio voice video net platform xr grpc fledge'.split():
  for b,_,fs in os.walk(f'{root}/engine/{d}'):
    if 'generated' in b: continue
    files+=[os.path.join(b,f) for f in fs if f.endswith(('.cpp','.h','.mm')) and f!='Call.h']
G=re.compile(r'^[ \t]*(?:const )?(?:Small|Thread|Brief)Memory \w+;[^\n]*\n',re.M)
for f in sorted(files):
  s=open(f).read(); o=s; pos=0; n=0
  while True:
    m=G.search(s,pos)
    if not m: break
    # the rest of the block
    i=m.end(); d=0
    while i<len(s):
      if s[i]=='{': d+=1
      elif s[i]=='}':
        d-=1
        if d<0: break
      i+=1
    block=s[m.end():i]; calls=set(re.findall(r'\bnemi_fdg_\w+(?=\()',block))
    if calls and calls<=num and not re.search(r'\btext\(|\bcopied\(',block):
      s=s[:m.start()]+s[m.end():]; n+=1; pos=m.start()
    else: pos=m.end()
  if n:
    p=os.path.join(out,os.path.relpath(f,root)); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w').write(s); tot+=n; print(n,os.path.relpath(f,root))
print('guards',tot)
