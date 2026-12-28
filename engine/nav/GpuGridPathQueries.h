#pragma once
#include "engine/compute/shaders/generated/grid_paths.h"
#include "engine/compute/shaders/generated/grid_planner.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "GridPathfinding.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU kernel scaffolding shared with SPATIUM (engine/spatial/GpuComputeKernel.h).
using spatial::GpuKernelSet;
using spatial::gpuBuffersDistinct;
using spatial::gpuKernelSupported;
using spatial::kMaxGpuQueryEntries;
namespace gpu_query_detail = spatial::gpu_query_detail;

// Grid searches on the GPU: one thread runs one whole query (or one persistent
// planner). Each thread owns a scratch region (labels) and a binary heap in
// global memory; heap entries are (key1, key2, cell) under a strict total
// order, so every device gives the same path. Costs equal those of the Fledge
// package `navigation` (GridPathfinding.h), and so do the paths of all kernels
// but Bidirect, which may take another way of the same cost. Kernels:
//  - ThetaStar   GridSearch::Free      (turns, cost, expansions)
//  - JumpPoint   GridSearch::Jump      (jump points, cost, expansions)
//  - Bidirect    from both ends        (nodes, cost, expansions, meet)
//  - Pull        fledge::gridPull over uploaded cell paths
//  - Planner*    fledge::gridReplan (LPA* or D* Lite per thread): init,
//                cell changes, compute, path (+ optional move of the start)
//  - AStar       gridAStar / GridAStarQuery (cells, cost, expansions)
// Off-mesh links (GridLinks.h, NAV stage 2): GridLinks::gpuSection() is
// appended to the cost buffer at extra.z (queries: after the grid; planners:
// after every planner's grid) and extra.w = number of links (0: none). Every
// kernel then expands the same link edges in the same order as the CPU and
// builds the same LinkHeuristic per thread (scratch); a path cell entered
// over a link is written with bit 31 set (kGpuPathViaLink). Planners keep
// their own link on/off flags; a change (0x80000000 | link, on) switches one.
// Status bits in results.w: 1 found, 2 heap overflow, 4 path buffer
// overflow, 8 grid not uniform (JPS). A query with overflow bits is not a
// valid comparison; size the buffers with the helpers below.
inline constexpr uint32_t kGridAnyAngleMaxSide=4096;   // keeps 100 * (dx^2 + dy^2) in 32 bits
inline constexpr uint32_t kGpuPathFound=1,kGpuPathHeapOverflow=2,kGpuPathOutOverflow=4,kGpuPathNotUniform=8;
inline constexpr uint32_t kGpuPathViaLink=0x80000000u,kGpuPlannerLinkChange=0x80000000u;

// The cost that all open cells share, 0 if they differ: the unit of JumpPoint.
inline uint32_t gridUniformCost(const NavGrid& g){
    uint32_t c=0;
    for(uint8_t v:g.cost){if(!v)continue;if(!c)c=v;else if(c!=v)return 0;}
    return c;
}

struct alignas(16) GpuGridPathParams {
    std::array<uint32_t,4> info{};   // width, height, queries (or planners), cells
    std::array<uint32_t,4> caps{};   // scratch stride, heap capacity per heap, path capacity, JPS unit cost / max expansions
    std::array<uint32_t,4> extra{};  // changes, move step (+1, 0 = no move), link section offset, links (0 = none)
};
// Per-thread storage the kernels need for a grid of `cells` cells (+ the link heuristic of `edges` directed edges).
inline uint32_t gpuPathScratchStride(uint32_t cells,bool bidirectional,uint32_t edges=0){return (bidirectional?6u:3u)*cells+(bidirectional?4u:2u)*edges;}
inline uint32_t gpuPlannerStride(uint32_t cells,uint32_t links=0,uint32_t edges=0){return 8u+5u*cells+2u+links+2u*edges;}
inline uint32_t gpuPathHeapCapacity(uint32_t cells){return 8u*cells+16u;}

