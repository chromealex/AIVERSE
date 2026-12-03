// Use MACRO's canonical procedural colour kernel in the existing terrain
// PBR fragment. Geometry, depth, material sampling and VT feedback stay
// unchanged. This permutation does NOT advertise analytic depth/points.
#pragma once
#include "engine/render/GeometryClipmapFarControlShaders.h"
#include "engine/render/MacroAppearanceShaders.h"

namespace aiverse::render::shaders {
inline GeometryClipmapPbrShaderSource geometryClipmapMacroShaderSource(
        bool transition,bool virtualColor=false,bool far=false) {
    auto s=far?geometryClipmapFarControlShaderSource(transition,virtualColor,false):
        virtualColor?geometryClipmapVirtualShaderSource(transition,false):
                     geometryClipmapPbrShaderSource(transition);
    std::string g=macro::kAppearanceGlsl;
    // Keep the canonical function byte-for-byte; only replace its ordinary
    // single-model binding with the terrain's stable palette of profiles.
    terrainVirtualReplace(g,
        "layout(std140) uniform U6 { vec4 macro_metric; vec4 macro_detail; uvec4 macro_keys; };",
        "struct TerrainMacroSlot { vec4 metric; vec4 detail; uvec4 keys; };\n"
        "layout(std140) uniform U5 { TerrainMacroSlot u_macroSlots[32]; vec4 u_macroChartOffset; };");
    const std::string glMarker="TerrainControlSurface clipmapMaterial(";
    terrainVirtualReplace(s.fragment,glMarker,g+glMarker);
    terrainVirtualReplace(s.fragment,"        if(farWeight<=0.0)return s;",
        "        TerrainMacroSlot mp=u_macroSlots[int(slot)];\n"
        "        s.base=macroRefineAlbedo(s.base,p+u_macroChartOffset.xy,dx,dy,mp.metric,mp.detail,mp.keys);\n"
        "        if(farWeight<=0.0)return s;");
    std::string m=macro::kAppearanceMsl;
    m+="\nstruct TerrainMacroU { MacroAppearanceU slots[32]; float4 chartOffset; };\n";
    const std::string mslMarker="static TerrainControlSurface clipmapMaterial(";
    terrainVirtualReplace(s.metal,mslMarker,m+mslMarker);
    terrainVirtualReplace(s.metal,"clipmapMaterial(constant U2& u,uint slot,TerrainControlDecoded c,",
        "clipmapMaterial(constant U2& u,uint slot,TerrainControlDecoded c,constant TerrainMacroU& macroTerrain,");
    terrainVirtualReplace(s.metal,"clipmapMaterial(u,c.baseSlot,c,","clipmapMaterial(u,c.baseSlot,c,macroTerrain,");
    terrainVirtualReplace(s.metal,"clipmapMaterial(u,c.overlaySlot,c,","clipmapMaterial(u,c.overlaySlot,c,macroTerrain,",2);
    terrainVirtualReplace(s.metal,"fragment float4 fs_main(VOut in [[stage_in]],",
        "fragment float4 fs_main(VOut in [[stage_in]],constant TerrainMacroU& macroTerrain [[buffer(6)]],");
    terrainVirtualReplace(s.metal,"        if(farWeight<=0.0)return s;",
        "        MacroAppearanceU mp=macroTerrain.slots[slot];\n"
        "        s.base=macroRefineAlbedo(s.base,p+macroTerrain.chartOffset.xy,dx,dy,mp.metric,mp.detail,mp.keys);\n"
        "        if(farWeight<=0.0)return s;");
    return s;
}
} // namespace aiverse::render::shaders
