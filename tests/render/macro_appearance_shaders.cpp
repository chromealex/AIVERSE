#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/MacroAppearanceShaders.h"
#include "engine/render/MacroSlabTransmissionShaders.h"
#include "engine/render/MacroMicroOptics.h"
#include "engine/render/MacroCompositeShaders.h"
#include "engine/render/MacroTileModelShaders.h"
#include "engine/gfx/GpuIcbMacroContract.h"
#include "engine/render/MacroTileMeshShaders.h"
#include "engine/render/GpuMaterialState.h"
#include "engine/render/ModelShaders.h"
#include "engine/render/SurfaceGBuffer.h"
#if defined(AIVERSE_MACRO_GLSLANG)
#include "glslang/Public/ShaderLang.h"
#include "glslang/Public/ResourceLimits.h"
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#endif
#include <cassert>
#include <cstdio>
#include <string>

using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::render::macro;

#if defined(AIVERSE_MACRO_GLSLANG)
static bool compileFragment(const std::string& source,int version,EProfile profile){
    glslang::TShader shader(EShLangFragment);
    const char* text=source.c_str();shader.setStrings(&text,1);
    const bool ok=shader.parse(GetDefaultResources(),version,profile,false,true,EShMsgDefault);
    if(!ok)std::fprintf(stderr,"%s\n",shader.getInfoLog());
    return ok;
}
#endif

