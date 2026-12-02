#pragma once
#include "LumaWeavePostProcess.h"
namespace aiverse::render::hybrid {
// Device-thread host. Call before Renderer3D begins the view.
// Caller owns composite output and neutral texture through final submission.
class HybridHost {
 HybridCoordinator coordinator_;
 gfx::Device* device_{};
 bool frameOpen_{};
public:
 bool initialize(gfx::Device& dev,uint64_t budget){
  if(!coordinator_.init(dev,budget))return false;
  device_=&dev;return true;
 }
 bool beginFrame(float completedGpuMs,float targetMs,bool thermalPressure){
  if(!device_||frameOpen_)return false;
  coordinator_.observeFrame(completedGpuMs,targetMs,thermalPressure);
  frameOpen_=true;return true;
 }
 bool configureView(LumaWeavePostProcess& post,const ViewResourceKey& key,
 FusedUniforms uniforms,uint32_t steps,uint32_t modes,uint32_t textureLimit,
 uint64_t completedFence,CompositeInputs inputs,gfx::TextureHandle output){
  if(!frameOpen_||!modes||modes>7||!steps||steps>256||!output.valid()||!inputs.neutral.valid())return false;
  auto* view=coordinator_.acquireAdaptive(key,textureLimit,completedFence,modes);
  if(!view)return false;
  post.configureHybridView(*view,coordinator_.pipelines(),uniforms,steps,modes);
  post.configureHybridComposite(coordinator_,inputs,output);
  return true;
 }
 // Fence covers all encoded work, including failed or partial view passes.
 bool endFrame(uint64_t submittedFence){
  if(!frameOpen_)return false;
  coordinator_.markSubmitted(submittedFence);frameOpen_=false;return true;
 }
 bool shutdown(uint64_t completedFence){
  if(frameOpen_||!coordinator_.shutdown(completedFence))return false;
  device_=nullptr;return true;
 }
 uint64_t bytes()const{return coordinator_.bytes();}
};
}
