#include "engine/render/SunShadowReceiverFeedback.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>
#include <cmath>
#include <vector>

using namespace aiverse::render;
using namespace aiverse::gfx;
namespace {
void projection() {
    SunVsmProjectionTracker tracker;
    const SunVsmWorldBounds bounds{{-250,-10,-150},{250,60,150}};
    AIVERSE_TEST_CHECK(tracker.update({.3f,1,.4f},bounds,9));
    const auto p=tracker.projection();
    const auto a=p.frameAt({0,0,0}),b=p.frameAt({40,0,20});
    AIVERSE_TEST_CHECK(a.valid()&&b.valid()&&a.spaceRevision==b.spaceRevision);
    AIVERSE_TEST_CHECK(tracker.update({.3f,1,.4f},bounds,9)&&tracker.projection().spaceRevision==p.spaceRevision);
    const float3 world{4,5,6};
    const auto q=p.project(world);
    const auto page=a.pageAt(q.x,q.y,0);
    mat4 gl,metal;
    AIVERSE_TEST_CHECK(page.valid()&&p.pageMatrix(page,false,gl)&&p.pageMatrix(page,true,metal));
    const auto g=gl*float4{world.x,world.y,world.z,1},m=metal*float4{world.x,world.y,world.z,1};
    AIVERSE_TEST_CHECK(std::abs(g.x-m.x)<1e-6f&&std::abs(g.y-m.y)<1e-6f);
    AIVERSE_TEST_CHECK(std::abs(g.z*.5f+.5f-p.depth01(world))<1e-5f&&
                       std::abs(m.z-p.depth01(world))<1e-5f);
    AIVERSE_TEST_CHECK(std::abs(g.x)<=1.0001f&&std::abs(g.y)<=1.0001f);
    const auto projected=p.projectBounds(bounds);
    AIVERSE_TEST_CHECK(projected.valid()&&projected.minX<q.x&&projected.maxX>q.x);
    AIVERSE_TEST_CHECK(tracker.update({.3f,1,.4f},bounds,10)&&tracker.projection().spaceRevision!=p.spaceRevision);
    const auto revision=tracker.projection().spaceRevision;
    AIVERSE_TEST_CHECK(tracker.update({.5f,1,.4f},bounds,10)&&tracker.projection().spaceRevision!=revision);
    AIVERSE_TEST_CHECK(!tracker.update({},bounds,10)&&!tracker.projection().valid());
    AIVERSE_TEST_CHECK(!tracker.update({0,1,0},{{-9000,0,0},{0,1,1}},10));
}
void receiver() {
    SunVsmProjectionTracker tracker;
    AIVERSE_TEST_CHECK(tracker.update({0,1,0},{{-500,-500,-500},{500,500,500}},1));
    const auto p=tracker.projection();const auto f=p.frameAt({0,0,0});
    Camera cam;cam.target={0,0,0};cam.distance=50;cam.pitch=.7f;cam.zNear=.5f;cam.zFar=1000;
    for(bool zeroToOne:{false,true}){
        const auto vp=cam.proj(1920.f/1080,zeroToOne)*cam.view();
        const auto clip=vp*float4{0,0,0,1};
        const float depth=zeroToOne?clip.z/clip.w:clip.z/clip.w*.5f+.5f;
        float3 w;
        AIVERSE_TEST_CHECK(sunVsmReconstructReceiver(vp.inverse(),{.5f,.5f},depth,zeroToOne,w));
        AIVERSE_TEST_CHECK(length(w)<.002f);
        const auto sel=sunVsmReceiverSelection(p,f,vp.inverse(),cam.eye(),{.5f,.5f},depth,1920,1080,zeroToOne);
        AIVERSE_TEST_CHECK(sel.page.valid()&&sel.withinQualityLimit&&sel.texelMetres<=.02);
        SunVsmFeedbackUniforms u;
        AIVERSE_TEST_CHECK(sunVsmMakeFeedbackUniforms(p,f,vp,cam.eye(),1920,1080,zeroToOne,u));
        AIVERSE_TEST_CHECK(u.source.x==1920&&u.source.y==1080&&u.source.z==(zeroToOne?1:0));
        AIVERSE_TEST_CHECK(!sunVsmReceiverSelection(p,f,vp.inverse(),cam.eye(),{.5f,.5f},1,1920,1080,zeroToOne).page.valid());
    }
    std::vector<VirtualTextureVisibleRegion> regions;
    const auto page=f.pageAt(-.2,.2,0);const auto key=page.key();
    VirtualTextureVisibleRegion r;r.u0=double(key.x)/128;r.v0=double(key.y)/128;r.layer=0;r.desiredMip=0;r.priority=80;
    regions.push_back(r);std::vector<SunVsmRequest> req;SunVsmReceiverFeedbackStats stats;
    const auto current=p.frameAt({1,0,0});
    sunVsmExpandReceiverRequests(regions,f,current,req,stats);
    AIVERSE_TEST_CHECK(req.size()==9&&req[0].page==page&&stats.receiverRequests==1);
    for(size_t i=1;i<req.size();++i)AIVERSE_TEST_CHECK(req[i].priority==10&&current.contains(req[i].page));
    sunVsmExpandReceiverRequests(regions,f,SunVsmFrame::at(0,0,p.spaceRevision+1),req,stats);
    AIVERSE_TEST_CHECK(req.empty()&&stats.staleRequests==1);
    const auto glsl=sun_vsm_feedback_shader::glsl(),msl=sun_vsm_feedback_shader::metal();
    AIVERSE_TEST_CHECK(glsl.find("aiverseEncodeFeedback")!=std::string::npos&&
                       msl.find("aiverse_encode_feedback")!=std::string::npos);
}
}
int main(){
    try{projection();receiver();}
    catch(const std::exception& e){std::fprintf(stderr,"Sun VSM receiver feedback: %s\n",e.what());return 1;}
    std::puts("Sun VSM stable projection and receiver selection contract OK");return 0;
}
