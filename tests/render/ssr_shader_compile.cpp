// Screen-space reflection shaders compile for GLSL ES 3.00, GLSL 3.30 core and Vulkan SPIR-V
// (vendored glslang, CPU only, no GPU or driver): the lit shader (water SSR), the PBR model shader
// (NEMI_MODEL_SSR, several permutations) and the PRISMA screenSpaceReflections pass. It proves
// only that the sources compile on those front ends; MSL is compiled on macOS by the Metal tests and
// pixel behaviour is checked by captures.
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "ModelVariants.h"
#include "engine/render/shaders/generated/lit.h"
#include "engine/render/shaders/generated/prisma_composite.h"
#include "engine/render/shaders/generated/prisma_motion.h"
#include "engine/render/shaders/generated/object_cover.h"
#include "engine/render/shaders/generated/object_motion.h"
#include "engine/render/shaders/generated/prisma_rays.h"
#include "engine/render/shaders/generated/probe_filter.h"
#include <glslang/Public/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>
#include <cstdio>
#include <string>

using namespace nemi;

namespace {
int failures = 0;

// GL backend source: GfxGL.cpp compileStart (version line + precision) + colorShaderPrefix + body.
bool parseGl(const std::string& body, EShLanguage stage, bool es, bool hdr, std::string& log) {
    const std::string src = (es ? std::string("#version 300 es\nprecision highp float;\nprecision highp int;\n")
                                : std::string("#version 330 core\n")) + gfx::colorShaderPrefix(false, hdr) + body;
    glslang::TShader shader(stage);
    const char* text = src.c_str();
    shader.setStrings(&text, 1);
    shader.setEnvInput(glslang::EShSourceGlsl, stage, glslang::EShClientNone, 0);
    const bool ok = shader.parse(GetDefaultResources(), es ? 300 : 330, false, EShMsgDefault);
    if (!ok) log = shader.getInfoLog();
    return ok;
}

void check(const std::string& label, const std::string& vs, const std::string& fs) {
    for (bool hdr : {false, true}) {
        for (bool es : {true, false}) {
            std::string log;
            const bool ok = parseGl(vs, EShLangVertex, es, hdr, log) && parseGl(fs, EShLangFragment, es, hdr, log);
            std::printf("%s %s [%s %s]\n", ok ? "PASS" : "FAIL", label.c_str(), es ? "GLSL ES 3.00" : "GLSL 3.30", hdr ? "HDR" : "LDR");
            if (!ok) { std::printf("%s\n", log.c_str()); ++failures; }
        }
        gfx::vk::SpirvProgram program;
        const bool ok = gfx::vk::compileProgram(vs, fs, hdr, program);
        std::printf("%s %s [Vulkan SPIR-V %s]\n", ok ? "PASS" : "FAIL", label.c_str(), hdr ? "HDR" : "LDR");
        if (!ok) { std::printf("%s\n", program.error.c_str()); ++failures; }
    }
}

void require(bool condition, const char* what) {
    if (!condition) { std::printf("FAIL %s\n", what); ++failures; }
}
} // namespace

