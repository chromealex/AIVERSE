#include "engine/world/TerraWeaveSnowLattice.h"
#include "AlwaysCheck.h"
#include <cstdio>
#include <limits>
using namespace aiverse::terraweave;
struct Rect {int64_t minX,minZ,maxX,maxZ;};
static bool covered(const std::vector<Rect>& r,int64_t x,int64_t z){
    return std::any_of(r.begin(),r.end(),[&](const Rect& a){return x>=a.minX&&x<=a.maxX&&z>=a.minZ&&z<=a.maxZ;});
}
int main(){
    SnowHeightLattice a;a.originX=-1;a.originZ=-1;a.width=2;a.height=2;a.cellMetres=16;
    a.depthsCm={100,200,300,400};
    AIVERSE_TEST_CHECK(a.valid());AIVERSE_TEST_CHECK(a.offsetCm(-800,-800)==100);AIVERSE_TEST_CHECK(a.offsetCm(800,800)==400);
    AIVERSE_TEST_CHECK(a.offsetCm(0,0)==250);AIVERSE_TEST_CHECK(a.offsetCm(-1600,-800)==50);
    AIVERSE_TEST_CHECK(a.offsetCm(-2400,-800)==0);AIVERSE_TEST_CHECK(a.offsetCm(-2500,-800)==0);
    auto b=a;b.depthsCm[0]=0;
    auto dirty=snowLatticeDirty<Rect>(a,b);AIVERSE_TEST_CHECK(dirty&&dirty->size()==1);
    const auto rect=dirty->front();AIVERSE_TEST_CHECK(rect.minX==-2400&&rect.maxX==800&&rect.minZ==-2400&&rect.maxZ==800);
    uint32_t rng=0x65ef98ab;auto random=[&](){rng=rng*1664525u+1013904223u;return rng;};
    uint64_t checked=0,changed=0;
    for(int k=0;k<200;++k){
        SnowHeightLattice old;old.originX=int32_t(random()%21)-10;old.originZ=int32_t(random()%21)-10;
        old.width=8;old.height=7;old.cellMetres=int32_t(1+random()%64);
        old.depthsCm.resize(56);for(auto& v:old.depthsCm)v=uint16_t(random()%20001);
        auto next=old;for(int i=0;i<9;++i)next.depthsCm[random()%56]=uint16_t(random()%20001);
        const auto d=snowLatticeDirty<Rect>(old,next);AIVERSE_TEST_CHECK(d);
        const int64_t step=int64_t(old.cellMetres)*100;
        for(int i=0;i<2000;++i){
            const int64_t x=(int64_t(old.originX)-2)*step+int64_t(random()%uint64_t(12*step));
            const int64_t z=(int64_t(old.originZ)-2)*step+int64_t(random()%uint64_t(11*step));
            const auto v=old.offsetCm(x,z),w=next.offsetCm(x,z);
            AIVERSE_TEST_CHECK(v>=0&&v<=20000&&w>=0&&w<=20000);
            if(v!=w){AIVERSE_TEST_CHECK(covered(*d,x,z));++changed;}
            ++checked;
        }
        AIVERSE_TEST_CHECK(snowLatticeDirty<Rect>(old,old)->empty());
        ++next.originX;AIVERSE_TEST_CHECK(!snowLatticeDirty<Rect>(old,next));
    }
    SnowHeightLattice extreme;extreme.originX=std::numeric_limits<int32_t>::min();
    extreme.originZ=std::numeric_limits<int32_t>::max();extreme.width=1;extreme.height=1;
    extreme.cellMetres=std::numeric_limits<int32_t>::max();extreme.depthsCm={20000};
    auto zero=extreme;zero.depthsCm[0]=0;AIVERSE_TEST_CHECK(snowLatticeDirty<Rect>(extreme,zero));
    AIVERSE_TEST_CHECK(extreme.offsetCm(0,0)==0);
    AIVERSE_TEST_CHECK(extreme.offsetCm(std::numeric_limits<int64_t>::min(),0)==0);
    auto malformed=a;malformed.depthsCm.clear();AIVERSE_TEST_CHECK(malformed.offsetCm(0,0)==0);
    AIVERSE_TEST_CHECK(!snowLatticeDirty<Rect>(a,malformed));
    SnowHeightLattice checker;checker.width=128;checker.height=128;checker.depthsCm.assign(16384,0);
    auto patterned=checker;for(size_t i=0;i<patterned.depthsCm.size();++i)if(i%2==0)patterned.depthsCm[i]=1;
    AIVERSE_TEST_CHECK(!snowLatticeDirty<Rect>(checker,patterned));
    AIVERSE_TEST_CHECK(checked==400000&&changed>0);
    std::printf("Snow lattice PASS: %llu random samples, %llu changed covered by dirty halo; negative seams, melt, extreme extents, fragmentation\n",(unsigned long long)checked,(unsigned long long)changed);
}
