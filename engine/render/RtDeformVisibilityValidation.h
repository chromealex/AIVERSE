// Checked software-visibility pose jobs share RtDeform's exact kernel and ABI.
// CPU validates every address/parameter span; Metal/Vulkan validate GPU joint slots
// and generated positions before the BVH consumes the pose.
#pragma once
#include "RtDeform.h"
#include "Model.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace aiverse::render {
inline bool rtDeformVisibilityBackendSupported(const gfx::Device& dev){
    const auto b=dev.info().backend;
    return dev.supportsCompute()&&(b==gfx::Backend::Metal||
           (b==gfx::Backend::Vulkan&&dev.supportsComputeGeometryRead()));
}
inline constexpr size_t kRtDeformVisibilityMaxParamFloats=size_t(kMaxPaletteJoints)*12+128;
inline bool rtDeformVisibilityBufferFits(const gfx::Device& dev,gfx::BufferHandle h,uint64_t bytes){
    gfx::BufferInfo info{};
    return h.valid()&&bytes&&dev.bufferInfo(h,info)&&bytes<=info.logicalBytes;
}
inline bool rtDeformVisibilityTexture(const gfx::Device& dev,gfx::TextureHandle h,gfx::TextureInfo& out){
    return h.valid()&&dev.textureInfo(h,out)&&out.format==gfx::PixelFormat::RGBA32F&&
           out.width>0&&out.height>0;
}
inline bool validateRtDeformVisibilityJob(const gfx::Device& dev,const RtDeformJob& j,
        std::span<const float> params,uint32_t paletteCount){
    constexpr uint32_t modes=kRtDeformSkin|kRtDeformBaked|kRtDeformMorph;
    const bool skin=(j.mode&kRtDeformSkin)!=0,baked=(j.mode&kRtDeformBaked)!=0,
               morph=(j.mode&kRtDeformMorph)!=0;
    if(!j.model||(j.mode&~modes)||(skin&&baked)||!j.bufferVertices||
       j.bufferVertices>kRtDeformVisibilityMaxVertices||!j.vertexCount||
       j.firstVertex>j.bufferVertices||j.vertexCount>j.bufferVertices-j.firstVertex||
       j.sourceOffset%4||j.sourceOffset/4>UINT32_MAX-uint64_t(j.bufferVertices)*15||
       (dev.info().backend==gfx::Backend::Vulkan&&!dev.computeGeometryReadable(j.source))||
       !rtDeformVisibilityBufferFits(dev,j.source,j.sourceOffset+uint64_t(j.bufferVertices)*sizeof(ModelVertex))||
       params.size()%4||params.size()>kRtDeformVisibilityMaxParamFloats||
       !std::all_of(params.begin(),params.end(),[](float f){return std::isfinite(f);}))return false;
    const size_t vec4s=params.size()/4;
    const auto spanFits=[&](uint32_t start,size_t count){return start<=vec4s&&count<=vec4s-start;};
    if(skin||baked){
        if(!paletteCount||paletteCount>kMaxPaletteJoints)return false;
        if(skin&&!spanFits(j.params,size_t(paletteCount)*3))return false;
        if(baked){
            gfx::TextureInfo info{};
            if(!spanFits(j.params,(paletteCount+3)/4)||!rtDeformVisibilityTexture(dev,j.bakedTex,info)||
               info.width%3||!std::isfinite(j.bakedRowA)||!std::isfinite(j.bakedRowB)||
               !std::isfinite(j.bakedMix)||j.bakedMix<0||j.bakedMix>1||
               j.bakedRowA<0||j.bakedRowB<0||double(j.bakedRowA)>=info.height||
               double(j.bakedRowB)>=info.height||std::floor(j.bakedRowA)!=j.bakedRowA||
               std::floor(j.bakedRowB)!=j.bakedRowB||
               j.bakedRowA>8388607.f||j.bakedRowB>8388607.f)return false;
            for(uint32_t i=0;i<paletteCount;++i){
                const float f=params[size_t(j.params)*4+i];
                if(f<0||double(f)>=info.width/3||std::floor(f)!=f||f>8388607.f)return false;
            }
        }
    }else if(paletteCount)return false;
    if(morph){
        gfx::TextureInfo info{};
        if(!j.morphActive||j.morphActive>64||!j.morphTargets||j.morphTargets>kMaxMorphTargets||
           j.morphFirstVertex!=j.firstVertex||j.morphVertexCount!=j.vertexCount||
           !spanFits(j.morphParams,32)||!rtDeformVisibilityTexture(dev,j.morphTex,info)||
           j.morphTexWidth!=uint32_t(info.width))return false;
        const uint64_t end=uint64_t(j.morphTexel)+uint64_t(j.morphTargets)*j.vertexCount*2u;
        if(end>uint64_t(info.width)*info.height||end>uint64_t(std::numeric_limits<int>::max()))return false;
        uint64_t seen=0;
        for(uint32_t i=0;i<j.morphActive;++i){
            const auto start=size_t(j.morphParams)*4;
            const float weight=params[start+i],channel=params[start+64+i];
            if(weight==0||channel<0||channel>=j.morphTargets||std::floor(channel)!=channel)return false;
            const uint64_t bit=uint64_t(1)<<uint32_t(channel);
            if(seen&bit)return false;
            seen|=bit;
        }
    }else if(j.morphActive)return false;
    return true;
}
} // namespace aiverse::render
