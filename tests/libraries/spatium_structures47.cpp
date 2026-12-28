// SPATIUM stage 47: the CPU side of the multi-level grid GPU packing (a CPU replay
// of the kernel's cell walk equals HierarchicalSpatial::query).
#include "engine/spatial/GpuHierarchicalGrid.h"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <random>
#include <vector>

using namespace nemi::spatial;

static int failures=0;
#define CHECK(cond) do{if(!(cond)){++failures;std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#cond);if(failures>20)std::exit(1);}}while(0)

static std::vector<uint32_t> replayGrid(const GpuHGridPacket& pk,const std::array<int32_t,4>& lo,const std::array<int32_t,4>& hi){
    std::vector<uint32_t> out;
    auto ov=[&](const GpuHGridEntry& e){for(int a=0;a<3;++a)if(e.hi[a]<lo[a]||hi[a]<e.lo[a])return false;return true;};
    auto fl=[](int64_t v,int64_t s){return gpuHGridFloor(v,s);};
    for(const auto& L:pk.levels){
        const int64_t s=L.info[0];
        std::array<int64_t,3> a{},b{};bool empty=false;
        for(int k=0;k<3;++k){a[k]=std::max<int64_t>(fl(lo[k],s),L.cmin[k]);b[k]=std::min<int64_t>(fl(hi[k],s),L.cmax[k]);if(a[k]>b[k])empty=true;}
        if(empty)continue;
        for(uint32_t c=L.info[1];c<L.info[1]+L.info[2];++c){
            const auto& cell=pk.cells[c];
            bool in=true;for(int k=0;k<3;++k)if(cell.key[k]<a[k]||cell.key[k]>b[k])in=false;
            if(!in)continue;
            for(uint32_t j=cell.info[0];j<cell.info[0]+cell.info[1];++j){
                const auto& e=pk.entries[pk.cellEntries[j]];
                if(!ov(e))continue;
                bool rep=true;
                for(int k=0;k<3;++k)if(fl(std::max(lo[k],e.lo[k]),s)!=cell.key[k])rep=false;
                if(rep)out.push_back(e.info[0]);
            }
        }
    }
    for(uint32_t j:pk.scan)if(ov(pk.entries[j]))out.push_back(pk.entries[j].info[0]);
    std::sort(out.begin(),out.end());
    return out;
}

static void testGridPacking(){
    std::mt19937 rng(4747);
    for(int64_t base:{int64_t(4),int64_t(32)}){
        nemi::lib::algorithms::HierarchicalSpatial<3,uint32_t> g(base,12);
        std::uniform_int_distribution<int64_t> pos(-5000,5000);
        std::uniform_int_distribution<int> lvl(0,14);
        for(uint32_t id=0;id<3000;++id){
            const int64_t size=(int64_t(1)<<lvl(rng))-1;
            std::array<int64_t,3> lo{pos(rng),pos(rng),pos(rng)},hi{};
            for(int a=0;a<3;++a)hi[a]=lo[a]+int64_t(rng()%uint32_t(size+1));
            g.upsert(id,{lo,hi});
        }
        g.upsert(9000,{{INT32_MIN,INT32_MIN,INT32_MIN},{INT32_MAX,INT32_MAX,INT32_MAX}});
        std::size_t visited=0;
        g.visitEntries([&](std::size_t,int64_t,const uint32_t& id,const auto& b){++visited;CHECK(g.contains(id));(void)b;});
        CHECK(visited==g.size());
        GpuHGridPacket pk;CHECK(packGpuHierarchicalGrid(g,pk));
        CHECK(!pk.scan.empty());
        std::vector<uint32_t> want;
        for(int q=0;q<400;++q){
            const int64_t r=(int64_t(1)<<(q%16));
            std::array<int64_t,3> lo{pos(rng),pos(rng),pos(rng)},hi{};
            for(int a=0;a<3;++a)hi[a]=lo[a]+int64_t(rng()%uint32_t(r));
            g.query({lo,hi},want);
            const auto got=replayGrid(pk,{int32_t(lo[0]),int32_t(lo[1]),int32_t(lo[2]),0},{int32_t(hi[0]),int32_t(hi[1]),int32_t(hi[2]),0});
            CHECK(got==want);
        }
    }
}

int main(){
    testGridPacking();
    if(failures){std::fprintf(stderr,"spatium_structures47: %d failures\n",failures);return 1;}
    std::printf("spatium_structures47: the multi-level grid packing equals the query\n");
    return 0;
}
