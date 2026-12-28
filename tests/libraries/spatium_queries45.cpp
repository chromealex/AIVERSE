// SPATIUM stage 45: cascaded shadow culling
// against brute-force oracles. Standalone (headers only).
#include "engine/spatial/CascadedShadowCulling.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

using namespace nemi;
using namespace nemi::spatial;

static int failures=0;
#define CHECK(cond) do{if(!(cond)){++failures;std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#cond);if(failures>20)std::exit(1);}}while(0)

static void testCascades(){
    const auto s=practicalCascadeSplits(0.5f,500,4,0.8f);
    CHECK(s.size()==5&&s.front()==0.5f&&s.back()==500.f);
    for(size_t i=1;i<s.size();++i)CHECK(s[i]>s[i-1]);
    ShadowCamera cam;cam.eye={0,20,0};cam.forward={1,-0.3f,0.2f};cam.nearZ=0.5f;cam.farZ=500;
    const CascadedShadowCull csm(cam,{0.3f,-1,0.1f},4);
    CHECK(csm.cascades().size()==4);
    std::mt19937 rng(3);std::uniform_real_distribution<float> u(-1,1);
    size_t inside=0;
    for(int it=0;it<20000;++it){
        // A caster box around a point inside cascade c's slice must keep bit c.
        const uint32_t c=uint32_t(it%4);
        const auto& cs=csm.cascades()[c];
        const float z=cs.nearZ+(cs.farZ-cs.nearZ)*(0.5f+0.5f*u(rng));
        const auto corners=cameraSliceCorners(cam,z,z);
        const float a=0.5f+0.5f*u(rng),b=0.5f+0.5f*u(rng);
        std::array<float,3> p{};
        for(int k=0;k<3;++k)p[k]=(corners[0][k]*(1-a)+corners[1][k]*a)*(1-b)+(corners[2][k]*(1-a)+corners[3][k]*a)*b;
        const uint32_t m=csm.casterMask({p[0]-0.1f,p[1]-0.1f,p[2]-0.1f},{p[0]+0.1f,p[1]+0.1f,p[2]+0.1f});
        CHECK(m&(1u<<c));inside+=(m>>c)&1u;
        // Equal to the per-cascade DirectionalShadowCull.
        const std::array<float,3> lo{p[0]+u(rng)*50,p[1]+u(rng)*50,p[2]+u(rng)*50},hi{lo[0]+2,lo[1]+2,lo[2]+2};
        uint32_t want=0;for(size_t k=0;k<4;++k)if(csm.cascades()[k].cull.needed(lo,hi))want|=1u<<k;
        CHECK(csm.casterMask(lo,hi)==want);
    }
    // Texel snapping: a sub-texel camera move keeps the cascade centre.
    ShadowCamera moved=cam;moved.eye[0]+=1e-4f;
    const CascadedShadowCull csm2(moved,{0.3f,-1,0.1f},4);
    size_t stable=0;for(size_t k=0;k<4;++k)stable+=csm.cascades()[k].centre[0]==csm2.cascades()[k].centre[0];
    CHECK(stable>=3);
    std::printf("  cascades: %zu in-slice casters kept, masks equal per-cascade culling\n",inside);
}
int main(){
    testCascades();
    if(failures){std::printf("spatium_queries45: %d FAILURES\n",failures);return 1;}
    std::printf("spatium_queries45: all checks passed\n");
    return 0;
}
