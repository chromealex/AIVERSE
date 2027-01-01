// TerraWeave Arbor: seeded, game-independent procedural tree skeletons.
// Written in Fledge, engine/fledge/trees.fdg. The integer skeleton is authoritative for replayable world generation; GPU
// tessellation, leaf materials and impostor atlas baking are separate stages.
#pragma once

#include "engine/fledge/Trees.h"
#include "engine/world/TerraWeave.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {

enum class TreeLOD : uint8_t { High, Medium, Low, Impostor };
enum class CrownShape : uint8_t { Broadleaf, Conifer, Columnar };
enum class CanopyHabit : uint8_t { Automatic, Evergreen, Deciduous };

struct TreeProfile {
    uint32_t speciesId = 1;
    int32_t minHeightCm = 800;
    int32_t maxHeightCm = 1500;
    int32_t trunkRadiusCm = 24;
    uint32_t crownStartPermille = 280;
    uint32_t primaryBranches = 22;
    uint32_t branchLengthPermille = 380;
    uint32_t branchRisePermille = 220;
    uint32_t leafRadiusCm = 95;
    CrownShape shape = CrownShape::Broadleaf;
    uint32_t whorlSize = 0; // opt-in conifers: 2..8 limbs per irregular whorl
    bool roundedConiferCrown = false; // pine-like upper crown, not a cone
    uint32_t secondaryBranches = 0; // opt-in child twigs per primary,0..4
    uint32_t branchDroopPermille = 0; // opt-in weeping canopy,0..2000
    bool roundedBroadleafCrown = false; // opt-in elliptical, not conifer taper
    uint32_t tertiaryBranches = 0; // optional branching hierarchy,0..3
    CanopyHabit canopyHabit = CanopyHabit::Automatic; // larch is a deciduous conifer
    uint32_t crownRoundnessPermille = 1000; // blend cone to mature rounded envelope
    uint32_t terminalDroopPermille = 0; // added downward slope on tertiary axes
    // Opt-in: 1 + index in arborSpecies() (TerraWeaveArborForms.h). The tree then grows towards light with
    // leaves from TerraWeaveLeafForm.h; heights, trunk and crownRadiusCm size it, the recipe above is unused.
    uint32_t grownForm = 0;
    int32_t crownRadiusCm = 0; // grown trees: 0 keeps the proportion of the species
};

inline bool treeIsEvergreen(const TreeProfile& p) {
    return p.canopyHabit==CanopyHabit::Evergreen ||
        (p.canopyHabit==CanopyHabit::Automatic&&p.shape==CrownShape::Conifer);
}

struct TreeBranch {
    int32_t x0 = 0, y0 = 0, z0 = 0;
    int32_t x1 = 0, y1 = 0, z1 = 0;
    int32_t startRadiusCm = 0, endRadiusCm = 0;
    int32_t parent = -1; // index of parent branch; trunk has parent=-1
    constexpr bool operator==(const TreeBranch&) const = default;
};

struct LeafCluster {
    int32_t xCm = 0, yCm = 0, zCm = 0;
    uint32_t radiusCm = 0, variation = 0;
    int32_t parentBranch = -1; // structural owner, independent per-branch LOD
    constexpr bool operator==(const LeafCluster&) const = default;
};

struct TreeSkeleton {
    uint32_t speciesId = 0;
    uint64_t seed = 0;
    int32_t heightCm = 0;
    int32_t crownRadiusCm = 0;
    std::vector<TreeBranch> branches;
    std::vector<LeafCluster> leaves;
};

// The thick branches of a grown tree (TerraWeaveArborGrownTree.h, included below).
inline TreeSkeleton generateGrownTree(const TreeProfile& p, uint64_t instanceSeed, TreeLOD lod);

inline fledge::TreeWood treeWood(TreeSkeleton& tree) {
    static_assert(sizeof(TreeBranch) == 36 && sizeof(LeafCluster) == 24);
    return {tree.branches.data(), tree.branches.size(), tree.leaves.data(), tree.leaves.size()};
}

inline TreeSkeleton generateTree(const TreeProfile& p, uint64_t instanceSeed,
                                 TreeLOD lod = TreeLOD::High) {
    if (p.grownForm) return generateGrownTree(p, instanceSeed, lod);
    const std::array<int32_t, 18> recipe{p.minHeightCm, p.maxHeightCm, p.trunkRadiusCm, int32_t(p.crownStartPermille),
        int32_t(p.primaryBranches), int32_t(p.branchLengthPermille), int32_t(p.branchRisePermille), int32_t(p.leafRadiusCm), int32_t(p.shape),
        int32_t(p.whorlSize), p.roundedConiferCrown, int32_t(p.secondaryBranches), int32_t(p.branchDroopPermille), p.roundedBroadleafCrown,
        int32_t(p.tertiaryBranches), int32_t(p.canopyHabit), int32_t(p.crownRoundnessPermille), int32_t(p.terminalDroopPermille)};
    const auto size = fledge::treeRecipeSize(recipe, p.speciesId, instanceSeed, int32_t(lod));
    if (!size.height) throw std::invalid_argument("TerraWeave Arbor profile");
    TreeSkeleton out;
    out.speciesId = p.speciesId; out.seed = instanceSeed; out.heightCm = size.height; out.crownRadiusCm = size.crown;
    if (!size.branches) return out;
    out.branches.resize(size_t(size.branches)); out.leaves.resize(size_t(size.leaves));
    fledge::treeFromRecipe(recipe, p.speciesId, instanceSeed, int32_t(lod), treeWood(out));
    return out;
}

// Senescence / deadwood (presentation of an old or dead tree from the SAME
// seeded skeleton). Pure integer and deterministic: branch indices, parents
// and leaf owners stay stable so wind rigs, per-branch LOD and colliders keep
// their identities. deadwoodPermille 0 returns the tree unchanged; rising
// values first shed fine twigs, then break scaffold limbs into stubs and,
// near 1000, snap the trunk top into a standing snag. A removed branch keeps
// its slot as a zero-length segment (mesh builders skip it); leaves on removed
// or broken-off wood are dropped.
inline uint32_t arborBranchDepth(const TreeSkeleton& tree,size_t index) {
    uint32_t depth=0;
    for(int32_t p=tree.branches[index].parent;p>=0&&depth<64;p=tree.branches[size_t(p)].parent)++depth;
    return depth;
}
inline TreeSkeleton senescentTree(const TreeSkeleton& source,uint32_t deadwoodPermille) {
    if(deadwoodPermille>1000)throw std::invalid_argument("TerraWeave Arbor deadwood");
    TreeSkeleton tree=source;
    if(deadwoodPermille==0||tree.branches.empty())return tree;
    const int32_t left=fledge::ageTree(treeWood(tree),source.seed,int32_t(deadwoodPermille));
    if(left<0)throw std::invalid_argument("TerraWeave Arbor deadwood requires preceding parents");
    tree.leaves.resize(size_t(left));
    return tree;
}

// Converts one stable foliage prototype placement into a deterministic tree.
// Tree geometry is local-space; use FoliageInstance world position/yaw/scale
// to render it. Never use GPU vertex data for authoritative collision.
inline TreeSkeleton generateTree(const TreeProfile& profile,
                                 const FoliageInstance& instance, TreeLOD lod) {
    if (instance.speciesId != profile.speciesId)
        throw std::invalid_argument("TerraWeave Arbor species mismatch");
    return generateTree(profile, instance.key, lod);
}

} // namespace nemi::terraweave

#include "engine/world/TerraWeaveArborGrownTree.h"
