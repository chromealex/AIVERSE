// How fine a volume is drawn: by its size on the screen, and by the time that the GPU took for it (engine/fledge/flame_quality.fdg).
#pragma once
#include "SpectraFunctionalVolume.h"

namespace nemi::spectra::functional {

// Read in place by Fledge.
struct ScreenQualityPolicy {
    uint32_t enabled = 0;
    uint32_t continuous = 0; // the detail changes smoothly; between two of them both are drawn
    float transition = .20f;
    float tier1Pixels = 32, tier2Pixels = 96, tier3Pixels = 240, hysteresis = .15f;
    uint32_t minSteps = 16, maxSteps = 128, maxShadowSteps = 8, maxTier = 3;
    bool valid() const;
    static ScreenQualityPolicy mobile() {
        ScreenQualityPolicy p;
        p.enabled = 1;
        p.maxSteps = 64;
        p.maxShadowSteps = 2;
        return p;
    }
};
struct ScreenQualityState {
    bool initialized = false;
    uint32_t tier = 0;
};
struct ScreenQualityDecision {
    uint32_t tier = 0, steps = 0, shadowSteps = 0;
    float detailLevel = 0;
};
// How many pixels a box is wide or tall; 32768 or more if that cannot be told.
float projectedVolumePixels(float3 lo, float3 hi, const render::mat4& viewProjection, uint32_t width, uint32_t height, float3 relativeOrigin = {});
bool chooseScreenQuality(const ScreenQualityPolicy& policy, float pixels, uint32_t tier, uint32_t steps, uint32_t shadows, ScreenQualityState previous,
                         ScreenQualityDecision& out);

struct TimingQualityPolicy {
    bool enabled = false;
    double targetMs = 2.0;
    uint32_t maxAge = 16, overSamples = 2, underSamples = 6;
    bool valid() const;
    bool operator==(const TimingQualityPolicy&) const = default;
};
struct TimingQualityLimits {
    uint32_t steps = 0, shadows = 0;
    float detail = 0;
};
struct TimingQualityStats {
    uint32_t rung = 4, accepted = 0, rejected = 0, changes = 0;
    double filteredMs = 0, lastMs = 0;
    uint64_t lastFence = 0;
};
class TimingQualityGovernor {
public:
    TimingQualityStats stats() const {
        return {uint32_t(state_[0]), uint32_t(state_[1]), uint32_t(state_[2]), uint32_t(state_[3]), state_[4], state_[5], uint64_t(state_[6])};
    }
    void reset() { *this = TimingQualityGovernor{}; }
    void clearEvidence();
    bool observe(const TimingQualityPolicy& policy, uint64_t submitted, uint64_t completed, uint64_t now, double ms, bool valid);
    TimingQualityLimits limits(uint32_t steps, uint32_t shadows, float detail) const;

private:
    std::array<double, 9> state_{4};
};

// The times that a device measured, for up to 8 views. A device is whatever has the timing calls of gfx::Device.
class ScopeQualityClient {
public:
    struct Entry {
        uint64_t key = 0, tag = 0, fence = 0, lastRequest = 0, lastUse = 0;
        uint32_t width = 0, height = 0;
        bool active = false;
        TimingQualityPolicy policy{};
        TimingQualityGovernor governor{};
    };
    template<class Device> Entry* prepare(Device& d, uint64_t key, const TimingQualityPolicy& policy, uint32_t w, uint32_t h) {
        const auto now = d.gpuSubmissionFence(), done = d.gpuCompletedFence();
        if (!key || !policy.enabled || !policy.valid() || !now || !w || !h) return nullptr;
        auto& router = d.gpuScopeTimingRouter();
        router.poll(d);
        Entry* e = find(key);
        if (!e) e = find(0);
        if (!e || e->active) return nullptr;
        if (e->key && !(e->policy == policy)) {
            if (e->tag) router.cancel(e->tag);
            *e = {};
        }
        if (e->key && (now < e->lastUse || e->width != w || e->height != h)) {
            if (e->tag) router.cancel(e->tag);
            e->tag = e->fence = e->lastRequest = 0;
            if (now < e->lastUse) e->governor.reset();
            else e->governor.clearEvidence();
        }
        e->key = key;
        e->policy = policy;
        e->width = w;
        e->height = h;
        e->lastUse = now;
        if (!e->tag) return e;
        if (now < e->fence || now - e->fence > policy.maxAge) {
            router.cancel(e->tag);
            e->tag = 0;
            e->governor.clearEvidence();
        } else if (done >= e->fence) {
            if (const auto sample = router.take(e->tag)) {
                e->governor.observe(policy, e->fence, done, now, sample->milliseconds, sample->valid);
                e->tag = 0;
            }
        }
        return e;
    }
    template<class Device> bool begin(Device& d, Entry* e) {
        const auto now = d.gpuSubmissionFence();
        if (!e || e->tag || !now || e->lastRequest == now) return false;
        e->lastRequest = now;
        const auto tag = d.gpuScopeTimingRouter().begin(d);
        if (!tag) return false;
        e->tag = tag;
        e->fence = now;
        e->active = true;
        return true;
    }
    template<class Device> void end(Device& d, Entry* e, bool success) {
        if (!e || !e->active) return;
        d.endGpuScope();
        e->active = false;
        if (success) return;
        d.gpuScopeTimingRouter().cancel(e->tag);
        e->tag = 0;
    }
    template<class Device> void release(Device& d, uint64_t key) {
        if (Entry* e = key ? find(key) : nullptr) drop(d, *e);
    }
    template<class Device> void reset(Device& d) {
        for (auto& e : entries_) drop(d, e);
    }
    const TimingQualityGovernor* governor(uint64_t key) const {
        for (const auto& e : entries_)
            if (e.key && e.key == key) return &e.governor;
        return nullptr;
    }

private:
    Entry* find(uint64_t key) {
        for (auto& e : entries_)
            if (e.key == key) return &e;
        return nullptr;
    }
    template<class Device> void drop(Device& d, Entry& e) {
        if (e.tag) d.gpuScopeTimingRouter().cancel(e.tag);
        e = {};
    }
    std::array<Entry, 8> entries_{};
};
} // namespace nemi::spectra::functional
