// What the cards of a grown species show: a sprig, or a bough of sprigs where leaves must keep their true size.
#pragma once
#include "engine/world/TerraWeaveArborForms.h"
#include "engine/world/TerraWeaveArborGrowthMesh.h"
#include "engine/world/TerraWeaveLeafSprig.h"

namespace aiverse::terraweave {

inline LeafSprig cardSprig(const ArborSpecies& s, uint64_t seed) {
    return s.boughSides ? makeBough(s.leaf, seed, int(s.boughSides), float(s.boughPermille) * .001f) : makeSprig(s.leaf, seed);
}
// Four shoots share one scale: side of the picture's square, cm.
inline float cardSprigCm(const ArborSpecies& s, uint64_t firstSeed) {
    float cm = 0; for (uint64_t k = 0; k < 4; ++k) cm = std::max(cm, cardSprig(s, firstSeed + k).sizeCm);
    return cm;
}
inline bool sameCards(const ArborSpecies& a, const ArborSpecies& b) { return a.leaf == b.leaf && a.boughSides == b.boughSides && a.boughPermille == b.boughPermille; }
inline GrownTierSettings speciesTier(const ArborSpecies& s, TreeLOD level, float cardCm, size_t shoots = 0) {
    auto tier = grownTier(level, cardCm * float(s.sprigPermille) * .001f, shoots);
    if (s.boughSides && level == TreeLOD::High) tier.sprigs = 7600;
    return tier;
}

} // namespace aiverse::terraweave
