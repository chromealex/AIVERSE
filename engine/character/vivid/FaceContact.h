#pragma once
#include "Face.h"
#include "engine/cloth/Volume.h"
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
// Tangent controls in [-1,1], positive X to screen right and Y up.
// A zero pressure tick releases the attachment regardless of tangent input.
struct CheekTouch { float pressure=0,x=0,y=0; bool held=false; };
// One presentation stream per actor and side. Preserve inertia and skin
// recovery across frame boundaries, including a re-grab during release.
struct CheekMotion {
    cloth::VolumeMotion tissue;
    CheekSample sample;
    double remainder=0;
    unsigned remaining=0;
};
bool advanceCheek(CheekMotion&,CheekTouch,const FaceFrame&,bool left,double seconds,
                  gfx::Device* device=nullptr);
std::vector<CheekSample> sampleCheekGesture(std::span<const CheekTouch>,const FaceFrame&,
                                           bool left,gfx::Device* device=nullptr);
// Supply the measured anchor age for the eye-centred Nobody head.
void appendCheekContact(HumanFaceShape&,const CheekSample&,bool left,float measuredAge=0);
// Fixed square HTML5 cameras. Studio uses the off-axis long lens.
int portraitTouch(render::float2 start,render::float2 current,CheekTouch& touch,bool studio=false);
CheekSample previewCheek(float pressure,bool left);
std::vector<CheekSample> sampleCheek(std::span<const float> pressure,const FaceFrame& expression,
                                     bool left,gfx::Device* device=nullptr);
}
