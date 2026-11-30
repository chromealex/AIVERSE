#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/Macro.h"
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

using namespace aiverse::render;
using namespace aiverse::render::macro;

// Canonical numbering increases towards finer microgeometry.
static_assert(referenceDetailLevel(Representation::Aggregate)==DetailLevel::Base);
static_assert(referenceDetailLevel(Representation::Point)==DetailLevel::Macro1);
static_assert(referenceDetailLevel(Representation::Surfel)==DetailLevel::Macro2);
static_assert(referenceDetailLevel(Representation::Analytic)==DetailLevel::Macro3);
static_assert(detailLevelName(DetailLevel::Macro1)=="macro1");
static_assert(detailLevelName(DetailLevel::Macro2)=="macro2");
static_assert(detailLevelName(DetailLevel::Macro3)=="macro3");
static_assert(detailLevelName(DetailLevel::Base)=="base");

static Patch patch(uint32_t side) {
    Patch p;
    p.surfaceId=171;
    p.profile.seed=935;
    p.firstCellU=-12345;
    p.firstCellV=56789;
    p.sideCells=side;
    return p;
}
static ViewConfig view(float scale) {
    ViewConfig v;
    v.orthographic=true;
    v.frustumCull=false;
    v.pixelScale=scale;
    return v;
}
static void coverage(const ViewPlan& p, uint32_t side) {
    assert(p.virtualGrains==uint64_t(side)*side);
    assert(p.virtualGrains==p.explicitGrains+p.aggregateGrains+p.culledGrains);
    std::vector<uint8_t> seen(size_t(side)*side);
    uint64_t explicitCount=0, aggregateCount=0;
    for(const auto& r:p.regions) {
        assert(r.side && !(r.side&(r.side-1)));
        assert(r.u+r.side<=side && r.v+r.side<=side);
        assert(r.u%r.side==0 && r.v%r.side==0);
        for(uint32_t v=r.v;v<r.v+r.side;++v)
            for(uint32_t u=r.u;u<r.u+r.side;++u)
                assert(++seen[size_t(v)*side+u]==1);
        if(r.representation==Representation::Aggregate) aggregateCount+=r.grainCount();
        else explicitCount+=r.grainCount();
    }
    assert(explicitCount==p.explicitGrains && aggregateCount==p.aggregateGrains);
    uint64_t covered=0;
    for(auto count:seen) covered+=count;
    assert(covered+p.culledGrains==p.virtualGrains);
}
int main() {
    Patch p=patch(32);
    Grain a,b,c;
    assert(sampleGrain(p,21,17,a));
    assert(sampleGrain(p,21,17,b));
    assert(a.hash==b.hash && a.localCentre.x==b.localCentre.x &&
           a.localCentre.y==b.localCentre.y && a.localCentre.z==b.localCentre.z);
    assert(a.diameter>=p.profile.minDiameter && a.diameter<=p.profile.maxDiameter);
    assert(a.aspect>=p.profile.minAspect && a.aspect<=1.f);
    Patch q=p; q.sideCells=16; q.firstCellU+=16; q.firstCellV+=16;
    q.origin=p.origin+p.axisU*(16*p.profile.cellMetres)+p.axisV*(16*p.profile.cellMetres);
    assert(sampleGrain(q,5,1,c));
    assert(a.hash==c.hash && a.cellU==c.cellU && a.cellV==c.cellV &&
           a.diameter==c.diameter && a.aspect==c.aspect && a.variation==c.variation);
    assert(std::abs(a.localCentre.x-c.localCentre.x-16*p.profile.cellMetres)<1e-8f);
    assert(std::abs(a.localCentre.z-c.localCentre.z-16*p.profile.cellMetres)<1e-8f);
    q.origin={20.f,-50.f,100.f};
    assert(sampleGrain(q,5,1,b) && b.hash==c.hash && b.localCentre.x==c.localCentre.x);
    q.axisU={0,1,0}; q.axisV={0,0,1}; // arbitrary tangent plane, no global Y assumption
    assert(sampleGrain(q,5,1,b) && b.hash==c.hash);
    q.profile.seed++;
    assert(sampleGrain(q,5,1,b) && b.hash!=c.hash);
    assert(!sampleGrain(p,32,0,b));

    ViewPlan plan;
    const float scales[]{100,2000,6000,20000};
    const Representation modes[]{Representation::Aggregate,Representation::Point,
                                 Representation::Surfel,Representation::Analytic};
    for(size_t i=0;i<4;++i) {
        auto v=view(scales[i]);
        assert(planView(p,v,plan));
        assert(plan.regions.size()==1 && plan.regions[0].representation==modes[i]);
        coverage(plan,32);
    }
    auto v=view(20000);
    for(uint32_t n=1;n<80;++n) {
        v.maxVisitedNodes=n; v.maxRegions=n; v.maxExplicitGrains=n;
        assert(planView(p,v,plan));
        assert(plan.visitedNodes<=n && plan.regions.size()<=n && plan.explicitGrains<=n);
        coverage(plan,32);
        assert(plan.budgetLimited && plan.culledGrains==0);
    }
    v.maxExplicitGrains=0;
    assert(planView(p,v,plan) && plan.explicitGrains==0 && plan.aggregateGrains==1024);
    v=view(20000); v.frustumCull=true;
    q=p; q.origin={100,0,0};
    assert(planView(q,v,plan) && plan.regions.empty() && plan.culledGrains==1024);
    coverage(plan,32);
    v.clipDepthZeroToOne=false;
    assert(planView(q,v,plan) && plan.culledGrains==1024);

    // Perspective depth and per-camera rebasing. The view owner supplies
    // actual clip matrix when frustum culling is enabled.
    v=view(540); v.orthographic=false;
    q=p; q.origin={0,0,-.05f};
    assert(planView(q,v,plan) && plan.explicitGrains>0);
    const auto nearCount=plan.explicitGrains;
    const auto visits=plan.visitedNodes;
    q.origin=q.origin+float3{1,2,3};
    v.cameraPosition={1,2,3};
    assert(planView(q,v,plan) && plan.explicitGrains==nearCount && plan.visitedNodes==visits);
    v.cameraPosition={1,2,100};
    assert(planView(q,v,plan) && plan.explicitGrains==0);

    // Over a billion virtual grains with a small explicit output and bounded traversal.
    p=patch(maxSideCells);
    v=view(20000); v.maxVisitedNodes=256; v.maxRegions=128; v.maxExplicitGrains=4096;
    assert(planView(p,v,plan));
    assert(plan.virtualGrains==1073741824ULL && plan.explicitGrains<=4096 &&
           plan.visitedNodes<=256 && plan.regions.size()<=128);
    assert(plan.aggregateGrains+plan.explicitGrains==plan.virtualGrains);
    assert(plan.budgetLimited);
    const auto previous=plan.virtualGrains;
    p.firstCellU=std::numeric_limits<int64_t>::max();
    assert(!planView(p,v,plan) && plan.virtualGrains==previous);
    p=patch(3);
    assert(!validatePatch(p));
    p=patch(32); p.profile.minDiameter=std::numeric_limits<float>::quiet_NaN();
    assert(!validatePatch(p));
    p=patch(32); v.pixelScale=0;
    assert(!planView(p,v,plan) && plan.virtualGrains==previous);
    return 0;
}
