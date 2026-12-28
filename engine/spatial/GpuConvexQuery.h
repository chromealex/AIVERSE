#pragma once
#include "engine/compute/shaders/generated/convex_pairs.h"
#include "GpuComputeKernel.h"
#include "GpuRadixSort.h"
#include <array>
#include <span>
#include <string>

namespace nemi::spatial {

// GPU twin of the convex queries in nemilib algorithms (SPATIUM stage 45):
// one thread per pair of convex point sets runs GJK distance (convexDistance)
// and, for intersecting pairs, EPA penetration (convexPenetration) in float.
//   status 1 Separated:    distance, witnessA, witnessB
//   status 2 Intersecting: depth, normal (from A-B outward, like convexEPA)
//   status 3 Indeterminate: budget/polytope limits or no strict EPA seed; the
//            host answers that pair with the double CPU functions.
// Parity: float vs double, so distances/depths agree within float tolerance
// and the separated/intersecting classification agrees except for pairs that
// touch within that tolerance. Point sets are limited to kGpuConvexMaxPoints.
inline constexpr uint32_t kGpuConvexMaxPoints=4096;
struct alignas(16) GpuConvexPair {
    std::array<uint32_t,4> info{}; // firstA, countA, firstB, countB (into the vertex buffer)
};
struct alignas(16) GpuConvexResult {
    std::array<uint32_t,4> info{}; // status (0 invalid, 1 separated, 2 intersecting, 3 indeterminate), GJK iterations, EPA iterations, 0
    std::array<float,4> a{};       // separated: witnessA xyz, distance; intersecting: normal xyz, depth
    std::array<float,4> b{};       // separated: witnessB xyz
};
static_assert(sizeof(GpuConvexPair)==16&&sizeof(GpuConvexResult)==48);
struct alignas(16) GpuConvexParams {
    std::array<uint32_t,4> info{};   // pairs, vertices, gjk budget, epa budget
    std::array<float,4> tolerance{}; // gjk tolerance, epa tolerance
};

// CPU reference in this result layout: gpuConvexReference in
// nemilib/algorithms/GpuConvexReference.h (engine/ never includes libraries/).
class GpuConvexQuery {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,3);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::convex_pairs::pairs()},"SPATIUM GPU convex GJK/EPA");
    }
    // vertices: float4 (xyz); pairs: GpuConvexPair; results: GpuConvexResult.
    bool dispatch(gfx::Device& d,gfx::BufferHandle vertices,gfx::BufferHandle pairs,gfx::BufferHandle results,const GpuConvexParams& p){
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||!p.info[2]||p.info[2]>256||p.info[3]>256)return false;
        if(!(p.tolerance[0]>0)||!(p.tolerance[1]>0)||!gpuBuffersDistinct({vertices,pairs,results}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,vertices,size_t(p.info[1])*16)||!bufferFits(d,pairs,size_t(p.info[0])*sizeof(GpuConvexPair))||
           !bufferFits(d,results,size_t(p.info[0])*sizeof(GpuConvexResult)))return false;
        return set_.encode(d,0,{vertices,pairs,results},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial
