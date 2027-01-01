// TerraWeave Caverns: pure, deterministic 3D cave volumes in integer centimetres.
// No ECS, renderer, voxel storage, global RNG, mutable caches, or game-specific dependencies.
// The numbers are worked out by engine/fledge/cave_field.fdg.
#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave::caverns {

struct PointCm { int64_t x=0, y=0, z=0; constexpr bool operator==(const PointCm&) const = default; };
struct ChunkKey3 { int64_t x=0, y=0, z=0; constexpr bool operator==(const ChunkKey3&) const = default; };
struct Settings {
    uint64_t seed=1;
    int32_t cellCm=4800;          // global lattice cell length
    int32_t tunnelRadiusCm=450;   // capsule radius around lattice connections
    int32_t chamberRadiusCm=1200; // sphere radius around selected lattice centers
    uint32_t tunnelChance=550;    // chance per positive-direction edge, 0..1000
    uint32_t chamberChance=180;   // chance per cell, 0..1000
    int64_t minYcm=-200000;
    int64_t maxYcm=-300;          // half-open underground cave band
};
inline constexpr int64_t kLimitCm=1000000000LL;
inline int64_t floorDiv(int64_t a,int64_t b) {
    const int64_t q=a/b, r=a%b;
    return q-(r<0?1:0); // b > 0
}
inline void validate(const Settings& s) {
    if(s.cellCm<100 || s.cellCm>10000 ||
       s.tunnelRadiusCm<1 || s.tunnelRadiusCm>s.cellCm/3 ||
       s.chamberRadiusCm<1 || s.chamberRadiusCm>s.cellCm/2 ||
       s.tunnelChance>1000 || s.chamberChance>1000 ||
       s.minYcm < -kLimitCm || s.maxYcm>kLimitCm ||
       s.minYcm>=s.maxYcm)
        throw std::invalid_argument("TerraWeave Caverns settings");
}
inline void validatePoint(PointCm p) {
    if(p.x < -kLimitCm || p.x > kLimitCm ||
       p.y < -kLimitCm || p.y > kLimitCm ||
       p.z < -kLimitCm || p.z > kLimitCm)
        throw std::out_of_range("TerraWeave Caverns world extent");
}
// Tunnels join the middles of neighbouring lattice cells, chambers are around them. The same physical point gives the same
// result regardless of chunk boundaries/order.
bool isVoid(const Settings& s,PointCm p);
struct VolumeChunk {
    ChunkKey3 key{};
    uint32_t resolution=0;
    int32_t spacingCm=0;
    // X fastest, then Y, then Z. 1 = void, 0 = solid.
    std::vector<uint8_t> voidMask;
    bool at(uint32_t x,uint32_t y,uint32_t z) const {
        if(x>=resolution || y>=resolution || z>=resolution)
            throw std::out_of_range("TerraWeave Caverns chunk cell");
        return voidMask[(size_t(z)*resolution+y)*resolution+x]!=0;
    }
};
VolumeChunk generateChunk(const Settings& s,ChunkKey3 key,uint32_t resolution=16,int32_t spacingCm=100);
} // namespace nemi::terraweave::caverns
