#pragma once
#include "GiChunkedGeometry.h"
#include "LumaWeaveDdgiSpatialMaterials.h"
namespace aiverse::render::hybrid {
// Transform maps world-space geometry into the same local grid as SDF.
// Lighting callback supplies linear diffuse albedo, direct irradiance and emissive.
template<class Transform,class Lighting>
bool produceDdgiSurfels(const GiChunkedGeometrySnapshot& geometry,double spacing,uint64_t budget,
 Transform&& transform,Lighting&& lighting,std::vector<DdgiSpatialSurface>& out){
 if(!std::isfinite(spacing)||spacing<=0)return false;
 std::vector<DdgiSpatialSurface> next;bool ok=true;
 uint64_t cap=std::min<uint64_t>(budget/sizeof(DdgiSpatialSurface),UINT32_MAX);
 geometry.forEachChunk([&](uint64_t chunk,const GiBounds&,const StaticShadowGeometry& mesh){
  if(!ok)return;
  for(const auto& t:mesh.triangles){
   auto a=transform(t.a),b=transform(t.b),c=transform(t.c);
   std::array<double,3> ab{},ac{},bc{},n{};
   double l0=0,l1=0,l2=0;
   for(int k=0;k<3;++k){
    if(!std::isfinite(a[k])||!std::isfinite(b[k])||!std::isfinite(c[k])){ok=false;return;}
    ab[k]=b[k]-a[k];ac[k]=c[k]-a[k];bc[k]=c[k]-b[k];
    l0+=ab[k]*ab[k];l1+=ac[k]*ac[k];l2+=bc[k]*bc[k];
   }
   n={ab[1]*ac[2]-ab[2]*ac[1],ab[2]*ac[0]-ab[0]*ac[2],ab[0]*ac[1]-ab[1]*ac[0]};
   double len=std::sqrt(n[0]*n[0]+n[1]*n[1]+n[2]*n[2]);
   if(!std::isfinite(len)){ok=false;return;}if(len<1e-12)continue;
   for(auto& x:n)x/=len;
   double divisions=std::ceil(std::sqrt(std::max({l0,l1,l2}))/spacing);
   if(!std::isfinite(divisions)||divisions>4096){ok=false;return;}
   uint32_t m=std::max(1u,uint32_t(divisions));
   uint64_t count=uint64_t(m)*(m+1)/2;
   if(count>cap-next.size()){ok=false;return;}
   for(uint32_t i=0;i<m;++i)for(uint32_t j=0;j<m-i;++j){
    double u=(i+1.0/3)/m,v=(j+1.0/3)/m;
    std::array<double,3> p{};DdgiSpatialSurface s{};
    for(int k=0;k<3;++k){p[k]=a[k]+ab[k]*u+ac[k]*v;s.positionRadius[k]=float(p[k]);s.normal[k]=float(n[k]);}
    s.positionRadius[3]=float(spacing*1.5);s.normal[3]=1;
    if(!lighting(chunk,t.surface,p,n,s.lighting))continue;
    next.push_back(s);
   }
  }
 });
 if(!ok)return false;out.swap(next);return true;
}
}
