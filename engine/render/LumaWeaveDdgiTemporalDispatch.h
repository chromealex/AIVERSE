#pragma once
#include "LumaWeaveDdgiTemporal.h"
#include "LumaWeaveDdgiIrradianceDispatch.h"
#include <cmath>
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createDdgiTemporalPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=ddgiTemporalSource(true),g=ddgiTemporalSource(false);
 gfx::ComputeDesc desc{};desc.msl=m.c_str();desc.glsl=g.c_str();
 desc.label="DDGI temporal";desc.vulkanLayout=gfx::VulkanComputeLayout::TextureResources;
 return d.createCompute(desc);
}
struct DdgiTemporalPolicy {float hysteresis=.95f,threshold=.25f,fast=.7f,unknownDecay=.9f;};
inline bool dispatchDdgiTemporal(gfx::Device& d,gfx::ComputeHandle pipeline,
 gfx::TextureHandle history,gfx::TextureHandle fresh,gfx::TextureHandle dst,
 const DdgiAtlasLayout& a,DdgiUpdateBatch b,DdgiTemporalPolicy p,bool reset,bool visibility,uint64_t maxTexels){
 if(!validDdgiAtlas(a)||!pipeline.valid()||!history.valid()||!fresh.valid()||!dst.valid()||
 history.id==fresh.id||history.id==dst.id||fresh.id==dst.id||
 uint64_t(b.first)+b.probes>a.probes||!d.gpuHealthy())return false;
 uint64_t n=uint64_t(a.width)*a.height;
 if(n>maxTexels||n>UINT32_MAX)return false;
 for(float v:{p.hysteresis,p.fast,p.unknownDecay})if(!std::isfinite(v)||v<0||v>1)return false;
 if(!std::isfinite(p.threshold)||p.threshold<0)return false;
 DdgiTemporalUniforms u{};
 u.extent[0]=a.width;u.extent[1]=a.height;u.extent[2]=reset;u.extent[3]=visibility;
 u.tile[0]=a.stride;u.tile[1]=a.columns;u.tile[2]=b.first;u.tile[3]=b.probes;
 u.params[0]=p.hysteresis;u.params[1]=p.threshold;u.params[2]=p.fast;u.params[3]=p.unknownDecay;
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 if(!d.bindComputeStorageTexture(0,dst))return false;
 int base=d.info().backend==gfx::Backend::Metal?4:0;
 d.setComputeTexture(base,history);d.setComputeTexture(base+1,fresh);
 d.setComputeUniforms(&u,sizeof u);return d.dispatchChecked(uint32_t(n),1);
}
// Logical publication within one ordered GPU stream, not completion evidence.
class DdgiHistoryState {
 uint64_t geometry_{},lighting_{};unsigned index_{};bool valid_{};
public:
 bool needsReset(uint64_t geometry,uint64_t lighting)const{
  return !valid_||geometry!=geometry_||lighting!=lighting_;
 }
 unsigned current()const{return index_;}
 unsigned destination()const{return index_^1u;}
 bool valid()const{return valid_;}
 void invalidate(){valid_=false;}
 bool publish(uint64_t geometry,uint64_t lighting,bool irradianceEncoded,bool visibilityEncoded){
  if(!geometry||!lighting||!irradianceEncoded||!visibilityEncoded){invalidate();return false;}
  geometry_=geometry;lighting_=lighting;index_^=1u;valid_=true;return true;
 }
};
}