struct GpuGridPathBuffers {
    gfx::BufferHandle cost;      // uint per cell (planners: uint per cell per planner)
    gfx::BufferHandle queries;   // uvec4 per query: start, goal, max expansions, 0 (Pull: offset, count, window, 0)
    gfx::BufferHandle scratch;   // uint, caps[0] per thread
    gfx::BufferHandle heap;      // uvec4, caps[1] per heap (bidirectional: two heaps per query)
    gfx::BufferHandle results;   // uvec4 per query
    gfx::BufferHandle path;      // uint, caps[2] per query
    gfx::BufferHandle cells;     // Pull: concatenated cell paths
    gfx::BufferHandle base;      // planners: the initial grid (uint per cell)
    gfx::BufferHandle changes;   // planners: uvec2 (cell, cost)
};

class GpuGridPathQueries {
    GpuKernelSet set_;
    static bool valid(const GpuGridPathParams& p){
        return p.info[0]&&p.info[1]&&p.info[2]&&p.info[3]==p.info[0]*p.info[1]&&p.info[0]<=kGridAnyAngleMaxSide&&
               p.info[1]<=kGridAnyAngleMaxSide&&p.info[2]<=kMaxGpuQueryEntries;
    }
public:
    enum Kernel : uint32_t {ThetaStar,JumpPoint,Bidirect,Pull,PlannerInit,PlannerChange,PlannerCompute,PlannerPath,AStar};
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,6);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::grid_paths::anyAngle(), compute::grid_paths::leap(), compute::grid_paths::bothEnds(), compute::grid_paths::pull(), compute::grid_planner::begin(), compute::grid_planner::change(), compute::grid_planner::search(), compute::grid_planner::follow(), compute::grid_paths::aStar()},"SPATIUM GPU grid path queries");
    }
    // ThetaStar / JumpPoint / Bidirect over b.cost (caps: scratch stride,
    // heap capacity, path capacity, JPS unit = gridUniformCost).
    bool encodeQueries(gfx::Device& d,Kernel k,const GpuGridPathBuffers& b,const GpuGridPathParams& p){
        if(!valid(p)||(k>Bidirect&&k!=AStar)||!gpuBuffersDistinct({b.cost,b.queries,b.scratch,b.heap,b.results,b.path}))return false;
        return set_.encode(d,k,{b.cost,b.queries,b.scratch,b.heap,b.results,b.path},&p,sizeof p,p.info[2]);
    }
    bool encodePull(gfx::Device& d,const GpuGridPathBuffers& b,const GpuGridPathParams& p){
        if(!valid(p)||!gpuBuffersDistinct({b.cost,b.queries,b.cells,b.results,b.path}))return false;
        return set_.encode(d,Pull,{b.cost,b.queries,b.cells,b.results,b.path},&p,sizeof p,p.info[2]);
    }
    // Planners: queries = (start, goal, lpa ? 1 : 0, 0); b.cost holds one grid per planner.
    bool encodePlannerInit(gfx::Device& d,const GpuGridPathBuffers& b,const GpuGridPathParams& p){
        if(!valid(p)||!gpuBuffersDistinct({b.base,b.queries,b.cost,b.scratch,b.heap}))return false;
        return set_.encode(d,PlannerInit,{b.base,b.queries,b.cost,b.scratch,b.heap},&p,sizeof p,p.info[2]);
    }
    bool encodePlannerChanges(gfx::Device& d,const GpuGridPathBuffers& b,const GpuGridPathParams& p){
        if(!valid(p)||!p.extra[0]||!gpuBuffersDistinct({b.changes,b.cost,b.scratch,b.heap}))return false;
        return set_.encode(d,PlannerChange,{b.changes,b.cost,b.scratch,b.heap},&p,sizeof p,p.info[2]);
    }
    bool encodePlannerCompute(gfx::Device& d,const GpuGridPathBuffers& b,const GpuGridPathParams& p){
        if(!valid(p)||!gpuBuffersDistinct({b.cost,b.scratch,b.heap,b.results}))return false;
        return set_.encode(d,PlannerCompute,{b.cost,b.scratch,b.heap,b.results},&p,sizeof p,p.info[2]);
    }
    bool encodePlannerPath(gfx::Device& d,const GpuGridPathBuffers& b,const GpuGridPathParams& p){
        if(!valid(p)||!gpuBuffersDistinct({b.cost,b.scratch,b.heap,b.results,b.path}))return false;
        return set_.encode(d,PlannerPath,{b.cost,b.scratch,b.results,b.path},&p,sizeof p,p.info[2]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::nav
