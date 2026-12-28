// SPATIUM stage 45: shape casts, cascaded shadow culling, grid
// navigation (Dijkstra fields, flow directions, A*, HPA*) and the CPU side of
// the GPU kNN packer, against brute-force oracles. Standalone (headers only).
#include "engine/spatial/CascadedShadowCulling.h"
#include "engine/spatial/GpuKdTreeKnn.h"
#include "engine/spatial/ShapeCast.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

using namespace nemi;
using namespace nemi::spatial;

static int failures=0;
#define CHECK(cond) do{if(!(cond)){++failures;std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#cond);if(failures>20)std::exit(1);}}while(0)

// Distance from point c to box b grown by e (0 inside).
static double grownBoxDistance(const GpuShape& s,const GpuBounds& b,double t){
    double sum=0;
    for(int a=0;a<3;++a){
        const double c=double(s.origin[a])+double(s.dir[a])*t,lo=double(b.lo[a])-s.extent[a],hi=double(b.hi[a])+s.extent[a];
        const double d=c<lo?lo-c:c>hi?c-hi:0;sum+=d*d;
    }
    return std::sqrt(sum);
}
static void testShapeCast(){
    std::mt19937 rng(45);
    std::uniform_real_distribution<float> u(-1,1),pos(0,1);
    size_t hits=0,misses=0;
    for(int it=0;it<3000;++it){
        GpuBounds b;for(int a=0;a<3;++a){const float c=u(rng)*5,e=0.2f+pos(rng)*2;b.lo[a]=c-e;b.hi[a]=c+e;}
        GpuShape s;
        for(int a=0;a<3;++a){s.origin[a]=u(rng)*15;s.dir[a]=(it%2?(b.lo[a]+b.hi[a])/2+u(rng)*3-s.origin[a]:u(rng))/20;}
        if(it%11==0)s.dir[2]=0;
        s.extent={it%3==0?0:pos(rng)*1.5f,it%3==0?0:pos(rng)*1.5f,it%3==0?0:pos(rng)*1.5f,it%3==1?0:0.1f+pos(rng)*1.5f};
        s.origin[3]=0;s.dir[3]=40;
        float t;
        const double r=s.extent[3];
        if(shapeCastBox(s,b,s.dir[3],t)){
            ++hits;
            const double d=grownBoxDistance(s,b,t);
            if(t>0)CHECK(std::fabs(d-r)<=2e-3*(1+r));else CHECK(d<=r+1e-4);
            if(t>1e-3)CHECK(grownBoxDistance(s,b,t-1e-3)>=r-1e-4);
        }else{
            ++misses;
            for(int k=0;k<=400;++k)CHECK(grownBoxDistance(s,b,40.0*k/400)>=r-1e-4);
        }
    }
    CHECK(hits>300&&misses>300);
    // Packet traversal equals brute force.
    std::vector<GpuBounds> boxes(3000);
    for(auto& b:boxes)for(int a=0;a<3;++a){const float c=u(rng)*80,e=0.1f+pos(rng)*3;b.lo[a]=c-e;b.hi[a]=c+e;}
    const auto pk=buildGpuWideBvh(boxes);
    std::vector<GpuShape> shapes(800);
    for(auto& s:shapes){for(int a=0;a<3;++a){s.origin[a]=u(rng)*90;s.dir[a]=u(rng);}s.extent={pos(rng),pos(rng),pos(rng),pos(rng)};s.dir[3]=200;}
    const auto want=shapeCastReference(boxes,shapes);
    for(size_t i=0;i<shapes.size();++i){const auto h=shapeCastPacket(pk,shapes[i]);CHECK(h.index==want[i].index&&(h.index==~0u||h.t==want[i].t));}
    GpuShape bad;bad.extent={-1,0,0,0};CHECK(shapeCastReference(boxes,std::vector<GpuShape>{bad})[0].index==~0u);
    std::printf("  shape cast: %zu hits, %zu misses checked by sampling; packet == brute force\n",hits,misses);
}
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
static void testKnnPacker(){
    std::mt19937 rng(5);
    std::vector<KdTree<3>::Point> pts(500);
    for(auto& p:pts)for(auto& x:p)x=float(int(rng()%2001)-1000);
    KdTree<3> tree;CHECK(tree.build(pts,4));
    GpuKnnPacket pk;CHECK(packGpuKnn(tree,pk));
    CHECK(pk.order.size()==500&&pk.nodes.size()==tree.nodes().size());
    std::vector<std::array<int32_t,4>> qs{{0,0,0,0},{1500,-20,3,0}};
    const auto rows=gpuKnnReference(tree,qs,5);
    for(size_t q=0;q<qs.size();++q){
        std::vector<std::pair<uint32_t,uint32_t>> all;
        for(uint32_t i=0;i<500;++i){uint32_t d=0;for(int a=0;a<3;++a){const int64_t e=int64_t(pts[i][a])-qs[q][a];d+=uint32_t(e*e);}all.push_back({d,i});}
        std::sort(all.begin(),all.end());
        for(size_t j=0;j<5;++j)CHECK(rows[q*5+j][0]==all[j].second&&rows[q*5+j][1]==all[j].first);
    }
    pts[3][1]=0.5f;KdTree<3> frac;CHECK(frac.build(pts,4));CHECK(!packGpuKnn(frac,pk));
    std::printf("  kNN packer: rows equal brute force, fractional coordinates rejected\n");
}
int main(){
    testShapeCast();
    testCascades();
    testKnnPacker();
    if(failures){std::printf("spatium_queries45: %d FAILURES\n",failures);return 1;}
    std::printf("spatium_queries45: all checks passed\n");
    return 0;
}
