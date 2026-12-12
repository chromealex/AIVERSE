#pragma once
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/spatial/GpuFixedPoint.h"
#include "engine/spatial/GpuCubeSphere.h"
#include "engine/spatial/GpuGeodesicSphere.h"
#include "GpuGraphSearch.h"
#include "GpuCellSearch.h"
#include "SphereNavigation.h"
#include <array>
#include <string>
#include <vector>

namespace aiverse::nav {

// GPU twins of planet navigation (SphereNavigation.h), bit-identical:
//  - A*, HPA* and flow fields need no kernel of their own: they are GpuCellSearch's step-table kernels over the
//    tables SphereNavigation bakes. A*: Search over stepTable() with the Table heuristic heuristicTable(goal)
//    (gpuSpherePathQuery). Flow field: seeded Search (no heuristic, no goal) over reverseTable(): g = value
//    (gpuSphereFlowQuery); descent: GpuCellSearch Descent over stepTable() (step index == flowStep). HPA*: the
//    intra-cluster costs fromS / toT are seeded Searches over clusterTable(c, reverse), the abstract route is a
//    Search over SphereHpaPlan::route (Table heuristic route.heur), each refinement stretch an A* query.
//  - Great-circle line of sight, three dispatches per batch of (a, b) queries:
//      1. Samples (this file): n = floor(chord * kSphereLineSamplesPerStep / minStepChord) + 1 (exact 64-bit isqrt,
//         0 past maxSamples) and the sample vectors A (n - i) + B i into slot [q * S, q * S + n) (rest zero), in
//         packGpuCubeSphereDir's layout;
//      2. cellFromDir of every sample: SPATIUM's GpuCubeSphere or GpuGeodesicSphere (unchanged);
//      3. Walk (this file): the cells in sample order, each new cell entered by a surface step of surfaceTable()
//         (packed with GpuCellData at word 0). Results uvec4 (clear, stop, cost, entered) == lineWalk.
//    Smoothing: one batch with every candidate (i, j) of the string-pulling window gives the visibility the CPU's
//    shortcutVisible uses, so stringPullIndices on GPU results keeps the same vertices (see the fixture).
// counts[q] = kGpuSphereSlotOverflow when n exceeds the slot size S (the host sizes S with lineSamples()).
inline constexpr uint32_t kGpuSphereSlotOverflow = 0xffffffffu;

using spatial::GpuKernelSet;
using spatial::gpuBuffersDistinct;
using spatial::gpuKernelSource;
using spatial::gpuKernelSupported;
using spatial::kMaxGpuQueryEntries;

struct alignas(16) GpuSphereLineParams {
    std::array<uint32_t, 4> info{};    // queries, slot size S, minStepChord, samples per step
    std::array<uint32_t, 4> extra{};   // max samples, 0, 0, 0
};
inline GpuSphereLineParams gpuSphereLineParams(const SphereNavigation& nav, uint32_t queries, uint32_t slot) {
    GpuSphereLineParams p;
    p.info = {queries, slot, nav.minStepChord(), kSphereLineSamplesPerStep};
    p.extra = {kSphereLineMaxSamples, 0, 0, 0};
    return p;
}
// Cell centres as uvec4 {x, y, z, 0} (int bits).
inline std::vector<std::array<uint32_t, 4>> packGpuSphereCentres(const SphereNavigation& nav) {
    std::vector<std::array<uint32_t, 4>> c;
    for (int i = 0; i < nav.cellCount(); ++i) { const auto& x = nav.centre(i); c.push_back({uint32_t(x[0]), uint32_t(x[1]), uint32_t(x[2]), 0u}); }
    return c;
}
// A* query over a step table packed at tableAt (the heuristic table is appended to data).
inline GpuCellQuery gpuSpherePathQuery(GpuCellData& data, uint32_t tableAt, uint32_t nodes, const std::vector<uint32_t>& heur, int start, int goal,
                                       uint32_t maxSettled = 0xffffffffu) {
    GpuCellQuery q;
    q.first = tableAt; q.nodes = nodes; q.start = uint32_t(start); q.goal = uint32_t(goal); q.maxSettled = maxSettled;
    q.heuristic = uint32_t(GpuCellHeuristic::Table); q.heurArg = data.add(heur);
    return q;
}
// Multi-source Dijkstra over a (reverse) step table: g of the query == the flow field values / cluster costs.
inline GpuCellQuery gpuSphereSeedQuery(GpuCellData& data, uint32_t tableAt, uint32_t nodes, const std::vector<int>& sources) {
    std::vector<std::array<uint32_t, 2>> seeds;
    for (int s : sources) seeds.push_back({uint32_t(s), 0u});
    GpuCellQuery q;
    q.first = tableAt; q.nodes = nodes; q.start = sources.empty() ? 0u : uint32_t(sources[0]); q.goal = kGpuCellNone;
    q.seedCount = uint32_t(seeds.size()); q.seeds = data.add(seeds);
    q.heuristic = uint32_t(GpuCellHeuristic::None);
    return q;
}

namespace gpu_sphere_detail {
inline constexpr char kDecl[] = R"S(
uint sIsqrt(uvec2 v){
    uint r=0u;
    for(int bit=18;bit>=0;--bit){uint c=r|(1u<<uint(bit));if(!uLt(v,mul32(c,c)))r=c;}
    return r;
}
uint sAbs(int a){return uint(a<0?-a:a);}
)S";
// centres: uvec4 per cell; queries: uvec4 (a, b, 0, 0); dirs: 2 uvec4 per slot; counts: uint per query.
inline constexpr char kSamplesBody[] = R"S(
    if(i>=p.info.x)return;
    uvec4 q=queries[i];
    uint S=p.info.y;
    ivec3 A=ivec3(int(centres[q.x].x),int(centres[q.x].y),int(centres[q.x].z));
    ivec3 B=ivec3(int(centres[q.y].x),int(centres[q.y].y),int(centres[q.y].z));
    uint dx=sAbs(A.x-B.x),dy=sAbs(A.y-B.y),dz=sAbs(A.z-B.z);
    uint chord=sIsqrt(xAdd(xAdd(mul32(dx,dx),mul32(dy,dy)),mul32(dz,dz)));
    uint n=chord*p.info.w/p.info.z+1u;
    if(n>p.extra.x)n=0u;
    counts[i]=n>S?0xffffffffu:n;
    for(uint s=0u;s<S;++s){
        uvec4 d0=uvec4(0u),d1=uvec4(0u);
        if(s<n){
            int k=int(s)+1,m=int(n)-k;
            ivec3 P=A*m+B*k;
            d0=uvec4(uint(P.x),P.x<0?0xffffffffu:0u,uint(P.y),P.y<0?0xffffffffu:0u);
            d1=uvec4(uint(P.z),P.z<0?0xffffffffu:0u,0u,0u);
        }
        dirs[2u*(i*S+s)]=d0;dirs[2u*(i*S+s)+1u]=d1;
    }
)S";
// data: surface step table (GpuCellData, word 0); cells: per slot; results: uvec4 (clear, stop, cost, entered).
inline constexpr char kWalkBody[] = R"S(
    if(i>=p.info.x)return;
    uvec4 q=queries[i];
    uint S=p.info.y,n=counts[i];
    uint cur=q.x,cost=0u,entered=0u;
    bool ok=n!=0u&&n!=0xffffffffu;
    for(uint s=0u;ok&&s<n;++s){
        uint c=cells[i*S+s];
        if(c==cur)continue;
        uint step=0xffffffffu;
        for(uint w=data[cur];w<data[cur+1u];w+=2u)if(data[w]==c){step=data[w+1u];break;}
        if(step==0xffffffffu){ok=false;break;}
        cost+=step;entered+=1u;cur=c;
    }
    results[i]=uvec4((ok&&cur==q.y)?1u:0u,cur,cost,entered);
)S";
inline std::vector<GpuKernelSet::Source> sources() {
    const std::string params = "uvec4 info; uvec4 extra;";
    auto samples = [&](bool metal) {
        return gpuKernelSource(metal, {{"uvec4", "centres"}, {"uvec4", "queries"}, {"uvec4", "dirs", false}, {"uint", "counts", false}}, params,
                               std::string(spatial::kGpuFixedFunctions) + kDecl, kSamplesBody);
    };
    auto walk = [&](bool metal) {
        return gpuKernelSource(metal, {{"uint", "data"}, {"uvec4", "queries"}, {"uint", "counts"}, {"uint", "cells"}, {"uvec4", "results", false}}, params, "",
                               kWalkBody);
    };
    return {GpuKernelSet::Source{samples(true), samples(false), 4}, GpuKernelSet::Source{walk(true), walk(false), 5}};
}
} // namespace gpu_sphere_detail

