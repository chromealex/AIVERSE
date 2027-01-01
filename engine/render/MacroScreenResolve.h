#pragma once
// Exact screen-site coverage resolve, shared by CPU reference and the
// existing MACRO screen compute owner. No inferred triangle coverage, no
// new mesh, no pixel-sized persistent point cloud. Computed in
// engine/fledge/screen_tiles.fdg.
#include "MacroScreen.h"
#include <cmath>
#include <cstddef>
#include <span>

namespace nemi::render::macro {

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
inline bool validResolveDepth(float d) noexcept {return d>=0&&d<=1;}
inline bool validResolveColor(const float (&c)[4]) noexcept {
    // The finite half-float scene colour range, with straight scene-composited alpha.
    for(unsigned i=0;i<3;++i)if(!(c[i]>=0&&c[i]<=65504.f))return false;
    return c[3]>=0&&c[3]<=1;
}
bool validResolveBase(const ScreenResolveSample& s) noexcept;
bool selectResolveCandidate(const ScreenResolveSample& s) noexcept;

// Positional CPU reference for an already checked group. For real grid
// batches use resolveScreenPixelAt, which verifies every global site ID.
// Missing/malformed base data invalidates the entire
// pixel and preserves out. Invalid, stale or farther candidates retain
// exactly their corresponding base samples, not a neighbour's surface.
bool resolveScreenPixel(std::span<const ScreenResolveSample> samples,ScreenResolvedPixel& out) noexcept;

// Pixel-major groups for resolve, but global screen IDs retain the
// existing row-major ScreenGrid order. Only stride=1 grids have exact
// per-pixel coverage; a coarse Macro1 sample is never expanded into
// several independently visible pixels.
bool screenPixelSampleId(const ScreenGrid& grid,uint64_t pixel,uint32_t localSample,uint64_t& out);

// Validate the producer's base site against the actual lattice coordinate.
// A mismatched candidate site is rejected by selectResolveCandidate, while
// a mismatched base cannot produce a complete scene pixel at all.
bool resolveScreenPixelAt(const ScreenGrid& grid,uint64_t pixel,std::span<const ScreenResolveSample> samples,ScreenResolvedPixel& out);

} // namespace nemi::render::macro
