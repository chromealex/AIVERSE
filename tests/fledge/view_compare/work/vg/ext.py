import re,sys
def fn(s,name): # a member or free function by its head
    i=s.index(name); i=s.rfind('\n',0,i)+1
    j=s.index('\n}',i); return s[i:j+2]+'\n\n'
def do(d,out,new):
    r=open(d+'/engine/view/game/GameTerrainRender.cpp').read(); m=open(d+'/engine/view/game/GameTerrainDetailMesh.cpp').read()
    t=''
    names=['TerrainRenderer::'+n+'(' for n in ('chunkHash','buildLevelsChunk','buildHeightChunk','buildApron','updateCellTextures','updateDynamic','updateVision','updateHeightField')]
    names=(['TerrainRenderer::cells(','TerrainRenderer::kindColours('] if new else ['TerrainRenderer::kindOf(','TerrainRenderer::cellColor('])+names
    if not new: t+=r[r.index('uint32_t hashCell('):r.index('struct TU0')].replace('constexpr float kApronY','constexpr float kApronY_')
    for n in names: t+=fn(r,n)
    a=r.index('    MeshBuilder wb;'); w=r[a:r.index('    if(!wb.empty())publish(uploadWater',a)]
    b=w.index('    if (nextWaterSheet)'); e=w.index('    std::vector<uint32_t> tints') if new else w.index('    for (const auto& body')
    w=w[:b]+w[e:]
    t+='void TR::water(const LegacyWaterLayout& layout,const MapGrid& g){const int W=g.w;(void)W;auto isWater=[&](int x,int y){return (g.flags[size_t(g.index(x,y))]&kCellWater)!=0;};(void)isWater;\n'+w+' put(wb.vertices().data(),wb.vertices().size()*sizeof(MeshVertex));put(wb.indices().data(),wb.indices().size()*4);}\n'
    a=r.index('LegacyWaterLayout mapWaterLayout('); t+=fn(r,'LegacyWaterLayout mapWaterLayout(')
    a=r.index('namespace {\nstruct CoverSources'); t+=r[a:r.index('// Recomposed only when')]
    if not new: a=m.index('uint32_t hashI('); t+=m[a:m.index('} // namespace',a)]
    for n in (['TerrainRenderer::updateDetailTextures(','TerrainRenderer::buildDetailLod(','TerrainRenderer::setDetail(','TerrainRenderer::surfaceAt(']+([] if new else ['TerrainRenderer::detailHash('])): t+=fn(m,n)
    t=t.replace('TerrainRenderer::','TR::').replace('gfx::Device&','FakeDev&')
    open(out,'w').write(t)
do('old','old.inc',False); do('@REPO@','new.inc',True)
