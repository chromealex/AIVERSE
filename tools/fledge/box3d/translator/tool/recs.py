import os; ROOT_=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
import sys; sys.argv=['x']; sys.path.insert(0,ROOT_+'/tool')
from c2f import *
seen={}; ens={}
setup()
for f in allasts():
    a=load(f); t=T(a,'types')
    for n in a['inner']:
        if n['kind']=='RecordDecl' and n.get('completeDefinition') and n.get('name','').startswith('b3') and not n['name'].startswith('b3DynamicArray') and n['name'] not in seen:
            seen[n['name']]=(os.path.basename(exp(n['loc'])['file']),n.get('tagUsed'),[(x['name'],x['type']['qualType']) for x in t.fields(n)])
        if n['kind']=='EnumDecl':
            es=[]; v=-1
            for c in kids(n):
                if c['kind']!='EnumConstantDecl': continue
                k=kids(c); val=None
                q=k[0] if k else None
                while q is not None and 'value' not in q: q=kids(q)[0] if kids(q) else None
                v=int(q['value']) if q is not None else v+1
                es.append((c['name'],v))
            ens[n.get('name') or es[0][0]]=(os.path.basename(exp(n['loc'])['file']) if 'file' in exp(n['loc']) else '?',es)
pickle.dump((seen,ens),open(ROOT_+'/ast/recs.pkl','wb'))
if __name__=='__main__':
    for k,(f,u,fs) in seen.items(): print(f,k,'UNION' if u=='union' else '',', '.join(f'{q} {n}' for n,q in fs))
