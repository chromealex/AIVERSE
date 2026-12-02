#pragma once
#include "LumaWeaveSdfGpuTrace.h"
namespace aiverse::render::hybrid {
inline std::string sdfGpuNormalSource(bool metal){
 auto s=sdfGpuTraceSource(metal);
 s+=metal?R"S(
#define V3 float3
#define V4 float4
#define ARGS device const uint4* pages,device const uint* bricks,
#define PASS pages,bricks,
)S":R"S(
#define V3 vec3
#define V4 vec4
#define ARGS
#define PASS
)S";
 s+=R"S(
// xyz normal, w validity. Evaluate on incident side of unsigned surface.
V4 sdfNormal(ARGS V3 hit,V3 direction,V3 levelOrigin,uint level,
 uint mask,uint capacity,float voxel,float truncation,float error){
 float n=length(direction);
 if(!(n>0.0)||!(voxel>0.0)||!(truncation>0.0)||error<0.0)return V4(0.0);
 direction/=n;
 V3 p=(hit-levelOrigin)/voxel-direction*0.75;
 V3 gradient=V3(0.0);
 for(int axis=0;axis<3;++axis){
  V3 offset=V3(0.0);offset[axis]=0.5;
  V3 a=sdfSample(PASS p+offset,level,mask,capacity,voxel,truncation,error);
  V3 b=sdfSample(PASS p-offset,level,mask,capacity,voxel,truncation,error);
  if(a.z<=0.0||b.z<=0.0)return V4(0.0);
  gradient[axis]=a.x-b.x;
 }
 float magnitude=length(gradient);
 if(!(magnitude>max(4.0*error,voxel*0.001)))return V4(0.0);
 V3 normal=gradient/magnitude;
 if(dot(normal,direction)>0.0)normal=-normal;
 return V4(normal,1.0);
}
#undef V3
#undef V4
#undef ARGS
#undef PASS
)S";
 return s;
}
}
