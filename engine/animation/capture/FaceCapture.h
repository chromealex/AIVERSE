#pragma once
// MIMIC (video mocap) — facial capture: 52 ARKit-style blendshape channels per frame.
//
// Sources:
//   * blendshape scores from an estimator (MediaPipe FaceLandmarker "faceBlendshapes", ARKit-style dumps, native
//     "aiverse.face" files) — parseFaceJson in FaceJson.h;
//   * 68-point face landmarks (iBUG layout; COCO-WholeBody / RTMW points 23-90) when no blendshapes exist —
//     faceFromLandmarks68 estimates blink, eye wide, jaw open, smile, pucker and brows from ratios that do not depend
//     on the face size, calibrated on the clip's own neutral range.
// Cleanup: per-channel zero-lag smoothing with a short window that keeps blinks.
// Output: channel order and names equal vivid::Channel (engine/character/vivid/Face.h), so a frame feeds the VIVID
// FaceController Tracking layer as is; speech from LipSync goes on its Speech layer, which overrides the mouth
// channels it sets (no second mixer here). faceParameters() gives the names for FacialControlRig parameters.
// Per frame and channel the work is independent (smoothing is per channel over time): GPU twin GpuCapture.h
// (faceChannels, faceSmooth; tolerance). calibrateFace is a percentile over the clip (CPU, selection).
#include "engine/render/Math3D.h"
#include "engine/animation/fledge/Capture.h"
#include "engine/fledge/InPlace.h"
#include <array>
#include <map>
#include <algorithm>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::animation::capture {

inline constexpr size_t kFaceChannelCount = 52;
// Same order as vivid::Channel.
inline constexpr std::array<const char*, kFaceChannelCount> kFaceChannelNames = {
    "browDownLeft", "browDownRight", "browInnerUp", "browOuterUpLeft", "browOuterUpRight",
    "cheekPuff", "cheekSquintLeft", "cheekSquintRight",
    "eyeBlinkLeft", "eyeBlinkRight", "eyeLookDownLeft", "eyeLookDownRight",
    "eyeLookInLeft", "eyeLookInRight", "eyeLookOutLeft", "eyeLookOutRight",
    "eyeLookUpLeft", "eyeLookUpRight", "eyeSquintLeft", "eyeSquintRight",
    "eyeWideLeft", "eyeWideRight",
    "jawForward", "jawLeft", "jawOpen", "jawRight",
    "mouthClose", "mouthDimpleLeft", "mouthDimpleRight", "mouthFrownLeft",
    "mouthFrownRight", "mouthFunnel", "mouthLeft", "mouthLowerDownLeft",
    "mouthLowerDownRight", "mouthPressLeft", "mouthPressRight", "mouthPucker",
    "mouthRight", "mouthRollLower", "mouthRollUpper", "mouthShrugLower",
    "mouthShrugUpper", "mouthSmileLeft", "mouthSmileRight", "mouthStretchLeft",
    "mouthStretchRight", "mouthUpperUpLeft", "mouthUpperUpRight",
    "noseSneerLeft", "noseSneerRight", "tongueOut",
};
inline int findFaceChannel(std::string_view name) {
    for (size_t i = 0; i < kFaceChannelCount; ++i) if (name == kFaceChannelNames[i]) return int(i);
    return -1;
}

struct FaceCaptureFrame {
    float time = 0;
    std::array<float, kFaceChannelCount> value{};
    float confidence = 0;            // 0: no face this frame
};
static_assert(sizeof(FaceCaptureFrame) == 54 * sizeof(float));
struct FaceTrack {
    float fps = 30;
    std::string source;              // "blendshapes", "landmarks68", "nemi"
    std::vector<FaceCaptureFrame> frames;
    std::span<float> numbers() const { return {reinterpret_cast<float*>(const_cast<FaceCaptureFrame*>(frames.data())), frames.size() * 54}; }
};

// ---- 68-point landmarks (iBUG: jaw 0-16, brows 17-26, nose 27-35, subject's right eye 36-41, left eye 42-47,
// mouth outer 48-59, inner 60-67). 2D image points are enough: every measure is a ratio to the eye distance.

struct FaceMeasures {
    float earLeft = 0, earRight = 0;   // eye aspect ratio
    float lipGap = 0;                  // inner lip opening / eye distance
    float mouthWidth = 0;              // corner to corner / eye distance
    float browLeft = 0, browRight = 0; // inner brow to eye corner / eye distance
    float ok = 0;                      // 1: a face
};
static_assert(sizeof(FaceMeasures) == 7 * sizeof(float));

inline FaceMeasures measureFace68(const std::vector<render::float3>& p) {
    FaceMeasures m;
    if (p.size() >= 68) fledge::captureFaceMeasure({&p[0].x, 68 * 3}, fledge::inPlace<float, 7>(m));
    return m;
}

// Channels from measures and the clip's neutral (median) / open (90th percentile) references.
struct FaceNeutral { float earOpen = 0.3f, lipGap = 0.02f, mouthWidth = 1.0f, browLeft = 0.5f, browRight = 0.5f; };

inline FaceNeutral calibrateFace(const std::vector<FaceMeasures>& ms) {
    FaceNeutral n;
    fledge::captureFaceStill({reinterpret_cast<const float*>(ms.data()), ms.size() * 7}, fledge::inPlace<float, 5>(n));
    return n;
}

inline std::array<float, kFaceChannelCount> channelsFromMeasures(const FaceMeasures& m, const FaceNeutral& n) {
    std::array<float, kFaceChannelCount> v{};
    fledge::captureFaceChannels(std::span<const float, 7>(&m.earLeft, 7), std::span<const float, 5>(&n.earOpen, 5), v);
    return v;
}

// Face track from per-frame 68-point landmarks (empty vector = no face that frame).
inline FaceTrack faceFromLandmarks68(const std::vector<std::vector<render::float3>>& frames, const std::vector<float>& times, float fps = 30) {
    FaceTrack t; t.fps = fps; t.source = "landmarks68";
    t.frames.resize(frames.size());
    std::vector<uint8_t> seen(frames.size());
    std::vector<render::float3> points(frames.size() * 68);
    for (size_t i = 0; i < frames.size(); ++i) {
        t.frames[i].time = i < times.size() ? times[i] : float(i) / fps;
        seen[i] = frames[i].size() >= 68;
        if (seen[i]) std::copy_n(frames[i].begin(), 68, points.begin() + std::ptrdiff_t(i * 68));
    }
    fledge::captureFace({reinterpret_cast<const float*>(points.data()), points.size() * 3}, seen, t.numbers());
    return t;
}

// Zero-lag smoothing per channel: triangular weights over +-halfWindowSeconds, confidence weighted. Short windows
// (default 50 ms) keep blinks; frames without a face are filled from their neighbours.
inline void smoothFace(FaceTrack& t, float halfWindowSeconds = 0.05f) { fledge::captureFaceSmooth(t.numbers(), halfWindowSeconds); }

// FacialControlRig / AnimationParameters values for one frame (channel name → value).
inline std::map<std::string, float> faceParameters(const FaceCaptureFrame& f) {
    std::map<std::string, float> m;
    for (size_t c = 0; c < kFaceChannelCount; ++c) m[kFaceChannelNames[c]] = f.value[c];
    return m;
}

// Channel values at time t (linear between frames).
inline std::array<float, kFaceChannelCount> sampleFace(const FaceTrack& t, float time) {
    std::array<float, kFaceChannelCount> v{};
    fledge::captureFaceSample(t.numbers(), time, v);
    return v;
}

} // namespace nemi::animation::capture
