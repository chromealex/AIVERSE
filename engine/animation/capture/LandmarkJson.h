#pragma once
// MIMIC (video mocap) — reading keypoints that an external estimator already produced, and the native track file.
//
// GPU-TWIN: exempt — file parsing and serialisation (I/O, control).
//
// Accepted inputs (auto-detected by parseLandmarkJson):
//   * native "aiverse.landmarks" (canonical joints, written by toJson):
//       {"format":"aiverse.landmarks","version":1,"space":"world","fps":30,"source":"blazepose33",
//        "joints":["pelvis",...],"frames":[{"t":0,"p":[x,y,z,...],"c":[...]}]}
//   * raw sets: {"format":"landmarks","set":"blazepose33","space":"world"|"image","fps":30,
//        "image":[w,h],"unit":"m"|"mm","frames":[{"t":0,"points":[[x,y,z,c],...]}]}
//   * MediaPipe Pose dumps: an array of frames, each {"t"?, "landmarks":[{"x","y","z","visibility"}]} or a bare
//     array of those objects; "worldLandmarks" is preferred over "landmarks" when both exist.
//   * OpenPose: an array of per-frame {"people":[{"pose_keypoints_2d":[x,y,c,...]}]} (BODY_25 or COCO 18 → BODY_25
//     only), first person.
#include "LandmarkSets.h"
#include "../../data/Json.h"
#include <optional>

namespace nemi::animation::capture {

struct LandmarkImportOptions {
    float fps = 30;                  // used when the file has no timestamps
    std::optional<CaptureSpace> space; // override detection
    LandmarkBasis basis{};
    int imageWidth = 0, imageHeight = 0; // MediaPipe normalised image landmarks are scaled by these when set
};

struct LandmarkImportResult {
    bool ok = false;
    std::string error;
    std::string detected;            // "nemi", "landmarks", "mediapipe", "openpose"
    CaptureTrack track;
};

// All of these are in engine/animation/fledge/CaptureFiles.cpp, their rules in engine/fledge/capture_file.fdg.
LandmarkImportResult parseLandmarkJson(const Json& doc, const LandmarkImportOptions& opt = {});
inline LandmarkImportResult parseLandmarkJson(const std::string& text, const LandmarkImportOptions& opt = {}) {
    try { return parseLandmarkJson(Json::parse(text), opt); }
    catch (const std::exception& e) { LandmarkImportResult r; r.error = std::string("invalid JSON: ") + e.what(); return r; }
}
Json toJson(const CaptureTrack& t);
// Two lists of 21 points, four numbers for each: its place and how sure it is.
Json handFrameJson(const HandFrame& frame);

} // namespace nemi::animation::capture
