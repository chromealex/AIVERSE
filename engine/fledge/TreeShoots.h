#pragma once
// Fine wood, leaves, sprigs and cones at the ends of branches, written in Fledge: tree_shoots.fdg. engine/world/TerraWeaveArborShoots.h and
// TerraWeaveArborCones.h are what other code uses.
#include <cstdint>
#include <string_view>
#include <vector>

namespace nemi::terraweave {
struct ArborMeshSettings;
struct ArborSeedCone;
struct ArborShoot;
struct ArborShootLayout;
struct ArborSprigPlacement;
struct TreeSkeleton;
namespace arbor_detail {
struct V3;
}
} // namespace nemi::terraweave

namespace nemi::fledge {
// Throws std::invalid_argument for a branch before its parent.
terraweave::ArborShootLayout treeShoots(const terraweave::TreeSkeleton& tree, const terraweave::ArborMeshSettings& settings, std::string_view species, uint32_t most);
terraweave::arbor_detail::V3 treeShootPoint(const terraweave::ArborShoot& shoot, float station);
std::vector<terraweave::ArborSprigPlacement> treeSprigCopies(const terraweave::ArborShootLayout& crown, std::string_view species);
std::vector<terraweave::ArborSeedCone> treeCones(const terraweave::ArborShootLayout& crown, std::string_view species, uint64_t age, uint64_t mature);
} // namespace nemi::fledge
