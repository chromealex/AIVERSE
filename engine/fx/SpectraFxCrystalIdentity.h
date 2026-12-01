#pragma once
#include <cstdint>
#include <cmath>
#include "../render/Math3D.h"

namespace aiverse::fx {
// RGBA8 (linear, nearest, no mips): four exact bytes, independent of host
// endianness and float mantissa. Zero denotes dormant/no birth.
struct SpectraFxCrystalIdentityTexel {
    uint8_t r=0,g=0,b=0,a=0;
};
static_assert(sizeof(SpectraFxCrystalIdentityTexel)==4);
constexpr SpectraFxCrystalIdentityTexel packCrystalIdentity(uint32_t id) noexcept {
    return {uint8_t(id),uint8_t(id>>8u),uint8_t(id>>16u),uint8_t(id>>24u)};
}
constexpr uint32_t unpackCrystalIdentity(SpectraFxCrystalIdentityTexel p) noexcept {
    return uint32_t(p.r)|(uint32_t(p.g)<<8u)|(uint32_t(p.b)<<16u)|(uint32_t(p.a)<<24u);
}
// A new accepted live-slot write is a birth. Counter local to a batch;
// zero reserved, wraps after 2^32-1 births, no gameplay identity implied.
inline uint32_t nextCrystalIdentity(uint32_t& serial) noexcept {
    if(++serial==0u)++serial;
    return serial;
}
constexpr uint32_t crystalIdentityMix(uint32_t v) noexcept {
    v^=v>>16u;v*=0x7feb352du;v^=v>>15u;v*=0x846ca68bu;return v^(v>>16u);
}
inline float crystalIdentityRandom(uint32_t birth,uint32_t salt,uint32_t channel) noexcept {
    const uint32_t h=crystalIdentityMix(birth^crystalIdentityMix(salt)^crystalIdentityMix(channel));
    return float(h>>8u)*(1.f/16777215.f);
}
} // namespace aiverse::fx
