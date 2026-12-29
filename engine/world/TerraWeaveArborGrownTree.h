// Grown trees behind the ordinary TreeProfile: generateTree() hands profiles with a grownForm here, so
// colliders, wind rigs, felling and impostors read the branches of the very tree that is drawn. Integers only.
#pragma once
#include "engine/world/TerraWeaveArbor.h"
#include "engine/world/TerraWeaveArborForms.h"

namespace nemi::terraweave {

// The thick branches as a TreeSkeleton: colliders, wind rigs and harvest keep working on grown trees.
inline TreeSkeleton growthSkeleton(const ArborGrowth& g, uint32_t speciesId, std::vector<int32_t>* chainOwner = nullptr, size_t maximum = 220) {
    std::vector<int32_t> owner(g.chains.size());
    TreeSkeleton out;
    out.speciesId = speciesId; out.seed = g.seed; out.heightCm = g.form.heightCm; out.crownRadiusCm = g.form.crownRadiusCm;
    const size_t most = std::min(maximum, g.chains.size());
    out.branches.resize(most + 1); out.leaves.resize(most + 1);
    const auto count = size_t(fledge::thickTreeBranches(g.row, g.seed, int32_t(most), owner, treeWood(out)));
    out.branches.resize(count); out.leaves.resize(count);
    if (chainOwner) *chainOwner = std::move(owner);
    return out;
}

inline const ArborSpecies& grownSpecies(const TreeProfile& p) {
    if (!p.grownForm || p.grownForm > arborSpecies().size()) throw std::invalid_argument("TerraWeave grown form");
    return arborSpecies()[p.grownForm - 1];
}
inline uint32_t grownFormIndex(std::string_view name) {
    for (size_t i = 0; i < arborSpecies().size(); ++i) if (arborSpecies()[i].name == name) return uint32_t(i + 1);
    return 0;
}
inline void setGrownForm(TreeProfile& p, std::string_view name) {
    const uint32_t form = grownFormIndex(name);
    if (!form) throw std::invalid_argument("TerraWeave grown form name");
    p.grownForm = form;
}

// The species at the size of the profile. Detail follows the size, so a sapling is no miniature of an old tree:
// distances between buds stay close to life and the number of shoots falls.
inline ArborGrowthForm grownForm(const TreeProfile& p, uint64_t seed) {
    const auto row = fledge::sizedTreeForm(arborFormRow(grownSpecies(p).form), p.minHeightCm, p.maxHeightCm, p.trunkRadiusCm, p.crownRadiusCm, p.speciesId, seed);
    if (row.empty()) throw std::invalid_argument("TerraWeave grown tree size");
    return arborFormOf(row);
}

inline TreeSkeleton generateGrownTree(const TreeProfile& p, uint64_t seed, TreeLOD lod) {
    const auto form = grownForm(p, seed);
    TreeSkeleton out;
    out.speciesId = p.speciesId; out.seed = seed; out.heightCm = form.heightCm; out.crownRadiusCm = form.crownRadiusCm;
    if (lod == TreeLOD::Impostor) return out;
    const int32_t most = lod == TreeLOD::High ? 220 : lod == TreeLOD::Medium ? 80 : 24;
    out.branches.resize(size_t(most) + 1); out.leaves.resize(size_t(most) + 1);
    const int32_t count = fledge::grownTreeSkeleton(arborFormRow(form), seed, most, treeWood(out));
    if (count < 0) throw std::invalid_argument("TerraWeave Arbor growth form");
    out.branches.resize(size_t(count)); out.leaves.resize(size_t(count));
    return out;
}

} // namespace nemi::terraweave
