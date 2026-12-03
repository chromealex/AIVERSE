#include "engine/render/MacroSurface.h"
#include "engine/render/MacroComposite.h"
#include "engine/render/MacroTemporalReceivers.h"
#include "engine/gfx/GpuIcbReceiverOwners.h"
#include "engine/gfx/GpuIcbMacroContract.h"
#include "engine/bake/Half.h"
#include "../AlwaysCheck.h"
#include <cmath>
#include <limits>
#include <vector>

using namespace aiverse::render;
using namespace aiverse::render::macro;

static Patch patch(uint64_t id,uint32_t side,float depth){
    Patch p;p.surfaceId=id;p.sideCells=side;p.origin={0,0,-depth};return p;
}
static bool near(float a,float b,float e=1e-6f){return std::abs(a-b)<=e;}
static void checkScene(const ScenePlan& plan,const ViewConfig& view){
    AIVERSE_TEST_CHECK(plan.virtualGrains==plan.explicitGrains+plan.aggregateGrains+plan.culledGrains);
    AIVERSE_TEST_CHECK(plan.visitedNodes<=view.maxVisitedNodes);
    AIVERSE_TEST_CHECK(plan.regions.size()<=view.maxRegions);
    AIVERSE_TEST_CHECK(plan.explicitGrains<=view.maxExplicitGrains);
    uint64_t e=0,a=0,c=0;uint32_t visits=0;
    for(const auto& p:plan.patches){
        AIVERSE_TEST_CHECK(uint64_t(p.firstRegion)+p.regionCount<=plan.regions.size());
        if(p.route!=PatchRoute::Planned)
            AIVERSE_TEST_CHECK(p.regionCount==0&&p.visitedNodes==0&&p.explicitGrains==0&&p.culledGrains==0);
        e+=p.explicitGrains;a+=p.aggregateGrains;c+=p.culledGrains;visits+=p.visitedNodes;
    }
    AIVERSE_TEST_CHECK(e==plan.explicitGrains&&a==plan.aggregateGrains&&c==plan.culledGrains&&visits==plan.visitedNodes);
}
static void testTemporalStamp(){
    TemporalStamp empty,one,two,reverse,changed;
    TemporalMemberHash a,b,c;
    a.add(42);a.addFloat(1.f);b.add(17);b.addFloat(-0.f);
    c.add(42);c.addFloat(1.001f);
    AIVERSE_TEST_CHECK(permitTemporalHistory(empty,empty));
    one.append(a,true);
    AIVERSE_TEST_CHECK(!permitTemporalHistory(empty,one)&&!permitTemporalHistory(one,empty));
    AIVERSE_TEST_CHECK(permitTemporalHistory(one,one));
    two.append(a,true);two.append(b,false);
    reverse.append(b,false);reverse.append(a,true);
    AIVERSE_TEST_CHECK(permitTemporalHistory(two,reverse));
    AIVERSE_TEST_CHECK(!permitTemporalHistory(one,two));
    changed.append(c,true);changed.append(b,false);
    AIVERSE_TEST_CHECK(!permitTemporalHistory(two,changed));
    TemporalStamp route;route.append(a,false);
    AIVERSE_TEST_CHECK(!permitTemporalHistory(one,route));
    TemporalStamp doubled;doubled.append(a,true);doubled.append(a,true);
    AIVERSE_TEST_CHECK(!permitTemporalHistory(one,doubled));
    auto uncertain=one;uncertain.uncertain=true;
    AIVERSE_TEST_CHECK(!permitTemporalHistory(uncertain,uncertain)&&!permitTemporalHistory(uncertain,one));
    TemporalMemberHash invalid;invalid.addFloat(std::numeric_limits<float>::quiet_NaN());
    TemporalStamp invalidFrame;invalidFrame.append(invalid,true);
    AIVERSE_TEST_CHECK(invalidFrame.uncertain&&!permitTemporalHistory(invalidFrame,invalidFrame));
    // Distinct per-view histories are passed by value, no global owner.
    auto otherView=one;AIVERSE_TEST_CHECK(permitTemporalHistory(otherView,one));
    TemporalStamp graph;graph.append(a,true,false,true);
    AIVERSE_TEST_CHECK(graph.involved()&&graph.surfaceGraphMembers==1&&!graph.uncertain);
    AIVERSE_TEST_CHECK(!permitTemporalHistory(graph,graph)&&!permitTemporalHistory(one,graph)&&!permitTemporalHistory(graph,one));
    RigidTemporalFrame graphRigid{graph,mat4::identity(),true};
    AIVERSE_TEST_CHECK(!validRigidTemporalFrame(graphRigid));
}
static void testRigidMacroMotion(){
    TemporalMemberHash a;a.add(71);
    RigidTemporalFrame previous,current;
    previous.identity.append(a,true);current.identity=previous.identity;
    previous.world=mat4::translate({-.001f,.002f,.003f})*mat4::rotateY(.31f);
    current.world=mat4::translate({.002f,-.004f,.005f})*mat4::rotateY(-.17f);
    previous.certified=current.certified=true;
    const mat4 camera=mat4::translate({.1f,-.2f,.3f});
    mat4 mapped;
    AIVERSE_TEST_CHECK(rigidMacroPreviousProjection(previous,current,camera,mapped));
    // Include displaced Z; a base-plane velocity is not the same when rotating.
    const float4 local{.013f,-.007f,.00037f,1.f};
    const auto exact=camera*(previous.world*local);
    const auto actual=mapped*(current.world*local);
    AIVERSE_TEST_CHECK(near(actual.x,exact.x)&&near(actual.y,exact.y)&&near(actual.z,exact.z)&&near(actual.w,exact.w));
    auto invalid=current;invalid.world=mat4::scale({1,2,1});
    AIVERSE_TEST_CHECK(!rigidMacroPreviousProjection(previous,invalid,camera,mapped));
    invalid=current;invalid.world=mat4::scale({-1,1,1});
    AIVERSE_TEST_CHECK(!rigidMacroPreviousProjection(previous,invalid,camera,mapped));
    invalid=current;invalid.world.at(0,1)=.3f;
    AIVERSE_TEST_CHECK(!rigidMacroPreviousProjection(previous,invalid,camera,mapped));
    invalid=current;invalid.world.at(3,0)=.1f;
    AIVERSE_TEST_CHECK(!rigidMacroPreviousProjection(previous,invalid,camera,mapped));
    invalid=current;invalid.world.at(0,3)=std::numeric_limits<float>::quiet_NaN();
    AIVERSE_TEST_CHECK(!rigidMacroPreviousProjection(previous,invalid,camera,mapped));
    invalid=current;invalid.certified=false;
    AIVERSE_TEST_CHECK(!rigidMacroPreviousProjection(previous,invalid,camera,mapped));
    invalid=current;invalid.identity.uncertain=true;
    AIVERSE_TEST_CHECK(!rigidMacroPreviousProjection(previous,invalid,camera,mapped));
    invalid=current;invalid.identity.append(a,true);
    AIVERSE_TEST_CHECK(!rigidMacroPreviousProjection(previous,invalid,camera,mapped));
    invalid=current;invalid.identity={};invalid.identity.append(a,false);
    AIVERSE_TEST_CHECK(!rigidMacroPreviousProjection(previous,invalid,camera,mapped));
    AIVERSE_TEST_CHECK(!rigidMacroPreviousProjection(previous,previous,camera,mapped));
}
static void testTemporalReceivers(){
    using namespace aiverse::gfx;
    AIVERSE_TEST_CHECK(gpuIcbMacroShaderMode("ordinary shader")==0);
    for(uint8_t mode=1;mode<=4;++mode){
        const auto define=gpuIcbMacroModeDefine(mode);
        AIVERSE_TEST_CHECK(gpuIcbMacroShaderMode("prefix\n"+define+"fragment")==mode);
        AIVERSE_TEST_CHECK(gpuIcbMacroUniformBytes(mode)==(mode==1?48u:112u));
        AIVERSE_TEST_CHECK(gpuIcbMacroUsesHeight(mode)==(mode>=3));
        AIVERSE_TEST_CHECK(gpuIcbMacroShaderMode(define+define)==invalidGpuIcbMacroMode);
    }
    AIVERSE_TEST_CHECK(gpuIcbMacroModeDefine(0).empty()&&gpuIcbMacroModeDefine(5).empty());
    AIVERSE_TEST_CHECK(gpuIcbMacroShaderMode("#define AIVERSE_MACRO_GPU_ICB_MODE 0\n")==invalidGpuIcbMacroMode);
    AIVERSE_TEST_CHECK(gpuIcbMacroShaderMode("#define AIVERSE_MACRO_GPU_ICB_MODE 5\n")==invalidGpuIcbMacroMode);
    AIVERSE_TEST_CHECK(gpuIcbMacroShaderMode("#define AIVERSE_MACRO_GPU_ICB_MODE 1")==invalidGpuIcbMacroMode);
    AIVERSE_TEST_CHECK(gpuIcbMacroShaderMode("#define AIVERSE_MACRO_GPU_ICB_MODE 11\n")==invalidGpuIcbMacroMode);
    // CPU-authored GPU ICB instance owner lane: arbitrary command order,
    // exact 144-byte stride, unique bounded integral owner.
    std::array<float,32u*36u> instances{};
    for(uint32_t n=0;n<32;++n)instances[n*36u+34u]=float(32u-n);
    const auto mask=[&](uint32_t count,size_t bytes){
        return aiverse::gfx::compactIcbReceiverOwnerMask(instances.data(),bytes,count);
    };
    AIVERSE_TEST_CHECK(mask(32,sizeof(instances))==UINT32_MAX);
    AIVERSE_TEST_CHECK(mask(2,2*36*sizeof(float))==0xc0000000u);
    AIVERSE_TEST_CHECK(!mask(0,0)&&!mask(33,sizeof(instances))&&!mask(2,sizeof(instances)));
    AIVERSE_TEST_CHECK(!aiverse::gfx::compactIcbReceiverOwnerMask(nullptr,sizeof(instances),32));
    instances[34]=31.f;AIVERSE_TEST_CHECK(!mask(32,sizeof(instances)));
    instances[34]=0.f;AIVERSE_TEST_CHECK(!mask(32,sizeof(instances)));
    instances[34]=33.f;AIVERSE_TEST_CHECK(!mask(32,sizeof(instances)));
    instances[34]=1.5f;AIVERSE_TEST_CHECK(!mask(32,sizeof(instances)));
    instances[34]=std::numeric_limits<float>::quiet_NaN();AIVERSE_TEST_CHECK(!mask(32,sizeof(instances)));
    instances[34]=32.f;AIVERSE_TEST_CHECK(mask(32,sizeof(instances))==UINT32_MAX);
    AIVERSE_TEST_CHECK(temporalReceiverBudget(1920,1080,1)&&!temporalReceiverBudget(3840,2160,1));
    AIVERSE_TEST_CHECK(!temporalReceiverBudget(1920,1080,32)&&!temporalReceiverBudget(0,1,1));
    TemporalReceiverSource a,b;
    a.key={71,1,0,0,0,0,6};a.revision=123;a.owner=1;a.mode=4;
    b=a;b.key.entity=72;b.owner=0x10002u;b.mode=0;
    const std::array<TemporalReceiverSource,2> now{a,b};
    AIVERSE_TEST_CHECK(validTemporalReceiverTable(now));
    auto duplicate=now;duplicate[1].key=a.key;AIVERSE_TEST_CHECK(!validTemporalReceiverTable(duplicate));
    duplicate=now;duplicate[1].owner=a.owner;AIVERSE_TEST_CHECK(!validTemporalReceiverTable(duplicate));
    AIVERSE_TEST_CHECK(decodeTemporalReceiver({.3f,1,0,2},.3f,now)==&now[0]);
    AIVERSE_TEST_CHECK(decodeTemporalReceiver({.4f,2,1,1},.4f,now)==&now[1]);
    AIVERSE_TEST_CHECK(!decodeTemporalReceiver({.4f,2,1,2},.4f,now));
    AIVERSE_TEST_CHECK(!decodeTemporalReceiver({.3f,1.5f,0,2},.3f,now));
    AIVERSE_TEST_CHECK(!decodeTemporalReceiver({.3f,1,0,2},.4f,now));
    AIVERSE_TEST_CHECK(!decodeTemporalReceiver({1,0,0,1},1.f,now));
    AIVERSE_TEST_CHECK(!decodeTemporalReceiver({.3f,1,0,2},std::numeric_limits<float>::quiet_NaN(),now));
    const float z1=std::nextafter(.3f,1.f),z2=std::nextafter(z1,1.f);
    AIVERSE_TEST_CHECK(temporalReceiverDepthMatch(.3f,z2)&&!temporalReceiverDepthMatch(.3f,std::nextafter(z2,1.f)));
    auto prior=now;prior[0].owner=9;prior[1].owner=1;
    prior[0].world=mat4::translate({.001f,0,0});
    AIVERSE_TEST_CHECK(matchPreviousTemporalReceiver(now[0],prior)==&prior[0]);
    auto changed=now[0];changed.revision++;
    AIVERSE_TEST_CHECK(!matchPreviousTemporalReceiver(changed,prior));
    mat4 mapped;
    AIVERSE_TEST_CHECK(temporalReceiverPreviousProjection(prior[0],now[0],mat4::identity(),mapped));
    const auto displaced=mapped*float4{.01f,0,.0004f,1};
    AIVERSE_TEST_CHECK(near(displaced.x,.011f)&&near(displaced.z,.0004f));
    AIVERSE_TEST_CHECK(!temporalReceiverPreviousProjection(prior[1],now[0],mat4::identity(),mapped));
    ReceiverMotionMappings rows{};
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(now,prior,mat4::identity(),rows)==2);
    AIVERSE_TEST_CHECK(rows[0].owners[0]==1.f&&rows[0].owners[2]==9.f);
    AIVERSE_TEST_CHECK(rows[1].owners[0]==2.f&&rows[1].owners[1]==1.f&&rows[1].owners[2]==1.f);
    auto edited=now;edited[0].revision++;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(edited,prior,mat4::identity(),rows)==1);
    AIVERSE_TEST_CHECK(rows[0].owners[0]==2.f&&rows[1].owners[0]==0.f);
    auto graph=now,graphPrior=prior;
    graph[0].mode=graphPrior[0].mode=3;
    graph[0].graphCurrentOnly=graphPrior[0].graphCurrentOnly=true;
    AIVERSE_TEST_CHECK(!validTemporalReceiverTable(graph));
    graph[0].historyEligible=graphPrior[0].historyEligible=false;
    AIVERSE_TEST_CHECK(validTemporalReceiverTable(graph)&&validTemporalReceiverTable(graphPrior));
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(graph,graphPrior,mat4::identity(),rows)==1);
    AIVERSE_TEST_CHECK(rows[0].owners[0]==2.f&&rows[1].owners[0]==0.f);
    auto baked=graph;baked[0].graphCurrentOnly=false;baked[0].historyEligible=true;
    AIVERSE_TEST_CHECK(!matchPreviousTemporalReceiver(baked[0],graphPrior));
    AIVERSE_TEST_CHECK(!matchPreviousTemporalReceiver(graph[0],baked));
    AIVERSE_TEST_CHECK(!temporalReceiverPreviousProjection(graphPrior[0],baked[0],mat4::identity(),mapped));
    // A separate exact graph generation + equal physical ray-grid proof
    // permits one labelled graph row while generic projection stays vetoed.
    SurfaceRayHistoryProof proof;proof.generation=std::make_shared<const uint8_t>(1);
    proof.vertex.id=1;proof.index.id=2;proof.geometryRevision=3;proof.materialRevision=4;
    proof.width=128;proof.height=64;proof.indexCount=6;proof.featureMetres=.002f;proof.orthographic=true;proof.ray={0,0,1};
    graph[0].graphHistory=proof;graphPrior[0].graphHistory=proof;graphPrior[0].world=graph[0].world;
    GraphReceiverMappingContext context{mat4::identity(),128,64};uint32_t graphRows=99;
    AIVERSE_TEST_CHECK(validTemporalReceiverTable(graph)&&validTemporalReceiverTable(graphPrior));
    AIVERSE_TEST_CHECK(!matchPreviousTemporalReceiver(graph[0],graphPrior));
    AIVERSE_TEST_CHECK(decodeTemporalReceiver({.3f,1,0,3},.3f,graph)==&graph[0]);
    AIVERSE_TEST_CHECK(!decodeTemporalReceiver({.3f,1,0,3},.3f,now));
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(graph,graphPrior,mat4::identity(),rows,&context,&graphRows)==2&&graphRows==1);
    AIVERSE_TEST_CHECK(rows[0].owners[0]==1.f&&rows[0].owners[2]==-9.f&&rows[0].previousProjection[3]==1.f);
    AIVERSE_TEST_CHECK(rows[0].previousProjection[0]==0.f&&rows[0].previousProjection[1]==0.f);
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(graph,graphPrior,mat4::identity(),rows,nullptr,&graphRows)==1&&graphRows==0);
    auto pan=graph;pan[0].graphHistory.projection.at(0,3)=2.f/128.f;
    pan[0].graphHistory.projection.at(1,3)=-4.f/64.f;context.projection=pan[0].graphHistory.projection;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(pan,graphPrior,mat4::identity(),rows,&context,&graphRows)==2&&graphRows==1);
    AIVERSE_TEST_CHECK(rows[0].previousProjection[0]==-1.f&&rows[0].previousProjection[1]==2.f);
    auto rejectGraph=[&](auto edited){
        context.projection=edited[0].graphHistory.projection;
        AIVERSE_TEST_CHECK(buildReceiverMotionMappings(edited,graphPrior,mat4::identity(),rows,&context,&graphRows)==1&&graphRows==0);
    };
    auto changedGraph=pan;changedGraph[0].graphHistory.projection.at(0,3)+=1.f/128.f;rejectGraph(changedGraph);
    changedGraph=pan;changedGraph[0].graphHistory.projection.at(0,0)*=2.f;rejectGraph(changedGraph);
    changedGraph=pan;changedGraph[0].graphHistory.projection.at(2,3)=.001f;rejectGraph(changedGraph);
    changedGraph=graph;changedGraph[0].world=mat4::translate({.001f,0,0});rejectGraph(changedGraph);
    changedGraph=graph;changedGraph[0].graphHistory.generation=std::make_shared<const uint8_t>(1);rejectGraph(changedGraph);
    changedGraph=graph;++changedGraph[0].graphHistory.materialRevision;rejectGraph(changedGraph);
    changedGraph=graph;++changedGraph[0].revision;rejectGraph(changedGraph);
    changedGraph=graph;++changedGraph[0].graphHistory.width;rejectGraph(changedGraph);
    changedGraph=graph;changedGraph[0].graphHistory.ray={0,1,0};rejectGraph(changedGraph);
    changedGraph=graph;++changedGraph[0].graphHistory.indexCount;AIVERSE_TEST_CHECK(!validTemporalReceiverTable(changedGraph));
    // Material-local integer shifts can originate from receiver motion,
    // camera motion, or their sum. The graph row and strict D32 remain
    // separate from the generic ordinary rigid receiver.
    auto translated=graph;translated[0].world=mat4::translate({2.f/128.f,-4.f/64.f,0});
    context.projection=translated[0].graphHistory.projection;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(translated,graphPrior,mat4::identity(),rows,&context,&graphRows)==2&&graphRows==1);
    AIVERSE_TEST_CHECK(rows[0].previousProjection[0]==-1.f&&rows[0].previousProjection[1]==2.f);
    AIVERSE_TEST_CHECK(!matchPreviousTemporalReceiver(translated[0],graphPrior));
    auto compensated=translated;
    compensated[0].graphHistory.projection.at(0,3)=-2.f/128.f;
    compensated[0].graphHistory.projection.at(1,3)=4.f/64.f;
    context.projection=compensated[0].graphHistory.projection;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(compensated,graphPrior,mat4::identity(),rows,&context,&graphRows)==2&&graphRows==1);
    AIVERSE_TEST_CHECK(rows[0].previousProjection[0]==0.f&&rows[0].previousProjection[1]==0.f);
    changedGraph=translated;changedGraph[0].world.at(2,3)=.001f;rejectGraph(changedGraph);
    changedGraph=translated;changedGraph[0].world.at(0,3)+=1.f/128.f;rejectGraph(changedGraph);
    changedGraph=translated;changedGraph[0].world=mat4::rotateY(.1f);rejectGraph(changedGraph);
    changedGraph=graph;changedGraph[0].world=mat4::translate({2.f,0,0});rejectGraph(changedGraph);
    changedGraph=graph;changedGraph[0].graphHistory.indexCount+=3;rejectGraph(changedGraph);
    auto perspective=proof;perspective.orthographic=false;
    auto perspectivePan=perspective;perspectivePan.projection.at(0,3)=2.f/128.f;float2 shift{};
    AIVERSE_TEST_CHECK(surfaceRayHistoryPixelShift(perspective,perspective,mat4::identity(),mat4::identity(),shift));
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPixelShift(perspective,perspectivePan,mat4::identity(),mat4::identity(),shift));
    // Synthetic perspective clip matrix with nonconstant W; an exact
    // common translation of eye/receiver and view leaves every local ray.
    perspective.projection.at(3,2)=-1.f;perspective.projection.at(3,3)=0.f;
    auto co=perspective;co.ray={.25f,-.5f,1.f};
    co.projection.at(0,3)=-.25f;co.projection.at(1,3)=.5f;
    const auto coWorld=mat4::translate({.25f,-.5f,0});
    AIVERSE_TEST_CHECK(surfaceRayHistoryPixelShift(perspective,co,mat4::identity(),coWorld,shift)&&shift.x==0.f&&shift.y==0.f);
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPixelShift(perspective,co,mat4::identity(),mat4::identity(),shift));
    co.ray.x+=.001f;
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPixelShift(perspective,co,mat4::identity(),coWorld,shift));
    co.ray.x=.25f;co.projection.at(2,3)=.000001f;
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPixelShift(perspective,co,mat4::identity(),coWorld,shift));
    // Separate opt-in, exact/ordinary priority and bounded row capacity.
    auto pointGraph=graph;pointGraph[0].graphHistory.projection.at(0,3)=1.f/128.f;
    context.projection=pointGraph[0].graphHistory.projection;context.pointHistory=true;
    uint32_t points=0;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(pointGraph,graphPrior,mat4::identity(),rows,&context,&graphRows,&points)==2&&graphRows==1&&points==1);
    AIVERSE_TEST_CHECK(rows[0].owners[0]==2.f&&rows[1].owners[0]==1.f&&rows[1].owners[2]==-9.f&&rows[1].owners[3]<0.f);
    AIVERSE_TEST_CHECK(rows[2].owners[0]==0.f&&rows[2].owners[2]==0.f&&rows[2].previousProjection[0]==1.f);
    context.projection=graph[0].graphHistory.projection;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(graph,graphPrior,mat4::identity(),rows,&context,&graphRows,&points)==2&&graphRows==1&&points==0);
    std::array<TemporalReceiverSource,32> crowded{},crowdedPrior{};
    for(uint32_t i=0;i<31;++i){
        crowded[i]=now[1];crowded[i].key.entity=100+i;crowded[i].owner=i+1;
        crowdedPrior[i]=crowded[i];
    }
    crowded[31]=pointGraph[0];crowded[31].owner=32;
    crowdedPrior[31]=graphPrior[0];crowdedPrior[31].owner=32;
    context.projection=pointGraph[0].graphHistory.projection;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(crowded,crowdedPrior,mat4::identity(),rows,&context,&graphRows,&points)==31&&graphRows==0&&points==0);
    mat4 pm,pi;float pointLimit=0;
    AIVERSE_TEST_CHECK(surfaceRayHistoryPointProjection(graphPrior[0].graphHistory,pointGraph[0].graphHistory,
        graphPrior[0].world,pointGraph[0].world,pm,pi,pointLimit));
    AIVERSE_TEST_CHECK(pointLimit>0.f&&pointLimit<=.002f/64.f);
    auto validPerspective=perspective;
    validPerspective.projection=mat4::perspective(1.f,1.f,.1f,10.f,true);
    auto movingPerspective=validPerspective;movingPerspective.ray={.001f,0,-.01f};
    movingPerspective.projection=validPerspective.projection*mat4::translate({-.001f,0,.01f});
    AIVERSE_TEST_CHECK(surfaceRayHistoryPointProjection(validPerspective,movingPerspective,mat4::identity(),mat4::identity(),pm,pi,pointLimit));
    // Real perspective camera translation changes native D32. The
    // previous depth must be projected from the reconstructed hit.
    mat4 currentInv;SurfaceRayPointCandidate pointCandidate;
    AIVERSE_TEST_CHECK(surfaceRayPointInverse(movingPerspective.projection,currentInv));
    const float2 centre{64.5f/128.f,32.5f/64.f};
    AIVERSE_TEST_CHECK(surfaceRayHistoryPointCandidate(currentInv,pm,centre,.9f,true,128,64,pointCandidate));
    AIVERSE_TEST_CHECK(pointCandidate.x==64&&pointCandidate.y==32&&std::abs(pointCandidate.expectedDepth-.9f)>1e-5f);
    // Tiny perspective motion must retain the rounded prior D32. Calculate
    // the same homogeneous projection independently in double precision.
    auto tinyMove=validPerspective;
    tinyMove.projection=validPerspective.projection*mat4::translate({-1e-7f,0.f,2e-7f});
    mat4 tinyInverse;
    AIVERSE_TEST_CHECK(surfaceRayPointInverse(tinyMove.projection,tinyInverse));
    for(unsigned i=1;i<200;++i){
        const float input=float(i)/200.f;
        const double clip[4]={double(centre.x)*2.-1.,double(centre.y)*2.-1.,input,1.};
        double world[4]{},priorClip[4]{};
        for(int r=0;r<4;++r)for(int c=0;c<4;++c)world[r]+=double(tinyInverse.at(r,c))*clip[c];
        for(int r=0;r<4;++r)for(int c=0;c<4;++c)priorClip[r]+=double(validPerspective.projection.at(r,c))*world[c];
        AIVERSE_TEST_CHECK(surfaceRayHistoryPointCandidate(tinyInverse,validPerspective.projection,centre,input,true,128,64,pointCandidate));
        AIVERSE_TEST_CHECK(pointCandidate.expectedDepth==float(priorClip[2]/priorClip[3]));
    }
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPointCandidate(currentInv,pm,centre,1.f,true,128,64,pointCandidate));
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPointCandidate(mat4::identity(),mat4::translate({3,0,0}),centre,.3f,true,128,64,pointCandidate));
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPointCandidate(mat4::identity(),mat4::identity(),{0,.5f},.3f,true,128,64,pointCandidate));
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPointCandidate(mat4::identity(),mat4::identity(),centre,.3f,true,0,64,pointCandidate));
    AIVERSE_TEST_CHECK(surfaceRayHistoryPointCandidate(mat4::identity(),mat4::identity(),centre,.3f,false,128,64,pointCandidate));
    AIVERSE_TEST_CHECK(pointCandidate.x==64&&pointCandidate.y==32&&near(pointCandidate.expectedDepth,.3f));
    auto singularPerspective=validPerspective;singularPerspective.projection.at(3,2)=0.f;
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPointProjection(validPerspective,singularPerspective,mat4::identity(),mat4::identity(),pm,pi,pointLimit));
    AIVERSE_TEST_CHECK(surfaceRayHistoryPointMatch(mat4::identity(),mat4::identity(),{.5f,.5f},{.500001f,.5f},.3f,.3f,true,.00003f));
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPointMatch(mat4::identity(),mat4::identity(),{.5f,.5f},{.5001f,.5f},.3f,.3f,true,.00003f));
    auto imprecise=mat4::scale({1,1,1000});
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPointMatch(imprecise,imprecise,{.5f,.5f},{.5f,.5f},.9f,.9f,true,.00003f));
    // A small reconstructed coordinate can hide cancellation in a wide
    // depth range. Never declare such a macro sample precise.
    for(bool zo:{false,true}){
        const auto wide=mat4::ortho(-.002f,.002f,-.002f,.002f,-200.f,1000.f,zo);
        mat4 wideInv;AIVERSE_TEST_CHECK(surfaceRayPointInverse(wide,wideInv));
        const auto clip=wide*float4{0,0,0,1};
        const float d=zo?clip.z:clip.z*.5f+.5f;
        float3 at{};float reserve=0;
        AIVERSE_TEST_CHECK(surfaceRayPointUnproject(wideInv,{.5f,.5f},d,zo,at,&reserve));
        AIVERSE_TEST_CHECK(length(at)<.0001f&&reserve>.00005f);
        AIVERSE_TEST_CHECK(!surfaceRayHistoryPointMatch(wideInv,wideInv,{.5f,.5f},{.5f,.5f},d,d,zo,.00005f));
        const auto narrow=mat4::perspective(.3f,1.f,.004f,.04f,zo);
        mat4 narrowInv;AIVERSE_TEST_CHECK(surfaceRayPointInverse(narrow,narrowInv));
        const auto q=narrow*float4{0,0,-.01f,1};
        const float nd=zo?q.z/q.w:q.z/q.w*.5f+.5f;
        AIVERSE_TEST_CHECK(surfaceRayHistoryPointMatch(narrowInv,narrowInv,{.5f,.5f},{.5f,.5f},nd,nd,zo,.000005f));
    }
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPointMatch(mat4::identity(),mat4::identity(),{.5f,.5f},{.5f,.5f},1.f,1.f,true,.00003f));
    // Native jitter is a distinct, exact phase-labelled raster grid.
    // The point route may match two phases, never the ordinary grid.
    auto jitterGraph=graph,jitterPrior=graphPrior;
    auto& jnow=jitterGraph[0].graphHistory;
    auto& jold=jitterPrior[0].graphHistory;
    jnow.nativeJitterGrid=jold.nativeJitterGrid=true;
    jnow.jitterUv={.125f/128.f,-.25f/64.f};
    jold.jitterUv={-.25f/128.f,.125f/64.f};
    jnow.projection.at(0,3)=2.f*jnow.jitterUv.x;jnow.projection.at(1,3)=2.f*jnow.jitterUv.y;
    jold.projection.at(0,3)=2.f*jold.jitterUv.x;jold.projection.at(1,3)=2.f*jold.jitterUv.y;
    AIVERSE_TEST_CHECK(validSurfaceRayNativeJitter(jnow.jitterUv,128,64)&&validTemporalReceiverTable(jitterGraph));
    AIVERSE_TEST_CHECK(!validSurfaceRayNativeJitter({},128,64));
    AIVERSE_TEST_CHECK(!validSurfaceRayNativeJitter({.5f/128.f,0},128,64));
    AIVERSE_TEST_CHECK(!validSurfaceRayNativeJitter({0,-.5f/64.f},128,64));
    AIVERSE_TEST_CHECK(!validSurfaceRayNativeJitter(jnow.jitterUv,0,64));
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPixelShift(jold,jnow,jitterPrior[0].world,jitterGraph[0].world,shift));
    AIVERSE_TEST_CHECK(decodeTemporalReceiver({.3f,1,0,4},.3f,jitterGraph)==&jitterGraph[0]);
    AIVERSE_TEST_CHECK(!decodeTemporalReceiver({.3f,1,0,3},.3f,jitterGraph));
    AIVERSE_TEST_CHECK(!decodeTemporalReceiver({.3f,1,0,4},.3f,graph));
    GraphReceiverMappingContext jitterContext{jnow.projection,128,64,true,true,jnow.jitterUv,jold.jitterUv};
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(jitterGraph,jitterPrior,jold.projection,rows,&jitterContext,
        &graphRows,&points)==2&&graphRows==1&&points==1);
    auto wrongPhase=jitterContext;wrongPhase.previousJitterUv.x=0.f;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(jitterGraph,jitterPrior,jold.projection,rows,&wrongPhase,
        &graphRows,&points)==1&&graphRows==0&&points==0);
    wrongPhase=jitterContext;wrongPhase.currentJitterUv.y=0.f;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(jitterGraph,jitterPrior,jold.projection,rows,&wrongPhase,
        &graphRows,&points)==1&&graphRows==0);
    auto disabled=jitterContext;disabled.pointHistory=false;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(jitterGraph,jitterPrior,jold.projection,rows,&disabled,
        &graphRows,&points)==1&&graphRows==0);
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(jitterGraph,graphPrior,mat4::identity(),rows,&jitterContext,
        &graphRows,&points)==1&&graphRows==0);
    AIVERSE_TEST_CHECK(!surfaceRayHistoryPointProjection(jold,proof,jitterPrior[0].world,graph[0].world,pm,pi,pointLimit));
    // Entire prior/current frame identity, not merely one mapped source.
    AIVERSE_TEST_CHECK(nativeGraphJitterFrameMatches(jitterGraph,jnow.projection,128,64,jnow.jitterUv));
    AIVERSE_TEST_CHECK(!nativeGraphJitterFrameMatches(jitterGraph,jnow.projection,128,64,jold.jitterUv));
    AIVERSE_TEST_CHECK(!nativeGraphJitterFrameMatches(jitterGraph,jnow.projection,64,64,jnow.jitterUv));
    AIVERSE_TEST_CHECK(!nativeGraphJitterFrameMatches(jitterGraph,mat4::identity(),128,64,jnow.jitterUv));
    AIVERSE_TEST_CHECK(!nativeGraphJitterFrameMatches(graph,jnow.projection,128,64,jnow.jitterUv));
    auto inconsistent=jitterGraph;
    inconsistent[1]=inconsistent[0];inconsistent[1].owner=2;inconsistent[1].key.entity=10001;
    inconsistent[1].graphHistory.jitterUv=jold.jitterUv;
    inconsistent[1].graphHistory.projection=jold.projection;
    AIVERSE_TEST_CHECK(!nativeGraphJitterFrameMatches(inconsistent,jnow.projection,128,64,jnow.jitterUv));
    for(unsigned i=0;i<128;++i)for(float phase:{-.498f,-.2f,0.f,.2f,.498f}){
        const float u=std::clamp((float(i)+.5f+phase)/128.f,.5f/128.f,127.5f/128.f);
        AIVERSE_TEST_CHECK(unsigned(std::floor(u*128.f))==i);
    }
    auto selected=now;selected[0].historyEligible=false;
    auto selectedPrior=prior;selectedPrior[0].historyEligible=false;
    AIVERSE_TEST_CHECK(validTemporalReceiverTable(selected));
    AIVERSE_TEST_CHECK(!matchPreviousTemporalReceiver(selected[0],prior));
    AIVERSE_TEST_CHECK(!matchPreviousTemporalReceiver(now[0],selectedPrior));
    AIVERSE_TEST_CHECK(!temporalReceiverPreviousProjection(prior[0],selected[0],mat4::identity(),mapped));
    AIVERSE_TEST_CHECK(!temporalReceiverPreviousProjection(selectedPrior[0],now[0],mat4::identity(),mapped));
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(selected,prior,mat4::identity(),rows)==1);
    AIVERSE_TEST_CHECK(rows[0].owners[0]==2.f&&rows[1].owners[0]==0.f);
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(now,selectedPrior,mat4::identity(),rows)==1);
    auto local=selected;local[0].key.frameLocal=true;
    AIVERSE_TEST_CHECK(validTemporalReceiverTable(local));
    AIVERSE_TEST_CHECK(decodeTemporalReceiver({.3f,1,0,2},.3f,local)==&local[0]);
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(local,local,mat4::identity(),rows)==1);
    local[0].historyEligible=true;AIVERSE_TEST_CHECK(!validTemporalReceiverTable(local));
    auto invalid=prior;invalid[1].owner=invalid[0].owner;
    AIVERSE_TEST_CHECK(buildReceiverMotionMappings(now,invalid,mat4::identity(),rows)==0);
    AIVERSE_TEST_CHECK(rows[0].owners[0]==0.f);
    AIVERSE_TEST_CHECK(temporalReceiverHistoryBudget(1920,1080,48));
    AIVERSE_TEST_CHECK(!temporalReceiverHistoryBudget(1920,1080,47));
    AIVERSE_TEST_CHECK(!validCompactReceiverTable(now)); // general raw high word is valid, compact path is bounded
    auto compact=now;compact[1].owner=32;
    AIVERSE_TEST_CHECK(validCompactReceiverTable(compact));
    float4 packed{},raw{};
    AIVERSE_TEST_CHECK(!packTemporalReceiverHistory({.3f,1,1,2},packed));
    AIVERSE_TEST_CHECK(!packTemporalReceiverHistory({.3f,33,0,2},packed));
    AIVERSE_TEST_CHECK(!packTemporalReceiverHistory({1.f,1,0,2},packed));
    AIVERSE_TEST_CHECK(!unpackTemporalReceiverHistory({},raw));
    AIVERSE_TEST_CHECK(!unpackTemporalReceiverHistory({2048,0,0,2},raw));
    AIVERSE_TEST_CHECK(!unpackTemporalReceiverHistory({0,0,0,65.5f},raw));
    for(float tag:{66.f,128.f,128.5f,161.f,192.f,192.5f,225.f})AIVERSE_TEST_CHECK(!unpackTemporalReceiverHistory({0,0,0,tag},raw));
    const auto roundtrip=[&](uint32_t bits,uint32_t owner,float route){
        const float depth=std::bit_cast<float>(bits);
        AIVERSE_TEST_CHECK(packTemporalReceiverHistory({depth,float(owner),0.f,route},packed));
        const auto half=[](float v){return aiverse::bake::halfToFloat(aiverse::bake::floatToHalf(v));};
        const float4 encoded{half(packed.x),half(packed.y),half(packed.z),half(packed.w)};
        AIVERSE_TEST_CHECK(unpackTemporalReceiverHistory(encoded,raw));
        AIVERSE_TEST_CHECK(std::bit_cast<uint32_t>(raw.x)==bits&&raw.y==float(owner)&&raw.z==0.f&&raw.w==route);
    };
    for(uint32_t bits:{0u,1u,0x007fffffu,0x00800000u,0x3e99999au,0x3f7fffffu})
        for(uint32_t id=1;id<=32;++id){roundtrip(bits,id,1.f);roundtrip(bits,id,2.f);roundtrip(bits,id,3.f);roundtrip(bits,id,4.f);}
    uint32_t rng=0x9a78be31u;
    for(uint32_t i=0;i<16384;++i){
        rng=rng*1664525u+1013904223u;
        roundtrip(rng%0x3f800000u,1u+i%32u,1.f+float(i&3u));
    }
    // Real completed-sample tokens, duplicate/stale rejection and recovery.
    ReceiverReplayGovernor governor;
    governor.observe(1,21.,16.,true);AIVERSE_TEST_CHECK(!governor.throttled);
    governor.observe(1,30.,16.,true);AIVERSE_TEST_CHECK(!governor.throttled);
    governor.observe(2,30.,16.,false);AIVERSE_TEST_CHECK(!governor.throttled);
    governor.observe(2,22.,16.,true);AIVERSE_TEST_CHECK(governor.throttled);
    governor.observe(3,10.,16.,true);governor.observe(4,10.,16.,true);
    governor.observe(5,14.,16.,true);AIVERSE_TEST_CHECK(governor.throttled);
    for(uint64_t token=6;token<9;++token)governor.observe(token,12.,16.,true);
    AIVERSE_TEST_CHECK(governor.throttled);
    governor.observe(9,12.,16.,true);AIVERSE_TEST_CHECK(!governor.throttled);
}
int main(){
    testTemporalStamp();
    testRigidMacroMotion();
    testTemporalReceivers();
    ViewConfig view;view.frustumCull=false;view.orthographic=true;view.pixelScale=30000;
    view.maxExplicitGrains=64;view.maxVisitedNodes=16;view.maxRegions=8;
    ScenePatch far{patch(10,8,2)},close{patch(20,8,.01f)},disabled{patch(30,8,1)};
    disabled.maxDetail=DetailLevel::Base;
    ScenePatch unavailable{patch(40,8,.001f)};unavailable.ready=false;
    std::vector<ScenePatch> patches{far,close,disabled,unavailable};
    ScenePlan plan;
    AIVERSE_TEST_CHECK(planScene(patches,view,plan));checkScene(plan,view);
    AIVERSE_TEST_CHECK(plan.patches[1].explicitGrains==64&&plan.patches[0].route==PatchRoute::BaseBudget);
    AIVERSE_TEST_CHECK(plan.patches[2].route==PatchRoute::BaseDisabled&&plan.patches[3].route==PatchRoute::BaseUnavailable);
    AIVERSE_TEST_CHECK(plan.virtualGrains==256&&plan.budgetLimited);
    std::swap(patches[0],patches[1]);
    AIVERSE_TEST_CHECK(planScene(patches,view,plan));checkScene(plan,view);
    AIVERSE_TEST_CHECK(plan.patches[0].explicitGrains==64&&plan.patches[1].explicitGrains==0);
    view.maxExplicitGrains=0;
    AIVERSE_TEST_CHECK(planScene(patches,view,plan));checkScene(plan,view);
    AIVERSE_TEST_CHECK(plan.regions.empty()&&plan.aggregateGrains==256);
    view.maxExplicitGrains=64;
    view.maxVisitedNodes=1;view.maxRegions=1;
    patches[0].maxDetail=DetailLevel::Macro1;
    AIVERSE_TEST_CHECK(planScene(patches,view,plan));checkScene(plan,view);
    AIVERSE_TEST_CHECK(plan.regions.size()==1&&plan.regions[0].detailLevel()==DetailLevel::Macro1);
    const auto oldVirtual=plan.virtualGrains;
    patches[0].patch.sideCells=3;
    AIVERSE_TEST_CHECK(!planScene(patches,view,plan)&&plan.virtualGrains==oldVirtual);
    patches[0].patch.sideCells=8;

    // Normal-derived cells describe a continuous analytical relief, not
    // randomized grains. The fixture uses a small periodic baked tile.
    MaterialProfile profile;profile.mode=MaterialMode::Normal;
    profile.tileMetresU=profile.tileMetresV=.04f;
    profile.maxDisplacementMetres=.002f;
    NormalHeightTile tile;tile.width=tile.height=4;
    tile.heights.resize(16);tile.normals.resize(16,{0,0,1});
    for(uint32_t y=0;y<4;++y)for(uint32_t x=0;x<4;++x)
        tile.heights[y*4+x]=(x==1||x==2)?.001f:-.001f;
    // Exact periodic bilinear ray oracle. Positive relief may advance depth;
    // negative relief and unresolved texels retain the base raster.
    ReliefRay ray;ray.u=.375;ray.v=.375;
    ReliefRayHit rh;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Hit);
    AIVERSE_TEST_CHECK(near(float(rh.rayMetres),.001f)&&rh.visitedCells==1&&rh.visibility==1);
    AIVERSE_TEST_CHECK(near(rh.geometricNormal.z,1)&&near(rh.geometricNormal.x,0));
    ray.u=-.625;ray.v=2.375;
    ReliefRayHit periodicHit;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,tile,ray,periodicHit)==ReliefRayStatus::Hit);
    AIVERSE_TEST_CHECK(periodicHit.rayMetres==rh.rayMetres&&periodicHit.u==rh.u&&periodicHit.v==rh.v);
    ray.u=.125;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Miss);
    ray.u=.3125;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Hit);
    AIVERSE_TEST_CHECK(near(float(rh.rayMetres),.0005f)&&near(rh.geometricNormal.x,-.2f/std::sqrt(1.04f)));
    ray.toward={.6f,0,.8f};
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Hit);
    AIVERSE_TEST_CHECK(near(float(rh.rayMetres),.0005f/(.8f-.6f*.2f)));
    ray.toward={-.6f,0,.8f};
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Hit);
    AIVERSE_TEST_CHECK(near(float(rh.rayMetres),.0005f/(.8f+.6f*.2f)));
    ray.toward={0,0,1};ray.u=.375;
    ray.footprintMetres=.005;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Hit);
    AIVERSE_TEST_CHECK(rh.visibility>0&&rh.visibility<1&&near(float(rh.rayMetres),.001f*rh.visibility));
    ray.footprintMetres=.02;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Miss);
    ray.footprintMetres=0;ray.maxRayMetres=double(tile.heights[1]);
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Miss);
    ray.maxRayMetres=1e6;
    auto capped=profile;capped.maxDetail=1;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(capped,tile,ray,rh)==ReliefRayStatus::Miss);
    auto longRay=profile;longRay.maxDisplacementMetres=.02f;
    ray.toward={.6f,0,.8f};ray.maxCells=1;
    rh.rayMetres=7;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(longRay,tile,ray,rh)==ReliefRayStatus::BudgetLimited&&rh.rayMetres==7);
    ray.maxCells=64;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(longRay,tile,ray,rh)==ReliefRayStatus::Hit);
    ray.toward={0,0,2};rh.rayMetres=7;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Invalid&&rh.rayMetres==7);
    ray.toward={0,0,1};
    auto invalidTile=tile;invalidTile.heights[5]=std::numeric_limits<float>::quiet_NaN();
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,invalidTile,ray,rh)==ReliefRayStatus::Invalid&&rh.rayMetres==7);

    // A flat positive patch has an exact grazing hit with the same
    // smoothly faded height used for its normal and composite anchors.
    auto flatTile=tile;flatTile.heights.assign(16,.001f);
    ReliefRay grazing;grazing.u=grazing.v=.375;
    grazing.toward={std::sqrt(.84f),0,.4f};
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,flatTile,grazing,rh)==ReliefRayStatus::Hit);
    AIVERSE_TEST_CHECK(near(rh.visibility,.5f)&&near(float(rh.rayMetres),.00125f));
    grazing.toward={std::sqrt(.96f),0,.2f};
    AIVERSE_TEST_CHECK(intersectContinuousRelief(profile,flatTile,grazing,rh)==ReliefRayStatus::Miss);
    // Stress the 64-cell DDA using a much denser chart and large authored
    // bound. Fade the entire field before solving rather than truncate hits.
    auto steep=profile;steep.tileMetresU=steep.tileMetresV=.001f;
    steep.maxDisplacementMetres=.01f;
    auto dense=flatTile;dense.width=dense.height=512;
    dense.heights.assign(512*512,.001f);dense.normals.resize(512*512,{0,0,1});
    grazing.toward={std::sqrt(.42f),-std::sqrt(.42f),.4f};
    AIVERSE_TEST_CHECK(intersectContinuousRelief(steep,dense,grazing,rh)==ReliefRayStatus::Hit);
    AIVERSE_TEST_CHECK(rh.visitedCells<=64&&rh.visibility>0&&rh.visibility<.5f);
    const double heightFade=boundedReliefHeightFade(1.,double(grazing.toward.x),double(grazing.toward.y),
        double(grazing.toward.z),.01,512000.,512000.);
    AIVERSE_TEST_CHECK(std::abs(rh.visibility-heightFade)<1e-6);
    // Nonzero bilinear mixed term: h(t)=.05+.1*(2*dir.x*t)^2.
    MaterialProfile quadratic=profile;
    quadratic.tileMetresU=quadratic.tileMetresV=1;quadratic.maxDisplacementMetres=.2f;
    NormalHeightTile qt;qt.width=qt.height=2;
    qt.heights={.05f,.05f,.05f,.15f};qt.normals.resize(4,{0,0,1});
    ReliefRay qr;qr.u=qr.v=.25;qr.toward={std::sqrt(.18f),std::sqrt(.18f),.8f};
    AIVERSE_TEST_CHECK(intersectContinuousRelief(quadratic,qt,qr,rh)==ReliefRayStatus::Hit);
    const double qa=.1*4*double(qr.toward.x)*qr.toward.y;
    const double expected=.1/(.8+std::sqrt(.64-4*qa*.05));
    AIVERSE_TEST_CHECK(std::abs(rh.rayMetres-expected)<1e-6);
    double root=0;
    AIVERSE_TEST_CHECK(relief_ray_detail::lastRoot(1,-1,.1875,0,1,1,root)&&std::abs(root-.75)<1e-12);
    AIVERSE_TEST_CHECK(relief_ray_detail::lastRoot(1,-1,.1875,0,1,.75,root)&&std::abs(root-.25)<1e-12);
    // Explicit height shares the same geometry oracle, with its source contract.
    quadratic.mode=MaterialMode::NormalHeight;quadratic.heightTex=0;qt.explicitHeight=true;
    AIVERSE_TEST_CHECK(intersectContinuousRelief(quadratic,qt,qr,rh)==ReliefRayStatus::Hit);
    // Combined surface: one positive ray winner with the grain centre
    // anchored to the same substrate, no sum of two independent hit depths.
    MaterialProfile cp;cp.mode=MaterialMode::Granular;
    cp.tileMetresU=cp.tileMetresV=.04f;
    cp.grain.cellMetres=.001f;cp.grain.minDiameter=cp.grain.maxDiameter=.0008f;
    cp.grain.minAspect=1;cp.grain.maxHeight=.0004f;cp.grain.seed=0x75ab82c4ULL;
    cp.maxDisplacementMetres=.002f;
    NormalHeightTile ct;ct.width=ct.height=4;
    ct.heights.assign(16,.0008f);ct.normals.resize(16,{0,0,1});
    const auto seed=appearanceSeed(cp.grain.seed,0);
    const auto grainCentre=[&](int32_t u,int32_t v){
        return float2{float(u)+.35f+.3f*analyticRandom(seed,u,v,1),
                      float(v)+.35f+.3f*analyticRandom(seed,u,v,2)};
    };
    const auto g0=grainCentre(-2,3);
    ReliefRay cr;
    cr.u=double(g0.x)*cp.grain.cellMetres/cp.tileMetresU;
    cr.v=double(g0.y)*cp.grain.cellMetres/cp.tileMetresV;
    cr.footprintMetres=1e-6;
    auto combined=intersectCompositeRelief(cp,ct,cr);
    AIVERSE_TEST_CHECK(combined.surface==CompositeSurface::Grain&&combined.substrateStatus==ReliefRayStatus::Hit);
    AIVERSE_TEST_CHECK(combined.grain.cellU==-2&&combined.grain.cellV==3);
    AIVERSE_TEST_CHECK(std::abs(combined.rayMetres-.0012)<1e-7);
    AIVERSE_TEST_CHECK(std::abs(combined.substrate.rayMetres-.0008)<1e-7);
    AIVERSE_TEST_CHECK(near(combined.grain.normal.z,1.f));
    ct.heights.assign(16,-.0002f);
    combined=intersectCompositeRelief(cp,ct,cr);
    AIVERSE_TEST_CHECK(combined.surface==CompositeSurface::Grain&&combined.substrateStatus==ReliefRayStatus::Miss);
    AIVERSE_TEST_CHECK(std::abs(combined.rayMetres-.0002)<1e-7);
    ct.heights.assign(16,.0019f);
    combined=intersectCompositeRelief(cp,ct,cr);
    AIVERSE_TEST_CHECK(combined.surface==CompositeSurface::Grain&&std::abs(combined.rayMetres-.002)<1e-7);
    ct.heights.assign(16,cp.maxDisplacementMetres);
    combined=intersectCompositeRelief(cp,ct,cr);
    AIVERSE_TEST_CHECK(combined.surface==CompositeSurface::Substrate);
    ct.heights.assign(16,0.f);
    combined=intersectCompositeRelief(cp,ct,cr);
    AnalyticSample flatGrain;flatGrain.lattice=g0;flatGrain.footprintCells=.001f;
    const auto flatHit=intersectAnalyticGrains(cp,flatGrain);
    AIVERSE_TEST_CHECK(combined.surface==CompositeSurface::Grain&&flatHit.hit&&
           combined.grain.cellU==flatHit.cellU&&combined.grain.cellV==flatHit.cellV);
    AIVERSE_TEST_CHECK(std::abs(combined.rayMetres-double(flatHit.rayCells)*cp.grain.cellMetres)<1e-7);

    // A tall substrate and oblique ray can hit grains beyond the former
    // 3x3 neighbourhood. The swept interval still finds the exact apex.
    cp.maxDisplacementMetres=.01f;ct.heights.assign(16,.006f);
    const auto farGrain=grainCentre(8,3);
    cr.toward={.6f,0,.8f};
    cr.u=(double(farGrain.x)*cp.grain.cellMetres-.6*.0064/.8)/cp.tileMetresU;
    cr.v=double(farGrain.y)*cp.grain.cellMetres/cp.tileMetresV;
    combined=intersectCompositeRelief(cp,ct,cr);
    AIVERSE_TEST_CHECK(combined.surface==CompositeSurface::Grain&&combined.grain.cellU==8&&combined.grain.cellV==3);
    AIVERSE_TEST_CHECK(std::abs(combined.rayMetres-.008)<1e-7&&!combined.grainBudgetLimited);
    // A conservative high bound may use the substrate's full eight-cell
    // travel. On a low plateau the dense grains must still protrude, and
    // an oblique ray must reach the same grain after its base is raised.
    {
        auto dense=cp;dense.grain.layoutVersion=10;dense.maxDisplacementMetres=.040f;
        auto plateau=ct;plateau.heights.assign(16,0.f);
        ReliefRay graze;graze.toward={.8f,0,.6f};graze.footprintMetres=1e-6;
        graze.v=.227;
        bool found=false;
        for(int i=0;i<64&&!found;++i){
            graze.u=.15+i*.0008;
            const auto low=intersectCompositeRelief(dense,plateau,graze);
            if(low.surface!=CompositeSurface::Grain||low.grain.visibility<.8f)continue;
            auto raised=plateau;
            for(size_t k=0;k<raised.heights.size();++k)raised.heights[k]=.011f+.003f*float(k%4);
            const auto site=analyticGrainSite(seed,low.grain.cellU,low.grain.cellV,10);
            const float2 siteUv{(low.grain.cellU+site.jitter.x)*dense.grain.cellMetres/dense.tileMetresU,
                                (low.grain.cellV+site.jitter.y)*dense.grain.cellMetres/dense.tileMetresV};
            ReliefSample landing;
            AIVERSE_TEST_CHECK(sampleNormalHeight(raised,siteUv,landing));
            const double siteLift=landing.heightMetres*boundedReliefHeightFade(1.,.8,0.,.6,
                double(dense.maxDisplacementMetres),100.,100.,double(dense.grain.cellMetres));
            auto shifted=graze;
            shifted.u-=siteLift*.8/.6/dense.tileMetresU;
            const auto high=intersectCompositeRelief(dense,raised,shifted);
            AIVERSE_TEST_CHECK(high.surface==CompositeSurface::Grain&&!high.grainBudgetLimited);
            AIVERSE_TEST_CHECK(high.grain.cellU==low.grain.cellU&&high.grain.cellV==low.grain.cellV);
            AIVERSE_TEST_CHECK(std::abs(high.rayMetres-low.rayMetres-siteLift/.6)<2e-7);
            AIVERSE_TEST_CHECK(low.grain.cellU-int(std::floor(shifted.u*dense.tileMetresU/dense.grain.cellMetres))>1);
            found=true;
        }
        AIVERSE_TEST_CHECK(found);
    }
    auto noGrains=cp;noGrains.density=0;
    AIVERSE_TEST_CHECK(intersectCompositeRelief(noGrains,ct,cr).surface==CompositeSurface::Substrate);
    auto macro2=cp;macro2.maxDetail=2;
    AIVERSE_TEST_CHECK(intersectCompositeRelief(macro2,ct,cr).surface==CompositeSurface::Substrate);
    cp.maxDisplacementMetres=.2f;
    combined=intersectCompositeRelief(cp,ct,cr);
    // The previously over-budget grain sweep now has a complete substrate
    // and bounded grain query over the same reduced height field.
    AIVERSE_TEST_CHECK(combined.substrateStatus==ReliefRayStatus::Hit&&!combined.grainBudgetLimited);
    const double expectedFade=boundedReliefHeightFade(1.,double(cr.toward.x),double(cr.toward.y),
        double(cr.toward.z),double(cp.maxDisplacementMetres),100.,100.,double(cp.grain.cellMetres));
    AIVERSE_TEST_CHECK(std::abs(combined.substrate.visibility-expectedFade)<1e-6);
    AIVERSE_TEST_CHECK(combined.rayMetres>=combined.substrate.rayMetres);
    cr.u=.124;cr.v=.375;cr.maxCells=1;
    combined=intersectCompositeRelief(cp,ct,cr);
    AIVERSE_TEST_CHECK(combined.surface==CompositeSurface::Base&&combined.substrateStatus==ReliefRayStatus::BudgetLimited);
    cr.maxCells=64;cr.footprintMetres=-1;
    AIVERSE_TEST_CHECK(intersectCompositeRelief(cp,ct,cr).substrateStatus==ReliefRayStatus::Invalid);

    // At a footprint larger than the fine height texel but smaller than
    // a grain, the substrate is fully faded. The authored cap is large,
    // yet only the visible grain radius should contribute to the sweep.
    NormalHeightTile fineTile;
    fineTile.width=512;fineTile.height=2;
    fineTile.heights.assign(1024,.006f);fineTile.normals.resize(1024,{0,0,1});
    ReliefRay filtered;
    filtered.toward={.6f,0,.8f};
    filtered.u=(double(g0.x)*cp.grain.cellMetres-.6*.0004/.8)/cp.tileMetresU;
    filtered.v=double(g0.y)*cp.grain.cellMetres/cp.tileMetresV;
    filtered.footprintMetres=.00009;
    const auto visibleGrain=intersectCompositeRelief(cp,fineTile,filtered);
    AIVERSE_TEST_CHECK(visibleGrain.substrateStatus==ReliefRayStatus::Miss&&!visibleGrain.grainBudgetLimited);
    AIVERSE_TEST_CHECK(visibleGrain.surface==CompositeSurface::Grain&&visibleGrain.grain.cellU==-2&&visibleGrain.grain.cellV==3);
    AIVERSE_TEST_CHECK(std::abs(visibleGrain.rayMetres-.0005)<1e-7);

    GrainCandidateWindow win;
    AIVERSE_TEST_CHECK(compositeGrainWindow({.2f,.7f},{-3.1f,2.4f},win));
    AIVERSE_TEST_CHECK(win.minU==-4&&win.maxU==0&&win.minV==0&&win.maxV==3);
    AIVERSE_TEST_CHECK(!compositeGrainWindow({.5f,.5f},{64,64},win));
    Patch p=patch(55,4,0);
    AIVERSE_TEST_CHECK(configureReliefPatch(profile,tile,p));
    AIVERSE_TEST_CHECK(near(p.profile.cellMetres,.01f));
    SurfaceUv mapping;mapping.uPerU=mapping.vPerV=25.0;
    AIVERSE_TEST_CHECK(validateSurfaceUv(profile,mapping));
    SurfaceBudget budget;
    Region left{0,0,2,Representation::Analytic},right{2,0,2,Representation::Analytic};
    std::vector<ReliefCell> a,b;
    AIVERSE_TEST_CHECK(buildReliefCells(p,profile,tile,mapping,left,budget,a));
    AIVERSE_TEST_CHECK(buildReliefCells(p,profile,tile,mapping,right,budget,b));
    AIVERSE_TEST_CHECK(a.size()==4&&b.size()==4);
    for(uint32_t y=0;y<2;++y){
        const auto& l=a[y*2+1];const auto& r=b[y*2];
        AIVERSE_TEST_CHECK(l.u+1==r.u&&l.v==r.v);
        AIVERSE_TEST_CHECK(near(l.heights[1],r.heights[0]));
        AIVERSE_TEST_CHECK(near(l.heights[3],r.heights[2]));
    }
    Patch sub=p;sub.firstCellU+=2;sub.sideCells=2;sub.origin=p.origin+p.axisU*(2*p.profile.cellMetres);
    SurfaceUv subUv=mapping;subUv.originU=.5;
    std::vector<ReliefCell> subCells;
    AIVERSE_TEST_CHECK(buildReliefCells(sub,profile,tile,subUv,left,budget,subCells));
    for(size_t i=0;i<b.size();++i){
        for(uint32_t corner=0;corner<4;++corner){
            const auto& x=b[i];const auto& y=subCells[i];
            const auto position=[&](const Patch& patch,const ReliefCell& cell){
                return surfaceToWorld(patch,{float(cell.u+(corner&1))*patch.profile.cellMetres,
                    cell.heights[corner],float(cell.v+(corner>>1))*patch.profile.cellMetres});
            };
            const auto wx=position(p,x),wy=position(sub,y);
            AIVERSE_TEST_CHECK(near(wx.x,wy.x)&&near(wx.y,wy.y)&&near(wx.z,wy.z));
        }
    }
    SurfaceUv skew=mapping;skew.uPerV=1.0;
    AIVERSE_TEST_CHECK(!validateSurfaceUv(profile,skew));
    AIVERSE_TEST_CHECK(!buildReliefCells(p,profile,tile,skew,left,budget,a)&&a.size()==4);
    budget.maxReliefCells=3;
    AIVERSE_TEST_CHECK(!buildReliefCells(p,profile,tile,mapping,left,budget,a)&&a.size()==4);
    budget.maxReliefCells=65536;
    Region bad{1,0,2,Representation::Analytic};
    AIVERSE_TEST_CHECK(!buildReliefCells(p,profile,tile,mapping,bad,budget,a));
    SurfaceUv mirrored=mapping;mirrored.uPerU=-25;
    AIVERSE_TEST_CHECK(validateSurfaceUv(profile,mirrored));
    AIVERSE_TEST_CHECK(buildReliefCells(p,profile,tile,mirrored,left,budget,a));
    Region points{0,0,2,Representation::Point};
    AIVERSE_TEST_CHECK(buildReliefCells(p,profile,tile,mapping,points,budget,a));

    profile.mode=MaterialMode::Granular;
    Patch grains=patch(77,8,0);
    AIVERSE_TEST_CHECK(configureGranularPatch(profile,grains));
    Region all{0,0,8,Representation::Point};
    std::vector<SurfaceGrain> first,second;
    AIVERSE_TEST_CHECK(buildGranularRegion(grains,profile,tile,mapping,all,budget,first)&&first.size()==64);
    AIVERSE_TEST_CHECK(buildGranularRegion(grains,profile,tile,mapping,all,budget,second)&&second.size()==first.size());
    for(size_t i=0;i<first.size();++i){
        AIVERSE_TEST_CHECK(first[i].grain.hash==second[i].grain.hash);
        AIVERSE_TEST_CHECK(first[i].grain.localCentre.y==second[i].grain.localCentre.y);
        AIVERSE_TEST_CHECK(first[i].uv.x>=0&&first[i].uv.x<=1);
    }
    budget.maxGrainCandidates=63;
    AIVERSE_TEST_CHECK(!buildGranularRegion(grains,profile,tile,mapping,all,budget,second)&&second.size()==64);
    budget.maxGrainCandidates=64;profile.density=0;
    AIVERSE_TEST_CHECK(buildGranularRegion(grains,profile,tile,mapping,all,budget,second)&&second.empty());
    return 0;
}
