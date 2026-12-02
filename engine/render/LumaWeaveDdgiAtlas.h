#pragma once
#include <algorithm>
#include <cstdint>
#include <string>
namespace aiverse::render::hybrid {
struct DdgiAtlasLayout {
 uint32_t probes{},resolution{},stride{},columns{},rows{},width{},height{};
 uint64_t bytes{};
 bool tile(uint32_t probe,uint32_t& x,uint32_t& y)const{
  if(probe>=probes||!columns)return false;
  x=(probe%columns)*stride+1;y=(probe/columns)*stride+1;return true;
 }
};
// RGBA16F, one texel border on each side; logical allocation only.
inline bool planDdgiAtlas(uint32_t probes,uint32_t resolution,uint32_t maxExtent,uint64_t budget,DdgiAtlasLayout& out){
 if(!probes||resolution<2||resolution>64||maxExtent<resolution+2)return false;
 uint32_t stride=resolution+2,limit=maxExtent/stride;
 if(uint64_t(limit)*limit<probes)return false;
 uint32_t lo=1,hi=limit;
 while(lo<hi){uint32_t m=lo+(hi-lo)/2;if(uint64_t(m)*m>=probes)hi=m;else lo=m+1;}
 uint32_t columns=lo,rows=uint32_t((uint64_t(probes)+columns-1)/columns);
 uint32_t width=columns*stride,height=rows*stride;
 uint64_t texels=uint64_t(width)*height;
 if(texels>budget/8)return false;
 out={probes,resolution,stride,columns,rows,width,height,texels*8};return true;
}
inline std::string ddgiOctSource(bool metal){
 return std::string(metal?"#define O2 float2\n#define O3 float3\n#define OF static\n":"#define O2 vec2\n#define O3 vec3\n#define OF\n")+R"S(
OF O2 ddgiSign(O2 v){return O2(v.x>=0.0?1.0:-1.0,v.y>=0.0?1.0:-1.0);}
OF O2 ddgiOctEncode(O3 n){
 float s=abs(n.x)+abs(n.y)+abs(n.z);
 if(!(s>0.0))return O2(0.5);
 n/=s;O2 p=n.xy;
 if(n.z<0.0)p=(O2(1.0)-abs(p.yx))*ddgiSign(p);
 return p*0.5+O2(0.5);
}
OF O3 ddgiOctDecode(O2 uv){
 O2 p=uv*2.0-O2(1.0);
 O3 n=O3(p,1.0-abs(p.x)-abs(p.y));
 if(n.z<0.0)n.xy=(O2(1.0)-abs(p.yx))*ddgiSign(p);
 return normalize(n);
}
#undef O2
#undef O3
#undef OF
)S";
}
}
