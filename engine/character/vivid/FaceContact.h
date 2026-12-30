#pragma once
#include "Face.h"
#include <vector>
#include "HumanFaceShape.h"

namespace nemi::gfx { class Device; }
namespace nemi::vivid {
// Presentation only. The caller supplies one cheek's pressure history at 120 Hz.
// Offsets are measured in metres in the face frame (+Z towards the viewer).
struct CheekSample {
    render::float3 offset{};
    float blanch=0, forceN=0, minVolumeRatio=1;
};
CheekSample previewCheek(float pressure,bool left);
std::vector<CheekSample> sampleCheek(std::span<const float> pressure,const FaceFrame& expression,
                                     bool left,gfx::Device* device=nullptr);
}
