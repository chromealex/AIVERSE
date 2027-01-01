#pragma once
// Metric, periodic microstructure masks for the EXISTING Texture Graph.
// No new DAG, mesh, per-grain objects, physics or material/shader owner.
// Coordinates are chart UV; feature scales are metres. Positive [0,1]
// masks can be assigned either raised or recessed height by macroHeight.
// All of it is worked out in engine/fledge/macro_fields.fdg.
#include "engine/data/Json.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <string_view>

namespace nemi::render::texture_graph {
enum class MacroMorph : int { Grains=0,Fibres,Cells,Veins,Cracks,Pores,Flakes,Scratches };
inline constexpr std::array<std::string_view,8> macroMorphNames{
    "macroGrains","macroFibres","macroCells","macroVeins","macroCracks","macroPores","macroFlakes","macroScratches"};
inline int macroMorphId(std::string_view name)noexcept{
    for(size_t i=0;i<macroMorphNames.size();++i)if(macroMorphNames[i]==name)return int(i);
    return -1;
}
struct MacroMorphSpec { // the fields as SurfaceMorph of Fledge has them
    float tileU=.01f,tileV=.01f,width=.4f,jitter=.6f,density=1.f;
    int kind=-1,periodU=1,periodV=1;
    uint32_t seed=1;
    bool alongU=true;
};
// The authored repeat is exact: a feature that does not fit into the tile a
// whole number of times is an error (std::invalid_argument).
MacroMorphSpec macroMorphSpec(std::string_view op,const Json& q);
inline float macroGraphFract(float x)noexcept{return x-std::floor(x);}
// Nine neighboring sites, including the periodic edge. These are bounded
// artistic morphology fields, not biological simulation/exact Voronoi SDF.
float sampleMacroMorphFiltered(const MacroMorphSpec& s,float u,float v,float fade)noexcept;
// The existing texture-bake route retains its original resolution policy.
// A ray uses physical projected footprint instead, independent of bake size.
float sampleMacroMorph(const MacroMorphSpec& s,float u,float v,int resolution)noexcept;
float macroMorphFootprintFade(const MacroMorphSpec& s,float footprint)noexcept;
struct MacroHeightSpec {float amplitude=0,bound=.001f;};
MacroHeightSpec macroHeightSpec(const Json& q);
struct MetricNormalSpec {float tileU=.01f,tileV=.01f,bound=.001f;bool physical=false;};
MetricNormalSpec metricNormalSpec(const Json& q);
} // namespace nemi::render::texture_graph
