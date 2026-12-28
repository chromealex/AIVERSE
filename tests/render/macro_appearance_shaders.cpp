#include "ModelVariants.h"
#include "engine/render/MacroMicroOptics.h"
#include "engine/render/MacroTileModel.h"
#include "engine/gfx/GpuIcbMacroContract.h"
#include "engine/render/shaders/generated/lit.h"
#include "engine/render/GpuMaterialState.h"
#include "../AlwaysCheck.h"
#include <cstdio>
#include <string>

using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::macro;

int main(){
    // In the table of textures of Metal the far sun cascade comes after those of a graph and of a virtual texture.
    {
        ModelVariant v;v.normalMap=true;v.gpuBuffer=true;v.instances=32;
        const auto table=test::Conditions::chosen(modelTexts(v).metal,{{"NEMI_ICB_PBR","1"}});
        NEMI_TEST_CHECK(test::has(table,"[[id(48)]]")&&!test::has(table,"[[texture("));
    }
    MaterialProfile p;p.mode=MaterialMode::Normal;
    AppearanceGpuParams params;
    NEMI_TEST_CHECK(!packAppearanceGpu(p,0,params));
    p.appearance.strength=.6f;p.appearance.chroma=.3f;p.appearance.persistence=.5f;
    p.appearance.firstScaleMetres=.004f;p.appearance.minScaleMetres=.001f;
    p.appearance.maxOctaves=16;p.grain.seed=0x9abcdeff12345678ULL;
    NEMI_TEST_CHECK(packAppearanceGpu(p,0,params));
    NEMI_TEST_CHECK(params.keys[1]==3&&params.keys[2]==3&&params.detail[3]==1.75f);
    NEMI_TEST_CHECK(params.keys[0]==appearanceSeed(p.grain.seed,0));
    AppearanceGpuParams other;
    NEMI_TEST_CHECK(packAppearanceGpu(p,1,other)&&other.keys[0]!=params.keys[0]);
    NEMI_TEST_CHECK(equivalentAppearance(p,p));
    auto q=p;q.grain.seed++;
    NEMI_TEST_CHECK(!equivalentAppearance(p,q));

    // No collision between authored procedural material and an ordinary
    // material, and no blending of different procedural profile uniforms.
    Model model;Material a,b;
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,a,model,b));
    const auto legacy=gpuMaterialStateHash(model,a);
    a.macro=p;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b));
    NEMI_TEST_CHECK(gpuMaterialStateHash(model,a)!=legacy);
    b.macro=p;
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,a,model,b));
    NEMI_TEST_CHECK(gpuMaterialStateHash(model,a)==gpuMaterialStateHash(model,b));
    b.macro=q;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b));
    NEMI_TEST_CHECK(!equivalentGpuIcbPbrPipelineMaterial(a,a));
    a.macro.appearance.strength=0;b.macro={};
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,a,model,b));
    NEMI_TEST_CHECK(gpuMaterialStateHash(model,a)==legacy);
    a.macro=p;a.macro.appearance.strength=0.f;
    a.macro.appearance.anisotropy=.8f;a.macro.appearance.roughnessVariation=.5f;
    b.macro=a.macro;
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==gpuMaterialStateHash(model,b));
    b.macro.appearance.anisotropy=.2f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    b.macro=a.macro;b.macro.appearance.roughnessVariation=.1f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    b.macro={};
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b));

    a.macro=p;a.macro.appearance.strength=0.f;a.macro.appearance.dielectricIor=1.31f;
    b.macro=a.macro;
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==gpuMaterialStateHash(model,b));
    b.macro.appearance.dielectricIor=1.5f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    b.macro=a.macro;b.macro.appearance.diffuseCoupling=.65f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    a.macro.appearance.dielectricIor=0.f;b.macro={};
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==legacy);

    a.macro=microstructurePreset(MicrostructurePreset::ClearGlassSlab);
    b.macro=a.macro;
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==gpuMaterialStateHash(model,b));
    b.macro.transmission.thicknessMetres=.01f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    a.macro.transmission.strength=0.f;b.macro={};
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==legacy);

    a.macro=p;a.macro.appearance.strength=0.f;
    a.macro.coating={CoatingKind::Rust,.7f,.002f,.01f};b.macro=a.macro;
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==gpuMaterialStateHash(model,b));
    b.macro.coating.coverage=.2f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    b.macro=a.macro;b.macro.coating.thicknessMetres=.001f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    b.macro=a.macro;b.macro.coating.scaleMetres=.02f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    a.macro.coating.coverage=0.f;b.macro={};
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)==legacy);

    // What each program of the model shader has. 1 only the look, 2 grains, 3 heights, 4 both.
    const auto look=[](const ModelTexts& s,int mode){
        NEMI_TEST_CHECK(test::has(s.fragment,"uniform U6 {")==(mode>0)&&test::has(s.metal,"[[buffer(7)]]")==(mode>0));
        NEMI_TEST_CHECK(test::has(s.fragment,"sampler2D tex13;")==(mode>=3)&&test::has(s.metal,"[[texture(13)]]")==(mode>=3));
        NEMI_TEST_CHECK(test::has(s.fragment,"gl_FragDepth = ")==(mode>=2)&&test::has(s.metal,"[[depth(any)]]")==(mode>=2));
        NEMI_TEST_CHECK(test::traces(s,mode));
        for(const auto* text:{&s.fragment,&s.metal}){
            // The surface is finer than the pixel in all of them: its colour, how rough it is, its layer and how it mirrors.
            for(const char* call:{"refine_roughness(","optics_field(","coating_weight(","optics_fresnel(","optics_diffuse("})
                NEMI_TEST_CHECK(test::has(test::body(*text),call)==(mode>0));
            // The rays that meet grains and heights give the colour with them.
            NEMI_TEST_CHECK(test::has(test::body(*text),"refine_albedo(")==(mode==1||mode==3));
        }
        NEMI_TEST_CHECK(test::has(s.fragment,"refine_albedo(")==(mode>0));
    };
    for(int mode=0;mode<=4;++mode){
        ModelVariant v;v.normalMap=true;v.macro.mode=mode;
        look(test::chosen(v),mode);
        NEMI_TEST_CHECK(v.usesMacro()==(mode>0));
    }

