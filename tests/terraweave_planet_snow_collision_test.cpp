// Optional real Box3D collision fixture; the renderer callback is a test
// readiness oracle, not a native GameView/Metal acceptance.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "aiverselib/world/PlanetSnowTerrainPublication.h"
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
using namespace aiverse;
using namespace aiverse::physis;
using namespace aiverse::lib::worldprocess;
int main(){
    auto source=std::make_shared<game::Surface>();
    game::BodyDef planet;planet.id="planet";planet.radius=100_fx;planet.faceSize=8;
    source->bodies.push_back(planet);source->build();
    const auto original=source->corners;
    SnowpackConfig snowConfig;snowConfig.tickRate=1;snowConfig.snowfallMmPerHour=0;
    snowConfig.meltMmPerHourPerC=100000;snowConfig.compactMmPerHour=snowConfig.driftMmPerHour=0;
    const auto swe=Fixed::fromRatio(3,10);
    World world;
    assert(initializePlanetSnowpack(world,*source,{{{"planet",0,3,3},
        {swe,snowDepthFor(swe,snowConfig.freshDensityPermille)}}},snowConfig));
    auto snow=terraweave::freezePlanetSnowSurface(world,source);
    assert(snow&&snow->geometry!=source);
    physics::SceneConfig sceneConfig;sceneConfig.gravity={0,0,0};sceneConfig.maxBodies=64;
    physics::Scene scene(sceneConfig);
    PlanetTerrainCollision terrain;PlanetTerrainCollisionConfig config;config.enabled=true;
    assert(terrain.publish(scene,source,0,1,config));
    const auto bareHandle=terrain.handle(0,0,0),other=terrain.handle(1,0,0);
    const auto count=scene.bodyCount();
    const auto direction=source->cellDir(source->gridCell(0,0,3,3));
    const auto origin=physics::physisB3(direction*110_fx);
    const auto delta=physics::physisB3(direction*Fixed::fromInt(-20));
    const auto bare=scene.raycast(origin,delta);assert(bare.body!=physics::kNoBody);
    PlanetSnowTerrainPublication publication;
    std::array<PlanetSnowCollisionTarget,1> targets{{{0,&scene,&terrain,config}}};
    bool exclusive=true,rendererReady=false;
    const auto proof=[&](){return exclusive;};
    auto render=[&](std::shared_ptr<const terraweave::PlanetSnowSurfaceSnapshot> candidate){
        assert(candidate==snow);return rendererReady;
    };
    assert(!publication.publish(snow,2,targets,proof,render)&&!publication.ready());
    assert(!scene.valid(bareHandle)&&scene.valid(other)&&scene.bodyCount()==count);
    const auto raised=scene.raycast(origin,delta);assert(raised.body!=physics::kNoBody&&raised.fraction<bare.fraction);
    const auto changed=terrain.handle(0,0,0);
    rendererReady=true;
    assert(publication.publish(snow,2,targets,proof,render)&&publication.ready());
    assert(publication.snapshot()==snow&&terrain.handle(0,0,0)==changed);
    assert(!publication.publish(snow,1,targets,proof,render)&&!publication.ready());
    auto melt=[](const World&,const PlanetSnowSite& site,uint64_t tick,PlanetSnowWeather& weather){
        weather.key=site.key;weather.climateTick=tick;weather.temperature=80_fx;return true;
    };
    assert(advancePlanetSnowpack(world,*source,1,melt));
    auto dry=terraweave::freezePlanetSnowSurface(world,source,snow);
    assert(dry&&dry->geometry==source);
    // Previous snow body is still mandatory when all snow disappears.
    assert(!publication.publish(dry,3,{},proof,[](auto){return true;}));
    assert(publication.publish(dry,3,targets,proof,[&](auto candidate){return candidate==dry;}));
    const auto cleared=scene.raycast(origin,delta);
    assert(cleared.body!=physics::kNoBody&&std::abs(cleared.fraction-bare.fraction)<1e-5f);
    assert(source->corners==original&&scene.bodyCount()==count&&scene.valid(other));
    assert(terrain.reset(scene)&&scene.bodyCount()==0);
    std::puts("Planet snow collision publication: PASS");
}
