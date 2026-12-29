// Seed-cone placement on existing woody shoots, tree-local centimetres.
#pragma once
#include "TerraWeaveArborShoots.h"

namespace nemi::terraweave {
struct ArborSeedCone {
    uint64_t id;
    uint32_t ownerShoot;
    float station;
    ArborShootVector rootCm,axis;
    float lengthCm,radiusCm;
    uint32_t scaleCount;
};

inline std::vector<ArborSeedCone> buildArborSeedCones(const ArborShootLayout& crown,const TreePreset& preset,
                                                      const PlantEnvironment& environment={}) {
    // Age is a presentation fraction of this species' maturity interval.
    return fledge::treeCones(crown,preset.name,environment.ageTicks,environment.matureTicks);
}
} // namespace nemi::terraweave
