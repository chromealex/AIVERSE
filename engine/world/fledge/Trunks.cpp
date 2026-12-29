// engine/world/TerraWeaveTreeColliders.h in Fledge: trunks.fdg.
#include "engine/world/TerraWeaveTreeColliders.h"
#include "engine/fledge/Call.h"

namespace nemi::terraweave {
using fledge::detail::SmallMemory;
namespace {
int32_t whole(uint32_t v) { return int32_t(std::min(v, 0x7fffffffu)); }
TrunkRules rules(const TreeTrunkColliderSettings& s) {
    return {.radius = whole(s.radiusPermille), .thinnest = s.minRadiusCm, .height = whole(s.heightPermille), .lowest = s.minHeightCm, .sink = s.sinkCm};
}
} // namespace

void validateTreeTrunkColliderSettings(const TreeTrunkColliderSettings& s) {
    const SmallMemory memory;
    if (!nemi_fdg_trunk_good(rules(s)) || s.maxPerQuery < 1 || s.maxPerQuery > 100000) throw std::invalid_argument("TerraWeave trunk collider settings");
}

std::optional<TreeTrunkCollider> makeTreeTrunkCollider(const FoliageInstance& tree, const TreeTrunkShape& shape, const TreeTrunkColliderSettings& s) {
    const SmallMemory memory;
    const Trunk t = nemi_fdg_trunk(shape.radiusCm, shape.heightCm, whole(tree.scalePermille), tree.heightCm, rules(s));
    if (!t.height) return std::nullopt;
    TreeTrunkCollider c;
    c.tree = {tree.key, tree.speciesId};
    c.xCm = tree.xCm, c.zCm = tree.zCm;
    c.baseYCm = t.base, c.radiusCm = t.radius, c.heightCm = t.height;
    return c;
}
} // namespace nemi::terraweave
