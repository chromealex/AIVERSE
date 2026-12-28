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
    if (kernel.images || kernel.textures) {
        desc.vulkanLayout = gfx::VulkanComputeLayout::TextureResources;
        desc.sampledTextureSlots = kernel.textures > 8 ? kernel.textures : 8;
    } else {
        desc.vulkanLayout = gfx::VulkanComputeLayout::StorageUniforms;
        desc.storageUniformSlots = 9;
        desc.glesPortable = true;
        desc.glesBufferMask = (1u << kernel.buffers) - 1u;
    }
    return device.createCompute(desc);
}

} // namespace nemi::compute
