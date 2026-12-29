#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_hardware.h"
#include "engine/gfx/MetalShaderSource.h"
#include "LumaWeaveHybridAoNativeOpaqueOwner.h"
#include "LumaWeaveHybridNativeQuery.h"

namespace nemi::render::hybrid {
// Dedicated opaque hardware query, no bindless materials/reflection TLAS.
// A globally invalid staged scene emits only unknown candidates, including
// rays nowhere near the malformed primitive. Validity is GPU authored.
#if defined(__EMSCRIPTEN__)
inline constexpr char hybridAoNativeOpaqueQueryGLSL[] = "";
#else
inline constexpr char hybridAoNativeOpaqueQueryGLSL[]=R"S(#version 460
#extension GL_EXT_ray_query : require
layout(local_size_x=64) in;
struct Ray{vec4 originMax,directionEpsilon;};
struct Hit{vec4 distanceBary;uvec4 status;};
layout(std430,binding=12) readonly buffer A{Ray rays[];};
layout(std430,binding=13) writeonly buffer B{Hit hits[];};
layout(std430,binding=14) readonly buffer C{uint validity[];};
layout(std140,binding=16) uniform Params{uvec4 counts;};
layout(binding=17) uniform accelerationStructureEXT scene;
void main(){
 uint i=gl_GlobalInvocationID.x;if(i>=counts.x)return;
 Hit h;h.distanceBary=vec4(0.0);h.status=uvec4(0u);hits[i]=h;
 if(validity[0]!=1u)return;
 Ray r=rays[i];float l=length(r.directionEpsilon.xyz);
 if(!(l>0.999&&l<1.001&&r.directionEpsilon.w>=0.0&&r.originMax.w>r.directionEpsilon.w&&
      r.originMax.w<=1e6&&all(lessThanEqual(abs(r.originMax.xyz),vec3(1e6)))))return;
 rayQueryEXT q;
 rayQueryInitializeEXT(q,scene,gl_RayFlagsOpaqueEXT,counts.y,r.originMax.xyz,
    r.directionEpsilon.w,r.directionEpsilon.xyz,r.originMax.w);
 while(rayQueryProceedEXT(q)){}
 if(rayQueryGetIntersectionTypeEXT(q,true)==gl_RayQueryCommittedIntersectionTriangleEXT){
  uint instanceId=rayQueryGetIntersectionInstanceCustomIndexEXT(q,true);
  uint primitiveId=rayQueryGetIntersectionPrimitiveIndexEXT(q,true);
  if(instanceId==0u||instanceId>counts.z||primitiveId>=counts.w)return;
  h.distanceBary=vec4(rayQueryGetIntersectionTEXT(q,true),rayQueryGetIntersectionBarycentricsEXT(q,true),0.0);
  h.status=uvec4(1u,instanceId,primitiveId,0u);
 }else h.status.x=2u;
 hits[i]=h;
}
)S";
#endif
#if !NEMI_MSL_SOURCE_KEPT  // engine/gfx/MetalShaderSource.h: web and size-optimised non-Apple builds
inline constexpr char hybridAoNativeOpaqueQueryMetal[] = "";
#else
inline constexpr char hybridAoNativeOpaqueQueryMetal[]=R"S(#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal;
using namespace raytracing;
struct Ray{float4 originMax,directionEpsilon;};
struct Hit{float4 distanceBary;uint4 status;};
kernel void cs_main(const device Ray* rays [[buffer(0)]],device Hit* hits [[buffer(1)]],
 const device uint* validity [[buffer(2)]],constant uint4& counts [[buffer(8)]],
 instance_acceleration_structure scene [[buffer(11)]],uint i [[thread_position_in_grid]]){
 if(i>=counts.x)return;
 Hit h;h.distanceBary=float4(0.0);h.status=uint4(0u);hits[i]=h;
 if(validity[0]!=1u)return;
 Ray r=rays[i];float l=length(r.directionEpsilon.xyz);
 if(!(l>0.999&&l<1.001&&r.directionEpsilon.w>=0.0&&r.originMax.w>r.directionEpsilon.w&&
      r.originMax.w<=1e6&&all(abs(r.originMax.xyz)<=float3(1e6))))return;
 ray rr(r.originMax.xyz,r.directionEpsilon.xyz,r.directionEpsilon.w,r.originMax.w);
 intersection_params params;params.assume_geometry_type(geometry_type::triangle);
 intersection_query<triangle_data,instancing> q;q.reset(rr,scene,counts.y,params);
 while(q.next()){if(q.get_candidate_intersection_type()==intersection_type::triangle)q.commit_triangle_intersection();}
 if(q.get_committed_intersection_type()==intersection_type::triangle){
  uint instanceId=q.get_committed_user_instance_id(),primitiveId=q.get_committed_primitive_id();
  if(instanceId==0u||instanceId>counts.z||primitiveId>=counts.w)return;
  h.distanceBary=float4(q.get_committed_distance(),q.get_committed_triangle_barycentric_coord(),0.0);
  h.status=uint4(1u,instanceId,primitiveId,0u);
 }else h.status.x=2u;
 hits[i]=h;
}
)S";
#endif
inline gfx::ComputeHandle createHybridAoNativeOpaqueQuery(gfx::Device& d){
#if defined(__EMSCRIPTEN__)
 (void)d;return {};
#else
 const auto backend=d.info().backend;
 if(!d.gpuHealthy()||!d.supportsCompute()||!d.info().rayTracing||!d.info().rayTracingHardware||
    (backend!=gfx::Backend::Metal&&backend!=gfx::Backend::Vulkan))return {};
 gfx::ComputeDesc desc{};desc.glsl=hybridAoNativeOpaqueQueryGLSL;desc.msl=hybridAoNativeOpaqueQueryMetal;
 desc.label="Native opaque AO guarded hardware candidates";
 desc.vulkanLayout=gfx::VulkanComputeLayout::TextureResourcesRayQuery;
 desc.localSizeX=64;desc.localSizeY=1;return d.createCompute(desc);
#endif
}
bool dispatchHybridAoNativeOpaqueQuery(gfx::Device& d,gfx::ComputeHandle pipeline,
 const HybridAoNativeOpaquePublication& scene,uint64_t world,uint64_t token,
 HybridLightingBuffer rays,HybridLightingBuffer hits,uint32_t count,uint64_t workBudget);
// Hardware candidate vs the independently conservative software traversal
// of the SAME rays. An accepted candidate copies the software evidence
// exactly (including distance). This is an image/evidence validation path,
// NOT an acceleration claim and NOT an independent native miss proof.
// Unknown reference never becomes known. Known disagreement sets conflict;
// unavailable/invalid native coverage remains unknown. The caller retains
// the independent reference for fallback; no second HDR application.
inline gfx::ComputeHandle createHybridAoNativeOpaqueCompare(gfx::Device& d){
 if(!hybridAoComputeBackend(d,5))return {};
 return compute::createPipeline(d,compute::ao_hardware::compare(),"Native AO software concordance");
}
struct HybridAoNativeOpaqueValidationBuffers {
 HybridLightingBuffer rays{},hits{},reference{},accepted{};
};
bool encodeHybridAoNativeOpaqueValidation(gfx::Device& d,
 gfx::ComputeHandle query,gfx::ComputeHandle softwareTrace,gfx::ComputeHandle compare,
 const HybridAoNativeOpaquePublication& native,const HybridAoSoftwareScene& software,uint64_t token,
 const HybridAoNativeOpaqueValidationBuffers& b,uint32_t count,float error,float tolerance,uint64_t workBudget);
}
