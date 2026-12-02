#pragma once
#include "LumaWeaveDdgiVolume.h"
#include <string>
namespace aiverse::render::hybrid {
struct DdgiUpdateBatch {uint32_t first{},probes{},raysPerProbe{};};
class DdgiUpdateCursor {
 uint32_t cursor_{};
public:
 DdgiUpdateBatch next(uint32_t count,uint32_t rays,uint64_t budget,uint32_t maxProbes){
  if(!count||!rays||!maxProbes)return {};
  cursor_%=count;
  uint32_t n=uint32_t(std::min<uint64_t>({budget/rays,maxProbes,count-cursor_,UINT32_MAX/rays}));
  DdgiUpdateBatch b{cursor_,n,rays};cursor_=(cursor_+n)%count;return b;
 }
 void reset(){cursor_=0;}
};
inline std::string ddgiRaySource(bool metal){
 return std::string(metal?"#define D3 float3\n#define D4 float4\n#define DU3 uint3\n#define DF static\n":"#define D3 vec3\n#define D4 vec4\n#define DU3 uvec3\n#define DF\n")+R"S(
DF uint ddgiHash(uint x){x^=x>>16u;x*=0x7feb352du;x^=x>>15u;x*=0x846ca68bu;return x^(x>>16u);}
DF D3 ddgiDirection(uint ray,uint count,uint probe,uint frame){
 float z=1.0-2.0*(float(ray)+0.5)/float(count);
 float a=2.39996323*float(ray)+6.2831853*float(ddgiHash(probe^ddgiHash(frame))&65535u)/65536.0;
 float r=sqrt(max(0.0,1.0-z*z));
 return D3(r*cos(a),r*sin(a),z);
}
DF D3 ddgiProbePosition(uint i,DU3 dims,D3 origin,float spacing,D3 offset){
 uint x=i%dims.x;uint y=(i/dims.x)%dims.y;uint z=i/dims.x/dims.y;
 return origin+D3(float(x),float(y),float(z))*spacing+offset;
}
#undef D3
#undef D4
#undef DU3
#undef DF
)S";
}
}
