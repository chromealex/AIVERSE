#pragma once
#include "LumaWeaveDdgiIndexedCandidates.h"
namespace aiverse::render::hybrid {
class DdgiLightGridGpu {
 gfx::Device* d_{};gfx::ComputeHandle pipeline_{};gfx::BufferHandle cells_{},indices_{};
 uint32_t cellCap_{},indexCap_{},cellCount_{},indexCount_{},globalCount_{},lightCount_{},maxList_{};
 float spacing_{};uint64_t revision_{},fence_{};bool unknown_{},valid_{};
 void mark(){auto f=d_->gpuSubmissionFence();unknown_|=!f;fence_=std::max(fence_,f);}
 gfx::BufferHandle allocate(uint64_t bytes){gfx::BufferDesc b{};b.type=gfx::BufferType::Storage;b.usage=gfx::Usage::Dynamic;b.size=size_t(bytes);b.label="DDGI light grid";return d_->createBuffer(b);}
public:
 DdgiLightGridGpu()=default;
 DdgiLightGridGpu(const DdgiLightGridGpu&)=delete;
 DdgiLightGridGpu& operator=(const DdgiLightGridGpu&)=delete;
 bool initialize(gfx::Device& d,uint32_t cells,uint32_t indices,uint64_t budget){
  uint64_t bytes=uint64_t(cells)*32+uint64_t(indices)*4;
  if(d_||!cells||!indices||cells>INT32_MAX||bytes>budget||bytes>SIZE_MAX||!d.gpuHealthy())return false;
  d_=&d;pipeline_=createDdgiIndexedCandidatesPipeline(d);cells_=allocate(uint64_t(cells)*32);indices_=allocate(uint64_t(indices)*4);
  if(!pipeline_.valid()||!cells_.valid()||!indices_.valid()){shutdownAfterGpuIdle();return false;}
  cellCap_=cells;indexCap_=indices;return true;
 }
 bool upload(const DdgiLightGrid& grid,uint64_t revision){
  if(!d_||!revision||revision<revision_||unknown_||(fence_&&d_->gpuCompletedFence()<fence_))return false;
  std::vector<DdgiLightGrid::GpuCell> cells;std::vector<uint32_t> ids;uint32_t global=0;float spacing=0;
  if(!grid.exportGpu(revision,uint64_t(cellCap_)*32+uint64_t(indexCap_)*4,cells,ids,global,spacing)||
   cells.size()>cellCap_||ids.size()>indexCap_)return false;
  uint64_t maxList=global;for(auto& c:cells)maxList=std::max(maxList,uint64_t(global)+c.count);
  if(maxList>grid.lightCount())return false;
  valid_=false;mark();
  if((!cells.empty()&&!d_->updateStorageBufferChecked(cells_,cells.data(),cells.size()*32))||
   (!ids.empty()&&!d_->updateStorageBufferChecked(indices_,ids.data(),ids.size()*4)))return false;
  cellCount_=uint32_t(cells.size());indexCount_=uint32_t(ids.size());globalCount_=global;
  lightCount_=grid.lightCount();maxList_=uint32_t(maxList);spacing_=spacing;revision_=revision;valid_=true;return true;
 }
 // Indexed shortening requires caller certification of coordinate validity AND
 // conservative CPU/GPU cell boundary parity for every surface in the batch.
 // Otherwise use dense dispatch over the original light list.
 uint32_t listWidth(uint64_t revision,uint32_t lights,bool certified)const{
  return valid_&&revision==revision_&&lights==lightCount_&&certified?maxList_:lights;
 }
 bool dispatch(gfx::ComputeHandle dense,gfx::BufferHandle surfaces,gfx::BufferHandle lights,gfx::BufferHandle output,
 uint64_t revision,uint32_t lightCount,bool certified,const DdgiLightCandidateUniforms& tile,
 uint32_t surfaceCapacity,uint32_t lightCapacity,uint32_t pairCapacity,uint64_t maxPairs){
  if(!d_||lightCount>lightCapacity)return false;
  uint32_t width=listWidth(revision,lightCount,certified);
  if(uint64_t(tile.counts[2])+tile.counts[3]>width)return false;
  mark();
  if(!valid_||revision!=revision_||lightCount!=lightCount_||!certified)
   return dispatchDdgiLightCandidates(*d_,dense,surfaces,lights,output,tile,surfaceCapacity,lightCapacity,pairCapacity,maxPairs);
  DdgiIndexedCandidateUniforms u{};
  for(int i=0;i<4;++i)u.tile[i]=tile.counts[i];
  u.counts[0]=lightCount_;u.counts[1]=cellCount_;u.counts[2]=globalCount_;u.counts[3]=indexCount_;
  u.params[0]=spacing_;u.params[1]=tile.params[0];
  return dispatchDdgiIndexedCandidates(*d_,pipeline_,surfaces,lights,output,cells_,indices_,u,surfaceCapacity,lightCapacity,cellCap_,indexCap_,pairCapacity,maxPairs);
 }
 void invalidate(){valid_=false;}
 void shutdownAfterGpuIdle(){
  if(!d_)return;
  for(auto h:{cells_,indices_})if(h.valid())d_->destroyBuffer(h);
  if(pipeline_.valid())d_->destroyCompute(pipeline_);
  d_=nullptr;cells_={};indices_={};pipeline_={};revision_=fence_=0;unknown_=valid_=false;
 }
 bool shutdown(){if(!d_)return true;if(unknown_||(fence_&&d_->gpuCompletedFence()<fence_))return false;shutdownAfterGpuIdle();return true;}
};
}
