#pragma once
#include "VolumeRenderer.h"

namespace aiverse::modeling::imaging {
struct Correspondence { float3 movingMm, referenceMm; };
struct Registration {
    mat4 movingToReference;
    std::vector<float> residualMm;
    double rmsMm=0;
    float maximumMm=0;
};
Registration assess(mat4 transform,std::span<const Correspondence> points);
Registration manual(float3 translationMm,float3 degrees,float3 pivotMm,std::span<const Correspondence> points={});
Registration fitLandmarks(std::span<const Correspondence> points,bool translationOnly=false);
} // namespace aiverse::modeling::imaging
