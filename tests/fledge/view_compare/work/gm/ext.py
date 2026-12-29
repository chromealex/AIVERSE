import re
O='old/';N='@REPO@/engine/view/game/'
def text(p):
    t=open(p).read()
    t=re.sub(r'#include "(GameView|GameGroundFx|GamePlanetRender|GamePlanetGroundFx)\.h"\n','',t).replace('#pragma once\n','')
    return t.replace('"../../','"engine/').replace('namespace nemi::render { class NativeMeshBatch; }','')
for d,out in((O,'old.inc'),(N,'new.inc')):
    a=text(d+'GameGroundFx.h')+text(d+'GameGroundFx.cpp')
    b=text(d+'GamePlanetGroundFx.h')+text(d+'GamePlanetGroundFx.cpp')
    if d==O:
        a=a.replace('void GameGroundFx::setMesh(Mesh& m, const MeshBuilder& b) {','void GameGroundFx::setMesh(Mesh& m, const MeshBuilder& b) {\n take(b.vertices().data(),b.vertices().size(),b.indices().data(),b.indices().size());return;')
        b=b.replace('void setMesh(gfx::Device& dev, Mesh& m, const MeshBuilder& b) {','void setMesh(gfx::Device& dev, Mesh& m, const MeshBuilder& b) {\n take(b.vertices().data(),b.vertices().size(),b.indices().data(),b.indices().size());return;')
        i=b.index('        const bool fog = vision && vision->size() == n;');j=b.index('    // lanes / map roads: rebuilt when',i)
        scan='static bool scanOf(GamePlanetGroundFx&G,const GameScene&s,const MapGrid&g,const Rules&rules,const std::vector<uint8_t>*vision,bool useT,bool useD);\n'
        b=b.replace('bool GamePlanetGroundFx::draw(','bool GamePlanetGroundFx::scanNow(const GameScene&s,const MapGrid&g,const Rules&rules,const std::vector<uint8_t>*vision,bool useT,bool useD){const size_t n=g.flags.size();bool rockChanged=false;const auto*terr=&g.territory;{\n'+b[i:j]+'return rockChanged;}\nbool GamePlanetGroundFx::draw(',1).replace('private:\n    struct Tile','bool scanNow(const GameScene&,const MapGrid&,const Rules&,const std::vector<uint8_t>*,bool,bool);\nprivate:\n    struct Tile')
    else:
        a=a.replace('const fledge::MarkMesh& mesh) {\n','const fledge::MarkMesh& mesh) {\n take(pointsOf(mesh).data(),mesh.points.size(),mesh.corners.data(),mesh.corners.size());return;\n',1)
        b=b.replace('const fledge::MarkMesh& made) {\n','const fledge::MarkMesh& made) {\n take(reinterpret_cast<const MeshVertex*>(made.points.data()),made.points.size(),made.corners.data(),made.corners.size());return;\n',1)
        b=b.replace('static_assert(sizeof(fledge::MarkVertex)','static_assert(sizeof(fledge::MarkVertex)',1)
    a=a.replace('r.triangle(','triangle(')
    b=b.replace('namespace nemi::game {\n\nusing namespace render;\n\nnamespace {','namespace nemi::game {\nusing namespace render;\nnamespace P {',1)
    # helpers of both files have the same names
    b=b.replace('} // namespace\n','}\nusing namespace P;\n',1)
    i=b.index('namespace P {');j=b.index('using namespace P;')
    body=b[j:]
    for n in('quad','tri','c4','rnd','freeMesh','setMesh'):body=re.sub(r'(?<![\w.:>])'+n+r'\(','P::'+n+'(',body)
    open(out,'w').write(a+b[:j]+body)
