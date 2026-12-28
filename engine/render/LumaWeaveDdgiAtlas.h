#pragma once
#include <algorithm>
#include <cstdint>
namespace nemi::render::hybrid {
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
}
