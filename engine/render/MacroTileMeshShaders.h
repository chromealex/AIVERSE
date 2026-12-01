#pragma once
// The existing lit Mesh shader supplies colour and fixed-function raster
// depth for ordinary opaque occluders. It never advertises a MACRO hit.
// Keep the original shader's shading, UV/projection and discard behavior.
#include "MacroTileModelShaders.h"

namespace aiverse::render::macro {

inline bool injectTileMeshShaders(std::string& vs,std::string& fs,std::string& msl,
                                  TileModelPass phase) {
    if(phase==TileModelPass::NativeReceiver||!validTileModelPass(phase)||vs.find("macroTileCrop")!=std::string::npos||
       fs.find("macroTileMetadata")!=std::string::npos||
       msl.find("MacroTileU")!=std::string::npos)return false;
    const bool native=phase==TileModelPass::NativeCentre;
    const bool candidate=phase==TileModelPass::Candidate;
    std::string v=vs,g=fs,m=msl;
    const std::string block="layout(std140) uniform U7 { vec4 macroTileCrop; vec4 macroTileScreen; vec4 macroTileOwner; };\n";
    v.insert(0,block);g.insert(0,block);
    if(!replaceAppearanceAnchor(v,"gl_Position = u_viewProj * wp;",
         "gl_Position = u_viewProj * wp;\n    gl_Position.xy = gl_Position.xy * macroTileCrop.xy + gl_Position.w * macroTileCrop.zw;")||
       !replaceAppearanceAnchor(m,"struct VOut {",
         "struct MacroTileU { float4 crop,screen,owner; };\nstruct VOut {")||
       !replaceAppearanceAnchor(m,
         "vertex VOut vs_main(VIn in [[stage_in]], constant U0& u [[buffer(1)]], constant U1& f [[buffer(2)]])",
         "vertex VOut vs_main(VIn in [[stage_in]], constant U0& u [[buffer(1)]], constant U1& f [[buffer(2)]], constant MacroTileU& macroTile [[buffer(8)]])")||
       !replaceAppearanceAnchor(m,"o.pos = f.viewProj * wp;",
         "o.pos = f.viewProj * wp;\n    o.pos.xy = o.pos.xy * macroTile.crop.xy + o.pos.w * macroTile.crop.zw;")||
       !replaceAppearanceAnchor(m,"constant LightU& l [[buffer(3)]],",
         "constant LightU& l [[buffer(3)]], constant MacroTileU& macroTile [[buffer(8)]],"))
        return false;
    replaceTileModelAll(g,"gl_FragCoord.xy","(macroTileScreen.xy + gl_FragCoord.xy * macroTileScreen.z)");
    replaceTileModelAll(m,"in.pos.xy","(macroTile.screen.xy + in.pos.xy * macroTile.screen.z)");
    if(!replaceAppearanceAnchor(g,"out vec4 o_color;",
        native?"vec4 o_color;\nlayout(location=0) out vec4 macroTileMetadata;":
        "layout(location=0) out vec4 o_color;\nlayout(location=1) out vec4 macroTileMetadata;")||
       !replaceAppearanceAnchor(g,"void main() {",
        std::string("void main() {\n    macroTileMetadata = vec4(gl_FragCoord.z, macroTileOwner.xy, ")+
        (candidate?"0.0":"1.0")+");")||
       !analyticMslDepthOutput(m))return false;
    const std::string oldStruct="struct MacroAnalyticOut { float4 color [[color(0)]]; float depth [[depth(any)]]; };";
    // Ordinary Mesh must use the same fixed-function depth as the native
    // lit pipeline. The existing rewriter is used only to cover every
    // fragment return; remove its programmable depth output.
    const std::string newStruct=native?
        "struct MacroAnalyticOut { float4 metadata [[color(0)]]; };":
        "struct MacroAnalyticOut { float4 color [[color(0)]]; float4 metadata [[color(1)]]; };";
    if(!replaceAppearanceAnchor(m,oldStruct,newStruct))return false;
    const std::string metadata=std::string("macroOut.metadata = float4(macroDepth, macroTile.owner.xy, ")+
        (candidate?"0.0f":"1.0f")+"); return macroOut;";
    if(native){
        if(!replaceTileModelAll(m,"macroOut.color = (","float4 macroTileDiscardedColor = (")||
           !replaceTileModelAll(m,"); macroOut.depth = macroDepth; return macroOut;",
             "); (void)macroTileDiscardedColor; "+metadata))return false;
    }else if(!replaceTileModelAll(m,"macroOut.depth = macroDepth; return macroOut;",metadata))return false;
    vs.swap(v);fs.swap(g);msl.swap(m);return true;
}

} // namespace aiverse::render::macro
