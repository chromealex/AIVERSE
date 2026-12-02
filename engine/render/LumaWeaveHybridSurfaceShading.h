#pragma once
#include "LumaWeaveHybridSurfaceMetadata.h"
#include "LumaWeaveHybridPbrEvaluate.h"
#include "LumaWeaveHybridDiffuseTransport.h"
namespace aiverse::render::hybrid {
struct HybridSurfaceShadingBuffers {
 HybridLightingBuffer triangles,nodes,rays,hits,metadata,attributes,pbrInputs,pbrOutputs,diffuseInputs,radiance;
};
struct HybridSurfaceShadingPipelines {
 gfx::ComputeHandle attribution,metadata,pbr,diffuse;
};
template<class MaterialGather,class LightingGather,class Order>
bool encodeHybridSurfaceShading(gfx::Device& dev,const HybridSurfaceShadingPipelines& p,
 const HybridSurfaceShadingBuffers& b,const uint32_t (&counts)[4],
 const HybridDiffuseParams& diffuse,uint64_t budget,uint64_t gatherBudget,
 MaterialGather materialGather,LightingGather lightingGather,Order order){
 uint64_t n=counts[0],visits=counts[3];
 if(!n||!counts[1]||!counts[2]||!visits||diffuse.counts[0]!=n||
 gatherBudget>budget||n>(budget-gatherBudget)/3)return false;
 uint64_t traceBudget=budget-gatherBudget-3*n;
 if(n>traceBudget/8/visits)return false;
 HybridLightingBuffer all[]={b.triangles,b.nodes,b.rays,b.hits,b.metadata,b.attributes,b.pbrInputs,b.pbrOutputs,b.diffuseInputs,b.radiance};
 uint64_t sizes[]={uint64_t(counts[1])*48,uint64_t(counts[2])*48,n*32,n*32,
 uint64_t(counts[1])*sizeof(HybridTriangleMetadata),n*sizeof(HybridSurfaceMetadataResult),
 n*sizeof(HybridPbrInput),n*sizeof(HybridPbrOutput),n*sizeof(HybridDiffuseSurface),n*16};
 for(unsigned i=0;i<10;++i){
  if(!all[i].handle.valid()||all[i].bytes<sizes[i])return false;
  for(unsigned j=0;j<i;++j)if(all[i].handle.id==all[j].handle.id)return false;
 }
 if(!p.attribution.valid()||!p.metadata.valid()||!p.pbr.valid()||!p.diffuse.valid()||
 !(diffuse.settings[0]>=0&&diffuse.settings[0]<1)||!(diffuse.settings[1]>0&&diffuse.settings[1]<=1e20f))return false;
 return dispatchHybridAttributionBvh(dev,p.attribution,b.triangles,b.nodes,b.rays,b.hits,counts,traceBudget)&&order()&&
 dispatchHybridMetadata(dev,p.metadata,b.hits,b.metadata,b.attributes,uint32_t(n),counts[1],n)&&order()&&
 materialGather(b,uint32_t(n),gatherBudget/2)&&order()&&
 dispatchHybridPbrEvaluate(dev,p.pbr,b.pbrInputs,b.pbrOutputs,uint32_t(n),n)&&order()&&
 lightingGather(b,uint32_t(n),gatherBudget-gatherBudget/2)&&order()&&
 dispatchHybridDiffuseTransport(dev,p.diffuse,b.diffuseInputs,b.radiance,diffuse,n)&&order();
}
// Material gather certifies hit identity and texture availability before PBR.
// Lighting gather supplies direct and previous irradiance, rejects invalid
// PBR and unsupported alpha/transmission. Host owns actual GPU barriers,
// leases and submission; partial output must never be published.
}
