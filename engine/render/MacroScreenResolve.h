#pragma once
// Exact screen-site coverage resolve, shared by CPU reference and the
// existing MACRO screen compute owner. No inferred triangle coverage, no
// new mesh, no pixel-sized persistent point cloud.
#include "MacroScreen.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>

namespace aiverse::render::macro {

constexpr uint32_t maxPixelResolveSamples=16;
constexpr uint32_t pixelResolveComplete=1u;
constexpr uint32_t pixelResolveUniformDepth=2u;
constexpr uint32_t pixelResolveUniformOwner=4u;
constexpr uint32_t resolveSiteBaseEligible=1u;
constexpr uint32_t resolveSiteStamped=2u;

// All colours are already shaded scene-linear RGBA, including clear or
// ordinary opaque surfaces. Each record belongs to one exact raster site.
// Owners are nonzero view-local surface tokens (two uint32 words), not
// screen, triangle ordinal or grain IDs. Zero owner denotes background.
// A producer MUST explicitly publish baseReady=1 even for background.
// CandidateReady=1 authorizes examination, never unconditional replacement.
struct alignas(16) ScreenResolveSample {
    float baseColor[4]{},candidateColor[4]{};
    float depths[4]{}; // base depth01, candidate depth01, baseReady, candidateReady
    uint32_t owners[4]{}; // base lo/hi, candidate lo/hi
    uint32_t sites[4]{}; // base sample ID, candidate sample ID, flags, reserved
};
static_assert(sizeof(ScreenResolveSample)==80&&alignof(ScreenResolveSample)==16);
static_assert(offsetof(ScreenResolveSample,depths)==32&&offsetof(ScreenResolveSample,owners)==48&&offsetof(ScreenResolveSample,sites)==64);

// Colour is the equal-area average across ALL samples, including base
// misses, hidden/non-MACRO surfaces and background. Depth range is
// informational: it is NOT a depth attachment value for mixed samples.
// A later consumer must retain the input group and selectedMask to recover
// exact per-sample depths. UniformDepth is diagnostic only; it does not
// authorize writing an unrelated single-sample depth attachment.
struct alignas(16) ScreenResolvedPixel {
    float color[4]{};
    float depthRange[4]{}; // nearest, farthest, geometry coverage, MACRO coverage
    uint32_t masks[4]{}; // selectedMask, geometryMask, flags, sample count
};
static_assert(sizeof(ScreenResolvedPixel)==48&&alignof(ScreenResolvedPixel)==16);
static_assert(offsetof(ScreenResolvedPixel,depthRange)==16&&offsetof(ScreenResolvedPixel,masks)==32);

inline bool validPixelResolveCount(uint32_t n) noexcept {return n==1||n==4||n==16;}
inline bool validResolveDepth(float d) noexcept {return std::isfinite(d)&&d>=0&&d<=1;}
inline bool validResolveColor(const float (&c)[4]) noexcept {
    // Limit to the finite half-float scene colour range, with straight
    // scene-composited alpha. Average in linear space, never sRGB.
    for(unsigned i=0;i<3;++i)if(!std::isfinite(c[i])||c[i]<0||c[i]>65504.f)return false;
    return std::isfinite(c[3])&&c[3]>=0&&c[3]<=1;
}
inline bool validResolveBase(const ScreenResolveSample& s) noexcept {
    const bool covered=s.owners[0]||s.owners[1];
    return s.depths[2]==1.f&&validResolveColor(s.baseColor)&&validResolveDepth(s.depths[0])&&
        !(s.sites[2]&~3u)&&!s.sites[3]&&
        (covered||(s.depths[0]==1.f&&!(s.sites[2]&resolveSiteBaseEligible)));
}
inline bool selectResolveCandidate(const ScreenResolveSample& s) noexcept {
    return validResolveBase(s)&&(s.owners[0]||s.owners[1])&&
        (s.sites[2]&(resolveSiteStamped|resolveSiteBaseEligible))==(resolveSiteStamped|resolveSiteBaseEligible)&&
        s.sites[0]==s.sites[1]&&
        s.owners[0]==s.owners[2]&&s.owners[1]==s.owners[3]&&
        s.depths[3]==1.f&&validResolveColor(s.candidateColor)&&
        validResolveDepth(s.depths[1])&&s.depths[1]<=s.depths[0];
}

// Positional CPU reference for an already checked group. For real grid
// batches use resolveScreenPixelAt, which verifies every global site ID.
// Missing/malformed base data invalidates the entire
// pixel and preserves out. Invalid, stale or farther candidates retain
// exactly their corresponding base samples, not a neighbour's surface.
inline bool resolveScreenPixel(std::span<const ScreenResolveSample> samples,
                               ScreenResolvedPixel& out) noexcept {
    if(samples.size()>maxPixelResolveSamples||!validPixelResolveCount(uint32_t(samples.size())))return false;
    const uint32_t count=uint32_t(samples.size());
    const float weight=1.f/float(count);
    ScreenResolvedPixel q{};
    float nearest=1.f,farthest=0.f;
    uint32_t flags=pixelResolveComplete|pixelResolveUniformOwner;
    for(uint32_t i=0;i<count;++i){
        const auto& s=samples[i];
        if(!validResolveBase(s))return false;
        const bool selected=selectResolveCandidate(s);
        const float* color=selected?s.candidateColor:s.baseColor;
        const float depth=s.depths[selected?1:0];
        if(selected){q.masks[0]|=1u<<i;q.depthRange[3]+=weight;}
        if(s.owners[0]||s.owners[1]){q.masks[1]|=1u<<i;q.depthRange[2]+=weight;}
        if(s.owners[0]!=samples[0].owners[0]||s.owners[1]!=samples[0].owners[1])
            flags&=~pixelResolveUniformOwner;
        for(unsigned ch=0;ch<4;++ch)q.color[ch]+=color[ch]*weight;
        nearest=std::min(nearest,depth);farthest=std::max(farthest,depth);
    }
    if(nearest==farthest)flags|=pixelResolveUniformDepth;
    q.depthRange[0]=nearest;q.depthRange[1]=farthest;
    q.masks[2]=flags;q.masks[3]=count;
    out=q;return true;
}

// Pixel-major groups for resolve, but global screen IDs retain the
// existing row-major ScreenGrid order. Only stride=1 grids have exact
// per-pixel coverage; a coarse Macro1 sample is never expanded into
// several independently visible pixels.
inline bool screenPixelSampleId(const ScreenGrid& grid,uint64_t pixel,
        uint32_t localSample,uint64_t& out) {
    if(grid.stridePixels!=1||!grid.width||!grid.height||
       pixel>=uint64_t(grid.width)*grid.height||
       (grid.samplesPerAxis!=1&&grid.samplesPerAxis!=2&&grid.samplesPerAxis!=4))return false;
    const uint32_t rate=grid.samplesPerAxis;
    if(localSample>=rate*rate)return false;
    const uint64_t x=(pixel%grid.width)*rate+localSample%rate;
    const uint64_t y=(pixel/grid.width)*rate+localSample/rate;
    const uint64_t id=y*grid.columns+x;
    ScreenLocation location;
    if(!screenLocation(grid,id,location))return false;
    out=id;return true;
}

// Validate the producer's base site against the actual lattice coordinate.
// A mismatched candidate site is rejected by selectResolveCandidate, while
// a mismatched base cannot produce a complete scene pixel at all.
inline bool resolveScreenPixelAt(const ScreenGrid& grid,uint64_t pixel,
        std::span<const ScreenResolveSample> samples,ScreenResolvedPixel& out) {
    if(grid.samplesPerAxis!=1&&grid.samplesPerAxis!=2&&grid.samplesPerAxis!=4)return false;
    if(samples.size()!=grid.samplesPerAxis*grid.samplesPerAxis)return false;
    for(uint32_t lane=0;lane<samples.size();++lane){
        uint64_t id=0;
        if(!screenPixelSampleId(grid,pixel,lane,id)||
           !(samples[lane].sites[2]&resolveSiteStamped)||samples[lane].sites[0]!=id)return false;
    }
    return resolveScreenPixel(samples,out);
}

} // namespace aiverse::render::macro
