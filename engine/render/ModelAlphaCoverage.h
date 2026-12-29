#pragma once
#include "ModelAlphaSpatialCoverage.h"
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace nemi::render {
// Immutable CPU alpha retained from the actual successful texture upload.
// Shared with Image leases; independent of decoded RGBA / native mip storage.
// A single byte represents a constant base image, otherwise one byte/texel.
inline constexpr uint64_t kModelAlphaCoverageBudget=64ull*1024*1024;
inline constexpr uint32_t kModelAlphaMaxPixels=16u*1024u*1024u;
inline std::atomic<uint64_t> modelAlphaCoverageBytes{};
struct ModelAlphaCoverage {
 uint32_t width{},height{};
 bool nearest{},repeat{},hasMips{};
 uint8_t mipLo{},mipHi{255};
 uint8_t baseRedMax{255}; // Conservative ceiling for signed authored relief in this exact upload.
 std::vector<uint8_t> alpha;
 ModelAlphaSpatialCoverage spatial; // optional exact-mip cell intervals
 uint64_t charged{};
 ModelAlphaCoverage()=default;
 ModelAlphaCoverage(const ModelAlphaCoverage&)=delete;
 ModelAlphaCoverage& operator=(const ModelAlphaCoverage&)=delete;
 ~ModelAlphaCoverage(){modelAlphaCoverageBytes.fetch_sub(charged,std::memory_order_relaxed);}
 bool valid()const{
  return width&&height&&width<=4096&&height<=4096&&
   uint64_t(width)*height<=kModelAlphaMaxPixels&&
   (alpha.size()==1||alpha.size()==uint64_t(width)*height)&&mipLo<=mipHi;
 }
};
// Include explicit authored mip values, if any, in the envelope. Ordinary
// RHI-generated UNORM mips are convex filters of base alpha; the caller
// chooses whether to certify this representation for its backend.
void extendModelAlphaEnvelope(std::span<const uint8_t> rgba,uint8_t& lo,uint8_t& hi);
std::shared_ptr<const ModelAlphaCoverage> retainModelAlphaCoverage(
 uint32_t width,uint32_t height,std::span<const uint8_t> rgba,bool nearest,bool repeat,
 bool hasMips,uint8_t extraLo=255,uint8_t extraHi=0,
 std::span<const ModelAlphaMipView> exactMips={}) noexcept;
}
