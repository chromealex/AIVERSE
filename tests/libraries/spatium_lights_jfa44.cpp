// SPATIUM stage 44 CPU reference: Jump Flooding (Voronoi + unsigned distance), checked against brute force.
#include "engine/spatial/JumpFlood.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <set>

using namespace nemi::spatial;
static void check(bool ok,const char* what){if(!ok){std::cerr<<"SPATIUM stage 44 failure: "<<what<<"\n";std::exit(1);}}

namespace {
struct Rng {
    uint32_t s;
    uint32_t next(){s=s*1664525u+1013904223u;return s>>8;}
    double unit(){return double(next())/double(1u<<24);}
    double range(double a,double b){return a+(b-a)*unit();}
};

uint32_t seedDist2(uint32_t x,uint32_t y,uint32_t z,const GpuJumpFloodSeed& s){
    const uint32_t dx=x-s.cell[0],dy=y-s.cell[1],dz=z-s.cell[2];   // wraps, and so does the square: the same number
    return dx*dx+dy*dy+dz*dz;
}
void jumpFloodCase(const char* name,JumpFloodGrid g,uint32_t seedCount,uint32_t seed){
    Rng rng{seed};
    std::vector<GpuJumpFloodSeed> seeds(seedCount);
    for(auto& s:seeds)s.cell={rng.next()%g.nx,rng.next()%g.ny,rng.next()%g.nz,0};
    if(seedCount>4){
        seeds[seedCount-1]=seeds[1];                 // duplicate cell: smaller id wins
        seeds[2].cell={g.nx,0,0,0};                  // outside the grid: ignored
    }
    const auto exact=nearestSeedBruteForce(g,seeds);
    check(exact.valid,"brute force");
    if(seedCount>4)for(size_t i=0;i<exact.ids.size();++i)check(exact.ids[i]!=2&&exact.ids[i]!=seedCount-1,"ignored seeds");
    for(auto v:{JumpFloodVariant::Standard,JumpFloodVariant::OnePlus,JumpFloodVariant::PlusOne,JumpFloodVariant::PlusTwo}){
        const auto r=jumpFloodReference(g,seeds,v);
        check(r.valid&&r.ids.size()==g.cells()&&r.dist2.size()==g.cells(),"JFA result");
        for(uint32_t z=0,i=0;z<g.nz;++z)for(uint32_t y=0;y<g.ny;++y)for(uint32_t x=0;x<g.nx;++x,++i){
            check(r.ids[i]!=kJumpFloodNone,"full coverage");
            check(r.dist2[i]==seedDist2(x,y,z,seeds[r.ids[i]]),"dist2 of the chosen seed");
            check(r.dist2[i]>=exact.dist2[i],"JFA never beats the exact nearest");
        }
        for(uint32_t s=0;s<seedCount;++s){
            if(seeds[s].cell[0]>=g.nx||seeds[s].cell[1]>=g.ny||seeds[s].cell[2]>=g.nz)continue;
            const size_t i=seeds[s].cell[0]+size_t(g.nx)*(seeds[s].cell[1]+size_t(g.ny)*seeds[s].cell[2]);
            check(r.dist2[i]==0&&r.ids[i]==exact.ids[i],"seed cell keeps the smallest id");
        }
        const auto st=compareJumpFlood(r,exact);
        const char* vn=v==JumpFloodVariant::Standard?"JFA":v==JumpFloodVariant::OnePlus?"1+JFA":v==JumpFloodVariant::PlusOne?"JFA+1":"JFA+2";
        std::printf("  %s %ux%ux%u seeds=%u %-6s steps=%zu wrongDist=%llu (%.4f%%) wrongId=%llu maxErr=%.3f meanErr=%.6f cells\n",
                    name,g.nx,g.ny,g.nz,seedCount,vn,jumpFloodSteps(g,v).size(),(unsigned long long)st.wrongDistance,
                    100.0*st.errorRate(),(unsigned long long)st.wrongId,st.maxDistanceError,st.meanDistanceError);
        check(st.errorRate()<0.02,"JFA error rate below 2%");
    }
}

void jumpFlood(){
    check(jumpFloodSteps({256,256,1}).size()==8&&jumpFloodSteps({256,256,1}).front()==128,"steps 256");
    check(jumpFloodSteps({100,37,1})==std::vector<uint32_t>({64,32,16,8,4,2,1}),"steps non power of two");
    check(jumpFloodSteps({1,1,1}).empty(),"single cell: no step");
    check(jumpFloodSteps({8,8,8},JumpFloodVariant::OnePlus)==std::vector<uint32_t>({1,4,2,1}),"1+JFA");
    check(jumpFloodSteps({8,8,8},JumpFloodVariant::PlusTwo)==std::vector<uint32_t>({4,2,1,2,1}),"JFA+2");
    check(!validJumpFloodGrid({0,4,1})&&!validJumpFloodGrid({40000,1,1}),"grid validation");
    // Tie-break: cell 2 is equidistant from both seeds; the smaller id wins.
    const std::vector<GpuJumpFloodSeed> tie={{{4,0,0,0}},{{0,0,0,0}}};
    const auto t=jumpFloodReference({5,1,1},tie);
    check(t.ids==std::vector<uint32_t>({1,1,0,0,0})&&t.dist2==std::vector<uint32_t>({0,1,4,1,0}),"tie-break smaller id");
    check(nearestSeedBruteForce({5,1,1},tie).ids==t.ids,"tie-break brute force");
    const auto none=jumpFloodReference({4,4,1},{});
    check(none.valid&&none.ids[5]==kJumpFloodNone&&none.dist2[5]==kJumpFloodNone,"no seeds");
    const std::vector<GpuJumpFloodSeed> one={{{0,0,0,0}}};
    check(jumpFloodReference({1,1,1},one).ids==std::vector<uint32_t>({0}),"single cell");
    std::printf("SPATIUM jump flood CPU error statistics (JFA vs brute-force exact nearest):\n");
    jumpFloodCase("2D",{256,256,1},64,3);
    jumpFloodCase("2D",{100,37,1},300,5);
    jumpFloodCase("2D",{512,128,1},1000,9);
    jumpFloodCase("3D",{40,40,40},50,11);
    jumpFloodCase("3D",{33,17,9},200,13);
    std::printf("SPATIUM jump flood CPU PASS\n");
}
} // namespace

int main(){
    jumpFlood();
    return 0;
}
