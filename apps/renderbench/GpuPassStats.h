// GPU pass timeline statistics for renderbench (AIVERSE_GPU_PASSES=1): reads the device's per-encoder GPU
// timeline (gfx::Device::takeGpuPassTimeline, Metal stage-boundary timestamps) every frame, sums the encoders
// of one label per frame and reports per label the mean / p50 / p95 / max GPU milliseconds over the frames
// in which the label ran, plus the frame span (first encoder start .. last encoder end). With
// AIVERSE_FRAME_TRACE every completed frame is also written as a {"gpu":serial,...} line next to the CPU
// frame lines (FrameStalls), so an offline script can join them by device frame serial.
// Diagnostics only: no stall, no effect on rendering.
#pragma once
#include "engine/data/Json.h"
#include "engine/gfx/Gfx.h"
#include "FrameStalls.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

namespace aiverse::bench {

struct GpuPassStats {
    bool requested = false, enabled = false, tried = false;
    uint64_t frames = 0, dropped = 0;
    std::vector<float> frameMs;
    std::map<std::string, std::vector<float>> perLabel;   // per frame where the label ran: summed ms
    std::map<std::string, uint64_t> encoders;

    void configure() {
        const char* env = std::getenv("AIVERSE_GPU_PASSES");
        requested = env && *env == '1';
    }
    void poll(gfx::Device& d, FrameStalls& stalls, bool count) {
        if(!requested) return;
        if(!tried) { tried = true; enabled = d.enableGpuPassTimeline(true);
            std::fprintf(stderr, "gpu passes: %s\n", enabled ? "per-encoder GPU timeline on" : "not supported by this device"); }
        if(!enabled) return;
        for(const auto& f : d.takeGpuPassTimeline()) {
            std::map<std::string, float> sum;
            for(const auto& p : f.passes) { sum[p.label] += float(p.ms); ++encoders[p.label]; }
            dropped += f.dropped;
            if(count) {
                ++frames; frameMs.push_back(float(f.frameMs));
                for(const auto& [k, v] : sum) perLabel[k].push_back(v);
            }
            if(stalls.trace) {
                std::string line;
                char buf[128];
                std::snprintf(buf, sizeof buf, "{\"gpu\":%llu,\"ms\":%.3f,\"enc\":%u,\"p\":{", (unsigned long long)f.frame, f.frameMs, f.encoders);
                line = buf;
                bool first = true;
                for(const auto& [k, v] : sum) {
                    std::snprintf(buf, sizeof buf, "%s\"%s\":%.3f", first ? "" : ",", k.c_str(), double(v));
                    line += buf; first = false;
                }
                line += "}}";
                stalls.traceLine(line);
            }
        }
    }
    static Json summary(std::vector<float> v, uint64_t total) {
        Json o = Json::object();
        if(v.empty()) return o;
        std::sort(v.begin(), v.end());
        double s = 0; for(float x : v) s += x;
        auto q = [&](double f) { return double(v[std::min(v.size() - 1, size_t(f * double(v.size())))]); };
        o.set("frames", Json::number(int64_t(v.size())));
        o.set("meanMs", Json::number(s / double(v.size()), 3));
        o.set("perFrameMs", Json::number(total ? s / double(total) : 0.0, 3));   // averaged over all timed frames
        o.set("p50Ms", Json::number(q(.5), 3)); o.set("p95Ms", Json::number(q(.95), 3));
        o.set("maxMs", Json::number(double(v.back()), 3));
        return o;
    }
    Json report() const {
        Json out = Json::object();
        out.set("requested", Json::fromBool(requested));
        out.set("enabled", Json::fromBool(enabled));
        if(!enabled) return out;
        out.set("note", Json::string("per-encoder GPU time (stage-boundary timestamps); encoders overlap, so labels can sum above frameMs"));
        out.set("frames", Json::number(int64_t(frames)));
        out.set("droppedEncoders", Json::number(int64_t(dropped)));
        out.set("frameSpan", summary(frameMs, frames));
        Json labels = Json::object();
        for(const auto& [k, v] : perLabel) { auto s = summary(v, frames); s.set("encoders", Json::number(int64_t(encoders.at(k)))); labels.set(k, s); }
        out.set("labels", labels);
        return out;
    }
};

} // namespace aiverse::bench