int main() {
    glslang::InitializeProcess();
    using namespace nemi::render;
    const std::string lit = lit::whole::kFragment;
    // The forward ray follows the authored step count (no fixed 24-step cap) and never returns black
    // on a miss (hit = 0 keeps the caller's environment); models pass their roughness.
    require(lit.find("< 64)") != std::string::npos, "SSR march allows 64 screen steps");
    require(lit.find("stepLen *= growth") == std::string::npos, "no geometric world steps (slices)");
    require(lit.find(" = reflected(") != std::string::npos, "water keeps its reflections of the screen");
    // Models trace along a softened normal and pass the widened roughness (GLSL and MSL in step).
    ModelVariant ordinary;
    ordinary.normalMap = true;
    const auto model = test::chosen(ordinary, {{"NEMI_HDR", "1"}});
    require(test::has(test::terms(model.fragment), "=reflectedframe,tex11,tex12,") && test::has(model.fragment, ", eye_1, wide_"), "GLSL model SSR passes roughness");
    require(test::has(model.metal, "= reflected(frame, colours, colours_sampler, depths, depths_sampler, place + n * 0.02f, even, eye, wide, false)"),
            "MSL model SSR passes roughness");
    // Firefly suppression and stable jitter: 2x2 colour footprint, limited cone taps, soft hit confidence, no per-frame
    // white-noise jitter in the forward path; the same in MSL and the PRISMA pass.
    const std::string msl = lit::whole::kMetal, prismaSsr = prisma_rays::reflections::kMetal;
    require(lit.find("soft_colour(") != std::string::npos && msl.find("soft_colour(") != std::string::npos,
            "forward SSR reads a 2x2 footprint (GLSL + MSL)");
    require(lit.find("(0.85 * frame_1.screen_rays.y)") != std::string::npos &&
            msl.find("smoothstep(thick - 0.85f * frame.screen_rays.y, thick, gap)") != std::string::npos &&
            prismaSsr.find("smoothstep(thick - 0.85f * u.p0.z, thick, gap)") != std::string::npos,
            "SSR: a ray passing behind a thin object fades over the authored thickness (GLSL, MSL, PRISMA)");
    require(lit.find("smoothstep(least_1, ((4.0 * least_1) + 0.03), over_1)") != std::string::npos &&
            msl.find("smoothstep(least, 4.0f * least + 0.03f, over)") != std::string::npos, "forward SSR fades uncertain hits (GLSL + MSL)");
    require(lit.find("(fract(frame_1.screen_rays.z) * 64.0)") != std::string::npos &&
            msl.find("fract(frame.screen_rays.z) * 64.0f;") != std::string::npos,
            "forward SSR jitter seed comes only from the renderer (static without temporal resolve)");
    require(prismaSsr.find("limited(") != std::string::npos && prismaSsr.find("hit_conf") != std::string::npos &&
            prismaSsr.find("hash") == std::string::npos, "PRISMA SSR: tap limit, hit confidence, no white-noise jitter");
    check("lit (water SSR)", lit::whole::kVertex, lit);
    using Change = void (*)(ModelVariant&);
    const auto checkModel = [](const std::string& label, const ModelVariant& v) {
        const auto texts = modelTexts(v, false);
        check(label, texts.vertex, texts.fragment);
    };
    const std::pair<const char*, Change> variants[] = {
        {"plain", [](ModelVariant&) {}},
        {"normal map", [](ModelVariant& v) { v.normalMap = true; }},
        {"normal map, environment", [](ModelVariant& v) { v.normalMap = v.environment = true; }},
        {"16 instances, middle quality", [](ModelVariant& v) { v.instances = 16; v.quality = 1; }},
        {"low quality", [](ModelVariant& v) { v.quality = 0; }},
    };
    for (const auto& [name, change] : variants) {
        ModelVariant v;
        change(v);
        checkModel(std::string("model SSR, ") + name, v);
    }
    // Local reflection probes (ReflectionProbes.h): the atlas at the first free slot of the
    // permutation, the U1 tail, with and without environment / dynamic GI / lightmap / skinning.
    struct ProbeVariant { const char* name; int slot; Change change; };
    const ProbeVariant probeVariants[] = {
        {"plain", 13, [](ModelVariant&) {}},
        {"normal map", 13, [](ModelVariant& v) { v.normalMap = true; }},
        {"normal map, environment", 14, [](ModelVariant& v) { v.normalMap = v.environment = true; }},
        {"16 instances, middle quality", 13, [](ModelVariant& v) { v.instances = 16; v.quality = 1; }},
        {"light from everywhere", 14, [](ModelVariant& v) { v.boxes = true; v.boxesSlot = 13; }},
        {"light map", 13, [](ModelVariant& v) { v.lightmap = true; }},
        {"probes", 13, [](ModelVariant& v) { v.probes = true; }},
        {"skinned, normal map", 13, [](ModelVariant& v) { v.skinned = v.normalMap = true; }},
    };
    for (const auto& probe : probeVariants) {
        ModelVariant v;
        probe.change(v);
        require(!test::has(test::chosen(v).fragment, "Rooms rooms;"), "GLSL probes only when asked for");
        v.roomsSlot = probe.slot;
        const auto text = test::chosen(v).fragment;
        require(test::has(text, "Rooms rooms;") && test::has(text, "sampler2D tex" + std::to_string(probe.slot) + ";"), "GLSL probes in their slot");
        checkModel("model probes slot " + std::to_string(probe.slot) + ", " + probe.name, v);
    }
    // Probe prefilter (six faces -> one atlas tile), fragment shader on every backend.
    check("reflection probe prefilter", probe_filter::kVertex, probe_filter::kFragment);
    check("PRISMA screenSpaceReflections", prisma_rays::reflections::kVertex, prisma_rays::reflections::kFragment);
    // PRISMA temporal resolve: jitter-aware history confidence.
    check("PRISMA temporalResolve", prisma_motion::temporal::kVertex, prisma_motion::temporal::kFragment);
    // Velocity and reactive coverage of moving models.
    check("motion rigid", object_motion::rigid::kVertex, object_motion::rigid::kFragment);
    check("motion group", object_motion::group::kVertex, object_motion::group::kFragment);
    check("motion posed", object_motion::posed::kVertex, object_motion::posed::kFragment);
    check("motion clip", object_motion::clip::kVertex, object_motion::clip::kFragment);
    check("motion masked", object_motion::masked::kVertex, object_motion::masked::kFragment);
    check("cover plain", object_cover::plain::kVertex, object_cover::plain::kFragment);
    check("cover cutout", object_cover::cutout::kVertex, object_cover::cutout::kFragment);
    check("cover posed", object_cover::posed::kVertex, object_cover::posed::kFragment);
    check("cover clip", object_cover::clip::kVertex, object_cover::clip::kFragment);
    // PRISMA composite: every switch alone, all of them together, and a shader graph in its place.
    std::string all;
    const auto composite = [](std::string text, const std::string& graph) {
        const std::string place = "/*graph_over*/";
        text.replace(text.find(place), place.size(), graph);
        return text;
    };
    for (const char* name : {"PF_CA", "PF_SHARPEN", "PF_TILT", "PF_BLOOM", "PF_SHAFTS", "PF_GRADE", "PF_LUT", "PF_POSTERIZE", "PF_VIGNETTE",
                             "PF_GRAIN", "PF_FADE", "PF_LETTERBOX", "PF_PIXELATE", "PF_UNDERWATER", "PF_LENS_WATER", "PF_WATERLINE",
                             "PF_DISTORT", "PF_HAZE", "PF_SHOCK", "PF_FLARE", "PF_STREAKS", "PF_HALATION", "PF_AUTO_EXPOSURE"}) {
        const std::string define = std::string("#define ") + name + " 1\n";
        all += define;
        check(std::string("PRISMA composite ") + name, prisma_composite::kVertex, define + composite(prisma_composite::kFragment, "return sg_input;"));
    }
    all += "#define PF_DIRT_TEX 1\n#define PF_UNDERWATER_DEPTH 1\n#define PF_GRAPH 1\n";
    check("PRISMA composite, everything", prisma_composite::kVertex,
          all + composite(prisma_composite::kFragment, "return sg_input * texture(sg_first, sg_uv);"));
    glslang::FinalizeProcess();
    std::printf("ssr_shader_compile: %s\n", failures ? "FAIL" : "PASS");
    return failures ? 1 : 0;
}
