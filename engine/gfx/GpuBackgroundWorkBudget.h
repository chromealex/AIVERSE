// Whether a device may take a piece of work in the background now: one for all its users, whose limits none of them can change. On the thread
// of the device only. A piece counts even if it is not sent after all. The rules are in Fledge: engine/fledge/gpu_budget.fdg.
#pragma once
#include <cstdint>

namespace nemi::gfx {

class GpuBackgroundWorkBudget {
public:
    static constexpr uint64_t kMinFrameGap = 8;
    static constexpr uint64_t kWindowFrames = 128;
    static constexpr uint32_t kMaxAttempts = 16;
    static constexpr uint64_t kMaxLogicalWork = 65536;
    static constexpr uint64_t kMaxReadbackBytes = 512u * 1024u;

    enum class Result : uint8_t { Accepted, Invalid, Busy, Cadence, Exhausted };
    struct Stats {
        uint64_t accepted = 0, invalid = 0, busy = 0, cadence = 0, exhausted = 0;
        uint64_t lastFrame = 0, lastFence = 0;
    };

    Result reserve(uint64_t frame, uint64_t fence, uint64_t completed, uint64_t logicalWork, uint64_t readbackBytes);
    Stats stats() const {
        const auto at = [this](int i) { return uint64_t(row_[i]); };
        return {at(0), at(1), at(2), at(3), at(4), at(5), at(6)};
    }

private:
    int64_t row_[9] = {}; // BACKGROUND_ROW of gpu_budget.fdg
};

} // namespace nemi::gfx
