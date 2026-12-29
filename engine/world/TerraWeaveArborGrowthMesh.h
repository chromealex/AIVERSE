// TerraWeave: meshes of grown trees (TerraWeaveArborGrowth.h) covered with sprigs (TerraWeaveLeafSprig.h).
// One skeleton feeds every level: near levels keep each sprig at its real size, far ones keep an even
// selection of the same sprigs and enlarge them, so the crown holds its outline and its gaps.
// Vertex colour: r,g,b how open the place is to the sky (1 outside, dark inside the crown), a how freely it
// moves in the wind (0 at the trunk, 1 at the tips). Presentation only, centimetres. The work is engine/fledge/tree_foliage.fdg.
#pragma once
#include "engine/world/fledge/TreeFoliage.h"
#include "engine/world/TerraWeaveArborGrownTree.h"
#include "engine/world/TerraWeaveArborMesh.h"

namespace nemi::terraweave {

struct ArborSprigPlace {
    arbor_detail::V3 at{}, along{0, 1, 0}, face{0, 0, 1}, soft{0, 1, 0};
    float open = 1;      // light that reaches it
    float scale = 1;
    uint32_t variant = 0;
    int32_t owner = 0;   // structural branch of growthSkeleton()
    float fold = 0;      // Palm: how far the edges of the card hang below its middle, against its half width
};

struct GrownTierSettings {
    float thinnestCm = .35f;  // wood below this radius is left to the sprigs' own stems
    float drawnCm = 0;        // no wood is drawn thinner than this radius
    uint32_t sides = 12;      // around the trunk
    uint32_t stride = 1;      // every n-th ring
    uint32_t sprigs = 0;      // 0: all of them
    float sprigCm = 43;       // size of a card at scale 1
    uint32_t cells = 2;       // cells x cells pictures in the atlas
    uint32_t bends = 1;       // card segments along the stem
    uint32_t columns = 3;     // vertices across a folded card (Palm), 2 = flat
    float grow = .88f;        // how much of the lost area enlarged cards give back
    float thinnestShare = 1;  // the same limit as a share of the trunk's radius; the smaller one holds
};

// shoots: how many the plant has, 0 unknown; far levels of a small bush thin out in step with those of a tree.
inline GrownTierSettings grownTier(TreeLOD tier, float sprigCm, size_t shoots = 0) { return fledge::treeDetail(int32_t(tier), sprigCm, shoots); }
// Vertices of one card: every card of a mesh has as many.
inline uint32_t sprigCardColumns(const GrownTierSettings& s, ArborCrown crown) { return crown == ArborCrown::Palm ? s.columns : 2; }
// Wood alone, for a tree that has shed its leaves.
inline GrownTierSettings bareTier(TreeLOD tier, float trunkCm) { return fledge::bareTreeDetail(int32_t(tier), trunkCm); }

namespace grown_detail {
inline constexpr float kFrondPieceCm = 110; // LeafSprig "palm" at scale 1
} // namespace grown_detail

// Where leaves sit: along the thin outer wood, one sprig at every tip. chainOwner is that of growthSkeleton(), or empty.
inline std::vector<ArborSprigPlace> growthSprigs(const ArborGrowth& g, const std::vector<int32_t>& chainOwner, uint32_t variants = 4) {
    return fledge::treeSprigs({g.row, arborFormRow(g.form), g.seed, chainOwner}, variants);
}
// Only the wood.
inline ArborMesh buildGrownWood(const ArborGrowth& g, const std::vector<int32_t>& chainOwner, const GrownTierSettings& s) {
    return fledge::treeWood({g.row, arborFormRow(g.form), g.seed, chainOwner}, s);
}
// Cards first among the leaf vertices, the stalks of a palm after them.
inline ArborMesh buildGrownMesh(const ArborGrowth& g, const std::vector<int32_t>& chainOwner, const std::vector<ArborSprigPlace>& sprigs, const GrownTierSettings& s) {
    return fledge::dressedTree({g.row, arborFormRow(g.form), g.seed, chainOwner}, sprigs, s);
}

} // namespace nemi::terraweave
