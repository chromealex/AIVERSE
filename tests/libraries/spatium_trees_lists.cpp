// SPATIUM SAH BVH + adaptive rebuild
// parity against brute force.
#include "engine/spatial/AdaptiveSpatial.h"
#include <limits>
#include <cstdlib>
#include <iostream>
#include <random>

using namespace nemi::lib::algorithms;
static void check(bool ok,const char* what){if(!ok){std::cerr<<"SPATIUM trees/lists failure: "<<what<<"\n";std::exit(1);}}
using Box=SpatialGrid<3,uint32_t>::Bounds;
using Row=BvhEntry<3,uint32_t>;
static bool overlap(const Box& a,const Box& b){for(size_t i=0;i<3;++i)if(a.max[i]<b.min[i]||b.max[i]<a.min[i])return false;return true;}
static Box around(std::array<int64_t,3> c,int64_t e){Box b;for(size_t i=0;i<3;++i){b.min[i]=c[i]-e;b.max[i]=c[i]+e;}return b;}
static std::vector<uint32_t> brute(const std::vector<Row>& rows,const Box& q){
    std::vector<uint32_t> out;for(const auto& r:rows)if(overlap(r.bounds,q))out.push_back(r.id);
    std::sort(out.begin(),out.end());return out;
}

static std::vector<Row> clustered(std::mt19937_64& rng,size_t n){
    std::vector<Row> rows;
    for(uint32_t i=0;i<n;++i){
        const int64_t cluster=int64_t(i%7)*100000;
        std::array<int64_t,3> c{cluster+int64_t(rng()%2000),int64_t(rng()%2000)+(i%3)*50000,int64_t(rng()%2000)};
        rows.push_back({i,around(c,int64_t(1+rng()%(i%40==0?3000:20)))});
    }
    return rows;
}

template<size_t W> static void sah(){
    std::mt19937_64 rng(3+W);
    auto rows=clustered(rng,4000);
    Bvh<3,uint32_t,W> median,sah;
    median.build(rows,4,BvhBuildPolicy::Median);
    sah.build(rows,4,BvhBuildPolicy::Sah);
    check(sah.cost()<median.cost(),"SAH tree cheaper than median on clustered data");
    std::vector<uint32_t> a,b;
    for(int q=0;q<500;++q){
        const auto& r=rows[rng()%rows.size()];
        const Box box=around({r.bounds.min[0],r.bounds.min[1],r.bounds.min[2]},int64_t(rng()%5000));
        sah.query(box,a);median.query(box,b);
        check(a==b&&a==brute(rows,box),"SAH query parity");
        std::array<int64_t,3> p{int64_t(rng()%700000),int64_t(rng()%120000),int64_t(rng()%3000)};
        sah.nearest(p,8,a);median.nearest(p,8,b);
        check(a==b,"SAH nearest parity");
    }
    std::vector<std::pair<uint32_t,uint32_t>> pa,pb;
    sah.selfPairs(pa);median.selfPairs(pb);
    check(pa==pb,"SAH self pairs parity");
    // Same input, same tree: deterministic build.
    Bvh<3,uint32_t,W> again;again.build(rows,4,BvhBuildPolicy::Sah);
    check(again.cost()==sah.cost()&&again.nodeCount()==sah.nodeCount(),"SAH deterministic");
}

static void adaptiveRebuild(){
    std::mt19937_64 rng(9);
    auto rows=clustered(rng,3000);
    AdaptiveSpatial3D<uint32_t> index;
    AdaptiveSpatial3D<uint32_t>::Config config;
    config.backend=AdaptiveSpatial3D<uint32_t>::Backend::Bvh4;
    config.bvhPolicy=BvhBuildPolicy::Sah;config.rebuildPercent=150;
    index.build(rows,config);
    bool rebuilt=false;
    std::vector<uint32_t> got;
    for(int frame=0;frame<30;++frame){
        // Scatter a growing fraction of rows far away: refits inflate nodes.
        std::vector<Row> changes;
        for(size_t i=size_t(frame)*100;i<size_t(frame)*100+100&&i<rows.size();++i){
            rows[i].bounds=around({int64_t(rng()%700000),int64_t(rng()%120000),int64_t(rng()%700000)},5);
            changes.push_back(rows[i]);
        }
        rebuilt|=index.update(changes).rebuilt;
        const Box q=around({int64_t(rng()%700000),int64_t(rng()%120000),int64_t(rng()%3000)},40000);
        index.query(q,got);
        check(got==brute(rows,q),"adaptive rebuild query parity");
    }
    check(rebuilt,"degraded BVH rebuilt");
}

int main(){
    sah<2>();sah<4>();sah<8>();
    adaptiveRebuild();
    std::cout<<"SPATIUM trees/lists OK\n";
}
