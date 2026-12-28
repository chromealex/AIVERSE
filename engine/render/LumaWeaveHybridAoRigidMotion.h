#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridAoTemporal.h"
#include "LumaWeaveAoMotionRaster.h"
#include <span>
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createHybridAoRigidMotion(gfx::Device& dev){
 if(!dev.gpuHealthy()||!dev.supportsCompute()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::ao_screen::moved(),"Native AO rigid motion guide");
}
// Three fence-gated slots. CPU poses are uploaded outside render encoders;
// guide remains borrowed through the current submission and all AO consumers.
class HybridAoRigidMotionOwner {
 struct Slot {HybridLightingBuffer table{},guide{};uint64_t fence{},bytes{};bool quarantined{};};
 std::array<Slot,3> slots_{};
 gfx::Device* device_{};
 gfx::ComputeHandle pipeline_{};
 void release(Slot& s){
  if(device_)for(auto b:{s.table,s.guide})if(b.handle.valid())device_->destroyBuffer(b.handle);
  s={};
 }
public:
 HybridAoRigidMotionOwner()=default;
 HybridAoRigidMotionOwner(const HybridAoRigidMotionOwner&)=delete;
 HybridAoRigidMotionOwner& operator=(const HybridAoRigidMotionOwner&)=delete;
 uint64_t bytes()const{uint64_t n=0;for(auto& s:slots_)n+=s.bytes;return n;}
 HybridAoMotionInput run(gfx::Device& dev,gfx::TextureHandle identity,std::span<const HybridAoRigidMotionRow> rows,
  HybridLightingBuffer receivers,const HybridAoReceiverParams& receiver,const HybridAoTemporalSettings& temporal,
  const HybridAoRigidMotionSettings& config){
  HybridAoMotionInput out{};
  uint64_t n=uint64_t(receiver.dimensions[0])*receiver.dimensions[1];
  uint64_t full=uint64_t(receiver.dimensions[2])*receiver.dimensions[3];
  uint64_t completed=dev.gpuCompletedFence(),fence=dev.gpuSubmissionFence();
  if((device_&&device_!=&dev)||!dev.gpuHealthy()||!config.valid()||!temporal.valid()||!temporal.motionGeometryCertified||
   !fence||fence<=completed||!n||n>UINT32_MAX/4||n>SIZE_MAX/48||n>config.workBudget||!full||full>config.targetBudget/config.targetStride()||
   rows.empty()||rows.size()>config.maxRows||!identity.valid()||!receivers.handle.valid()||n>receivers.bytes/48)return out;
  gfx::TextureInfo info{};
  if(!dev.textureInfo(identity,info)||info.format!=(config.includeDeformed?gfx::PixelFormat::RGBA32F:gfx::PixelFormat::RGBA16F)||info.width!=int(receiver.dimensions[2])||info.height!=int(receiver.dimensions[3]))return out;
  const uint64_t tb=rows.size()*sizeof(HybridAoRigidMotionRow),gb=n*48;
  if(tb>config.memoryBudget||gb>config.memoryBudget-tb)return out;
  device_=&dev;if(!pipeline_.valid())pipeline_=createHybridAoRigidMotion(dev);if(!pipeline_.valid())return out;
  Slot* chosen=nullptr;
  for(auto& s:slots_)if(!s.quarantined&&s.fence<=completed&&s.table.handle.valid()&&s.guide.handle.valid()&&s.table.bytes>=tb&&s.guide.bytes>=gb){chosen=&s;break;}
  for(auto& s:slots_)if(&s!=chosen&&!s.quarantined&&s.fence<=completed&&s.bytes&&
   (bytes()>config.memoryBudget||(!chosen&&tb+gb>config.memoryBudget-bytes())))release(s);
  if(bytes()>config.memoryBudget)return out;
  if(!chosen){
   for(auto& s:slots_)if(!s.quarantined&&s.fence<=completed&&!s.bytes){chosen=&s;break;}
   if(!chosen)for(auto& s:slots_)if(!s.quarantined&&s.fence<=completed){release(s);chosen=&s;break;}
   if(!chosen||tb+gb>config.memoryBudget-bytes())return out;
   chosen->bytes=tb+gb;
   gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Dynamic;d.size=size_t(tb);d.label="AO rigid pose table";
   chosen->table={dev.createBuffer(d),tb};d.size=size_t(gb);d.label="AO rigid guide";
   chosen->guide={dev.createBuffer(d),gb};
   if(!chosen->table.handle.valid()||!chosen->guide.handle.valid()){chosen->quarantined=true;return out;}
  }
  chosen->fence=fence;
  if(!dev.updateStorageBufferChecked(chosen->table.handle,rows.data(),size_t(tb)))return out;
  if(!dev.beginCompute(pipeline_))return out;
  bool encoded=false;
  {
   struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
   dev.setComputeTexture(0,identity);dev.setComputeBuffer(0,receivers.handle);dev.setComputeBuffer(1,chosen->table.handle);
   dev.setComputeBuffer(2,chosen->guide.handle);
   uint32_t u[]={receiver.dimensions[0],receiver.dimensions[1],receiver.dimensions[2],receiver.dimensions[3],uint32_t(rows.size()),config.includeDeformed?1u:0u,0,0};
   dev.setComputeUniforms(u,sizeof u);encoded=dev.dispatchChecked(uint32_t(n));
  }
  if(!dev.gpuHealthy()||dev.gpuSubmissionFence()!=fence){chosen->quarantined=true;return out;}
  if(!encoded)return out;
  out.guides=chosen->guide;out.world=temporal.world;out.camera=temporal.camera;out.epoch=temporal.epoch;out.sceneRevision=temporal.sceneRevision;
  out.sequence=temporal.sequence;out.previousSequence=temporal.sequence-1;out.width=receiver.dimensions[0];out.height=receiver.dimensions[1];
  out.fullWidth=receiver.dimensions[2];out.fullHeight=receiver.dimensions[3];out.certified=true;return out;
 }
 bool canShutdown(uint64_t completed)const{for(const auto& s:slots_)if(s.quarantined||s.fence>completed)return false;return true;}
 void shutdownAfterGpuIdle(){for(auto& s:slots_)release(s);if(device_&&pipeline_.valid())device_->destroyCompute(pipeline_);device_=nullptr;pipeline_={};}
};
}
