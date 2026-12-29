// GPU pass timeline statistics for renderbench (NEMI_GPU_PASSES=1): reads the device's per-encoder GPU
// timeline (gfx::Device::takeGpuPassTimeline, Metal stage-boundary timestamps) every frame, sums the encoders
// of one label per frame and reports per label the mean / p50 / p95 / max GPU milliseconds over the frames
// in which the label ran, plus the frame span (first encoder start .. last encoder end). With
// NEMI_FRAME_TRACE every completed frame is also written as a {"gpu":serial,...} line next to the CPU
// frame lines (FrameStalls), so an offline script can join them by device frame serial.
// Diagnostics only: no stall, no effect on rendering.
#pragma once
#include "engine/data/Json.h"
#include "engine/gfx/Gfx.h"
#include "FrameStalls.h"
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace nemi::bench {

struct GpuPassStats {
    bool requested = false, enabled = false, tried = false;
    uint64_t frames = 0, dropped = 0;
    std::vector<float> frameMs;
    std::map<std::string, std::vector<float>> perLabel;   // per frame where the label ran: summed ms
    std::map<std::string, uint64_t> encoders;
    std::function<void(const std::map<std::string, float>&)> onFrame;   // walk stats overlay

    void configure() {
        const char* env = std::getenv("NEMI_GPU_PASSES");
        requested = requested || (env && *env == '1');   // the walk stats overlay may have asked already
    }
    void poll(gfx::Device& d, FrameStalls& stalls, bool count) {
        if(!requested) return;
        if(!tried) { tried = true; enabled = d.enableGpuPassTimeline(true);
            std::fprintf(stderr, "gpu passes: %s\n", enabled ? "per-encoder GPU timeline on" : "not supported by this device"); }
        if(!enabled) return;
        for(const auto& f : d.takeGpuPassTimeline()) {
            // Encoders overlap on the GPU: each elementary interval of the frame is shared equally by the encoders
            // running in it, so a label's share sums to the frame's busy time (no double counting).
            std::vector<fledge::BenchPass> passes;
            for(const auto& p : f.passes) passes.push_back({p.label, p.startMs, p.ms});
            const auto sum = fledge::benchCardShares(passes);
            if(onFrame) onFrame(sum);
            for(const auto& p : f.passes) ++encoders[p.label];
            dropped += f.dropped;
            if(count) {
                ++frames; frameMs.push_back(float(f.frameMs));
                for(const auto& [k, v] : sum) perLabel[k].push_back(v);
            }
            if(stalls.trace) stalls.traceLine(fledge::benchCardLine(f.frame, f.frameMs, f.encoders, sum));
        }
    }
    Json report() const {
        if(enabled) return Json::parse(fledge::benchCardReport(frames, dropped, frameMs, perLabel, encoders));
        Json out = Json::object();
        out.set("requested", Json::fromBool(requested));
        out.set("enabled", Json::fromBool(false));
        return out;
    }
};

} // namespace nemi::bench
