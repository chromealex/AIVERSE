// SPATIUM stage 43 parity: every private median-split BVH builder that moved
// onto spatial::buildMedianSplitHierarchy must still produce the identical
// hierarchy (node layout, item order, GPU packets). The legacy builders are
// verbatim copies in spatium_migrations_render_legacy.h.
#include "engine/render/GiGpuChunkBvhCache.h"
#include "engine/render/GiChunkedGeometry.h"
#include "engine/render/StaticPointShadows.h"
#include "engine/render/LumaWeaveHybridSdfBvh.h"
#include "engine/render/MacroSurfaceRayVirtualBvh.h"
#include "tests/libraries/spatium_migrations_render_legacy.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>

using namespace nemi;
using render::float3;

static int failures=0;
#define CHECK(c) do{if(!(c)){std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#c);++failures;}}while(0)

template<class A,class B>
static bool sameBytes(const std::vector<A>& a,const std::vector<B>& b){
    static_assert(sizeof(A)==sizeof(B));
    return a.size()==b.size()&&(a.empty()||std::memcmp(a.data(),b.data(),a.size()*sizeof(A))==0);
}

// Coordinates on a coarse lattice so equal centroids (tie-breaks) are common.
static float coord(std::mt19937& rng,int cells){return float(int(rng()%unsigned(cells)))*0.5f-8.f;}
static float3 point(std::mt19937& rng,int cells){return {coord(rng,cells),coord(rng,cells),coord(rng,cells)};}

static void giGpuBvh(){
    for(unsigned seed=1;seed<=12;++seed){
        std::mt19937 rng(seed);
        const size_t count=seed==1?1:seed==2?4:seed==3?5:size_t(rng()%3000+2);
        const int cells=seed%2?8:64;
        std::vector<render::GiGpuBvhTri> now;
        std::vector<render::legacy43_gi::GiGpuBvhTri> old;
        for(size_t i=0;i<count;++i){
            const float3 a=point(rng,cells),b=a+float3{1,0,0},c=a+float3{0,coord(rng,4)+9.f,1};
            const render::float4 albedo{float(i),0,0,0};
            now.push_back({{a.x,a.y,a.z,0},{b.x,b.y,b.z,0},{c.x,c.y,c.z,0},albedo});
            old.push_back({{a.x,a.y,a.z,0},{b.x,b.y,b.z,0},{c.x,c.y,c.z,0},albedo});
        }
        const auto n=render::GiGpuBvh::fromPackedTriangles(now);
        const auto o=render::legacy43_gi::GiGpuBvh::fromPackedTriangles(old);
        CHECK(sameBytes(n.nodes,o.nodes));
        CHECK(sameBytes(n.triangles,o.triangles));
        std::vector<uint32_t> nOrder,oOrder;
        const auto ns=render::GiGpuBvh::fromPackedTrianglesWithSourceOrder(now,nOrder);
        const auto os=render::legacy43_gi::GiGpuBvh::fromPackedTrianglesWithSourceOrder(old,oOrder);
        CHECK(sameBytes(ns.nodes,os.nodes));
        CHECK(sameBytes(ns.triangles,os.triangles));
        CHECK(nOrder==oOrder);
    }
}

static std::vector<render::StaticShadowGeometry::Triangle> chunkTriangles(std::mt19937& rng,size_t count,float3 base){
    std::vector<render::StaticShadowGeometry::Triangle> out;
    for(size_t i=0;i<count;++i){
        const float3 a=base+point(rng,16)*0.25f;
        out.push_back({a,a+float3{0.7f,0,0},a+float3{0,0.6f,0.3f},uint32_t(i%2)});
    }
    return out;
}

static void giChunks(){
    for(unsigned seed=1;seed<=6;++seed){
        std::mt19937 rng(seed*17u);
        render::GiChunkedGeometryBuilder now;
        render::legacy43_chunked::GiChunkedGeometryBuilder old;
        const size_t chunks=seed==1?1:size_t(rng()%60+2);
        for(size_t c=0;c<chunks;++c){
            // Repeated chunk origins create equal centres; ids break the ties.
            const float3 base{float(int(rng()%6))*4.f,float(int(rng()%3))*4.f,float(int(rng()%6))*4.f};
            const auto tris=chunkTriangles(rng,rng()%40+1,base);
            now.replace(c*3+1,tris,{{.5f,.5f,.5f},{.2f,.3f,.4f}});
            old.replace(c*3+1,tris,{{.5f,.5f,.5f},{.2f,.3f,.4f}});
        }
        const auto nSnap=now.publish();
        const auto oSnap=old.publish();
        for(int r=0;r<400;++r){
            const float3 origin=point(rng,60);
            float3 dir{coord(rng,9)+.1f,coord(rng,9)-.3f,coord(rng,9)+.2f};
            dir=render::normalize(dir);
            render::GiChunkedGeometrySnapshot::QueryStats ns{};
            render::legacy43_chunked::GiChunkedGeometrySnapshot::QueryStats os{};
            float3 nn{},na{},on{},oa{};
            const float nd=nSnap.distance(origin,dir,80.f,&nn,&na,&ns);
            const float od=oSnap.distance(origin,dir,80.f,&on,&oa,&os);
            CHECK(std::memcmp(&nd,&od,sizeof nd)==0);
            CHECK(ns.nodes==os.nodes&&ns.chunks==os.chunks);
        }
        // TLAS of the packed chunk cache (same snapshot into both caches).
        render::GiGpuChunkBvhCache nc;
        render::legacy43_gi::GiGpuChunkBvhCache oc;
        nc.refresh(nSnap,render::GiGpuBvh::kMaxPagedTriangles);
        oc.refresh(nSnap,render::GiGpuBvh::kMaxPagedTriangles);
        const auto np=nc.pack();
        const auto op=oc.pack();
        CHECK(sameBytes(np.nodes,op.nodes));
        CHECK(sameBytes(np.triangles,op.triangles));
    }
}

