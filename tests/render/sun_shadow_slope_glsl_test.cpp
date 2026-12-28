// Sun shadow receiver-plane slope bound (Shaders.h shadowAtSurface, GLSL and MSL twins).
// A receiver almost parallel to the sun (a wall under a near-vertical sun) has an unbounded light-space depth
// gradient; extrapolating it across the PCSS disk lifted taps above real casters and leaked the sun under a
// closed roof (museum dark room, triangular bright bands on the walls). Checks that both twins bound the
// gradient and that the model fragment shader still compiles as GL 3.3, GLSL ES 3.00 and 4.50 with it.
// The MSL twin needs the Metal compiler (Mac); here it is checked only for the same bound.
// Far sun cascade (Renderer3D::setSunShadowCascade): the model and lit-mesh fragments of both twins read
// texture 24 through shadowCascadeAt, and the model FS still compiles with the Vulkan define that enables it.
#include "engine/render/shaders/generated/lit.h"
#include "glslang/Public/ShaderLang.h"
#include "glslang/Public/ResourceLimits.h"
#include "engine/gfx/ColorSpace.h"
#include "engine/render/ModelShaders.h"
#include "engine/view/game/GameTerrainProgram.h"
#include "engine/render/Shaders.h"
#include "engine/render/SunShadowSamplingShaders.h"
#include "engine/render/SunShadowFeedbackShaders.h"
#include <cstdio>
#include <string>
static bool compile(const char* label, const std::string& src, int version, EProfile profile) {
    glslang::TShader sh(EShLangFragment);
    const char* s = src.c_str();
    sh.setStrings(&s, 1);
    const bool ok = sh.parse(GetDefaultResources(), version, profile, false, true, EShMsgDefault);
    std::printf("%s: %s\n%s", label, ok ? "OK" : "FAILED", ok ? "" : sh.getInfoLog());
    return ok;
}
static bool bounded(const char* label, const std::string& src, const char* clamp) {
    const auto at = src.find("gradient = abs(det)");
    const auto bound = src.find(clamp, at == std::string::npos ? 0 : at);
    const auto use = src.find("dot(gradient", at == std::string::npos ? 0 : at);
    const bool ok = at != std::string::npos && bound != std::string::npos && use != std::string::npos && bound < use;
    std::printf("%s slope bound before first use: %s\n", label, ok ? "OK" : "FAILED");
    return ok;
}
static bool linkModelES(int instances, bool opaque, int quality) {
    using namespace nemi::render::shaders;
    const std::string kLitFS = nemi::render::lit::whole::kFragment, kLitMSL = nemi::render::lit::whole::kMetal;
    const std::string prefix = "#version 300 es\nprecision highp float;\nprecision highp int;\n" +
        nemi::gfx::colorShaderPrefix(false, false) + "#define NEMI_INST " + std::to_string(instances) +
        "\n#define NEMI_Q " + std::to_string(quality) + "\n" + (opaque ? "#define NEMI_OPAQUE_UNLIT 1\n" : "");
    const std::string guard = std::string(opaque && instances == 1 ? "\n#ifndef" : "\n#ifdef") +
        " NEMI_DRAW_UNIFORMS\n#error wrong model parameter path\n#endif\n";
    glslang::TShader vs(EShLangVertex), fs(EShLangFragment);
    glslang::TProgram program;
    auto add = [&](glslang::TShader& shader, const char* source) {
        const std::string text = prefix + source + guard;
        const char* s = text.c_str();
        shader.setStrings(&s, 1);
        if (!shader.parse(GetDefaultResources(), 300, EEsProfile, false, true, EShMsgDefault)) {
            std::puts(shader.getInfoLog());
            return false;
        }
        program.addShader(&shader);
        return true;
    };
    const bool ok = add(vs, kModelVS) && add(fs, kModelFS) && program.link(EShMsgDefault);
    std::printf("GLES model link instances=%d opaqueUnlit=%d quality=%d %s\n%s",
                instances, opaque, quality, ok ? "OK" : "FAILED", ok ? "" : program.getInfoLog());
    return ok;
}

