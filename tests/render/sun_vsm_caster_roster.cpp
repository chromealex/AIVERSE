#include "engine/render/SunShadowCasterPages.h"
#include "engine/render/SunShadowRigidPose.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>

using namespace aiverse::render;
namespace {
SunVsmCasterDraw record(uint64_t instance,float x,bool stationary=true,uint64_t revision=1){
    SunVsmCasterDraw d;
    d.vertex={1};d.index={2};d.indexCount=6;d.geometryRevision=revision;
    d.materialRevision=1;d.instance=instance;d.staticCaster=stationary;
    AIVERSE_TEST_CHECK(sunVsmSetCasterTransform(d,mat4::translate({x,0,0}),
                                             {0,0,0},{.4f,1,.4f}));
    return d;
}
void rigidPoseBounds(){
    Model m;
    m.nodes.resize(2);m.nodes[0].mesh=0;m.nodes[1].mesh=0;
    m.meshes.resize(1);m.meshes[0].primitives.resize(1);
    auto& prim=m.meshes[0].primitives[0];
    prim.indexCount=3;prim.boundsMin={-1,0,-1};prim.boundsMax={1,2,1};
    std::vector<mat4> pose{mat4{},mat4::translate({5,0,0})};
    SunVsmWorldBounds actual;
    const SunVsmWorldBounds motion{{-10,-10,-10},{10,10,10}};
    AIVERSE_TEST_CHECK(sunVsmRigidPoseBounds(m,mat4{},pose,actual)&&
        sunVsmPoseInsideEnvelope(actual,motion)&&actual.hi.x>=6);
    pose[1]=mat4::translate({8,0,0});
    AIVERSE_TEST_CHECK(sunVsmRigidPoseBounds(m,mat4{},pose,actual)&&
        sunVsmPoseInsideEnvelope(actual,motion)&&actual.hi.x>=9);
    pose[1]=mat4::translate({11,0,0});
    AIVERSE_TEST_CHECK(sunVsmRigidPoseBounds(m,mat4{},pose,actual)&&
        !sunVsmPoseInsideEnvelope(actual,motion));
    AIVERSE_TEST_CHECK(!sunVsmRigidPoseBounds(m,mat4{},std::span<const mat4>(pose.data(),1),actual));
    prim.morphTargets=1;
    AIVERSE_TEST_CHECK(!sunVsmRigidPoseBounds(m,mat4{},pose,actual));
    prim.morphTargets=0;m.nodes[0].skin=0;
    AIVERSE_TEST_CHECK(!sunVsmRigidPoseBounds(m,mat4{},pose,actual));
}
void streamedCoverage(){
    const SunVsmWorldBounds envelope{{-100,-100,-100},{100,100,100}};
    SunVsmProjectionTracker tracker;
    AIVERSE_TEST_CHECK(tracker.update({0,1,0},envelope,1));
    const auto p=tracker.projection();
    const auto frame=p.frameAt({0,0,0});
    SunVsmCasterRoster roster;
    const SunVsmWorldBounds missing{{-.1f,0,-.1f},{.1f,20,.1f}};
    roster.begin();
    AIVERSE_TEST_CHECK(roster.exclude(missing)&&roster.seal(p,envelope,true));
    AIVERSE_TEST_CHECK(roster.stats().excludedSources==1);
    const auto blocked=frame.pageAt(0,0,0);
    const auto pending=frame.pageAt(-.2,-.2,0);
    const auto clean=frame.pageAt(10,10,0);
    AIVERSE_TEST_CHECK(blocked.valid()&&pending.valid()&&clean.valid()&&blocked!=pending);
    for(int level=0;level<kSunVsmLevels;++level)
        AIVERSE_TEST_CHECK(sunVsmPageExcluded(frame.pageAt(0,0,level),roster.excludedLightBounds()));
    SunVsmPageCache cache;
    AIVERSE_TEST_CHECK(cache.initialize(4)&&cache.setFrame(frame));
    const std::array<SunVsmRequest,3> requests{{{blocked,3},{pending,2},{clean,1}}};
    std::vector<SunVsmJob> jobs;
    cache.plan(requests,3,jobs);
    AIVERSE_TEST_CHECK(jobs.size()==3&&cache.finish(jobs[0],true)&&cache.finish(jobs[2],true));
    AIVERSE_TEST_CHECK(cache.setExcludedBounds(roster.excludedLightBounds()));
    AIVERSE_TEST_CHECK(!cache.resolve(blocked).valid()&&cache.resolve(clean).valid());
    AIVERSE_TEST_CHECK(!cache.finish(jobs[1],true)); // late write cannot reappear
    cache.plan(requests,3,jobs);
    AIVERSE_TEST_CHECK(jobs.empty()&&cache.planStats().excluded==2);
    AIVERSE_TEST_CHECK(cache.setExcludedBounds({}));
    cache.plan(requests,3,jobs);
    AIVERSE_TEST_CHECK(jobs.size()==2&&cache.resolve(clean).valid());
    roster.begin();
    AIVERSE_TEST_CHECK(roster.exclude({{101,0,0},{102,1,1}})&&!roster.seal(p,envelope,true));
    roster.begin();
    for(size_t i=0;i<kSunVsmMaxExcludedBounds;++i)AIVERSE_TEST_CHECK(roster.exclude(missing));
    AIVERSE_TEST_CHECK(!roster.exclude(missing)&&!roster.seal(p,envelope,true));
}
void run(){
    rigidPoseBounds();
    streamedCoverage();
    AIVERSE_TEST_CHECK(sunVsmSplitStaticBudget(32,false,0,9,false,true)==16);
    AIVERSE_TEST_CHECK(sunVsmSplitStaticBudget(32,true,0,9,false,true)==8);
    AIVERSE_TEST_CHECK(sunVsmSplitStaticBudget(32,true,9,0,true,false)==24);
    AIVERSE_TEST_CHECK(sunVsmSplitStaticBudget(32,true,9,9,false,false)==16);
    AIVERSE_TEST_CHECK(sunVsmSplitStaticBudget(32,true,0,0,false,false)==16);
    AIVERSE_TEST_CHECK(sunVsmSplitStaticBudget(0,true,9,0,true,false)==0);
    for(size_t jobs=0;jobs<=32;++jobs)
        AIVERSE_TEST_CHECK(jobs+sunVsmRemainingPageBudget(32,jobs)==32);
    AIVERSE_TEST_CHECK(sunVsmRemainingPageBudget(32,99)==0);
    const SunVsmWorldBounds envelope{{-100,-100,-100},{100,100,100}};
    SunVsmProjectionTracker tracker;
    AIVERSE_TEST_CHECK(tracker.update({0,1,0},envelope,1));
    const auto p=tracker.projection();
    const auto a=record(1,0),b=record(2,10,false),c=record(3,-10);
    SunVsmCasterRoster roster;
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(b)&&roster.add(c));
    AIVERSE_TEST_CHECK(roster.seal(p,envelope,true)&&roster.stats().fullInvalidation);
    AIVERSE_TEST_CHECK(roster.stats().staticCasters==2&&roster.stats().dynamicCasters==1);
    roster.accept(p.spaceRevision);
    // Reordering and camera pan are not changes to sun-space geometry.
    roster.begin();AIVERSE_TEST_CHECK(roster.add(c)&&roster.add(a)&&roster.add(b));
    AIVERSE_TEST_CHECK(roster.seal(p,envelope,true)&&!roster.stats().fullInvalidation);
    AIVERSE_TEST_CHECK(roster.stats().unchanged==3&&roster.changes().empty());
    roster.accept(p.spaceRevision);
    const auto moved=record(2,20,false);
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(moved));
    AIVERSE_TEST_CHECK(roster.seal(p,envelope,true)&&!roster.stats().fullInvalidation);
    AIVERSE_TEST_CHECK(roster.stats().removed==2&&roster.stats().added==1&&
                       roster.stats().unchanged==1&&roster.changes().size()==3);
    const auto oldPoint=p.project({10.2f,.5f,.2f}),newPoint=p.project({20.2f,.5f,.2f});
    const auto frame=p.frameAt({0,0,0});
    const auto oldPage=frame.pageAt(oldPoint.x,oldPoint.y,0),newPage=frame.pageAt(newPoint.x,newPoint.y,0);
    bool oldDirty=false,newDirty=false;
    for(const auto& d:roster.changes()){oldDirty|=d.oldBounds.touches(oldPage);newDirty|=d.newBounds.touches(newPage);}
    AIVERSE_TEST_CHECK(oldDirty&&newDirty);
    roster.accept(p.spaceRevision);
    // A replacement may reuse both handle IDs and Model-local revisions.
    // Its owner generation is independent of the global light/world epoch.
    auto replaced=moved;replaced.sourceGeneration=73;
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(replaced)&&roster.seal(p,envelope,true));
    AIVERSE_TEST_CHECK(!roster.stats().fullInvalidation&&roster.stats().unchanged==1&&
        roster.staticChanges().empty()&&roster.dynamicChanges().size()==2);
    roster.accept(p.spaceRevision);
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(moved)&&roster.seal(p,envelope,true));
    roster.accept(p.spaceRevision);
    // Same buffer IDs, changed revision: never accept stale depth.
    roster.begin();AIVERSE_TEST_CHECK(roster.add(record(1,0,true,2))&&roster.add(moved));
    AIVERSE_TEST_CHECK(roster.seal(p,envelope,true)&&roster.changes().size()==2);
    roster.accept(p.spaceRevision);
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a));
    roster.refuse(SunVsmCasterRefusal::UnsupportedMaterial);
    AIVERSE_TEST_CHECK(!roster.seal(p,envelope,true));
    // Recovery must invalidate every old page, not reuse the incomplete view.
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a));
    AIVERSE_TEST_CHECK(roster.seal(p,envelope,true)&&roster.stats().fullInvalidation);
    roster.accept(p.spaceRevision);
    roster.begin();AIVERSE_TEST_CHECK(roster.add(record(5,101)));
    AIVERSE_TEST_CHECK(!roster.seal(p,envelope,true)&&roster.stats().refusal==SunVsmCasterRefusal::Bounds);
    // Exact repeated anonymous draws are a multiset; one removal dirties once.
    roster.begin();auto anonymous=record(0,1);
    AIVERSE_TEST_CHECK(roster.add(anonymous)&&roster.add(anonymous)&&roster.seal(p,envelope,true));
    roster.accept(p.spaceRevision);
    roster.begin();AIVERSE_TEST_CHECK(roster.add(anonymous)&&roster.seal(p,envelope,true));
    AIVERSE_TEST_CHECK(roster.stats().removed==1&&roster.stats().unchanged==1&&roster.changes().size()==1);
    roster.accept(p.spaceRevision);
    // Alpha identity is exact by value, independent of temporary PSO handles.
    auto mask=record(9,2);mask.layout=SunVsmCasterLayout::Model;
    mask.alphaEpoch=1;mask.alphaBase={3};mask.alphaPipeline={4};
    mask.alphaU2[3]=1;mask.alphaU2[12]=.5f;
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(mask)&&roster.seal(p,envelope,true));
    roster.accept(p.spaceRevision);
    auto checkEdit=[&](SunVsmCasterDraw next){
        roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(next)&&roster.seal(p,envelope,true));
        AIVERSE_TEST_CHECK(!roster.stats().fullInvalidation&&roster.stats().unchanged==1&&
                           roster.stats().removed==1&&roster.stats().added==1&&roster.changes().size()==2);
        roster.accept(p.spaceRevision);mask=next;
    };
    auto changed=mask;changed.alphaU2[12]=.75f;checkEdit(changed); // live cutoff
    changed=mask;changed.alphaU2[16]=.25f;checkEdit(changed); // live UV offset
    changed=mask;changed.alphaBase={5};checkEdit(changed); // texture replacement
    changed=mask;changed.alphaCoverage={6};checkEdit(changed); // R8 route
    changed=mask;++changed.alphaEpoch;checkEdit(changed); // in-place content/sampler
    changed=mask;changed.alphaPipeline={7};
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(changed)&&roster.seal(p,envelope,true));
    AIVERSE_TEST_CHECK(roster.stats().unchanged==2&&roster.changes().empty());
    roster.accept(p.spaceRevision);
    changed.alphaEpoch=0;
    roster.begin();AIVERSE_TEST_CHECK(!roster.add(changed)&&!roster.seal(p,envelope,true));
    // Domain-local changes, reclassification and overflow are independent.
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(b)&&roster.seal(p,envelope,true));
    AIVERSE_TEST_CHECK(roster.stats().staticFullInvalidation&&roster.stats().dynamicFullInvalidation);
    roster.accept(p.spaceRevision);
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(moved)&&roster.seal(p,envelope,true));
    AIVERSE_TEST_CHECK(roster.staticChanges().empty()&&roster.dynamicChanges().size()==2&&
                       !roster.stats().staticFullInvalidation&&!roster.stats().dynamicFullInvalidation);
    roster.accept(p.spaceRevision);
    auto promoted=moved;promoted.staticCaster=true;
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(promoted)&&roster.seal(p,envelope,true));
    AIVERSE_TEST_CHECK(roster.staticChanges().size()==1&&roster.dynamicChanges().size()==1);
    roster.accept(p.spaceRevision);
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(promoted));
    for(size_t i=0;i<kSunVsmMaxCasterChanges+1;++i)AIVERSE_TEST_CHECK(roster.add(record(i+10,2,false)));
    AIVERSE_TEST_CHECK(roster.seal(p,envelope,true)&&roster.stats().fullInvalidation&&
        roster.stats().dynamicFullInvalidation&&!roster.stats().staticFullInvalidation&&roster.staticChanges().empty());
    roster.accept(p.spaceRevision);
    roster.begin();AIVERSE_TEST_CHECK(roster.add(a)&&roster.add(promoted)&&roster.seal(p,envelope,true));
    AIVERSE_TEST_CHECK(roster.stats().dynamicFullInvalidation&&!roster.stats().staticFullInvalidation&&roster.staticChanges().empty());
    roster.accept(p.spaceRevision);
    // Bounded local invalidation; a mass edit becomes a full refresh.
    roster.begin();for(size_t i=0;i<kSunVsmMaxCasterChanges+1;++i)AIVERSE_TEST_CHECK(roster.add(record(i+10,2)));
    AIVERSE_TEST_CHECK(roster.seal(p,envelope,true)&&roster.stats().fullInvalidation&&roster.changes().empty());
    roster.accept(p.spaceRevision);
    roster.begin();AIVERSE_TEST_CHECK(!roster.seal(p,envelope,false));
}
}
int main(){
    try{run();}
    catch(const std::exception& e){std::fprintf(stderr,"Sun VSM caster roster: %s\n",e.what());return 1;}
    std::puts("Sun VSM exact caster roster, old/new invalidation and coverage refusal OK");return 0;
}