int main(){
    MaterialProfile p;p.mode=MaterialMode::Normal;
    AppearanceGpuParams params;
    assert(!packAppearanceGpu(p,0,params));
    p.appearance.strength=.6f;p.appearance.chroma=.3f;p.appearance.persistence=.5f;
    p.appearance.firstScaleMetres=.004f;p.appearance.minScaleMetres=.001f;
    p.appearance.maxOctaves=16;p.grain.seed=0x9abcdeff12345678ULL;
    assert(packAppearanceGpu(p,0,params));
    assert(params.keys[1]==3&&params.keys[2]==3&&params.detail[3]==1.75f);
    assert(params.keys[0]==appearanceSeed(p.grain.seed,0));
    AppearanceGpuParams other;
    assert(packAppearanceGpu(p,1,other)&&other.keys[0]!=params.keys[0]);
    assert(equivalentAppearance(p,p));
    auto q=p;q.grain.seed++;
    assert(!equivalentAppearance(p,q));

    // No collision between authored procedural material and an ordinary
    // material, and no blending of different procedural profile uniforms.
    Model model;Material a,b;
    assert(equivalentGpuMaterial(model,a,model,b));
    const auto legacy=gpuMaterialStateHash(model,a);
    a.macro=p;
    assert(!equivalentGpuMaterial(model,a,model,b));
    assert(gpuMaterialStateHash(model,a)!=legacy);
    b.macro=p;
    assert(equivalentGpuMaterial(model,a,model,b));
    assert(gpuMaterialStateHash(model,a)==gpuMaterialStateHash(model,b));
    b.macro=q;
    assert(!equivalentGpuMaterial(model,a,model,b));
    assert(!equivalentGpuIcbPbrPipelineMaterial(a,a));
    a.macro.appearance.strength=0;b.macro={};
    assert(equivalentGpuMaterial(model,a,model,b));
    assert(gpuMaterialStateHash(model,a)==legacy);
    a.macro=p;a.macro.appearance.strength=0.f;
    a.macro.appearance.anisotropy=.8f;a.macro.appearance.roughnessVariation=.5f;
    b.macro=a.macro;
    assert(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==gpuMaterialStateHash(model,b));
    b.macro.appearance.anisotropy=.2f;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    b.macro=a.macro;b.macro.appearance.roughnessVariation=.1f;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    b.macro={};
    assert(!equivalentGpuMaterial(model,a,model,b));

    a.macro=p;a.macro.appearance.strength=0.f;a.macro.appearance.dielectricIor=1.31f;
    b.macro=a.macro;
    assert(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==gpuMaterialStateHash(model,b));
    b.macro.appearance.dielectricIor=1.5f;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    b.macro=a.macro;b.macro.appearance.diffuseCoupling=.65f;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    a.macro.appearance.dielectricIor=0.f;b.macro={};
    assert(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==legacy);

    a.macro=microstructurePreset(MicrostructurePreset::ClearGlassSlab);
    b.macro=a.macro;
    assert(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==gpuMaterialStateHash(model,b));
    b.macro.transmission.thicknessMetres=.01f;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    a.macro.transmission.strength=0.f;b.macro={};
    assert(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==legacy);

    a.macro=p;a.macro.appearance.strength=0.f;
    a.macro.coating={CoatingKind::Rust,.7f,.002f,.01f};b.macro=a.macro;
    assert(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==gpuMaterialStateHash(model,b));
    b.macro.coating.coverage=.2f;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    b.macro=a.macro;b.macro.coating.thicknessMetres=.001f;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    b.macro=a.macro;b.macro.coating.scaleMetres=.02f;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    a.macro.coating.coverage=0.f;b.macro={};
    assert(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==legacy);

    const std::string source=shaders::kModelFS,metal=shaders::kModelMSL;
    std::string fs=source,msl=metal;
    assert(injectAppearanceShaders(fs,msl));
    assert(fs.find("uniform U6 {")!=std::string::npos);
    assert(msl.find("constant MacroAppearanceU& macroAppearance [[buffer(7)]]")!=std::string::npos);
    assert(fs.find("base.rgb = macroRefineAlbedo(")<fs.find("base.rgb *= v_tint.rgb;"));
    assert(msl.find("base.rgb = macroRefineAlbedo(")<msl.find("base.rgb *= in.tint.rgb;"));
    assert(fs.find("macroRefineAlbedo")!=std::string::npos&&msl.find("macroRefineAlbedo")!=std::string::npos);
    for(const auto* body:{&fs,&msl}){
        assert(body->find("macroMicrofacetDirect(D,vis,rough,macroFacet.y")!=std::string::npos);
        assert(body->find("rough=macroRefineRoughness(rough,macroFacet.x)")!=std::string::npos);
        assert(body->find("macroOpticsF0(macroOptics)")!=std::string::npos);
        assert(body->find("macroCoatingWeight(macroCoatingUv,macroFacetUvDx,macroFacetUvDy,")!=std::string::npos);
        assert(body->find("macroApplyCoating(layerBase,rough,metallic,")!=std::string::npos);
        assert(body->find("F=macroOpticsFresnel(F,macroOptics")!=std::string::npos);
        assert(body->find("direct*=macroOpticsDiffuse(macroOptics,ndl,ndv)")!=std::string::npos);
        assert(body->find("macroFacetPosDx,macroFacetPosDy,macroFacetUvDx,macroFacetUvDy")!=std::string::npos);
    }
    auto again=fs,againMetal=msl;
    assert(!injectAppearanceShaders(again,againMetal)&&again==fs&&againMetal==msl);
    std::string broken=source,brokenMetal="invalid";
    assert(!injectAppearanceShaders(broken,brokenMetal)&&broken==source&&brokenMetal=="invalid");
    assert(std::string(shaders::kModelFS)==source&&std::string(shaders::kModelMSL)==metal);

#if defined(AIVERSE_MACRO_GLSLANG)
    glslang::InitializeProcess();
#endif
    for(int qLevel:{1,2})for(int inst:{1,8})for(int mrt:{0,1,2}){
        const std::string defs="#define AIVERSE_INST "+std::to_string(inst)+
            "\n#define AIVERSE_Q "+std::to_string(qLevel)+"\n#define NORMALMAP 1\n";
        std::string fragment=defs+source,mslBody=defs+metal;
        assert(injectAppearanceShaders(fragment,mslBody));
        if(mrt){
            assert(gbuffer::injectModelGlsl(fragment)&&gbuffer::injectModelMsl(mslBody));
            if(mrt==2)assert(gbuffer::injectSpecularGlsl(fragment)&&gbuffer::injectSpecularMsl(mslBody));
        }
#if defined(AIVERSE_MACRO_GLSLANG)
        const auto vertex=defs+shaders::kModelVS;
        assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
                               gfx::colorShaderPrefix(mrt!=0,false)+fragment,300,EEsProfile));
        assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(mrt!=0,false)+fragment,330,ECoreProfile));
        gfx::vk::SpirvProgram spv;
        const bool ok=gfx::vk::compileProgram(vertex,fragment,mrt!=0,spv);
        if(!ok)std::fprintf(stderr,"%s\n",spv.error.c_str());
        assert(ok);
