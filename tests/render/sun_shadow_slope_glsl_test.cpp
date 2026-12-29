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
#include "ModelVariants.h"
#include "engine/view/game/GameTerrainProgram.h"
#include "engine/render/Shaders.h"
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
static nemi::render::ModelVariant model(int instances, int quality, bool opaque = false) {
    nemi::render::ModelVariant v;
    v.instances = instances;
    v.quality = quality;
    v.opaqueUnlit = opaque;
    return v;
}
static bool linkModelES(int instances, bool opaque, int quality) {
    const std::string prefix = "#version 300 es\nprecision highp float;\nprecision highp int;\n" +
        nemi::gfx::colorShaderPrefix(false, false);
    const auto texts = nemi::render::modelTexts(model(instances, quality, opaque), false);
    glslang::TShader vs(EShLangVertex), fs(EShLangFragment);
    glslang::TProgram program;
    auto add = [&](glslang::TShader& shader, const std::string& source) {
        const std::string text = prefix + source;
        const char* s = text.c_str();
        shader.setStrings(&s, 1);
        if (!shader.parse(GetDefaultResources(), 300, EEsProfile, false, true, EShMsgDefault)) {
            std::puts(shader.getInfoLog());
            return false;
        }
        program.addShader(&shader);
        return true;
    };
    const bool ok = add(vs, texts.vertex) && add(fs, texts.fragment) && program.link(EShMsgDefault);
    std::printf("GLES model link instances=%d opaqueUnlit=%d quality=%d %s\n%s",
                instances, opaque, quality, ok ? "OK" : "FAILED", ok ? "" : program.getInfoLog());
    return ok;
}

