#include "engine/world/fledge/TreeMesh.h"
#include "engine/fledge/Call.h"
#include "engine/world/fledge/TreeLook.h"
#include "engine/world/TerraWeaveBranchLod.h"
#include "engine/world/TerraWeaveTreeLimbColliders.h"

namespace nemi::fledge {
using namespace terraweave;
using detail::SmallMemory;
using detail::ThreadMemory;
using detail::items;

static_assert(sizeof(ArborVertex) == sizeof(Skin) && offsetof(ArborVertex, color) == offsetof(Skin, colour));
static_assert(sizeof(TreeLimbCapsule) == sizeof(Capsule) && offsetof(TreeLimbCapsule, bx) == offsetof(Capsule, b) &&
              offsetof(TreeLimbCapsule, radiusCm) == offsetof(Capsule, radius) && offsetof(TreeLimbCapsule, branch) == offsetof(Capsule, branch));

static auto branches(const TreeSkeleton& t) { return items(std::span(t.branches)); }
static auto leaves(const TreeSkeleton& t) { return items(std::span(t.leaves)); }
static auto floats(const std::vector<float>& list) { return items(std::span(list)); }

static void check(int32_t problem) {
    if (problem == 1) throw std::invalid_argument("TerraWeave Arbor mesh settings or branch");
    if (problem == 2) throw std::invalid_argument("TerraWeave Arbor growth view");
    if (problem == 3) throw std::invalid_argument("TerraWeave Arbor requires preceding parents");
}
static fl_fn_TreeFace__void into(std::vector<uint32_t>& corners) {
    return {[](void* list, TreeFace f) {
                auto& all = *static_cast<std::vector<uint32_t>*>(list);
                all.insert(all.end(), {uint32_t(f.a), uint32_t(f.b), uint32_t(f.c)});
            }, &corners};
}

ArborMesh treeMesh(const TreeSkeleton& tree, const ArborMeshSettings& settings, int32_t branchOnly, bool outerLeafOnly) {
    const ThreadMemory memory;
    ArborMesh out;
    std::array<int32_t, 1> problem{};
    out.vertices = detail::copiedAs<ArborVertex>(nemi_fdg_tree_mesh(branches(tree), leaves(tree), tree.seed, float(tree.heightCm), detail::treeLook(settings), branchOnly,
                                                                   outerLeafOnly, into(out.indices), items(std::span(problem))));
    check(problem[0]);
    return out;
}
ArborMesh treeMeshAtAge(const ArborGrowthView& age, const ArborMeshSettings& settings) {
    const ThreadMemory memory;
    const TreeSkeleton& tree = *age.reference;
    ArborMesh out;
    std::array<int32_t, 1> problem{};
    out.vertices = detail::copiedAs<ArborVertex>(nemi_fdg_tree_mesh_at_age(branches(tree), leaves(tree), tree.seed, float(tree.heightCm), detail::treeLook(settings), floats(age.visible),
        floats(age.startRadius), floats(age.endRadius), floats(age.tipTaper), floats(age.leafAt), floats(age.leafScale), items(std::span(age.branchColor)),
        items(std::span(age.leafColor)), age.mossColor, age.moss, into(out.indices), items(std::span(problem))));
    check(problem[0]);
    return out;
}

std::vector<arbor_detail::BranchCurve> treeCurves(const TreeSkeleton& tree, const ArborMeshSettings& settings) {
    const ThreadMemory memory;
    std::array<int32_t, 1> problem{};
    const fl_arr_f32 row = nemi_fdg_tree_curves(branches(tree), tree.seed, detail::treeLook(settings), items(std::span(problem)));
    check(problem[0]);
    std::vector<arbor_detail::BranchCurve> out(tree.branches.size());
    const float* at = row.ptr;
    for (auto& c : out) {
        c.start = {at[0], at[1], at[2]};
        c.rings = uint32_t(at[3]);
        c.spacing = uint32_t(at[4]);
        c.points.assign(at + 5, at + 5 + 4 * (c.rings + 1));
        at += 5 + c.points.size();
    }
    return out;
}
arbor_detail::V3 treeCurvePoint(std::span<const float> points, uint32_t spacing, float t) {
    const SmallMemory memory;
    const auto p = nemi_fdg_tree_curve_at(detail::view(points), int32_t(spacing), t);
    return {p.x, p.y, p.z};
}

std::vector<TreeLimbCapsule> treeCapsules(const TreeSkeleton& tree, const ArborGrowthView* age, const ArborMeshSettings& settings, const TreeLimbColliderSettings& limits) {
    const SmallMemory memory;
    static const ArborGrowthView none;
    const ArborGrowthView& a = age ? *age : none;
    Hard hard{};
    hard.thinnest = limits.minRadiusCm; hard.highest = limits.maxLowestPointCm; hard.share = int32_t(limits.radiusPermille);
    hard.most = int32_t(limits.maxCapsules); hard.trunk = limits.includeTrunk;
    std::array<int32_t, 1> problem{};
    auto out = detail::copiedAs<TreeLimbCapsule>(nemi_fdg_tree_capsules(branches(tree), leaves(tree), tree.seed, detail::treeLook(settings), hard, age != nullptr, floats(a.visible),
        floats(a.startRadius), floats(a.endRadius), floats(a.tipTaper), floats(a.leafAt), floats(a.leafScale), items(std::span(problem))));
    check(problem[0]);
    if (out.size() > limits.maxCapsules) throw std::length_error("TerraWeave limb collider budget");
    return out;
}
} // namespace nemi::fledge

namespace nemi::terraweave {
ArborMesh buildArborBranchMesh(const TreeSkeleton& tree, size_t branchIndex, BranchDetail detail, ArborMeshSettings base) {
    if (branchIndex >= tree.branches.size()) throw std::out_of_range("TerraWeave branch index");
    if (detail > BranchDetail::Minimal) throw std::invalid_argument("TerraWeave branch detail");
    {
        const fledge::detail::SmallMemory memory;
        base = fledge::detail::cutTo(base, nemi_fdg_tree_branch_cut(fledge::detail::treeLook(base), branchIndex == 0, int32_t(detail)));
    }
    if (base.organicBranches) return buildArborMesh(tree, base, int32_t(branchIndex), detail != BranchDetail::Full);
    TreeSkeleton section;
    section.speciesId = tree.speciesId;
    section.seed = tree.seed;
    section.heightCm = tree.heightCm;
    section.crownRadiusCm = tree.crownRadiusCm;
    section.branches.push_back(tree.branches[branchIndex]);
    section.branches[0].parent = -1; // only for the mesh; the node of the renderer keeps the real one
    for (LeafCluster leaf : tree.leaves) {
        if (leaf.parentBranch != int32_t(branchIndex)) continue;
        leaf.parentBranch = 0;
        section.leaves.push_back(leaf);
    }
    // The outermost cluster stays, so that a branch does not change as a whole.
    if (detail != BranchDetail::Full && section.leaves.size() > 1) section.leaves.erase(section.leaves.begin(), section.leaves.end() - 1);
    return buildArborMesh(section, base);
}
} // namespace nemi::terraweave
