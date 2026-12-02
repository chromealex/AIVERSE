#pragma once
#include "LumaWeaveHybridSoftContactRays.h"
#include "LumaWeaveHybridOcclusionComposite.h"
namespace aiverse::render::hybrid {
struct HybridOcclusionFrameBuffers {
 HybridLightingBuffer aoReceivers,aoRays,aoRanges,aoEvidence,aoOutput;
 HybridLightingBuffer contactReceivers,contactRays,contactRanges,contactResolved,contactOutput;
};
struct HybridOcclusionFramePipelines {gfx::ComputeHandle aoRays,aoResolve,contactRays,contactResolve;};
template<class Trace,class Order>
bool encodeHybridOcclusionFrame(gfx::Device& dev,const HybridOcclusionFramePipelines& p,const HybridOcclusionFrameBuffers& b,
 uint32_t aoCount,uint32_t aoSamples,uint32_t contactCount,uint32_t contactSamples,uint32_t frame,
 uint64_t budget,uint64_t traceBudget,Trace trace,Order order){
 uint64_t a=uint64_t(aoCount)*aoSamples,c=uint64_t(contactCount)*contactSamples;
 if(!a||!c||aoSamples>1024||contactSamples>256||a>UINT32_MAX||c>UINT32_MAX||traceBudget>budget||!traceBudget||(a+c)>(budget-traceBudget)/2)return false;
 HybridLightingBuffer all[]={b.aoReceivers,b.aoRays,b.aoRanges,b.aoEvidence,b.aoOutput,b.contactReceivers,b.contactRays,b.contactRanges,b.contactResolved,b.contactOutput};
 uint64_t sizes[]={uint64_t(aoCount)*48,a*32,uint64_t(aoCount)*16,a*32,uint64_t(aoCount)*32,uint64_t(contactCount)*80,c*32,uint64_t(contactCount)*16,c*sizeof(HybridLightingOutput),uint64_t(contactCount)*16};
 for(unsigned i=0;i<10;++i){if(!all[i].handle.valid()||all[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(all[i].handle.id==all[j].handle.id)return false;}
 if(!p.aoRays.valid()||!p.aoResolve.valid()||!p.contactRays.valid()||!p.contactResolve.valid())return false;
 uint32_t ac[]={aoCount,uint32_t(a),aoSamples,0},cc[]={contactCount,uint32_t(c),contactSamples,0};
 return dispatchHybridAoRays(dev,p.aoRays,b.aoReceivers,b.aoRays,b.aoRanges,aoCount,aoSamples,frame,a)&&order()&&
 dispatchHybridSoftContactRays(dev,p.contactRays,b.contactReceivers,b.contactRays,contactCount,contactSamples,frame,c)&&order()&&
 trace(b,ac,cc,traceBudget)&&order()&&
 dispatchHybridAoWeighted(dev,p.aoResolve,b.aoEvidence,b.aoRays,b.aoRanges,b.aoOutput,ac,a)&&order()&&
 dispatchHybridAo(dev,p.contactResolve,b.contactResolved,b.contactRanges,b.contactOutput,cc,c)&&order();
}
// Trace callback supplies actual hybrid evidence and contact ranges
// (offset=i*contactSamples,count=contactSamples). Host owns ordering,
// resource leases and final composition; discard partial outputs on failure.
}
