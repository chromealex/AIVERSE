#include "engine/world/fledge/TreeLife.h"
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveArborLife.h"

namespace nemi::fledge {
using namespace terraweave;
using detail::SmallMemory;
using detail::items;

template <class T> static auto all(const std::vector<T>& list) { return items(std::span(list)); }

ArborLifePlan treeLife(TreeSkeleton tree) {
    const SmallMemory memory;
    ArborLifePlan plan;
    plan.branches.resize(tree.branches.size());
    plan.leafFraction.resize(tree.leaves.size());
    plan.leafOrder.resize(tree.leaves.size());
    std::array<float, 3> times{};
    if (!nemi_fdg_tree_life(all(tree.branches), all(tree.leaves), tree.seed, all(plan.branches), all(plan.leafFraction), all(plan.leafOrder), items(std::span(times))))
        throw std::invalid_argument("TerraWeave Arbor life needs a trunk and preceding parents");
    plan.trunkLow = times[0];
    plan.trunkSpan = times[1];
    plan.growthSpan = times[2];
    plan.reference = std::move(tree);
    return plan;
}

ArborGrowthView treeLifeView(const ArborLifePlan& plan, const ArborLifeState& s) {
    const SmallMemory memory;
    const TreeSkeleton& tree = plan.reference;
    ArborGrowthView v;
    v.reference = &tree;
    for (auto* list : {&v.visible, &v.startRadius, &v.endRadius, &v.tipTaper}) list->resize(tree.branches.size());
    for (auto* list : {&v.leafAt, &v.leafScale}) list->resize(tree.leaves.size());
    v.branchColor.resize(tree.branches.size());
    v.leafColor.resize(tree.leaves.size());
    const std::array<float, 3> times{plan.trunkLow, plan.trunkSpan, plan.growthSpan};
    const auto moss = nemi_fdg_tree_life_view(all(tree.branches), all(tree.leaves), all(plan.branches), all(plan.leafFraction), all(plan.leafOrder), items(std::span(times)),
        int32_t(s.maturityPermille), int32_t(s.leafCoveragePermille), int32_t(s.agingPermille), int32_t(s.deadwoodPermille), all(v.visible), all(v.startRadius), all(v.endRadius),
        all(v.tipTaper), all(v.leafAt), all(v.leafScale), all(v.branchColor), all(v.leafColor));
    v.mossColor = uint32_t(moss.colour);
    v.moss = moss.amount;
    return v;
}

ArborBarkSurface treeLifeBark(const ArborLifeState& s) {
    const auto b = nemi_fdg_tree_life_bark(int32_t(s.maturityPermille), int32_t(s.agingPermille), int32_t(s.deadwoodPermille));
    return {b.relief, b.rough, b.shade};
}

std::vector<float> treeLifeAges(uint64_t mature, uint64_t lifespan, float last, uint32_t count) {
    const SmallMemory memory;
    return detail::copiedAs<float>(nemi_fdg_tree_life_ages(mature, lifespan, last, int32_t(count)));
}
} // namespace nemi::fledge
