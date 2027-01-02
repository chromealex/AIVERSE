#pragma once
// Makes a pipeline of a kernel written in Fledge (engine/compute/shaders).
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/Gfx.h"

namespace nemi::compute {

// A device takes the text of its own language; where that is empty, the result is not valid.
// `writesVertexInput`: a draw or a ray tracing structure reads what it writes.
inline gfx::ComputeHandle createPipeline(gfx::Device& device, const Kernel& kernel, const char* label, bool writesVertexInput = false) {
    gfx::ComputeDesc desc{};
    desc.msl = kernel.metal.c_str();
    desc.glsl = kernel.glsl.c_str();
    desc.label = label;
    desc.writesVertexInput = writesVertexInput;
    desc.localSizeX = kernel.groupX;
    desc.localSizeY = kernel.groupY;
    if (kernel.images || kernel.textures || kernel.rays) {
        desc.vulkanLayout = kernel.rays ? gfx::VulkanComputeLayout::TextureResourcesRayQuery : gfx::VulkanComputeLayout::TextureResources;
        desc.sampledTextureSlots = kernel.textures > 8 ? kernel.textures : 8;
        desc.textureTableCapacity = kernel.table;
    } else {
        desc.vulkanLayout = gfx::VulkanComputeLayout::StorageUniforms;
        desc.storageUniformSlots = 9;
        desc.glesPortable = true;
        desc.glesBufferMask = (1u << kernel.buffers) - 1u;
    }
    return device.createCompute(desc);
}

// The same for a kernel with textures that OpenGL ES can run too: at most one image, of rgba16f.
inline gfx::ComputeHandle createPortablePicturePipeline(gfx::Device& device, const Kernel& kernel, const char* label) {
    gfx::ComputeDesc desc{};
    desc.msl = kernel.metal.c_str();
    desc.glsl = kernel.glsl.c_str();
    desc.label = label;
    desc.localSizeX = kernel.groupX;
    desc.localSizeY = kernel.groupY;
    desc.vulkanLayout = gfx::VulkanComputeLayout::TextureResources;
    desc.sampledTextureSlots = kernel.textures > 8 ? kernel.textures : 8;
    desc.glesPortable = kernel.images < 2;
    desc.glesBufferMask = (1u << kernel.buffers) - 1u;
    desc.glesSampledMask = (1u << kernel.textures) - 1u;
    desc.glesRgba16fOutput = kernel.images == 1;
    return device.createCompute(desc);
}

} // namespace nemi::compute
