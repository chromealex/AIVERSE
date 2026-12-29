// Calls engine/fledge/strata_tree.fdg.
#include "StrataView.h"
#include "engine/fledge/Call.h"

#include <cmath>
#include <limits>
#include <utility>
#include <vector>

namespace nemi::render::strata {
using namespace fledge::detail;
namespace {
bool fail(std::string* error, const char* reason) {
    if (error) *error = reason;
    return false;
}
bool validBounds(const ClusterBounds& b) {
    for (uint32_t axis = 0; axis != 3; ++axis)
        if (!std::isfinite(b.min[axis]) || !std::isfinite(b.max[axis]) ||
            b.min[axis] > b.max[axis])
            return false;
    return true;
}
} // namespace

bool planView(const Asset& source, const ViewConfig& config,
              ViewPlan& out, std::string* error,
              const std::vector<uint8_t>* residentMask) {
    if (error) error->clear();
    if (config.width <= 0 || config.height <= 0 ||
        config.width > 32768 || config.height > 32768 ||
        !std::isfinite(config.errorThresholdPixels) ||
        config.errorThresholdPixels <= 0 || config.maxSelectedNodes == 0 ||
        !std::isfinite(config.hysteresisFraction) ||
        config.hysteresisFraction < 0.f ||
        config.hysteresisFraction > .45f ||
        (config.previousRefined &&
         config.previousRefined->size()!=source.nodes.size()))
        return fail(error, "invalid Strata view dimensions or LOD policy");

    for (float value : config.objectToClip.m)
        if (!std::isfinite(value))
            return fail(error, "nonfinite Strata object-to-clip matrix");

    // Topology and range validation is O(all nodes): staged sources were
    // validated once at staging and pass trustedSource.
    const bool known = config.trustedSource;
    if (!known) {
        if (!validate(source.nodes, source.roots) ||
            source.bounds.size() != source.nodes.size())
            return fail(error, "invalid Strata cluster topology/bounds count");

        // Disk-backed sources may have released their redundant CPU index
        // payload after root GPU validation. Ranges are still checked against
        // the immutable logical count recorded before the release.
        const size_t logicalIndices=source.logicalIndexCount();
        for (size_t i = 0; i < source.nodes.size(); ++i) {
            const auto& node = source.nodes[i];
            if (!validBounds(source.bounds[i]) ||
                node.firstIndex > logicalIndices ||
                node.indexCount > logicalIndices - node.firstIndex)
                return fail(error, "invalid Strata cluster bounds/index range");
        }
    }

    const size_t count = source.nodes.size();
    if (residentMask && residentMask->size() != count) return fail(error, "incorrect Strata physical residency mask size");
    if (count > kMost / 7) return fail(error, "too many Strata clusters");
    StrataSight sight{};
    std::memcpy(&sight.clip, config.objectToClip.m, sizeof sight.clip);
    sight.width = float(config.width);
    sight.height = float(config.height);
    sight.zero = config.clipDepthZeroToOne;
    sight.cull = config.frustumCull;
    sight.calm = config.coarsenOutsideFrustum;
    StrataAsk ask{};
    ask.pixels = config.errorThresholdPixels;
    ask.calm = config.hysteresisFraction;
    ask.most = config.maxSelectedNodes;
    ask.known = true; // checked above, or when it was staged
    ViewPlan planned;
    if (config.hysteresisFraction > 0.f) planned.refinedNodes.resize(count);
    static thread_local std::vector<uint32_t> shown; // as long as the largest model
    if (shown.size() < count) shown.resize(count);
    static_assert(sizeof(ClusterNode) == 28 && sizeof(ClusterBounds) == 24);
    void* nodes = const_cast<ClusterNode*>(source.nodes.data());
    const auto words = int64_t(count * 7);
    const auto bytes = [](const std::vector<uint8_t>* list) {
        return list ? fl_arr_u8{const_cast<uint8_t*>(list->data()), int64_t(list->size())} : fl_arr_u8{};
    };
    const SmallMemory memory;
    const StrataPlan plan = nemi_fdg_strata_plan({static_cast<int32_t*>(nodes), words}, {static_cast<float*>(nodes), words}, view(source.roots),
                                                 {reinterpret_cast<float*>(const_cast<ClusterBounds*>(source.bounds.data())), int64_t(source.bounds.size() * 6)}, sight,
                                                 bytes(residentMask), ask, bytes(config.previousRefined), view(shown), {planned.refinedNodes.data(), int64_t(planned.refinedNodes.size())});
    if (!plan.cut.good) return fail(error, "Strata nodes not resident or selection budget exhausted");
    planned.testedNodes = uint32_t(plan.cut.count + plan.culled);
    planned.culledNodes = uint32_t(plan.culled);
    planned.missingRefinements = uint32_t(plan.cut.missing);
    planned.budgetExceeded = plan.cut.past;
    planned.triangles = uint64_t(plan.triangles);
    planned.ranges.reserve(size_t(plan.cut.count));
    for (int32_t i = 0; i < plan.cut.count; ++i) {
        const uint32_t index = shown[size_t(i)];
        const auto& node = source.nodes[index];
        planned.ranges.push_back({index, node.firstIndex, node.indexCount, node.materialGroup});
    }
    out = std::move(planned);
    return true;
}
} // namespace nemi::render::strata
