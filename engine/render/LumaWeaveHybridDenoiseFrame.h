#pragma once
#include "LumaWeaveHybridDenoiseUpsample.h"
#include "LumaWeaveHybridHistoryRegistry.h"
namespace aiverse::render::hybrid {
struct HybridDenoiseFrameBuffers {
 HybridLightingBuffer current,previous,history,values,scratch,lowGuides,fullGuides,output;
};
struct HybridDenoiseFramePipelines {gfx::ComputeHandle temporal,atrous,upsample;};
template<class Extract,class Order>
bool encodeHybridDenoiseFrame(gfx::Device& dev,const HybridDenoiseFramePipelines& p,const HybridDenoiseFrameBuffers& b,
 const HybridTemporalParams& temporal,HybridAtrousParams spatial,const HybridUpsampleParams& up,
 uint32_t iterations,uint64_t budget,Extract extract,Order order){
 uint64_t n=uint64_t(temporal.counts[0])*temporal.counts[1],f=uint64_t(up.counts[2])*up.counts[3];
 if(!n||!f||n>UINT32_MAX||f>UINT32_MAX||iterations>7||
 spatial.counts[0]!=temporal.counts[0]||spatial.counts[1]!=temporal.counts[1]||
 up.counts[0]!=temporal.counts[0]||up.counts[1]!=temporal.counts[1])return false;
 uint64_t cost=n*(10+25*iterations)+f*16;
 if(cost>budget)return false;
 HybridLightingBuffer all[]={b.current,b.previous,b.history,b.values,b.scratch,b.lowGuides,b.fullGuides,b.output};
 uint64_t sizes[]={n*64,n*64,n*64,n*16,n*16,n*32,f*32,f*16};
 for(unsigned i=0;i<8;++i){if(!all[i].handle.valid()||all[i].bytes<sizes[i])return false;for(unsigned j=0;j<i;++j)if(all[i].handle.id==all[j].handle.id)return false;}
 if(!p.temporal.valid()||!p.upsample.valid()||(iterations&&!p.atrous.valid()))return false;
 if(!dispatchHybridTemporal(dev,p.temporal,b.current,b.previous,b.history,temporal,n*9)||!order()||!extract(b.history,b.values,uint32_t(n))||!order())return false;
 auto src=b.values,dst=b.scratch;
 for(uint32_t i=0;i<iterations;++i){
 spatial.counts[2]=1u<<i;
 if(!dispatchHybridAtrous(dev,p.atrous,b.history,src,dst,spatial,n*25)||!order())return false;
 auto tmp=src;src=dst;dst=tmp;
 }
 return dispatchHybridDenoiseUpsample(dev,p.upsample,b.lowGuides,b.fullGuides,src,b.output,up,f*16)&&order();
}
// Host supplies extraction, actual barriers, history lease submission and
// aligned guides. Discard partial output on failure. Full precision history.
}
