#pragma once
#include "../gfx/Gfx.h"
#include <cstdint>
namespace nemi::render::hybrid {
// Caller owns textures and pipelines, and invokes outside a render pass.
// Separate source/destination levels avoid read/write aliasing.
// engine/compute/shaders/depth_levels.fdg
struct alignas(16) DepthUniforms { uint32_t reversedZ{}, reduce{}, shift{1}, pad{}; };
inline bool dispatchDepthLevel(gfx::Device& dev, gfx::ComputeHandle pipeline,
    gfx::TextureHandle source, gfx::TextureHandle destination,
    uint32_t width, uint32_t height, bool reversedZ, bool reduce, uint32_t shift=1) {
    if(!pipeline.valid() || !source.valid() || !destination.valid() ||
       source.id==destination.id || !width || !height ||
       !dev.supportsResidentCompute() || !dev.gpuHealthy()) return false;   // GPU-resident result (WebGPU too)
    if(!dev.beginCompute(pipeline)) return false;
    struct End { gfx::Device& d; ~End(){d.endCompute();} } end{dev};
    if(!dev.bindComputeStorageTexture(0,destination)) return false;
    dev.setComputeTexture(dev.info().backend==gfx::Backend::Metal?1:0,source);
    DepthUniforms u{}; u.reversedZ=reversedZ?1u:0u; u.reduce=reduce?1u:0u; u.shift=shift;
    dev.setComputeUniforms(&u,sizeof u);
    return dev.dispatchChecked(width,height);
}
}