#if defined(NEMI_MODEL_GLSLANG)
    glslang::InitializeProcess();
#endif
    for(int quality:{1,2})for(int instances:{1,8})for(int pictures:{0,1,2}){
        ModelVariant v;v.normalMap=true;v.quality=quality;v.instances=instances;v.pictures=pictures;v.macro.mode=1;
        const auto s=test::chosen(v);
        look(s,1);
        NEMI_TEST_CHECK(test::count(s.fragment,"layout(location = ")>=size_t(pictures==2?4:1+pictures));
#if defined(NEMI_MODEL_GLSLANG)
        NEMI_TEST_CHECK(test::compiles(v,pictures!=0,"MACRO"));
#endif
    }
    // A slab reads the colour and the depth behind it. It never changes its own depth.
    for(int quality:{1,2}){
        ModelVariant v;v.normalMap=true;v.quality=quality;v.macro.slab=true;
        const auto s=test::chosen(v,{{"NEMI_HDR","1"}});
        NEMI_TEST_CHECK(test::has(s.fragment,"uniform U6 {")&&test::has(s.metal,"[[buffer(7)]]"));
        NEMI_TEST_CHECK(test::has(s.fragment,"sampler2D tex11;")&&test::has(s.fragment,"sampler2D tex12;"));
        NEMI_TEST_CHECK(test::has(s.fragment," = transmission(")&&test::has(s.metal," = transmission("));
        NEMI_TEST_CHECK(!test::has(s.fragment,"gl_FragDepth")&&!test::has(s.metal,"[[depth(any)]]"));
#if defined(NEMI_MODEL_GLSLANG)
        NEMI_TEST_CHECK(test::compiles(v,true,"MACRO"));
#endif
    }
    // Tiles: they show a part of the picture larger, and tell where it is and what it met.
    for(const auto pass:{TileModelPass::NativeCentre,TileModelPass::Base,TileModelPass::Candidate})
        for(int mode=0;mode<=4;++mode)for(bool mask:{false,true}){
            if((pass==TileModelPass::Base&&mode>=2)||(mask&&mode!=0))continue;
            ModelVariant v;v.normalMap=true;v.mask=mask;v.macro.mode=mode;v.macro.tile=int(pass);
            const auto s=test::chosen(v);
            look(s,mode);
            const bool centre=pass==TileModelPass::NativeCentre;
            NEMI_TEST_CHECK(test::has(s.vertex,"uniform U7 {")&&test::has(s.fragment,"uniform U7 {")&&test::has(s.metal,"[[buffer(8)]]"));
            NEMI_TEST_CHECK(test::has(s.fragment,"layout(location = 1) out")!=centre&&test::has(s.metal,"[[color(1)]]")!=centre);
            NEMI_TEST_CHECK(test::count(s.fragment,"layout(location = 0) out")==1&&test::count(s.metal,"[[color(0)]]")==1);
#if defined(NEMI_MODEL_GLSLANG)
            NEMI_TEST_CHECK(test::compiles(v,true,"MACRO"));
#endif
        }
    // The draws that the GPU makes itself keep their vertices. The backend knows their mode by its line.
    for(int mode=1;mode<=4;++mode){
        ModelVariant v;v.normalMap=true;v.instances=32;v.gpuBuffer=true;v.macro.mode=mode;
        const auto texts=modelTexts(v);
        const auto s=test::chosen(v);
        look(s,mode);
        NEMI_TEST_CHECK(gfx::gpuIcbMacroShaderMode(texts.metal)==mode&&gfx::macroShaderMode(texts.metal)==mode);
        NEMI_TEST_CHECK(test::has(texts.metal,"#define NEMI_MACRO_MDI_HEIGHT 1")==(mode>=3));
        const auto table=test::Conditions::chosen(texts.metal,{{"NEMI_ICB_PBR","1"}});
        NEMI_TEST_CHECK(test::has(table,"[[buffer(7)]]")&&test::has(table,"[[buffer(8)]]"));
        NEMI_TEST_CHECK(test::has(table,"[[id(26)]]")==(mode>=3)&&!test::has(table,"[[texture(13)]]"));
        v.macro.tile=int(TileModelPass::NativeReceiver);
        const auto tile=modelTexts(v);
        NEMI_TEST_CHECK(gfx::gpuIcbMacroShaderMode(tile.metal)==mode);
        NEMI_TEST_CHECK(test::chosen(v).vertex.find("uniform U7 {")==std::string::npos);
    }
    // With the native colour a second picture tells what each pixel met. The projection stays as it is.
    for(const int instances:{1,32})for(int mode=0;mode<=4;++mode){
        ModelVariant v;v.normalMap=true;v.instances=instances;v.macro.mode=mode;v.macro.tile=int(TileModelPass::NativeReceiver);
        const auto s=test::chosen(v);
        look(s,mode);
        NEMI_TEST_CHECK(!test::has(s.vertex,"uniform U7 {")&&!test::has(s.fragment,"uniform U7 {")&&!test::has(s.metal,"[[buffer(8)]]"));
        NEMI_TEST_CHECK(test::has(s.fragment,"layout(location = 1) out")&&test::has(s.metal,"[[color(1)]]"));
        NEMI_TEST_CHECK(test::has(s.fragment," = receiver(")&&test::has(s.metal,"receiver("));
        const auto metal=modelTexts(v).metal;
        NEMI_TEST_CHECK(test::has(metal,"#define NEMI_MACRO_NATIVE_RECEIVER_ICB 1")&&test::has(metal,"#define NEMI_MACRO_MDI_HEIGHT 1")==(mode>=3));
#if defined(NEMI_MODEL_GLSLANG)
        NEMI_TEST_CHECK(test::compiles(v,true,"MACRO"));
#endif
    }
    // The surfaces of lit.fdg in tiles of MACRO: the same projection and depth.
    for(const char* tile:{"#define NEMI_TILE 1\n","#define NEMI_TILE 1\n#define NEMI_TILE_NATIVE 1\n"}){
        const std::string vertex=std::string(tile)+lit::whole::kVertex,fragment=std::string(tile)+lit::whole::kFragment;
        for(const std::string text:{lit::whole::kVertex,lit::whole::kFragment,lit::whole::kMetal})
            NEMI_TEST_CHECK(text.find("#if defined(NEMI_TILE)")!=std::string::npos&&text.find("depth(any)")==std::string::npos&&text.find("gl_FragDepth")==std::string::npos);
#if defined(NEMI_MODEL_GLSLANG)
        NEMI_TEST_CHECK(test::compiles(ModelTexts{vertex,fragment,{}},true,"MACRO tile of a plain surface"));
#endif
    }
#if defined(NEMI_MODEL_GLSLANG)
    glslang::FinalizeProcess();
    std::puts("MACRO appearance GLSL ES/GL33/Vulkan shader compile fixtures completed");
#else
    std::puts("MACRO appearance shader source/ABI checks only; no GLSL compiler linked");
#endif
    return 0;
}
