def fn(s,name):
    i=s.index(name); i=s.rfind('\n',0,i)+1
    j=s.index('\n}',i); return s[i:j+2]+'\n\n'
def do(d,out,names):
    r=open(d+'/engine/view/game/GamePlanetRender.cpp').read(); t=''
    if out=='old.inc': t=fn(r,'uint32_t hashCell(') if '\nuint32_t hashCell(' not in r else [l for l in r.split('\n') if l.startswith('uint32_t hashCell(')][0]+'\n'
    for n in names: t+=fn(r,'PlanetRenderer::'+n+'(')
    open(out,'w').write(t.replace('PlanetRenderer::','PR::').replace('gfx::Device&','FakeDev&'))
do('old','old.inc',['computeBounds','cornerColor','sampleColor','buildChunk','fillAtlas'])
do('@REPO@','new.inc',['computeBounds','lookOf','colorAt','buildChunk','fillAtlas'])
