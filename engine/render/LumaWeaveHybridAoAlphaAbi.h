#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace aiverse::render::hybrid {
// Host-owned immutable alpha coverage atlas. Each texel word stores
// conservative UNORM8 lower/upper alpha in bits [7:0]/[15:8].
// No colour sampling, sRGB conversion, implicit mip or texture readback.
inline constexpr uint32_t kHybridAoAlphaMaxTexels=16u*1024u*1024u;
inline constexpr uint32_t kHybridAoAlphaNearest=1u,kHybridAoAlphaRepeatU=2u,kHybridAoAlphaRepeatV=4u;
// Bit 3 marks an explicitly certified thin, fractional opacity event.
inline constexpr uint32_t kHybridAoAlphaFractional=8u;
// Nearest-indexed cells bound all source filters/mips over their closed UV region.
inline constexpr uint32_t kHybridAoAlphaSpatialCells=16u;
inline constexpr uint32_t kHybridAoAlphaPageFlags=7u|kHybridAoAlphaSpatialCells;
inline constexpr uint32_t kHybridAoTransmissionMaxLayers=32;
inline constexpr uint64_t kHybridAoTransmissionVisitWork=768;
struct HybridAoAlphaAtlas {
 uint64_t revision{};
 bool certified{};
 std::vector<uint32_t> texels;
 // Opt-in immutable append-only generations. Regional publication verifies
 // the old prefix byte-for-byte before retaining existing metadata offsets.
 bool appendOnly{};
 bool valid()const{return revision&&certified&&!texels.empty()&&texels.size()<=kHybridAoAlphaMaxTexels;}
};
// Construction helper, before publishing a const shared atlas. Source data
// must match the certified coverage representation (not an arbitrary colour
// fallback or a mip whose alpha coverage differs).
inline bool appendHybridAoAlphaTexels(HybridAoAlphaAtlas& atlas,std::span<const uint8_t> lo,
 std::span<const uint8_t> hi,uint32_t& offset){
 if(lo.empty()||lo.size()!=hi.size()||atlas.texels.size()>kHybridAoAlphaMaxTexels||
    lo.size()>kHybridAoAlphaMaxTexels-atlas.texels.size())return false;
 for(size_t i=0;i<lo.size();++i)if(lo[i]>hi[i])return false;
 const auto base=uint32_t(atlas.texels.size());atlas.texels.reserve(atlas.texels.size()+lo.size());
 for(size_t i=0;i<lo.size();++i)atlas.texels.push_back(uint32_t(lo[i])|(uint32_t(hi[i])<<8));
 offset=base;return true;
}
inline bool appendHybridAoAlphaRgba8(HybridAoAlphaAtlas& atlas,std::span<const uint8_t> rgba,uint32_t& offset){
 if(rgba.empty()||rgba.size()%4||atlas.texels.size()>kHybridAoAlphaMaxTexels||
    rgba.size()/4>kHybridAoAlphaMaxTexels-atlas.texels.size())return false;
 const auto base=uint32_t(atlas.texels.size());atlas.texels.reserve(atlas.texels.size()+rgba.size()/4);
 for(size_t i=3;i<rgba.size();i+=4)atlas.texels.push_back(uint32_t(rgba[i])*257u);
 offset=base;return true;
}
// Resolver identifies the coverage of the actual effective material image,
// including any virtual-alpha replacement. No guessed mip/colour fallback.
struct HybridAoAlphaPage {
 uint32_t offset{},width{},height{},flags{};
 float uvError{1e-6f},alphaError{1e-5f};
 bool certified{};
};
struct HybridAoAlphaSource {
 bool enabled{},certified{};
 uint32_t offset{},width{},height{},uvWord{6},vertexAlphaWord{UINT32_MAX},flags{};
 // Affine UV transform applied at vertices. UV errors are in transformed
 // normalized coordinates; alpha error includes interpolation/filter math.
 std::array<float,6> uvTransform{1,0,0,0,1,0};
 float factor{1},cutoff{0.5f},uvError{1e-6f},alphaError{1e-5f};
 bool operator==(const HybridAoAlphaSource&)const=default;
 bool fractional()const{return enabled&&(flags&kHybridAoAlphaFractional)!=0;}
 bool valid(uint32_t texels,uint32_t strideWords)const{
  if(!enabled)return true;
  if(!certified||!width||!height||width>4096||height>4096||
     uint64_t(offset)+uint64_t(width)*height>texels||strideWords<2||uvWord>strideWords-2||
     (vertexAlphaWord!=UINT32_MAX&&vertexAlphaWord>=strideWords)||(flags&~(kHybridAoAlphaPageFlags|kHybridAoAlphaFractional))||
     ((flags&kHybridAoAlphaSpatialCells)&&(!(flags&kHybridAoAlphaNearest)||width>64||height>64))||
     (fractional()&&cutoff!=0)||
     !(factor>=0&&factor<=1&&cutoff>=0&&cutoff<=1&&uvError>=0&&uvError<=0.25f&&
       alphaError>=0&&alphaError<=1))return false;
  for(float v:uvTransform)if(!std::isfinite(v)||std::abs(v)>1e6f)return false;
  return true;
 }
};
// Metadata stored in ORIGINAL source ordinal order, indexed by a negative
// triangle c.w tag. a.w/b.w retain their existing validity markers.
// Morton scatter copies the tag with the triangle; no metadata sort scratch.
struct alignas(16) HybridAoAlphaTriangle {
 float uv01[4]{},uv2Alpha01[4]{},alpha2CutoffError[4]{};
 uint32_t page[4]{};
};
static_assert(sizeof(HybridAoAlphaTriangle)==64);
inline constexpr uint64_t kHybridAoAlphaVisitWork=512;
inline constexpr uint64_t hybridAoAlphaBytes(uint32_t triangleCapacity,uint32_t texelCount){
 return uint64_t(triangleCapacity)*sizeof(HybridAoAlphaTriangle)+uint64_t(texelCount)*4;
}
}
