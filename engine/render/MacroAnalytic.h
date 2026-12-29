#pragma once
// Single grains of a MACRO surface: their bodies, and where a ray to the eye meets them. engine/fledge/grain_shapes.fdg and grain_rays.fdg; the shaders do
// the same in macro_grains.fdg. The grains are drawn on the pixels of the triangle below them, without a mesh of their own.
#include "MacroAppearanceShared.h"
#include "MacroReliefVisibility.h"
#include "MacroCrystal.h"
#include "Math3D.h"
#include <array>
#include <type_traits>

namespace nemi::render::macro {

// Whether the shaders find single grains, or heights, on a material, and whether two materials have the same of them.
bool analyticSurfaceEnabled(const MaterialProfile& p) noexcept;
bool equivalentAnalyticSurface(const MaterialProfile& a,const MaterialProfile& b) noexcept;
bool heightReliefProfileEnabled(const MaterialProfile& p) noexcept;
bool equivalentHeightReliefProfile(const MaterialProfile& a,const MaterialProfile& b) noexcept;
bool fusedMacroEnabled(const MaterialProfile& p) noexcept; // any of them, or fine colours

// Extends the appearance U6 prefix without altering its legacy 48B ABI.
// GPU parameters use physical metres; local intersections use cell units.
struct alignas(16) AnalyticGpuParams {
    AppearanceGpuParams appearance;
    float grain[4]{}; // granular: cell, minDiameter, maxDiameter, height limit; relief: [0] derived RG16 flag, [3] bound
    float shape[4]{}; // minAspect, density, depthZeroToOne, combined displacement bound in metres
    float view[4]{};  // unit toward-camera direction, orthographic flag
    float pigment[4]{}; // grainMix, grainTint, microShadowStrength, reserved
};
static_assert(sizeof(AnalyticGpuParams)==112&&alignof(AnalyticGpuParams)==16);

// False, and nothing written, for a material without grains.
bool packAnalyticGpu(const MaterialProfile& p,float3 towardCamera,bool orthographic,bool depthZeroToOne,AnalyticGpuParams& out) noexcept;

struct AnalyticSample {
    float2 lattice{}; // canonical unwrapped metric UV divided by cell metres
    float3 toward{0,0,1}; // unit (U,V,N) ray from base surface toward camera
    float footprintCells=0;
    float maxRayCells=1e6f;
    std::array<uint32_t,2> originCell{}; // modulo 2^32, local lattice retains its precision
};
struct AnalyticHit {
    bool hit=false;
    float rayCells=0; // positive displacement along ray, in cell units
    float3 normal{0,0,1};
    float visibility=0;
    int32_t cellU=0,cellV=0;
    // Grain-centre-relative projected coordinates, in metres. The physical
    // pigment is evaluated here, not at the original chart's absolute UV.
    float2 localMetres{};
    float localFootprintMetres=0;
};

// A random number of a cell from 0 to 1.
float analyticRandom(uint32_t seed,int32_t u,int32_t v,uint32_t ch) noexcept;
struct AnalyticGrainSite {
    float2 jitter{},axis{1,0};
    float heightScale=1.f;
};
AnalyticGrainSite analyticGrainSite(uint32_t seed,int32_t u,int32_t v,uint8_t layout) noexcept;
struct AnalyticMaterialGrain {
    AnalyticGrainSite site{};
    float radius=0.f,minorRadius=0.f;
};
AnalyticMaterialGrain analyticMaterialGrain(const GrainProfile& p,uint32_t seed,int32_t u,int32_t v) noexcept;

// Grains are not drawn where the eye is lower than this.
inline float grainViewCutoff(uint8_t layout) noexcept {return layout==10?.015f:.2f;}
// 0 where a grain is as small as a pixel.
float analyticGrainVisibility(float minorRadius,float footprintCells,float viewCosine,uint8_t layout=1,bool authoredSubstrate=false) noexcept;
// Lower grains where they lie on each other, so that a ray has no more than 64 cells to look at.
float denseGrainHeightScale(uint8_t layout,float3 dir,float heightCells,float substrateEnvelopeCells) noexcept;
// A soft edge, from how long the ray is in the grain.
float analyticGrainEdgeWeight(float chord,float minorRadius,float footprintCells) noexcept;

// Grains of layouts 3, 4 and 10: a ball of radius 1 cut by five planes.
constexpr uint32_t analyticFacetCount=5;
float3 analyticFacetNormal(uint32_t plane) noexcept;
float analyticFacetOffset(uint32_t seed,int32_t u,int32_t v,uint32_t plane) noexcept;
struct AnalyticFacetExit {
    float ray=0;
    float3 gradient{};
    bool facet=false;
    float chord=0.f; // of the part above the ground
};
bool intersectFacetedUnitSphere(float3 q,float3 d,uint32_t seed,int32_t u,int32_t v,AnalyticFacetExit& out) noexcept;
// Layout 7: a ball with a hole down the middle. What the hole leaves of a part of a ray: the last piece or the first one.
bool poreSolidInterval(float3 q,float3 d,float& lo,float& hi,bool last,bool& cavityExit) noexcept;
bool intersectPoreUnitSphere(float3 q,float3 d,AnalyticFacetExit& out) noexcept;

constexpr uint32_t maxCompositeGrainCandidates=64;
struct GrainCandidateWindow {
    int32_t minU=-1,maxU=1,minV=-1,maxV=1;
};
// The cells whose grains a ray can meet, from its place in a cell and how far it goes. False if there are more than 64.
bool compositeGrainWindow(float2 frac,float2 displacement,GrainCandidateWindow& out,float radius=.5f) noexcept;

// A grain on a slope leans with it, but stays where the upright one was.
float3 rotateGrainSupport(float3 point,float3 normal,float sign) noexcept;
struct GrainSupportFrame {
    float3 support;
    float horizontal,vertical;

