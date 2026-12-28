#pragma once
// SPATIUM GPU twins: box tree queries, multi-level hash grid queries and
// continuous collision (swept contacts), each against its CPU reference.
#include "spatium_gpu45_common.h"
#include <algorithm>
#include "engine/spatial/GpuHierarchicalGrid.h"
#include "engine/spatial/GpuBoxTree.h"
#include "engine/spatial/GpuSweptContacts.h"

namespace nemi::spatial::test47 {
using test45::Buffers;using test45::Rng;using test45::require;using test45::submit;
using Box=std::array<std::array<int32_t,4>,2>;

inline std::vector<uint32_t> rowsFromCpu(const std::vector<std::vector<uint32_t>>& lists,uint32_t cap){
    std::vector<uint32_t> rows(lists.size()*(cap+1),0);
    for(std::size_t q=0;q<lists.size();++q){
        rows[q*(cap+1)]=uint32_t(lists[q].size());
        for(std::size_t k=0;k<lists[q].size()&&k<cap;++k)rows[q*(cap+1)+1+k]=lists[q][k];
    }
    return rows;
}
inline std::vector<Box> randomQueries(Rng& r,uint32_t count,int32_t extent,int32_t maxSize){
    std::vector<Box> qs(count);
    for(auto& q:qs)for(int a=0;a<3;++a){q[0][a]=r.range(-extent,extent);q[1][a]=q[0][a]+r.range(0,maxSize);}
    return qs;
}

inline void boxTreeCase(gfx::Device& d,GpuBoxTree& gq,uint32_t n,uint32_t queries,int32_t extent,int32_t size,uint32_t seed){
    Rng r(seed);
    std::vector<fledge::SpaceBox> boxes;
    for(uint32_t id=0;id<n;++id){
        fledge::SpaceBox b{id*3+1,{},{}};
        for(size_t a=0;a<3;++a){b.low[a]=r.range(-extent,extent);b.high[a]=b.low[a]+r.range(0,size);}
        boxes.push_back(b);
    }
    GpuBoxTreePacket pk;require(packGpuBoxes(boxes,pk),"pack box tree",d);
    const auto qs=randomQueries(r,queries,extent,size*4);
    const uint32_t cap=256;
    std::vector<std::vector<uint32_t>> want(queries);
    for(uint32_t q=0;q<queries;++q)
        for(const auto& b:boxes){
            bool meet=true;
            for(size_t a=0;a<3;++a)meet=meet&&b.low[a]<=qs[q][1][a]&&b.high[a]>=qs[q][0][a];
            if(meet)want[q].push_back(uint32_t(b.id));
        }
    Buffers bf(d);
    auto nodes=bf.upload(pk.nodes),children=bf.upload(pk.children),entries=bf.upload(pk.entries),qb=bf.upload(qs);
    auto rows=bf.upload(std::vector<uint32_t>(size_t(queries)*(cap+1),0));   // unused slots stay 0
    GpuBoxTreeParams p{};p.info={queries,cap,uint32_t(pk.nodes.size()),0};
    submit(d,[&]{return gq.query(d,nodes,children,entries,qb,rows,p);});
    require(bf.read<uint32_t>(rows,size_t(queries)*(cap+1))==rowsFromCpu(want,cap),"GPU box tree equals a look at every box n="+std::to_string(n),d);
}
inline void runBoxTree(gfx::Device& d){
    if(!GpuBoxTree::supported(d)){std::cout<<"SPATIUM GPU box tree SKIP (unsupported)\n";return;}
    GpuBoxTree q;require(q.initialize(d),"compile box tree kernel",d);
    boxTreeCase(d,q,1,16,10,3,1);
    boxTreeCase(d,q,500,512,1000,40,2);
    boxTreeCase(d,q,20000,2048,100000,800,3);
    boxTreeCase(d,q,8000,1024,60,6,4);                // dense overlaps, many results
    q.shutdown(d);
    std::cout<<"SPATIUM GPU box tree parity PASS\n";
}

inline void gridCase(gfx::Device& d,GpuHierarchicalGrid& gq,uint32_t n,uint32_t queries,int32_t extent,int64_t base,uint32_t seed){
    Rng r(seed);
    lib::algorithms::HierarchicalSpatial<3,uint32_t> g(base,10);
    for(uint32_t id=0;id<n;++id){
        const int32_t size=(1<<int(r.next()%14))-1;
        std::array<int64_t,3> lo{},hi{};
        for(int a=0;a<3;++a){lo[a]=r.range(-extent,extent);hi[a]=lo[a]+r.range(0,size);}
        g.upsert(id*7+2,{lo,hi});
    }
    for(uint32_t k=0;k<n/5;++k)g.erase((r.next()%n)*7+2);
    g.upsert(1,{{INT32_MIN,0,0},{INT32_MAX,0,0}});
    GpuHGridPacket pk;require(packGpuHierarchicalGrid(g,pk),"pack multi-level grid",d);
    const uint32_t cap=512;
    std::vector<Box> qs(queries);
    for(uint32_t q=0;q<queries;++q){
        const int32_t size=(1<<int(q%15))-1;
        for(int a=0;a<3;++a){qs[q][0][a]=r.range(-extent,extent);qs[q][1][a]=qs[q][0][a]+r.range(0,size);}
    }
    std::vector<std::vector<uint32_t>> want(queries);
    for(uint32_t q=0;q<queries;++q)
        g.query({{qs[q][0][0],qs[q][0][1],qs[q][0][2]},{qs[q][1][0],qs[q][1][1],qs[q][1][2]}},want[q]);
    Buffers bf(d);
    GpuHGridBuffers b{bf.upload(pk.levels),bf.upload(pk.cells),bf.upload(pk.cellEntries),bf.upload(pk.entries),
                      bf.upload(pk.scan),{},{}};
    // Batches keep each submission short: Adreno (Galaxy A05s) resets the GPU
    // queue when one submission runs ~2 s, and the 2048-query case took that long.
    const uint32_t kBatch=256;
    std::vector<uint32_t> rows;rows.reserve(size_t(queries)*(cap+1));
    for(uint32_t s=0;s<queries;s+=kBatch){
        const uint32_t m=std::min(kBatch,queries-s);
        b.queries=bf.upload(std::vector<Box>(qs.begin()+s,qs.begin()+s+m));
        b.rows=bf.upload(std::vector<uint32_t>(size_t(m)*(cap+1),0));
        GpuHGridParams p{};p.info={m,cap,uint32_t(pk.levels.size()),uint32_t(pk.scan.size())};
        submit(d,[&]{return gq.query(d,b,p);});
        const auto part=bf.read<uint32_t>(b.rows,size_t(m)*(cap+1));
        rows.insert(rows.end(),part.begin(),part.end());
    }
    require(rows==rowsFromCpu(want,cap),
            "GPU multi-level grid equals HierarchicalSpatial::query n="+std::to_string(n),d);
}
inline void runHierarchicalGrid(gfx::Device& d){
    if(!GpuHierarchicalGrid::supported(d)){std::cout<<"SPATIUM GPU multi-level grid SKIP (unsupported)\n";return;}
    GpuHierarchicalGrid q;require(q.initialize(d),"compile multi-level grid kernel",d);
    gridCase(d,q,10,32,100,4,1);
    gridCase(d,q,3000,1024,20000,16,2);
    gridCase(d,q,12000,2048,4000,8,3);
    q.shutdown(d);
    std::cout<<"SPATIUM GPU multi-level grid parity PASS (bit-identical to HierarchicalSpatial::query)\n";
}

inline void sweptCase(gfx::Device& d,GpuSweptContacts& gs,uint32_t movers,uint32_t statics,int32_t extent,int32_t speed,uint32_t seed,std::size_t& contacts){
    Rng r(seed);
    std::vector<fledge::MovingBox> bodies(movers);
    for(uint32_t m=0;m<movers;++m){
        auto& b=bodies[m];b.box.id=m;
        for(size_t a=0;a<3;++a){
            b.box.low[a]=r.range(-extent,extent);b.box.high[a]=b.box.low[a]+r.range(0,40);
            b.by[a]=(r.next()%5==0)?0:r.range(-speed,speed);
        }
    }
    std::vector<fledge::SpaceBox> boxes(statics);
    for(uint32_t k=0;k<statics;++k){
        boxes[k].id=k;
        for(size_t a=0;a<3;++a){boxes[k].low[a]=r.range(-extent,extent);boxes[k].high[a]=boxes[k].low[a]+r.range(0,200);}
    }
    const auto want=fledge::boxContacts(bodies,boxes);require(bool(want),"swept scene",d);
    GpuSweptPacket pk;require(packGpuSwept(bodies,boxes,pk),"pack swept scene",d);
    const uint32_t cap=1024;
    Buffers bf(d);
    GpuSweptBuffers b{bf.upload(pk.tree.nodes),bf.upload(pk.tree.children),bf.upload(pk.tree.entries),bf.upload(pk.movers),
                      bf.make(size_t(movers)*(1+size_t(cap)*4)*4)};
    GpuSweptParams p{};p.info={movers,cap,pk.moverRoot,pk.staticRoot};
    submit(d,[&]{return gs.dispatch(d,b,p);});
    std::vector<fledge::BoxContact> got;
    require(gpuSweptGather(bf.read<uint32_t>(b.rows,size_t(movers)*(1+size_t(cap)*4)),movers,cap,got),"swept rows fit",d);
    require(got==*want,"GPU swept contacts equal fledge::boxContacts movers="+std::to_string(movers)+" ("+std::to_string(got.size())+
            " vs "+std::to_string(want->size())+")",d);
    contacts+=got.size();
}
inline void runSweptContacts(gfx::Device& d){
    if(!GpuSweptContacts::supported(d)){std::cout<<"SPATIUM GPU swept contacts SKIP (unsupported)\n";return;}
    GpuSweptContacts gs;require(gs.initialize(d),"compile swept contacts kernel",d);
    std::size_t contacts=0;
    sweptCase(d,gs,1,0,10,5,1,contacts);
    sweptCase(d,gs,64,16,300,200,2,contacts);
    sweptCase(d,gs,2000,500,20000,3000,3,contacts);
    sweptCase(d,gs,3000,0,2000,400,4,contacts);       // crowded movers, no statics
    sweptCase(d,gs,500,2000,8000,6000,5,contacts);    // fast movers through a static field
    sweptCase(d,gs,1500,300,400,150,6,contacts);      // dense: many pairs and static hits
    gs.shutdown(d);
    std::cout<<"SPATIUM GPU CCD parity PASS ("<<contacts<<" contacts, exact times bit-identical to the CPU)\n";
}

inline void runStage47(gfx::Device& d){
    runBoxTree(d);
    runHierarchicalGrid(d);
    runSweptContacts(d);
}
} // namespace nemi::spatial::test47
