#pragma once

#include <chrono>
#include <cstdint>
#include <optional>

namespace aiverse::render::strata {

// Presentation diagnostics for one loaded scene in one view.
struct FrameStats {
    using Clock = std::chrono::steady_clock;
    static constexpr unsigned window = 300;
    std::uint64_t lastDraws = 0, lastClusters = 0, lastFallbacks = 0, lastTris = 0;
    double tris = 0, calls = 0, shadowTris = 0;
    std::optional<Clock::time_point> previous;

    double observe(Clock::time_point now) {
        const double ms = previous ? std::chrono::duration<double, std::milli>(now - *previous).count() : 0;
        previous = now;
        return ms;
    }

    // The first 300 samples span 299 intervals. Subsequent windows share
    // the last timestamp of the previous window and span 300 intervals.
    std::optional<double> logFrame(Clock::time_point now) {
        if (!start_) start_ = now;
        else ++intervals_;
        if (++frames_ < window) return std::nullopt;
        const double ms = std::chrono::duration<double, std::milli>(now - *start_).count() / intervals_;
        start_ = now;
        frames_ = intervals_ = 0;
        return ms;
    }

private:
    std::optional<Clock::time_point> start_;
    unsigned frames_ = 0, intervals_ = 0;
};

} // namespace aiverse::render::strata
