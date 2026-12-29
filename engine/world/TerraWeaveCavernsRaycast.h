#pragma once
// Caverns Stage20: finite, deterministic CPU ray intersection with the
// authored density zero-isosurface. Positive density is cave air.
// This is a discrete sign-change raycast, not GPU depth readback.
#include "TerraWeaveCavernsSdfSpatialIndex.h"
#include "engine/spatial/IntegerCellRange.h"
#include <algorithm>
#include <cstdint>
#include <optional>
#include <stdexcept>
namespace nemi::terraweave::caverns {
struct CaveRayCm {
    PointCm origin{};
    // Unit direction in signed Q20; components must be normalized by caller.
    int32_t dxQ20=0,dyQ20=0,dzQ20=0;
};
struct CaveRayHit {
    PointCm point{};
    int64_t distanceCm=0;
    bool enteringVoid=false;
};
// Steps along the ray, then finds the first sign change in integer centimetres.
std::optional<CaveRayHit> raycastCaveSurface(const CaveVolumeSnapshot& snapshot,CaveRayCm ray,
    int64_t maxDistanceCm=10000,int64_t stepCm=50);
// Fast path for an already indexed frozen authored SDF (e.g. TerrainWindow): the same hit.
std::optional<CaveRayHit> raycastCaveSurface(const CaveSnapshotSpatialIndex& indexed,CaveRayCm ray,
    int64_t maxDistanceCm=10000,int64_t stepCm=50);
// Dabs affecting a chunk must update all neighbors touched by the volume +
// at least a gradient halo. Chunk span is resolution * spacing in cm.
struct CaveDirtyBounds {
    int64_t minX=0,minY=0,minZ=0,maxX=0,maxY=0,maxZ=0;
};
inline CaveDirtyBounds dirtyBoundsForStamp(CaveSphereStamp stamp,int32_t haloCm=100){
    if(stamp.radiusCm<1||haloCm<0||haloCm>100000)
        throw std::invalid_argument("Caverns dirty brush settings");
    const int64_t radius=int64_t(stamp.radiusCm)+haloCm;
    return {stamp.center.x-radius,stamp.center.y-radius,stamp.center.z-radius,
            stamp.center.x+radius+1,stamp.center.y+radius+1,
            stamp.center.z+radius+1};
}
inline std::vector<ChunkKey3> dirtyCaveChunks(CaveDirtyBounds b,
                                     uint32_t resolution,int32_t spacingCm,
                                     size_t maxChunks=4096){
    if(!resolution||resolution>128||spacingCm<1||maxChunks==0||
       b.maxX<=b.minX||b.maxY<=b.minY||b.maxZ<=b.minZ)
        throw std::invalid_argument("Caverns invalid dirty region");
    const int64_t span=int64_t(resolution)*spacingCm;
    std::array<int64_t,3> lo{},hi{};
    // Half-open dirty world region becomes an inclusive integer range.
    const auto count=spatial::boundedCellRange(
        std::array<int64_t,3>{b.minX,b.minY,b.minZ},
        std::array<int64_t,3>{b.maxX-1,b.maxY-1,b.maxZ-1},
        span,maxChunks,lo,hi);
    if(!count)throw std::length_error("Caverns dirty chunk budget");
    std::vector<ChunkKey3> keys;
    keys.reserve(count);
    spatial::visitCellRange(lo,hi,[&](const auto& cell){
        keys.push_back({cell[0],cell[1],cell[2]});
    });
    return keys;
}
} // namespace nemi::terraweave::caverns
