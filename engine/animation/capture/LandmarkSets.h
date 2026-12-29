#pragma once
// MIMIC (video mocap) — keypoint formats of common pose estimators and their mapping to CaptureJoint.
//
// A canonical joint is the average of up to four source points (Pelvis = mid hips, Neck = mid shoulders, Head = mid
// ears). A joint the format lacks maps to nothing and stays absent (confidence 0). "Left" is the subject's left in
// every format below.
#include "CaptureSkeleton.h"

namespace nemi::animation::capture {

struct LandmarkSource {
    std::array<int16_t, 4> index{-1, -1, -1, -1};
    uint8_t count = 0;
};

struct LandmarkSet {
    std::string id;                          // "blazepose33", "coco17", "halpe26", "wholebody133", "body25"
    std::string name;
    size_t pointCount = 0;
    std::array<LandmarkSource, kCaptureJointCount> map{};
};

// Every set; the tables are in engine/fledge/capture_file.fdg.
const std::vector<LandmarkSet>& landmarkSets();
inline const LandmarkSet* findLandmarkSet(std::string_view id) {
    for (const auto& s : landmarkSets()) if (s.id == id) return &s;
    return nullptr;
}
inline LandmarkSet blazePose33() { return *findLandmarkSet("blazepose33"); }
inline LandmarkSet coco17() { return *findLandmarkSet("coco17"); }
inline LandmarkSet halpe26() { return *findLandmarkSet("halpe26"); }
inline LandmarkSet wholeBody133() { return *findLandmarkSet("wholebody133"); }
inline LandmarkSet openPoseBody25() { return *findLandmarkSet("body25"); }

// Raw estimator output for one frame, in the estimator's own convention.
struct LandmarkFrame {
    float time = 0;
    std::vector<float3> points;      // pointCount entries
    std::vector<float> confidence;   // pointCount entries, 0..1 (visibility / score)
};

// How raw coordinates turn into engine space.
struct LandmarkBasis {
    // Image tracks: rows grow downward in every estimator; Y is flipped with the image height so Y grows up.
    // World tracks: MediaPipe/RTMW3D use X right, Y down, Z away from the camera; engine space is X right, Y up,
    // Z toward the camera, so both Y and Z flip by default.
    bool flipY = true;
    bool flipZ = true;
    float scale = 1;                 // world tracks given in millimetres use 0.001
};

// Converts one raw frame to canonical joints. A canonical joint is present only when all of its source points are.
CaptureFrame toCaptureFrame(const LandmarkSet& set, const LandmarkFrame& raw, CaptureSpace space, int imageHeight = 0, const LandmarkBasis& basis = {});

} // namespace nemi::animation::capture
