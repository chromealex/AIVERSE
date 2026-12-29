#pragma once
// Walk performance overlay (recipe walk.stats, --stats, web ?stats; issue #484): frame pacing p50 / p95 over the
// last frames, the CPU sections of the frame (FrameStalls scopes: render, gi.update, scene.submit, ...) and, where
// the device has a per-pass GPU timeline (GpuPassStats, NEMI_GPU_PASSES=1), GPU milliseconds per pass. When a
// counter is not available it says so instead of showing zeros (WebGL2 has no per-pass GPU timeline).
// Diagnostics only: reads timings the host already collects; no effect on rendering.
#include "engine/fledge/BenchRules.h"
#include <algorithm>
#include <deque>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace nemi::bench {
struct WalkStats {
    size_t window = 120;                                   // frames kept
    std::deque<float> intervals;                           // ms between frames
    std::map<std::string, std::deque<float>> sections;     // CPU ms per section, per frame (0 when absent)
    std::map<std::string, std::deque<float>> gpu;          // GPU ms per pass label, per GPU frame
    size_t gpuFrames = 0;

    static void push(std::deque<float>& d, float x, size_t n) { d.push_back(x); while(d.size() > n) d.pop_front(); }

    // One finished frame: its interval and its merged CPU scopes (top-level names only).
    void frame(double intervalMs, const std::vector<std::pair<std::string, double>>& cpu) {
        push(intervals, float(intervalMs), window);
        for(auto& [name, d] : sections) {
            auto it = std::find_if(cpu.begin(), cpu.end(), [&](const auto& c) { return c.first == name; });
            push(d, it == cpu.end() ? 0.f : float(it->second), window);
        }
        for(const auto& [name, ms] : cpu) {
            if(name.find('/') != std::string::npos || sections.count(name)) continue;
            auto& d = sections[name];
            d.assign(intervals.size() - 1, 0.f);
            push(d, float(ms), window);
        }
    }
    void gpuFrame(const std::map<std::string, float>& perLabel) {
        ++gpuFrames;
        for(const auto& [name, ms] : perLabel) push(gpu[name], ms, window);
    }
    // Text lines for the overlay (engine/fledge/bench_stats.fdg; also used by the test).
    std::vector<std::string> lines(bool gpuTimeline, size_t top = 6) const {
        const auto lists = [](const std::map<std::string, std::deque<float>>& from) {
            fledge::BenchTimes out;
            for(const auto& [name, d] : from) out[name].assign(d.begin(), d.end());
            return out;
        };
        return fledge::benchWalkLines(std::vector<float>(intervals.begin(), intervals.end()), lists(sections), lists(gpu), gpuTimeline, top);
    }
};
}  // namespace nemi::bench
