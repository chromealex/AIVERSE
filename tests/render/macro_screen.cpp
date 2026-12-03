#include "engine/render/MacroScreenDemand.h"
#include "engine/render/MacroTileComposition.h"
#include "engine/render/MacroTileFeather.h"
#include "engine/render/MacroRasterSampling.h"
#include <array>
#include <limits>
#include "../AlwaysCheck.h"
#include <cmath>

using namespace aiverse::render;
using namespace aiverse::render::macro;

static bool near(double a,double b,double e=1e-6){return std::abs(a-b)<=e;}
static ScreenSurfaceVertex vertex(float3 p,float2 uv,float4 clip){
    ScreenSurfaceVertex v;v.position=p;v.uv=uv;v.clip=clip;return v;
}

int main(){
    // Completed per-view timing, not CPU frame time. Distinct scopes are
    // consumed once; pre-admission results and duplicates cannot promote.
    AdaptiveReplayGovernor governor;
    governor.reset(100);
    governor.observe(1,100,1.0,1,1);
    AIVERSE_TEST_CHECK(!governor.limits().timingFresh&&governor.limits().tier==ReplayLoadTier::Balanced);
    uint64_t timingFrame=1,sequence=100;
    const auto observeTimingSample=[&](double ms){
        ++timingFrame;++sequence;
        governor.observe(timingFrame,sequence,ms,timingFrame,timingFrame);
    };
    for(uint32_t i=0;i<macroSlowSamples;++i)observeTimingSample(30);
    AIVERSE_TEST_CHECK(governor.limits().tier==ReplayLoadTier::Medium&&governor.limits().viewJobs==1);
    for(uint32_t i=0;i<macroTimingCooldown+macroSlowSamples;++i)observeTimingSample(30);
    AIVERSE_TEST_CHECK(governor.limits().tier==ReplayLoadTier::Low&&governor.limits().samplesPerPixel==4);
    // Dropout keeps reduced quality, never promotes. Duplicates do not
    // advance the recovery streak; a missing fence cannot be evidence.
    for(uint32_t i=0;i<macroTimingMaxAge+2;++i){
        ++timingFrame;
        governor.observe(timingFrame,sequence,1.0,1,timingFrame);
    }
    AIVERSE_TEST_CHECK(governor.limits().tier==ReplayLoadTier::Low&&!governor.limits().timingFresh);
    for(uint32_t i=0;i<macroFastSamples;++i)observeTimingSample(1);
    AIVERSE_TEST_CHECK(governor.limits().tier==ReplayLoadTier::Medium);
    for(uint32_t i=0;i<macroTimingCooldown+macroFastSamples;++i)observeTimingSample(1);
    AIVERSE_TEST_CHECK(governor.limits().tier==ReplayLoadTier::Balanced);
    for(uint32_t i=0;i<macroTimingCooldown+macroFastSamples;++i)observeTimingSample(1);
    AIVERSE_TEST_CHECK(governor.limits().tier==ReplayLoadTier::Burst&&governor.limits().submissionJobs==3);
    const auto accepted=governor.limits().sampleSequence;
    governor.observe(timingFrame,++sequence,100.0,timingFrame,timingFrame);
    AIVERSE_TEST_CHECK(governor.limits().sampleSequence==accepted);
    ++timingFrame;
    governor.observe(timingFrame,sequence,1.0,0,timingFrame);
    AIVERSE_TEST_CHECK(!governor.limits().timingFresh&&governor.limits().tier==ReplayLoadTier::Balanced);
    AdaptiveReplayGovernor independent;
    AIVERSE_TEST_CHECK(independent.limits().tier==ReplayLoadTier::Balanced&&!independent.limits().timingFresh);
    AIVERSE_TEST_CHECK(limitAdaptiveScratchJobs(8,0,2)==2&&limitAdaptiveScratchJobs(8,0,3)==3);
    AIVERSE_TEST_CHECK(limitAdaptiveScratchJobs(4,0,3)==2&&limitAdaptiveScratchJobs(5,0,3)==3);
    AIVERSE_TEST_CHECK(limitAdaptiveScratchJobs(3,2,3)==1&&limitAdaptiveScratchJobs(2,2,3)==0);
    AIVERSE_TEST_CHECK(limitAdaptiveScratchJobs(2,0,3)==2&&limitAdaptiveScratchJobs(1,1,3)==1);
    AIVERSE_TEST_CHECK(limitAdaptiveScratchJobs(8,3,3)==0&&limitAdaptiveScratchJobs(8,0,0)==0);
    AIVERSE_TEST_CHECK(limitAdaptiveScratchJobs(8,0,UINT32_MAX)==3);

    // Rotating previous-demand roster: fixed render order must not starve
    // the later cameras. The first submission only discovers contenders.
    ReplayViewScheduler fairness;
    std::array<uint32_t,5> grants{};
    for(uint64_t fence=1;fence<=11;++fence){
        uint32_t available=2,used=0;
        for(uint64_t view=1;view<=grants.size();++view){
            const auto g=fairness.claim(fence,view,2,available,available);
            AIVERSE_TEST_CHECK(g.jobs<=available);
            available-=g.jobs;used+=g.jobs;
            if(fence>1){AIVERSE_TEST_CHECK(g.previousContenders==5&&g.jobs<=1);grants[view-1]+=g.jobs;}
        }
        AIVERSE_TEST_CHECK(used==2);
    }
    for(auto count:grants)AIVERSE_TEST_CHECK(count==4);
    // Duplicate view and a new view cannot steal a reserved slot.
    fairness.clear();
    AIVERSE_TEST_CHECK(fairness.claim(1,1,2,2,2).jobs==2);
    AIVERSE_TEST_CHECK(fairness.claim(1,2,2,0,0).jobs==0);
    AIVERSE_TEST_CHECK(fairness.claim(2,2,2,2,3).jobs==1);
    AIVERSE_TEST_CHECK(fairness.claim(2,2,2,1,2).duplicate);
    AIVERSE_TEST_CHECK(fairness.claim(2,3,2,1,2).jobs==0);
    AIVERSE_TEST_CHECK(fairness.claim(2,1,2,1,2).jobs==1);
    // A gap forgets stale contenders. A lone view can still burst.
    AIVERSE_TEST_CHECK(fairness.claim(5,9,3,2,3).jobs==3);
    AIVERSE_TEST_CHECK(fairness.claim(6,9,3,2,3).jobs==3);
    // Absent reservations expire after one consecutive submission.
    AIVERSE_TEST_CHECK(fairness.claim(6,10,1,0,0).jobs==0);
    AIVERSE_TEST_CHECK(fairness.claim(7,10,3,2,3).jobs==1);
    AIVERSE_TEST_CHECK(fairness.claim(8,10,3,2,3).jobs==3);
    // Actual one-slot capacity rotates rather than favoring first caller.
    fairness.clear();
    AIVERSE_TEST_CHECK(fairness.claim(1,1,1,1,1).jobs==1);
    AIVERSE_TEST_CHECK(fairness.claim(1,2,1,0,0).jobs==0);
    AIVERSE_TEST_CHECK(fairness.claim(2,1,1,1,1).jobs==1);
    AIVERSE_TEST_CHECK(fairness.claim(2,2,1,0,0).jobs==0);
    AIVERSE_TEST_CHECK(fairness.claim(3,1,1,1,1).jobs==0);
    AIVERSE_TEST_CHECK(fairness.claim(3,2,1,1,1).jobs==1);
    fairness.clear();
    for(uint64_t id=1;id<=maxReplayFairViews;++id)fairness.claim(1,id,1,0,0);
    AIVERSE_TEST_CHECK(fairness.claim(1,maxReplayFairViews+1,1,2,2).registryFull);
    AIVERSE_TEST_CHECK(!fairness.claim(0,1,2,2,2).jobs);
    AIVERSE_TEST_CHECK(!fairness.claim(2,1,0,2,2).jobs);
    ReplayViewIdentity identityA,identityB;
    AIVERSE_TEST_CHECK(identityA.get()&&identityA.get()!=identityB.get());
    ReplayViewIdentity copied=identityA;
    AIVERSE_TEST_CHECK(copied.get()!=identityA.get());
    ScreenTileHistory identityHistory;
    const auto historyIdentity=identityHistory.replayViewIdentity();
    identityHistory.clear();
    AIVERSE_TEST_CHECK(identityHistory.replayViewIdentity()==historyIdentity);

    RasterSamplingPlan raster;
    AIVERSE_TEST_CHECK(planRasterSampling(1280,720,4,maxRasterSampleBudget,raster));
    AIVERSE_TEST_CHECK(raster.samplesPerAxis==4&&raster.renderWidth==5120&&raster.renderHeight==2880&&
           raster.sampleCount==14745600&&!raster.budgetLimited&&raster.matches(5120,2880,1280,720));
    AIVERSE_TEST_CHECK(planRasterSampling(1920,1080,4,maxRasterSampleBudget,raster));
    AIVERSE_TEST_CHECK(raster.samplesPerAxis==2&&raster.sampleCount==8294400&&raster.budgetLimited);
    AIVERSE_TEST_CHECK(planRasterSampling(3840,2160,2,maxRasterSampleBudget,raster));
    AIVERSE_TEST_CHECK(!raster.active()&&raster.budgetLimited&&raster.renderWidth==3840);
    AIVERSE_TEST_CHECK(planRasterSampling(8193,1,4,maxRasterSampleBudget,raster)&&!raster.active());
    AIVERSE_TEST_CHECK(planRasterSampling(5,3,2,60,raster)&&raster.sampleCount==60&&raster.matches(10,6,5,3));
    AIVERSE_TEST_CHECK(!raster.matches(10,6,6,3));
    AIVERSE_TEST_CHECK(planRasterSampling(5,3,4,59,raster)&&!raster.active()&&raster.budgetLimited);
    AIVERSE_TEST_CHECK(planRasterSampling(5,3,4,0,raster)&&!raster.active());
    AIVERSE_TEST_CHECK(planRasterSampling(UINT32_MAX,UINT32_MAX,4,maxRasterSampleBudget,raster)&&
           raster.renderWidth==UINT32_MAX&&raster.renderHeight==UINT32_MAX&&!raster.active());
    AIVERSE_TEST_CHECK(!planRasterSampling(0,1,2,1,raster)&&raster.outputWidth==UINT32_MAX);
    AIVERSE_TEST_CHECK(!planRasterSampling(10,10,3,1000,raster));
    AIVERSE_TEST_CHECK(!planRasterSampling(10,10,2,maxRasterSampleBudget+1,raster));
    AIVERSE_TEST_CHECK(rasterSamplingRateFromString("2")==2&&rasterSamplingRateFromString("4")==4);
    AIVERSE_TEST_CHECK(rasterSamplingRateFromString(nullptr)==1&&rasterSamplingRateFromString("")==1&&
           rasterSamplingRateFromString("16")==1&&rasterSamplingRateFromString("3")==1);
    ScreenConfig c;c.width=3840;c.height=2160;
    ScreenGrid grid;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid)&&grid.sampleCount==33177600ULL&&grid.samplesPerAxis==2);
    ScreenLocation location;
    AIVERSE_TEST_CHECK(screenLocation(grid,grid.sampleCount-1,location));
    AIVERSE_TEST_CHECK(location.x==3839.75&&location.y==2159.75&&location.halfWidth==.25);
    c.width=7680;c.height=4320;c.sampleBudget=200000000;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid)&&grid.sampleCount==132710400ULL&&!grid.budgetLimited);
    c.sampleBudget=40000000;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid)&&grid.sampleCount==33177600ULL&&grid.budgetLimited);
    c.width=c.height=16384;c.samplesPerAxis=4;c.sampleBudget=maxScreenSamples;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid)&&grid.sampleCount==4294967296ULL);
    AIVERSE_TEST_CHECK(screenLocation(grid,grid.sampleCount-1,location)&&location.x==16383.875);
    c.width=5;c.height=3;c.detail=DetailLevel::Macro1;c.samplesPerAxis=0;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid)&&grid.sampleCount==6);
    AIVERSE_TEST_CHECK(screenLocation(grid,5,location)&&location.x==4.5&&location.y==2.5&&location.halfWidth==.5);
    c.sampleBudget=1;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid)&&grid.sampleCount==1&&grid.budgetLimited);
    AIVERSE_TEST_CHECK(screenLocation(grid,0,location)&&location.x==2.5&&location.y==1.5);
    c.sampleBudget=0;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid)&&grid.detail==DetailLevel::Base&&grid.sampleCount==0);
    c.width=0;
    AIVERSE_TEST_CHECK(!makeScreenGrid(c,grid)&&grid.width==5);

    c={};c.width=100;c.height=100;c.detail=DetailLevel::Macro2;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid));
    ScreenSurfaceVertex a[3]{
        vertex({0,0,0},{0,0},{-1,1,.2f,1}),
        vertex({1,0,0},{1,0},{2,2,1,2}),
        vertex({0,1,0},{0,1},{-4,-4,2,4})};
    location={25,25,.5,.5};
    VisibleSurfaceSample sample;
    AIVERSE_TEST_CHECK(sampleProjectedTriangle(grid,location,a,sample));
    AIVERSE_TEST_CHECK(near(sample.uv.x,2./11)&&near(sample.uv.y,1./11));
    AIVERSE_TEST_CHECK(near(sample.position.x,2./11)&&near(sample.depth01,.35));
    const auto old=sample.position;
    a[0].clip.w=0;
    AIVERSE_TEST_CHECK(!sampleProjectedTriangle(grid,location,a,sample)&&sample.position.x==old.x);
    a[0].clip.w=1;

    // Exact shared diagonal has a single owner, regardless of winding.
    const auto v00=vertex({0,0,0},{0,0},{-1,1,.5,1});
    const auto v10=vertex({1,0,0},{1,0},{1,1,.5,1});
    const auto v01=vertex({0,1,0},{0,1},{-1,-1,.5,1});
    const auto v11=vertex({1,1,0},{1,1},{1,-1,.5,1});
    ScreenSurfaceVertex t0[3]{v00,v10,v01},t1[3]{v01,v11,v10};
    location={50,50,.5,.5};
    const bool hit0=sampleProjectedTriangle(grid,location,t0,sample);
    const bool hit1=sampleProjectedTriangle(grid,location,t1,sample);
    AIVERSE_TEST_CHECK(hit0!=hit1);

    // High zoom: the same giant offscreen triangle still produces independent
    // subpixel surface evaluations. No traversal of its full offscreen area.
    c={};c.width=3840;c.height=2160;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid));
    constexpr float zoom=1000000.f;
    ScreenSurfaceVertex giant[3]{
        vertex({-1,1,0},{0,0},{-zoom,zoom,.5f,1}),
        vertex({1,1,0},{1,0},{zoom,zoom,.5f,1}),
        vertex({-1,-1,0},{0,1},{-zoom,-zoom,.5f,1})};
    location={1919.25,1079.25,.25,.25};
    VisibleSurfaceSample s0,s1;
    AIVERSE_TEST_CHECK(sampleProjectedTriangle(grid,location,giant,s0));
    location.x+=.5;
    AIVERSE_TEST_CHECK(sampleProjectedTriangle(grid,location,giant,s1));
    AIVERSE_TEST_CHECK(s1.position.x>s0.position.x&&s1.dPositionDx.x>0);
    AIVERSE_TEST_CHECK(near(s1.position.x-s0.position.x,.5*s0.dPositionDx.x,1e-14));
    ScreenPoint point;
    AIVERSE_TEST_CHECK(makeScreenPoint(grid,location,s1,{.6f,0,.8f},.001f,point));
    AIVERSE_TEST_CHECK(point.detail==DetailLevel::Macro3&&near(point.position.z,.001));
    AIVERSE_TEST_CHECK(near(point.normal.x,.6)&&near(point.normal.z,.8));
    AIVERSE_TEST_CHECK(point.halfAxisX.x>0&&near(point.halfAxisX.x,s1.dPositionDx.x*.25,1e-14));
    AIVERSE_TEST_CHECK(!makeScreenPoint(grid,location,s1,{0,0,-1},0,point));
    AIVERSE_TEST_CHECK(!makeScreenPoint(grid,location,s1,{0,0,1},11,point));

    c.clipDepthZeroToOne=false;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid));
    for(auto& v:giant)v.clip.z=-.5;
    AIVERSE_TEST_CHECK(sampleProjectedTriangle(grid,location,giant,s1)&&near(s1.depth01,.25));
    c.clipDepthZeroToOne=true;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid));
    AIVERSE_TEST_CHECK(!sampleProjectedTriangle(grid,location,giant,s1));
    // Pixel-major 2x2 groups use the exact global screen-site IDs;
    // no samples are shared between adjacent pixels or odd-sized edges.
    c={};c.width=5;c.height=3;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid)&&grid.samplesPerAxis==2);
    uint64_t id=999;
    for(uint64_t pixel=0;pixel<15;++pixel)for(uint32_t sub=0;sub<4;++sub){
        AIVERSE_TEST_CHECK(screenPixelSampleId(grid,pixel,sub,id)&&screenLocation(grid,id,location));
        AIVERSE_TEST_CHECK(near(location.x,double(pixel%5)+(sub%2+.5)/2));
        AIVERSE_TEST_CHECK(near(location.y,double(pixel/5)+(sub/2+.5)/2));
    }
    AIVERSE_TEST_CHECK(id==59&&!screenPixelSampleId(grid,15,0,id)&&id==59);
    AIVERSE_TEST_CHECK(!screenPixelSampleId(grid,0,4,id));
    c.detail=DetailLevel::Macro1;AIVERSE_TEST_CHECK(makeScreenGrid(c,grid)&&grid.stridePixels==2);
    AIVERSE_TEST_CHECK(!screenPixelSampleId(grid,0,0,id));

    c.detail=DetailLevel::Macro3;AIVERSE_TEST_CHECK(makeScreenGrid(c,grid)&&grid.samplesPerAxis==2);
    std::array<ScreenResolveSample,4> samples{};
    for(uint32_t lane=0;lane<samples.size();++lane){
        auto& site=samples[lane];
        AIVERSE_TEST_CHECK(screenPixelSampleId(grid,7,lane,id));
        site.sites[0]=site.sites[1]=uint32_t(id);
        site.sites[2]=resolveSiteStamped|resolveSiteBaseEligible;
        site.depths[0]=.6f;site.depths[2]=1.f;
        site.baseColor[0]=2.f;site.baseColor[3]=1.f;site.owners[0]=7;site.owners[1]=9;
        site.depths[1]=.4f;site.depths[3]=1.f;
        site.candidateColor[1]=4.f;site.candidateColor[3]=1.f;
        site.owners[2]=7;site.owners[3]=9;
    }
    samples[1].owners[3]=8; // occluder/stale surface identity
    samples[2].depths[1]=.8f; // farther than the exact base site
    samples[3].owners[0]=samples[3].owners[1]=0; // clear/background
    samples[3].sites[2]=resolveSiteStamped;
    samples[3].depths[0]=1.f;samples[3].baseColor[0]=0.f;
    samples[3].baseColor[2]=2.f;
    ScreenResolvedPixel pixel;
    AIVERSE_TEST_CHECK(resolveScreenPixel(samples,pixel));
    AIVERSE_TEST_CHECK(pixel.masks[0]==1&&pixel.masks[1]==7&&pixel.masks[2]==pixelResolveComplete&&pixel.masks[3]==4);
    AIVERSE_TEST_CHECK(near(pixel.color[0],1)&&near(pixel.color[1],1)&&near(pixel.color[2],.5)&&near(pixel.color[3],1));
    AIVERSE_TEST_CHECK(near(pixel.depthRange[0],.4)&&near(pixel.depthRange[1],1)&&
           near(pixel.depthRange[2],.75)&&near(pixel.depthRange[3],.25));
    AIVERSE_TEST_CHECK(resolveScreenPixelAt(grid,7,samples,pixel)&&pixel.masks[0]==1);
    const auto previous=pixel;
    AIVERSE_TEST_CHECK(!resolveScreenPixelAt(grid,8,samples,pixel)&&pixel.masks[0]==previous.masks[0]);
    samples[0].sites[1]=samples[1].sites[0]; // same owner, wrong ray
    AIVERSE_TEST_CHECK(resolveScreenPixelAt(grid,7,samples,pixel)&&pixel.masks[0]==0);
    samples[0].sites[1]=samples[0].sites[0];
    samples[0].sites[2]=resolveSiteStamped; // ordinary non-MACRO surface
    AIVERSE_TEST_CHECK(resolveScreenPixelAt(grid,7,samples,pixel)&&pixel.masks[0]==0);
    samples[0].sites[2]=resolveSiteStamped|resolveSiteBaseEligible;
    samples[0].sites[2]&=~resolveSiteStamped;
    AIVERSE_TEST_CHECK(!resolveScreenPixelAt(grid,7,samples,pixel));
    samples[0].sites[2]|=resolveSiteStamped;
    AIVERSE_TEST_CHECK(resolveScreenPixelAt(grid,7,samples,pixel)&&pixel.masks[0]==1);
    samples[3].depths[2]=0;
    AIVERSE_TEST_CHECK(!resolveScreenPixel(samples,pixel)&&pixel.masks[0]==previous.masks[0]&&pixel.color[2]==previous.color[2]);
    AIVERSE_TEST_CHECK(!resolveScreenPixel(std::span<const ScreenResolveSample>(samples.data(),3),pixel));
    samples[3].depths[2]=1;samples[0].candidateColor[0]=std::numeric_limits<float>::quiet_NaN();
    AIVERSE_TEST_CHECK(resolveScreenPixel(samples,pixel)&&pixel.masks[0]==0&&near(pixel.depthRange[3],0));
    samples[0].candidateColor[0]=0;
    samples[0].baseColor[0]=std::numeric_limits<float>::infinity();
    AIVERSE_TEST_CHECK(!resolveScreenPixel(samples,pixel));
    samples[0].baseColor[0]=2;
    std::array<ScreenResolveSample,16> all{};
    all.fill(samples[0]);
    AIVERSE_TEST_CHECK(resolveScreenPixel(all,pixel)&&pixel.masks[0]==65535&&pixel.masks[1]==65535&&
           pixel.masks[2]==(pixelResolveComplete|pixelResolveUniformDepth|pixelResolveUniformOwner)&&
           near(pixel.depthRange[0],.4)&&near(pixel.depthRange[3],1)&&near(pixel.color[1],4));
    // Uniform depth does not imply uniform owner, and identical owner
    // does not imply uniform depth. Both conditions remain independent.
    all[15].owners[0]=all[15].owners[2]=8;
    AIVERSE_TEST_CHECK(resolveScreenPixel(all,pixel)&&pixel.masks[2]==(pixelResolveComplete|pixelResolveUniformDepth));
    all[15].owners[0]=all[15].owners[2]=7;all[15].depths[1]=.3f;
    AIVERSE_TEST_CHECK(resolveScreenPixel(all,pixel)&&pixel.masks[2]==(pixelResolveComplete|pixelResolveUniformOwner));
    AIVERSE_TEST_CHECK(resolveScreenPixel(std::span<const ScreenResolveSample>(all.data(),1),pixel)&&pixel.masks[0]==1);
    c={};c.width=c.height=maxScreenDimension;c.samplesPerAxis=4;c.sampleBudget=maxScreenSamples;
    AIVERSE_TEST_CHECK(makeScreenGrid(c,grid));
    AIVERSE_TEST_CHECK(screenPixelSampleId(grid,uint64_t(c.width)*c.height-1,15,id)&&id==4294967295ULL);
    // Sparse selection: duplicates merge, higher priority wins, complete
    // tiles downgrade as needed, and small clipped tiles may still fit.
    std::array<ScreenTileDemand,5> demands{{{4,200,2},{1,100,4},{8,50,4},{0,100,2},{4,90,4}}};
    ScreenTilePlan tilePlan;
    AIVERSE_TEST_CHECK(planScreenTiles(65,67,demands,8240,4,tilePlan));
    AIVERSE_TEST_CHECK(tilePlan.uniqueDemands==4&&tilePlan.tiles.size()==3&&tilePlan.sampleCount==8240);
    AIVERSE_TEST_CHECK(tilePlan.downgradedTiles==1&&tilePlan.skippedTiles==1&&tilePlan.budgetLimited);
    AIVERSE_TEST_CHECK(tilePlan.tiles[0].id==4&&tilePlan.tiles[0].samplesPerAxis==2);
    AIVERSE_TEST_CHECK(tilePlan.tiles[1].id==0&&tilePlan.tiles[1].samplesPerAxis==2);
    const auto edgeTile=tilePlan.tiles[2];
    AIVERSE_TEST_CHECK(edgeTile.id==8&&edgeTile.x==64&&edgeTile.y==64&&edgeTile.width==1&&edgeTile.height==3);
    AIVERSE_TEST_CHECK(edgeTile.samplesPerAxis==4&&edgeTile.sampleCount()==48);
    std::reverse(demands.begin(),demands.end());
    ScreenTilePlan reordered;
    AIVERSE_TEST_CHECK(planScreenTiles(65,67,demands,8240,4,reordered));
    for(size_t i=0;i<reordered.tiles.size();++i)
        AIVERSE_TEST_CHECK(reordered.tiles[i].id==tilePlan.tiles[i].id&&
               reordered.tiles[i].samplesPerAxis==tilePlan.tiles[i].samplesPerAxis);
    demands[0].id=9;
    AIVERSE_TEST_CHECK(!planScreenTiles(65,67,demands,8240,4,reordered)&&reordered.sampleCount==8240);
    demands[0].id=4;
    AIVERSE_TEST_CHECK(planScreenTiles(65,67,demands,0,4,reordered)&&reordered.tiles.empty()&&reordered.skippedTiles==4);
    AIVERSE_TEST_CHECK(planScreenTiles(65,67,demands,maxScreenTileSampleBudget,0,reordered)&&reordered.tiles.empty());
    AIVERSE_TEST_CHECK(!planScreenTiles(0,67,demands,1,1,reordered));
    // The automatic local route focuses the middle of the viewport.
    // The old API keeps scanline order; priority still wins before distance.
    std::vector<ScreenTileDemand> full;
    for(uint32_t id=0;id<25;++id)full.push_back({id,1,4});
    ScreenTilePlan focus,scan;
    AIVERSE_TEST_CHECK(planScreenTiles(160,160,full,16384,1,scan)&&scan.tiles[0].id==0);
    AIVERSE_TEST_CHECK(planScreenTiles(160,160,full,16384,1,focus,ScreenTileOrder::CentreFirst)&&
           focus.tiles.size()==1&&focus.tiles[0].id==12);
    std::reverse(full.begin(),full.end());
    AIVERSE_TEST_CHECK(planScreenTiles(160,160,full,16384,1,focus,ScreenTileOrder::CentreFirst)&&focus.tiles[0].id==12);
    full.front().priority=2;
    AIVERSE_TEST_CHECK(planScreenTiles(160,160,full,16384,1,focus,ScreenTileOrder::CentreFirst)&&focus.tiles[0].id==24);
    AIVERSE_TEST_CHECK(screenTileCentreDistance(65,67,4)<screenTileCentreDistance(65,67,8));
    AIVERSE_TEST_CHECK(screenTileCentreDistance(65,67,9)==UINT64_MAX);
    const auto previousFocusTileId=focus.tiles[0].id;
    AIVERSE_TEST_CHECK(!planScreenTiles(160,160,full,16384,1,focus,static_cast<ScreenTileOrder>(255))&&
           focus.tiles[0].id==previousFocusTileId);

    // Automatic coverage-first allocates complete 2x2 tiles before upgrading
    // requested 4x4 quality. Explicit callers keep the old greedy behavior.
    const std::array<ScreenTileDemand,3> coverageDemands{{{0,3,4},{1,2,4},{2,1,2}}};
    ScreenTilePlan greedy,coverage;
    AIVERSE_TEST_CHECK(planScreenTiles(96,32,coverageDemands,16384,3,greedy));
    AIVERSE_TEST_CHECK(greedy.tiles.size()==1&&greedy.tiles[0].samplesPerAxis==4);
    AIVERSE_TEST_CHECK(planScreenTiles(96,32,coverageDemands,16384,3,coverage,ScreenTileOrder::Scanline,{},
        ScreenTileQualityPolicy::CoverageFirst));
    AIVERSE_TEST_CHECK(coverage.tiles.size()==3&&coverage.sampleCount==12288&&coverage.downgradedTiles==2&&
           coverage.skippedTiles==0&&coverage.budgetLimited);
    AIVERSE_TEST_CHECK(coverage.tiles[0].id==0&&coverage.tiles[1].id==1&&coverage.tiles[2].id==2);
    AIVERSE_TEST_CHECK(planScreenTiles(96,32,coverageDemands,24576,3,coverage,ScreenTileOrder::Scanline,{},
        ScreenTileQualityPolicy::CoverageFirst));
    AIVERSE_TEST_CHECK(coverage.sampleCount==24576&&coverage.tiles[0].samplesPerAxis==4&&
           coverage.tiles[1].samplesPerAxis==2&&coverage.tiles[2].samplesPerAxis==2&&coverage.downgradedTiles==1);
    const std::array<ScreenTilePreference,1> held{{{0,2,1}}};
    AIVERSE_TEST_CHECK(planScreenTiles(96,32,coverageDemands,24576,3,coverage,ScreenTileOrder::Scanline,held,
        ScreenTileQualityPolicy::CoverageFirst));
    AIVERSE_TEST_CHECK(coverage.tiles[0].samplesPerAxis==2&&coverage.tiles[1].samplesPerAxis==4&&
           coverage.deferredPromotions==1&&coverage.retainedTiles==1&&coverage.sampleCount==24576);
    auto permutedCoverage=coverageDemands;std::reverse(permutedCoverage.begin(),permutedCoverage.end());
    AIVERSE_TEST_CHECK(planScreenTiles(96,32,permutedCoverage,24576,3,greedy,ScreenTileOrder::Scanline,held,
        ScreenTileQualityPolicy::CoverageFirst));
    for(size_t i=0;i<coverage.tiles.size();++i)
        AIVERSE_TEST_CHECK(greedy.tiles[i].id==coverage.tiles[i].id&&greedy.tiles[i].samplesPerAxis==coverage.tiles[i].samplesPerAxis);
    const std::array<ScreenTileDemand,2> clippedCoverage{{{0,10,4},{1,9,4}}};
    AIVERSE_TEST_CHECK(planScreenTiles(33,32,clippedCoverage,4224,2,coverage,ScreenTileOrder::Scanline,{},
        ScreenTileQualityPolicy::CoverageFirst));
    AIVERSE_TEST_CHECK(coverage.tiles.size()==2&&coverage.sampleCount==4224&&coverage.tiles[1].width==1&&coverage.downgradedTiles==2);
    AIVERSE_TEST_CHECK(!planScreenTiles(33,32,clippedCoverage,4224,2,coverage,ScreenTileOrder::Scanline,{},
        static_cast<ScreenTileQualityPolicy>(255))&&coverage.sampleCount==4224);
    AIVERSE_TEST_CHECK(limitScreenTileReplayJobs(8,1,65536)==8);
    AIVERSE_TEST_CHECK(limitScreenTileReplayJobs(8,10000,65536)==2);
    AIVERSE_TEST_CHECK(limitScreenTileReplayJobs(8,21845,65536)==1);
    AIVERSE_TEST_CHECK(limitScreenTileReplayJobs(8,21846,65536)==0);
    AIVERSE_TEST_CHECK(limitScreenTileReplayJobs(8,0,65536)==0&&limitScreenTileReplayJobs(8,UINT64_MAX,65536)==0);
    AIVERSE_TEST_CHECK(limitScreenTileReplayJobs(0,1,65536)==0);

    // Temporal selection consumes only actually encoded tiles from the
    // preceding matching view, never stale coverage or a planned failure.
    ScreenTileHistory history,anotherView;
    ScreenTile priorTile;
    AIVERSE_TEST_CHECK(makeScreenTile(160,160,11,2,priorTile));
    history.begin(1,160,160);
    AIVERSE_TEST_CHECK(history.encoded(priorTile)&&!history.encoded(priorTile));
    history.finish();history.begin(2,160,160);
    anotherView.begin(2,160,160);
    AIVERSE_TEST_CHECK(anotherView.preferences().empty()&&history.preferences().size()==1);
    const std::array<ScreenTileDemand,2> movingDemands{{{11,1,4},{12,1,4}}};
    ScreenTilePlan stable;
    AIVERSE_TEST_CHECK(planScreenTiles(160,160,movingDemands,16384,1,stable,ScreenTileOrder::CentreFirst,history.preferences()));
    AIVERSE_TEST_CHECK(stable.tiles.size()==1&&stable.tiles[0].id==11&&stable.tiles[0].samplesPerAxis==2&&
           stable.retainedTiles==1&&stable.deferredPromotions==1);
    AIVERSE_TEST_CHECK(history.encoded(stable.tiles[0]));history.finish();
    history.begin(3,160,160);
    AIVERSE_TEST_CHECK(planScreenTiles(160,160,movingDemands,16384,1,stable,ScreenTileOrder::CentreFirst,history.preferences()));
    AIVERSE_TEST_CHECK(stable.tiles[0].id==11&&stable.tiles[0].samplesPerAxis==4&&!stable.deferredPromotions);
    // A vanished demand cannot be restored by history; priority still wins.
    auto changed=movingDemands;changed[1].priority=2;
    AIVERSE_TEST_CHECK(planScreenTiles(160,160,changed,16384,1,stable,ScreenTileOrder::CentreFirst,history.preferences())&&stable.tiles[0].id==12);
    AIVERSE_TEST_CHECK(planScreenTiles(160,160,std::span<const ScreenTileDemand>(movingDemands).subspan(1),16384,1,stable,
           ScreenTileOrder::CentreFirst,history.preferences())&&stable.tiles[0].id==12&&!stable.retainedTiles);
    // An unencoded plan does not populate history.
    history.finish();history.begin(4,160,160);AIVERSE_TEST_CHECK(history.preferences().empty());
    AIVERSE_TEST_CHECK(history.encoded(priorTile));history.finish();
    history.begin(6,160,160);AIVERSE_TEST_CHECK(history.preferences().empty());
    AIVERSE_TEST_CHECK(history.encoded(priorTile));history.finish();
    history.begin(7,161,160);AIVERSE_TEST_CHECK(history.preferences().empty());
    history.finish();anotherView.finish();

    AIVERSE_TEST_CHECK(makeTileScreenGrid(65,67,4,true,grid)&&validScreenTile(grid,edgeTile));
    for(uint32_t p=0;p<edgeTile.pixelCount();++p){
        uint64_t global=0;
        AIVERSE_TEST_CHECK(screenTilePixelId(grid,edgeTile,p,global)&&global==uint64_t(64+p)*65+64);
        for(uint32_t lane=0;lane<16;++lane){
            uint64_t sample=0,expected=0;
            AIVERSE_TEST_CHECK(screenTileSampleId(grid,edgeTile,p,lane,sample)&&screenPixelSampleId(grid,global,lane,expected)&&sample==expected);
            AIVERSE_TEST_CHECK(screenLocation(grid,sample,location));
            AIVERSE_TEST_CHECK(near(location.x,64+(lane%4+.5)/4)&&near(location.y,64+p+(lane/4+.5)/4));
        }
    }
    auto forged=edgeTile;forged.width=2;
    AIVERSE_TEST_CHECK(!validScreenTile(grid,forged));
    AIVERSE_TEST_CHECK(!screenTileSampleId(grid,edgeTile,3,0,id));
    std::array<ScreenResolveSample,16> tileSamples{};
    for(uint32_t lane=0;lane<16;++lane){
        auto& sample=tileSamples[lane];
        AIVERSE_TEST_CHECK(screenTileSampleId(grid,edgeTile,1,lane,id));
        sample.sites[0]=sample.sites[1]=uint32_t(id);
        sample.sites[2]=resolveSiteStamped|resolveSiteBaseEligible;
        sample.owners[0]=sample.owners[2]=123;sample.depths[0]=.6f;
        sample.depths[1]=.4f;sample.depths[2]=sample.depths[3]=1.f;
        sample.baseColor[0]=sample.baseColor[3]=1.f;
        sample.candidateColor[1]=sample.candidateColor[3]=1.f;
    }
    AIVERSE_TEST_CHECK(resolveScreenTilePixelAt(grid,edgeTile,1,tileSamples,pixel)&&pixel.masks[0]==65535);
    AIVERSE_TEST_CHECK(!resolveScreenTilePixelAt(grid,edgeTile,0,tileSamples,pixel)&&pixel.masks[0]==65535);
    AIVERSE_TEST_CHECK(makeTileScreenGrid(maxScreenDimension,maxScreenDimension,4,true,grid));
    ScreenTile lastTile;
    AIVERSE_TEST_CHECK(makeScreenTile(grid.width,grid.height,262143,4,lastTile));
    AIVERSE_TEST_CHECK(screenTileSampleId(grid,lastTile,1023,15,id)&&id==4294967295ULL);
    // Projection of the actual selected source bounds, not a visibility
    // proof. Homogeneous frustum rejection and eye-plane fallback.
    const auto identity=mat4::identity();
    ScreenDemandRect rect;
    AIVERSE_TEST_CHECK(projectScreenDemand(identity,{-.25f,-.5f,.2f},{.25f,.5f,.5f},128,96,true,rect)==ScreenDemandProjection::Bounded);
    AIVERSE_TEST_CHECK(rect.left==47&&rect.right==81&&rect.top==23&&rect.bottom==73);
    AIVERSE_TEST_CHECK(projectScreenDemand(identity,{2,0,.2f},{3,.1f,.5f},128,96,true,rect)==ScreenDemandProjection::Outside);
    AIVERSE_TEST_CHECK(rect.left==47&&rect.right==81);
    AIVERSE_TEST_CHECK(projectScreenDemand(identity,{0,0,-.8f},{.2f,.2f,-.2f},128,96,true,rect)==ScreenDemandProjection::Outside);
    AIVERSE_TEST_CHECK(projectScreenDemand(identity,{0,0,-.8f},{.2f,.2f,-.2f},128,96,false,rect)==ScreenDemandProjection::Bounded);
    auto eye=identity;eye.at(3,3)=0;eye.at(3,2)=1;
    AIVERSE_TEST_CHECK(projectScreenDemand(eye,{-.1f,-.1f,-1},{.1f,.1f,1},128,96,true,rect)==ScreenDemandProjection::Bounded);
    AIVERSE_TEST_CHECK(rect.left==0&&rect.top==0&&rect.right==128&&rect.bottom==96);
    auto bad=identity;bad.at(0,0)=std::numeric_limits<float>::quiet_NaN();
    AIVERSE_TEST_CHECK(projectScreenDemand(bad,{0,0,0},{1,1,1},128,96,true,rect)==ScreenDemandProjection::Invalid);
    AIVERSE_TEST_CHECK(rect.right==128&&rect.bottom==96);
    ScreenDemandCollector collector;
    AIVERSE_TEST_CHECK(!collector.plan(16384,4,tilePlan));
    AIVERSE_TEST_CHECK(collector.begin(96,96,2,3));
    const float3 centre{0,0,.5f},corner{-.7f,.7f,.5f};
    AIVERSE_TEST_CHECK(collector.add(identity,centre,centre,true,2,2));
    AIVERSE_TEST_CHECK(collector.add(identity,centre,centre,true,3,4));
    AIVERSE_TEST_CHECK(collector.add(identity,corner,corner,true,2,2));
    AIVERSE_TEST_CHECK(collector.add(identity,{-1,-1,.5f},{1,1,.5f},true,3,4));
    const auto& demandStats=collector.stats();
    AIVERSE_TEST_CHECK(demandStats.uniqueTiles==2&&demandStats.visitedTiles==3&&
           demandStats.projected==4&&demandStats.skippedRegions==1&&demandStats.truncated);
    AIVERSE_TEST_CHECK(!collector.begin(0,96)&&collector.stats().uniqueTiles==2);
    AIVERSE_TEST_CHECK(collector.plan(20480,2,tilePlan)&&tilePlan.budgetLimited&&tilePlan.tiles.size()==2);
    AIVERSE_TEST_CHECK(tilePlan.tiles[0].id==4&&tilePlan.tiles[0].samplesPerAxis==4&&
           tilePlan.tiles[1].id==0&&tilePlan.tiles[1].samplesPerAxis==2);
    AIVERSE_TEST_CHECK(collector.begin(96,96,2,9));
    AIVERSE_TEST_CHECK(collector.add(identity,{-1,-1,.5f},{1,1,.5f},true,3,4));
    AIVERSE_TEST_CHECK(collector.stats().visitedTiles==9&&collector.stats().uniqueTiles==2&&collector.stats().truncated);
    AIVERSE_TEST_CHECK(collector.begin(96,96));
    for(uint32_t region=0;region<maxScreenDemandRegions;++region)
        AIVERSE_TEST_CHECK(collector.add(identity,{2,0,.2f},{3,.1f,.5f},true,1,2));
    AIVERSE_TEST_CHECK(collector.stats().outside==maxScreenDemandRegions&&!collector.stats().regionBudgetLimited);
    AIVERSE_TEST_CHECK(collector.add(identity,centre,centre,true,3,4));
    AIVERSE_TEST_CHECK(collector.stats().regionBudgetLimited&&collector.stats().truncated&&
           collector.stats().uniqueTiles==0&&collector.stats().projected==0);
    collector.clear();
    AIVERSE_TEST_CHECK(!collector.active()&&!collector.plan(20480,2,tilePlan));

    // The local tile raster projection preserves the original z/w and
    // maps every pixel-centre/lane ray into the matching cropped viewport.
    for(uint32_t rate:{2u,4u}){
        AIVERSE_TEST_CHECK(makeTileScreenGrid(65,67,rate,true,grid));
        for(uint32_t tileId:{0u,4u,8u}){
            ScreenTile tile;AIVERSE_TEST_CHECK(makeScreenTile(65,67,tileId,rate,tile));
            ScreenTileRasterView rasterView;
            AIVERSE_TEST_CHECK(makeScreenTileRasterView(grid,tile,rasterView));
            AIVERSE_TEST_CHECK(rasterView.rasterWidth==tile.width*rate&&rasterView.rasterHeight==tile.height*rate);
            for(uint32_t p=0;p<tile.pixelCount();++p)for(uint32_t lane=0;lane<rate*rate;++lane){
                AIVERSE_TEST_CHECK(screenTileSampleId(grid,tile,p,lane,id)&&screenLocation(grid,id,location));
                const float4 clip{float((2.*location.x/grid.width-1.)*2.),
                                  float((1.-2.*location.y/grid.height)*2.),.75f,2.f};
                const auto local=tileRasterClip(rasterView,clip);
                AIVERSE_TEST_CHECK(local.z==clip.z&&local.w==clip.w);
                const double x=(double(local.x)/local.w+1.)*.5*rasterView.rasterWidth;
                const double y=(1.-double(local.y)/local.w)*.5*rasterView.rasterHeight;
                AIVERSE_TEST_CHECK(near(x,double(p%tile.width*rate+lane%rate)+.5,2e-5));
                AIVERSE_TEST_CHECK(near(y,double(p/tile.width*rate+lane/rate)+.5,2e-5));
            }
        }
    }
    // Native centre provenance is required even for uniform tile subsites.
    // In particular a thin non-MACRO occluder can miss the entire lattice.
    for(uint32_t rate:{2u,4u}){
        ScreenTile t;AIVERSE_TEST_CHECK(makeTileScreenGrid(65,67,rate,true,grid));
        AIVERSE_TEST_CHECK(makeScreenTile(65,67,8,rate,t));
        const uint32_t n=rate*rate;
        std::vector<ScreenResolveSample> samples(n);
        TileRasterSample base{{2.f,1.f,.5f,1.f},{.75f,65535.f,1234.f,2.f}};
        TileRasterSample candidate{{4.f,2.f,1.f,1.f},{.5f,65535.f,1234.f,1.f}};
        for(uint32_t lane=0;lane<n;++lane)
            AIVERSE_TEST_CHECK(packTileRasterSample(grid,t,0,lane,base,candidate,samples[lane]));
        ScreenResolvedPixel q;
        AIVERSE_TEST_CHECK(resolveScreenTilePixelAt(grid,t,0,samples,q));
        const auto first=samples.front();
        const uint32_t site=first.sites[0];
        AIVERSE_TEST_CHECK(selectTileCompositeColor(q,first,base,rate,site,.75f));
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(q,first,base,rate,site+1,.75f));
        // Replay provenance alone must not replace a real native blocker.
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(q,first,base,rate,site,.5f));
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(q,first,base,rate,site,1.f));
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(q,first,base,rate,site,std::numeric_limits<float>::quiet_NaN()));
        float ulp=.75f;
        for(uint32_t step=0;step<nativeTileDepthMaxUlps;++step)ulp=std::nextafter(ulp,1.f);
        AIVERSE_TEST_CHECK(selectTileCompositeColor(q,first,base,rate,site,ulp));
        ulp=std::nextafter(ulp,1.f);
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(q,first,base,rate,site,ulp));
        AIVERSE_TEST_CHECK(matchesNativeTileDepth(-0.f,0.f)&&!matchesNativeTileDepth(1.f,1.f));
        auto native=base;native.metadata[3]=1.f;
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(q,first,native,rate,site,.75f));
        native=base;native.metadata[2]+=1.f;
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(q,first,native,rate,site,.75f));
        native=base;native.metadata[1]=.5f;
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(q,first,native,rate,site,.75f));
        native=base;native.metadata[0]=std::numeric_limits<float>::quiet_NaN();
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(q,first,native,rate,site,.75f));
        auto rejected=q;rejected.masks[0]=0;
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(rejected,first,base,rate,site,.75f));
        rejected=q;rejected.masks[2]&=~pixelResolveUniformOwner;
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(rejected,first,base,rate,site,.75f));
        rejected=q;rejected.masks[1]&=~1u;
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(rejected,first,base,rate,site,.75f));
        rejected=q;rejected.color[1]=std::numeric_limits<float>::infinity();
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(rejected,first,base,rate,site,.75f));
        rejected=q;rejected.masks[2]&=~pixelResolveComplete;
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(rejected,first,base,rate,site,.75f));
        // Partial candidate coverage on one owner is legal; native depth
        // is not synthesized from this mixed-depth colour.
        samples.back().depths[3]=0.f;
        AIVERSE_TEST_CHECK(resolveScreenTilePixelAt(grid,t,0,samples,q));
        AIVERSE_TEST_CHECK((q.masks[2]&pixelResolveUniformDepth)==0);
        AIVERSE_TEST_CHECK(selectTileCompositeColor(q,first,base,rate,site,.75f));
        // A different frontmost owner at a subsample rejects composition.
        samples.back().owners[0]^=1u;
        AIVERSE_TEST_CHECK(resolveScreenTilePixelAt(grid,t,0,samples,q));
        AIVERSE_TEST_CHECK(!selectTileCompositeColor(q,first,base,rate,site,.75f));
    }
    // No refinement at internal tile boundaries; true viewport edges
    // do not fade. Clipped tiles remain well-defined even at one pixel.
    for(uint32_t radius=1;radius<=maxTileFeatherPixels;++radius){
        AIVERSE_TEST_CHECK(tileFeatherWeight(96,96,32,32,32,32,16*32,radius)==0.f);
        AIVERSE_TEST_CHECK(tileFeatherWeight(96,96,32,32,32,32,16*32+31,radius)==0.f);
        AIVERSE_TEST_CHECK(tileFeatherWeight(96,96,32,32,32,32,16*32+radius,radius)==1.f);
        AIVERSE_TEST_CHECK(tileFeatherWeight(32,32,0,0,32,32,0,radius)==1.f);
        AIVERSE_TEST_CHECK(tileFeatherWeight(65,67,64,64,1,3,2,radius)==0.f);
        float prev=0.f;
        for(uint32_t d=0;d<=radius;++d){
            const float a=tileFeatherWeight(96,96,32,32,32,32,16*32+d,radius);
            AIVERSE_TEST_CHECK(a>=prev&&a>=0.f&&a<=1.f);prev=a;
        }
    }
    AIVERSE_TEST_CHECK(tileFeatherWeight(96,96,32,32,32,32,16*32+2,4)==.5f);
    AIVERSE_TEST_CHECK(tileFeatherWeight(96,96,32,32,32,32,0,0)==1.f);
    AIVERSE_TEST_CHECK(tileFeatherWeight(96,96,32,32,32,32,1024,4)==0.f);
    AIVERSE_TEST_CHECK(tileFeatherWeight(96,96,32,32,32,32,0,9)==0.f);
    AIVERSE_TEST_CHECK(tileFeatherWeight(96,96,95,95,32,32,0,4)==0.f);
    return 0;
}
