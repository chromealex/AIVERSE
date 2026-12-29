#pragma once
// PRISMA Stages 45-46. CPU-only hysteresis for presentation render scale.
// Samples may be asynchronously completed whole-frame GPU timings paired with
// true GPU fences, or completed scoped GPU query results paired with per-view
// sample sequence numbers. Real GPU-completed fences also permit bounded
// known-memory pressure to lower the quality even without frame timings.
// Never use CPU frame time, FPS or an invented completion token.
#include <cstdint>

namespace nemi::render {
struct PrismaAdaptiveResolution {
    float scale = 1.0f;
    uint64_t lastCompletedFence = 0;
    bool lastSampleSourceScoped = false; // query sequence and GPU fence are different domains
    unsigned slowSamples = 0, fastSamples = 0, cooldown = 0;
    bool initialized = false;

    void reset(float authoredScale);
    static float quantize(float s); // to steps of 1/16
    // 'ceiling' is an author-chosen renderScale. The controller never raises
    // fidelity beyond it and never drops below the configured floor.
    // The token must represent a new actual GPU completion: a confirmed
    // full-frame GPU fence, or a new completed GL33 scoped query sequence.
    // Duplicate/queued CPU frame updates never advance the controller.
    // True if the scale took a step; engine/fledge/post_frame.fdg.
    bool observe(double gpuMs, uint64_t completedFence, float targetGpuMs,
                 float floor, float ceiling, bool memoryPressure = false,
                 bool scopedSample = false,
                 uint8_t viewPriority = 128);
};
} // namespace nemi::render
