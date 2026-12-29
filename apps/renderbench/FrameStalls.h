// Frame-stall profiler for renderbench --walk (and NEMI_FRAME_STALLS=1 in other modes).
//
// Owner-thread only. Every frame interval (draw start -> next draw start: the frame body plus the
// platform's endFrame / present / acquire / events) is put into a histogram; a frame longer than
// thresholdMs (default 25, NEMI_STALL_MS) is logged to stderr with the named owner-thread
// scopes that ran in it (stream publish per resource, release, VIVID / range uploads, light grid,
// GI, encode, pipeline/shader creation from Device::pipelineBuildStats) and the worker-side times
// the publishes report as notes (prepare, cooked read, build: they ran on workers, not in the frame).
// Sums, records and texts are made in engine/fledge/bench_stats.fdg. The report ("frameStalls" in the run JSON) carries the histogram, per-scope totals and maxima, and
// the worst frames with their breakdown. Presentation diagnostics only: never simulation state.
#pragma once
#include "engine/data/Json.h"
#include "engine/fledge/BenchRules.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace nemi::bench {

// Process start (dynamic initialisation of the program, before main): startup timings are relative to it.
inline const std::chrono::steady_clock::time_point kProcessStart = std::chrono::steady_clock::now();
inline double secondsSinceProcessStart() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - kProcessStart).count();
}

struct FrameStalls {
    using Clock = std::chrono::steady_clock;
    using Item = fledge::BenchWork;

    bool enabled = false, log = true;
    double thresholdMs = 25;
    size_t maxStallRecords = 256;
    std::vector<Item> items;            // scopes of the frame being drawn
    std::vector<Item> notes;            // worker-side information attached to this frame (not counted)
    bool startupFrame = false;          // this frame settled / started a view: kept out of the walk histogram
    Clock::time_point drawStart{}, drawEnd{}, origin = Clock::now();
    uint64_t frames = 0, stallFrames = 0, startupStalls = 0;
    std::array<int64_t, fledge::BenchBars> histogram{}, startupHistogram{};
    double maxMs = 0, maxOwnerStreamMs = 0;
    std::map<std::string, fledge::BenchTotals> totals;
    std::vector<std::pair<double, std::string>> worst;   // (ms, record), kept sorted, maxStallRecords
    std::vector<float> intervals;                 // every non-startup interval (percentiles)
    // NEMI_FRAME_TRACE=<file>: one JSON line per frame (interval, body, scopes, the host's context such as
    // the camera pose, the device frame serial) for offline analysis; GPU pass lines are added by the host.
    FILE* trace = nullptr;
    // Every finished non-startup frame: interval and merged scopes (walk stats overlay, WalkStats.h).
    std::function<void(double, const std::vector<std::pair<std::string, double>>&)> onFrame;
    std::string context;                          // JSON object text set by the host for the frame being drawn
    uint64_t serial = 0;                          // device frame serial of the frame being drawn
    ~FrameStalls() { if(trace) std::fclose(trace); }
    void traceLine(const std::string& line) { if(trace) { std::fputs(line.c_str(), trace); std::fputc('\n', trace); } }

