#pragma once
// The host side of the number of the simulation in compute shaders (engine/compute/shaders/number.fdg), for both numeric modes:
//   deterministic  Fixed, two uint words: the results of the shaders are those of the CPU to the bit;
//   float          one word with a float; the CPU reference runs in double, so a twin is checked by a stated tolerance.
#include "engine/core/Fixed.h"
#include <bit>
#include <cstdint>
#include <cstring>
#include <vector>

namespace nemi::compute {

// Words of one real in the twin's buffers for the scalar's mode.
inline void gpuRealAppend(std::vector<uint32_t>& out, Fixed v) {
    const uint64_t b = v.bits();
    out.push_back(uint32_t(b));
    out.push_back(uint32_t(b >> 32));
}
inline void gpuRealAppend(std::vector<uint32_t>& out, FloatReal v) {
    const float f = float(v.toDouble());
    uint32_t w;
    std::memcpy(&w, &f, 4);
    out.push_back(w);
}
template <class S> inline constexpr uint32_t kGpuRealWords = 2;
template <> inline constexpr uint32_t kGpuRealWords<FloatReal> = 1;
template <class S> inline constexpr bool kGpuRealDeterministic = true;
template <> inline constexpr bool kGpuRealDeterministic<FloatReal> = false;

// Reads real number k back from twin words.
inline Fixed gpuRealRead(const uint32_t* words, size_t k, Fixed) {
    const uint64_t b = uint64_t(words[k * 2]) | (uint64_t(words[k * 2 + 1]) << 32);
    return std::bit_cast<Fixed>(b);
}
inline FloatReal gpuRealRead(const uint32_t* words, size_t k, FloatReal) {
    float f;
    std::memcpy(&f, words + k, 4);
    return FloatReal::fromDouble(double(f));
}

} // namespace nemi::compute
