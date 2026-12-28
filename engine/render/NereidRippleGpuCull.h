// Generic presentation compute cull for the already-selected ripple packets.
// Never modifies simulation state or needs CPU readback in production.
#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ripples.h"
#include "engine/gfx/Gfx.h"
#include <array>
#include <cstdint>
#include <cstddef>
namespace nemi::render {
inline constexpr uint32_t kRippleCullWidth=64,kRippleCullRows=64,kRippleCullMaxDraws=4096;
struct alignas(16) NereidRippleCullRow {
    std::array<float,4> bounds{}; // minX,minZ,maxX,maxZ, camera origin relative
    std::array<uint32_t,4> range{}; // first,count,certified,unused
};
static_assert(sizeof(NereidRippleCullRow)==32);
inline bool supportsNereidRippleCull(gfx::Device& d){
    return d.info().backend==gfx::Backend::GLES3&&d.supportsCompute()&&
        d.supportsGlesComputeResources(1,1)&&d.maxFragmentTextureSlots()>=9&&
        d.supportsStorageTexture(gfx::PixelFormat::RGBA16F,gfx::TextureDimension::Texture2D);
}
inline gfx::ComputeHandle createNereidRippleCull(gfx::Device& d){
    if(!supportsNereidRippleCull(d))return {};
    return compute::createPortablePicturePipeline(d,compute::ripples::seen(),"NEREID ripple conservative compute mask");
}
inline bool dispatchNereidRippleCull(gfx::Device& d,gfx::ComputeHandle kernel,
        gfx::BufferHandle rows,gfx::TextureHandle atlas,gfx::TextureHandle output,
        uint32_t drawCount,uint32_t eventCount){
    if(!kernel.valid()||!rows.valid()||!atlas.valid()||!output.valid()||
       atlas==output||!drawCount||drawCount>kRippleCullMaxDraws||
       !eventCount||eventCount>4096||!d.gpuHealthy()||!d.beginCompute(kernel))return false;
    const std::array<uint32_t,4> params{drawCount,eventCount,0,0};
    d.setComputeBuffer(0,rows);d.setComputeTexture(0,atlas);
    d.setComputeUniforms(params.data(),sizeof(params));
    const bool encoded=d.bindComputeStorageTexture(0,output)&&d.dispatchChecked(drawCount);
    d.endCompute();
    return encoded&&d.gpuHealthy();
}
}
