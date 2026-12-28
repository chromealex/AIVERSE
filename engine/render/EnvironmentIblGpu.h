// Native GPU IBL prefilter, retaining caller-owned resources through GPU fences.
#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/sky_light.h"
#include "EnvironmentIbl.h"
#include "engine/gfx/BufferTextureCopy.h"
namespace nemi::render::environment_ibl {
static_assert(bandWidth==130&&bandHeight==66&&radianceHeight==330&&combinedHeight==460);
inline bool gpuPrefilterSupported(gfx::Device& d){
    const auto b=d.info().backend;
    return (b==gfx::Backend::Metal||b==gfx::Backend::Vulkan)&&d.gpuHealthy()&&d.supportsCompute()&&
        d.supportsStorageBufferTextureCopy()&&d.supports(gfx::PixelFormat::RGBA16F)&&d.maxFragmentTextureSlots()>=14;
}
struct GpuPrefilter {
    gfx::TextureHandle source{},atlas{};
    gfx::BufferHandle packed{};
    gfx::ComputeHandle pipeline{};
    uint64_t fence=0;
    int side=0;
    bool encoded=false;
    void releaseAfterIdle(gfx::Device& dev){
        if(source.valid())dev.destroyTexture(source);
        if(atlas.valid())dev.destroyTexture(atlas);
        if(packed.valid())dev.destroyBuffer(packed);
        if(pipeline.valid())dev.destroyCompute(pipeline);
        *this={};
    }
    bool encode(gfx::Device& dev){
        if(!gpuPrefilterSupported(dev)||!source.valid()||fence||side<8||side>1024||side%2)return false;
        gfx::TextureInfo info{};
        if(!dev.textureInfo(source,info)||info.width!=side||info.height!=side||info.format!=gfx::PixelFormat::RGBA16F)return false;
        const auto token=dev.gpuSubmissionFence();if(!token||token<=dev.gpuCompletedFence())return false;
        fence=token;
        const bool metal=dev.info().backend==gfx::Backend::Metal;
        pipeline=compute::createPipeline(dev,compute::sky_light::allBands(),"Environment GGX irradiance BRDF");
        const auto layout=gfx::rgbaCopyLayout(bandWidth,combinedHeight,8);
        gfx::BufferDesc bd;bd.type=gfx::BufferType::Storage;bd.usage=gfx::Usage::Immutable;bd.size=layout.bytes;bd.label="Environment atlas packed RGBA16F";
        packed=dev.createBuffer(bd);
        gfx::TextureDesc td;td.width=bandWidth;td.height=combinedHeight;td.format=gfx::PixelFormat::RGBA16F;td.filter=gfx::Filter::Linear;td.label="GPU IBL atlas";
        atlas=dev.createTexture(td);
        if(!pipeline.valid()||!packed.valid()||!atlas.valid()||!dev.beginCompute(pipeline))return false;
        bool ok=false;
        try{dev.setComputeTexture(0,source);dev.setComputeBuffer(0,packed);
            const uint32_t uniforms[4]={uint32_t(side),uint32_t(layout.rowPitchBytes/4),0,0};dev.setComputeUniforms(uniforms,sizeof uniforms);
            ok=dev.dispatchChecked(bandWidth*combinedHeight);}
        catch(...){dev.endCompute();throw;}
        dev.endCompute();
        if(!ok||!dev.gpuHealthy()||(metal&&!dev.computeDispatchSucceeded()))return false;
        encoded=dev.copyStorageBufferToTexture2D(packed,atlas,{bandWidth,combinedHeight,0,layout.rowPitchBytes,false,8});
        return encoded;
    }
};
} // namespace nemi::render::environment_ibl
