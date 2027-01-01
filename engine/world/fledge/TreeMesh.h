#pragma once
// Bark, leaves, curves and colliders of trees, written in Fledge: tree_mesh.fdg, tree_curves.fdg. engine/world/TerraWeaveArborMesh.h and
// TerraWeaveTreeLimbColliders.h are what other code uses. All of these throw std::invalid_argument for input that is not sound.
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::terraweave {
struct ArborGrowthView;
struct ArborMesh;
struct ArborMeshSettings;
struct TreeLimbCapsule;
struct TreeLimbColliderSettings;
struct TreeSkeleton;
namespace arbor_detail {
struct BranchCurve;
struct V3;
} // namespace arbor_detail
} // namespace nemi::terraweave

namespace nemi::fledge {
terraweave::ArborMesh treeMesh(const terraweave::TreeSkeleton& tree, const terraweave::ArborMeshSettings& settings, int32_t branchOnly, bool outerLeafOnly);
terraweave::ArborMesh treeMeshAtAge(const terraweave::ArborGrowthView& age, const terraweave::ArborMeshSettings& settings);
std::vector<terraweave::arbor_detail::BranchCurve> treeCurves(const terraweave::TreeSkeleton& tree, const terraweave::ArborMeshSettings& settings);
terraweave::arbor_detail::V3 treeCurvePoint(std::span<const float> points, uint32_t spacing, float t);
// With an age the tree is the grown one of that view.
std::vector<terraweave::TreeLimbCapsule> treeCapsules(const terraweave::TreeSkeleton& tree, const terraweave::ArborGrowthView* age,
                                                      const terraweave::ArborMeshSettings& settings, const terraweave::TreeLimbColliderSettings& limits);
} // namespace nemi::fledge
