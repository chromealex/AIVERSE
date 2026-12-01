#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/MacroCompositeShaders.h"
#include "engine/render/MacroModelReceiverShaders.h"
#include "engine/render/GpuMaterialState.h"
#include "engine/render/ModelShaders.h"
#if defined(AIVERSE_MACRO_GLSLANG)
#include "glslang/Public/ShaderLang.h"
#include "glslang/Public/ResourceLimits.h"
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#endif
#include <cassert>
#include <cmath>
#include <cstdio>
#include <limits>
#include <string>

using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::render::macro;

static bool near(float a,float b,float e=1e-5f){return std::abs(a-b)<=e;}
static float2 centre(const MaterialProfile& p,int32_t u,int32_t v){
    const auto seed=appearanceSeed(p.grain.seed,0);
    return {float(u)+.35f+.3f*analyticRandom(seed,u,v,1),
            float(v)+.35f+.3f*analyticRandom(seed,u,v,2)};
}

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
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=0x789abcdef1234567ULL;
    p.grain.minDiameter=p.grain.maxDiameter=.8f*p.grain.cellMetres;
    p.grain.minAspect=1;
    p.grain.maxHeight=.4f*p.grain.cellMetres;
    p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    assert(analyticSurfaceEnabled(p)&&!appearanceEnabled(p)&&fusedMacroEnabled(p));
    AnalyticGpuParams params;
    assert(packAnalyticGpu(p,{0,0,1},true,false,params));
    assert(params.appearance.detail[0]==0&&params.appearance.keys[2]==3);
    assert(params.appearance.keys[0]==appearanceSeed(p.grain.seed,0));
    assert(params.grain[3]==p.grain.maxHeight&&params.shape[2]==0&&params.view[3]==1);
    assert(!packAnalyticGpu(p,{0,0,2},false,true,params));
    p.appearance.strength=.6f;
    assert(packAnalyticGpu(p,{0,0,1},false,true,params));
    assert(params.appearance.detail[0]==.6f&&params.shape[2]==1&&params.view[3]==0);
    assert(sizeof(params)==112&&params.pigment[0]==p.appearance.grainMix&&
           params.pigment[1]==p.appearance.grainTint);

    AnalyticSample s;s.lattice=centre(p,-12,7);s.footprintCells=.001f;
    const auto a=intersectAnalyticGrains(p,s);
    assert(a.hit&&a.cellU==-12&&a.cellV==7&&near(a.rayCells,.4f));
    assert(near(a.normal.x,0)&&near(a.normal.y,0)&&near(a.normal.z,1));
    assert(std::abs(a.localMetres.x)<1e-8f&&std::abs(a.localMetres.y)<1e-8f);
    assert(near(a.localFootprintMetres,s.footprintCells*p.grain.cellMetres,1e-9f));
    const auto again=intersectAnalyticGrains(p,s);
    assert(again.rayCells==a.rayCells&&again.cellU==a.cellU&&again.cellV==a.cellV);
    s.footprintCells=.2f;
    const auto faded=intersectAnalyticGrains(p,s);
    assert(faded.hit&&faded.rayCells<a.rayCells&&faded.visibility>0&&faded.visibility<1);
    s.footprintCells=.5f;
    assert(!intersectAnalyticGrains(p,s).hit);
    s.footprintCells=.001f;s.toward={.6f,0,.8f};
    const auto oblique=intersectAnalyticGrains(p,s);
    assert(oblique.hit&&oblique.rayCells>0&&oblique.rayCells*s.toward.z<=.40001f);
    assert(near(dot(oblique.normal,oblique.normal),1));
    s.toward={1,0,0};assert(!intersectAnalyticGrains(p,s).hit);
    s.toward={0,0,1};s.maxRayCells=.1f;
    assert(!intersectAnalyticGrains(p,s).hit);
    s.maxRayCells=1e6f;s.lattice={1048576.f,0};
    assert(!intersectAnalyticGrains(p,s).hit);
    s.lattice=centre(p,0,0);
    auto off=p;off.density=0;assert(!analyticSurfaceEnabled(off)&&!intersectAnalyticGrains(off,s).hit);
    off=p;off.maxDetail=2;assert(!analyticSurfaceEnabled(off));
    off=p;off.grain.maxDiameter=1.5f*p.grain.cellMetres;assert(!analyticSurfaceEnabled(off));
    off=p;off.grain.maxHeight=p.grain.cellMetres;off.maxDisplacementMetres=p.grain.cellMetres;
    assert(!analyticSurfaceEnabled(off));

    // Source-only geometry settings must be included in the existing exact
    // material grouping, even if procedural appearance is disabled.
    Model model;Material m,n;m.macro=p;m.macro.appearance.strength=0;
    n.macro=m.macro;
    assert(equivalentGpuMaterial(model,m,model,n));
    assert(gpuMaterialStateHash(model,m)==gpuMaterialStateHash(model,n));
    n.macro.grain.maxHeight*=.5f;
    assert(!equivalentGpuMaterial(model,m,model,n));
    assert(gpuMaterialStateHash(model,m)!=gpuMaterialStateHash(model,n));
    assert(!equivalentGpuIcbPbrPipelineMaterial(m,m));
    m.macro=p;n.macro=p;n.macro.appearance.grainTint=.9f;
    assert(!equivalentGpuMaterial(model,m,model,n));
    assert(gpuMaterialStateHash(model,m)!=gpuMaterialStateHash(model,n));

    // Stage 12 uses the existing Model image and an independent depth permutation.
    Material relief;
    relief.macro.mode=MaterialMode::NormalHeight;
    relief.macro.heightTex=1;relief.normalTex=0;
    relief.macro.tileMetresU=.04f;relief.macro.tileMetresV=.08f;
    relief.macro.maxDisplacementMetres=.002f;relief.macro.maxDetail=2;
    assert(heightReliefProfileEnabled(relief.macro)&&fusedMacroEnabled(relief.macro));
    assert(!appearanceEnabled(relief.macro)&&!analyticSurfaceEnabled(relief.macro));
    assert(!packAnalyticGpu(relief.macro,{0,0,1},true,true,params));
    assert(packHeightReliefGpu(relief.macro,{0,0,1},true,true,params));
    assert(sizeof(params)==112&&params.grain[3]==.002f&&params.grain[0]==0&&params.pigment[0]==0);
    assert(params.appearance.metric[0]==.04f&&params.appearance.metric[1]==.08f&&params.appearance.keys[2]==2);
    assert(params.shape[2]==1&&params.view[3]==1);
    assert(!packHeightReliefGpu(relief.macro,{0,0,2},false,false,params));
    relief.macro.appearance.strength=.4f;
    assert(packHeightReliefGpu(relief.macro,{0,0,1},false,false,params));
    assert(params.appearance.detail[0]==.4f&&params.view[3]==0&&params.shape[2]==0);
    relief.macro.appearance.strength=0;

    Model reliefModel;reliefModel.images.resize(3);
    auto& normal=reliefModel.images[0];auto& height=reliefModel.images[1];
    normal.width=height.width=32;normal.height=height.height=64;
    normal.tex={101};height.tex={102};
    assert(resolvedHeightReliefTexture(reliefModel,relief)==height.tex);
    assert(heightReliefTextureSlot==13&&heightReliefTextureSlots==14&&heightReliefMaxCells==64);
    height.repeat=false;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.repeat=true;
    height.nearest=true;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.nearest=false;
    height.gpuNormalXY=true;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.gpuNormalXY=false;
    height.gpuCompressed=true;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.gpuCompressed=false;
    height.importedLinearRadiance=true;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.importedLinearRadiance=false;
    height.virtualFallbackMaxDimension=8;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.virtualFallbackMaxDimension=0;
    height.borrowedTexture=true;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());
    height.textureLease=std::make_shared<int>(0);assert(resolvedHeightReliefTexture(reliefModel,relief)==height.tex);
    height.borrowedTexture=false;height.textureLease.reset();
    height.height=32;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.height=64;
    height.tex={};assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.tex={102};
    reliefModel.images[2]=height;reliefModel.images[2].tex={103};
    Material otherRelief=relief;otherRelief.macro.heightTex=2;
    assert(!equivalentGpuMaterial(reliefModel,relief,reliefModel,otherRelief));
    assert(gpuMaterialStateHash(reliefModel,relief)!=gpuMaterialStateHash(reliefModel,otherRelief));
    otherRelief=relief;
    assert(equivalentGpuMaterial(reliefModel,relief,reliefModel,otherRelief));
    assert(gpuMaterialStateHash(reliefModel,relief)==gpuMaterialStateHash(reliefModel,otherRelief));
    otherRelief.macro.maxDisplacementMetres*=.5f;
    assert(!equivalentGpuMaterial(reliefModel,relief,reliefModel,otherRelief));
    assert(gpuMaterialStateHash(reliefModel,relief)!=gpuMaterialStateHash(reliefModel,otherRelief));
    assert(!equivalentGpuIcbPbrPipelineMaterial(relief,relief));
    otherRelief=relief;otherRelief.macro.maxDetail=1;
    assert(!heightReliefProfileEnabled(otherRelief.macro)&&!resolvedHeightReliefTexture(reliefModel,otherRelief).valid());

    // Derived normal-only relief must preserve the authored profile and
    // use exactly the same U6 layout; only the encoding flag differs.
    Material derivedRelief=relief;
    derivedRelief.macro.mode=MaterialMode::Normal;
    derivedRelief.macro.heightTex=-1;
    derivedRelief.macroDerivedHeightTex=2;
    assert(heightReliefMaterialEnabled(derivedRelief)&&fusedMacroMaterialEnabled(derivedRelief));
    assert(packHeightReliefGpu(derivedRelief.macro,{0,0,1},true,true,params));
    assert(params.grain[0]==1&&params.grain[3]==.002f&&sizeof(params)==112);
    auto pixels=std::make_shared<const std::vector<uint8_t>>(32*64*4,128);
    normal.sourcePixelGeneration=pixels;
    auto& derivedImage=reliefModel.images[2];
    derivedImage.nearest=true;
    derivedImage.macroNormalRelief=std::make_shared<const MacroNormalReliefSource>(MacroNormalReliefSource{
        normal.sourcePixelGeneration,derivedRelief.normalScale,derivedRelief.macro.tileMetresU,
        derivedRelief.macro.tileMetresV,derivedRelief.macro.maxDisplacementMetres});
    assert(resolvedHeightReliefTexture(reliefModel,derivedRelief).id==103);
    assert(!equivalentGpuMaterial(reliefModel,derivedRelief,reliefModel,relief));
    assert(gpuMaterialStateHash(reliefModel,derivedRelief)!=gpuMaterialStateHash(reliefModel,relief));
    assert(!equivalentGpuIcbPbrPipelineMaterial(derivedRelief,derivedRelief));
    auto legacyNormal=derivedRelief;legacyNormal.macroDerivedHeightTex=-1;
    assert(!fusedMacroMaterialEnabled(legacyNormal));
    assert(!resolvedHeightReliefTexture(reliefModel,legacyNormal).valid());
    Material composite=derivedRelief;composite.macro.mode=MaterialMode::Granular;
    composite.macro.maxDetail=3;
    assert(analyticSurfaceEnabled(composite.macro)&&heightReliefMaterialEnabled(composite));
    assert(resolvedHeightReliefTexture(reliefModel,composite).id==103);
    assert(packCompositeReliefGpu(composite.macro,{0,0,1},true,true,params));
    assert(sizeof(params)==112&&params.grain[0]==composite.macro.grain.cellMetres&&
           params.grain[3]==composite.macro.grain.maxHeight&&params.shape[3]==composite.macro.maxDisplacementMetres);
    assert(!packCompositeReliefGpu(derivedRelief.macro,{0,0,1},true,true,params));
    assert(!equivalentGpuMaterial(reliefModel,composite,reliefModel,derivedRelief));
    auto noSubstrate=composite;noSubstrate.macroDerivedHeightTex=-1;
    assert(!equivalentGpuMaterial(reliefModel,composite,reliefModel,noSubstrate));
    assert(gpuMaterialStateHash(reliefModel,composite)!=gpuMaterialStateHash(reliefModel,noSubstrate));
    assert(!resolvedHeightReliefTexture(reliefModel,noSubstrate).valid());
    composite.macro.maxDetail=2;
    assert(!analyticSurfaceEnabled(composite.macro)&&heightReliefMaterialEnabled(composite));
    assert(packHeightReliefGpu(composite.macro,{0,0,1},true,true,params)&&params.grain[0]==1);
    derivedRelief.normalScale=.5f;
    assert(!resolvedHeightReliefTexture(reliefModel,derivedRelief).valid());

    const std::string original=shaders::kModelFS,originalMsl=shaders::kModelMSL;
    std::string fs=original,msl=originalMsl;
    assert(injectAnalyticShaders(fs,msl));
    assert(fs.find("gl_FragDepth = gl_FragCoord.z;")!=std::string::npos);
    assert(fs.find("gl_FragDepth = macroHit.depth;")!=std::string::npos);
    assert(fs.find("macroRotateNormal(n,shadowNormal,macroHit.normal)")!=std::string::npos);
    assert(fs.find("vec2 opticalUv = macroHit.uv;")!=std::string::npos);
    assert(fs.find("dynLight(macroHit.position")!=std::string::npos);
    assert(fs.find("vec4 macro_pigment;")!=std::string::npos);
    assert(fs.find("base.rgb = macroGrainAlbedo(base.rgb,macroHit,")!=std::string::npos);
    assert(msl.find("base.rgb = macroGrainAlbedo(base.rgb,macroHit,")!=std::string::npos);
    assert(fs.find("vec2 macroUvDx=dFdx(v_uv),macroUvDy=dFdy(v_uv);")!=std::string::npos);
    assert(msl.find("float2 macroUvDx=dfdx(in.uv),macroUvDy=dfdy(in.uv);")!=std::string::npos);
    assert(fs.find("dFdx(macroHit.uv)")==std::string::npos&&fs.find("dFdy(macroHit.uv)")==std::string::npos);
    assert(msl.find("dfdx(macroHit.uv)")==std::string::npos&&msl.find("dfdy(macroHit.uv)")==std::string::npos);
    assert(fs.find("textureGrad(tex1, opticalUv, macroMapDx, macroMapDy)")!=std::string::npos);
    assert(msl.find("tex1.sample(s1, opticalUv, gradient2d(macroMapDx,macroMapDy))")!=std::string::npos);
    assert(fs.find("dx = macroMapDx, dy = macroMapDy")!=std::string::npos);
    assert(msl.find("dx = macroMapDx, dy = macroMapDy")!=std::string::npos);
    assert(fs.find("macroGrainAlbedo(base.rgb,macroHit,macroMapDx,macroMapDy,")!=std::string::npos);
    assert(msl.find("macroGrainAlbedo(base.rgb,macroHit,macroMapDx,macroMapDy,")!=std::string::npos);
    assert(msl.find("float4 grain,shape,view,pigment;")!=std::string::npos);
    assert(msl.find("fragment MacroAnalyticOut fs_main(")!=std::string::npos);
    assert(msl.find("[[depth(any)]]")!=std::string::npos);
    assert(msl.find("macroOut.depth = macroDepth")!=std::string::npos);
    assert(msl.find("float macroDepth = in.pos.z;")!=std::string::npos);
    assert(msl.find("macroHit.uv2")==std::string::npos&&fs.find("macroHit.uv2")==std::string::npos);
    std::string heightFs=original,heightMsl=originalMsl;
    assert(injectHeightReliefShaders(heightFs,heightMsl));
    assert(heightFs.find("MacroRayHit macroHit = macroTraceHeight(")!=std::string::npos);
    assert(heightMsl.find("MacroRayHit macroHit = macroTraceHeight(")!=std::string::npos);
    assert(heightFs.find("MacroRayHit macroHit = macroTraceGrains(")==std::string::npos);
    assert(heightMsl.find("MacroRayHit macroHit = macroTraceGrains(")==std::string::npos);
    assert(heightFs.find("texelFetch(heightTex,p,0)")!=std::string::npos);
    assert(heightFs.find("sampleRG*255.0+0.5")!=std::string::npos);
    assert(heightMsl.find("sampleRG*255.0f+0.5f")!=std::string::npos);
    assert(heightFs.find("bytes.x*256.0+bytes.y-32768.0")!=std::string::npos);
    assert(heightMsl.find("bytes.x*256.0f+bytes.y-32768.0f")!=std::string::npos);
    assert(heightFs.find("macroHeightTexel(heightTex,cell,size,bound,relief.x)")!=std::string::npos);
    assert(heightMsl.find("macroHeightTexel(heightTex,cell,size,bound,relief.x)")!=std::string::npos);
    assert(heightMsl.find("heightTex.read(uint2(p),0)")!=std::string::npos);
    assert(heightFs.find("if(!complete){result.traceComplete=false;return result;}")!=std::string::npos);
    assert(heightMsl.find("if(!complete){result.traceComplete=false;return result;}")!=std::string::npos);
    assert(heightFs.find("for(int i=0;i<64;++i)")!=std::string::npos);
    assert(heightMsl.find("for(int i=0;i<64;++i)")!=std::string::npos);
    assert(heightFs.find("gl_FragDepth = macroHit.depth;")!=std::string::npos);
    assert(heightMsl.find("macroOut.depth = macroDepth")!=std::string::npos);
    assert(heightFs.find("if(macroHit.hit) n=macroRotateNormal")==std::string::npos);
    assert(heightMsl.find("if(macroHit.hit) n=macroRotateNormal")==std::string::npos);
    assert(heightFs.find("base.rgb = macroRefineAlbedo(base.rgb,macroHit.uv,macroMapDx,macroMapDy,")!=std::string::npos);
    assert(heightMsl.find("base.rgb = macroRefineAlbedo(base.rgb,macroHit.uv,macroMapDx,macroMapDy,")!=std::string::npos);
    auto heightCopy=heightFs,heightMetalCopy=heightMsl;
    assert(!injectHeightReliefShaders(heightCopy,heightMetalCopy)&&heightCopy==heightFs&&heightMetalCopy==heightMsl);
    std::string badHeight=original,badHeightMetal="invalid";
    assert(!injectHeightReliefShaders(badHeight,badHeightMetal)&&badHeight==original&&badHeightMetal=="invalid");

    std::string compositeFs=original,compositeMsl=originalMsl;
    assert(injectCompositeReliefShaders(compositeFs,compositeMsl));
    for(const auto* source:{&compositeFs,&compositeMsl}){
        assert(source->find("#define AIVERSE_MACRO_COMPOSITE 1")!=std::string::npos);
        assert(source->find("MacroRayHit macroHit = macroTraceComposite(")!=std::string::npos);
        assert(source->find("if(!substrate.traceComplete)return substrate;")!=std::string::npos);
        assert(source->find("if(span.x*span.y>64)return result;")!=std::string::npos);
        assert(source->find("float best=result.rayMetres/grain.x;")!=std::string::npos);
        assert(source->find("h=min(baseH,total-z);")!=std::string::npos);
        assert(source->find("float t=originRay+localT;")!=std::string::npos);
        assert(source->find("if(macroHit.grainHit) n=macroRotateNormal")!=std::string::npos);
        assert(source->find("if(macroHit.hit) n=macroRotateNormal")==std::string::npos);
        assert(source->find("if(!hit.grainHit||detail.x")!=std::string::npos);
    }
    auto compositeCopy=compositeFs,compositeMetalCopy=compositeMsl;
    assert(!injectCompositeReliefShaders(compositeCopy,compositeMetalCopy)&&
           compositeCopy==compositeFs&&compositeMetalCopy==compositeMsl);
    std::string badCombined=original,badCombinedMetal="invalid";
    assert(!injectCompositeReliefShaders(badCombined,badCombinedMetal)&&badCombined==original&&badCombinedMetal=="invalid");

    for(uint8_t mode:{2u,3u,4u}){
        auto g=original,m=originalMsl;
        assert(injectCheckedMacroModelReceiverShaders(g,m,mode));
        const auto* expected=mode==2?"MacroRayHit macroHit = macroTraceGrains(":
            mode==3?"MacroRayHit macroHit = macroTraceHeight(":"MacroRayHit macroHit = macroTraceComposite(";
        for(const auto* src:{&g,&m}){
            const auto hit=src->find(expected),receiver=src->find("#if defined(LUMAWEAVE_SURFACE)");
            const auto rough=src->find("rough = sqrt(sqrt(clamp(a2,");
            const auto material=src->find("#if defined(LUMAWEAVE_MATERIAL)");
            assert(hit!=std::string::npos&&rough!=std::string::npos&&receiver!=std::string::npos&&
                   material!=std::string::npos&&hit<rough&&rough<receiver&&receiver<material);
        }
        assert(g.find("gl_FragDepth = macroHit.depth;")<g.find("#if defined(LUMAWEAVE_SURFACE)"));
        assert(m.find("macroDepth = macroHit.depth;")<m.find("#if defined(LUMAWEAVE_SURFACE)"));
        const auto surface=m.find("#if defined(LUMAWEAVE_SURFACE)");
        const auto material=m.find("#if defined(LUMAWEAVE_MATERIAL)");
        assert(m.find("macroOut.depth = macroDepth",surface)<material&&
            m.find("macroOut.depth = macroDepth",material)!=std::string::npos);
        auto unchangedG=g,unchangedM=m;
        assert(!injectCheckedMacroModelReceiverShaders(g,m,mode)&&g==unchangedG&&m==unchangedM);
    }
    std::string badReceiver=original,badReceiverMetal="invalid";
    assert(!injectCheckedMacroModelReceiverShaders(badReceiver,badReceiverMetal,3)&&
        badReceiver==original&&badReceiverMetal=="invalid");
    std::string invalidMode=original,invalidModeMetal=originalMsl;
    assert(!injectCheckedMacroModelReceiverShaders(invalidMode,invalidModeMetal,1)&&
        invalidMode==original&&invalidModeMetal==originalMsl);

    auto duplicate=fs,duplicateMsl=msl;
    assert(!injectAnalyticShaders(duplicate,duplicateMsl)&&duplicate==fs&&duplicateMsl==msl);
    std::string bad=original,badMsl="invalid";
    assert(!injectAnalyticShaders(bad,badMsl)&&bad==original&&badMsl=="invalid");

