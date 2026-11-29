// Ray tracing debug view shaders compile on the CPU with the vendored glslang (no GPU/driver):
// the GL_EXT_ray_query compute kernel to SPIR-V 1.4 (must declare the RayQueryKHR capability),
// and the full-screen blit for GLSL ES 3.00, GLSL 3.30 and Vulkan SPIR-V. The Metal kernel
// (<metal_raytracing>) cannot be compiled on Linux: only its interface strings are checked here,
// compile it on a Mac (RtDebugPass::init logs "[rt] debug kernel: ..." on failure).
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "engine/render/RtDebugShaders.h"
#include "engine/render/RtDebugShadersMetal.h"
#include <glslang/Public/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>
#include <cstdio>
#include <string>
#include <vector>

using namespace aiverse;

namespace {
int failures = 0;
void report(bool ok, const char* what, const std::string& log = {}) {
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok) { ++failures; if (!log.empty()) std::printf("%s\n", log.c_str()); }
}
bool parseGl(const std::string& body, EShLanguage stage, bool es, std::string& log) {
    const std::string src = (es ? std::string("#version 300 es\nprecision highp float;\nprecision highp int;\n")
                                : std::string("#version 330 core\n")) + gfx::colorShaderPrefix(false, false) + body;
    glslang::TShader shader(stage);
    const char* text = src.c_str();
    shader.setStrings(&text, 1);
    shader.setEnvInput(glslang::EShSourceGlsl, stage, glslang::EShClientNone, 0);
    const bool ok = shader.parse(GetDefaultResources(), es ? 300 : 330, false, EShMsgDefault);
    if (!ok) log = shader.getInfoLog();
    return ok;
}
bool hasCapability(const std::vector<uint32_t>& spv, uint32_t capability) {
    for (size_t i = 5; i < spv.size();) {
        const uint32_t words = spv[i] >> 16, op = spv[i] & 0xFFFFu;
        if (!words) break;
        if (op == 17 /*OpCapability*/ && i + 1 < spv.size() && spv[i + 1] == capability) return true;
        i += words;
    }
    return false;
}
} // namespace

int main() {
    glslang::InitializeProcess();
    {
        std::vector<uint32_t> spv;
        std::string error;
        const bool ok = gfx::vk::compileRayQueryComputeProgram(render::rt_debug::kComputeGlsl, spv, error);
        report(ok, "rt debug compute [GL_EXT_ray_query -> SPIR-V 1.4]", error);
        report(ok && spv.size() > 5 && spv[1] >= 0x00010400u, "rt debug compute targets SPIR-V >= 1.4");
        report(ok && hasCapability(spv, 4472 /*RayQueryKHR*/), "rt debug compute declares OpCapability RayQueryKHR");
        // Without the ray query compiler entry point the same body must NOT compile (guards the layout).
        std::vector<uint32_t> plain;
        std::string plainError;
        report(!gfx::vk::compileComputeProgram(render::rt_debug::kComputeGlsl, plain, plainError),
               "rt debug compute is rejected by the non-ray-query compiler");
    }
    for (bool es : {true, false}) {
        std::string log;
        const bool ok = parseGl(render::rt_debug::kBlitVertex, EShLangVertex, es, log) &&
                        parseGl(render::rt_debug::kBlitFragment, EShLangFragment, es, log);
        report(ok, es ? "rt debug blit [GLSL ES 3.00]" : "rt debug blit [GLSL 3.30]", log);
    }
    for (bool hdr : {false, true}) {
        gfx::vk::SpirvProgram program;
        const bool ok = gfx::vk::compileProgram(render::rt_debug::kBlitVertex, render::rt_debug::kBlitFragment, hdr, program);
        report(ok, hdr ? "rt debug blit [Vulkan SPIR-V HDR]" : "rt debug blit [Vulkan SPIR-V LDR]", program.error);
    }
    // MSL: interface only (compile on a Mac).
    const std::string msl = render::rt_debug::kComputeMetal;
    report(msl.find("#include <metal_raytracing>") != std::string::npos &&
           msl.find("kernel void cs_main") != std::string::npos &&
           msl.find("instance_acceleration_structure scene [[buffer(10)]]") != std::string::npos &&
           msl.find("[[buffer(8)]]") != std::string::npos &&
           msl.find("user_instance_id") != std::string::npos,
           "rt debug Metal kernel interface (texture 0, uniforms buffer 8, TLAS buffer 10, user_instance_id) [compile: Mac only]");
    std::printf("rt_shader_compile: %d failures\n", failures);
    glslang::FinalizeProcess();
    return failures ? 1 : 0;
}
