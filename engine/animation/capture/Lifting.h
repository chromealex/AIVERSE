#pragma once
// MIMIC (video mocap) — lifting an image (2D) capture track to 3D camera space.
//
// Reconstruction from known bone lengths (after Taylor 2000, with full perspective) with the depth ambiguity resolved
// by anatomy and time:
//   * bone lengths: anthropometric fractions of the subject height (or given lengths);
//   * scale (pixels per metre) per frame from the torso and limbs, median-filtered over time; the pelvis depth is
//     focal / scale, so the root trajectory (including motion toward / away from the camera) comes from the image;
//   * full perspective: each joint is one of the two points of its pixel ray at the bone length from its parent; the
//     near / far choice is made per group (torso, each limb, feet, head) by
//     elbow / knee hinge direction, toes and nose pointing forward, an estimator depth hint when the format has one
//     (MediaPipe image landmarks carry z), and continuity with the previous frame;
//   * limb / torso proportions are calibrated on the clip when only the template is known;
//   * the body yaw follows the walking direction when the subject moves (pelvis positions do not depend on the
//     depth choices), and a two-pass mirror check covers the rest.
// Accuracy on the synthetic walk (tests/animation/video_mocap_lift.cpp): 1.8-3.6 cm mean joint error with exact
// lengths, 8-12 cm with template lengths and 1.5 px noise. 3D estimators (RTMW3D, MediaPipe world) stay the
// preferred input; lifting is the fallback for 2D-only formats.
// Output: a World track in camera space (X right, Y up, Z toward the camera; the subject is at negative Z).
// GPU twin: frameScale (GpuCapture.h, tolerance).
// GPU-TWIN: exempt — liftFrame near/far search: each frame depends on the previous one (continuity) and the result is
// a discrete choice per group (at most 8 candidates, 11 groups per frame); calibrateLimbLengths and the scale median are
// percentile selections (catalog animation.capture_lift_search).
#include "engine/animation/capture/CaptureSkeleton.h"
#include "engine/animation/capture/TrackCleanup.h"
#include <array>
#include <string>

namespace nemi::animation::capture {

struct LiftSettings {
    float subjectHeight = 1.7f;      // metres; sets absolute scale and camera distance
    float verticalFovDegrees = 55.f; // used when focalPixels is 0 (typical phone video)
    float focalPixels = 0;
    float minConfidence = 0.3f;
    int scaleWindow = 9;             // frames of the median filter on the per-frame scale
    bool useDepthHint = true;        // use the estimator's own relative z (sign only) when present
    bool calibrateLimbs = true;      // adapt limb/torso proportions to the subject from the clip (template lengths only)
    std::array<float, kCaptureJointCount> boneLength{};   // metres to the parent; 0 = anthropometric default
};

struct LiftReport {
    bool ok = false;
    std::string error;
    float focalPixels = 0;
    float meanDepth = 0;             // metres from the camera
    int yawMirrored = 0;             // 1 when the walking direction chose the mirrored solution
};

// Anthropometric bone lengths (fractions of standing height) for the canonical joints.
inline std::array<float, kCaptureJointCount> defaultBoneLengths(float height) {
    std::array<float, kCaptureJointCount> f{};
    fledge::usualBones(height, f);
    return f;
}

// Pixels per metre of one frame. The torso (pelvis to neck) is the reference: it is rarely foreshortened and it sits
// at the pelvis depth, so it does not carry the perspective bias of limbs swinging toward the camera. Limbs only
// raise the scale when they would otherwise be longer than their true length by more than `slack` (a torso leaning
// toward the camera).
inline float frameScale(const CaptureFrame& f, const std::array<float, kCaptureJointCount>& L, float minConfidence, float slack = 1.08f) {
    return fledge::captureScale({const_cast<CaptureFrame*>(&f), 1}, L, minConfidence, slack);
}

inline LiftReport liftTrack(CaptureTrack& t, const LiftSettings& s = {}) {
    LiftReport r;
    if (t.space != CaptureSpace::Image) { r.error = "track is not an image track"; return r; }
    std::array<float, 3> told{};
    r.error = fledge::liftCapture(framesOf(t), {s.minConfidence, s.subjectHeight, s.verticalFovDegrees, s.focalPixels, s.scaleWindow, t.imageWidth,
                                                t.imageHeight, s.useDepthHint, s.calibrateLimbs}, s.boneLength, told);
    if (!r.error.empty()) return r;
    t.space = CaptureSpace::World;
    r.focalPixels = told[0]; r.meanDepth = told[1]; r.yawMirrored = int(told[2]);
    r.ok = true;
    return r;
}

} // namespace nemi::animation::capture
