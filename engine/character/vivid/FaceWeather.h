#pragma once
#include "HumanAppearance.h"
namespace nemi::physis {struct EnvironmentalResponse;}
namespace nemi::fluid {struct LiquaMeshSample;}
namespace nemi::vivid {
// Per-entity presentation state. Feed only the local sample at the face.
// Never write presentation floats back to PHYSIS or LIQUA.
struct FaceWeather {
    float film=0, celsius=20;
    render::float3 wind{};
    float frost=0;
};
FaceWeather stepFaceWeather(const FaceWeather&,const physis::EnvironmentalResponse&,
                            const fluid::LiquaMeshSample&,float iso);
HumanAppearance weatherLook(const HumanAppearance&,const FaceWeather&);
}
