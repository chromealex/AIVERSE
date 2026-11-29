// Screen-space reflection shaders compile for GLSL ES 3.00, GLSL 3.30 core and Vulkan SPIR-V
// (vendored glslang, CPU only, no GPU or driver): the lit shader (water SSR), the PBR model shader
// (AIVERSE_MODEL_SSR, several permutations) and the PRISMA screenSpaceReflections pass. It proves
// only that the sources compile on those front ends; MSL is compiled on macOS by the Metal tests and
// pixel behaviour is checked by captures. The PRISMA wrapper below mirrors Prisma.cpp buildProgram.
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "engine/render/ModelShaders.h"
#include "engine/render/PrismaShaders.h"
#include "engine/render/PrismaShadersExtra.h"
#include "engine/render/ReflectionProbeShaders.h"
#include "engine/render/Shaders.h"
#include <glslang/Public/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>
#include <cstdio>
#include <string>

using namespace aiverse;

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
    using namespace aiverse::render;
    const std::string lit = shaders::kLitFS, model = shaders::kModelFS;
    // The forward ray follows the authored step count (no fixed 24-step cap) and never returns black
    // on a miss (hit = 0 keeps the caller's environment); models pass their roughness.
    require(lit.find("for (int i = 0; i < 64; ++i)") != std::string::npos, "SSR march allows 64 screen steps");
    require(lit.find("stepLen *= growth") == std::string::npos, "no geometric world steps (slices)");
    require(lit.find("vec3 rc = ssrWater") != std::string::npos, "water keeps ssrWater");
    // Models trace along a softened normal and pass the widened roughness (GLSL and MSL in step).
    require(model.find("ssrTrace(v_wpos + n * 0.02, nt, V, roughT, hit)") != std::string::npos, "GLSL model SSR passes roughness");
    require(std::string(shaders::kModelMSL).find("ssrTrace(f, tex11, s11, tex12, s12, in.wpos + n * 0.02f, nt, V, roughT, hit)") != std::string::npos,
            "MSL model SSR passes roughness");
    // Firefly suppression and stable jitter: 2x2 colour footprint, limited cone taps, soft hit confidence, no per-frame
    // white-noise jitter in the forward path; the same in MSL and the PRISMA pass.
    const std::string msl = shaders::kLitMSL, prismaSsr = prisma::kSsr, prismaHelpers = prisma::kSsrHelpers;
    require(lit.find("ssrColorSoft(huv, px)") != std::string::npos && msl.find("ssrColorSoft(f, sc, ss, huv, px)") != std::string::npos,
            "forward SSR reads a 2x2 footprint (GLSL + MSL)");
    require(lit.find("smoothstep(thick - 0.85 * u_trace3.y, thick, gap)") != std::string::npos &&
            msl.find("smoothstep(thick - 0.85f * f.trace3.y, thick, gap)") != std::string::npos &&
            prismaSsr.find("smoothstep(thick - 0.85 * p0.z, thick, gap)") != std::string::npos,
            "SSR: a ray passing behind a thin object fades over the authored thickness (GLSL, MSL, PRISMA)");
    require(lit.find("smoothstep(tol, 4.0 * tol + 0.03, plane)") != std::string::npos &&
            msl.find("smoothstep(tol, 4.0f * tol + 0.03f, plane)") != std::string::npos, "forward SSR fades uncertain hits (GLSL + MSL)");
    require(lit.find("float frame = fract(u_trace3.z) * 64.0;") != std::string::npos &&
            msl.find("float frame = fract(f.trace3.z) * 64.0f;") != std::string::npos,
            "forward SSR jitter seed comes only from the renderer (static without temporal resolve)");
    require(prismaHelpers.find("pxSsrTapLimit") != std::string::npos && prismaSsr.find("hitConf") != std::string::npos &&
            prismaSsr.find("pxHash") == std::string::npos, "PRISMA SSR: tap limit, hit confidence, no white-noise jitter");
    check("lit (water SSR)", shaders::kLitVS, lit);
    const char* variants[] = {
        "#define AIVERSE_INST 1\n#define AIVERSE_Q 2\n",
        "#define AIVERSE_INST 1\n#define NORMALMAP 1\n#define AIVERSE_Q 2\n",
        "#define AIVERSE_INST 1\n#define NORMALMAP 1\n#define AIVERSE_MODEL_ENVIRONMENT 1\n#define AIVERSE_Q 2\n",
        "#define AIVERSE_INST 16\n#define AIVERSE_Q 1\n",
        "#define AIVERSE_INST 1\n#define AIVERSE_Q 0\n",
    };
    for (const char* defines : variants) {
        std::string label = std::string("model SSR ") + defines;
        for (auto& c : label) if (c == '\n') c = ' ';
        check(label, std::string(defines) + shaders::kModelVS, std::string(defines) + model);
    }
    // Local reflection probes (ReflectionProbes.h): the atlas at the first free slot of the
    // permutation, the U1 tail, with and without environment / dynamic GI / lightmap / skinning.
    struct ProbeVariant { const char* defines; int slot; };
    const ProbeVariant probeVariants[] = {
        {"#define AIVERSE_INST 1\n#define AIVERSE_Q 2\n", 13},
        {"#define AIVERSE_INST 1\n#define NORMALMAP 1\n#define AIVERSE_Q 2\n", 13},
        {"#define AIVERSE_INST 1\n#define NORMALMAP 1\n#define AIVERSE_MODEL_ENVIRONMENT 1\n#define AIVERSE_Q 2\n", 14},
        {"#define AIVERSE_INST 16\n#define AIVERSE_Q 1\n", 13},
        {"#define AIVERSE_INST 1\n#define DYNAMIC_GI 1\n#define AIVERSE_Q 2\n", 14},
        {"#define AIVERSE_INST 1\n#define LIGHTMAP 1\n#define AIVERSE_GIQ 2\n#define AIVERSE_Q 2\n", 13},
        {"#define AIVERSE_INST 1\n#define PROBES 1\n#define AIVERSE_GIQ 2\n#define AIVERSE_Q 2\n", 13},
        {"#define AIVERSE_INST 1\n#define SKINNED 1\n#define NORMALMAP 1\n#define AIVERSE_Q 2\n", 13},
    };
    for (const auto& v : probeVariants) {
        const std::string defines = std::string(v.defines) + reflection_probe::defines(v.slot);
        std::string label = "model probes slot " + std::to_string(v.slot) + " " + v.defines;
        for (auto& c : label) if (c == '\n') c = ' ';
        check(label, defines + shaders::kModelVS, defines + reflection_probe::glslAtlasDeclaration(v.slot) + model);
    }
    require(model.find("#if defined(AIVERSE_REFLECTION_PROBES)") != std::string::npos, "GLSL probes only under the define");
    // Probe prefilter (six faces -> one atlas tile), fragment shader on every backend.
    check("reflection probe prefilter", reflection_probe::kPrefilterVS, reflection_probe::kPrefilterFS);
    // PRISMA screenSpaceReflections: ExtraU block, tex0 colour, tex1 depth (Prisma.cpp buildProgram).
    const char* fields[] = {"px", "p0", "p1", "p2", "p3", "vp0", "vp1", "vp2", "vp3", "ivp0", "ivp1", "ivp2", "ivp3", "cam"};
    std::string block = "layout(std140) uniform U0 {";
    for (const char* f : fields) block += std::string(" vec4 ") + f + ";";
    block += " };\n";
    const std::string vs = "layout(location = 0) in vec2 a_pos;\nout vec2 v_screen;\n"
                           "void main() { v_screen = a_pos * 0.5 + 0.5; gl_Position = vec4(a_pos, 0.0, 1.0); }\n";
    const std::string fs = block + "uniform sampler2D tex0;\nuniform sampler2D tex1;\nin vec2 v_screen;\nout vec4 o_color;\n"
        "#define TUV(p) (px.z > 0.5 ? vec2((p).x, 1.0 - (p).y) : (p))\n"
        "#define TDIR(d) (px.z > 0.5 ? vec2((d).x, -(d).y) : (d))\n"
        "#define TEX0(p) texture(tex0, p)\n#define TEX1(p) texture(tex1, p)\n"
        "#define RETURN(c) { o_color = (c); return; }\n#define PF_FN\n" +
        std::string(prisma::kExtraHelpers) + prisma::kSsrHelpers +
        "void main() {\n    vec2 s = v_screen;\n" + prisma::kSsr + "}\n";
    check("PRISMA screenSpaceReflections", vs, fs);
    // PRISMA temporal resolve (TemporalUniforms block, tex0..tex4): jitter-aware history confidence.
    const char* tfields[] = {"px", "p0", "sun", "inv0", "inv1", "inv2", "inv3", "prev0", "prev1", "prev2", "prev3", "jitter", "inputPx"};
    std::string tblock = "layout(std140) uniform U0 {";
    for (const char* f : tfields) tblock += std::string(" vec4 ") + f + ";";
    tblock += " };\n";
    std::string ttex;
    for (int i = 0; i < 5; ++i) ttex += "uniform sampler2D tex" + std::to_string(i) + ";\n#define TEX" + std::to_string(i) + "(p) texture(tex" + std::to_string(i) + ", p)\n";
    const std::string tfs = tblock + ttex + "in vec2 v_screen;\nout vec4 o_color;\n"
        "#define TUV(p) (px.z > 0.5 ? vec2((p).x, 1.0 - (p).y) : (p))\n"
        "#define RETURN(c) { o_color = (c); return; }\n#define PF_FN\n" +
        std::string(prisma::kTemporalResolveHelpers) + "void main() {\n    vec2 s = v_screen;\n" + prisma::kTemporalResolve + "}\n";
    require(std::string(prisma::kTemporalResolve).find("jitteredFrame?clamp(motionPixels-0.25,0.0,1.0):1.0") != std::string::npos,
            "temporal resolve keeps history at depth edges for a still jittered camera");
    check("PRISMA temporalResolve", vs, tfs);
    glslang::FinalizeProcess();
    std::printf("ssr_shader_compile: %s\n", failures ? "FAIL" : "PASS");
    return failures ? 1 : 0;
}
