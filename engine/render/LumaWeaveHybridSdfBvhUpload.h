#pragma once
#include "LumaWeaveHybridSdfBvhController.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_make.h"
#include "LumaWeaveHybridSdfBvh.h"
#include "../gfx/Gfx.h"
#include <cstring>
#include <type_traits>
#include <utility>
namespace nemi::render::hybrid {
// Owner-thread view of the existing storage, pinned through submissionFence.
struct SdfBvhSubmissionView {
 gfx::BufferHandle nodes{},triangles{};
 uint32_t nodeCount{},triangleCount{};
 uint64_t version{},submissionFence{};
 SdfVec3 origin{};
 double coordinateError{};
};
class SdfBvhUpload {
 gfx::Device* dev_{};
 gfx::BufferHandle nodes_{},triangles_{};
 SdfGpuBvhPacket mirror_;
 uint64_t fence_{},borrowFence_{},version_{};
 bool pending_{},used_{},valid_{};
public:
 SdfBvhUpload()=default;
 SdfBvhUpload(const SdfBvhUpload&)=delete;
 SdfBvhUpload& operator=(const SdfBvhUpload&)=delete;
 bool upload(gfx::Device& dev,const SdfGpuBvhPacket& p,uint64_t budget,uint64_t completed){
  if((dev_&&dev_!=&dev)||pending_||(used_&&(!fence_||fence_>completed))||
   (borrowFence_&&borrowFence_>std::min(completed,dev.gpuCompletedFence()))||
   version_==UINT64_MAX||!dev.gpuHealthy()||!dev.supportsCompute()||p.nodes.empty()||p.triangles.empty()||
   p.nodes.size()>UINT32_MAX||p.triangles.size()>UINT32_MAX)return false;
  uint64_t nb=uint64_t(p.nodes.size())*sizeof(SdfGpuNode),tb=uint64_t(p.triangles.size())*sizeof(SdfGpuTriangle);
  if(nb>budget||tb>budget-nb||nb>SIZE_MAX||tb>SIZE_MAX)return false;
  // Copy before touching GPU storage; publishing the CPU mirror cannot throw
  // after a partial device update. A failed checked update invalidates storage.
  if(dev_&&(!valid_||p.nodes.size()!=mirror_.nodes.size()||p.triangles.size()!=mirror_.triangles.size()))return false;
  SdfGpuBvhPacket next;
  try{next=p;}catch(...){return false;}
  if(!dev_){
   dev_=&dev;pending_=true;
   gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Dynamic;
   d.size=size_t(nb);d.data=p.nodes.data();d.label="SDF BVH nodes";nodes_=dev.createBuffer(d);
   d.size=size_t(tb);d.data=p.triangles.data();d.label="SDF BVH triangles";triangles_=dev.createBuffer(d);
   valid_=nodes_.valid()&&triangles_.valid();
   if(valid_){mirror_=std::move(next);++version_;}return valid_;
  }
  pending_=true;
  auto update=[&](auto& old,const auto& next,gfx::BufferHandle h){
   using T=typename std::decay_t<decltype(old)>::value_type;
   size_t i=0;
   while(i<old.size()){
    if(std::memcmp(&old[i],&next[i],sizeof(T))==0){++i;continue;}
    size_t start=i++;
    while(i<old.size()&&std::memcmp(&old[i],&next[i],sizeof(T))!=0)++i;
    if(!dev.updateStorageBufferChecked(h,next.data()+start,(i-start)*sizeof(T),start*sizeof(T)))return false;
   }
   return true;
  };
  if(!update(mirror_.nodes,p.nodes,nodes_)||!update(mirror_.triangles,p.triangles,triangles_)){valid_=false;return false;}
  mirror_=std::move(next);++version_;return true;
 }
 // Content version is independent of the scene revision. It never resets on
 // shutdown, so a certificate cannot silently bind a later upload.
 uint64_t contentVersion()const{return valid_?version_:0;}
 std::optional<SdfBvhSubmissionView> borrowForSubmission(gfx::Device& dev,uint64_t expectedVersion){
  const uint64_t fence=dev.gpuSubmissionFence(),completed=dev.gpuCompletedFence();
  if(!valid_||pending_||!used_||!fence_||fence_>fence||dev_!=&dev||!expectedVersion||expectedVersion!=version_||
   !mirror_.originKnown||!mirror_.origin.finite()||!std::isfinite(mirror_.coordinateError)||
   mirror_.coordinateError<0||!dev.gpuHealthy()||!fence||fence<=completed||fence<borrowFence_)return std::nullopt;
  // Independent of the SDF producer's markUse/markSubmitted protocol.
  // Never unpin merely because a view is canceled or a dispatch fails.
  borrowFence_=fence;
  return SdfBvhSubmissionView{nodes_,triangles_,uint32_t(mirror_.nodes.size()),
   uint32_t(mirror_.triangles.size()),version_,fence,mirror_.origin,mirror_.coordinateError};
 }
 bool markUse(){if(!valid_)return false;pending_=true;return true;}
 void markSubmitted(uint64_t fence){if(pending_){pending_=false;used_=true;fence_=fence;}}
 gfx::BufferHandle nodes()const{return valid_?nodes_:gfx::BufferHandle{};}
 gfx::BufferHandle triangles()const{return valid_?triangles_:gfx::BufferHandle{};}
 bool shutdown(uint64_t completed){if(pending_||(used_&&(!fence_||fence_>completed))||(borrowFence_&&(!dev_||borrowFence_>std::min(completed,dev_->gpuCompletedFence()))))return false;shutdownAfterGpuIdle();return true;}
 void shutdownAfterGpuIdle(){
  if(dev_){if(nodes_.valid())dev_->destroyBuffer(nodes_);if(triangles_.valid())dev_->destroyBuffer(triangles_);}
  dev_=nullptr;nodes_={};triangles_={};mirror_={};fence_=borrowFence_=0;pending_=used_=valid_=false;
 }
};
}