#endif
    }
    // Slab uses a separate U6 contract, never a depth-writing MACRO mode.
    for(int qLevel:{1,2}){
        const std::string defs="#define AIVERSE_INST 1\n#define AIVERSE_Q "+std::to_string(qLevel)+"\n#define NORMALMAP 1\n";
        std::string fragment=defs+source,mslBody=defs+metal;
        assert(injectSlabTransmissionShaders(fragment,mslBody));
        assert(fragment.find("macroSlabTransmission(u_viewProj")!=std::string::npos);
        assert(mslBody.find("macroSlabTransmission(tex11,s11,tex12,s12")!=std::string::npos);
        assert(fragment.find("texelFetch(tex12,index,0)")!=std::string::npos);
        assert(mslBody.find("sceneDepth.sample(depthSampler,centre)")!=std::string::npos);
        assert(fragment.find("gl_FragDepth")==std::string::npos&&mslBody.find("[[depth(any)]]")==std::string::npos);
        auto copy=fragment,copyMetal=mslBody;
        assert(!injectSlabTransmissionShaders(copy,copyMetal)&&copy==fragment&&copyMetal==mslBody);
#if defined(AIVERSE_MACRO_GLSLANG)
        assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
                               gfx::colorShaderPrefix(true,false)+fragment,300,EEsProfile));
        assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(true,false)+fragment,330,ECoreProfile));
        gfx::vk::SpirvProgram spv;
        assert(gfx::vk::compileProgram(defs+shaders::kModelVS,fragment,true,spv));
