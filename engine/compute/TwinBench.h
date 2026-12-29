// Nemi twin bench: runs a catalogued algorithm's CPU reference and its GPU twin on the same input, at a few input
// sizes, and reports time and parity. Used by the Compute Profiler's Compare view (Studio, MCP), the nemi_twin_bench
// CLI, and as the start-up prior of the automatic CPU/GPU policy.
//
// A case owns its inputs, kernels and buffers; the runner owns timing:
//   CPU   wall time of runCpu() (steady_clock);
//   GPU   GPU timeline of the encoded work (timestamp scope through ComputeProfiler / GpuScopeTimingRouter), plus the
//         submit-to-completion wall time and the read-back time, which together are what a CPU caller waits for.
// Parity is checked on every size: bit for bit for BitExact twins, by the case's stated tolerance otherwise.
// Nothing here touches ECS or simulation state. Harness / control code only, not an algorithm of its own.
// Statistics and reports are in engine/fledge/twin_report.fdg.
#pragma once
#include "ComputeProfile.h"
#include "engine/gfx/Gfx.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace nemi::compute {

struct TwinParity {
    bool ok = false;           // within the twin's contract (bit-identical, or within the stated tolerance)
    bool exact = false;        // bit-identical
    uint64_t compared = 0, mismatches = 0;
    double maxError = 0;       // largest |gpu - cpu| for tolerance twins (case units)
    std::string note;          // contract and measure, e.g. "bit-identical" or "max abs error <= 2 units"
};

class TwinBenchCase {
public:
    virtual ~TwinBenchCase() = default;
    virtual std::string_view twin() const = 0;            // catalog id
    virtual std::string_view variant() const = 0;         // short label, e.g. "fractal 2D"
    virtual std::string_view unit() const = 0;            // what `elements` counts: "points", "cells", "agents"
    virtual std::vector<uint32_t> sizes() const = 0;      // element counts, small to large
    virtual bool supported(gfx::Device& d) = 0;
    virtual bool initialize(gfx::Device& d) = 0;          // kernels
    virtual bool prepare(gfx::Device& d, uint32_t elements) = 0;   // inputs + GPU buffers for this size
    virtual void runCpu() = 0;                            // CPU reference into the case's CPU result
    virtual bool encodeGpu(gfx::Device& d) = 0;           // inside beginFrame/endFrame, outside a render pass
    virtual bool readGpu(gfx::Device& d) = 0;             // read back into the case's GPU result
    virtual TwinParity compare() = 0;
    virtual uint64_t uploadBytes() const = 0;
    virtual uint64_t readbackBytes() const = 0;
    virtual void release(gfx::Device& d) = 0;             // buffers of the current size
    virtual void shutdown(gfx::Device& d) = 0;            // kernels
};

struct TwinBenchOptions {
    uint32_t repetitions = 7;      // timed runs per path and size (median and p95 reported); 1..64
    uint32_t warmup = 1;
    std::string_view only;         // run only cases whose twin id starts with this ("" = all)
    size_t maxSizes = 3;           // largest sizes kept per case
};

struct TwinBenchSample { double median = 0, p95 = 0; uint32_t n = 0; };

struct TwinBenchResult {
    std::string twin, variant, unit;
    uint32_t elements = 0;
    bool supported = true, ran = false;
    std::string error;
    TwinBenchSample cpuMs, gpuMs, gpuWallMs, readbackMs;   // gpuMs: GPU timeline (0 n = no timestamps)
    uint64_t uploadBytes = 0, readbackBytes = 0;
    TwinParity parity;
};

namespace twin_bench_detail {
TwinBenchSample summarize(std::span<const double> times);
inline double msSince(std::chrono::steady_clock::time_point t) {
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
}
}  // namespace twin_bench_detail

