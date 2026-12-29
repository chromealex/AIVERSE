#pragma once
// The numbers of a MACRO material as the shaders take them, and the random numbers of its cells: engine/fledge/macro_optics.fdg.
#include "MacroMaterialBlock.h"
#include <cstdint>

namespace nemi::render::macro {

// The same numbers in C++, GLSL and MSL. A cell repeats after 2^32 of them along an axis.
uint32_t appearanceMix32(uint32_t x) noexcept;
uint32_t appearanceSeed(uint64_t seed,uint64_t domain) noexcept;
uint32_t appearanceLatticeHash(uint32_t seed,uint32_t u,uint32_t v,uint32_t channel) noexcept;
// Of a grain: its own colours.
inline uint32_t grainAppearanceSeed(uint32_t parentSeed,int32_t u,int32_t v) noexcept {
    return appearanceLatticeHash(parentSeed,uint32_t(u),uint32_t(v),0x6d696372u);
}

// Numbers in one byte of a word of the shader.
uint32_t microfacetStrengthByte(float v) noexcept;
uint32_t microOpticsIorByte(float ior) noexcept; // 0 keeps the usual index
uint32_t coatingThicknessByte(float metres) noexcept;
uint32_t coatingScaleByte(float metres) noexcept;

bool microfacetEnabled(const MaterialProfile& p) noexcept;
bool microOpticsEnabled(const MaterialProfile& p) noexcept;
bool coatingEnabled(const MaterialProfile& p) noexcept;
bool appearanceEnabled(const MaterialProfile& p) noexcept;

// Slot U6 (MSL buffer(7)), in a distinct opt-in PBR fragment permutation.
// Never aliases dynamic GI, VT or environment uniform bindings.
struct alignas(16) AppearanceGpuParams {
    float metric[4]{}; // metres/repeat U,V; first scale, minimum scale
    float detail[4]{}; // strength, chroma, persistence, full-band normalizer
    uint32_t keys[4]{}; // seed, bands/pattern/roughness/anisotropy, tier/IOR/diffuse coupling/coating kind, layout/coverage/thickness/log-scale
};
static_assert(sizeof(AppearanceGpuParams)==48&&alignof(AppearanceGpuParams)==16);

// False, and nothing written, for a material without fine colours, light or coat.
bool packAppearanceGpu(const MaterialProfile& profile,uint64_t domainKey,AppearanceGpuParams& out) noexcept;
// Whether two materials have the same of them.
bool equivalentAppearance(const MaterialProfile& a,const MaterialProfile& b) noexcept;

} // namespace nemi::render::macro
