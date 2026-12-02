#pragma once
#include "LumaWeaveDdgiAtlas.h"
#include "LumaWeaveDdgiVisibility.h"
namespace aiverse::render::hybrid {
// Host shader supplies LOAD_IRR(probe,uv), LOAD_VIS(probe,uv),
// PROBE_OFFSET(probe), PROBE_ENABLED(probe). Loads must be seam-aware.
inline std::string ddgiSamplingSource(bool metal){
 return ddgiOctSource(metal)+ddgiVisibilityWeightSource(metal)+
 std::string(metal?"#define S3 float3\n#define S4 float4\n#define SU3 uint3\n#define SF static\n":"#define S3 vec3\n#define S4 vec4\n#define SU3 uvec3\n#define SF\n")+R"S(
SF S4 ddgiSample(S3 position,S3 normal,S3 origin,SU3 dims,float spacing,
 float traceDistance,float normalBias,float minVariance,float exponent){
 S3 cell=(position-origin)/spacing;
 if(any(cell<S3(0.0))||any(cell>S3(dims-SU3(1u))))return S4(0.0);
 SU3 base=min(SU3(floor(cell)),dims-SU3(2u));
 S3 f=clamp(cell-S3(base),S3(0.0),S3(1.0));
 S3 sum=S3(0.0);float weights=0.0,total=0.0;
 for(uint i=0u;i<8u;++i){
  SU3 corner=SU3(i&1u,(i>>1u)&1u,(i>>2u)&1u),c=base+corner;
  uint probe=c.x+dims.x*(c.y+dims.y*c.z);
  S3 t=mix(S3(1.0)-f,f,S3(corner));
  float w=t.x*t.y*t.z;total+=w;
  if(!PROBE_ENABLED(probe))continue;
  S3 p=origin+S3(c)*spacing+PROBE_OFFSET(probe);
  S3 delta=position+normal*normalBias-p;
  float distance=length(delta);
  S3 dir=distance>1e-6?delta/distance:normal;
  S4 vis=LOAD_VIS(probe,ddgiOctEncode(dir));
  S4 irr=LOAD_IRR(probe,ddgiOctEncode(normal));
  float facing=clamp(dot(normal,-dir)*0.5+0.5,0.0,1.0);
  w*=facing*facing*ddgiVisibilityWeight(vis,distance/traceDistance,minVariance,exponent)*clamp(irr.w,0.0,1.0);
  sum+=irr.xyz*w;weights+=w;
 }
 if(weights<=1e-6)return S4(0.0);
 return S4(sum/weights,clamp(weights/max(total,1e-6),0.0,1.0));
}
#undef S3
#undef S4
#undef SU3
#undef SF
)S";
}
}