#endif
    }
    // Real model source permutations: mode 0/1 ordinary shading and
    // mode 2/3/4 analytic hits; base intentionally excludes depth modes.
    for(const auto pass:{TileModelPass::NativeCentre,TileModelPass::Base,TileModelPass::Candidate})
        for(uint8_t mode=0;mode<=4;++mode){
            if(pass==TileModelPass::Base&&mode>=2)continue;
            for(bool mask:{false,true}){
                if(mask&&mode!=0)continue; // native analytical admission rejects cutouts
                const std::string defs="#define AIVERSE_INST 1\n#define AIVERSE_Q 2\n#define NORMALMAP 1\n"+
                    std::string(mask?"#define ALPHAMASK 1\n":"");
                std::string vertex=defs+shaders::kModelVS,fragment=defs+source,mslBody=defs+metal;
                if(mode==1)assert(injectAppearanceShaders(fragment,mslBody));
                if(mode==2)assert(injectAnalyticShaders(fragment,mslBody));
                if(mode==3)assert(injectHeightReliefShaders(fragment,mslBody));
                if(mode==4)assert(injectCompositeReliefShaders(fragment,mslBody));
                assert((fragment.find("loamFootprint")!=std::string::npos)==(mode==4));
                assert((mslBody.find("loamFootprint")!=std::string::npos)==(mode==4));
                const auto originalVertex=vertex,originalFragment=fragment,originalMetal=mslBody;
                auto invalid=mslBody;invalid+="\nstruct MacroTileU {};\n";
                auto untouchedVertex=vertex,untouchedFragment=fragment;
                assert(!injectTileModelShaders(untouchedVertex,untouchedFragment,invalid,pass,mode));
                assert(untouchedVertex==vertex&&untouchedFragment==fragment);
                assert(injectTileModelShaders(vertex,fragment,mslBody,pass,mode));
                assert(vertex.find("gl_Position = u_viewProj * wp;")!=std::string::npos);
                assert(vertex.find("gl_Position.xy = gl_Position.xy * macroTileCrop.xy")!=std::string::npos);
                assert(mslBody.find("o.pos = f.viewProj * wp;")!=std::string::npos);
                assert(mslBody.find("macroTile.screen.xy + in.pos.xy * macroTile.screen.z")!=std::string::npos);
                assert(mslBody.find("macroOut.metadata = float4(macroDepth, macroTile.owner.xy, macroTileState)")!=std::string::npos);
                const bool native=pass==TileModelPass::NativeCentre;
                assert(fragment.find(native?"layout(location=0) out vec4 macroTileMetadata;":
                    "layout(location=1) out vec4 macroTileMetadata;")!=std::string::npos);
                assert(mslBody.find(native?"metadata [[color(0)]]":"metadata [[color(1)]]")!=std::string::npos);
                assert((fragment.find("macroTileMetadata.x = macroHit.depth")!=std::string::npos)==(mode>=2));
                assert((fragment.find("macroTileMetadata.w = (macroHit.hit && macroHit.traceComplete")!=std::string::npos)==
                       (mode>=2&&pass==TileModelPass::Candidate));
                assert(!injectTileModelShaders(vertex,fragment,mslBody,pass,mode));
                assert(originalVertex!=vertex&&originalFragment!=fragment&&originalMetal!=mslBody);
#if defined(AIVERSE_MACRO_GLSLANG)
                assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
                    gfx::colorShaderPrefix(true,false)+fragment,300,EEsProfile));
                assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(true,false)+fragment,330,ECoreProfile));
                gfx::vk::SpirvProgram tileSpv;
                const bool tileOk=gfx::vk::compileProgram(vertex,fragment,true,tileSpv);
                if(!tileOk)std::fprintf(stderr,"%s\n",tileSpv.error.c_str());
                assert(tileOk);
