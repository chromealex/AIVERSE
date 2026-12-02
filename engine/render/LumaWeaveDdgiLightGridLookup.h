#pragma once
#include "LumaWeaveDdgiLightGrid.h"
namespace aiverse::render::hybrid {
// Returns cell index, or -1 for no local cell, -2 for invalid coordinate.
// Global indices occupy the first globalCount entries of the exported index array.
inline std::string ddgiLightGridLookupSource(bool metal){
 return std::string(metal?R"S(
#define I3 int3
#define V3 float3
#define FN static
struct DdgiLightCell {int x,y,z;uint first,count,r0,r1,r2;};
#define CELL_ARG device const DdgiLightCell* cells,
#define CELL(i) cells[i]
)S":R"S(
#define I3 ivec3
#define V3 vec3
#define FN
struct DdgiLightCell {int x,y,z;uint first,count,r0,r1,r2;};
#define CELL_ARG
#define CELL(i) ddgiLightCells[i]
)S")+R"S(
FN int ddgiCompareCell(I3 k,DdgiLightCell c){
 if(k.x!=c.x)return k.x<c.x?-1:1;
 if(k.y!=c.y)return k.y<c.y?-1:1;
 if(k.z!=c.z)return k.z<c.z?-1:1;
 return 0;
}
FN int ddgiFindLightCell(CELL_ARG V3 p,float spacing,uint count){
 V3 q=floor(p/spacing);
 if(!(spacing>0.0)||!(q.x>=-1048576.0&&q.x<=1048576.0&&q.y>=-1048576.0&&q.y<=1048576.0&&q.z>=-1048576.0&&q.z<=1048576.0)||count>2147483647u)return -2;
 I3 k=I3(q);uint lo=0u,hi=count;
 for(uint i=0u;i<32u&&lo<hi;++i){
  uint mid=lo+(hi-lo)/2u;int cmp=ddgiCompareCell(k,CELL(mid));
  if(cmp==0)return int(mid);
  if(cmp<0)hi=mid;else lo=mid+1u;
 }
 return -1;
}
#undef I3
#undef V3
#undef FN
#undef CELL_ARG
#undef CELL
)S";
}
}
