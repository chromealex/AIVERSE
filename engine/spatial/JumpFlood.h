#pragma once
#include "GpuQueryTypes.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::spatial {

// Jump Flooding Algorithm (JFA) on 2D (nz = 1) and 3D cell grids, SPATIUM
// stage 44. Produces per cell the nearest seed id (discrete Voronoi) and the
// squared Euclidean cell distance to it (unsigned distance field; distance =
// sqrt(dist2) * cellSize). Seeds are integer cell coordinates; seed id = its
// index. Seeds outside the grid are ignored.
//
// Passes: init (each seed cell takes the smallest seed id in it), then one
// pass per step k: each cell takes the best of its own value and the values
// at p + k*o, o in {-1,0,1}^3 (in-grid only). Best = smallest (dist2, id),
// so ties resolve to the smaller seed id and the result does not depend on
// evaluation order. Steps: N/2, N/4, ..., 1 with N = next power of two of
// the largest dimension; variants add 1+JFA (a step-1 pass first), JFA+1
// (a step-1 pass last) or JFA+2 (steps 2,1 last).
// Distances are exact integers (dims <= 32768 keep 3*(dim-1)^2 < 2^32), so
// GpuJumpFlood.h produces bit-identical ids and dist2 to jumpFloodReference.
// JFA is approximate: compare against nearestSeedBruteForce for error stats.
inline constexpr uint32_t kJumpFloodNone=0xffffffffu;
inline constexpr uint32_t kJumpFloodMaxDim=32768u;

struct JumpFloodGrid {
    uint32_t nx=0,ny=0,nz=1;
    uint32_t cells()const{return nx*ny*nz;}
};
struct alignas(16) GpuJumpFloodSeed {
    std::array<uint32_t,4> cell{}; // xyz, w unused
};
static_assert(sizeof(GpuJumpFloodSeed)==16);
enum class JumpFloodVariant : uint32_t { Standard=0, OnePlus=1, PlusOne=2, PlusTwo=3 };

inline bool validJumpFloodGrid(const JumpFloodGrid& g){
    return g.nx&&g.ny&&g.nz&&g.nx<=kJumpFloodMaxDim&&g.ny<=kJumpFloodMaxDim&&g.nz<=kJumpFloodMaxDim&&
           uint64_t(g.nx)*g.ny*g.nz<=kMaxGpuQueryEntries;
}
// Empty where the grid cannot be used.
std::vector<uint32_t> jumpFloodSteps(const JumpFloodGrid& g,JumpFloodVariant v=JumpFloodVariant::Standard);
struct JumpFloodResult {
    std::vector<uint32_t> ids;   // nearest seed id per cell, kJumpFloodNone if no seed
    std::vector<uint32_t> dist2; // squared cell distance, kJumpFloodNone if no seed
    bool valid=false;
};

// Exact CPU replica of the GPU passes (oracle for GpuJumpFlood): engine/fledge/jump_flood.fdg.
JumpFloodResult jumpFloodReference(const JumpFloodGrid& g,std::span<const GpuJumpFloodSeed> seeds,
                                   JumpFloodVariant v=JumpFloodVariant::Standard);
// Exact nearest seed by brute force, same (dist2, id) order. O(cells*seeds).
JumpFloodResult nearestSeedBruteForce(const JumpFloodGrid& g,std::span<const GpuJumpFloodSeed> seeds);

struct JumpFloodErrorStats {
    uint64_t cells=0;
    uint64_t wrongDistance=0; // dist2 differs from the exact nearest
    uint64_t wrongId=0;       // id differs (includes equal-distance seeds)
    double maxDistanceError=0,meanDistanceError=0; // in cells, over all cells
    double errorRate()const{return cells?double(wrongDistance)/double(cells):0.0;}
};
JumpFloodErrorStats compareJumpFlood(const JumpFloodResult& approx,const JumpFloodResult& exact);

} // namespace nemi::spatial
