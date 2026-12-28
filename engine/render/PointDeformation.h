#pragma once
#include "Model.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/dents.h"
#include "engine/gfx/Gfx.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace nemi::render {
struct alignas(16) PointPush {
    float3 center;
    float radius;
    float3 delta;
    float pad=0;
};
static_assert(sizeof(PointPush)==32);

// Compact support in the original mesh coordinates. Use the same gradient
// for surface tangents and bitangents so highlights follow the dent.
inline float3 pointDisplacement(float3 position,const std::vector<PointPush>& pushes,
                                float3* tangent=nullptr,float3* bitangent=nullptr){
    float3 displacement{};
    const float3 t=tangent?*tangent:float3{},b=bitangent?*bitangent:float3{};
    for(const auto& push:pushes){
        const auto d=position-push.center;
        const float inv=1.f/(push.radius*push.radius);
        const float w=std::max(0.f,1.f-dot(d,d)*inv);
        displacement=displacement+push.delta*(w*w);
        const auto gradient=d*(-4.f*w*inv);
        if(tangent)*tangent=*tangent+push.delta*dot(gradient,t);
        if(bitangent)*bitangent=*bitangent+push.delta*dot(gradient,b);
    }
    return displacement;
}
inline void deformVertex(ModelVertex& v,const std::vector<PointPush>& pushes){
    float3 t{v.tangent.x,v.tangent.y,v.tangent.z};
    auto b=cross(v.nrm,t);
    v.pos=v.pos+pointDisplacement(v.pos,pushes,&t,&b);
    const auto normal=cross(t,b);
    if(dot(normal,normal)>1e-12f&&dot(t,t)>1e-12f){
        v.nrm=normalize(normal);
        t=normalize(t);
        v.tangent={t.x,t.y,t.z,v.tangent.w};
    }
}

// The twin on the GPU, engine/compute/shaders/dents.fdg: storage buffers contain position, tangent, bitangent triples and pairs of
// center/radius, delta/padding.
inline gfx::ComputeHandle createPointDeformation(gfx::Device& dev){
    return compute::createPipeline(dev,compute::dents::pushPoints(),"Object deformation");
}
inline bool dispatchPointDeformation(gfx::Device& dev,gfx::ComputeHandle pipeline,
        gfx::BufferHandle source,gfx::BufferHandle points,gfx::BufferHandle output,
        uint32_t count,uint32_t controls){
    if(!pipeline.valid()||!source.valid()||!points.valid()||!output.valid()||
       source==output||points==output||!count||!controls)return false;
    gfx::BufferInfo src{},push{},dst{};
    if(!dev.bufferInfo(source,src)||!dev.bufferInfo(points,push)||!dev.bufferInfo(output,dst)||
        uint64_t(count)*48>src.logicalBytes||uint64_t(count)*48>dst.logicalBytes||
        uint64_t(controls)*32>push.logicalBytes||!dev.beginCompute(pipeline))return false;
    dev.setComputeBuffer(0,source);dev.setComputeBuffer(1,points);dev.setComputeBuffer(2,output);
    uint32_t params[4]={count,controls,0,0};
    dev.setComputeUniforms(params,sizeof params);
    bool ok=dev.dispatchChecked(count);
    dev.endCompute();return ok;
}
} // namespace nemi::render
