#pragma once
// A compute shader that tools/fledge/shaders.py made from a .fdg file of this directory. Its storage buffers are bound in the
// order of the parameters, its uniforms at 8; spatial::GpuKernelSet runs it.
#include <cstdint>
#include <initializer_list>
#include <string>

// A page without WebGPU has no compute shaders, so it does not carry their text.
#if defined(__EMSCRIPTEN__) && !defined(NEMI_WITH_WEBGPU)
#define NEMI_COMPUTE_GLSL(...) ""
#else
#define NEMI_COMPUTE_GLSL(...) __VA_ARGS__
#endif

namespace nemi::compute {

struct Kernel {
    std::string metal; // entry point cs_main; empty where the target has no Metal
    std::string glsl;  // `#version 450`, for Vulkan and, through gfx::makeGlesComputeSource, OpenGL ES
    uint32_t buffers;
    uint32_t groupX = 64, groupY = 1;
    uint32_t images = 0, textures = 0; // with any of them a kernel has up to 4 storage buffers
    bool rays = false; // traces rays through a scene of gfx::AccelHandle: only Vulkan and Metal, where the device has it

    uint32_t table = 0; // how many textures are in the table that it reads (withTextures)

    // Where gfx::Device::setComputeTexture wants texture k; images are 0, 1, ... of bindComputeStorageTexture.
    uint32_t textureSlot(bool onMetal, uint32_t k) const { return onMetal ? images + k : k; }
};

// The functions of a shader file are there once, however many of its kernels use them.
inline std::string joined(const char* const* parts, std::initializer_list<uint16_t> which) {
    std::string text;
    for (const uint16_t i : which) text += parts[i];
    return text;
}

// For a kernel that reads a table of textures, the same for all materials (gfx::Device::bindComputeTextureTable): its size is a part of the text.
inline Kernel withTextures(Kernel kernel, uint32_t count) {
    const std::string size = "#define NEMI_TEXTURE_TABLE_CAPACITY " + std::to_string(count) + "\n";
    if (!kernel.metal.empty()) kernel.metal.insert(0, size);
    if (!kernel.glsl.empty()) kernel.glsl.insert(0, size);
    kernel.table = count;
    return kernel;
}

} // namespace nemi::compute
