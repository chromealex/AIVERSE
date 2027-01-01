// Cosmetic rock placement, made in engine/fledge/rocks.fdg. Integer descriptors; no gameplay/physics authority.
#pragma once
#include "engine/world/fledge/Rocks.h"
#include "engine/world/TerraWeave.h"
#include <array>
#include <functional>
#include <optional>

namespace nemi::terraweave {
struct RockScatterSettings {
    uint64_t seed=1;
    int32_t spacingCm=800, radiusMinCm=35, radiusMaxCm=180;
    uint32_t densityPermille=450, variants=8, maxSlopePermille=800;
    uint32_t burialPermille=180;
};
struct RockInstance {
    uint64_t key=0;
    uint32_t variant=0, yawMilliDegrees=0;
    int64_t xCm=0,zCm=0;
    int32_t groundCm=0,radiusCm=0;
    uint32_t burialPermille=0;
    constexpr bool operator==(const RockInstance&) const = default;
};
using RockHeightSource=std::function<std::optional<int32_t>(int64_t,int64_t)>;
using RockPlacementFilter=std::function<bool(const RockInstance&)>;

// The low two bits color the global lattice; all eight immediately neighboring
// cells use different prototypes, including across negative/chunk boundaries.
inline uint32_t rockVariant(int64_t cx,int64_t cz,uint64_t seed,uint32_t count) {
    if(count<4 || count>64 || count%4)throw std::invalid_argument("rock variants must be 4..64, multiple of four");
    return fledge::rockKind(cx,cz,seed,count);
}
inline std::vector<RockInstance> scatterRocks(RectCm bounds,const RockScatterSettings& s,
        const RockHeightSource& height,const RockPlacementFilter& accept={}) {
    if(!height || s.spacingCm<1 || s.spacingCm>1000000 || s.radiusMinCm<1 ||
       s.radiusMaxCm<s.radiusMinCm || s.radiusMaxCm>10000 ||
       s.densityPermille>1000 || s.burialPermille>750 || s.maxSlopePermille>10000 ||
       bounds.minX>bounds.maxX || bounds.minZ>bounds.maxZ)
        throw std::invalid_argument("TerraWeave rock scatter settings");
    (void)rockVariant(0,0,s.seed,s.variants);
    if(bounds.minX < -kWorldLimitCm+s.radiusMaxCm || bounds.minZ < -kWorldLimitCm+s.radiusMaxCm ||
       bounds.maxX > kWorldLimitCm-s.radiusMaxCm || bounds.maxZ > kWorldLimitCm-s.radiusMaxCm)
        throw std::out_of_range("TerraWeave rock world extent");
    if(bounds.minX==bounds.maxX || bounds.minZ==bounds.maxZ || !s.densityPermille)return {};
    const auto x0=detail::floorDiv(bounds.minX,s.spacingCm),x1=detail::floorDiv(bounds.maxX-1,s.spacingCm);
    const auto z0=detail::floorDiv(bounds.minZ,s.spacingCm),z1=detail::floorDiv(bounds.maxZ-1,s.spacingCm);
    if(x1-x0>1000000 || z1-z0>1000000 || (x1-x0+1)*(z1-z0+1)>1000000)
        throw std::length_error("TerraWeave rock candidate budget");
    return fledge::scatteredRocks(bounds,s,height,accept);
}
} // namespace nemi::terraweave
