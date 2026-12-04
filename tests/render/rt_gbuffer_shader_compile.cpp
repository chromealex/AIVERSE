// rt/materials stages 2-3, CPU only (vendored glslang, no GPU/driver):
//  * the surface G-buffer MRT permutations of the PBR model shader (SurfaceGBuffer.h injection) for
//    GLSL ES 3.00, GLSL 3.30 and Vulkan SPIR-V, HDR and LDR;
//  * PRISMA screenSpaceReflections with the G-buffer (and the unchanged depth-normal pass);
//  * the RT hit shading include (RtHitShading.h) in a fragment harness and as a Vulkan compute shader
//    reading the bindless texture table (descriptor indexing, nonuniformEXT);
//  * structure of the MSL rewrites (MSL itself is compiled on the Mac: "check on Mac");
//  * the default model shader sources carry no G-buffer code (byte-identical path without a request).
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "engine/render/ModelShaders.h"
#include "engine/render/PrismaShadersExtra.h"
#include "engine/render/RtHitShading.h"
#include "engine/render/RtReflectionComposite.h"
#include "engine/render/SurfaceGBuffer.h"
#include <glslang/Public/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

using namespace aiverse;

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

size_t count(const std::string& s, const std::string& token) {
    size_t n = 0;
    for (size_t at = s.find(token); at != std::string::npos; at = s.find(token, at + token.size())) ++n;
    return n;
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
    using namespace aiverse::render;

    // ---- Default sources: no G-buffer code anywhere (the request-free path is the old text).
    for (const char* src : {shaders::kModelVS, shaders::kModelFS, shaders::kModelMSL, shaders::kModelShadowFS, shaders::kModelShadowMSL}) {
        const std::string s = src;
        if (s.find("o_gbuffer") != std::string::npos || s.find("AiverseGbuffer") != std::string::npos ||
            s.find("aiverseOct") != std::string::npos) { std::printf("FAIL default model source contains G-buffer code\n"); ++failures; }
    }
    require(std::string(shaders::kModelFS).find("vec3 environmentBand(vec3 d,float band) {") != std::string::npos &&
            std::string(shaders::kModelMSL).find("static float3 environmentBand(texture2d<float> env") != std::string::npos,
            "model shaders still contain the shared environment lookups (ModelEnvironmentShaders.h)");
    require(std::string(shaders::kModelFS).find(gbuffer::kGlslOutputAnchor) != std::string::npos &&
            std::string(shaders::kModelFS).find(gbuffer::kSurfaceAnchor) != std::string::npos &&
            std::string(shaders::kModelMSL).find(gbuffer::kMslEntryAnchor) != std::string::npos &&
            std::string(shaders::kModelMSL).find(gbuffer::kSurfaceAnchor) != std::string::npos,
            "model shader G-buffer anchors present");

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
    const char* variants[] = {
        "#define AIVERSE_INST 1\n#define AIVERSE_Q 2\n",
        "#define AIVERSE_INST 1\n#define NORMALMAP 1\n#define AIVERSE_Q 2\n",
        "#define AIVERSE_INST 1\n#define NORMALMAP 1\n#define ALPHAMASK 1\n#define AIVERSE_Q 2\n",
        "#define AIVERSE_INST 1\n#define NORMALMAP 1\n#define AIVERSE_MODEL_ENVIRONMENT 1\n#define AIVERSE_Q 2\n",
        "#define AIVERSE_INST 16\n#define SKINNED 1\n#define AIVERSE_Q 1\n",
        "#define AIVERSE_INST 1\n#define MATERIAL_PALETTE 1\n#define AIVERSE_Q 1\n",
        "#define AIVERSE_INST 1\n#define DYNAMIC_GI 1\n#define AIVERSE_Q 2\n",
        "#define AIVERSE_INST 1\n#define AIVERSE_Q 0\n",
        // museum/probes: box reflection probe permutation (bit 21; atlas slot + U1 tail as ReflectionProbeShaders.h
        // glslAtlasDeclaration / defines(14)), with and without the HDR environment.
        "#define AIVERSE_INST 1\n#define AIVERSE_REFLECTION_PROBES 1\n#define REFLECTION_PROBE_SLOT 14\nuniform highp sampler2D tex14;\n#define REFLECTION_PROBE_ATLAS tex14\n#define AIVERSE_Q 2\n",
        "#define AIVERSE_INST 1\n#define NORMALMAP 1\n#define AIVERSE_MODEL_ENVIRONMENT 1\n#define AIVERSE_REFLECTION_PROBES 1\n#define REFLECTION_PROBE_SLOT 14\nuniform highp sampler2D tex14;\n#define REFLECTION_PROBE_ATLAS tex14\n#define AIVERSE_Q 2\n",
    };
    for (const char* defines : variants) {
        std::string label = std::string("model G-buffer MRT ") + defines;
        for (auto& c : label) if (c == '\n') c = ' ';
        std::string fs = std::string(defines) + shaders::kModelFS;
        const bool injected = gbuffer::injectModelGlsl(fs);
        if (!injected) { std::printf("FAIL %s: GLSL injection\n", label.c_str()); ++failures; continue; }
        if (count(fs, "o_gbuffer = aiverseGbufferEncode(n, m_uv1.y > 1.5 ? 1.0 : rough, metallic)") != 1 || count(fs, "o_gbuffer = vec4(0.0);") != 1) {
            std::printf("FAIL %s: G-buffer writes\n", label.c_str()); ++failures;
        }
        check(label, std::string(defines) + shaders::kModelVS, fs);
        // rt/reflections: + specular G-buffer (MRT 2/3: split-sum weight W, environment specular E).
        std::string indirect = fs;
        if (!gbuffer::injectIndirectDiffuseGlsl(indirect, true)) {
            std::printf("FAIL %s: indirect diffuse injection\n", label.c_str()); ++failures;
        } else check("indirect diffuse " + label, std::string(defines) + shaders::kModelVS, indirect);
        std::string spec = fs;
        const bool specOk = gbuffer::injectSpecularGlsl(spec);
        if (!specOk || count(spec, "o_rtSpecular = vec4(0.0);") != 1 || count(spec, "o_rtEnvSpecular = vec4(ambSpec * ao, 1.0);") != 1) {
            std::printf("FAIL %s: specular G-buffer injection\n", label.c_str()); ++failures;
        } else check("model G-buffer + specular MRT " + label.substr(std::string("model G-buffer MRT ").size()),
                     std::string(defines) + shaders::kModelVS, spec);
    }
    {   // A Shader Graph surface (replaces // SG_SURFACE) keeps the anchor order: encode after the graph.
        std::string fs = std::string("#define AIVERSE_INST 1\n#define AIVERSE_Q 2\n") + shaders::kModelFS;
        const size_t at = fs.find("// SG_SURFACE");
        fs.replace(at, 13, "rough = 0.25; n = normalize(n + vec3(0.0, 0.1, 0.0));");
        const bool ok = gbuffer::injectModelGlsl(fs) && fs.find("rough = 0.25") < fs.find("aiverseGbufferEncode(n, m_uv1.y > 1.5 ? 1.0 : rough");
        require(ok, "G-buffer encodes the Shader Graph surface outputs");
        check("model G-buffer MRT + graph surface", std::string("#define AIVERSE_INST 1\n#define AIVERSE_Q 2\n") + shaders::kModelVS, fs, false);
    }

    // ---- MSL rewrite structure (compile on the Mac).
    {
        std::string msl = std::string("#define AIVERSE_INST 1\n#define AIVERSE_Q 2\n") + shaders::kModelMSL;
        const std::string original = msl;
        const size_t entry = original.find(gbuffer::kMslEntryAnchor);
        const size_t open = original.find(") {", entry) + 2;
        const size_t close = gbuffer::detail::matchingBrace(original, open);
        size_t returns = 0;
        {
            const std::string body = original.substr(open, close - open);
            for (size_t at = body.find("return"); at != std::string::npos; at = body.find("return", at + 6))
                if ((at == 0 || !gbuffer::detail::identifierChar(body[at - 1])) && !gbuffer::detail::identifierChar(body[at + 6])) {
                    const size_t lineStart = body.rfind('\n', at);
                    const std::string line = body.substr(lineStart + 1, at - lineStart - 1);
                    if (line.find("//") == std::string::npos) ++returns;
                }
        }
        const bool ok = gbuffer::injectModelMsl(msl);
        require(ok, "MSL fs_main G-buffer rewrite");
        require(returns > 5 && count(msl, "return aiverseOut_;") == returns, "MSL: every fs_main return carries the G-buffer");
        require(msl.find("fragment float4 fs_main(") == std::string::npos && count(msl, "fragment AiverseGbufferOut fs_main(") == 1 &&
                count(msl, "struct AiverseGbufferOut") == 1 && count(msl, "aiverseGbuf_ = aiverseGbufferEncode(n, m.uv1.y > 1.5 ? 1.0 : rough, metallic)") == 1 &&
                msl.find("vertex ") != std::string::npos && msl.find("#define AIVERSE_SURFACE_GBUFFER 1") != std::string::npos,
                "MSL: entry point, output struct and encode placement");
        std::string indirect = msl;
        require(gbuffer::injectIndirectDiffuseMsl(indirect, true) &&
                indirect.find("aiverseLitDiffuse_ = float4(diff * amb, thin)") < indirect.find("} // lit material") &&
                indirect.find("} // lit material") < indirect.find("lobe = aiverseLitDiffuse_.xyz") &&
                count(indirect, "lobe = aiverseLitDiffuse_.xyz") == 1, "MSL lit branch exports indirect diffuse before fog");
        std::string spec = msl;
        const bool specOk = gbuffer::injectSpecularMsl(spec);
        require(specOk && count(spec, "aiverseOut_.rtEnvSpecular = aiverseEnvSpec_; return aiverseOut_;") == returns &&
                count(spec, "float4 rtEnvSpecular [[color(3)]]") == 1 && count(spec, "aiverseEnvSpec_ = float4(ambSpec * ao, 1.0);") == 1 &&
                spec.find("aiverseEnvSpec_ = float4(ambSpec") > spec.find("float4 aiverseSpec_ = float4(0.0);"),
                "MSL: specular G-buffer outputs on every return, written after ambSpec");
        std::printf("NOTE MSL G-buffer permutation compiled only on macOS (check on Mac)\n");
    }

    // ---- PRISMA SSR: depth-normal pass unchanged, G-buffer pass derived from it.
    const std::string vs = "layout(location = 0) in vec2 a_pos;\nout vec2 v_screen;\n"
                           "void main() { v_screen = a_pos * 0.5 + 0.5; gl_Position = vec4(a_pos, 0.0, 1.0); }\n";
    check("PRISMA screenSpaceReflections (depth normal)", vs, prismaFs(std::string(prisma::kExtraHelpers) + prisma::kSsrHelpers, prisma::kSsr, 2));
    const std::string ssrG = gbuffer::prismaSsrBody(prisma::kSsr);
    require(!ssrG.empty() && count(ssrG, "TEX2(uv)") == 1 && ssrG.find("pxOctDecode") != std::string::npos,
            "PRISMA SSR G-buffer variant derived from kSsr");
    if (!ssrG.empty())
        check("PRISMA screenSpaceReflections (surface G-buffer)", vs,
              prismaFs(std::string(prisma::kExtraHelpers) + prisma::kSsrHelpers + gbuffer::kPrismaHelpers, ssrG, 3));
    require(gbuffer::prismaSsrBody("RETURN(vec4(0.0));").empty(), "SSR G-buffer variant refuses a body without anchors");
    // ---- rt/reflections PRISMA programs: SSR hit (derived), temporal, composite.
    {
        const std::string hit = rtrefl::ssrHitBody(ssrG);
        require(!hit.empty(), "PRISMA SSR hit body derived from the SSR G-buffer variant");
        if (!hit.empty()) check("PRISMA RT reflections SSR hit (hybrid)", vs,
                                prismaFs(std::string(prisma::kExtraHelpers) + prisma::kSsrHelpers + gbuffer::kPrismaHelpers, hit, 3));
        check("PRISMA RT reflections temporal", vs, prismaFs(prisma::kExtraHelpers, rtrefl::kRtTemporal, 3));
        check("PRISMA RT reflections composite", vs, prismaFs(prisma::kExtraHelpers, rtrefl::kRtComposite, 7));
    }

    // ---- RT hit shading, fragment harness (GLSL ES 3.00 / 3.30 / SPIR-V).
    for (const char* defines : {"", "#define RT_HIT_ENVIRONMENT 1\n", "#define DYNAMIC_GI 1\n",
                                "#define RT_HIT_SHADOW_RAY 1\nfloat rtShadowVisibility(vec3 p, vec3 l) { return 0.5; }\n"}) {
        std::string fs = std::string(defines) +
            "uniform sampler2D tex0;\n#define RT_TEXTURE_LOD(i, uv, l) textureLod(tex0, (uv) + vec2(float(i) * 0.0), l)\n";
        if (std::string(defines).find("RT_HIT_ENVIRONMENT") != std::string::npos)
            fs += "uniform highp sampler2D tex13;\nlayout(std140) uniform U6 { vec4 u_environment; };\n";
        if (std::string(defines).find("DYNAMIC_GI") != std::string::npos) fs += AIVERSE_GLSL_DYNAMIC_GI_AT("tex12");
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
            "layout(set = 1, binding = 0) uniform sampler2D aiverseTextureTable[4096];\n"
            "#define RT_TEXTURE_LOD(i, uv, l) textureLod(aiverseTextureTable[nonuniformEXT(i)], uv, l)\n") +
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
        require(msl.find("struct AiverseTextureTable") != std::string::npos && msl.find("packed_float3 emissive") != std::string::npos &&
                msl.find("static RtSurface rtEvaluateMaterial(") != std::string::npos && msl.find("static float3 rtShadeHit(") != std::string::npos,
                "MSL hit shading declarations (compile on Mac)");
    }

    glslang::FinalizeProcess();
    std::printf("rt_gbuffer_shader_compile: %s\n", failures ? "FAIL" : "PASS");
    return failures ? 1 : 0;
}