int main() {
    const std::string kLitFS = nemi::render::lit::whole::kFragment, kLitMSL = nemi::render::lit::whole::kMetal;
    bool ok = bounded("GLSL", NEMI_GLSL_SHADOW, "if (slope > slopeLimit) gradient *= slopeLimit / slope;");
    ok = bounded("MSL", NEMI_MSL_SHADOW, "if (slope > slopeLimit) gradient *= slopeLimit / slope;") && ok;
    // The model shader has the same bound, before the first use of the slope.
    const auto normal = nemi::test::chosen(model(28, 2));
    for (const std::string& text : {normal.fragment, normal.metal}) {
        const std::string terms = nemi::test::terms(text);
        const auto use = terms.find("dotat.slope,");
        const auto bound = terms.find("ifsteep>steepest{");
        const bool found = bound < use && use != std::string::npos;
        std::printf("model slope bound before first use: %s\n", found ? "OK" : "FAILED");
        ok = found && ok;
    }
    // Both backends must evaluate material graphs and auxiliary outputs before bypassing lighting, then finish emission, fog and alpha for both
    // branches.
    auto material = model(1, 2);
    const auto graph = nemi::render::graph::compile(nemi::Json::parse(
        R"({"version":1,"domain":"material","nodes":[{"id":"c","op":"constant","value":[0.125,0.375,0.625,1]}],"outputs":{"color":"c"}})"), "material");
    material.graph = &graph;
    material.capture = nemi::render::ModelVariant::Capture::Material;
    const auto unlit = [](const std::string& text) {
        size_t at = 0;
        for (const char* part : {"painted", "if (is_flat", "} else {", " facing", "night_glow_buf0", " = tone("}) {
            const auto found = text.find(part, at);
            if (found == std::string::npos) { std::printf("no %s\n", part); return false; }
            at = found;
        }
        return true;
    };
    const auto shown = nemi::test::chosen([&] { auto v = material; v.capture = nemi::render::ModelVariant::Capture::None; return v; }());
    const bool bypass = unlit(nemi::test::body(shown.fragment)) && unlit(nemi::test::body(shown.metal));
    std::printf("Unlit bypass and shared finish: %s\n", bypass ? "OK" : "FAILED");
    ok = bypass && ok;
    const auto captured = nemi::test::chosen(material);
    for (const std::string& text : {nemi::test::body(captured.fragment), nemi::test::body(captured.metal)}) {
        const auto painted = text.find("painted"), given = text.find(".shown = "), out = text.find("return"), light = text.find(" facing");
        const bool early = painted < given && given < out && out < light && light != std::string::npos;
        std::printf("Picture of the material without its light: %s\n", early ? "OK" : "FAILED");
        ok = early && ok;
    }
    glslang::InitializeProcess();
    const std::string modelFS = nemi::render::modelTexts(model(28, 2), false).fragment;
    ok = compile("model FS GLSL 330 core", "#version 330 core\n" + nemi::gfx::colorShaderPrefix(false, false) + modelFS,
                 330, ECoreProfile) && ok;
    ok = compile("model FS GLSL ES 300", "#version 300 es\nprecision highp float;\nprecision highp int;\n" +
                 nemi::gfx::colorShaderPrefix(false, false) + modelFS, 300, EEsProfile) && ok;
    ok = compile("model FS GLSL 450", "#version 450\n" + nemi::gfx::colorShaderPrefix(false, false) + modelFS,
                 450, ECoreProfile) && ok;
    ok = compile("model FS GLSL 450 Vulkan (far cascade)", "#version 450\n#define NEMI_VULKAN 1\n" +
                 nemi::gfx::colorShaderPrefix(false, false) + modelFS, 450, ECoreProfile) && ok;
    for (bool isModel : {false, true}) for (bool split : {false, true}) {
        auto v = model(28, 2);
        v.sunPages = true;
        v.sunPagesSplit = split;
        const std::string text = isModel ? nemi::render::modelTexts(v, false).fragment
                                         : std::string("#define NEMI_SUN_PAGES 1\n") + (split ? "#define NEMI_SUN_PAGES_SPLIT 1\n" : "") + kLitFS;
        ok = compile(split ? (isModel ? "split VSM model GLSL 450 Vulkan" : "split VSM lit GLSL 450 Vulkan")
                           : (isModel ? "VSM model GLSL 450 Vulkan" : "VSM lit GLSL 450 Vulkan"),
                     "#version 450\n#define NEMI_VULKAN 1\n" + nemi::gfx::colorShaderPrefix(false, false) + text, 450, ECoreProfile) && ok;
    }
    ok=compile("VSM decimated feedback GLSL 450 Vulkan",
        "#version 450\n#define NEMI_VULKAN 1\n"+nemi::render::sun_vsm_feedback_shader::glsl(),
        450,ECoreProfile)&&ok;
    auto has = [&](const char* label, const std::string& src, const char* what) {
        const bool found = src.find(what) != std::string::npos;
        std::printf("%s: %s\n", label, found ? "OK" : "FAILED");
        ok = found && ok;
    };
    const auto native = nemi::test::chosen(model(28, 2), {{"NEMI_VULKAN", "1"}});
    has("GLSL model uses the far cascade", native.fragment, " = whole_sun_light(frame_1, tex0, tex24, ");
    has("MSL model uses the far cascade", normal.metal, " = whole_sun_light(frame, ");
    has("MSL model binds texture 24", normal.metal, "[[texture(24)]]");
    has("MSL ICB model encodes texture 24", nemi::test::Conditions::chosen(nemi::render::modelTexts(model(28, 2)).metal, {{"NEMI_ICB_PBR", "1"}, {"__METAL_VERSION__", "310"}}), "[[id(48)]]");
    ok = !nemi::test::has(normal.fragment, "tex24") && ok; // Vulkan only
    has("GLSL lit uses the far cascade", kLitFS, "whole_sun_light(frame_1, tex0, tex24, ");
    has("MSL lit binds texture 24", kLitMSL, "texture2d<float> far_sun_map [[texture(24)]]");
    has("GLSL far cascade is Vulkan-only", NEMI_GLSL_SHADOW, "#ifdef NEMI_VULKAN\nuniform highp sampler2D tex24;");
    auto cut = model(28, 0);
    cut.mask = true;
    ok = compile("mobile low quality alpha mask", "#version 300 es\nprecision highp float;\nprecision highp int;\n" +
                 nemi::gfx::colorShaderPrefix(false, false) +
                 nemi::render::modelTexts(cut, false).fragment, 300, EEsProfile) && ok;
    for (int q : {0, 1, 2}) {
        ok = linkModelES(1, true, q) && ok;
        ok = linkModelES(1, false, q) && ok;
        ok = linkModelES(28, false, q) && ok;
        const std::string plain = nemi::render::modelTexts(model(1, q, true), false).fragment;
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
        ok = compile("single compare model", es + modelFS, 300, EEsProfile) && ok;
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
