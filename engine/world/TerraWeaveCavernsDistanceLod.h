#pragma once
// Stage37: deterministic per-chunk visual cave LOD from camera distance.
// This policy affects PRESENTATION ONLY: Box3D/SpatialWorld use full-res
// authored collision geometry independent of camera and visual LOD.
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <stdexcept>
namespace nemi::terraweave::caverns {
struct CaveDistanceLodSettings {
    std::array<uint32_t,4> transitionChunks{2,4,8,16};
    uint32_t maxLod=3;
    uint32_t hysteresisChunks=1;
};
void validateCaveDistanceLod(CaveDistanceLodSettings c);
// How coarse a chunk is; `prior` is what it was, or more than the most.
uint32_t caveDistanceLod(uint64_t distanceChunks,uint32_t prior,CaveDistanceLodSettings settings={});
struct CaveVisualLodMeshSpec {
    uint32_t resolution=0;
    int32_t spacingCm=0;
};
inline CaveVisualLodMeshSpec caveVisualLodMeshSpec(
    uint32_t baseResolution,int32_t baseSpacingCm,uint32_t lod) {
    if(!baseResolution||baseResolution>64||baseSpacingCm<=0||
       baseSpacingCm>10000||lod>4||baseResolution%(1u<<lod)||
       int64_t(baseSpacingCm)*(1u<<lod)>10000)
        throw std::invalid_argument("Caverns visual LOD mesh dimensions");
    return {baseResolution>>lod,
            int32_t(int64_t(baseSpacingCm)*(1u<<lod))};
}
} // namespace nemi::terraweave::caverns
