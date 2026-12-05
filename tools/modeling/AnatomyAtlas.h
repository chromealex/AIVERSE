#pragma once
#include "Vital.h"
#include "engine/render/CameraXrViews.h"

namespace aiverse::modeling::anatomy {
// Lesson progress and the exam are independent of locale and render detail.
// The saved document contains the attempts. Always derive the score on reopen.
Json lessonReport(const Catalog& catalog,const Json& progress,const std::string& language);
Json atlasPreview(const Json& request);

struct XrSelection {
    std::array<CameraCaptureView,2> eyes;
    std::string structure;
    float3 point{};
};
// Inputs are in the same metre frame as the posed Inspector frame.
XrSelection atlasXr(const CameraXrFrame&,const Camera&,const Json& inspection,float3 origin,float3 ray);
} // namespace aiverse::modeling::anatomy
