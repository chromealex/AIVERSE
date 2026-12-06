#pragma once
#include "engine/spatial/GpuMortonBvhBuild.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

namespace aiverse::spatial::test {
inline void mortonRequire(bool ok,const char* why,const gfx::Device& d) {
    if(!ok)throw std::runtime_error(std::string(why)+": "+d.lastError());
}
inline void runMorton(gfx::Device& d) {
    if(!GpuMortonBvhBuilder::supported(d)||!GpuWideBvhQuery::supported(d)){
        std::cout<<"OPTIONAL SKIP SPATIUM Morton capability\n";return;
    }
    GpuMortonBvhBuilder builder;
    GpuWideBvhQuery query;
    mortonRequire(builder.initialize(d)&&query.initialize(d),"compile Morton build/query kernels",d);
    constexpr uint32_t count=1025;
    const auto plan=planMortonBvh(count);
    const GpuBounds domain{{-1024,-1024,-1024,0},{1024,1024,1024,0}};
    std::vector<GpuBounds> rows(count);
    for(uint32_t i=0;i<count;++i){
        float x=float(int(i%17)-8)*128.f,y=float((i/17)%11)*32.f;
        if(i%5==0)x=y=0;
        rows[i]={{x,y,-1,0},{x+2,y+2,1,0}};
    }
    rows[0]={{2,0,0,0},{1,0,0,0}};
    rows[1].lo[0]=std::numeric_limits<float>::quiet_NaN();
    rows.back()={{-1e15f,-1e15f,-1e15f,0},{1e15f,1e15f,1e15f,0}};
    auto moved=rows;
    moved[0]={{800,200,0,0},{801,201,1,0}};
    moved.back()={{-900,-40,-10,0},{-899,-39,-9,0}};
    d.beginFrame(8,8);
    auto allocate=[&](size_t size,const void* data=nullptr){
        gfx::BufferDesc bd{};
        bd.type=gfx::BufferType::Storage;bd.size=size;bd.data=data;
        auto h=d.createBuffer(bd);
        mortonRequire(h.valid(),"allocate Morton buffer",d);
        return h;
    };
    GpuMortonBuffers b{
        allocate(rows.size()*sizeof(GpuBounds),rows.data()),
        allocate(rows.size()*sizeof(MortonKey)),allocate(rows.size()*sizeof(MortonKey)),
        allocate(size_t(plan.leaves)*sizeof(GpuWideNode)),
        allocate(rows.size()*sizeof(GpuGridEntry)),
        allocate(size_t(plan.nodes)*sizeof(GpuWideNode))};
    const auto movedSource=allocate(moved.size()*sizeof(GpuBounds),moved.data());
    const auto indices=allocate(rows.size()*sizeof(uint32_t));
    const auto counters=allocate(sizeof(GpuQueryCounters));
    GpuMortonPermutation permutation;
    GpuWideParams p{};
    p.query.info[0]=count;
    p.query.box={{-1,-50,-50,0},{90,300,50,0}};
    p.tree={plan.nodes,plan.roots,8,0};
    const GpuWideBuffers queryBuffers{b.nodes,b.entries,indices,counters};
    auto aliased=b;aliased.keysB=b.keysA;
    mortonRequire(!builder.build(d,aliased,count,domain,1,plan.buildWork,permutation)&&
                  !permutation.valid(),"reject alias",d);
    mortonRequire(!builder.build(d,b,count,domain,1,plan.buildWork-1,permutation)&&
                  !permutation.valid(),"reject insufficient work budget",d);
    mortonRequire(builder.build(d,b,count,domain,1,plan.buildWork,permutation)&&
                  permutation.valid(),"encode GPU Morton build",d);
    mortonRequire(query.dispatch(d,queryBuffers,p),"query built GPU BVH in same frame",d);
    d.endFrame();
    mortonRequire(d.waitForSubmittedGpuWork()&&d.gpuHealthy(),"GPU completion",d);
    std::vector<MortonKey> keys(count);
    mortonRequire(d.readBuffer(permutation.keys,keys.data(),keys.size()*sizeof(MortonKey)),
                  "diagnostic permutation readback",d);
    std::vector<uint8_t> seen(count);
    for(uint32_t i=0;i<count;++i){
        mortonRequire(keys[i].index<count&&!seen[keys[i].index]++,"unique permutation",d);
        if(i)mortonRequire(mortonLess(keys[i-1],keys[i]),"sorted permutation",d);
    }
    auto verify=[&](const std::vector<GpuBounds>& source){
        const auto expectedTree=buildMortonBvhCpu(source,keys);
        std::vector<GpuWideNode> actualNodes(plan.nodes);
        mortonRequire(d.readBuffer(b.nodes,actualNodes.data(),actualNodes.size()*sizeof(GpuWideNode)),
                      "diagnostic GPU node readback",d);
        for(size_t i=0;i<actualNodes.size();++i){
            const auto& a=actualNodes[i];const auto& e=expectedTree.nodes[i];
            mortonRequire(a.info==e.info,"node topology and bypass parity",d);
            if(!e.info[3])for(size_t axis=0;axis<3;++axis)
                mortonRequire(a.bounds.lo[axis]==e.bounds.lo[axis]&&
                              a.bounds.hi[axis]==e.bounds.hi[axis],"node bounds parity",d);
        }
        GpuQueryCounters stats{};
        mortonRequire(d.readBuffer(counters,&stats,sizeof stats),"diagnostic counters",d);
        std::vector<uint32_t> expected,actual(count);
        uint32_t invalid=0;
        for(uint32_t i=0;i<count;++i){
            if(!validGpuBounds(source[i]))++invalid;
            if(gpuQueryVisible(source[i],p.query))expected.push_back(i);
        }
        mortonRequire(stats.produced==expected.size()&&stats.invalidBounds==invalid&&
                      stats.reserved0==0,"query counter parity",d);
        if(stats.produced){
            mortonRequire(d.readBuffer(indices,actual.data(),actual.size()*sizeof(uint32_t)),
                          "diagnostic compacted indices",d);
            actual.resize(stats.produced);
        }else actual.clear();
        std::sort(actual.begin(),actual.end());
        mortonRequire(actual==expected,"GPU query exact parity",d);
    };
    verify(rows);
    d.beginFrame(8,8);
    auto refit=b;refit.source=movedSource;
    mortonRequire(!builder.refit(d,refit,count,permutation,2,plan.refitWork),"reject topology mismatch",d);
    mortonRequire(builder.refit(d,refit,count,permutation,1,plan.refitWork),"encode GPU refit",d);
    p.query.info[1]=uint32_t(QueryMode::Frustum);p.query.info[2]=6;
    p.query.planes={{{1,0,0,1},{-1,0,0,900},{0,1,0,50},
                     {0,-1,0,300},{0,0,1,50},{0,0,-1,50}}};
    mortonRequire(query.dispatch(d,queryBuffers,p),"query refitted GPU BVH in same frame",d);
    d.endFrame();
    mortonRequire(d.waitForSubmittedGpuWork()&&d.gpuHealthy(),"refit completion",d);
    verify(moved);
    query.shutdown(d);builder.shutdown(d);
    for(auto h:{b.source,b.keysA,b.keysB,b.leaves,b.entries,b.nodes,movedSource,indices,counters})
        d.destroyBuffer(h);
    std::cout<<"SPATIUM native GPU Morton build/refit parity PASS\n";
}
} // namespace aiverse::spatial::test