    void configure(bool walk) {
        const char* env = std::getenv("NEMI_FRAME_STALLS");
        enabled = walk || (env && *env == '1');
        if(env && *env == '0') enabled = false;
        if(const char* path = std::getenv("NEMI_FRAME_TRACE"); enabled && path && *path && !trace) trace = std::fopen(path, "w");
        if(const char* t = std::getenv("NEMI_STALL_MS")) { const double v = std::atof(t); if(v > 1) thresholdMs = v; }
    }
    // Named owner-thread work of this frame. Several adds of one name are summed in the breakdown.
    void add(const std::string& name, double ms, std::string note = {}) {
        if(!enabled || !(ms >= 0)) return;
        items.push_back({name, ms, std::move(note)});
    }
    void note(const std::string& name, std::string text) { if(enabled) notes.push_back({name, 0, std::move(text)}); }
    struct Scope {
        FrameStalls* owner; std::string name; Clock::time_point t0;
        Scope(FrameStalls* o, std::string n) : owner(o), name(std::move(n)), t0(Clock::now()) {}
        Scope(const Scope&) = delete; Scope& operator=(const Scope&) = delete;
        ~Scope() { if(owner) owner->add(name, std::chrono::duration<double, std::milli>(Clock::now() - t0).count()); }
    };
    Scope scope(std::string name) { return Scope(enabled ? this : nullptr, std::move(name)); }
    std::unique_ptr<Scope> scopePtr(std::string name) { return std::make_unique<Scope>(enabled ? this : nullptr, std::move(name)); }

    // Draw start: closes the previous interval (its body scopes were collected while it was drawn).
    void beginDraw() {
        if(!enabled) return;
        const auto now = Clock::now();
        if(drawStart != Clock::time_point{}) finish(now);
        items.clear(); notes.clear(); startupFrame = false; context.clear(); serial = 0;
        drawStart = now; drawEnd = {};
    }
    void endDraw() { if(enabled) drawEnd = Clock::now(); }

    void finish(Clock::time_point now) {
        const auto ms = [&](Clock::time_point end) { return std::chrono::duration<double, std::milli>(end - drawStart).count(); };
        const fledge::BenchFrame frame{++frames, serial, std::chrono::duration<double>(drawStart - origin).count(), ms(now),
                                       ms(drawEnd != Clock::time_point{} ? drawEnd : now), startupFrame};
        (startupFrame ? startupHistogram : histogram)[fledge::benchBar(frame.interval)]++;
        // One row per name (several publishes in a frame are listed in the note).
        const auto merged = fledge::benchMerged(items);
        double stream = 0;
        for(const auto& m : merged) {
            auto& t = totals[m.name];
            t.totalMs += m.ms; t.maxMs = std::max(t.maxMs, m.ms); ++t.count;
            if(m.name.starts_with("stream")) stream += m.ms;
        }
        if(!startupFrame) {
            intervals.push_back(float(frame.interval));
            maxMs = std::max(maxMs, frame.interval);
            maxOwnerStreamMs = std::max(maxOwnerStreamMs, stream);
            if(onFrame) {
                std::vector<std::pair<std::string, double>> cpu; cpu.reserve(merged.size());
                for(const auto& m : merged) cpu.emplace_back(m.name, m.ms);
                onFrame(frame.interval, cpu);
            }
        }
        if(trace) traceLine(fledge::benchTraceLine(frame, merged, context));
        if(frame.interval <= thresholdMs) return;
        if(startupFrame) ++startupStalls; else ++stallFrames;
        for(const auto& m : merged) ++totals[m.name].stallFrames;
        auto said = fledge::benchSlowFrame(frame, merged, notes);
        if(log) for(size_t i = 1; i < said.size(); ++i) std::fprintf(stderr, "%s\n", said[i].c_str());
        const auto place = std::upper_bound(worst.begin(), worst.end(), frame.interval, [](double x, const auto& w) { return x > w.first; });
        worst.emplace(place, frame.interval, std::move(said[0]));
        if(worst.size() > maxStallRecords) worst.resize(maxStallRecords);
    }

    Json report() const {
        if(!enabled) {
            Json out = Json::object();
            out.set("enabled", Json::fromBool(false));
            return out;
        }
        fledge::BenchRun run{thresholdMs, maxMs, maxOwnerStreamMs, frames, stallFrames, startupStalls, {histogram.begin(), histogram.end()},
                             {startupHistogram.begin(), startupHistogram.end()}, intervals, totals, {}};
        for(const auto& w : worst) run.worst.push_back(w.second);
        return Json::parse(fledge::benchReport(run));
    }
};

} // namespace nemi::bench
