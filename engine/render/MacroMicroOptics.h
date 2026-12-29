#pragma once
// Light on glass, ice and water with fine details, and through a plate: engine/fledge/macro_optics.fdg.
#include "MacroMicrofacet.h"

namespace nemi::render::macro {
struct DielectricInterface {bool valid=false,totalInternalReflection=false;float reflectance=0.f,transmittedCosine=0.f;};
// From a material into another one, by their indices of refraction.
DielectricInterface dielectricInterface(float etaI,float etaT,float cosine) noexcept;
float dielectricF0(float ior) noexcept;
float dielectricAbsorption(float coefficientPerMetre,float metres) noexcept;
struct MicroOpticsField {float ior=1.5f,iorWeight=0.f,diffuseWeight=0.f;};
MicroOpticsField evaluateMicroOpticsField(const AppearanceGpuParams& p,float2 metres,float footprint) noexcept;
float microOpticsF0(MicroOpticsField f) noexcept;
// Makes the usual reflection exact for what is no metal.
float microOpticsFresnel(float original,MicroOpticsField f,float cosine,float metallic) noexcept;
// What is left of the light that goes in and out again.
float microOpticsDiffuse(MicroOpticsField f,float ndl,float ndv) noexcept;
// A single parallel slab, with first-pass transmission only. Omitted
// internal bounces are not returned as extra energy. Ray directions are
// unit length; n points into the incident medium. Output offset is the
// lateral displacement at the exit plane relative to the unrefracted ray.
struct SlabOptics {
    bool valid=false;
    float3 offset{},exitOffset{},transmittance{};
    float reflectance=0.f,pathMetres=0.f;
};
SlabOptics evaluateSlabOptics(const TransmissionProfile& p,float3 incident,float3 normal) noexcept;
struct alignas(16) TransmissionGpuParams {
    float layer[4]{}; // IOR, thickness, strength, orthographic
    float absorption[4]{}; // RGB m^-1, reserved
};
static_assert(sizeof(TransmissionGpuParams)==32&&alignof(TransmissionGpuParams)==16);
bool packTransmissionGpu(const MaterialProfile& p,bool orthographic,TransmissionGpuParams& out) noexcept;
} // namespace nemi::render::macro
