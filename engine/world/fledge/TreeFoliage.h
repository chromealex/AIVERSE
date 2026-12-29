#pragma once
// Pictures of grown trees, written in Fledge: tree_foliage.fdg. engine/world/TerraWeaveArborGrowthMesh.h is what other code uses; its
// types are the ones that Fledge writes.
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::terraweave {
struct ArborMesh;
struct ArborSprigPlace;
struct GrownTierSettings;
} // namespace nemi::terraweave

namespace nemi::fledge {
// A tree that has grown: the lists of its nodes and of its form (trees.fdg), its seed and the branch of each chain.
struct GrownTree {
    std::span<const int32_t> growth, form;
    uint64_t seed;
    std::span<const int32_t> owner;
};
terraweave::GrownTierSettings treeDetail(int32_t level, float sprigCm, size_t shoots);
terraweave::GrownTierSettings bareTreeDetail(int32_t level, float trunkCm);
std::vector<terraweave::ArborSprigPlace> treeSprigs(const GrownTree& tree, uint32_t pictures);
terraweave::ArborMesh dressedTree(const GrownTree& tree, std::span<const terraweave::ArborSprigPlace> sprigs, const terraweave::GrownTierSettings& detail);
terraweave::ArborMesh treeWood(const GrownTree& tree, const terraweave::GrownTierSettings& detail);
} // namespace nemi::fledge
