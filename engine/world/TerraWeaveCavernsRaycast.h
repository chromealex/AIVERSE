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
// All are worked out by engine/fledge/cave_plan.fdg.
CaveDirtyBounds bothBounds(const CaveDirtyBounds& a,const CaveDirtyBounds& b);
CaveDirtyBounds dirtyBoundsForStamp(CaveSphereStamp stamp,int32_t haloCm=100);
// The chunks of a half-open region, x fastest.
std::vector<ChunkKey3> dirtyCaveChunks(CaveDirtyBounds b,uint32_t resolution,int32_t spacingCm,size_t maxChunks=4096);
} // namespace nemi::terraweave::caverns
