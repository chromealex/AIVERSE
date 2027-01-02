// The compute shaders in Fledge (engine/compute/shaders) compile for Vulkan, and OpenGL ES takes their bindings. What they
// calculate is tested against the CPU next to each twin (compute_gpu_fixture.h, spatium_gpu_fixture.h).
#include "engine/compute/shaders/generated/all.h"
#include "engine/gfx/GlesComputeSource.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include <cstdio>

int main() {
    int failures = 0;
    size_t count = 0;
    for (const bool exact : {false, true})
        for (const auto& [name, kernel] : nemi::compute::allKernels(exact)) {
            ++count;
            std::vector<uint32_t> spirv;
            std::string error;
            const bool draws = kernel.images || kernel.textures || kernel.rays; // another layout, not for OpenGL ES
            if (!(kernel.rays ? nemi::gfx::vk::compileRayQueryComputeProgram(kernel.glsl, spirv, error)
                  : draws ? nemi::gfx::vk::compileComputeProgram(kernel.glsl, spirv, error)
                          : nemi::gfx::vk::compileComputeProgram(kernel.glsl, spirv, &error))) {
                ++failures;
                std::fprintf(stderr, "%s, exact %d: %s\n", name, exact, error.c_str());
            }
            if (!draws && nemi::gfx::makeGlesComputeSource(kernel.glsl, false, (1u << kernel.buffers) - 1, 0).empty()) {
                ++failures;
                std::fprintf(stderr, "%s, exact %d: bindings that OpenGL ES does not take\n", name, exact);
            }
        }
    std::printf("%zu kernels, %d failures\n", count, failures);
    return failures != 0;
}
