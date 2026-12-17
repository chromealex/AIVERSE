#pragma once
#include "engine/gfx/Gfx.h"
#include <string>

namespace aiverse::physics {
// Seven float4 values per pair: A[3], B[3] in B's frame, and the centre delta.
// One float4 result: oriented axis.xyz and signed separation.w.
inline std::string meshPairAxesShader(bool metal,bool es=false){
#define AIV_PAIR_AXES(...) #__VA_ARGS__
    const char* axes=
#include "third_party/box3d/src/mesh_pair_axes.inl"
    ;
#undef AIV_PAIR_AXES
    std::string src;
    if(metal)src=R"(#include <metal_stdlib>
using namespace metal;
#define V float3
#define V4 float4
kernel void cs_main(const device float4* pairs [[buffer(0)]],device float4* outputPairs [[buffer(1)]],
    constant uint4& counts [[buffer(8)]],uint idx [[thread_position_in_grid]]){
)";
    else src=std::string(es?"#version 310 es\nprecision highp float;\nprecision highp int;\n":"#version 450\n")+R"(
#define V vec3
#define V4 vec4
layout(local_size_x=64) in;
layout(std430,binding=0) readonly buffer MeshPairs {vec4 pairs[];};
layout(std430,binding=1) writeonly buffer MeshResults {vec4 outputPairs[];};
layout(std140,binding=8) uniform Params {uvec4 counts;};
void main(){uint idx=gl_GlobalInvocationID.x;
)";
    return src+R"(
#define sub(x,y) ((x)-(y))
#define negate(x) (-(x))
#define cp cross
#define dp dot
#define absolute abs
#define unit normalize
#define lo min
#define hi max
    if(idx>=counts.x)return;
    V a[3],b[3],normal;
    float gap;
    uint start=7u*idx;
    for(uint t=0u;t<3u;++t){a[t]=pairs[start+t].xyz;b[t]=pairs[start+3u+t].xyz;}
    V centres=pairs[start+6u].xyz;
)"+axes+R"(
    outputPairs[idx]=V4(normal,gap);
}
)";
}

inline gfx::ComputeHandle createMeshPairAxes(gfx::Device& dev){
    const auto metal=meshPairAxesShader(true),glsl=meshPairAxesShader(false);
    gfx::ComputeDesc desc{metal.c_str(),glsl.c_str(),"Mesh pair axes"};
    desc.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;
    desc.storageUniformSlots=9;desc.glesPortable=true;desc.glesBufferMask=3;
    return dev.createCompute(desc);
}
inline bool dispatchMeshPairAxes(gfx::Device& dev,gfx::ComputeHandle pipeline,
        gfx::BufferHandle input,gfx::BufferHandle output,uint32_t count){
    gfx::BufferInfo src{},dst{};
    if(!pipeline.valid()||!input.valid()||!output.valid()||input==output||!count||
       !dev.bufferInfo(input,src)||!dev.bufferInfo(output,dst)||
       uint64_t(count)*112>src.logicalBytes||uint64_t(count)*16>dst.logicalBytes||
       !dev.beginCompute(pipeline))return false;
    dev.setComputeBuffer(0,input);dev.setComputeBuffer(1,output);
    const uint32_t params[]={count,0,0,0};
    dev.setComputeUniforms(params,sizeof params);
    const bool ok=dev.dispatchChecked(count);
    dev.endCompute();return ok;
}
} // namespace aiverse::physics