// Runs every case at its sizes on `d` (owner thread, no other frame open). Cases that are unsupported on this device
// or fail to compile produce one result row with `supported == false` / `error`.
inline std::vector<TwinBenchResult> runTwinBench(gfx::Device& d, std::span<const std::unique_ptr<TwinBenchCase>> cases,
                                                 const TwinBenchOptions& o = {}) {
    using namespace twin_bench_detail;
    std::vector<TwinBenchResult> out;
    const uint32_t reps = std::clamp<uint32_t>(o.repetitions, 1, 64);
    ComputeProfiler profiler;
    for (const auto& c : cases) {
        if (!o.only.empty() && c->twin().substr(0, o.only.size()) != o.only) continue;
        TwinBenchResult base;
        base.twin = std::string(c->twin());
        base.variant = std::string(c->variant());
        base.unit = std::string(c->unit());
        const int twinIndex = computeTwinIndex(c->twin());
        if (twinIndex < 0) { base.error = "not in the compute twin catalog"; out.push_back(base); continue; }
        if (!c->supported(d)) { base.supported = false; base.error = "not supported on this device"; out.push_back(base); continue; }
        if (!c->initialize(d)) { base.error = "kernel compile failed: " + d.lastError(); out.push_back(base); continue; }
        auto sizes = c->sizes();
        if (sizes.size() > o.maxSizes) sizes.erase(sizes.begin(), sizes.end() - std::ptrdiff_t(o.maxSizes));
        for (uint32_t n : sizes) {
            TwinBenchResult r = base;
            r.elements = n;
            if (!c->prepare(d, n)) { r.error = "prepare failed: " + d.lastError(); c->release(d); out.push_back(r); continue; }
            std::vector<double> cpu, wall, back;
            for (uint32_t i = 0; i < o.warmup + reps; ++i) {
                const auto t = std::chrono::steady_clock::now();
                c->runCpu();
                if (i >= o.warmup) cpu.push_back(msSince(t));
            }
            profiler.start(reps);
            bool ok = true;
            for (uint32_t i = 0; ok && i < o.warmup + reps; ++i) {
                const bool timed = i >= o.warmup;
                const auto t = std::chrono::steady_clock::now();
                d.beginFrame(8, 8);
                {
                    GpuComputeScope<gfx::Device> g(timed ? &profiler : nullptr, twinIndex, d);
                    ok = c->encodeGpu(d);
                }
                d.endFrame();
                ok = ok && d.waitForSubmittedGpuWork() && d.gpuHealthy();
                if (timed) wall.push_back(msSince(t));
                const auto tb = std::chrono::steady_clock::now();
                ok = ok && c->readGpu(d);
                if (timed) back.push_back(msSince(tb));
                if (timed) profiler.endFrame(d, i);
            }
            if (!ok) { r.error = "GPU run failed: " + d.lastError(); c->release(d); out.push_back(r); continue; }
            // Timestamps are collected at a later frame start on some backends: flush with empty frames.
            for (int k = 0; k < 4; ++k) {
                d.beginFrame(8, 8);
                d.endFrame();
                d.waitForSubmittedGpuWork();
                profiler.resolveGpu(d);
            }
            std::vector<double> gpu;
            for (const auto& f : profiler.frames()) {
                const auto& s = f.twins[size_t(twinIndex)];
                if (s.gpuTimed) gpu.push_back(double(s.gpuNs) * 1e-6 / s.gpuTimed);
            }
            r.ran = true;
            r.cpuMs = summarize(cpu);
            r.gpuWallMs = summarize(wall);
            r.readbackMs = summarize(back);
            r.gpuMs = summarize(gpu);
            r.uploadBytes = c->uploadBytes();
            r.readbackBytes = c->readbackBytes();
            r.parity = c->compare();
            c->release(d);
            out.push_back(std::move(r));
        }
        c->shutdown(d);
    }
    return out;
}

// One JSON object: {"backend": ..., "device": ..., "results": [...]}. `device` is the adapter name the host reports;
// never a local path or user name.
std::string twinBenchJson(std::span<const TwinBenchResult> results, std::string_view backend, std::string_view device, bool softwareGpu);
// The same as a table for people.
std::string twinBenchTable(std::span<const TwinBenchResult> results, std::string_view backend, std::string_view device, bool softwareGpu);
// Whether this is a driver that draws on the CPU, by its name: OpenGL does not say it.
bool twinBenchSoftware(std::string_view device);
// Every case that the device supports ran, and kept its contract if `parity` asks for that.
bool twinBenchPassed(std::span<const TwinBenchResult> results, bool parity);

}  // namespace nemi::compute
