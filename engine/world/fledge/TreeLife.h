#pragma once
// One tree for its whole life, written in Fledge: tree_life.fdg. engine/world/TerraWeaveArborLife.h is what other code uses.
#include <cstdint>
#include <vector>

namespace nemi::terraweave {
struct ArborBarkSurface;
struct ArborGrowthView;
struct ArborLifePlan;
struct ArborLifeState;
struct TreeSkeleton;
} // namespace nemi::terraweave

namespace nemi::fledge {
// Throws std::invalid_argument for a tree with no trunk or with a branch before its parent.
terraweave::ArborLifePlan treeLife(terraweave::TreeSkeleton tree);
terraweave::ArborGrowthView treeLifeView(const terraweave::ArborLifePlan& plan, const terraweave::ArborLifeState& state);
terraweave::ArborBarkSurface treeLifeBark(const terraweave::ArborLifeState& state);
std::vector<float> treeLifeAges(uint64_t mature, uint64_t lifespan, float last, uint32_t count);
} // namespace nemi::fledge
