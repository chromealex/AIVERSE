#pragma once
#include "engine/compute/shaders/generated/flat_query.h"
#include "engine/compute/shaders/generated/grid_field.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "GridPathfinding.h"

namespace nemi::nav {

// GPU kernel scaffolding shared with SPATIUM (engine/spatial/GpuComputeKernel.h).
using spatial::GpuKernelSet;
using spatial::gpuBuffersDistinct;
using spatial::gpuKernelSupported;
using spatial::kMaxGpuQueryEntries;
namespace gpu_query_detail = spatial::gpu_query_detail;

// GPU twins of GridPathfinding.h (SPATIUM stage 45).
//  - Integration field: parallel in-place Bellman-Ford. Every sweep, each cell
//    takes min(value, value[n] + step(x->n)) with an atomic min and counts the
//    cells that improved. Values only decrease and always are lengths of real
//    paths, so the fixpoint is the unique shortest-distance field: equal bit
//    for bit to gridIntegrationField. The host encodes sweeps in batches and
//    stops when a batch improved nothing (readback of one counter).
//  - Flow directions: gridFlowDirections, one thread per cell (0xff = none).
//  - HPA* intra-cluster tables: the same relaxation restricted to one cluster
//    per source entrance (forward costs, cells outside the cluster are walls);
//    gpuHpaTables() reads the node-to-node tables that GridHpa::setIntraTable
//    accepts, equal to the CPU GridHpa::intraTable.
//  - Off-mesh links (GridLinks.h, NAV stage 2): GridLinks::gpuSection()
//    appended to the cost buffer at extra.y with extra.z = 1. Sweeps also
//    take value[to] + cost over the enabled links leaving a cell; directions
//    are then the codes of gridFlowDirectionsLinked (k, 8 + edge, 0xffffffff).
//    HPA* tables need no change: link ends are ordinary sources.
// Cost grid: one uint per cell (0 blocked, 1..255).
struct alignas(16) GpuNavParams {
    std::array<uint32_t,4> info{};  // width, height, cells, goals | sources
    std::array<uint32_t,4> extra{}; // cluster size (HPA), link section offset, links present, 0
};
struct GpuNavBuffers {
    gfx::BufferHandle cost;      // uint per cell
    gfx::BufferHandle goals;     // uint goal cells | uvec4 HPA sources (cell, x0, y0, w | h << 16)
    gfx::BufferHandle values;    // uint per cell | per (source, local cell) for HPA
    gfx::BufferHandle counter;   // uint[4]
    gfx::BufferHandle dirs;      // uint per cell (flow directions)
};

class GpuGridNavigation {
    GpuKernelSet set_;
    enum K {Clear,Seed,Sweep,Dirs,HpaClear,HpaSweep,CounterReset};
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::grid_field::clear(), compute::grid_field::plant(), compute::grid_field::sweep(), compute::grid_field::directions(), compute::grid_field::clusterClear(), compute::grid_field::clusterSweep(), compute::flat_query::reset()},"SPATIUM GPU grid navigation");
    }
    static bool validGrid(const GpuNavParams& p){return p.info[0]&&p.info[1]&&uint64_t(p.info[0])*p.info[1]==p.info[2]&&p.info[2]<=kMaxGpuQueryEntries;}
    // Clears the field and the counter, seeds goals (p.info[3] goal cells).
    bool encodeFieldInit(gfx::Device& d,const GpuNavBuffers& b,const GpuNavParams& p){
        if(!validGrid(p)||!p.info[3]||!gpuBuffersDistinct({b.cost,b.goals,b.values,b.counter}))return false;
        return set_.encode(d,Clear,{b.values,b.counter},&p,sizeof p,p.info[2])&&
               set_.encode(d,Seed,{b.cost,b.goals,b.values},&p,sizeof p,p.info[3]);
    }
    // Resets the counter, then `sweeps` relaxation sweeps; counter[0] = improvements.
    bool encodeFieldSweeps(gfx::Device& d,const GpuNavBuffers& b,const GpuNavParams& p,uint32_t sweeps){
        if(!validGrid(p)||!sweeps||!set_.encodeReset(d,CounterReset,b.counter,4))return false;
        for(uint32_t s=0;s<sweeps;++s)if(!set_.encode(d,Sweep,{b.cost,b.values,b.counter},&p,sizeof p,p.info[2]))return false;
        return true;
    }
    bool encodeDirections(gfx::Device& d,const GpuNavBuffers& b,const GpuNavParams& p){
        return validGrid(p)&&gpuBuffersDistinct({b.cost,b.values,b.dirs})&&set_.encode(d,Dirs,{b.cost,b.values,b.dirs},&p,sizeof p,p.info[2]);
    }
    // HPA tables: p.info[3] sources (uvec4 per source), p.extra[0] = cluster size K;
    // values: sources*K*K uints.
    bool encodeHpaInit(gfx::Device& d,const GpuNavBuffers& b,const GpuNavParams& p){
        const uint64_t n=uint64_t(p.info[3])*p.extra[0]*p.extra[0];
        if(!validGrid(p)||!p.info[3]||!p.extra[0]||n>kMaxGpuQueryEntries)return false;
        return set_.encode(d,HpaClear,{b.goals,b.values,b.counter},&p,sizeof p,uint32_t(n));
    }
    bool encodeHpaSweeps(gfx::Device& d,const GpuNavBuffers& b,const GpuNavParams& p,uint32_t sweeps){
        const uint64_t n=uint64_t(p.info[3])*p.extra[0]*p.extra[0];
        if(!validGrid(p)||!sweeps||!n||n>kMaxGpuQueryEntries||!set_.encodeReset(d,CounterReset,b.counter,4))return false;
        for(uint32_t s=0;s<sweeps;++s)if(!set_.encode(d,HpaSweep,{b.cost,b.goals,b.values,b.counter},&p,sizeof p,uint32_t(n)))return false;
        return true;
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};
// One uvec4 per HPA node (cluster order, then node order): the sources of the GPU table build.
inline std::vector<std::array<uint32_t,4>> gpuHpaSources(const GridHpa& hpa,const NavGrid& g){
    std::vector<std::array<uint32_t,4>> out;
    const uint32_t K=hpa.clusterSize();
    for(uint32_t c=0;c<hpa.clusterNodes().size();++c){
        const uint32_t x0=(c%hpa.clustersX())*K,y0=(c/hpa.clustersX())*K;
        const uint32_t w=std::min(K,g.width-x0),h=std::min(K,g.height-y0);
        for(uint32_t n:hpa.clusterNodes()[c])out.push_back({hpa.nodes()[n].cell,x0,y0,w|(h<<16)});
    }
    return out;
}
// Node-to-node tables per cluster from the GPU fields (row-major, as GridHpa::intraTable).
inline std::vector<std::vector<uint32_t>> gpuHpaTables(const GridHpa& hpa,const NavGrid& g,const std::vector<uint32_t>& fields){
    std::vector<std::vector<uint32_t>> out;
    const uint32_t K=hpa.clusterSize();
    size_t source=0;
    for(uint32_t c=0;c<hpa.clusterNodes().size();++c){
        const auto& list=hpa.clusterNodes()[c];
        const uint32_t x0=(c%hpa.clustersX())*K,y0=(c/hpa.clustersX())*K;
        std::vector<uint32_t> t(list.size()*list.size());
        for(size_t a=0;a<list.size();++a,++source)for(size_t b=0;b<list.size();++b){
            const uint32_t cell=hpa.nodes()[list[b]].cell,lx=cell%g.width-x0,ly=cell/g.width-y0;
            t[a*list.size()+b]=fields[source*K*K+ly*K+lx];
        }
        out.push_back(std::move(t));
    }
    return out;
}

} // namespace nemi::nav