#endif
            }
        }
    // GPU-authored ICB physical modes retain the ordinary GPU-instance
    // vertex and shared fragment U6. MRT adds only colour(1)/owner.
    for(uint8_t mode=1;mode<=4;++mode){
        const std::string defs="#define AIVERSE_INST 32\n#define AIVERSE_Q 2\n#define NORMALMAP 1\n#define GPU_INSTANCE_BUFFER 1\n"+
            gfx::gpuIcbMacroModeDefine(mode);
        std::string vertex=defs+shaders::kModelVS,fragment=defs+source,mslBody=defs+metal;
        if(mode==1)assert(injectAppearanceShaders(fragment,mslBody));
        if(mode==2)assert(injectAnalyticShaders(fragment,mslBody));
        if(mode==3)assert(injectHeightReliefShaders(fragment,mslBody));
        if(mode==4)assert(injectCompositeReliefShaders(fragment,mslBody));
        const auto v=vertex;
        assert(gfx::gpuIcbMacroShaderMode(mslBody)==mode);
        assert(mslBody.find("constant MacroAppearanceU& macroAppearance [[buffer(7)]]")!=std::string::npos);
        // Metal assigns argument IDs in declaration order. The far cascade
        // must follow every optional graph, height and virtual texture field.
        const auto tableStart=mslBody.find("struct IcbPbrTextures {");
        assert(tableStart!=std::string::npos);
        const auto tableEnd=mslBody.find("};",tableStart);
        assert(tableEnd!=std::string::npos);
        const auto table=mslBody.substr(tableStart,tableEnd-tableStart);
        const auto farShadow=table.find("tex24 [[id(48)]]");
        assert(farShadow!=std::string::npos);
        assert(table.find("tex13 [[id(26)]]")<farShadow);
        assert(table.rfind("[[id(")==table.find("[[id(48)]]"));
        assert(mslBody.find("constant IcbPbrTextures& icbTextures [[buffer(8)]]")!=std::string::npos);
        assert((mslBody.find("[[depth(any)]]")!=std::string::npos)==(mode>=2));
        assert((mslBody.find("#define AIVERSE_MACRO_MDI_HEIGHT 1")!=std::string::npos)==(mode>=3));
        assert(injectTileModelShaders(vertex,fragment,mslBody,TileModelPass::NativeReceiver,mode));
        assert(vertex==v&&gfx::gpuIcbMacroShaderMode(mslBody)==mode);
        assert(mslBody.find("macroNativeReceiverPack(macroDepth,in.lod.z,")!=std::string::npos);
        assert(mslBody.find("constant MacroTileU&")==std::string::npos);
    }
    // Native colour MRT is a separate fragment-only transform; unlike
    // scratch tile replay it never modifies the original vertex projection.
    for(const unsigned instances:{1u,32u})for(uint8_t mode=0;mode<=4;++mode){
        const std::string defs="#define AIVERSE_INST "+std::to_string(instances)+"\n#define AIVERSE_Q 2\n#define NORMALMAP 1\n";
        std::string vertex=defs+shaders::kModelVS,fragment=defs+source,mslBody=defs+metal;
        if(mode==1)assert(injectAppearanceShaders(fragment,mslBody));
        if(mode==2)assert(injectAnalyticShaders(fragment,mslBody));
        if(mode==3)assert(injectHeightReliefShaders(fragment,mslBody));
        if(mode==4)assert(injectCompositeReliefShaders(fragment,mslBody));
        const auto originalVertex=vertex;
        assert(injectTileModelShaders(vertex,fragment,mslBody,TileModelPass::NativeReceiver,mode));
        assert(vertex==originalVertex);
        assert(fragment.find("uniform U7 {")==std::string::npos);
        assert(mslBody.find("constant MacroTileU&")==std::string::npos);
        assert(mslBody.find("#define AIVERSE_MACRO_NATIVE_RECEIVER_ICB 1")!=std::string::npos);
        assert((mslBody.find("#define AIVERSE_MACRO_MDI_HEIGHT 1")!=std::string::npos)==(mode>=3));
        if(mode>=3){
            assert(mslBody.find("#if !defined(AIVERSE_ICB_PBR)\n                        texture2d<float> tex13 [[texture(13)]],\n#endif")!=std::string::npos);
            assert(mslBody.find("#if defined(DYNAMIC_GI) || defined(AIVERSE_MACRO_MDI_HEIGHT)\n    texture2d<float> tex13 [[id(26)]];")!=std::string::npos);
            assert(mslBody.find("#if defined(DYNAMIC_GI) || defined(AIVERSE_MACRO_MDI_HEIGHT)\n#define tex13 icbTextures.tex13")!=std::string::npos);
        }
        assert(fragment.find(std::string("macroNativeReceiverPack(gl_FragCoord.z,v_lod.z,")+
            (mode>=2?"2.0);":"1.0);"))!=std::string::npos);
        assert(mslBody.find(std::string("macroNativeReceiverPack(macroDepth,in.lod.z,")+
            (mode>=2?"2.0f);":"1.0f);"))!=std::string::npos);
        assert(fragment.find("layout(location=1) out vec4 macroTileMetadata;")!=std::string::npos);
        assert(fragment.find("macroNativeReceiverPack(gl_FragCoord.z,v_lod.z")!=std::string::npos);
        assert(fragment.find("macroNativeReceiverPack(gl_FragCoord.z,macroTileOwner.x")==std::string::npos);
        assert((fragment.find("macroNativeReceiverPack(macroHit.depth")!=std::string::npos)==(mode>=2));
        assert(mslBody.find("metadata [[color(1)]]")!=std::string::npos);
        assert(mslBody.find("macroOut.metadata = macroNativeReceiverPack(macroDepth,in.lod.z")!=std::string::npos);
        assert(mslBody.find("macroNativeReceiverPack(macroDepth,macroTile.owner.x")==std::string::npos);
        assert((mslBody.find("[[depth(any)]]")!=std::string::npos)==(mode>=2));
        assert(!injectTileModelShaders(vertex,fragment,mslBody,TileModelPass::NativeReceiver,mode));
#if defined(AIVERSE_MACRO_GLSLANG)
        assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
            gfx::colorShaderPrefix(true,false)+fragment,300,EEsProfile));
        assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(true,false)+fragment,330,ECoreProfile));
        gfx::vk::SpirvProgram nativeSpv;
        const bool ok=gfx::vk::compileProgram(vertex,fragment,true,nativeSpv);
        if(!ok)std::fprintf(stderr,"%s\n",nativeSpv.error.c_str());
        assert(ok);
