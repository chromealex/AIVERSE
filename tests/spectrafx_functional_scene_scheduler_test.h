#pragma once
#include "engine/fx/SpectraFunctionalSceneScheduler.h"
#include "examples/spectrafx/functional_fire.h"
#include <set>
namespace aiverse::spectra::functional::tests {
template<class Check> void sceneSchedulerContracts(Check check){
    SceneFunctionalScheduler scheduler;
    SceneFunctionalAsset fire;fire.definition=examples::fireNetwork();fire.level=2.5f;fire.filtered=true;
    check(scheduler.registerAsset("fire",fire)&&scheduler.hasAsset("fire"));
    check(!scheduler.registerAsset("fire",fire));
    auto invalid=fire;invalid.level=4;check(!scheduler.registerAsset("invalid",invalid));
    SceneFunctionalAsset light;Part part;part.duration=5;part.period=5;part.strength={1,1,1,.5f};part.density=1;part.emission={1,1,1};
    part.radius={.2f,.2f,.2f};light.definition.parts[light.definition.count++]=part;light.priority=3;
    check(scheduler.registerAsset("light",light));
    std::vector<SceneFunctionalSource> rows{{"a","light",1,{0,0,0},1},{"b","light",1,{.4f,0,0},1}};
    check(scheduler.synchronize(rows)&&scheduler.size()==2);
    render::mat4 vp;ScreenQualityPolicy policy;SceneFunctionalPlan a,b;
    check(sceneFunctionalCoverage({-.5f,-.5f,-1},{.5f,.5f,1},vp)==1);
    check(sceneFunctionalCoverage({0,-.5f,-1},{2,.5f,1},vp)==.5f);
    check(sceneFunctionalCoverage({2,2,-1},{3,3,1},vp)==0);
    check(scheduler.plan(vp,{0,0,-1},800,600,policy,64,2,a)&&a.count==2&&a.seconds[0]==0&&a.seconds[1]==0);
    scheduler.advance(.1f);scheduler.advance(.1f);
    rows[0].anchor.x=.1f;check(scheduler.synchronize(rows));
    check(scheduler.plan(vp,{0,0,-1},800,600,policy,64,2,a)&&a.count==2);
    for(size_t i=0;i<a.count;++i){check(std::abs(a.seconds[i]-.2f)<1e-6f);if(a.identities[i]=="a")check(a.definitions[i].origin.x==.1f);}
    check(scheduler.plan(vp,{0,0,-1},800,600,policy,64,2,b)&&b.identities==a.identities&&b.seconds==a.seconds);
    rows[0].revision=2;check(scheduler.synchronize(rows)&&scheduler.plan(vp,{0,0,-1},800,600,policy,64,2,a));
    for(size_t i=0;i<a.count;++i)check(a.identities[i]=="a"?a.seconds[i]==0:std::abs(a.seconds[i]-.2f)<1e-6f);
    rows.erase(rows.begin());check(scheduler.synchronize(rows)&&scheduler.plan(vp,{0,0,-1},800,600,policy,64,2,a)&&a.count==1&&a.identities[0]=="b");
    rows.push_back(rows[0]);check(!scheduler.synchronize(rows)&&scheduler.size()==0);
    rows.clear();rows.push_back({"bad","missing",0,{},1});check(!scheduler.synchronize(rows)&&scheduler.size()==0);
    SceneFunctionalAsset heavy=light;heavy.definition.count=64;for(auto& p:heavy.definition.parts)p=part;
    heavy.definition.maskCount=16;heavy.priority=100;check(scheduler.registerAsset("heavy",heavy));
    rows.clear();for(int i=0;i<5;++i)rows.push_back({std::to_string(i),"heavy",1,{.1f*i,0,0},1});
    check(scheduler.synchronize(rows)&&scheduler.plan(vp,{0,0,-1},800,600,policy,64,2,a));
    check(a.count==2&&a.stats.parts==128&&a.stats.masks==32&&a.stats.deferred==3);
    auto ss=a.sources();BatchPacket packet;check(compileBatch(ss.data(),a.count,packet)&&packet.partCount==a.stats.parts&&packet.maskCount==a.stats.masks);
    SceneFunctionalAsset maskHeavy=light;maskHeavy.definition.maskCount=16;maskHeavy.priority=100;
    check(scheduler.registerAsset("masks",maskHeavy));rows.clear();for(int i=0;i<5;++i)rows.push_back({std::to_string(i),"masks",1,{.1f*i,0,0},1});
    check(scheduler.synchronize(rows)&&scheduler.plan(vp,{0,0,-1},800,600,policy,64,2,a)&&a.count==4&&a.stats.masks==64&&a.stats.deferred==1);
    scheduler.clear();check(scheduler.hasAsset("fire"));
    rows.clear();for(unsigned i=0;i<4096;++i)rows.push_back({std::to_string(i),"fire",1,{float(i%64)*4,0,float(i/64)*4},.75f});
    check(scheduler.synchronize(rows)&&scheduler.size()==4096);
    for(int i=0;i<21;++i)scheduler.advance(.1f);
    policy=ScreenQualityPolicy::mobile();policy.continuous=true;
    vp.at(0,0)=.10f;vp.at(1,1)=.2f;
    // Map X/Z into the orthographic screen; different cameras see disjoint regions.
    vp.at(1,1)=0;vp.at(1,2)=.1f;vp.at(2,2)=0;vp.at(2,1)=.1f;
    const auto camera=[&](float x,float z){auto m=vp;m.at(0,3)=-x*.1f;m.at(1,3)=-z*.1f;return m;};
    check(scheduler.plan(camera(8,8),{8,12,8},1280,720,policy,128,8,a));
    check(a.stats.tracked==4096&&a.stats.candidates==4096&&a.count==8&&a.stats.deferred==4088&&a.stats.worldCells>1&&a.stats.visibleCells<a.stats.worldCells);
    check(a.primarySteps<=64&&a.shadowSteps<=2&&a.stats.parts<=128&&a.stats.masks<=64);
    ss=a.sources();check(compileBatch(ss.data(),a.count,packet)&&packet.count==a.count&&packet.partCount==a.stats.parts);
    check(scheduler.plan(camera(240,240),{240,12,240},1280,720,policy,128,8,b)&&b.count==8);
    std::set<std::string> seen;for(size_t i=0;i<a.count;++i)seen.insert(a.identities[i]);
    for(size_t i=0;i<b.count;++i){check(!seen.count(b.identities[i]));check(std::abs(b.seconds[i]-2.1f)<1e-5f);check(b.levels[i]<=fire.level);}
    std::reverse(rows.begin(),rows.end());check(scheduler.synchronize(rows));SceneFunctionalPlan reordered;
    check(scheduler.plan(camera(8,8),{8,12,8},1280,720,policy,128,8,reordered)&&reordered.identities==a.identities&&reordered.seconds==a.seconds);
    // Deferred sources are not reset: removal of all other sources exposes one at original age.
    rows.erase(std::remove_if(rows.begin(),rows.end(),[](const auto& r){return r.identity!="4095";}),rows.end());
    check(scheduler.synchronize(rows)&&scheduler.plan(camera(252,252),{252,12,252},1280,720,policy,128,8,a)&&a.count==1&&std::abs(a.seconds[0]-2.1f)<1e-5f);
    scheduler.unregisterAsset("fire");check(!scheduler.hasAsset("fire")&&scheduler.size()==0);
    rows.resize(SceneFunctionalScheduler::maxSources+1);check(!scheduler.synchronize(rows)&&scheduler.size()==0);
    check(!scheduler.plan(vp,{},0,720,policy,128,8,a));
}
}
