// Generic presentation compute cull for the already-selected ripple packets.
// Never modifies simulation state or needs CPU readback in production.
#pragma once
#include "engine/gfx/Gfx.h"
#include <array>
#include <cstdint>
#include <cstddef>
namespace aiverse::render {
inline constexpr uint32_t kRippleCullWidth=64,kRippleCullRows=64,kRippleCullMaxDraws=4096;
struct alignas(16) NereidRippleCullRow {
    std::array<float,4> bounds{}; // minX,minZ,maxX,maxZ, camera origin relative
    std::array<uint32_t,4> range{}; // first,count,certified,unused
};
static_assert(sizeof(NereidRippleCullRow)==32);
inline constexpr const char* kNereidRippleCullCS=R"(
layout(local_size_x=64,local_size_y=1,local_size_z=1) in;
struct CullRow { vec4 bounds; uvec4 range; };
layout(std430,binding=12) readonly buffer Rows { CullRow rows[]; };
layout(binding=4) uniform sampler2D atlas;
layout(std140,binding=16) uniform Params { uvec4 info; };
layout(rgba16f,binding=0) writeonly uniform highp image2D maskOut;
vec4 fetchRipple(uint eventIndex,uint part){
    uint t=eventIndex*2u+part;
    return texelFetch(atlas,ivec2(int(t%256u),int(t/256u)),0);
}
void main(){
    uint draw=gl_GlobalInvocationID.x;
    if(draw>=info.x)return;
    CullRow row=rows[draw];
    uint count=min(row.range.y,16u);
    uint mask=0u;
    for(uint i=0u;i<count;++i){
        bool keep=true;
        uint eventIndex=row.range.x+i;
        // Invalid/unknown ranges must never remove an event.
        if(row.range.z!=0u && eventIndex<info.y){
            vec4 r=fetchRipple(eventIndex,0u);
            vec4 shape=fetchRipple(eventIndex,1u);
            // Only ordinary circular Gaussian events are certified here.
            // Filtered/elliptical wakes, unbounded and nonfinite inputs keep all.
            if(shape.w<=0.5 && r.z>=0.0 && r.z<=1000.0 &&
               all(lessThanEqual(abs(r.xy),vec2(100000.0))) &&
               all(lessThanEqual(abs(row.bounds),vec4(100000.0)))){
                vec2 lo=row.bounds.xy,hi=row.bounds.zw;
                vec2 nearDelta=max(max(lo-r.xy,r.xy-hi),vec2(0));
                vec2 farDelta=max(abs(lo-r.xy),abs(hi-r.xy));
                // 16m beyond original ring implies exp(-512), below
                // representable float32. Extra 1m for numerical/bounds error.
                float outer=r.z+17.0, inner=max(0.0,r.z-17.0);
                if(dot(nearDelta,nearDelta)>outer*outer ||
                   (inner>0.0&&dot(farDelta,farDelta)<inner*inner))keep=false;
            }
        }
        if(keep)mask|=1u<<i;
    }
    // Four nibbles are exact in half precision; no 16-bit integer rounding.
    imageStore(maskOut,ivec2(int(draw%64u),int(draw/64u)),
        vec4(float(mask&15u),float((mask>>4u)&15u),
             float((mask>>8u)&15u),float((mask>>12u)&15u)));
}
)";
inline bool supportsNereidRippleCull(gfx::Device& d){
    return d.info().backend==gfx::Backend::GLES3&&d.supportsCompute()&&
        d.supportsGlesComputeResources(1,1)&&d.maxFragmentTextureSlots()>=9&&
        d.supportsStorageTexture(gfx::PixelFormat::RGBA16F,gfx::TextureDimension::Texture2D);
}
inline gfx::ComputeHandle createNereidRippleCull(gfx::Device& d){
    if(!supportsNereidRippleCull(d))return {};
    gfx::ComputeDesc desc{};desc.glsl=kNereidRippleCullCS;
    desc.glesPortable=true;desc.glesBufferMask=1;desc.glesSampledMask=1;
    desc.glesRgba16fOutput=true;desc.label="NEREID ripple conservative compute mask";
    return d.createCompute(desc);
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
