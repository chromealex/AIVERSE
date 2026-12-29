// Calls draw_order.fdg and batch_choice.fdg of engine/fledge for DrawOrder.h, AutoCpuBatchPolicy.h and CpuMdiAdaptivePolicy.h.
#include "engine/render/DrawOrder.h"
#include "engine/render/AutoCpuBatchPolicy.h"
#include "engine/render/CpuMdiAdaptivePolicy.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::render {
namespace {

using Key = ::DrawKey;
using Group = ::DrawGroup;
static_assert(sizeof(DrawKey) == sizeof(Key) && offsetof(DrawKey, material) == offsetof(Key, material) &&
              offsetof(DrawKey, depth) == offsetof(Key, depth) && offsetof(DrawKey, bits) == offsetof(Key, bits));
static_assert(sizeof(DrawGroup) == sizeof(Group) && offsetof(DrawGroup, first) == offsetof(Group, first) &&
              offsetof(DrawGroup, allowed) == offsetof(Group, allowed));

BatchLane lane(const AutoCpuBatchPolicy::Lane& l) {
    BatchLane b{};
    b.direct = l.directMs, b.indirect = l.mdiMs;
    b.direct_samples = l.directSamples, b.indirect_samples = l.mdiSamples;
    b.asked = l.opportunities, b.refused = l.mdiNoSubmission;
    return b;
}

bool keep(AutoCpuBatchPolicy::Lane& l, const BatchLane& b) {
    l.directMs = b.direct, l.mdiMs = b.indirect;
    l.directSamples = uint32_t(b.direct_samples), l.mdiSamples = uint32_t(b.indirect_samples);
    l.opportunities = uint32_t(b.asked), l.mdiNoSubmission = uint32_t(b.refused);
    return b.chosen;
}

BatchCost cost(const CpuMdiAdaptiveFeedback& f) {
    BatchCost c{};
    c.mean = f.avgUsPerCommand, c.samples = f.samples;
    c.asked = f.opportunities, c.submitted = f.successfulSubmissions, c.tried = f.measuredAttempts;
    return c;
}

bool keep(CpuMdiAdaptiveFeedback& f, const BatchCost& c) {
    f.avgUsPerCommand = c.mean, f.samples = uint32_t(c.samples);
    f.opportunities = c.asked, f.successfulSubmissions = c.submitted, f.measuredAttempts = c.tried;
    return c.chosen;
}

} // namespace

std::vector<DrawKey>& DrawOrder::begin(size_t count) {
    rows_.clear();
    rows_.reserve(count);
    found_ = 0;
    active_ = false;
    return rows_;
}

DrawOrder::Found DrawOrder::findGroups(size_t least, size_t most) {
    of_.resize(rows_.size());
    groups_.resize(std::min<size_t>(rows_.size(), 2048));
    const DrawGroups g = nemi_fdg_draw_groups({reinterpret_cast<Key*>(rows_.data()), int64_t(rows_.size())}, {of_.data(), int64_t(of_.size())},
        {reinterpret_cast<Group*>(groups_.data()), int64_t(groups_.size())}, int32_t(least), int32_t(most));
    found_ = size_t(g.count);
    return {size_t(g.count), size_t(g.ready), g.over};
}

size_t DrawOrder::setModes(std::span<const uint32_t> items, size_t count) {
    rowModes_.resize(rows_.size());
    const int32_t together = nemi_fdg_draw_modes({of_.data(), int64_t(of_.size())},
        {reinterpret_cast<Group*>(groups_.data()), int64_t(groups_.size())}, {rowModes_.data(), int64_t(rowModes_.size())});
    modes_.assign(count, Alone);
    for (size_t i = 0; i < items.size(); ++i) modes_[items[i]] = rowModes_[i];
    active_ = true;
    return size_t(together);
}

void DrawOrder::arrange(std::span<uint32_t> items, const DrawOrderHow& h) {
    DrawHow how{};
    how.split = h.splitFlags, how.back_to_front = h.backToFront, how.palette = h.palette, how.buffers = h.buffers;
    how.shared = h.shared && active_;
    nemi_fdg_draw_arrange({reinterpret_cast<Key*>(rows_.data()), int64_t(rows_.size())}, {rowModes_.data(), int64_t(rowModes_.size())}, how,
        {items.data(), int64_t(items.size())});
}

size_t DrawOrder::retainedBytes() const {
    return rows_.capacity() * sizeof(DrawKey) + of_.capacity() * sizeof(int32_t) + groups_.capacity() * sizeof(DrawGroup) +
        rowModes_.capacity() + modes_.capacity();
}

size_t AutoCpuBatchPolicy::bucket(size_t items) { return size_t(nemi_fdg_batch_size_class(int64_t(items))); }

bool AutoCpuBatchPolicy::useMdi(size_t phase, size_t items) { return autoCpuMdiPermit(*this, true, true, phase, items, 0); }

void AutoCpuBatchPolicy::recordNoSubmission(size_t phase, size_t items) {
    if (phase >= lanes.size()) return;
    auto& l = lanes[phase][bucket(items)];
    keep(l, nemi_fdg_batch_refuse(lane(l), int64_t(items)));
}

void AutoCpuBatchPolicy::observe(size_t phase, size_t items, bool mdi, double ms) {
    if (phase >= lanes.size()) return;
    auto& l = lanes[phase][bucket(items)];
    keep(l, nemi_fdg_batch_took(lane(l), int64_t(items), mdi, ms));
}

bool autoCpuMdiPermit(AutoCpuBatchPolicy& policy, bool autoMode, bool learning, size_t phase, size_t items, size_t minimumItems) {
    AutoCpuBatchPolicy::Lane other;   // of a pass that has none
    auto& l = phase < policy.lanes.size() ? policy.lanes[phase][AutoCpuBatchPolicy::bucket(items)] : other;
    if (autoMode && learning && phase >= policy.lanes.size()) items = 0;
    return keep(l, nemi_fdg_batch_allow(lane(l), autoMode, learning, int64_t(items), int64_t(minimumItems)));
}

bool CpuMdiAdaptiveFeedback::permit(double budgetUsPerCommand, uint32_t probeEvery) {
    return keep(*this, nemi_fdg_batch_permit(cost(*this), budgetUsPerCommand, probeEvery));
}

void CpuMdiAdaptiveFeedback::observe(double elapsedUs, uint32_t distinctCommands, bool submitted) {
    keep(*this, nemi_fdg_batch_spent(cost(*this), elapsedUs, distinctCommands, submitted));
}

} // namespace nemi::render
