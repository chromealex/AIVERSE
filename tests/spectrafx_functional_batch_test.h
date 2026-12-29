#pragma once
#include "engine/fx/SpectraFunctionalBatch.h"
#include "examples/spectrafx/functional_fire.h"
namespace nemi::spectra::functional::tests {
template<class Check> void batchContracts(Check check){
    Definition a=examples::fireNetwork(),b=a;b.origin={.35f,.1f,.2f};b.scale=.8f;b.timeOffset=.4f;b.transport.sootAbsorption=.25f;
    BatchSource sources[]={{&a,2.1f,2.5f,true},{&b,1.8f,.5f,false}};
    BatchPacket packet;check(compileBatch(sources,2,packet)&&packet.count==2);
    GpuProgram p,q;check(compileGpuProgram(a,2.1f,2.5f,p)&&compileGpuProgram(b,1.8f,.5f,q));
    check(packet.partCount==p.count+q.count&&packet.maskCount==p.maskCount+q.maskCount);
    unsigned offset=2+3*kBatchEffects,maskOffset=0;
    for(unsigned i=0;i<2;++i){const auto& g=i?q:p;unsigned dir=2+3*i;
        check(unsigned(packet.parts[dir].w)==offset&&unsigned(packet.parts[dir+1].w)==3*maskOffset);
        check(packet.parts[offset].x==g.count&&packet.parts[offset].y==g.maskCount&&packet.parts[offset].w==g.time);
        check(unsigned(packet.parts[offset].z)==(g.globalMaskBits|(sources[i].filtered?65536u:0u)));
        check(packet.parts[offset+1].x==g.detailLevel);
        check(std::memcmp(packet.parts.data()+offset+5,g.parts.data(),g.count*sizeof(GpuPart))==0);
        check(std::memcmp(packet.masks.data()+maskOffset,g.masks.data(),g.maskCount*sizeof(GpuMask))==0);
        check(packet.parts[dir].x<=g.lo.x&&packet.parts[dir].y<=g.lo.y&&packet.parts[dir].z<=g.lo.z&&packet.parts[dir+1].x>=g.hi.x&&packet.parts[dir+1].y>=g.hi.y&&packet.parts[dir+1].z>=g.hi.z);
        offset+=5+8*g.count;maskOffset+=g.maskCount;
    }
    check(packet.rowCount==offset&&packet.rowCount<=kBatchRows);
    Field fa,fb;BatchPacket batch=packet;check(fa.compile(a)&&fb.compile(b));
    for(int y=-2;y<=24;++y)for(int z=-10;z<=10;++z)for(int x=-10;x<=14;++x){
        const float3 pos{.1f*x,.1f*y,.1f*z};Sample sa,sb;BatchOptical s;
        check(fa.sample(pos,sources[0].seconds,sources[0].level,sa,Field::Detail::Filtered)&&fb.sample(pos,sources[1].seconds,sources[1].level,sb)&&sampleBatch(batch,pos,s));
        check(s.density==sa.density+sb.density&&s.scatter==sa.scatteringDensity+sb.scatteringDensity&&s.emission.x==sa.emission.x+sb.emission.x&&s.emission.y==sa.emission.y+sb.emission.y&&s.emission.z==sa.emission.z+sb.emission.z);
        check(std::isfinite(s.density)&&s.scatter>=0&&s.scatter<=s.density+1e-5f);
        // Every contributing source must be in its conservative directory box.
        for(unsigned i=0;i<2;++i){const auto& v=i?sb:sa;if(v.density>0||v.emission.x>0||v.emission.y>0||v.emission.z>0){const auto lo=packet.parts[2+3*i],hi=packet.parts[3+3*i];check(pos.x>=lo.x&&pos.y>=lo.y&&pos.z>=lo.z&&pos.x<=hi.x&&pos.y<=hi.y&&pos.z<=hi.z);}}
    }
    // Two coincident, homogeneous-in-time optical functions equal a single
    // definition with both parts, unlike sorting/compositing whole effects.
    Definition one;Part part;part.duration=5;part.strength={1,1,1,.5f};part.density=1;part.emission={2,1,.5f};one.parts[one.count++]=part;
    Definition twice=one;twice.parts[twice.count++]=part;
    BatchSource same[]={{&one,1,0,false},{&one,1,0,false}};Field combined;
    check(compileBatch(same,2,batch)&&combined.compile(twice));
    volume::RayResult r,s;check(marchBatch(batch,{0,0,-2},{0,0,1},0,4,64,2,r)&&combined.march({0,0,-2},{0,0,1},0,4,1,0,64,2,s));
    check(r.alpha==s.alpha&&r.radiance.x==s.radiance.x&&r.radiance.y==s.radiance.y&&r.radiance.z==s.radiance.z&&r.steps==s.steps);
    BatchSource wrong[]={{&one,1,4,false}};check(!compileBatch(wrong,1,batch));BatchOptical old;check(sampleBatch(batch,{},old)&&old.density==2);
    check(!compileBatch(wrong,1,packet)&&packet.count==2);
    check(!compileBatch(nullptr,1,packet)&&!compileBatch(same,kBatchEffects+1,packet));
    Definition big;for(unsigned i=0;i<64;++i)big.parts[big.count++]=part;
    BatchSource overflow[]={{&big,1,0,false},{&big,1,0,false},{&one,1,0,false}};
    check(compileBatch(overflow,2,packet)&&packet.partCount==128);
    check(!compileBatch(overflow,3,packet)&&packet.partCount==128);
    big.maskCount=16;BatchSource manyMasks[5];for(auto& x:manyMasks)x={&big,1,0,false};
    // Independently exercise mask capacity with a one-part definition.
    Definition masked=one;masked.maskCount=16;for(auto& x:manyMasks)x={&masked,1,0,false};
    check(compileBatch(manyMasks,4,packet)&&packet.maskCount==64);
    check(!compileBatch(manyMasks,5,packet)&&packet.maskCount==64);
    check(compileBatch(nullptr,0,packet)&&packet.count==0&&packet.partCount==0);
    check(compileBatch(nullptr,0,batch)&&marchBatch(batch,{0,0,-2},{0,0,1},0,4,64,2,r)&&r.alpha==0&&r.radiance.x==0);
}
}
