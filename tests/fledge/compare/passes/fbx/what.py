# lists animation layers with values of an ascii/binary fbx (needs text)
import re,sys
s=open(sys.argv[1],'rb').read().decode('latin1')
if s.startswith('Kaydara'): print('binary'); sys.exit()
objs=dict(re.findall(r'\n\t(\w+): (\d+),',s) and [(b,a) for a,b in re.findall(r'\n\t(\w+): (\d+),',s)])
for m in re.finditer(r'\n\t(AnimationLayer|AnimationStack|AnimationCurveNode): (\d+).*?\n\t\}',s,re.S):
    p=re.findall(r'P: "([^"]*)",[^\n]*?, ([^",\n][^\n]*)',m[0]); print(m[1],m[2],p)
for l in re.findall(r'C: "\w\w", .*',s):
    ids=re.findall(r'\d{4,}',l)
    if any('Anim' in objs.get(i,'') for i in ids): print(l,[objs.get(i) for i in ids])
