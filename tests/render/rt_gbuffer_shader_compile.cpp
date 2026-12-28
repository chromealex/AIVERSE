// rt/materials stages 2-3, CPU only (vendored glslang, no GPU/driver):
//  * the variants of the model shader that write the surface G-buffer (SurfaceGBuffer.h) for
//    GLSL ES 3.00, GLSL 3.30 and Vulkan SPIR-V, HDR and LDR;
//  * PRISMA screenSpaceReflections with the G-buffer (and the unchanged depth-normal pass);
//  * the RT hit shading include (RtHitShading.h) in a fragment harness and as a Vulkan compute shader
//    reading the bindless texture table (descriptor indexing, nonuniformEXT);
//  * the same outputs in MSL (MSL itself is compiled on the Mac: "check on Mac");
//  * a model variant without a request has no G-buffer output.
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "engine/render/RtHitShading.h"
#include "engine/render/SurfaceGBuffer.h"
#include "engine/render/shaders/generated/prisma_rays.h"
#include "ModelVariants.h"
#include <glslang/Public/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

using namespace nemi;

namespace {
int failures = 0;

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

void check(const std::string& label, const std::string& vs, const std::string& fs, bool ldr = true) {
    for (bool hdr : {false, true}) {
        if (!hdr && !ldr) continue;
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
    std::printf("%s %s\n", condition ? "PASS" : "FAIL", what);
    if (!condition) ++failures;
}

// PRISMA fullscreen wrapper of Prisma.cpp buildProgram (ExtraU block, tex0..texN).
std::string prismaFs(const std::string& helpers, const std::string& body, int textures) {
    const char* fields[] = {"px", "p0", "p1", "p2", "p3", "vp0", "vp1", "vp2", "vp3", "ivp0", "ivp1", "ivp2", "ivp3", "cam"};
    std::string fs = "layout(std140) uniform U0 {";
    for (const char* f : fields) fs += std::string(" vec4 ") + f + ";";
    fs += " };\n";
    for (int t = 0; t < textures; ++t) fs += "uniform sampler2D tex" + std::to_string(t) + ";\n";
    fs += "in vec2 v_screen;\nout vec4 o_color;\n"
          "#define TUV(p) (px.z > 0.5 ? vec2((p).x, 1.0 - (p).y) : (p))\n"
          "#define RETURN(c) { o_color = (c); return; }\n#define PF_FN\n";
    for (int t = 0; t < textures; ++t) fs += "#define TEX" + std::to_string(t) + "(p) texture(tex" + std::to_string(t) + ", p)\n";
    fs += helpers + "void main() {\n    vec2 s = v_screen;\n" + body + "}\n";
    return fs;
}
} // namespace

int main() {
    glslang::InitializeProcess();
    using namespace nemi::render;

    // ---- Without a request the colour is the only output, in both languages, and quality 1 and 2 read the picture of the room.
    {
        ModelVariant v;
        v.normalMap = v.environment = true;
        const auto text = test::chosen(v, {{"NEMI_HDR", "1"}});
        require(!test::has(text.fragment, "layout(location = 1) out") && !test::has(text.metal, "[[color(1)]]") && !test::has(text.fragment, ".surface = ") &&
                !test::has(text.metal, "drawn.surface = "), "a model variant without a request has no G-buffer code");
    }

    // ---- Oct encoding round trip (C++ reference = shader math).
    {
        float worst = 0;
        for (int i = 0; i < 2000; ++i) {
            const float z = -1.0f + 2.0f * float(i) / 1999.0f, a = float(i) * 2.399963f, r = std::sqrt(std::max(0.0f, 1.0f - z * z));
            const float n[3] = {r * std::cos(a), r * std::sin(a), z};
            float d[3];
            gbuffer::octDecode(gbuffer::octEncode(n[0], n[1], n[2]), d[0], d[1], d[2]);
            worst = std::max(worst, 1.0f - (n[0] * d[0] + n[1] * d[1] + n[2] * d[2]));
        }
        require(worst < 1e-5f, "octahedral normal round trip (2000 directions)");
    }

    // ---- Model MRT permutations.
    using Change = void (*)(ModelVariant&);
    const std::pair<const char*, Change> variants[] = {
        {"plain", [](ModelVariant&) {}},
        {"normal map", [](ModelVariant& v) { v.normalMap = true; }},
        {"normal map, alpha mask", [](ModelVariant& v) { v.normalMap = v.mask = true; }},
        {"normal map, environment", [](ModelVariant& v) { v.normalMap = v.environment = true; }},
        {"skinned", [](ModelVariant& v) { v.instances = 16; v.skinned = true; v.quality = 1; }},
        {"material palette", [](ModelVariant& v) { v.materialPalette = true; v.quality = 1; }},
        {"light from everywhere", [](ModelVariant& v) { v.boxes = true; v.boxesSlot = 13; }},
        {"low quality", [](ModelVariant& v) { v.quality = 0; }},
        // museum/probes: box reflection probes, with and without the HDR environment.
        {"room probes", [](ModelVariant& v) { v.roomsSlot = 14; }},
        {"normal map, environment, room probes", [](ModelVariant& v) { v.normalMap = v.environment = true; v.roomsSlot = 14; }},
    };
    for (const auto& [name, change] : variants)
        // 1: the surface; 2: also what the environment gives back (rt/reflections); 3: also the soft light that reaches it.
        for (int pictures = 1; pictures <= 3; ++pictures) {
            ModelVariant v;
            change(v);
            v.pictures = pictures;
            const std::string label = std::string("model G-buffer ") + std::to_string(pictures) + " " + name;
            const auto text = test::chosen(v, {{"NEMI_HDR", "1"}});
            // One entry point with one way out writes every output. The surface is the shaded normal, roughness and metallic, once.
            const int outputs = pictures == 1 ? 2 : pictures == 2 ? 4 : 3;
            for (int i = 0; i < 5; ++i) {
                const std::string n = std::to_string(i);
                require(test::has(text.fragment, "layout(location = " + n + ") out") == (i < outputs) && test::has(text.metal, "[[color(" + n + ")]]") == (i < outputs),
                        (label + ": output " + n).c_str());
            }
            require(test::has(text.metal, "#define NEMI_SURFACE_GBUFFER 1") && test::count(text.metal, "return drawn;") == 1, (label + ": one way out").c_str());
            for (const auto& shader : {test::terms(text.fragment), test::terms(text.metal)}) {
                require(test::count(shader, "drawn.surface=vec4") + test::count(shader, "drawn.surface=float4") == 1 && test::has(shader, "0.045,1.0,clamp"),
                        (label + ": the surface once").c_str());
                const size_t third = test::count(shader, "drawn.third=");
                // With nothing known the soft light has -1; with a light map or a room of its own it stays so.
                require(third == (pictures == 1 ? 0u : pictures == 2 ? 1u : 2u) && test::count(shader, "drawn.fourth=") == (pictures == 2 ? 1u : 0u),
                        (label + ": what else goes out").c_str());
                if (pictures == 2) require(shader.rfind("drawn.fourth=") < shader.rfind("drawn.shown="), (label + ": what the environment gives back").c_str());
                if (pictures == 3) {
                    const auto light = shader.find("arrives=soft");
                    const auto other = shader.find("arrives=_e");
                    require(std::min(light, other) < shader.rfind("drawn.third=") && shader.rfind("drawn.third=") < shader.rfind("drawn.shown="),
                            (label + ": the soft light after the lit part").c_str());
                }
            }
            const auto texts = modelTexts(v, false);
            check(label, texts.vertex, texts.fragment);
        }
    {   // What a Shader Graph gives is in the G-buffer: encode after the graph.
        const auto graph = render::graph::compile(Json::parse(
            R"({"version":1,"domain":"material","nodes":[{"id":"c","op":"constant","value":[1,1,1,1]},{"id":"r","op":"constant","value":0.28125}],"outputs":{"color":"c","roughness":"r"}})"), "material");
        ModelVariant v;
        v.graph = &graph;
        v.pictures = 1;
        const auto text = test::chosen(v);
        for (const auto& shader : {test::terms(text.fragment), test::terms(text.metal)}) {
            const auto encode = std::min(shader.find("drawn.surface=vec4"), shader.find("drawn.surface=float4"));
            require(encode != std::string::npos && shader.rfind("0.28125") < encode, "G-buffer encodes the Shader Graph surface outputs");
        }
        const auto texts = modelTexts(v, false);
        check("model G-buffer + graph surface", texts.vertex, texts.fragment, false);
    }
    std::printf("NOTE MSL G-buffer permutation compiled only on macOS (check on Mac)\n");

    // ---- PRISMA reflections: depth normal, surface G-buffer, the hits of hybrid mode, history and composite of ray tracing.
    const std::string vs = "layout(location = 0) in vec2 a_pos;\nout vec2 v_screen;\n"
                           "void main() { v_screen = a_pos * 0.5 + 0.5; gl_Position = vec4(a_pos, 0.0, 1.0); }\n";
    check("PRISMA screenSpaceReflections (depth normal)", prisma_rays::reflections::kVertex, prisma_rays::reflections::kFragment);
    check("PRISMA screenSpaceReflections (surface G-buffer)", prisma_rays::surface_reflections::kVertex, prisma_rays::surface_reflections::kFragment);
    check("PRISMA RT reflections SSR hit (hybrid)", prisma_rays::reflection_hits::kVertex, prisma_rays::reflection_hits::kFragment);
    check("PRISMA RT reflections temporal", prisma_rays::traced_history::kVertex, prisma_rays::traced_history::kFragment);
    check("PRISMA RT reflections composite", prisma_rays::traced_apply::kVertex, prisma_rays::traced_apply::kFragment);

    // ---- RT hit shading, fragment harness (GLSL ES 3.00 / 3.30 / SPIR-V).
    for (const char* defines : {"", "#define RT_HIT_ENVIRONMENT 1\n", "#define DYNAMIC_GI 1\n",
                                "#define RT_HIT_SHADOW_RAY 1\nfloat rtShadowVisibility(vec3 p, vec3 l) { return 0.5; }\n"}) {
        std::string fs = std::string(defines) +
            "uniform sampler2D tex0;\n#define RT_TEXTURE_LOD(i, uv, l) textureLod(tex0, (uv) + vec2(float(i) * 0.0), l)\n";
        if (std::string(defines).find("RT_HIT_ENVIRONMENT") != std::string::npos)
            fs += "uniform highp sampler2D tex13;\nlayout(std140) uniform U6 { vec4 u_environment; };\n";
        if (std::string(defines).find("DYNAMIC_GI") != std::string::npos) fs += NEMI_GLSL_DYNAMIC_GI_AT("tex12");
        fs += std::string(rt::kRtHitGlsl) +
            "layout(std140) uniform U0 { vec4 u_light[4]; RtMaterial u_mat; RtInstance u_inst; };\n"
            "in vec2 v_uv;\nout vec4 o_color;\n"
            "void main() {\n"
            "    RtHitLight L; L.sunDir = normalize(u_light[0].xyz); L.sunIntensity = u_light[0].w; L.sunColor = u_light[1].xyz;\n"
            "    L.ambientScale = u_light[1].w; L.skyColor = u_light[2].xyz; L.environmentIntensity = u_light[2].w;\n"
            "    L.groundColor = u_light[3].xyz; L.pad = 0.0;\n"
            "    if (!rtAlphaTest(u_mat, u_inst, v_uv, 0.0)) discard;\n"
            "    RtSurface s = rtEvaluateMaterial(u_mat, u_inst, v_uv, vec3(0.0, 1.0, 0.0), vec4(1.0, 0.0, 0.0, 1.0), vec4(1.0), true, 0.0);\n"
            "    o_color = vec4(rtShadeHit(s, vec3(0.0), vec3(0.0, 0.0, 1.0), L), 1.0);\n"
            "}\n";
        std::string label = std::string("RT hit shading fragment ") + (defines[0] ? defines : "(base)");
        label = label.substr(0, label.find('\n') == std::string::npos ? label.size() : label.find('\n'));
        check(label, "layout(location = 0) in vec2 a_pos;\nout vec2 v_uv;\nvoid main() { v_uv = a_pos; gl_Position = vec4(a_pos, 0.0, 1.0); }\n", fs);
    }

    // ---- RT hit shading as a Vulkan compute shader on the bindless table (stage 4 binding model).
    {
        const std::string cs = std::string(
            "#extension GL_EXT_nonuniform_qualifier : require\n"
            "layout(set = 1, binding = 0) uniform sampler2D nemiTextureTable[4096];\n"
            "#define RT_TEXTURE_LOD(i, uv, l) textureLod(nemiTextureTable[nonuniformEXT(i)], uv, l)\n") +
            rt::kRtHitGlsl +
            "layout(std430, set = 0, binding = 12) readonly buffer Materials { RtMaterial materials[]; };\n"
            "layout(std430, set = 0, binding = 13) readonly buffer Instances { RtInstance instances[]; };\n"
            "layout(std430, set = 0, binding = 14) buffer Out { vec4 radiance[]; };\n"
            "void main() {\n"
            "    uint i = gl_GlobalInvocationID.x;\n"
            "    RtInstance inst = instances[i];\n"
            "    RtMaterial m = materials[inst.materialIndex];\n"
            "    RtHitLight L; L.sunDir = vec3(0.0, 1.0, 0.0); L.sunIntensity = 1.0; L.sunColor = vec3(1.0); L.ambientScale = 1.0;\n"
            "    L.skyColor = vec3(0.4, 0.6, 1.0); L.environmentIntensity = 1.0; L.groundColor = vec3(0.2); L.pad = 0.0;\n"
            "    vec2 uv = vec2(0.5);\n"
            "    if (!rtAlphaTest(m, inst, uv, 0.0)) { radiance[i] = vec4(0.0); return; }\n"
            "    RtSurface s = rtEvaluateMaterial(m, inst, uv, vec3(0.0, 1.0, 0.0), vec4(1.0, 0.0, 0.0, 1.0), vec4(1.0), true, 0.0);\n"
            "    radiance[i] = vec4(rtShadeHit(s, vec3(0.0), vec3(0.0, 1.0, 0.0), L), 1.0);\n"
            "}\n";
        std::vector<uint32_t> spirv;
        std::string error;
        const bool ok = gfx::vk::compileComputeProgram(cs, spirv, error);
        std::printf("%s RT hit shading compute, bindless table [Vulkan SPIR-V]\n", ok ? "PASS" : "FAIL");
        if (!ok) { std::printf("%s\n", error.c_str()); ++failures; }
    }
    {   // MSL hit shading: structure only (check on Mac).
        const std::string msl = rt::kRtHitMsl;
        require(msl.find("struct NemiTextureTable") != std::string::npos && msl.find("packed_float3 emissive") != std::string::npos &&
                msl.find("static RtSurface rtEvaluateMaterial(") != std::string::npos && msl.find("static float3 rtShadeHit(") != std::string::npos,
                "MSL hit shading declarations (compile on Mac)");
    }

    glslang::FinalizeProcess();
    std::printf("rt_gbuffer_shader_compile: %s\n", failures ? "FAIL" : "PASS");
    return failures ? 1 : 0;
}
