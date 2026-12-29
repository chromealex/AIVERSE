import json,random,sys,os
seed=sys.argv[1];R=random.Random(int(seed)+7);p=f'@WORK@/c{seed}.txt';o=[]
for i,l in enumerate(open(p)):
    if not l.strip(): continue
    c=json.loads(l);f=c['file'];g=f.replace('/m','/s');st=c['steps'];F=[]
    for _ in range(R.randint(2,7)):
        q=R.random()
        if q<.45: F.append(['save',R.choice([f,f,f,g])])
        elif q<.7: F.append(['load',R.choice([f,f,g])])
        elif q<.75: F.append(['touch',f])
        elif q<.78: F.append(['mark',f])
        elif q<.8: F.append(['rmside',i])
        elif q<.82: F.append(['reset'])
        else: F.append(['edit',R.choice([x for x in st if x[0] not in('begin_compound',)] or [['undo']])])
    F+=[['save',f],['load',f]]
    c['files']=F;c['n']=i;o.append(json.dumps(c))
open(p,'w').write('\n'.join(o)+'\n')
