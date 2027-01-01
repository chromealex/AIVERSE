// Bounded immutable sampled signed-distance lattice, x-fastest, metres.
// No extrapolation. The code is engine/fledge/distance_lattice.fdg; what particles do on it is in fx_step.fdg.
#pragma once
#include "engine/render/Math3D.h"
#include <cstdint>
#include <vector>
namespace nemi::fx {
inline constexpr uint32_t kStaticSdfInlineMaxDimension=32;
inline constexpr size_t kStaticSdfInlineMaxSamples=size_t(kStaticSdfInlineMaxDimension)*kStaticSdfInlineMaxDimension*kStaticSdfInlineMaxDimension;
inline constexpr uint32_t kStaticSdfMaxDimension=128;
inline constexpr size_t kStaticSdfMaxSamples=size_t(kStaticSdfMaxDimension)*kStaticSdfMaxDimension*kStaticSdfMaxDimension;
struct StaticSdfVolume {
    render::float3 origin{};
    float spacing=1;
    uint32_t dimension=0; // 0 = disabled; otherwise 3..128 inclusive
    std::vector<float> samples;
    bool sameSamples(const StaticSdfVolume& other)const{
        return dimension==other.dimension&&spacing==other.spacing&&
            origin.x==other.origin.x&&origin.y==other.origin.y&&origin.z==other.origin.z&&samples==other.samples;
    }
    bool valid()const;
    // How far the surface is from a place inside of the lattice, and where away from it is.
    bool sample(render::float3 p,float& distance,render::float3& gradient)const;
    // Which cells of a box of side^3 cells have their middle at the surface or behind it: 1 for each of them.
    void walls(render::float3 from,float cell,uint32_t side,std::vector<uint8_t>& to)const;
};
}
