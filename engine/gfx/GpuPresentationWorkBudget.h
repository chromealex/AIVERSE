// What the views of one frame may ask of a device for work that is not needed for the picture to be right: counts, not time or memory. On the
// thread of the device only, and nothing is given back when the work fails. The rules are in Fledge: engine/fledge/gpu_budget.fdg.
#pragma once
#include <cstdint>

namespace nemi::gfx {

class GpuPresentationWorkBudget {
public:
    static constexpr uint32_t kMaxItems = 16, kMaxCommandSlots = 1024;
    static constexpr uint64_t kMaxNodeVisits = 262144, kMaxRangePairs = 131072;
    enum class Result : uint8_t { Accepted, Invalid, Exhausted };
    struct Work {
        uint32_t items = 0, commandSlots = 0;
        uint64_t nodeVisits = 0, rangePairs = 0;
    };
    // The most that a group can need: each item may go through all nodes and compare every pair of the ranges it chose.
    static Work plan(uint32_t items, uint32_t capacity, uint64_t nodes) {
        if (!items || items > kMaxItems || !capacity || capacity > 256 || !nodes || nodes > kMaxNodeVisits) return {};
        const uint32_t slots = capacity < 2 ? 2 : capacity;
        return {items, items * slots, items * nodes, uint64_t(items) * capacity * (capacity - 1) / 2};
    }
    Result reserve(uint64_t frame, uint64_t fence, uint64_t completed, const Work& work);
    Work used() const { return {uint32_t(row_[2]), uint32_t(row_[3]), uint64_t(row_[4]), uint64_t(row_[5])}; }

private:
    int64_t row_[6] = {}; // PICTURE_ROW of gpu_budget.fdg
};

} // namespace nemi::gfx
