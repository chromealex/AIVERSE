#pragma once
#include "LumaWeaveHybridRayGeneration.h"
#include "LumaWeaveHybridScreenShaders.h"
#include <string>
namespace aiverse::render::hybrid {
inline constexpr char fusedUniformBlock[]=R"S(
struct FusedU {
 mat4 vp; mat4 invVP;
 uvec4 rects[15];
 uvec4 extent; // base width,height,levels,budget
 vec4 eye; vec4 light;
 vec4 params; // distance,normal bias,device thickness,startT
 uvec4 flags; // mode,zeroToOne,flipY,reversedZ
 uvec4 frame; // frame seed, output width,height,reserved
};
)S";
inline constexpr char fusedBody[]=R"S(
HYBRID_FN float hybridPlane(vec4 p,uint i,bool zeroToOne){
 if(i==0u)return p.w+p.x;
 if(i==1u)return p.w-p.x;
 if(i==2u)return p.w+p.y;
 if(i==3u)return p.w-p.y;
 if(i==4u)return zeroToOne?p.z:p.w+p.z;
 if(i==5u)return p.w-p.z;
 return p.w-1e-5;
}
// Return clipped segment interval; negative x denotes rejection.
HYBRID_FN vec2 hybridClip(vec4 a,vec4 b,bool zeroToOne){
 float lo=0.0,hi=1.0;
 for(uint i=0u;i<7u;++i){
  float f=hybridPlane(a,i,zeroToOne),g=hybridPlane(b,i,zeroToOne);
  if(f<0.0&&g<0.0)return vec2(-1.0);
  if(f<0.0)lo=max(lo,f/(f-g));
  else if(g<0.0)hi=min(hi,f/(f-g));
  if(lo>=hi)return vec2(-1.0);
 }
 return vec2(lo,hi);
}
HYBRID_FN vec4 hybridClipPixel(vec4 h,vec2 extent,bool zeroToOne,bool flipY,bool reversedZ){
 vec3 q=h.xyz/h.w;
 vec2 uv=q.xy*0.5+vec2(0.5);
 if(flipY)uv.y=1.0-uv.y;
 float z=zeroToOne?q.z:q.z*0.5+0.5;
 if(reversedZ)z=1.0-z;
 return vec4(clamp(uv*extent,vec2(0.0),extent-vec2(0.001)),clamp(z,0.0,1.0),1.0);
}
HYBRID_FN vec3 hybridOct(vec2 e){
 vec3 n=vec3(e,1.0-abs(e.x)-abs(e.y));
 float t=max(-n.z,0.0);
 n.x+=n.x>=0.0?-t:t; n.y+=n.y>=0.0?-t:t;
 return normalize(n);
}
HYBRID_FN uint hybridHash(uint x){
 x^=x>>16u;x*=0x7feb352du;x^=x>>15u;x*=0x846ca68bu;return x^(x>>16u);
}
HYBRID_FN vec2 hybridRandom(uvec2 p,uint frame){
 uint h=hybridHash(p.x^hybridHash(p.y)^hybridHash(frame));
 return vec2(float(h&65535u),float(h>>16u))/65536.0;
}
)S";
inline constexpr char fusedMain[]=R"S(
 if(any(GE(p,u.frame.yz))) RETURN;
 uvec2 fp=min(uvec2((vec2(p)+vec2(0.5))*vec2(u.extent.xy)/vec2(u.frame.yz)),u.extent.xy-uvec2(1));
 float z=LOAD_DEPTH(fp);
 vec4 result=vec4(3,0,0,0);
 vec4 rayOrigin=vec4(0.0),rayDirection=vec4(0.0);
 if((u.flags.w!=0u?1.0-z:z)<1.0){
  vec4 pos=hybridUnproject(vec2(fp)+vec2(0.5),z,u.invVP,vec2(u.extent.xy),u.flags.y!=0u,u.flags.z!=0u);
  vec4 surf=LOAD_SURFACE(fp);
  vec3 N=hybridOct(surf.xy);
  if(surf.z>=0.02 && pos.w>0.0 && length(u.eye.xyz-pos.xyz)>1e-6 && (u.flags.x!=2u||length(u.light.xyz)>1e-6)){
   vec3 D=hybridDirection(pos.xyz,N,u.eye.xyz,u.light.xyz,surf.z,hybridRandom(p,u.frame.x),u.flags.x);
   vec3 origin=pos.xyz+N*u.params.y;
   rayOrigin=vec4(origin,1.0);rayDirection=vec4(D,u.params.x);
   vec4 ca=u.vp*vec4(origin,1.0),cb=u.vp*vec4(origin+D*u.params.x,1.0);
   vec2 interval=hybridClip(ca,cb,u.flags.y!=0u);
   if(interval.x>=0.0)
   {
    vec4 a=hybridClipPixel(mix(ca,cb,interval.x),vec2(u.extent.xy),u.flags.y!=0u,u.flags.z!=0u,u.flags.w!=0u);
    vec4 b=hybridClipPixel(mix(ca,cb,interval.y),vec2(u.extent.xy),u.flags.y!=0u,u.flags.z!=0u,u.flags.w!=0u);
    vec4 hit=TRACE(a.xyz,b.xyz);
    vec2 uv=mix(a.xy,b.xy,hit.y)/vec2(u.extent.xy);
    result=vec4(hit.x,uv,hit.z);
   }
  }
 }
 STORE(result);
 STORE_RAY(rayOrigin,rayDirection);
)S";
inline std::string fusedGLSLSource(bool exportRays=false){
 return std::string(R"S(#version 450
layout(local_size_x=8,local_size_y=8) in;
layout(binding=0,rgba16f) writeonly uniform image2D dst;
layout(binding=4) uniform sampler2D hybridDepthAtlas;
layout(binding=5) uniform sampler2D depthTex;
layout(binding=6) uniform sampler2D surfaceTex;
#define HYBRID_FN
)S")+(exportRays?"layout(std430,binding=12) buffer Rays { vec4 rays[]; };\n#define STORE_RAY(o,d) rays[2u*(p.y*u.frame.y+p.x)]=o; rays[2u*(p.y*u.frame.y+p.x)+1u]=d\n":"#define STORE_RAY(o,d)\n")+screenTraceGLSL+fusedUniformBlock+R"S(
layout(std140,binding=16) uniform Block { FusedU u; };
#define GE(a,b) greaterThanEqual(a,b)
#define RETURN return
#define LOAD_DEPTH(p) texelFetch(depthTex,ivec2(p),0).r
#define LOAD_SURFACE(p) texelFetch(surfaceTex,ivec2(p),0)
#define TRACE(a,b) hybridTrace(u.rects,a,b,u.extent.xy,u.extent.z,u.extent.w,u.params.z,u.params.w)
#define STORE(r) imageStore(dst,ivec2(p),r)
)S"+rayGenerationBody+fusedBody+"void main(){uvec2 p=gl_GlobalInvocationID.xy;"+fusedMain+"}";
}
inline std::string fusedMetalSource(bool exportRays=false){
 return std::string(screenTraceMetal)+R"S(
#define vec2 float2
#define vec3 float3
#define vec4 float4
#define uvec2 uint2
#define uvec4 uint4
#define mat4 float4x4
#define HYBRID_FN static
#define GE(a,b) ((a)>=(b))
#define RETURN return
#define LOAD_DEPTH(p) depthTex.read(p).r
#define LOAD_SURFACE(p) surfaceTex.read(p)
#define TRACE(a,b) hybridTrace(atlas,u.rects,a,b,u.extent.xy,u.extent.z,u.extent.w,u.params.z,u.params.w)
#define STORE(r) dst.write(r,p)
)S"+(exportRays?"#define STORE_RAY(o,d) rays[2u*(p.y*u.frame.y+p.x)]=o; rays[2u*(p.y*u.frame.y+p.x)+1u]=d\n":"#define STORE_RAY(o,d)\n")+fusedUniformBlock+rayGenerationBody+fusedBody+R"S(
kernel void fusedMainKernel(texture2d<float,access::write> dst [[texture(0)]],
 texture2d<float,access::read> atlas [[texture(4)]],
 texture2d<float,access::read> depthTex [[texture(5)]],
 texture2d<float,access::read> surfaceTex [[texture(6)]],
 )S"+(exportRays?"device float4* rays [[buffer(0)]],":"")+R"S(
 constant FusedU& u [[buffer(8)]],uint2 p [[thread_position_in_grid]]){
)S"+fusedMain+"}";
}
}
