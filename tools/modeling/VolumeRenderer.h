#pragma once
#include "Modeling.h"
#include "engine/pack/Volume.h"

namespace aiverse::modeling::imaging {
enum class Mode { Axial, Coronal, Sagittal, Composite, Maximum, Iso };
struct Stop { double value; float4 rgba; };
struct Layer {
    const volume::Field* field=nullptr;
    uint32_t frame=0, channel=0;
    mat4 registration; // source world mm to reference world mm
    std::vector<Stop> transfer{{0,{0,0,0,0}},{255,{1,1,1,1}}};
    float opacity=1;
    double iso=128;
    bool nearest=false;
};
struct Surface {
    const Mesh* mesh=nullptr; // Modeling vertices in metres
    float3 color{.22f,.85f,.76f};
};
struct View {
    Mode mode=Mode::Axial;
    uint32_t side=192, steps=128;
    float3 cursorMm;
    float3 direction{.5f,.7f,.4f};
};
struct Image {
    uint32_t side=0;
    std::vector<uint8_t> rgba;
    float3 originMm, rightMm, downMm, ray;
    float2 cursorPixel;
    float depthStart=0,depthStep=0;
    float3 point(float x,float y) const { return originMm+rightMm*x+downMm*y; }
};
mat4 voxelToMm(const volume::Layout& layout);
mat4 checkedInverse(const mat4& affine);
std::optional<double> sampleAt(const Layer& layer,float3 referenceMm);
// Callback receives a reusable sampler valid for the duration of the visit.
using SampleFunction=std::function<std::optional<double>(float3)>;
void withSampler(const Layer& layer,const std::function<void(const SampleFunction&)>& visit);
Image project(const View& view,std::span<const Layer> layers,std::span<const Surface> surfaces={});
} // namespace aiverse::modeling::imaging
