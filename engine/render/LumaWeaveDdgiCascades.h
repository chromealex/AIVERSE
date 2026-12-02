#pragma once
#include "LumaWeaveDdgiVolume.h"
#include "LumaWeaveDdgiAtlas.h"
namespace aiverse::render::hybrid {
struct DdgiCascadePlan { DdgiVolumeDesc volume; DdgiAtlasLayout irradiance,visibility; uint64_t bytes{}; };
inline bool planDdgiCascades(uint64_t grid,uint64_t firstVolume,const std::array<double,3>& eye,
 std::array<uint32_t,3> dims,double baseSpacing,uint32_t levels,uint32_t irrRes,uint32_t visRes,
 uint32_t maxExtent,uint64_t budget,std::vector<DdgiCascadePlan>& out){
 if(!grid||!firstVolume||!levels||levels>16||firstVolume>UINT64_MAX-(levels-1)||!std::isfinite(baseSpacing)||baseSpacing<=0)return false;
 uint64_t count=1;
 for(auto d:dims){if(d<2||count>UINT32_MAX/d)return false;count*=d;}
 std::vector<DdgiCascadePlan> next;uint64_t remaining=budget;
 for(uint32_t l=0;l<levels;++l){
  DdgiCascadePlan p{};auto& v=p.volume;
  v.grid=grid;v.volume=firstVolume+l;v.cascade=l;v.dimensions=dims;v.spacing=std::ldexp(baseSpacing,int(l));
  if(!std::isfinite(v.spacing))return false;
  for(int a=0;a<3;++a){
   if(!std::isfinite(eye[a]))return false;
   v.origin[a]=(std::floor(eye[a]/v.spacing)-double(dims[a]/2))*v.spacing;
   if(!std::isfinite(v.origin[a])||!std::isfinite(v.origin[a]+(dims[a]-1)*v.spacing))return false;
  }
  uint64_t metadata=count*48; // probe metadata plus evidence, one GPU copy each
  if(metadata>remaining)return false;
  uint64_t atlasBudget=(remaining-metadata)/3;
  if(!planDdgiAtlas(uint32_t(count),irrRes,maxExtent,atlasBudget,p.irradiance)||
     !planDdgiAtlas(uint32_t(count),visRes,maxExtent,atlasBudget-p.irradiance.bytes,p.visibility))return false;
  p.bytes=metadata+3*(p.irradiance.bytes+p.visibility.bytes);
  remaining-=p.bytes;next.push_back(p);
 }
 out.swap(next);return true;
}
// Grid-local containment and edge fade for later fine/coarse blending.
inline double ddgiCascadeWeight(const DdgiVolumeDesc& v,const std::array<double,3>& position,double fadeCells){
 if(!std::isfinite(v.spacing)||v.spacing<=0||!std::isfinite(fadeCells)||fadeCells<=0)return 0;
 double edge=fadeCells;
 for(int a=0;a<3;++a){
  if(v.dimensions[a]<2||!std::isfinite(position[a]))return 0;
  double x=(position[a]-v.origin[a])/v.spacing;
  if(!std::isfinite(x)||x<0||x>v.dimensions[a]-1)return 0;
  edge=std::min(edge,std::min(x,double(v.dimensions[a]-1)-x));
 }
 double t=std::clamp(edge/fadeCells,0.0,1.0);return t*t*(3-2*t);
}
}
