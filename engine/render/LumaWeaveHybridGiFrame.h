#pragma once
#include "LumaWeaveHybridIrradiance.h"
#include "LumaWeaveHybridProbeOwner.h"
namespace aiverse::render::hybrid {
struct HybridGiFrameBuffers {
 HybridLightingBuffer resolved,rays,identities,updates,ranges,probes;
};
template<class Order>
bool encodeHybridGiFeedbackFrame(gfx::Device& dev,gfx::ComputeHandle feedback,gfx::ComputeHandle accumulate,
 const HybridGiFrameBuffers& b,const HybridProbeUpdateParams& params,uint64_t budget,Order order){
 uint64_t n=params.counts[0],r=params.counts[1],cap=params.counts[2];
 if(!n||!r||!cap||cap>1024||r>budget||n>(budget-r)/6/cap||
 !std::isfinite(params.settings[0])||params.settings[0]<=0)return false;
 HybridLightingBuffer all[]={b.resolved,b.rays,b.identities,b.updates,b.ranges,b.probes};
 if(!hybridProbeBindings(all,6)||n>b.probes.bytes/sizeof(HybridDirectionalProbe)||n>b.ranges.bytes/8)return false;
 if(!dispatchHybridFeedback(dev,feedback,b.resolved,b.rays,b.identities,b.updates,uint32_t(r),r)||!order())return false;
 if(!dispatchHybridProbeUpdate(dev,accumulate,b.probes,b.updates,b.ranges,params,budget-r))return false;
 return order();
}
// Host supplies independently resolved radiance and matching ray ranges.
// Destination probe storage is inactive and initialized/retained before
// encoding. Order provides actual GPU storage visibility. On failure discard
// the destination snapshot; submit all attempted commands before releasing leases.
template<class Encode,class Submit>
bool updateHybridGiSnapshot(HybridProbeOwner& owner,uint64_t completed,Encode encode,Submit submit){
 auto dst=owner.beginWrite(completed);if(!dst.valid())return false;
 bool accepted=encode(dst);
 uint64_t fence=submit();
 return owner.finishWrite(fence,accepted);
}
}
