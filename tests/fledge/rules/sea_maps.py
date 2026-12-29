"""Maps with seas and boats out of the template `planets`, to compare the water of planets (docs/agent-handoffs/fledge-world-seas.md):

    python3 tests/fledge/rules/sea_maps.py FOLDER_OF_THE_TEMPLATE_PLANETS OUT

OUT also needs the game.json of the template; then tools/fledge/compare_match.py OUT still 1 20, the same with waves and kept.
"""
import json,re,collections
import sys
src,to=sys.argv[1].rstrip('/')+'/',sys.argv[2].rstrip('/')+'/'
import os
os.makedirs(to+'maps',exist_ok=True)
t=open(src+'rules.json').read(); t=re.sub(r'(?m)^\s*//.*$','',t)
r=json.loads(t)
r['types']['boat']={"tags":["unit"],"health":{"max":200},"move":{"speed":4,"radius":0.4,"layer":"naval"},"layer":"naval","vision":8}
def out(p,x): json.dump(x,open(p,'w'),ensure_ascii=False)
m=json.load(open(src+'maps/big_planet.json'))
terra=m['world']['bodies'][1]
c=collections.Counter(ch for f in terra['terrain']['faces'] for row in f['rows'] for ch in row); print(c)
spots=[(f,x,y) for f,F in enumerate(terra['terrain']['faces']) for y,row in enumerate(F['rows']) for x,ch in enumerate(row) if ch=='~' and x%9==4 and y%9==4 and 6<x<120 and 6<y<120]
def boats(m,n):
    for k,(f,x,y) in enumerate(spots[::max(1,len(spots)//n)][:n]):
        m['entities'].append({"type":"boat","owner":1+k%2,"at":{"body":"terra","face":f,"x":x+.5,"y":y+.5}})
def var(name,ne):
    x=json.loads(json.dumps(m)); x['world']['bodies'][1]['nereid']=ne; x['world']['bodies'][1]['seaLevel']=1.5; boats(x,24); out(to+'maps/'+name+'.json',x)
var('still',{"current":2,"depth":12,"drift":True})
var('waves',{"current":3,"depth":12,"drift":True,"axis":[1,2,0],"waves":{"amplitude":0.5,"period":3,"cycles":9,"direction":[0,1,1]}})
var('kept',{"current":1,"depth":12,"drift":True,"conserveVolume":True})
out(to+'rules.json',r)