    GrainSupportFrame(float3 normal,float radius,float height,uint8_t layout) noexcept;
    float3 toLocal(float3 p) const noexcept;
    float3 toChartNormal(float3 n) const noexcept;
};

// The ground below the grains: its height, in cells, and its normal in the middle of a grain. False if it is not known there.
using GrainGroundAt=bool(*)(void* self,int32_t u,int32_t v,float x,float y,float& height,float3& normal);
namespace detail {
template<class Anchor> struct GroundOf {
    static constexpr bool normals=std::is_invocable_r_v<bool,Anchor,int32_t,int32_t,float,float,float&,float3&>;
    static bool at(void* self,int32_t u,int32_t v,float x,float y,float& height,float3& normal) {
        auto& anchor=*static_cast<std::remove_reference_t<Anchor>*>(self);
        if constexpr(normals)return anchor(u,v,x,y,height,normal);
        else return anchor(u,v,x,y,height);
    }
};
AnalyticHit grainsOn(const MaterialProfile& p,const AnalyticSample& s,bool composite,float substrateRayCells,float substrateFade,
        GrainGroundAt at,void* self,bool& complete) noexcept;
}
// The nearest grain above `substrateRayCells`, where the ray left the ground. Not `complete`: no grain, as not all could be looked at. The anchor must not
// throw. With `composite` the ground and its grains stay below the greatest height of the material.
template<class Anchor>
inline AnalyticHit intersectAnalyticGrainsAnchored(const MaterialProfile& p,const AnalyticSample& s,
        bool composite,float substrateRayCells,float substrateFade,Anchor&& anchor,bool& complete) {
    using Ground=detail::GroundOf<Anchor>;
    return detail::grainsOn(p,s,composite,substrateRayCells,substrateFade,composite||Ground::normals?&Ground::at:nullptr,
        const_cast<void*>(static_cast<const void*>(&anchor)),complete);
}
AnalyticHit intersectAnalyticGrains(const MaterialProfile& p,const AnalyticSample& s) noexcept;

} // namespace nemi::render::macro
