#pragma once
// A pure scalar closure of a Texture Graph as an immutable, bounded program that rays ask for heights: no texture, mesh or new asset
// format. Unsupported operations keep the baked path. engine/fledge/relief_graph.fdg.
#include "MacroSurfaceGraphMetric.h"
#include "MacroSurfaceRayTransition.h"
#include <array>
#include <cmath>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nemi::render::macro {
inline constexpr uint32_t maxSurfaceRayInstructions=24,maxSurfaceRayMorphs=6;
inline constexpr uint32_t maxSurfaceRayIntervals=128,maxSurfaceRayStack=24;
struct SurfaceRayInstruction { // ReliefStep
    texture_graph::MacroMorphSpec morph{};
    float a=0,b=0;
    std::array<int32_t,3> inputs{};
    uint8_t op=0;
};
struct SurfaceRayRange {float value=0,error=0;}; // normalized signed-height encoding
enum class SurfaceRayStatus:uint32_t {Invalid=0,Miss=1,Hit=2,Indeterminate=3,NearContact=4};
struct alignas(16) SurfaceRayQuery {
    float4 chart{}; // canonical UV, projected footprint metres, maximum ray metres
    float4 toward{0,0,1,0}; // normalized metric chart ray, w reserved zero
};
struct alignas(16) SurfaceRayResult {
    float4 hit{}; // positive ray metres, SurfaceRayStatus as exact float, visited intervals, residual metres
    float4 normal{0,0,1,0}; // chart-local geometric normal; w = conservative ray interval width
    SurfaceRayStatus status()const noexcept{return SurfaceRayStatus(uint32_t(hit.y));}
};
static_assert(sizeof(SurfaceRayQuery)==32&&sizeof(SurfaceRayResult)==32);
static_assert(alignof(SurfaceRayQuery)==16&&alignof(SurfaceRayResult)==16);

struct SurfaceRayText {
    std::string relief,limits,size;
    size_t bytes()const noexcept{return relief.size()+limits.size()+size.size();}
};

class SurfaceRayProgram {
public:
    static std::optional<SurfaceRayProgram> compile(const texture_graph::Program& source,std::string* error=nullptr);
    const texture_graph::MetricNormalSpec& metric()const noexcept{return metric_;}
    std::span<const SurfaceRayInstruction> instructions()const noexcept{return code_;}
    int periodU()const noexcept{return periodU_;}
    int periodV()const noexcept{return periodV_;}
    float minFeature()const noexcept{return minFeature_;}
    float maxMorphFeature()const noexcept{return maxMorphFeature_;}
    bool farPositive()const noexcept{return farPositive_;}
    float presentationBlendWeight(float footprint,float cosine)const noexcept{
        return surfaceRayBlendWeight(footprint,maxMorphFeature_,farPositive_,cosine);
    }
    // Conservative early admission, before the physical shader fade starts. It uses the LARGEST contributing morphology, not the
    // smallest normal differentiation step. Unknown screen scale keeps the candidate.
    bool potentiallyVisible(double pixelsPerMetre)const noexcept{
        return farPositive_||!std::isfinite(pixelsPerMetre)||pixelsPerMetre<=0.||
            (maxMorphFeature_>0.f&&pixelsPerMetre*maxMorphFeature_>=surfaceRayAdmissionPixels);
    }
    // Exact specialization identity: no hash collision, node name, JSON spelling or authored bake resolution.
    std::string specializationKey()const;
    // Conservative variation of the periodic field in a centered UV box.
    static float morphError(const texture_graph::MacroMorphSpec& s,float2 radius,float fade,float value=0.f)noexcept;
    SurfaceRayRange field(float2 uv,float2 radius,float footprint)const noexcept;
    // Local positive ray on the original metric chart. Returns Indeterminate instead of a potentially farther hit.
    SurfaceRayResult trace(const SurfaceRayQuery& ray)const noexcept;
private:
    friend struct SurfaceRayCalls;
    SurfaceRayProgram()=default;
    texture_graph::MetricNormalSpec metric_{};
    std::vector<SurfaceRayInstruction> code_;
    int output_=0,periodU_=1,periodV_=1;
    float minFeature_=0,maxMorphFeature_=0;
    bool farPositive_=false;
};
// The graph of a surface as the lines of three functions of engine/render/shaders/macro_trace.fdg: `relief`, `relief_limits`,
// `relief_size`. They are made from the checked program, never from a text that somebody wrote.
SurfaceRayText surfaceRayText(const SurfaceRayProgram& p,bool metal);
} // namespace nemi::render::macro
