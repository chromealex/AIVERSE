#pragma once
// MIMIC (video mocap) — reading and writing face tracks (blendshape scores).
//
// GPU-TWIN: exempt — file parsing and serialisation (I/O, control).
#include "FaceCapture.h"
#include "../../data/Json.h"

namespace nemi::animation::capture {

struct FaceImportResult { bool ok = false; std::string error; std::string detected; FaceTrack track; };

// In engine/animation/fledge/CaptureFiles.cpp, the rules in engine/fledge/capture_file.fdg.
FaceImportResult parseFaceJson(const Json& doc, float fps = 30);
inline FaceImportResult parseFaceJson(const std::string& text, float fps = 30) {
    try { return parseFaceJson(Json::parse(text), fps); }
    catch (const std::exception& e) { FaceImportResult r; r.error = std::string("invalid JSON: ") + e.what(); return r; }
}
Json toJson(const FaceTrack& t);

} // namespace nemi::animation::capture
