#pragma once
#include "LumaWeaveDdgiSpatialLookup.h"
#include "LumaWeaveDdgiLightAccumulation.h"
#include "../gfx/Gfx.h"
namespace aiverse::render::hybrid {
class DdgiSpatialGpu {
 gfx::Device* d_{};
 gfx::ComputeHandle pipeline_{};
 gfx::BufferHandle cells_{},indices_{},surfaces_{},lit_[2]{};
 int active_=-1;
 uint32_t cellCap_{},indexCap_{},surfaceCap_{};
 DdgiSpatialLookupUniforms u_{};
 uint64_t grid_{},geometry_{},lighting_{},fence_{};
 bool unknown_{},valid_{};
 void mark(){auto f=d_->gpuSubmissionFence();unknown_|=!f;fence_=std::max(fence_,f);}
 gfx::BufferHandle allocate(uint64_t bytes){
  gfx::BufferDesc b{};b.type=gfx::BufferType::Storage;b.usage=gfx::Usage::Dynamic;b.size=size_t(bytes);b.label="DDGI spatial cache";return d_->createBuffer(b);
 }
public:
 DdgiSpatialGpu()=default;
 DdgiSpatialGpu(const DdgiSpatialGpu&)=delete;
 DdgiSpatialGpu& operator=(const DdgiSpatialGpu&)=delete;
 bool initialize(gfx::Device& d,uint32_t cells,uint32_t indices,uint32_t surfaces,uint64_t budget){
  uint64_t bytes=uint64_t(cells)*32+uint64_t(indices)*4+uint64_t(surfaces)*240;
  if(d_||cells<2||(cells&(cells-1))||!indices||!surfaces||bytes>budget||bytes>SIZE_MAX||
   !d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return false;
  d_=&d;auto m=ddgiSpatialLookupSource(true),g=ddgiSpatialLookupSource(false);
  gfx::ComputeDesc desc{};desc.msl=m.c_str();desc.glsl=g.c_str();desc.label="DDGI spatial lookup";
  desc.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;desc.storageUniformSlots=9;
  pipeline_=d.createCompute(desc);cells_=allocate(uint64_t(cells)*32);indices_=allocate(uint64_t(indices)*4);surfaces_=allocate(uint64_t(surfaces)*80);
  for(auto& h:lit_)h=allocate(uint64_t(surfaces)*80);
  if(!pipeline_.valid()||!cells_.valid()||!indices_.valid()||!surfaces_.valid()||!lit_[0].valid()||!lit_[1].valid()){shutdownAfterGpuIdle();return false;}
  cellCap_=cells;indexCap_=indices;surfaceCap_=surfaces;return true;
 }
 // Index must be built from this exact validated snapshot.
 bool upload(const DdgiSpatialIndex& index,const DdgiSpatialMaterials& snapshot,uint64_t grid,uint64_t geometry,uint64_t lighting,uint32_t maxCandidates){
  auto& s=snapshot.surfaces();
  if(!d_||!d_->gpuHealthy()||unknown_||(fence_&&d_->gpuCompletedFence()<fence_)||!grid||!geometry||!lighting||!maxCandidates||
   index.cells.size()<2||(index.cells.size()&(index.cells.size()-1))||index.cells.size()>cellCap_||index.indices.size()>indexCap_||s.size()>surfaceCap_||
   !std::isfinite(index.cellSize)||index.cellSize<=0)return false;
  for(auto& c:index.cells)if(c.first>index.indices.size()||c.count>index.indices.size()-c.first||c.count>maxCandidates)return false;
  for(auto i:index.indices)if(i>=s.size())return false;
  valid_=false;active_=-1;mark();
  if(!d_->updateStorageBufferChecked(cells_,index.cells.data(),index.cells.size()*32)||
   (!index.indices.empty()&&!d_->updateStorageBufferChecked(indices_,index.indices.data(),index.indices.size()*4))||
   (!s.empty()&&!d_->updateStorageBufferChecked(surfaces_,s.data(),s.size()*80)))return false;
  u_.counts[1]=uint32_t(index.cells.size());u_.counts[2]=uint32_t(index.indices.size());u_.counts[3]=uint32_t(s.size());
  u_.identity[3]=maxCandidates;u_.params[0]=index.cellSize;grid_=grid;geometry_=geometry;lighting_=lighting;valid_=true;return true;
 }
 bool dispatch(gfx::BufferHandle queries,gfx::BufferHandle output,uint32_t count,uint32_t capacity,
 uint64_t grid,uint32_t gridSlot,uint64_t geometry,uint64_t lighting,float facing,uint64_t maxOps){
  if(!d_||!valid_||!d_->gpuHealthy()||grid!=grid_||geometry!=geometry_||lighting!=lighting_||
   !count||count>capacity||!std::isfinite(facing)||facing<0||facing>=1||
   uint64_t(count)>maxOps/(uint64_t(u_.identity[3])+32))return false;
  gfx::BufferHandle h[]={queries,cells_,indices_,active_<0?surfaces_:lit_[active_],output};
  for(int i=0;i<5;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
  auto u=u_;u.counts[0]=count;u.identity[0]=gridSlot;u.identity[1]=uint32_t(geometry);u.identity[2]=uint32_t(geometry>>32);u.params[1]=facing;
  mark();if(!d_->beginCompute(pipeline_))return false;
  struct End{gfx::Device& d;~End(){d.endCompute();}} end{*d_};
  for(int i=0;i<5;++i)d_->setComputeBuffer(i,h[i]);
  d_->setComputeUniforms(&u,sizeof u);return d_->dispatchChecked(count,1);
 }
 // Publish only after all light batches have been accumulated for every surfel.
 // Ordered stream required; fence gate prevents reuse of an in-flight snapshot.
 bool publishLighting(gfx::ComputeHandle pipeline,gfx::BufferHandle accum,uint32_t accumFloat4Capacity,
 uint64_t grid,uint64_t geometry,uint64_t lighting){
  if(!d_||!valid_||grid!=grid_||geometry!=geometry_||!lighting||lighting<lighting_||
   unknown_||(fence_&&d_->gpuCompletedFence()<fence_))return false;
  int next=active_==0?1:0;
  if(u_.counts[3]){
   mark();
   if(!dispatchDdgiLightPublication(*d_,pipeline,accum,surfaces_,lit_[next],0,u_.counts[3],accumFloat4Capacity,surfaceCap_))return false;
  }
  active_=next;lighting_=lighting;return true;
 }
 gfx::BufferHandle acquireMaterialSource(){
  if(!d_||!valid_)return {};mark();return surfaces_;
 }
 void invalidate(){valid_=false;}
 void shutdownAfterGpuIdle(){
  if(!d_)return;
  for(auto h:{cells_,indices_,surfaces_,lit_[0],lit_[1]})if(h.valid())d_->destroyBuffer(h);
  if(pipeline_.valid())d_->destroyCompute(pipeline_);
  cells_={};indices_={};surfaces_={};lit_[0]={};lit_[1]={};active_=-1;pipeline_={};d_=nullptr;valid_=unknown_=false;fence_=0;
 }
 bool shutdown(){if(!d_)return true;if(unknown_||(fence_&&d_->gpuCompletedFence()<fence_))return false;shutdownAfterGpuIdle();return true;}
};
}
