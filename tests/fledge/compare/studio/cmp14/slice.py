def go(src,out,ns):
    t=open(src).read()
    def part(a,b):
        i=t.index(a); return t[i:t.index(b,i)]
    s="namespace {\n"+(part("static bool studioPlanetOccludesSphere","void StudioScene::clearLivePlanetTerrain") if ns=="was" else "")
    s+=part("std::optional<render::float3> studioForestVec","void StudioScene::syncPlanetForestModels").rstrip()
    s+="\n"+part("void StudioScene::drawPlanetForestFarChunks","StudioScene::~StudioScene()")
    open(out,'w').write(s.replace("std::chrono::steady_clock::now()","clockNow()"))
go("old_scene.cpp","f_was.inc","was"); go("../wt/apps/studio-native/StudioScene.cpp","f_now.inc","now")
