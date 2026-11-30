#pragma once
// Phase-specific metadata outputs on the existing model PBR sources.
// The original projection remains available to shading and ray tracing;
// only the vertex output clip xy is cropped. Native-centre metadata
// comes from the actual original analytic mode, base has no depth relief,
// and candidate publishes a hit only after a complete analytic trace.
#include "MacroAnalyticShaders.h"
#include <cstdint>
#include <string>

namespace aiverse::render::macro {

enum class TileModelPass : uint8_t { None, NativeCentre, Base, Candidate };

struct alignas(16) TileModelUniforms {
    float crop[4]{}; // scale xy, bias zw times clip.w
    float screen[4]{}; // original physical pixel origin xy, reciprocal sample rate, reserved
    float owner[4]{}; // exact uint32 low/high words, source eligible (0/1), reserved
};
static_assert(sizeof(TileModelUniforms)==48&&alignof(TileModelUniforms)==16);

inline bool validTileModelPass(TileModelPass p) noexcept {
    return p==TileModelPass::NativeCentre||p==TileModelPass::Base||p==TileModelPass::Candidate;
}

inline bool replaceTileModelAll(std::string& s,const std::string& from,const std::string& to){
    size_t pos=0;bool found=false;
    while((pos=s.find(from,pos))!=std::string::npos){
        s.replace(pos,from.size(),to);pos+=to.size();found=true;
    }
    return found;
}

// Call AFTER existing MACRO appearance/analytic injection, but never
// combine with another MRT transform. U7 is reserved for this permutation
// (Metal buffer 8); the caller rejects conflicting material modes.
inline bool injectTileModelShaders(std::string& vs,std::string& fs,std::string& msl,
                                  TileModelPass phase,uint8_t macroMode) {
    if(!validTileModelPass(phase)||macroMode>4||
       (phase==TileModelPass::Base&&macroMode>=2)||
       vs.find("macroTileCrop")!=std::string::npos||
       fs.find("macroTileMetadata")!=std::string::npos||
       msl.find("MacroTileU")!=std::string::npos)return false;
    const bool native=phase==TileModelPass::NativeCentre;
    const bool candidate=phase==TileModelPass::Candidate;
    const bool analytic=macroMode>=2;
    std::string v=vs,g=fs,m=msl;
    const std::string block="layout(std140) uniform U7 { vec4 macroTileCrop; vec4 macroTileScreen; vec4 macroTileOwner; };\n";
    v.insert(0,block);g.insert(0,block);
    if(!replaceAppearanceAnchor(v,"gl_Position = u_viewProj * wp;",
         "gl_Position = u_viewProj * wp;\n    gl_Position.xy = gl_Position.xy * macroTileCrop.xy + gl_Position.w * macroTileCrop.zw;")||
       !replaceAppearanceAnchor(m,"struct VOut {",
         "struct MacroTileU { float4 crop,screen,owner; };\nstruct VOut {")||
       !replaceAppearanceAnchor(m,"vertex VOut vs_main(VERTEX_ARGS)",
         "vertex VOut vs_main(VERTEX_ARGS, constant MacroTileU& macroTile [[buffer(8)]])")||
       !replaceAppearanceAnchor(m,"o.pos = f.viewProj * wp;",
         "o.pos = f.viewProj * wp;\n    o.pos.xy = o.pos.xy * macroTile.crop.xy + o.pos.w * macroTile.crop.zw;")||
       !replaceAppearanceAnchor(m,"constant LightU& lu [[buffer(6)]],",
         "constant LightU& lu [[buffer(6)]],\n                        constant MacroTileU& macroTile [[buffer(8)]],"))
        return false;
    // Keep pixel-based shadow/dither addressing in the original view.
    // Native uses rate 1; supersamples use their fractional native site.
    replaceTileModelAll(g,"gl_FragCoord.xy","(macroTileScreen.xy + gl_FragCoord.xy * macroTileScreen.z)");
    replaceTileModelAll(m,"in.pos.xy","(macroTile.screen.xy + in.pos.xy * macroTile.screen.z)");
    if(!replaceAppearanceAnchor(g,"out vec4 o_color;",
        native?"vec4 o_color;\nlayout(location=0) out vec4 macroTileMetadata;":
        "layout(location=0) out vec4 o_color;\nlayout(location=1) out vec4 macroTileMetadata;"))return false;
    const std::string state=candidate?"0.0":"(1.0 + macroTileOwner.z)";
    const std::string stateM=candidate?"0.0f":"(1.0f + macroTile.owner.z)";
    if(!replaceAppearanceAnchor(g,"void main() {",
        "void main() {\n    macroTileMetadata = vec4(gl_FragCoord.z, macroTileOwner.xy, "+state+");"))return false;
    // Nonanalytic MSL uses the same return rewriter, with base depth
    // initialized to in.pos.z. All early returns publish valid metadata
    // without changing discard_fragment semantics.
    if(!analytic&&!analyticMslDepthOutput(m))return false;
    if(!replaceAppearanceAnchor(m,"float macroDepth = in.pos.z;",
        "float macroDepth = in.pos.z;\n    float macroTileState = "+stateM+";"))return false;
    if(analytic){
        const std::string gs="gl_FragDepth = macroHit.depth;\n    macroTileMetadata.x = macroHit.depth;"+
            (candidate?std::string("\n    macroTileMetadata.w = (macroHit.hit && macroHit.traceComplete && macroTileOwner.z == 1.0) ? 1.0 : 0.0;"):std::string());
        const std::string ms="macroDepth = macroHit.depth;"+
            (candidate?std::string("\n    macroTileState = (macroHit.hit && macroHit.traceComplete && macroTile.owner.z == 1.0f) ? 1.0f : 0.0f;"):std::string());
        if(!replaceAppearanceAnchor(g,"gl_FragDepth = macroHit.depth;",gs)||
           !replaceAppearanceAnchor(m,"macroDepth = macroHit.depth;",ms))return false;
    }
    const std::string oldStruct="struct MacroAnalyticOut { float4 color [[color(0)]]; float depth [[depth(any)]]; };";
    const std::string newStruct=native?
        "struct MacroAnalyticOut { float4 metadata [[color(0)]]; float depth [[depth(any)]]; };":
        "struct MacroAnalyticOut { float4 color [[color(0)]]; float4 metadata [[color(1)]]; float depth [[depth(any)]]; };";
    if(!replaceAppearanceAnchor(m,oldStruct,newStruct))return false;
    if(native){
        // Native metadata pass has no colour output. Keep the existing
        // PBR expressions in a local variable, including every early return.
        if(!replaceTileModelAll(m,"macroOut.color = (","float4 macroTileDiscardedColor = ("))return false;
        if(!replaceTileModelAll(m,"); macroOut.depth = macroDepth; return macroOut;",
            "); (void)macroTileDiscardedColor; macroOut.metadata = float4(macroDepth, macroTile.owner.xy, macroTileState); macroOut.depth = macroDepth; return macroOut;"))return false;
    }else if(!replaceTileModelAll(m,"macroOut.depth = macroDepth; return macroOut;",
        "macroOut.metadata = float4(macroDepth, macroTile.owner.xy, macroTileState); macroOut.depth = macroDepth; return macroOut;"))return false;
    vs.swap(v);fs.swap(g);msl.swap(m);return true;
}

} // namespace aiverse::render::macro