class GpuSphereLines {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Samples, Walk };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 5); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, gpu_sphere_detail::sources(), "NAV GPU sphere lines"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // dirs: queries x S x 32 bytes; counts: queries x 4 bytes.
    bool encodeSamples(gfx::Device& d, gfx::BufferHandle centres, gfx::BufferHandle queries, gfx::BufferHandle dirs, gfx::BufferHandle counts,
                       const GpuSphereLineParams& p) {
        if (!p.info[0] || !p.info[1] || !p.info[2] || uint64_t(p.info[0]) * p.info[1] > kMaxGpuQueryEntries || !gpuBuffersDistinct({centres, queries, dirs, counts}))
            return false;
        return set_.encode(d, Samples, {centres, queries, dirs, counts}, &p, sizeof p, p.info[0]);
    }
    // surface: surfaceTable() packed with GpuCellData at word 0; cells: the cellFromDir output of the samples.
    bool encodeWalk(gfx::Device& d, gfx::BufferHandle surface, gfx::BufferHandle queries, gfx::BufferHandle counts, gfx::BufferHandle cells,
                    gfx::BufferHandle results, const GpuSphereLineParams& p) {
        if (!p.info[0] || !p.info[1] || !gpuBuffersDistinct({surface, queries, counts, cells, results})) return false;
        return set_.encode(d, Walk, {surface, queries, counts, cells, results}, &p, sizeof p, p.info[0]);
    }
};

} // namespace aiverse::nav