#if defined(AIVERSE_MACRO_GLSLANG)
    glslang::InitializeProcess();
    for(int q:{1,2})for(int inst:{1,8})for(bool hdr:{false,true}){
        const std::string defs="#define AIVERSE_INST "+std::to_string(inst)+
            "\n#define AIVERSE_Q "+std::to_string(q)+"\n#define NORMALMAP 1\n";
        std::string fragment=defs+original,metal=defs+originalMsl;
        assert(injectAnalyticShaders(fragment,metal));
        assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
                               gfx::colorShaderPrefix(hdr,false)+fragment,300,EEsProfile));
        assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(hdr,false)+fragment,330,ECoreProfile));
        gfx::vk::SpirvProgram spv;
        const bool ok=gfx::vk::compileProgram(defs+shaders::kModelVS,fragment,hdr,spv);
        if(!ok)std::fprintf(stderr,"%s\n",spv.error.c_str());
        assert(ok);
        fragment=defs+original;metal=defs+originalMsl;
        assert(injectHeightReliefShaders(fragment,metal));
        assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
                               gfx::colorShaderPrefix(hdr,false)+fragment,300,EEsProfile));
        assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(hdr,false)+fragment,330,ECoreProfile));
        gfx::vk::SpirvProgram heightSpv;
        const bool heightOk=gfx::vk::compileProgram(defs+shaders::kModelVS,fragment,hdr,heightSpv);
        if(!heightOk)std::fprintf(stderr,"%s\n",heightSpv.error.c_str());
        assert(heightOk);
        fragment=defs+original;metal=defs+originalMsl;
        assert(injectCompositeReliefShaders(fragment,metal));
        assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
                               gfx::colorShaderPrefix(hdr,false)+fragment,300,EEsProfile));
        assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(hdr,false)+fragment,330,ECoreProfile));
        gfx::vk::SpirvProgram compositeSpv;
        const bool compositeOk=gfx::vk::compileProgram(defs+shaders::kModelVS,fragment,hdr,compositeSpv);
        if(!compositeOk)std::fprintf(stderr,"%s\n",compositeSpv.error.c_str());
        assert(compositeOk);
    }
    // The real Vulkan shader compiler links each displaced receiver
    // vertex/fragment permutation with the native HDR material ABI.
    for(int q:{1,2})for(uint8_t mode:{2u,3u,4u})for(bool surface:{false,true}){
        const std::string defs="#define AIVERSE_INST 1\n#define NORMALMAP 1\n#define AIVERSE_Q "+
            std::to_string(q)+"\n"+(surface?"#define LUMAWEAVE_SURFACE 1\n":"#define LUMAWEAVE_MATERIAL 1\n");
        auto fragment=defs+original,metal=defs+originalMsl;
        assert(injectCheckedMacroModelReceiverShaders(fragment,metal,mode));
        gfx::vk::SpirvProgram receiver;
        const bool ok=gfx::vk::compileProgram(defs+shaders::kModelVS,fragment,true,receiver);
        if(!ok)std::fprintf(stderr,"%s\n",receiver.error.c_str());
        assert(ok);
    }
    glslang::FinalizeProcess();
    std::puts("MACRO analytic and displaced receiver GLSL compile fixtures completed");
#else
    std::puts("MACRO analytic CPU/source checks only; no GLSL compiler linked");
#endif
    return 0;
}
