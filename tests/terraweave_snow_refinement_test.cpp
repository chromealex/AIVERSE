#include "engine/world/TerraWeaveSnowRefinement.h"
#include "AlwaysCheck.h"
#include <algorithm>
#include <cstdio>
#include <map>
#include <set>
#include <limits>
using namespace nemi::terraweave;
using Edge=std::pair<uint32_t,uint32_t>;
static uint64_t random64(uint64_t& r){r^=r<<13;r^=r>>7;r^=r<<17;return r;}
int main(){
    uint64_t meshes=0,triangles=0;
    for(uint32_t base:{2u,3u,4u,5u,9u,17u,33u,65u})for(uint32_t ratio=2;ratio<=8;++ratio){
        const uint32_t fine=(base-1)*ratio+1,end=fine-1;
        if(fine>129)continue;
        for(uint8_t mask=0;mask<=snowAllEdges;++mask){
            std::map<Edge,uint32_t> edges;
            uint64_t area=0,count=0;
            NEMI_TEST_CHECK(visitSnowNestedTriangles(base,fine,mask,[&](SnowGridTriangle t){
                NEMI_TEST_CHECK(t.a<fine*fine&&t.b<fine*fine&&t.c<fine*fine);
                const int ax=int(t.a%fine),az=int(t.a/fine),bx=int(t.b%fine),bz=int(t.b/fine),cx=int(t.c%fine),cz=int(t.c/fine);
                const int cross=(bz-az)*(cx-ax)-(bx-ax)*(cz-az);NEMI_TEST_CHECK(cross>0);
                area+=uint32_t(cross);++count;
                for(const auto& e:{Edge{t.a,t.b},Edge{t.b,t.c},Edge{t.c,t.a}})++edges[std::minmax(e.first,e.second)];
            }));
            NEMI_TEST_CHECK(count==snowNestedTriangleCount(base,fine,mask)&&area==2ull*end*end);
            std::set<Edge> boundary;
            const auto add=[&](uint8_t bit){
                const uint32_t step=(mask&bit)?1:ratio;
                for(uint32_t p=0;p<end;p+=step){
                    const auto vertex=[&](uint32_t i){
                        if(bit==snowEdgeWest)return i*fine;
                        if(bit==snowEdgeEast)return i*fine+end;
                        if(bit==snowEdgeSouth)return i;
                        return end*fine+i;
                    };
                    boundary.emplace(vertex(p),vertex(p+step));
                }
            };
            for(uint8_t bit=1;bit<=8;bit<<=1)add(bit);
            for(const auto& [edge,n]:edges){NEMI_TEST_CHECK(n==1||n==2);if(n==1)NEMI_TEST_CHECK(boundary.erase(edge)==1);}
            NEMI_TEST_CHECK(boundary.empty());++meshes;triangles+=count;
        }
    }
    SnowRefinementConfig cfg;cfg.factor=4;cfg.reservedIdsPerTile=2048;cfg.maxMarkedTiles=4096;
    SnowRefinementPlan p;NEMI_TEST_CHECK(initSnowRefinementPlan(9,16,cfg,p));
    NEMI_TEST_CHECK(p.tile(0,0).resolution==9);
    NEMI_TEST_CHECK(markSnowRefinementRect(p,1550,700,1650,900)&&p.valid());
    NEMI_TEST_CHECK(p.tile(0,0)==(SnowRefinedTile{33,snowEdgeEast}));
    NEMI_TEST_CHECK(p.tile(1,0)==(SnowRefinedTile{33,snowEdgeWest}));
    NEMI_TEST_CHECK(p.tile(0,1).resolution==9);
    NEMI_TEST_CHECK(markSnowRefinementRect(p,-1,-1,1,1)&&p.valid());
    NEMI_TEST_CHECK(p.tile(-1,-1).fineEdges==(snowEdgeEast|snowEdgeNorth));
    auto invalid=p;std::erase_if(invalid.marked,[](const SnowMarkedTile& t){return t.x==1&&t.z==0;});NEMI_TEST_CHECK(!invalid.valid());
    uint64_t rng=0x5ca7a9ce17ull,plans=0;
    for(int k=0;k<2000;++k){
        SnowRefinementPlan plan;NEMI_TEST_CHECK(initSnowRefinementPlan(9,16,cfg,plan));
        for(int i=0;i<20;++i){
            const int64_t x=int64_t(random64(rng)%64000)-32000,z=int64_t(random64(rng)%64000)-32000;
            const int64_t w=int64_t(random64(rng)%3201),h=int64_t(random64(rng)%3201);
            NEMI_TEST_CHECK(markSnowRefinementRect(plan,x,z,x+w,z+h));
        }
        NEMI_TEST_CHECK(plan.valid());++plans;
    }
    SnowRefinementPlan extreme;NEMI_TEST_CHECK(initSnowRefinementPlan(9,16,cfg,extreme));
    NEMI_TEST_CHECK(markSnowRefinementRect(extreme,std::numeric_limits<int64_t>::min(),0,-100000001,10));
    NEMI_TEST_CHECK(extreme.marked.empty());
    NEMI_TEST_CHECK(!markSnowRefinementRect(extreme,-100000000,-100000000,100000000,100000000));
    cfg.reservedIdsPerTile=2047;NEMI_TEST_CHECK(!initSnowRefinementPlan(9,16,cfg,extreme));
    NEMI_TEST_CHECK(!visitSnowNestedTriangles(9,32,0,[](auto){}));
    std::printf("Snow refinement PASS: %llu stitched meshes, %llu triangles, %llu randomized plans, exact shared boundary and area\n",(unsigned long long)meshes,(unsigned long long)triangles,(unsigned long long)plans);
}
