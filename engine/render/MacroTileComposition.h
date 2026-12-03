#pragma once
// Conservative scene-linear colour composition. Native scene depth is never
// written. A native centre owner is required even for uniform subsamples:
// a thin ordinary occluder can cover the centre but miss every subsite.
#include "MacroTileCapture.h"
#include <bit>

namespace aiverse::render::macro {

// Compare the replayed native centre with the actual depth attachment.
// A tiny, bounded float32 allowance accounts for raster/crop roundoff;
// it is not a world-space bias or an occlusion threshold. Clear/far depth
// cannot authorize an opaque write. Equal depth alone does not prove
// source ownership (the existing owner/coverage checks are also required).
constexpr uint32_t nativeTileDepthMaxUlps=4;
inline bool matchesNativeTileDepth(float replay,float actual) noexcept {
    if(!validResolveDepth(replay)||!validResolveDepth(actual)||replay>=1.f||actual>=1.f)return false;
    // Canonicalize signed zero before comparing nonnegative float bits.
    const uint32_t a=std::bit_cast<uint32_t>(replay==0.f?0.f:replay);
    const uint32_t b=std::bit_cast<uint32_t>(actual==0.f?0.f:actual);
    return (a>b?a-b:b-a)<=nativeTileDepthMaxUlps;
}

// Only complete, fully covered, single-source-owner pixels with at least
// one accepted MACRO lane can replace a native pixel. Edge/mixed-owner
// resolve remains available to a future multisample depth-aware consumer.
// The first record must come from the same checked capture as the resolve.
// Native metadata is actual centre-ray provenance, not derived from tile
// samples. It uses the same RGBA32F encoding as the base raster attachment.
inline bool selectTileCompositeColor(const ScreenResolvedPixel& resolved,
        const ScreenResolveSample& first,const TileRasterSample& native,
        uint32_t rate,uint32_t expectedFirstSite,float actualNativeDepth) noexcept {
    if(rate!=2&&rate!=4)return false;
    const uint32_t lanes=rate*rate, all=(1u<<lanes)-1u;
    if(resolved.masks[3]!=lanes||resolved.masks[1]!=all||
       !resolved.masks[0]||(resolved.masks[0]&~all)||
       (resolved.masks[2]&(pixelResolveComplete|pixelResolveUniformOwner))!=
           (pixelResolveComplete|pixelResolveUniformOwner)||
       (resolved.masks[2]&~7u)||!validResolveColor(resolved.color))return false;
    if(!validResolveBase(first)||!(first.sites[2]&resolveSiteStamped)||
       first.sites[0]!=expectedFirstSite||!first.owners[0]||first.owners[1])return false;
    uint32_t owner=0;
    return native.metadata[3]==2.f&&matchesNativeTileDepth(native.metadata[0],actualNativeDepth)&&
           decodeTileOwner(native.metadata,owner)&&owner==first.owners[0];
}

} // namespace aiverse::render::macro
