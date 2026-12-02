#pragma once
#include "LumaWeaveSdfGpuSampling.h"
namespace aiverse::render::hybrid {
inline std::string sdfGpuTraceSource(bool metal){
 auto s=sdfGpuSamplingSource(metal);
 s+=metal?R"S(
#define V3 float3
#define V4 float4
#define ARGS device const uint4* pages,device const uint* bricks,constant float4* levels,
#define SAMPLE_ARGS pages,bricks,
)S":R"S(
#define V3 vec3
#define V4 vec4
#define ARGS
#define SAMPLE_ARGS
// Caller declares vec4 levels[16] (xyz origin relative to ray frame, w voxel).
)S";
 s+=R"S(
// Result: x travel, y status (0 unknown, 1 approximate hit, 2 clear),
// z selected LOD, w iterations. All levels share truncation and error.
// A zero safe step is unknown, never permission to skip geometry.
V4 sdfTrace(ARGS V3 origin,V3 direction,float limit,float epsilon,
 float truncation,float error,uint levelCount,uint mask,uint capacity,uint steps){
 float n=length(direction);
 if(!(n>0.0)||!(limit>0.0)||!(epsilon>0.0)||!(truncation>0.0)||
 error<0.0||levelCount==0u||levelCount>16u||steps==0u||steps>256u)return V4(0.0);
 direction/=n;
 float travel=0.0;
 for(uint i=0u;i<steps;++i){
  V3 p=origin+direction*travel;
  V3 sampleValue=V3(0.0);uint selected=0u;
  for(uint l=0u;l<levelCount;++l){
   float voxel=levels[l].w;
   if(!(voxel>0.0))continue;
   sampleValue=sdfSample(SAMPLE_ARGS (p-levels[l].xyz)/voxel,l,mask,capacity,voxel,truncation,error);
   if(sampleValue.z>0.0){selected=l;break;}
  }
  if(sampleValue.z<=0.0)return V4(travel,0.0,0.0,float(i+1u));
  // Approximate surface candidate, not an exact triangle intersection.
  if(sampleValue.x+error<=epsilon)return V4(travel,1.0,float(selected),float(i+1u));
  float advance=sampleValue.y*0.9;
  if(!(advance>0.0)||travel+advance<=travel)return V4(travel,0.0,float(selected),float(i+1u));
  if(advance>limit-travel)return V4(limit,2.0,float(selected),float(i+1u));
  travel+=advance;
 }
 return V4(travel,0.0,0.0,float(steps));
}
#undef V3
#undef V4
#undef ARGS
#undef SAMPLE_ARGS
)S";
 return s;
}
}
