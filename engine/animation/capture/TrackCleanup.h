#pragma once
// MIMIC (video mocap) — cleanup of a canonical capture track: outlier rejection, gap filling, smoothing and
// bone-length normalisation. Offline clips use a zero-lag local quadratic fit (LOESS with tricube x confidence
// weights): it removes estimator jitter without flattening fast limb motion. Live capture uses the causal One Euro
// filter (low lag at speed, strong smoothing at rest).
//
// The steps are in capture_track.fdg. GPU twins in GpuCapture.h (loess, boneNormalize; tolerance: presentation data, float).
// GPU-TWIN: exempt — live One Euro (a per-joint recurrence over time, 26 joints per frame), outlier medians and gap
// runs are sequential / selection work (catalog animation.capture_one_euro).
#include "engine/animation/capture/CaptureSkeleton.h"
#include "engine/animation/fledge/Capture.h"
#include "engine/fledge/InPlace.h"
#include <algorithm>

namespace nemi::animation::capture {

struct OneEuroSettings {
    float minCutoff = 3.0f;          // Hz: lower = smoother at rest
    float beta = 2.0f;               // speed coefficient (per metre/second): higher = less lag in fast moves
    float dCutoff = 1.0f;            // Hz, cutoff of the speed estimate
};

struct CleanupSettings {
    float minConfidence = 0.3f;      // below this a point is treated as missing
    int maxGapFrames = 12;           // longer gaps stay missing
    float outlierFactor = 6.f;       // residual > factor * median residual is an outlier
    float outlierFloor = 0.05f;      // metres (scaled by image height / 1.7 m for image tracks)
    bool rejectOutliers = true;
    bool fillGaps = true;
    bool smooth = true;
    bool causal = false;             // false: offline LOESS (no lag); true: live One Euro
    float windowSeconds = 0.15f;     // LOESS half window
    bool normalizeBones = true;      // world tracks only
    OneEuroSettings oneEuro{};
};

struct CleanupReport {
    int rejected = 0, filled = 0, missing = 0;  // missing: still-absent points of joints the track provides
    std::array<float, kCaptureJointCount> boneLength{};   // median length to the parent (0 for root / unknown)
    float jitterBefore = 0, jitterAfter = 0;             // mean |second difference| of present joints
};

struct OneEuroState {
    float3 x{}, dx{};
    bool init = false;
};

// Fledge reads and writes these in place.
static_assert(sizeof(CaptureFrame) == 448 && offsetof(CaptureFrame, position) == 4 && offsetof(CaptureFrame, confidence) == 316 && offsetof(CaptureFrame, flags) == 420);
static_assert(sizeof(OneEuroState) == 28 && offsetof(OneEuroState, init) == 24);
inline fledge::CaptureFrames framesOf(const CaptureTrack& t) { return {const_cast<CaptureFrame*>(t.frames.data()), t.frames.size()}; }

inline fledge::CaptureCleanRules cleanRules(const CleanupSettings& s, const CaptureTrack& t) {
    const float metre = t.space == CaptureSpace::Image ? float(std::max(t.imageHeight, 1)) / 1.7f : 1.f;
    return {s.minConfidence, s.maxGapFrames, s.outlierFactor, s.outlierFloor, s.windowSeconds, s.oneEuro.minCutoff, s.oneEuro.beta, s.oneEuro.dCutoff, metre, t.fps,
            s.rejectOutliers, s.fillGaps, s.smooth, s.causal, s.normalizeBones && t.space == CaptureSpace::World};
}

// One frame of a live camera in image space: present joints go through the filter, absent ones start again.
inline void oneEuroFrame(std::array<OneEuroState, kCaptureJointCount>& states, CaptureFrame& f, float dt, const OneEuroSettings& o, float minConfidence, int imageHeight) {
    fledge::CaptureCleanRules r;
    r.least = minConfidence; r.cutoff = o.minCutoff; r.speed = o.beta; r.change = o.dCutoff;
    r.metre = float(std::max(imageHeight, 1)) / 1.7f;
    fledge::followCapture(states.data(), {&f, 1}, dt, r);
}

// Smooths the present points: offline LOESS (zero lag) or live One Euro (causal).
inline void smoothTrack(CaptureTrack& t, const CleanupSettings& s) { fledge::smoothCapture(framesOf(t), cleanRules(s, t)); }

inline std::array<float, kCaptureJointCount> estimateBoneLengths(const CaptureTrack& t, float minConfidence = 0.3f) {
    std::array<float, kCaptureJointCount> len{};
    fledge::captureBones(framesOf(t), minConfidence, len);
    return len;
}

// Rebuilds every frame from the root along parent directions with the median lengths (world tracks only).
inline void normalizeBoneLengths(CaptureTrack& t, const std::array<float, kCaptureJointCount>& len, float minConfidence = 0.3f) {
    fledge::evenCapture(framesOf(t), len, minConfidence);
}

inline CleanupReport cleanTrack(CaptureTrack& t, const CleanupSettings& s = {}) {
    CleanupReport r;
    std::array<float, 2> shaking{};
    std::array<int32_t, 3> counts{};
    fledge::cleanCapture(framesOf(t), cleanRules(s, t), shaking, r.boneLength, counts);
    r.jitterBefore = shaking[0]; r.jitterAfter = shaking[1];
    r.rejected = counts[0]; r.filled = counts[1]; r.missing = counts[2];
    return r;
}

} // namespace nemi::animation::capture
