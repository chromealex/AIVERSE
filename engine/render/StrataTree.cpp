// Calls engine/fledge/strata_tree.fdg.
#include "StrataBuilder.h"
#include "engine/fledge/Call.h"

namespace nemi::render::strata {
using namespace fledge::detail;
namespace {

// Fledge reads the clusters where they are, as whole numbers and as floats.
static_assert(sizeof(ClusterNode) == 28 && sizeof(ClusterBounds) == 24);
fl_arr_int words(const std::vector<ClusterNode>& nodes) {
    return {reinterpret_cast<int32_t*>(const_cast<ClusterNode*>(nodes.data())), int64_t(nodes.size() * 7)};
}
fl_arr_f32 numbers(const std::vector<ClusterNode>& nodes) {
    return {reinterpret_cast<float*>(const_cast<ClusterNode*>(nodes.data())), int64_t(nodes.size() * 7)};
}

} // namespace

bool validate(const std::vector<ClusterNode>& nodes, const std::vector<uint32_t>& roots) {
    const SmallMemory memory;
    return nemi_fdg_strata_valid(words(nodes), numbers(nodes), view(roots));
}

bool complete(const Asset& a) {
    if (a.indices.size() > kMost) return false;
    const SmallMemory memory;
    return nemi_fdg_strata_complete(words(a.nodes), numbers(a.nodes), view(a.roots),
                                    {reinterpret_cast<float*>(const_cast<ClusterBounds*>(a.bounds.data())), int64_t(a.bounds.size() * 6)},
                                    int32_t(a.indices.size()));
}

bool select(const std::vector<ClusterNode>& nodes, const std::vector<uint32_t>& roots, const SelectionInput& input, SelectionOutput& out) {
    static thread_local std::vector<uint32_t> shown; // as long as the largest model
    out = {};
    if (!input.errorPixels || (!input.previousRefined && input.previousRefinedCount) || (input.previousRefined && input.previousRefinedCount != nodes.size()))
        return false;
    if (shown.size() < nodes.size()) shown.resize(nodes.size());
    if (input.hysteresisFraction > 0.f) out.refinedNodes.resize(nodes.size());
    StrataAsk ask{};
    ask.most = input.maxVisibleNodes;
    ask.pixels = input.thresholdPixels;
    ask.calm = input.hysteresisFraction;
    ask.known = input.topologyValidated;
    const SmallMemory memory;
    const StrataCut cut = nemi_fdg_strata_cut(words(nodes), numbers(nodes), view(roots), view(std::span(input.errorPixels, input.errorCount)), ask,
                                              {const_cast<uint8_t*>(input.previousRefined), int64_t(input.previousRefinedCount)}, view(shown),
                                              {out.refinedNodes.data(), int64_t(out.refinedNodes.size())});
    out.nodes.assign(shown.begin(), shown.begin() + cut.count);
    out.missingRefinements = uint32_t(cut.missing);
    out.budgetExceeded = cut.past;
    return cut.good;
}

} // namespace nemi::render::strata
