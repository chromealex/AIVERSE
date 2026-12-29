#pragma once
// Pure opt-in surface entrances. Never mutates TerraWeave heightfield.
#include "TerraWeaveCavernsMesh.h"
#include <functional>
namespace nemi::terraweave::caverns {
struct SurfaceRectCm {int64_t minX=0,minZ=0,maxX=0,maxZ=0;};
struct EntranceSettings {
    uint64_t seed=0x5eeda3ULL;
    int32_t spacingCm=8000;
    int32_t radiusCm=450;
    int32_t minDepthCm=500;
    int32_t maxDepthCm=16000;
    int32_t depthStepCm=100;
    uint32_t chancePermille=350;
};
struct Entrance {
    uint64_t id=0;
    int64_t xCm=0, zCm=0;
    int64_t surfaceYcm=0, caveYcm=0;
    int32_t radiusCm=0;
    constexpr bool operator==(const Entrance&) const = default;
};
inline void validateEntrances(const EntranceSettings& e) {
    if(e.spacingCm<100 || e.spacingCm>1000000 ||
       e.radiusCm<50 || int64_t(e.radiusCm)*4>e.spacingCm ||
       e.minDepthCm<1 || e.maxDepthCm<e.minDepthCm ||
       e.maxDepthCm>1000000 || e.depthStepCm<1 ||
       e.chancePermille>1000)
        throw std::invalid_argument("TerraWeave Caverns entrance settings");
}
// Surface sampler: int64_t heightAtCm(int64_t x, int64_t z).
// Exclusion predicate: bool excluded(int64_t x, int64_t z), e.g. authored buildings.
std::vector<Entrance> generateEntrances(const Settings& caves,const EntranceSettings& e,SurfaceRectCm bounds,
    const std::function<int64_t(int64_t,int64_t)>& heightAt,const std::function<bool(int64_t,int64_t)>& excluded={});
// A shaft opening is radial and extends slightly ABOVE terrain. Consumer must
// subtract the matching surface footprint from its terrain triangles.
inline bool surfaceHoleAt(const std::vector<Entrance>& entrances,int64_t x,int64_t z) {
    for(const auto& e:entrances) {
        const int64_t dx=x-e.xCm,dz=z-e.zCm;
        if(dx*dx+dz*dz<=int64_t(e.radiusCm)*e.radiusCm)return true;
    }
    return false;
}
int64_t combinedFieldCm(const Settings& caves,const std::vector<Entrance>& entrances,PointCm p);
// Caller passes a stable superset of entrances intersecting this chunk + its
// gradient halo. Entrance list may be generated on a wider surface region.
CaveMesh generateCaveMeshWithEntrances(const Settings& s,const std::vector<Entrance>& entrances,
                                       ChunkKey3 key,uint32_t resolution=16,int32_t spacingCm=100);
} // namespace nemi::terraweave::caverns
