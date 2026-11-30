#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/MacroScreen.h"
#include <cassert>
#include <cmath>

using namespace aiverse::render;
using namespace aiverse::render::macro;

static bool near(double a,double b,double e=1e-6){return std::abs(a-b)<=e;}
static ScreenSurfaceVertex vertex(float3 p,float2 uv,float4 clip){
    ScreenSurfaceVertex v;v.position=p;v.uv=uv;v.clip=clip;return v;
}

int main(){
    ScreenConfig c;c.width=3840;c.height=2160;
    ScreenGrid grid;
    assert(makeScreenGrid(c,grid)&&grid.sampleCount==33177600ULL&&grid.samplesPerAxis==2);
    ScreenLocation location;
    assert(screenLocation(grid,grid.sampleCount-1,location));
    assert(location.x==3839.75&&location.y==2159.75&&location.halfWidth==.25);
    c.width=7680;c.height=4320;c.sampleBudget=200000000;
    assert(makeScreenGrid(c,grid)&&grid.sampleCount==132710400ULL&&!grid.budgetLimited);
    c.sampleBudget=40000000;
    assert(makeScreenGrid(c,grid)&&grid.sampleCount==33177600ULL&&grid.budgetLimited);
    c.width=c.height=16384;c.samplesPerAxis=4;c.sampleBudget=maxScreenSamples;
    assert(makeScreenGrid(c,grid)&&grid.sampleCount==4294967296ULL);
    assert(screenLocation(grid,grid.sampleCount-1,location)&&location.x==16383.875);
    c.width=5;c.height=3;c.detail=DetailLevel::Macro1;c.samplesPerAxis=0;
    assert(makeScreenGrid(c,grid)&&grid.sampleCount==6);
    assert(screenLocation(grid,5,location)&&location.x==4.5&&location.y==2.5&&location.halfWidth==.5);
    c.sampleBudget=1;
    assert(makeScreenGrid(c,grid)&&grid.sampleCount==1&&grid.budgetLimited);
    assert(screenLocation(grid,0,location)&&location.x==2.5&&location.y==1.5);
    c.sampleBudget=0;
    assert(makeScreenGrid(c,grid)&&grid.detail==DetailLevel::Base&&grid.sampleCount==0);
    c.width=0;
    assert(!makeScreenGrid(c,grid)&&grid.width==5);

    c={};c.width=100;c.height=100;c.detail=DetailLevel::Macro2;
    assert(makeScreenGrid(c,grid));
    ScreenSurfaceVertex a[3]{
        vertex({0,0,0},{0,0},{-1,1,.2f,1}),
        vertex({1,0,0},{1,0},{2,2,1,2}),
        vertex({0,1,0},{0,1},{-4,-4,2,4})};
    location={25,25,.5,.5};
    VisibleSurfaceSample sample;
    assert(sampleProjectedTriangle(grid,location,a,sample));
    assert(near(sample.uv.x,2./11)&&near(sample.uv.y,1./11));
    assert(near(sample.position.x,2./11)&&near(sample.depth01,.35));
    const auto old=sample.position;
    a[0].clip.w=0;
    assert(!sampleProjectedTriangle(grid,location,a,sample)&&sample.position.x==old.x);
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
    assert(hit0!=hit1);

    // High zoom: the same giant offscreen triangle still produces independent
    // subpixel surface evaluations. No traversal of its full offscreen area.
    c={};c.width=3840;c.height=2160;
    assert(makeScreenGrid(c,grid));
    constexpr float zoom=1000000.f;
    ScreenSurfaceVertex giant[3]{
        vertex({-1,1,0},{0,0},{-zoom,zoom,.5f,1}),
        vertex({1,1,0},{1,0},{zoom,zoom,.5f,1}),
        vertex({-1,-1,0},{0,1},{-zoom,-zoom,.5f,1})};
    location={1919.25,1079.25,.25,.25};
    VisibleSurfaceSample s0,s1;
    assert(sampleProjectedTriangle(grid,location,giant,s0));
    location.x+=.5;
    assert(sampleProjectedTriangle(grid,location,giant,s1));
    assert(s1.position.x>s0.position.x&&s1.dPositionDx.x>0);
    assert(near(s1.position.x-s0.position.x,.5*s0.dPositionDx.x,1e-14));
    ScreenPoint point;
    assert(makeScreenPoint(grid,location,s1,{.6f,0,.8f},.001f,point));
    assert(point.detail==DetailLevel::Macro3&&near(point.position.z,.001));
    assert(near(point.normal.x,.6)&&near(point.normal.z,.8));
    assert(point.halfAxisX.x>0&&near(point.halfAxisX.x,s1.dPositionDx.x*.25,1e-14));
    assert(!makeScreenPoint(grid,location,s1,{0,0,-1},0,point));
    assert(!makeScreenPoint(grid,location,s1,{0,0,1},11,point));

    c.clipDepthZeroToOne=false;
    assert(makeScreenGrid(c,grid));
    for(auto& v:giant)v.clip.z=-.5;
    assert(sampleProjectedTriangle(grid,location,giant,s1)&&near(s1.depth01,.25));
    c.clipDepthZeroToOne=true;
    assert(makeScreenGrid(c,grid));
    assert(!sampleProjectedTriangle(grid,location,giant,s1));
    return 0;
}
