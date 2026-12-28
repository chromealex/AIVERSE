#pragma once
// A compute shader that tools/fledge/shaders.py made from a .fdg file of this directory. Its storage buffers are bound in the
// order of the parameters, its uniforms at 8: the layout of spatial::gpuKernelSource, so spatial::GpuKernelSet runs both.
#include <cstdint>
#include <initializer_list>
#include <string>

namespace nemi::compute {

struct Kernel {
    std::string metal; // entry point cs_main; empty where the target has no Metal
    std::string glsl;  // `#version 450`, for Vulkan and, through gfx::makeGlesComputeSource, OpenGL ES
    uint32_t buffers;
};

// The functions of a shader file are there once, however many of its kernels use them.
inline std::string joined(const char* const* parts, std::initializer_list<uint16_t> which) {
    std::string text;
    for (const uint16_t i : which) text += parts[i];
    return text;
}

} // namespace nemi::compute
