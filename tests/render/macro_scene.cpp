#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/MacroSurface.h"
#include "engine/render/MacroReliefRay.h"
#include <cassert>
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
    assert(plan.virtualGrains==plan.explicitGrains+plan.aggregateGrains+plan.culledGrains);
    assert(plan.visitedNodes<=view.maxVisitedNodes);
    assert(plan.regions.size()<=view.maxRegions);
    assert(plan.explicitGrains<=view.maxExplicitGrains);
    uint64_t e=0,a=0,c=0;uint32_t visits=0;
    for(const auto& p:plan.patches){
        assert(uint64_t(p.firstRegion)+p.regionCount<=plan.regions.size());
        if(p.route!=PatchRoute::Planned)
            assert(p.regionCount==0&&p.visitedNodes==0&&p.explicitGrains==0&&p.culledGrains==0);
        e+=p.explicitGrains;a+=p.aggregateGrains;c+=p.culledGrains;visits+=p.visitedNodes;
    }
    assert(e==plan.explicitGrains&&a==plan.aggregateGrains&&c==plan.culledGrains&&visits==plan.visitedNodes);
}
int main(){
    ViewConfig view;view.frustumCull=false;view.orthographic=true;view.pixelScale=30000;
    view.maxExplicitGrains=64;view.maxVisitedNodes=16;view.maxRegions=8;
    ScenePatch far{patch(10,8,2)},close{patch(20,8,.01f)},disabled{patch(30,8,1)};
    disabled.maxDetail=DetailLevel::Base;
    ScenePatch unavailable{patch(40,8,.001f)};unavailable.ready=false;
    std::vector<ScenePatch> patches{far,close,disabled,unavailable};
    ScenePlan plan;
    assert(planScene(patches,view,plan));checkScene(plan,view);
    assert(plan.patches[1].explicitGrains==64&&plan.patches[0].route==PatchRoute::BaseBudget);
    assert(plan.patches[2].route==PatchRoute::BaseDisabled&&plan.patches[3].route==PatchRoute::BaseUnavailable);
    assert(plan.virtualGrains==256&&plan.budgetLimited);
    std::swap(patches[0],patches[1]);
    assert(planScene(patches,view,plan));checkScene(plan,view);
    assert(plan.patches[0].explicitGrains==64&&plan.patches[1].explicitGrains==0);
    view.maxExplicitGrains=0;
    assert(planScene(patches,view,plan));checkScene(plan,view);
    assert(plan.regions.empty()&&plan.aggregateGrains==256);
    view.maxExplicitGrains=64;
    view.maxVisitedNodes=1;view.maxRegions=1;
    patches[0].maxDetail=DetailLevel::Macro1;
    assert(planScene(patches,view,plan));checkScene(plan,view);
    assert(plan.regions.size()==1&&plan.regions[0].detailLevel()==DetailLevel::Macro1);
    const auto oldVirtual=plan.virtualGrains;
    patches[0].patch.sideCells=3;
    assert(!planScene(patches,view,plan)&&plan.virtualGrains==oldVirtual);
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
    assert(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Hit);
    assert(near(float(rh.rayMetres),.001f)&&rh.visitedCells==1&&rh.visibility==1);
    assert(near(rh.geometricNormal.z,1)&&near(rh.geometricNormal.x,0));
    ray.u=-.625;ray.v=2.375;
    ReliefRayHit periodicHit;
    assert(intersectContinuousRelief(profile,tile,ray,periodicHit)==ReliefRayStatus::Hit);
    assert(periodicHit.rayMetres==rh.rayMetres&&periodicHit.u==rh.u&&periodicHit.v==rh.v);
    ray.u=.125;
    assert(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Miss);
    ray.u=.3125;
    assert(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Hit);
    assert(near(float(rh.rayMetres),.0005f)&&near(rh.geometricNormal.x,-.2f/std::sqrt(1.04f)));
    ray.toward={.6f,0,.8f};
    assert(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Hit);
    assert(near(float(rh.rayMetres),.0005f/(.8f-.6f*.2f)));
    ray.toward={-.6f,0,.8f};
    assert(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Hit);
    assert(near(float(rh.rayMetres),.0005f/(.8f+.6f*.2f)));
    ray.toward={0,0,1};ray.u=.375;
    ray.footprintMetres=.005;
    assert(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Hit);
    assert(rh.visibility>0&&rh.visibility<1&&near(float(rh.rayMetres),.001f*rh.visibility));
    ray.footprintMetres=.02;
    assert(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Miss);
    ray.footprintMetres=0;ray.maxRayMetres=double(tile.heights[1]);
    assert(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Miss);
    ray.maxRayMetres=1e6;
    auto capped=profile;capped.maxDetail=1;
    assert(intersectContinuousRelief(capped,tile,ray,rh)==ReliefRayStatus::Miss);
    auto longRay=profile;longRay.maxDisplacementMetres=.02f;
    ray.toward={.6f,0,.8f};ray.maxCells=1;
    rh.rayMetres=7;
    assert(intersectContinuousRelief(longRay,tile,ray,rh)==ReliefRayStatus::BudgetLimited&&rh.rayMetres==7);
    ray.maxCells=64;
    assert(intersectContinuousRelief(longRay,tile,ray,rh)==ReliefRayStatus::Hit);
    ray.toward={0,0,2};rh.rayMetres=7;
    assert(intersectContinuousRelief(profile,tile,ray,rh)==ReliefRayStatus::Invalid&&rh.rayMetres==7);
    ray.toward={0,0,1};
    auto invalidTile=tile;invalidTile.heights[5]=std::numeric_limits<float>::quiet_NaN();
    assert(intersectContinuousRelief(profile,invalidTile,ray,rh)==ReliefRayStatus::Invalid&&rh.rayMetres==7);

    // Nonzero bilinear mixed term: h(t)=.05+.1*(2*dir.x*t)^2.
    MaterialProfile quadratic=profile;
    quadratic.tileMetresU=quadratic.tileMetresV=1;quadratic.maxDisplacementMetres=.2f;
    NormalHeightTile qt;qt.width=qt.height=2;
    qt.heights={.05f,.05f,.05f,.15f};qt.normals.resize(4,{0,0,1});
    ReliefRay qr;qr.u=qr.v=.25;qr.toward={std::sqrt(.18f),std::sqrt(.18f),.8f};
    assert(intersectContinuousRelief(quadratic,qt,qr,rh)==ReliefRayStatus::Hit);
    const double qa=.1*4*double(qr.toward.x)*qr.toward.y;
    const double expected=.1/(.8+std::sqrt(.64-4*qa*.05));
    assert(std::abs(rh.rayMetres-expected)<1e-6);
    double root=0;
    assert(relief_ray_detail::lastRoot(1,-1,.1875,0,1,1,root)&&std::abs(root-.75)<1e-12);
    assert(relief_ray_detail::lastRoot(1,-1,.1875,0,1,.75,root)&&std::abs(root-.25)<1e-12);
    // Explicit height shares the same geometry oracle, with its source contract.
    quadratic.mode=MaterialMode::NormalHeight;quadratic.heightTex=0;qt.explicitHeight=true;
    assert(intersectContinuousRelief(quadratic,qt,qr,rh)==ReliefRayStatus::Hit);
    Patch p=patch(55,4,0);
    assert(configureReliefPatch(profile,tile,p));
    assert(near(p.profile.cellMetres,.01f));
    SurfaceUv mapping;mapping.uPerU=mapping.vPerV=25.0;
    assert(validateSurfaceUv(profile,mapping));
    SurfaceBudget budget;
    Region left{0,0,2,Representation::Analytic},right{2,0,2,Representation::Analytic};
    std::vector<ReliefCell> a,b;
    assert(buildReliefCells(p,profile,tile,mapping,left,budget,a));
    assert(buildReliefCells(p,profile,tile,mapping,right,budget,b));
    assert(a.size()==4&&b.size()==4);
    for(uint32_t y=0;y<2;++y){
        const auto& l=a[y*2+1];const auto& r=b[y*2];
        assert(l.u+1==r.u&&l.v==r.v);
        assert(near(l.heights[1],r.heights[0]));
        assert(near(l.heights[3],r.heights[2]));
    }
    Patch sub=p;sub.firstCellU+=2;sub.sideCells=2;sub.origin=p.origin+p.axisU*(2*p.profile.cellMetres);
    SurfaceUv subUv=mapping;subUv.originU=.5;
    std::vector<ReliefCell> subCells;
    assert(buildReliefCells(sub,profile,tile,subUv,left,budget,subCells));
    for(size_t i=0;i<b.size();++i){
        for(uint32_t corner=0;corner<4;++corner){
            const auto& x=b[i];const auto& y=subCells[i];
            const auto position=[&](const Patch& patch,const ReliefCell& cell){
                return surfaceToWorld(patch,{float(cell.u+(corner&1))*patch.profile.cellMetres,
                    cell.heights[corner],float(cell.v+(corner>>1))*patch.profile.cellMetres});
            };
            const auto wx=position(p,x),wy=position(sub,y);
            assert(near(wx.x,wy.x)&&near(wx.y,wy.y)&&near(wx.z,wy.z));
        }
    }
    SurfaceUv skew=mapping;skew.uPerV=1.0;
    assert(!validateSurfaceUv(profile,skew));
    assert(!buildReliefCells(p,profile,tile,skew,left,budget,a)&&a.size()==4);
    budget.maxReliefCells=3;
    assert(!buildReliefCells(p,profile,tile,mapping,left,budget,a)&&a.size()==4);
    budget.maxReliefCells=65536;
    Region bad{1,0,2,Representation::Analytic};
    assert(!buildReliefCells(p,profile,tile,mapping,bad,budget,a));
    SurfaceUv mirrored=mapping;mirrored.uPerU=-25;
    assert(validateSurfaceUv(profile,mirrored));
    assert(buildReliefCells(p,profile,tile,mirrored,left,budget,a));
    Region points{0,0,2,Representation::Point};
    assert(buildReliefCells(p,profile,tile,mapping,points,budget,a));

    profile.mode=MaterialMode::Granular;
    Patch grains=patch(77,8,0);
    assert(configureGranularPatch(profile,grains));
    Region all{0,0,8,Representation::Point};
    std::vector<SurfaceGrain> first,second;
    assert(buildGranularRegion(grains,profile,tile,mapping,all,budget,first)&&first.size()==64);
    assert(buildGranularRegion(grains,profile,tile,mapping,all,budget,second)&&second.size()==first.size());
    for(size_t i=0;i<first.size();++i){
        assert(first[i].grain.hash==second[i].grain.hash);
        assert(first[i].grain.localCentre.y==second[i].grain.localCentre.y);
        assert(first[i].uv.x>=0&&first[i].uv.x<=1);
    }
    budget.maxGrainCandidates=63;
    assert(!buildGranularRegion(grains,profile,tile,mapping,all,budget,second)&&second.size()==64);
    budget.maxGrainCandidates=64;profile.density=0;
    assert(buildGranularRegion(grains,profile,tile,mapping,all,budget,second)&&second.empty());
    return 0;
}
