// Compact per-frame analytic volume program for the shared HDR volume sampler.
#pragma once
#include "SpectraFunctionalVolume.h"
#include <type_traits>
namespace aiverse::spectra::functional {
struct GpuPart {
    render::float4 centerShape{}, radiusStrength{}, optical{}, emission{};
    render::float4 motion{}, sheet0{}, sheet1{};
    render::float4 flags{};
};
struct GpuMask {
    render::float4 centerShape{}, radiusFeather{}, controls{};
};
static_assert(sizeof(GpuPart)==128 && sizeof(GpuMask)==48);
static_assert(std::is_standard_layout_v<GpuPart> && std::is_standard_layout_v<GpuMask>);
// Presentation-only mixing. Independent density/emission gains avoid
// counting the same smoke or hot region twice; heat gating is opt-in.
struct HybridSettings {
    float gasDensity=1,gasEmission=.2f,functionDensity=.25f,functionEmission=1;
    float heatCoupling=.65f,heatWidth=1;
    float flowSeconds=.07f,maxFlowOffset=.16f; // bounded visual backtrace, world units
    bool valid()const{
        return volume::between(gasDensity,0,4)&&volume::between(gasEmission,0,4)&&
               volume::between(functionDensity,0,4)&&volume::between(functionEmission,0,4)&&
               volume::between(heatCoupling,0,1)&&volume::between(heatWidth,.001f,64)&&
               volume::between(flowSeconds,0,.25f)&&volume::between(maxFlowOffset,0,2);
    }
};
struct GpuProgram {
    std::array<GpuPart,kMaxParts> parts{};
    std::array<GpuMask,kMaxMasks> masks{};
    uint32_t count=0,maskCount=0,globalMaskBits=0,detail=0;
    float time=0,globalStrength=0,detailLevel=0; // detail is conservative upper tier
    float3 lo{},hi{};
    render::float4 transportOrigin{},transportFlow{},transportReaction{};
    float minFeature=0; // conservative feature scale hint, not an error bound
};
// Resolve the common transform and temporal envelopes once, outside ray marching.
// Empty parts are omitted; bit indices of masks remain stable for the frame.
inline bool compileGpuProgram(const Definition& d,float seconds,uint32_t detail,GpuProgram& out){
    if(!d.valid()||!volume::between(seconds,0,kMaxTime)||detail>3)return false;
    GpuProgram p;
    const float t=seconds*d.timeScale+d.timeOffset;
    p.time=t;p.detail=detail;p.detailLevel=float(detail);p.globalStrength=d.strength.at(t/d.envelopeDuration);
    p.globalMaskBits=d.globalMaskBits;p.maskCount=uint32_t(d.maskCount);
    const auto origin=d.origin+d.drift*t;
    p.transportOrigin={origin.x,origin.y,origin.z,d.scale};
    p.transportFlow={d.transport.amplitude,d.transport.frequency,d.transport.rise,d.transport.coupling};
    p.transportReaction={d.transport.transitionHeight,d.transport.transitionWidth,d.transport.sootYield,d.transport.sootAbsorption};
    for(size_t i=0;i<d.maskCount;++i){
        const auto& m=d.masks[i];
        float age=t-m.start;
        if(age>=0&&m.period>0)age=std::fmod(age,m.period);
        const float strength=age>=0&&age<m.duration?m.strength.at(age/m.duration):0;
        const auto center=origin+(m.center+m.drift*std::clamp(age,0.f,m.duration))*d.scale;
        const auto r=m.radius*d.scale;
        p.masks[i]={{center.x,center.y,center.z,float(m.shape)},{r.x,r.y,r.z,m.feather},
                    {strength,m.invert?1.f:0.f,0,0}};
    }
    for(size_t i=0;i<d.count;++i){
        const auto& f=d.parts[i];float age=0;
        if(f.minDetail>detail||!f.age(t,age))continue;
        const float u=age/f.duration, strength=f.strength.at(u)*p.globalStrength;
        if(strength<=0)continue;
        const auto center=origin+(f.center+f.drift*age+f.acceleration*(.5f*age*age))*d.scale;
        const auto r=f.radius*(f.size.at(u)*d.scale);
        // Rotated sheet support: bound u and v separately, then rotate
        // their absolute extents back into normalized local X/Z.
        float ex=1+f.bend+f.warp,ez=ex;
        if(f.shape==PartShape::Sheet||f.shape==PartShape::BranchSheet){
            const float uBound=1.24f;
            const float vBound=f.sheet.folds*(1.f+(detail>0?.55f:0.f)+(detail>1?.22f:0.f)+(detail>2?.09f:0.f))+f.sheet.thickness;
            const float cs=std::abs(std::cos(f.sheet.yaw)),sn=std::abs(std::sin(f.sheet.yaw));
            ex=cs*uBound+sn*vBound;ez=sn*uBound+cs*vBound;
            // Twist changes orientation with height; circumscribed disk bounds all angles.
            if(f.sheet.twist!=0||(f.warp>0&&detail>0)||f.shape==PartShape::BranchSheet)ex=ez=std::sqrt(uBound*uBound+vBound*vBound);
            if(f.shape==PartShape::BranchSheet)ex=ez=ex+.48f;
        }else if(f.shape==PartShape::Ellipsoid)ex=ez=1;
        else if(f.shape==PartShape::Plume)ex=ez=1+f.bend+(detail>0?.65f*f.plumeEdge:0.f);
        else if(f.shape==PartShape::IsoFront)ex=ez=1+f.bend;
        const float3 extent{r.x*ex,r.y,r.z*ez};
        float feature=std::min({r.x,r.y,r.z});
        if(f.shape==PartShape::Sheet||f.shape==PartShape::BranchSheet)feature*=f.sheet.thickness*.5f*(1.f-.65f*f.sheet.breakup)*(1.f-(detail>0?.58f*f.warp:0.f));
        if(f.shape==PartShape::IsoFront)feature*=f.sheet.thickness*.55f/(4.f+8.f*f.warp); // heuristic, not SDF distance
        p.minFeature=p.count?std::min(p.minFeature,feature):feature;
        if(!volume::bounded(center,1e7f)||!volume::bounded(extent,1e7f)||
           !volume::bounded(center-extent,1e7f)||!volume::bounded(center+extent,1e7f))return false;
        if(p.count==0){p.lo=center-extent;p.hi=center+extent;}
        else{p.lo=render::min3(p.lo,center-extent);p.hi=render::max3(p.hi,center+extent);}
        auto& dst=p.parts[p.count++];
        dst.centerShape={center.x,center.y,center.z,float(f.shape)};
        dst.radiusStrength={r.x,r.y,r.z,strength};
        // The render sampler uses optical.y for root fade; CPU temperature remains in Part.
        dst.optical={f.density,f.rootFade,f.thermalKelvin,f.thermalGain};
        dst.emission={f.emission.x,f.emission.y,f.emission.z,f.cooling};
        dst.motion={f.taper,(f.shape==PartShape::Sheet||f.shape==PartShape::BranchSheet)?f.sheet.twist:f.bend,f.warp,f.edgePower};
        dst.sheet0={f.shape==PartShape::Plume?f.sheet.twist:(f.shape==PartShape::IsoFront?f.isoNetwork:f.sheet.yaw),f.sheet.thickness,f.shape==PartShape::Plume?f.plumeEdge:f.sheet.folds,f.sheet.breakup};
        dst.sheet1={f.sheet.rise,f.noise,f.frequency,float(f.seed%4096u)*.173f};
        // Low 16 bits are masks, next two are minDetail. Exact in float32.
        dst.flags={float((f.maskBits&~d.globalMaskBits)|(f.minDetail<<16u)),ex,ez,f.reactionContrast};
    }
    if(p.count&&detail>0&&d.transport.amplitude>0){
        const float pad=d.transport.amplitude*d.scale;
        p.lo=p.lo-float3{pad,0,pad};p.hi=p.hi+float3{pad,0,pad};
        if(!volume::bounded(p.lo,1e7f)||!volume::bounded(p.hi,1e7f))return false;
    }
    out=p;return true;
}
// Pack the upper-tier union, with per-part minimum tier preserved.
inline bool compileGpuProgramContinuous(const Definition& d,float seconds,float level,GpuProgram& out){
    if(!volume::between(level,0,3))return false;
    GpuProgram p;if(!compileGpuProgram(d,seconds,uint32_t(std::ceil(level)),p))return false;
    p.detailLevel=level;out=p;return true;
}
} // namespace aiverse::spectra::functional