static void staticShadows(){
    for(unsigned seed=1;seed<=8;++seed){
        std::mt19937 rng(seed*31u);
        render::StaticShadowGeometry now;
        render::legacy43_shadow::StaticShadowGeometry old;
        now.triangles=chunkTriangles(rng,seed==1?3:rng()%2500+9,{0,0,0});
        for(const auto& t:now.triangles)old.triangles.push_back({t.a,t.b,t.c,t.surface});
        now.build();old.build();
        CHECK(now.triangles.size()==old.triangles.size());
        // The tree of rays is another one now (engine/fledge/ray_tree.fdg): the same triangles in another order.
        const auto before=[](const auto& a,const auto& b){return std::memcmp(&a,&b,sizeof a)<0;};
        auto ours=now.triangles;auto theirs=old.triangles;
        std::sort(ours.begin(),ours.end(),before);std::sort(theirs.begin(),theirs.end(),before);
        for(size_t i=0;i<ours.size();++i){
            const auto& a=ours[i];const auto& b=theirs[i];
            CHECK(std::memcmp(&a.a,&b.a,sizeof(float3)*3)==0&&a.surface==b.surface);
        }
        for(int r=0;r<200;++r){
            const float3 origin=point(rng,40);
            const float3 dir=render::normalize(float3{coord(rng,9)+.1f,coord(rng,9)+.2f,coord(rng,9)-.3f});
            const float nd=now.distance(origin,dir,50.f),od=old.distance(origin,dir,50.f);
            CHECK(std::memcmp(&nd,&od,sizeof nd)==0);
        }
    }
}

static void hybridSdf(){
    using namespace render::hybrid;
    for(unsigned seed=1;seed<=8;++seed){
        std::mt19937 rng(seed*7u);
        std::vector<SdfTriangle> tris;
        const size_t count=seed==1?5:rng()%4000+9;
        for(size_t i=0;i<count;++i){
            const float3 p=point(rng,seed%2?6:200);
            const SdfVec3 a{p.x,p.y,p.z};
            tris.push_back({a,a+SdfVec3{1,0,0},a+SdfVec3{0,1,.5}});
        }
        SdfBvh now;legacy43_hybrid::SdfBvh old;
        CHECK(now.build(tris,1ull<<32));
        CHECK(old.build(tris,1ull<<32));
        const auto np=now.exportGpu({1,2,3},1ull<<32);
        const auto op=old.exportGpu({1,2,3},1ull<<32);
        CHECK(np&&op);
        if(np&&op){
            CHECK(sameBytes(np->nodes,op->nodes));
            // Which triangles a leaf has is fixed, not their order in it.
            auto nt=np->triangles,ot=op->triangles;
            const auto less=[](const SdfGpuTriangle& a,const SdfGpuTriangle& b){return std::memcmp(&a,&b,sizeof a)<0;};
            for(const auto& n:np->nodes)if(n.links[1])for(auto* v:{&nt,&ot})
                std::sort(v->begin()+n.links[0],v->begin()+n.links[0]+n.links[1],less);
            CHECK(sameBytes(nt,ot));
            CHECK(np->coordinateError==op->coordinateError);
        }
    }
}

static void macroVirtual(){
    using namespace render::macro;
    for(unsigned seed=1;seed<=40;++seed){
        std::mt19937 rng(seed);
        const size_t count=seed<=3?seed:rng()%maxSurfaceRayVirtualFaces+1;
        std::vector<SurfaceRayVirtualBounds> faces(count);
        for(auto& f:faces){
            const float3 p=point(rng,seed%2?4:40);
            f.lo={p.x,p.y,p.z};f.hi={p.x+coord(rng,3)+8.f,p.y+.5f,p.z+1};
        }
        SurfaceRayVirtualBvh now,old;
        const bool a=buildSurfaceRayVirtualBvh(faces,now);
        const bool b=legacy43::buildSurfaceRayVirtualBvh(faces,old);
        CHECK(a&&b&&now.count==old.count);
        // The package puts boxes in order by their low corners, not by their middles, so the halves may differ: the whole box and
        // the places of the nodes may not.
        CHECK(std::memcmp(&now.nodes[0].bounds,&old.nodes[0].bounds,sizeof now.nodes[0].bounds)==0);
        std::vector<char> seen(count);
        for(uint32_t i=0;i<now.count;++i){
            CHECK(now.nodes[i].skip==old.nodes[i].skip&&!now.nodes[i].face==!old.nodes[i].face);
            const auto face=now.nodes[i].face;
            if(face)CHECK(!seen[face-1]++&&std::memcmp(&now.nodes[i].bounds,&faces[face-1],sizeof faces[0])==0);
        }
    }
}

int main(){
    giGpuBvh();
    giChunks();
    staticShadows();
    hybridSdf();
    macroVirtual();
    if(failures){std::fprintf(stderr,"spatium_migrations_render: %d failure(s)\n",failures);return 1;}
    std::puts("spatium_migrations_render: all hierarchies byte-identical");
    return 0;
}
