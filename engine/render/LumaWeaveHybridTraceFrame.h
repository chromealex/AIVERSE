#pragma once
#include "LumaWeaveHybridBackendPolicy.h"
#include "LumaWeaveHybridEvidenceFusion.h"
#include "LumaWeaveHybridMaterialQuery.h"
namespace aiverse::render::hybrid {
struct HybridTraceFrameBuffers {
 HybridLightingBuffer rays,nativeHits,evidence,fused;
};
struct HybridTraceFrameBudget {
 uint64_t screen{},native{},software{},packing{},fusion{};
};
enum class HybridTraceFrameResult {Unavailable,Encoded,Failed};
template<class Screen,class Software,class Pack,class Order>
HybridTraceFrameResult encodeHybridTraceFrame(gfx::Device& dev,const HybridBackendRequest& request,
 const HybridBackendResources& resources,const RtFrameResources& scene,
 gfx::ComputeHandle native,gfx::ComputeHandle fusion,const HybridTraceFrameBuffers& b,
 uint32_t count,const HybridTraceFrameBudget& limits,uint64_t total,
 Screen screen,Software software,Pack pack,Order order){
 auto mode=selectHybridBackend(dev,request,resources);
 if(mode==HybridTraceBackend::Disabled||mode==HybridTraceBackend::ScreenOnly)return HybridTraceFrameResult::Unavailable;
 uint64_t costs[]={limits.screen,limits.native,limits.software,limits.packing,limits.fusion};
 for(auto cost:costs){if(cost>total)return HybridTraceFrameResult::Failed;total-=cost;}
 if(!count||count>UINT32_MAX/4||limits.fusion<uint64_t(count)*4||limits.packing<uint64_t(count)*4||!fusion.valid())return HybridTraceFrameResult::Failed;
 bool useNative=mode==HybridTraceBackend::NativeRayQuery;
 bool useSoftware=request.allowSoftware&&resources.softwareReady&&limits.software>0;
 bool useScreen=request.allowScreen&&resources.screenReady&&limits.screen>0;
 if((useNative&&(!native.valid()||limits.native<count))||(!useNative&&!useSoftware))return HybridTraceFrameResult::Failed;
 HybridLightingBuffer all[]={b.rays,b.nativeHits,b.evidence,b.fused};
 uint64_t sizes[]={uint64_t(count)*32,uint64_t(count)*32,uint64_t(count)*128,uint64_t(count)*32};
 for(unsigned i=0;i<4;++i){if(!all[i].handle.valid()||all[i].bytes<sizes[i])return HybridTraceFrameResult::Failed;for(unsigned j=0;j<i;++j)if(all[i].handle.id==all[j].handle.id)return HybridTraceFrameResult::Failed;}
 if(useScreen&&(!screen(b,count,limits.screen)||!order()))return HybridTraceFrameResult::Failed;
 if(useNative&&(!dispatchHybridMaterialQuery(dev,native,scene,b.rays,b.nativeHits,count,limits.native)||!order()))return HybridTraceFrameResult::Failed;
 if(useSoftware&&(!software(b,count,limits.software)||!order()))return HybridTraceFrameResult::Failed;
 if(!pack(b,count,useScreen,useNative,useSoftware,limits.packing)||!order())return HybridTraceFrameResult::Failed;
 if(!dispatchHybridEvidenceFusion(dev,fusion,b.evidence,b.fused,count,limits.fusion)||!order())return HybridTraceFrameResult::Failed;
 return HybridTraceFrameResult::Encoded;
}
// Callbacks own auxiliary buffers and certify matching rays/snapshot/materials.
// Pack writes all four evidence records per ray, zeroing inactive sources.
// On failure discard partial output; caller may run downstream fallback.
// Budget is logical work, not GPU time or a hardware traversal bound.
}
