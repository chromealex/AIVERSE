#pragma once
#include "GpuRadixSort.h"
#include <vector>

namespace nemi::spatial {

// GPU fixed-radius neighbour lists over integer points (SPATIUM stage 40f).
// Build: hash each point to a clamped uniform cell, stable radix sort of
// (cell, index), per-cell [begin,end) ranges, then one thread per point walks
// the 27 surrounding cells in z,y,x order. Integer coordinates and a per-axis
// pre-check keep the squared distance exact in 32 bits, so the GPU and the CPU
// reference below agree bit for bit, including truncation order.
//
// Output row i (stride maxNeighbors+1): [count, n0, n1, ...]. `count` is the
// full neighbour count; the first maxNeighbors indices follow, unused slots 0.
struct alignas(16) GpuNeighborParams {
    std::array<int32_t,4> origin{};       // xyz origin, w = mode (0 clamped grid, 1 hashed unbounded)
    std::array<uint32_t,4> dims{};        // clamped: cell counts xyz, w = total; hashed: {table,1,1,table}, table = 2^k
    std::array<uint32_t,4> info{};        // count, cellSize, radius, maxNeighbors
};
static_assert(sizeof(GpuNeighborParams)==48);
struct GpuNeighborBuffers {
    gfx::BufferHandle points;              // int4 per point (xyz, w unused)
    gfx::BufferHandle pairsA,pairsB;       // uint2 per point
    gfx::BufferHandle radixScratch;        // gpuRadixScratchBytes(count)
    gfx::BufferHandle ranges;              // uint2 per cell
    gfx::BufferHandle neighbors;           // count*(maxNeighbors+1) uints
};
inline constexpr int32_t kGpuNeighborMaxRadius=32767;
inline constexpr uint32_t kGpuNeighborMaxCells=kMaxGpuQueryEntries;
inline constexpr int32_t kGpuNeighborCoordLimit=1<<30;
// nearest=true keeps so many at most.
inline constexpr uint32_t kGpuNeighborMaxNearest=16;
bool validGpuNeighborParams(const GpuNeighborParams& p);
uint32_t gpuNeighborKeyBits(const GpuNeighborParams& p);

// Points must lie within +-2^30 on every axis.
// nearest=true: each row keeps the maxNeighbors (<= kGpuNeighborMaxNearest)
// closest neighbours sorted by (squared distance, index); count stays the
// full number within the radius. Empty if it cannot be asked (engine/fledge/near_points.fdg).
void gpuNeighborReferenceInto(const std::vector<std::array<int32_t,4>>& points,
        const GpuNeighborParams& p,std::vector<uint32_t>& out,bool nearest=false);
inline std::vector<uint32_t> gpuNeighborReference(const std::vector<std::array<int32_t,4>>& points,
                                                  const GpuNeighborParams& p,bool nearest=false){
    std::vector<uint32_t> out;
    gpuNeighborReferenceInto(points,p,out,nearest);
    return out;
}

class GpuNeighborGrid {
    GpuKernelSet set_;
    GpuRadixSort radix_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d);
    // Encodes the whole build + query (no completion). Points must lie within
    // +-2^30 on every axis. False: nothing usable was written.
    // nearest=true: rows hold the maxNeighbors (<= 16) closest, sorted by
    // (squared distance, index), as gpuNeighborReference(...,true).
    bool build(gfx::Device& d,const GpuNeighborBuffers& b,const GpuNeighborParams& p,bool nearest=false);
    void shutdown(gfx::Device& d){set_.shutdown(d);radix_.shutdown(d);}
};

} // namespace nemi::spatial
