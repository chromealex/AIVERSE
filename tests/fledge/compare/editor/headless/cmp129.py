import sys,collections,re
def rd(p):
    o=[]
    for l in open(p,encoding='utf8',errors='surrogateescape').read().split('\n'):
        if l.startswith('== '):o.append([])
        elif o:o[-1].append(re.sub(r'(c129/\d+/\d+)b\b',r'\1a',l))
    return o
a,b=rd(sys.argv[1]),rd(sys.argv[2]);S=int(sys.argv[3]);d=0;calls=0;nm=collections.Counter();why=collections.Counter()
import json
def vet(l):
    l=re.sub(r'"bytes":[1-9]\d*,"maxSteps','"bytes":N,"maxSteps',l)
    l=re.sub(r'\|project\|[-0-9e]+:','|project|E:',l)
    if ('"unknownKeys"' in l or '"loadError"' in l or l.startswith(('rules_','fog_','road_type_set','overlay_','raid_','field_'))) and '{' in l:
        n,j=l.split(' ',1);j=json.loads(j)
        if isinstance(j,dict): j.pop('unknownKeys',0);j.pop('loadError',0)
        return n+json.dumps(j,ensure_ascii=False)
    if l.startswith('asset_list {'):
        j=json.loads(l[11:]);j['files']=sorted([x for x in j.get('files',[]) if not x['path'].endswith('.lock')],key=str);return 'asset_list '+json.dumps(j)
    if not l.startswith('map_validate {'): return l
    j=json.loads(l[13:]);k=[x for x in j.get('issues',[]) if not(x['text'].startswith('Загрузчик') or 'не связаны' in x['text'] or ': unknown key' in x['text'] or 'the loader ' in x['text'] or x['text'].startswith('… '))]
    return 'map_validate '+json.dumps(k,ensure_ascii=False)
iscall=lambda l:not re.match(r'[~#! ]|r\d|f\d',l)
used=collections.Counter()
for i,x in enumerate(a):
    y=b[i] if i<len(b) else ['<no case>']
    cur='open'
    for j in range(max(len(x),len(y))):
        p=x[j] if j<len(x) else '<end>';q=y[j] if j<len(y) else '<end>'
        if iscall(p) and p!='<end>' and p: cur=p.split(' ')[0]
        if 'NOT MOVED' in q: open('@WORK@/hit129.txt','a').write(cur+' '+q[q.index('NOT MOVED')+10:][:60]+'\n');nm[cur+': '+q[q.index('NOT MOVED')+10:][:40]]+=1;break
        p=vet(p);q=vet(q)
        if p!=q:
            d+=1;why[cur+' '+(p[:1] if not iscall(p) else 'answer')]+=1
            if d<=S:
                k=next((k for k,(u,v) in enumerate(zip(p,q)) if u!=v),min(len(p),len(q)))
                print('--',i,j,cur,'\n  old',p[max(0,k-80):k+160],'\n  new',q[max(0,k-80):k+160])
            break
        if iscall(p) and p: calls+=1;used[cur]+=1
print('cases',len(a),len(b),'calls',calls,'ops',len(used),'different',d);print('why',why.most_common(25));print('not moved',nm.most_common(40))
