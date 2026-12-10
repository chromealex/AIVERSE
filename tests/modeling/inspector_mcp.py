"""Real MCP projection and persistence across distinct native workspace processes."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile

binary, root, cli = sys.argv[1:]
doc = json.loads((Path(root) / 'apps/studio-web/src/graphs/inspectorDemo.json').read_text())
surface = {'node':'Core','face':0,'weights':[0.2,0.3,0.5]}
joint = {'node':'Joint','local':[0,0,0]}
for kind in ('point','comment','arrow','radius','line'):
    anchors = [surface] if kind in ('point','comment') else [joint,surface]
    if kind=='line':
        anchors = anchors + [joint]
    doc['inspector']['marks'].append(dict(kind=kind,anchors=anchors,text='Anchor '+kind))
op = 'modeling_inspector_preview'
calls = [('initialize', {'protocolVersion':'2024-11-05','capabilities':{},'clientInfo':{'name':'inspect','version':'1'}}),
         ('tools/list', {}), ('tools/call', {'name':op,'arguments':{'document':doc,'clip':'Slide','time':1}}),
         ('tools/call', {'name':op,'arguments':{'document':doc,'clip':'absent'}})]
lines = [json.dumps(dict(jsonrpc='2.0',id=i,method=m,params=p)) for i,(m,p) in enumerate(calls,1)]
lines.insert(1,'{"jsonrpc":"2.0","method":"notifications/initialized","params":{}}')
run = subprocess.run([binary,'--engine',root,'--no-editor','--port','0'],text=True,capture_output=True,
                     input='\n'.join(lines)+'\n',check=True,timeout=45)
replies = {r['id']:r['result'] for r in map(json.loads,run.stdout.splitlines()) if 'id' in r}
assert op in {t['name'] for t in replies[2]['tools']}
frame = json.loads(replies[3]['content'][0]['text'])
assert frame['parts'][1]['caps'] and replies[4]['isError']
with tempfile.TemporaryDirectory() as tmp:
    project = Path(tmp)
    (project/'game.json').write_text('{"name":"Inspect","id":"inspect","maps":[]}')
    (project/'rules.json').write_text('{"types":{"object":{}}}')
    def call(name, **kw):
        line = json.dumps({'op':name,'arguments':dict(name='demo',**kw)})
        p = subprocess.run([cli, tmp, root],text=True,input=line+'\n',capture_output=True,check=True,timeout=30)
        return json.loads(p.stdout.splitlines()[-1])
    assert call('modeling_create',document=doc)['revision']==1
    assert call(op,clip='Slide',time=1)==frame
    first = call(op,clip='Slide',time=0)
    for mark in (2,3,4,5,6):
        assert abs(frame['marks'][mark]['points'][0][0]-first['marks'][mark]['points'][0][0]-.16)<1e-5
    assert abs(frame['marks'][6]['value']-2*frame['marks'][5]['value'])<1e-5
    doc['inspector']['hidden']=['Core']
    cmds=[{'op':'replace','document':doc}]
    assert call('modeling_edit',commands=cmds,expectedRevision=1)['revision']==2
    assert 'error' in call('modeling_edit',commands=cmds,expectedRevision=1)
    assert call(op)['parts'][1]['alpha']==0
    assert call('modeling_undo',expectedRevision=2)['revision']==3
    assert call(op,clip='Slide',time=1)==frame
    assert call('modeling_redo',expectedRevision=3)['document']==doc
print('MCP discovery, native reopen, revision conflicts, pose, undo and redo passed')
