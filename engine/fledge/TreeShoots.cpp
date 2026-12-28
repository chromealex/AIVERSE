#include "TreeShoots.h"
#include "TreeLook.h"
#include "engine/world/TerraWeaveArborCones.h"

namespace nemi::fledge {
using namespace terraweave;
using detail::SmallMemory;
using detail::items;

static_assert(sizeof(ArborShoot) == sizeof(TreeShoot) && offsetof(ArborShoot, parentShoot) == offsetof(TreeShoot, parent) && offsetof(ArborShoot, baseCm) == offsetof(TreeShoot, base) &&
              offsetof(ArborShoot, branchT) == offsetof(TreeShoot, at) && offsetof(ArborShoot, tipRadiusCm) == offsetof(TreeShoot, end));
static_assert(sizeof(ArborShootLeaf) == sizeof(ShootLeaf) && offsetof(ArborShootLeaf, direction) == offsetof(ShootLeaf, way) && offsetof(ArborShootLeaf, station) == offsetof(ShootLeaf, station) &&
              offsetof(ArborShootLeaf, petioleCm) == offsetof(ShootLeaf, stalk));
static_assert(sizeof(ArborSprigPlacement) == sizeof(SprigCopy) && offsetof(ArborSprigPlacement, side) == offsetof(SprigCopy, side) && offsetof(ArborSprigPlacement, station) == offsetof(SprigCopy, station));
static_assert(sizeof(ArborSeedCone) == sizeof(SeedCone) && offsetof(ArborSeedCone, axis) == offsetof(SeedCone, axis) && offsetof(ArborSeedCone, scaleCount) == offsetof(SeedCone, scales));

template <class T> static auto all(const std::vector<T>& list) { return items(std::span(list)); }

ArborShootLayout treeShoots(const TreeSkeleton& tree, const ArborMeshSettings& settings, std::string_view species, uint32_t most) {
    const detail::ThreadMemory memory;
    ArborShootLayout out;
    std::array<int32_t, 1> problem{};
    out.shoots = detail::copiedAs<ArborShoot>(nemi_fdg_tree_shoots(all(tree.branches), all(tree.leaves), tree.seed, detail::treeLook(settings), detail::given(species), int32_t(most),
        {[](void* list, ShootLeaf l) { static_cast<std::vector<ArborShootLeaf>*>(list)->push_back(std::bit_cast<ArborShootLeaf>(l)); }, &out.leaves}, items(std::span(problem))));
    if (problem[0]) throw std::invalid_argument("Arbor shoots require preceding parents");
    return out;
}
arbor_detail::V3 treeShootPoint(const ArborShoot& shoot, float station) {
    const auto p = nemi_fdg_tree_shoot_at(items(std::span(&shoot, 1)), station);
    return {p.x, p.y, p.z};
}
std::vector<ArborSprigPlacement> treeSprigCopies(const ArborShootLayout& crown, std::string_view species) {
    const SmallMemory memory;
    return detail::copiedAs<ArborSprigPlacement>(nemi_fdg_tree_sprig_copies(all(crown.shoots), all(crown.leaves), detail::given(species)));
}
std::vector<ArborSeedCone> treeCones(const ArborShootLayout& crown, std::string_view species, uint64_t age, uint64_t mature) {
    const SmallMemory memory;
    return detail::copiedAs<ArborSeedCone>(nemi_fdg_tree_cones(all(crown.shoots), detail::given(species), age, mature));
}
} // namespace nemi::fledge
