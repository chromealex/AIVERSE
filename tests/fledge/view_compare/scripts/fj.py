import json,subprocess
p='docs/features/fledge-view.json'
g=lambda n:subprocess.run(['git','show',f':{n}:{p}'],capture_output=True,text=True).stdout
if g(2):
    a,b=json.loads(g(2)),json.loads(g(3)); s=set(a['changed_paths'])
    a['changed_paths']+= [x for x in b['changed_paths'] if x not in s]
    json.dump(a,open(p,'w'),indent=2,ensure_ascii=False); open(p,'a').write('\n'); subprocess.run(['git','add',p])