int main() {
    using namespace nemi::render::shaders;
    const std::string kLitFS = nemi::render::lit::whole::kFragment, kLitMSL = nemi::render::lit::whole::kMetal;
    bool ok = bounded("GLSL", NEMI_GLSL_SHADOW, "if (slope > slopeLimit) gradient *= slopeLimit / slope;");
    ok = bounded("MSL", NEMI_MSL_SHADOW, "if (slope > slopeLimit) gradient *= slopeLimit / slope;") && ok;
    // Both backends must evaluate material graphs and auxiliary outputs before
    // bypassing lighting, then finish emission, fog and alpha for both branches.
    auto unlit = [](const std::string& src, const std::string& uv) {
        const auto graph = src.find("// SG_SURFACE");
        const auto capture = src.find("#if defined(LUMAWEAVE_MATERIAL)", graph);
        const auto branch = src.find("if (" + uv + ".y > 0.5 && " + uv + ".y < 1.5) {", capture);
        const auto fixed = src.find("col = ", branch);
        const auto lit = src.find("} else {", fixed);
        const auto sun = src.find("float ndl =", capture);
        const auto finish = src.find("col += emis", capture);
        return graph < capture && capture < branch && branch < fixed && fixed < lit &&
               lit < sun && sun < finish && finish < src.find("rtsToneScene(col", finish) &&
               src.find("rtsToneScene(col", finish) != std::string::npos;
    };
    const bool bypass = unlit(kModelFS, "m_uv1") && unlit(kModelMSL, "m.uv1");
    std::printf("Unlit bypass and shared finish: %s\n", bypass ? "OK" : "FAILED");
    ok = bypass && ok;
    glslang::InitializeProcess();
    const std::string defs = "#define NEMI_INST 28\n#define NEMI_Q 2\n";
    ok = compile("model FS GLSL 330 core", "#version 330 core\n" + nemi::gfx::colorShaderPrefix(false, false) + defs + kModelFS,
                 330, ECoreProfile) && ok;
    ok = compile("model FS GLSL ES 300", "#version 300 es\nprecision highp float;\nprecision highp int;\n" +
                 nemi::gfx::colorShaderPrefix(false, false) + defs + kModelFS, 300, EEsProfile) && ok;
    ok = compile("model FS GLSL 450", "#version 450\n" + nemi::gfx::colorShaderPrefix(false, false) + defs + kModelFS,
                 450, ECoreProfile) && ok;
    ok = compile("model FS GLSL 450 Vulkan (far cascade)", "#version 450\n#define NEMI_VULKAN 1\n" +
                 nemi::gfx::colorShaderPrefix(false, false) + defs + kModelFS, 450, ECoreProfile) && ok;
    for(bool model:{false,true})for(bool split:{false,true}){
        std::string v=kModelVS,g=kModelFS,m=kModelMSL;
        const bool injected=!model||nemi::render::sun_vsm_sampling_shader::injectReceiverVariant(v,g,m,split);
        if(!model)g=std::string("#define NEMI_SUN_PAGES 1\n")+(split?"#define NEMI_SUN_PAGES_SPLIT 1\n":"")+kLitFS;
        ok=injected&&ok;
        if(injected)ok=compile(split?(model?"split VSM model GLSL 450 Vulkan":"split VSM lit GLSL 450 Vulkan"):
            (model?"VSM model GLSL 450 Vulkan":"VSM lit GLSL 450 Vulkan"),
            "#version 450\n#define NEMI_VULKAN 1\n"+nemi::gfx::colorShaderPrefix(false,false)+defs+g,
            450,ECoreProfile)&&ok;
    }
    ok=compile("VSM decimated feedback GLSL 450 Vulkan",
        "#version 450\n#define NEMI_VULKAN 1\n"+nemi::render::sun_vsm_feedback_shader::glsl(),
        450,ECoreProfile)&&ok;
    auto has = [&](const char* label, const std::string& src, const char* what) {
        const bool found = src.find(what) != std::string::npos;
        std::printf("%s: %s\n", label, found ? "OK" : "FAILED");
        ok = found && ok;
    };
    has("GLSL model uses the far cascade", kModelFS, "shadowCascadeAt(v_wpos, shadowNormal, m_emissive.w, false, thin > 0.0)");
    has("MSL model uses the far cascade", kModelMSL, "shadowCascadeAt(f, in.wpos, shadowNormal, in.pos.xy, tex0, s0, m.emissive.w, tex24, false, thin > 0.0f)");
    has("MSL model binds texture 24", kModelMSL, "depth2d<float> tex24 [[texture(24)]]");
    has("MSL ICB model encodes texture 24", kModelMSL, "depth2d<float> tex24 [[id(48)]]");
    has("GLSL lit uses the far cascade", kLitFS, "whole_sun_light(frame_1, tex0, tex24, ");
    has("MSL lit binds texture 24", kLitMSL, "texture2d<float> far_sun_map [[texture(24)]]");
    has("GLSL far cascade is Vulkan-only", NEMI_GLSL_SHADOW, "#ifdef NEMI_VULKAN\nuniform highp sampler2D tex24;");
    ok = compile("mobile low quality alpha mask", "#version 300 es\nprecision highp float;\nprecision highp int;\n" +
                 nemi::gfx::colorShaderPrefix(false, false) +
                 "#define NEMI_INST 28\n#define NEMI_Q 0\n#define ALPHAMASK 1\n" + kModelFS, 300, EEsProfile) && ok;
    for (int q : {0, 1, 2}) {
        ok = linkModelES(1, true, q) && ok;
        ok = linkModelES(1, false, q) && ok;
        ok = linkModelES(28, false, q) && ok;
        const std::string plain = "#define NEMI_INST 1\n#define NEMI_OPAQUE_UNLIT 1\n#define NEMI_Q " +
                                  std::to_string(q) + "\n" + kModelFS;
        ok = compile("opaque Unlit ES 300", "#version 300 es\nprecision highp float;\nprecision highp int;\n" +
                     nemi::gfx::colorShaderPrefix(false, false) + plain, 300, EEsProfile) && ok;
        ok = compile("opaque Unlit 450 HDR", "#version 450\n" +
                     nemi::gfx::colorShaderPrefix(false, true) + plain, 450, ECoreProfile) && ok;
    }
    for (bool hardware : {false, true}) {
        const std::string es = std::string("#version 300 es\nprecision highp float;\nprecision highp int;\n") +
            nemi::gfx::colorShaderPrefix(false, false) +
            (hardware ? "#define NEMI_HW_SHADOW 1\n" : "") +
            "#define NEMI_MOBILE_SINGLE_COMPARE 1\n";
        ok = compile("single compare model", es + defs + kModelFS, 300, EEsProfile) && ok;
        ok = compile("single compare lit", es + kLitFS, 300, EEsProfile) && ok;
        ok = compile("single compare NEREID wave LOD", es +
                     "#define NEMI_NEREID_WAVE_LOD 1\n" + kLitFS, 300, EEsProfile) && ok;
        ok = compile("single compare NEREID optics LOD", es +
                     "#define NEMI_NEREID_OPTICS_LOD 1\n" + kLitFS, 300, EEsProfile) && ok;
        ok = compile("single compare NEREID combined LOD", es +
                     "#define NEMI_NEREID_WAVE_LOD 1\n#define NEMI_NEREID_OPTICS_LOD 1\n" + kLitFS, 300, EEsProfile) && ok;
        ok = compile("single compare NEREID transmission", es +
                     "#define NEMI_NEREID_SHOW_TRANSMISSION 1\n" + kLitFS, 300, EEsProfile) && ok;
        ok = compile("single compare terrain", es + nemi::game::terrainProgram({.singleCompare = true}).fragment, 300, EEsProfile) && ok;
    }
    glslang::FinalizeProcess();
    return ok ? 0 : 1;
}
