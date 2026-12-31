#pragma once
#include "HumanAppearance.h"
#include <array>
namespace nemi::physis {struct EnvironmentalResponse;}
namespace nemi::fluid {struct LiquaMeshSample;}
namespace nemi::vivid {
// Per-entity presentation state. Feed only the local sample at the face.
// Never write presentation floats back to PHYSIS or LIQUA.
struct FaceRunoff {
    std::array<float,3> progress{},drift{};
    double remainder=0;
    std::array<float,3> speed{}; // tangential metres per second
};
// Authored (fixed moisture) previews and sampled weather use the same clock.
void advanceFaceRunoff(FaceRunoff&,float film,float frost,float crosswind,double seconds,float age=34);
render::float3 faceBeadCoordinates(const FaceRunoff&,float film,float frost);
// Combine dry or wet blanching with the authored row, before adding UVs.
// A value of -1 retains the saved pressure on that side.
render::float3 faceContactRow(render::float3 authored,render::float2 blanch,float film);
struct FaceWeather {
    float film=0, celsius=20;
    render::float3 wind{};
    float frost=0;
    FaceRunoff runoff;
};
FaceWeather stepFaceWeather(const FaceWeather&,const physis::EnvironmentalResponse&,
                            const fluid::LiquaMeshSample&,float iso,float age=34);
HumanAppearance weatherLook(const HumanAppearance&,const FaceWeather&);
}
