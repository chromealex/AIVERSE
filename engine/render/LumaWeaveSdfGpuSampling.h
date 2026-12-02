#pragma once
#include <string>
namespace aiverse::render::hybrid {
// Callers provide page and brick buffers, level-relative cell coordinates,
// voxel scale, truncation and total numerical error. No implicit empty space.
inline std::string sdfGpuSamplingSource(bool metal){
 std::string s=metal?R"S(
#define I3 int3
#define F3 float3
#define U3 uint3
#define PAGES device const uint4* pages,
#define BRICKS device const uint* bricks,
#define PASS_P pages,
#define PASS_B bricks,
)S":R"S(
#define I3 ivec3
#define F3 vec3
#define U3 uvec3
#define PAGES
#define BRICKS
#define PASS_P
#define PASS_B
// Caller declares readonly uint/uvec4 arrays bricks and pages.
)S";
 s+=R"S(
uint sdfHash(I3 p,uint l){
 U3 u=U3(p);
 uint h=u.x*73856093u ^ u.y*19349663u ^ u.z*83492791u ^ l*2654435761u;
 h^=h>>16;h*=0x7feb352du;h^=h>>15;return h;
}
uint sdfLookup(PAGES I3 p,uint l,uint mask,uint capacity){
 uint h=sdfHash(p,l);
 for(uint i=0u;i<32u&&i<=mask;++i){
  uint k=((h+i)&mask)*2u;
  U3 key=U3(pages[k].xyz);
  uint slot=pages[k+1u].x;
  if(slot==0u)return 0u;
  if(all(key==U3(p))&&pages[k].w==l)return slot<=capacity?slot:0u;
 }
 return 0u;
}
I3 sdfFloorBrick(I3 p){
 I3 q=p/8;
 I3 r=p-q*8;
 return q-I3(r.x<0?1:0,r.y<0?1:0,r.z<0?1:0);
}
float sdfRead(PAGES BRICKS I3 p,uint l,uint mask,uint capacity,float truncation){
 I3 b=sdfFloorBrick(p),c=p-b*8;
 uint slot=sdfLookup(PASS_P b,l,mask,capacity);
 if(slot==0u)return -1.0;
 uint i=uint(c.x+8*(c.y+8*c.z));
 uint word=bricks[(slot-1u)*256u+i/2u];
 return float((word>>((i&1u)*16u))&65535u)*(truncation/65535.0);
}
// x=interpolated distance, y=conservative lower bound, z=validity.
F3 sdfSample(PAGES BRICKS F3 cell,uint l,uint mask,uint capacity,float voxel,float truncation,float error){
 if(any(abs(cell)>F3(1048576.0))||voxel<=0.0||truncation<=0.0||error<0.0)return F3(0.0);
 F3 q=cell-F3(0.5),f=q-floor(q);
 I3 base=I3(floor(q));
 float value=0.0,lower=0.0;
 for(int z=0;z<2;++z)for(int y=0;y<2;++y)for(int x=0;x<2;++x){
  I3 o=I3(x,y,z);
  float d=sdfRead(PASS_P PASS_B base+o,l,mask,capacity,truncation);
  if(d<0.0)return F3(0.0);
  float w=(x!=0?f.x:1.0-f.x)*(y!=0?f.y:1.0-f.y)*(z!=0?f.z:1.0-f.z);
  value+=d*w;lower=max(lower,d-length(F3(o)-f)*voxel-error);
 }
 return F3(value,lower,1.0);
}
#undef I3
#undef F3
#undef U3
#undef PAGES
#undef BRICKS
#undef PASS_P
#undef PASS_B
)S";
 return s;
}
}
