#include <aiverselib/algorithms/AdaptiveSpatial.h>
#include "engine/spatial/GpuGridTypes.h"
#include <cstdlib>
#include <iostream>
#include <limits>

static void check(bool ok) {
    if(!ok){std::cerr<<"SPATIUM grid parity failure\n";std::exit(1);}
}

template<size_t N> static void integerGrid() {
    using Index=aiverse::lib::algorithms::AdaptiveSpatial<N>;
    using Backend=typename Index::Backend;
    using Multi=typename Index::MultiGrid;
    using Bounds=typename Index::Bounds;
    using Entry=typename Index::Entry;
    std::vector<Entry> rows;
    constexpr int64_t lo=std::numeric_limits<int64_t>::min();
    constexpr int64_t hi=std::numeric_limits<int64_t>::max();
    for(uint64_t id=0;id<512;++id) {
        Bounds b{};
        const int64_t extent=int64_t(1)<<(id%15);
        for(size_t a=0;a<N;++a) {
            b.min[a]=int64_t((id*(17+3*a))%4096)-2048;
            b.max[a]=b.min[a]+extent;
        }
        rows.push_back({id,b});
    }
    Bounds extreme{};
    extreme.min.fill(lo);extreme.max.fill(hi);
    rows.push_back({999,extreme});
    typename Index::Config config{};
    config.backend=Backend::HierarchicalGrid;config.cellSize=8;config.gridLevels=12;
    Index index,reference;
    index.build(rows,config);
    config.backend=Backend::Flat;
    reference.build(rows,config);
    std::vector<uint64_t> actual,expected;
    auto compare=[&] {
        for(int64_t x=-3000;x<3000;x+=71) {
            Bounds q{};
            q.min.fill(x);q.max.fill(x+150);
            index.query(q,actual);reference.query(q,expected);
            check(actual==expected);
        }
        index.query(extreme,actual);reference.query(extreme,expected);
        check(actual==expected);
    };
    compare();
    rows[0].bounds=extreme;
    rows.back().bounds.min.fill(-2);rows.back().bounds.max.fill(2);
    const Entry changes[]={rows[0],rows.back()};
    check(index.update(changes).changedEntries==2);
    check(index.update(changes).changedEntries==0);
    reference.build(rows,config);compare();
    config.backend=Backend::Auto;config.localQueries=true;config.preferHierarchicalGrid=true;
    index.build(rows,config);
    check(index.backend()==Backend::HierarchicalGrid);
    compare();

    Multi grid(8,3);
    typename Multi::Bounds small{},large{};
    small.min.fill(-1);small.max.fill(1);
    large.min.fill(lo);large.max.fill(hi);
    grid.upsert(1,small);check(grid.levelOf(1)==0);
    grid.upsert(2,large);check(grid.overflowCount()==1);
    check(grid.updateExisting(1,large)&&grid.overflowCount()==2);
    check(grid.updateExisting(2,small)&&grid.levelOf(2)==0);
    check(grid.erase(1)&&!grid.erase(1)&&grid.overflowCount()==0);
    grid.query(small,actual);check(actual==std::vector<uint64_t>{2});
}

static void floatGrid() {
    using namespace aiverse::spatial;
    std::vector<GpuBounds> rows;
    for(uint32_t i=0;i<513;++i) {
        float x=float(int(i%33)-16)*100.f;
        float y=float(i/33)*100.f;
        float e=float(1u<<(i%12));
        rows.push_back({{x,y,-e,0},{x+e,y+e,e,0}});
    }
    for(uint32_t i=0;i<130;++i)rows.push_back({{0,0,0,0},{1,1,1,0}});
    rows.push_back({{2,0,0,0},{1,0,0,0}});
    rows.push_back({{std::numeric_limits<float>::quiet_NaN(),0,0,0},{1,1,1,0}});
    rows.push_back({{-1e15f,-1e15f,-1e15f,0},{1e15f,1e15f,1e15f,0}});
    auto grid=buildGpuGrid(rows,{8,12});
    check(grid.entries.size()==rows.size());
    std::vector<uint32_t> seen(rows.size());
    size_t cursor=0;
    for(const auto& block:grid.blocks) {
        check(block.info[0]==cursor&&block.info[1]>0&&block.info[1]<=kGridBlockSize);
        for(uint32_t j=0;j<block.info[1];++j) {
            const auto& e=grid.entries[cursor+j];
            check(e.info[0]<rows.size());
            ++seen[e.info[0]];
            if(!block.info[2])for(size_t a=0;a<3;++a)
                check(block.bounds.lo[a]<=e.bounds.lo[a]&&block.bounds.hi[a]>=e.bounds.hi[a]);
            else check(!validGpuBounds(e.bounds));
        }
        cursor+=block.info[1];
    }
    check(cursor==rows.size());
    for(auto count:seen)check(count==1);
    bool reduced=false;
    for(int q=-16;q<=16;++q) {
        GpuQueryParams p{};
        p.info[0]=uint32_t(rows.size());
        const float x=float(q)*100.f;
        p.box={{x,-1,-1,0},{x+50,150,50,0}};
        for(auto mode:{QueryMode::Aabb,QueryMode::Frustum}) {
            p.info[1]=uint32_t(mode);
            p.info[2]=mode==QueryMode::Frustum?6u:0u;
            p.planes={{{1,0,0,-x},{-1,0,0,x+50},{0,1,0,1},
                       {0,-1,0,150},{0,0,1,1},{0,0,-1,50}}};
            check(validGpuQuery(p));
            std::vector<uint32_t> expected,actual;
            for(uint32_t i=0;i<rows.size();++i)
                if(gpuQueryVisible(rows[i],p))expected.push_back(i);
            size_t tested=0;
            for(const auto& block:grid.blocks) {
                if(!gridBlockVisible(block,p))continue;
                tested+=block.info[1];
                for(uint32_t j=0;j<block.info[1];++j) {
                    const auto& e=grid.entries[block.info[0]+j];
                    if(gpuQueryVisible(e.bounds,p))actual.push_back(e.info[0]);
                }
            }
            std::sort(actual.begin(),actual.end());
            check(actual==expected);
            reduced|=tested<rows.size();
        }
    }
    check(reduced);
    auto empty=buildGpuGrid(std::span<const GpuBounds>{});
    check(empty.entries.empty()&&empty.blocks.empty());
}
int main() {
    integerGrid<2>();integerGrid<3>();floatGrid();
    std::cout<<"SPATIUM hierarchical grid CPU/packet parity PASS\n";
}
