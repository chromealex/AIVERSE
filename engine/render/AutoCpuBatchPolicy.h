#pragma once
// Whether the passes of models draw by indirect commands, learned from times on the processor: engine/fledge/batch_choice.fdg.
// Opt-in. Shadows and what is solid learn apart, and so do small, middle and large passes.
#include <array>
#include <cstddef>
#include <cstdint>

namespace nemi::render {
struct AutoCpuBatchPolicy {
    struct Lane {
        double directMs = 0.0, mdiMs = 0.0;
        uint32_t directSamples = 0, mdiSamples = 0;
        uint32_t opportunities = 0;
        uint32_t mdiNoSubmission = 0;
    };
    std::array<std::array<Lane, 3>, 2> lanes{};
    static size_t bucket(size_t items);
    bool useMdi(size_t phase, size_t items);
    void recordNoSubmission(size_t phase, size_t items);
    void observe(size_t phase, size_t items, bool mdi, double ms);
};

// Ask once for a pass. One that does not learn draws by commands when it is large enough.
bool autoCpuMdiPermit(AutoCpuBatchPolicy& policy, bool autoMode, bool learning, size_t phase, size_t items, size_t minimumItems);
} // namespace nemi::render
