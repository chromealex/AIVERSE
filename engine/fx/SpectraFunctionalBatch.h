// Bounded multi-effect packet for the existing functional HDR integrator.
#pragma once
#include "SpectraFunctionalGpuData.h"
#include <cstring>
#include <limits>
namespace aiverse::spectra::functional {
inline constexpr unsigned kBatchEffects=8,kBatchParts=128,kBatchMasks=64;
inline constexpr unsigned kBatchRows=2+3*kBatchEffects+5*kBatchEffects+8*kBatchParts;
inline constexpr unsigned kBatchMaskRows=3*kBatchMasks;
inline constexpr unsigned kBatchTileAxis=16,kBatchTileCount=256,kBatchTileRows=64;
inline constexpr unsigned kBatchCapacityRows=kBatchRows+kBatchTileRows;
struct BatchSource {const Definition* definition=nullptr;float seconds=0,level=3;bool filtered=false;};
struct BatchPacket {
    std::array<render::float4,kBatchCapacityRows> parts{};
    std::array<GpuMask,kBatchMasks> masks{};
    uint32_t count=0,partCount=0,maskCount=0,rowCount=0;
    float3 lo{},hi{};float minFeature=0;
};
// Directory: padded world lo/part row, world hi/mask row, luminous flag.
// Embedded packets use the existing five-row pure-functional ABI.
inline bool compileBatch(const BatchSource* sources,size_t count,BatchPacket& out){
    if(count>kBatchEffects||(count&&!sources))return false;
    BatchPacket p;
    unsigned row=2+3*kBatchEffects;
    for(size_t i=0;i<count;++i){
        const auto& s=sources[i];GpuProgram g;
        if(!s.definition||!compileGpuProgramContinuous(*s.definition,s.seconds,s.level,g))return false;
        if(!g.count)continue;
        if(p.partCount+g.count>kBatchParts||p.maskCount+g.maskCount>kBatchMasks)return false;
        const float eps=32.f*std::numeric_limits<float>::epsilon()*std::max({1.f,std::abs(g.lo.x),std::abs(g.lo.y),std::abs(g.lo.z),std::abs(g.hi.x),std::abs(g.hi.y),std::abs(g.hi.z)});
        const float3 padding{eps,eps,eps};
        const auto lo=g.lo-padding,hi=g.hi+padding,size=hi-lo;
        if(!volume::bounded(lo,1e7f)||!volume::bounded(hi,1e7f)||size.x<=0||size.y<=0||size.z<=0)return false;
        bool luminous=false;
        for(unsigned j=0;j<g.count;++j){const auto& a=g.parts[j];luminous|=(a.optical.z>0&&a.optical.w>0)||a.emission.x>0||a.emission.y>0||a.emission.z>0;}
        const unsigned dir=2+3*p.count;
        p.parts[dir]={lo.x,lo.y,lo.z,float(row)};
        p.parts[dir+1]={hi.x,hi.y,hi.z,float(3*p.maskCount)};
        p.parts[dir+2]={luminous?1.f:0.f,float(i),0,0}; // original source index for CPU diagnostics
        p.parts[row]={float(g.count),float(g.maskCount),float(g.globalMaskBits|(s.filtered?65536u:0u)),g.time};
        p.parts[row+1]={g.detailLevel,size.x,size.y,size.z};
        p.parts[row+2]=g.transportOrigin;p.parts[row+3]=g.transportFlow;p.parts[row+4]=g.transportReaction;
        std::memcpy(static_cast<void*>(p.parts.data()+row+5),g.parts.data(),g.count*sizeof(GpuPart));
        std::copy_n(g.masks.begin(),g.maskCount,p.masks.begin()+p.maskCount);
        row+=5+8*g.count;p.partCount+=g.count;p.maskCount+=g.maskCount;
        if(!p.count){p.lo=lo;p.hi=hi;p.minFeature=g.minFeature;}
        else{p.lo=render::min3(p.lo,lo);p.hi=render::max3(p.hi,hi);p.minFeature=std::min(p.minFeature,g.minFeature);}
        ++p.count;
    }
    const auto size=p.hi-p.lo;
    p.parts[0]={float(p.count),float(p.partCount),float(p.maskCount),0};
    p.parts[1]={0,size.x,size.y,size.z};p.rowCount=row;
    out=p;return true;
}
struct BatchOptical {float density=0,scatter=0;float3 emission{};};
// CPU oracle: independent fields, common optical coefficients, one ray integral.
class BatchField {
public:
    bool compile(const BatchSource* sources,size_t count){
        BatchPacket packet;if(!compileBatch(sources,count,packet))return false;
        BatchField next;next.count_=packet.count;
        for(size_t i=0;i<packet.count;++i){
            const auto& source=sources[size_t(packet.parts[4+3*i].y)];
            if(!next.entries_[i].field.compile(*source.definition))return false;
            next.entries_[i].time=source.seconds;next.entries_[i].level=source.level;next.entries_[i].filtered=source.filtered;
        }
        next.ready_=true;*this=next;return true;
    }
    bool sample(float3 p,BatchOptical& out,unsigned candidates=255u)const{
        if(!ready_||!volume::bounded(p,1e7f))return false;
        BatchOptical result;
        for(size_t i=0;i<count_;++i){if((candidates&(1u<<i))==0)continue;const auto& e=entries_[i];Sample s;
            if(!(e.filtered?e.field.sampleFiltered(p,e.time,e.level,s):e.field.sampleContinuous(p,e.time,e.level,s)))return false;
            result.density+=s.density;result.scatter+=s.scatteringDensity;result.emission=result.emission+s.emission;
        }out=result;return true;
    }
    bool march(float3 eye,float3 dir,float nearD,float farD,unsigned steps,float extinction,volume::RayResult& out,const Lighting& light={},unsigned candidates=255u)const{
        if(!ready_||!light.valid()||!volume::bounded(eye,1e7f)||!volume::bounded(dir,1e6f)||render::length(dir)<1e-8f||
           !volume::between(nearD,0,1e6f)||!volume::between(farD,nearD,1e6f)||!steps||steps>256||!volume::between(extinction,0,100))return false;
        dir=render::normalize(dir);volume::RayResult r;float trans=1,ds=(farD-nearD)/steps;
        if(ds<=0||!candidates){out=r;return true;}
        for(unsigned i=0;i<steps&&trans>1e-4f;++i){
            const auto p=eye+dir*(nearD+(i+.5f)*ds);BatchOptical s;if(!sample(p,s,candidates))return false;
            const float sigma=s.density*extinction,opacity=-std::expm1(-sigma*ds),integral=sigma>1e-6f?opacity/sigma:ds;
            bool valid=true;
            const auto scattered=scatteringSource(light,p,dir,s.scatter*extinction,extinction,[&](float3 q){BatchOptical shadow;if(!sample(q,shadow))valid=false;return shadow.density;});
            if(!valid)return false;
            r.radiance=r.radiance+(s.emission+scattered)*(integral*trans);trans*=1-opacity;++r.steps;
        }
        r.alpha=1-trans;out=r;return true;
    }
private:
    struct Entry {Field field;float time=0,level=0;bool filtered=false;};
    std::array<Entry,kBatchEffects> entries_{};size_t count_=0;bool ready_=false;
};
} // namespace aiverse::spectra::functional
