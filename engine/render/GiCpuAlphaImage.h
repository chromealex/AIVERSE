// Immutable CPU alpha image representation. No device or BVH ownership.
#pragma once
#include <cstdint>
#include <vector>

namespace aiverse::render {
enum class GiCpuAlphaFilter : uint8_t {Nearest,Linear,Trilinear};
struct GiCpuAlphaLevel {
    uint32_t width=0,height=0;
    std::vector<uint8_t> alpha; // one byte per texel, row-major
};
struct GiCpuAlphaImage {
    GiCpuAlphaFilter filter=GiCpuAlphaFilter::Linear;
    bool repeatU=false,repeatV=false;
    std::vector<GiCpuAlphaLevel> levels;
};
} // namespace aiverse::render