#endif
    }
    // Existing lit Mesh shader: same native projection and fixed-function
    // depth, ordinary owners at native/base, never an eligible candidate.
    for(const auto pass:{TileModelPass::NativeCentre,TileModelPass::Base,TileModelPass::Candidate}){
        std::string vertex=shaders::kLitVS,fragment=shaders::kLitFS,metalBody=shaders::kLitMSL;
        const auto originalVertex=vertex,originalFragment=fragment,originalMetal=metalBody;
        std::string bad="missing fs_main";
        assert(!injectTileMeshShaders(vertex,fragment,bad,pass));
        assert(vertex==originalVertex&&fragment==originalFragment&&bad=="missing fs_main");
        assert(injectTileMeshShaders(vertex,fragment,metalBody,pass));
        const bool native=pass==TileModelPass::NativeCentre;
        const bool candidate=pass==TileModelPass::Candidate;
        assert(vertex.find("gl_Position = u_viewProj * wp;")!=std::string::npos);
        assert(vertex.find("gl_Position.xy = gl_Position.xy * macroTileCrop.xy")!=std::string::npos);
        assert(metalBody.find("o.pos = f.viewProj * wp;")!=std::string::npos);
        assert(metalBody.find("macroTile.screen.xy + in.pos.xy * macroTile.screen.z")!=std::string::npos);
        assert(fragment.find(native?"layout(location=0) out vec4 macroTileMetadata;":
            "layout(location=1) out vec4 macroTileMetadata;")!=std::string::npos);
        assert(fragment.find(candidate?"macroTileOwner.xy, 0.0":"macroTileOwner.xy, 1.0")!=std::string::npos);
        assert(metalBody.find(candidate?"macroTile.owner.xy, 0.0f":"macroTile.owner.xy, 1.0f")!=std::string::npos);
        assert(metalBody.find("[[depth(any)]]")==std::string::npos);
        assert(fragment.find("gl_FragDepth")==std::string::npos);
        assert(!injectTileMeshShaders(vertex,fragment,metalBody,pass));
        assert(std::string(shaders::kLitMSL)==originalMetal);
#if defined(AIVERSE_MACRO_GLSLANG)
        assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
            gfx::colorShaderPrefix(true,false)+fragment,300,EEsProfile));
        assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(true,false)+fragment,330,ECoreProfile));
        gfx::vk::SpirvProgram tileSpv;
        const bool ok=gfx::vk::compileProgram(vertex,fragment,true,tileSpv);
        if(!ok)std::fprintf(stderr,"%s\n",tileSpv.error.c_str());
        assert(ok);
#endif
    }
#if defined(AIVERSE_MACRO_GLSLANG)
    glslang::FinalizeProcess();
    std::puts("MACRO appearance GLSL ES/GL33/Vulkan shader compile fixtures completed");
#else
    std::puts("MACRO appearance shader source/ABI checks only; no GLSL compiler linked");
#endif
    return 0;
}
