// Time-addressable SpectraFX visual fields. No gameplay authority, atlas or gas grid.
#pragma once
#include "SpectraVolumeGrid.h"
#include "SpectraFunctionalSheet.h"
#include "SpectraFunctionalOptics.h"
#include "SpectraFunctionalLighting.h"
#include "SpectraFunctionalTransport.h"
#include <array>
#include <cmath>

namespace nemi::spectra::functional {
using volume::float3;
inline constexpr size_t kMaxParts=64;
inline constexpr float kMaxTime=86400.f;
struct Curve {
    float begin=1, peak=1, end=1, peakAt=.5f;
    bool valid() const {
        return volume::between(begin,0,16)&&volume::between(peak,0,16)&&
               volume::between(end,0,16)&&volume::between(peakAt,.001f,.999f);
    }
    float at(float u) const {
        u=std::clamp(u,0.f,1.f);
        const bool first=u<peakAt;
        float v=first?u/peakAt:(u-peakAt)/(1-peakAt);
        v=v*v*(3-2*v);
        return first?begin+(peak-begin)*v:peak+(end-peak)*v;
    }
};
// Masks are authored in common effect-local coordinates. Multiple masks intersect
// by multiplication. Invert for subtraction; outside a mask's active time it is identity.
inline constexpr size_t kMaxMasks=16;
enum class MaskShape : uint32_t { Ellipsoid, Box };
struct Mask {
    MaskShape shape=MaskShape::Ellipsoid;
    float3 center{}, radius{1,1,1}, drift{};
    float start=0, duration=120, period=120;
    Curve strength{1,1,1,.5f};
    float feather=.2f; // fraction of normalized radius
    uint32_t invert=0;
    bool valid() const {
        return (shape==MaskShape::Ellipsoid||shape==MaskShape::Box)&&
            volume::bounded(center,1e4f)&&volume::bounded(drift,100)&&
            volume::between(radius.x,.01f,1000)&&volume::between(radius.y,.01f,1000)&&volume::between(radius.z,.01f,1000)&&
            volume::between(start,0,kMaxTime)&&volume::between(duration,.001f,120)&&
            (period==0||volume::between(period,duration,kMaxTime))&&
            strength.valid()&&strength.begin<=1&&strength.peak<=1&&strength.end<=1&&
            volume::between(feather,0,1);
    }
    float at(float3 p,float t) const {
        if(t<start)return 1;
        float age=t-start;
        if(period>0)age=std::fmod(age,period);
        if(age>=duration)return 1;
        const auto q=p-center-drift*age;
        const float3 n{q.x/radius.x,q.y/radius.y,q.z/radius.z};
        const float distance=shape==MaskShape::Box?
            std::max({std::abs(n.x),std::abs(n.y),std::abs(n.z)}):
            std::sqrt(n.x*n.x+n.y*n.y+n.z*n.z);
        float coverage=distance<1?1.f:0.f;
        if(feather>0){
            coverage=std::clamp((1-distance)/feather,0.f,1.f);
            coverage=coverage*coverage*(3-2*coverage);
        }
        if(invert)coverage=1-coverage;
        return 1-strength.at(age/duration)*(1-coverage);
    }
};

// Generic analytic support shapes, not an effect-specific renderer.
enum class PartShape : uint32_t { Ellipsoid, TaperedColumn, Sheet, Plume, BranchSheet, IsoFront };
// Approximate scene-linear warm thermal palette (not a calibrated Planck spectrum).
inline float3 thermalTint(float kelvin){
    const auto mix=[](float3 a,float3 b,float t){return a+(b-a)*t;};
    if(kelvin<=1000)return mix({.12f,.001f,0},{1,.035f,.002f},std::clamp((kelvin-650)/350,0.f,1.f));
    if(kelvin<=1600)return mix({1,.035f,.002f},{1,.29f,.025f},(kelvin-1000)/600);
    if(kelvin<=2400)return mix({1,.29f,.025f},{1,.75f,.36f},(kelvin-1600)/800);
    return mix({1,.75f,.36f},{1,1,1},std::clamp((kelvin-2400)/1600,0.f,1.f));
}

struct Part {
    float3 center{}, radius{1,1,1}, drift{}, acceleration{};
    float start=0, duration=1, period=0; // 0 = one-shot; otherwise repeat, with optional gap
    Curve strength{0,1,0,.25f}, size{1,1,1,.5f};
    float density=0, temperature=0;
    float3 emission{}; // scene-linear radiance per world unit, not temperature in kelvin
    float noise=0, frequency=3;
    PartShape shape=PartShape::Ellipsoid;
    SheetShape sheet{};
    float taper=.7f, bend=0, warp=0, edgePower=2, cooling=0;
    float thermalKelvin=0; // 0 preserves authored RGB emission; otherwise tint by local heat
    float isoNetwork=0; // optional intersecting reaction zones
    float plumeEdge=0; // optional bounded radial silhouette deformation
    float thermalGain=0, reactionContrast=0, rootFade=0; // thermal emission only
    uint32_t seed=0, minDetail=0;
    uint32_t maskBits=0; // references Definition::masks by index
    bool valid() const {
        const auto pos=[](float3 v,float hi){return volume::bounded(v,hi)&&v.x>=0&&v.y>=0&&v.z>=0;};
        return volume::bounded(center,1e4f)&&pos(radius,1e3f)&&radius.x>=.01f&&radius.y>=.01f&&radius.z>=.01f&&
            volume::bounded(drift,100)&&volume::bounded(acceleration,100)&&
            volume::between(start,0,kMaxTime)&&volume::between(duration,.001f,120)&&
            (period==0||volume::between(period,duration,kMaxTime))&&
            strength.valid()&&size.valid()&&size.begin>=.01f&&size.peak>=.01f&&size.end>=.01f&&
            volume::between(density,0,64)&&volume::between(temperature,0,64)&&pos(emission,64)&&
            volume::between(noise,0,1)&&volume::between(frequency,.01f,100)&&minDetail<=3&&
            (shape==PartShape::Ellipsoid||shape==PartShape::TaperedColumn||shape==PartShape::Sheet||shape==PartShape::Plume||shape==PartShape::BranchSheet||shape==PartShape::IsoFront)&&sheet.valid()&&
            volume::between(taper,0,.95f)&&volume::between(bend,0,2)&&volume::between(warp,0,1)&&
            volume::between(edgePower,.25f,8)&&volume::between(cooling,0,1)&&
            (thermalKelvin==0||volume::between(thermalKelvin,650,4000))&&volume::between(thermalGain,0,64)&&volume::between(reactionContrast,0,1)&&volume::between(rootFade,0,1)&&volume::between(plumeEdge,0,1)&&volume::between(isoNetwork,0,1);
    }
    bool age(float t,float& a) const {
        if(t<start)return false;
        a=t-start;
        if(period>0)a=std::fmod(a,period);
        return a<duration;
    }
};
// Read and written in place by engine/fledge/volume_records.fdg, so these structs hold only words of 4 bytes, in its order.
struct Definition {
    float3 origin{}, drift{};
    float scale=1, timeScale=1, timeOffset=0;
    Curve strength{};
    float envelopeDuration=1;
    Transport transport{};
    uint32_t globalMaskBits=0;
    uint32_t count=0;
    std::array<Part,kMaxParts> parts{};
    uint32_t maskCount=0;
    std::array<Mask,kMaxMasks> masks{};
    bool valid() const {
        if(!volume::bounded(origin,1e6f)||!volume::bounded(drift,100)||
           !volume::between(scale,.01f,100)||!volume::between(timeScale,.001f,16)||
           !volume::between(timeOffset,0,kMaxTime)||!strength.valid()||
           !volume::between(envelopeDuration,.001f,kMaxTime)||count>kMaxParts||maskCount>kMaxMasks||!transport.valid())return false;
        const uint32_t allowed=(uint32_t(1)<<maskCount)-1u;
        if(globalMaskBits&~allowed)return false;
        for(size_t i=0;i<maskCount;++i)if(!masks[i].valid())return false;
        for(size_t i=0;i<count;++i)if(!parts[i].valid()||(parts[i].maskBits&~allowed))return false;
        return true;
    }
};
struct Sample {
    float density=0,temperature=0;
    float scatteringDensity=0; // density eligible for legacy material scattering
    float3 emission{},velocity{};
};
class Field final {
public:
    // Atomic candidate replacement; an invalid edit leaves last-good data intact.
    bool compile(const Definition& d){
        if(!d.valid())return false;
        def_=d;ready_=true;return true;
    }
    bool ready()const{return ready_;}
    bool sample(float3 world,float seconds,uint32_t detail,Sample& out)const{
        if(!ready_||!volume::bounded(world,1e7f)||!volume::between(seconds,0,kMaxTime)||detail>3)return false;
        out=evaluate(world,seconds,detail);return true;
    }
    // Blend optical coefficients before integration, not two composited images.
    // Integer levels take the exact existing single-tier path.
    bool sampleContinuous(float3 world,float seconds,float level,Sample& out)const{
        if(!ready_||!volume::bounded(world,1e7f)||!volume::between(seconds,0,kMaxTime)||!volume::between(level,0,3))return false;
        out=evaluateContinuous(world,seconds,level);return true;
    }
    // Single field traversal; filtered coefficients, not the two-tier optical blend.
    bool sampleFiltered(float3 world,float seconds,float level,Sample& out)const{
        if(!ready_||!volume::bounded(world,1e7f)||!volume::between(seconds,0,kMaxTime)||!volume::between(level,0,3))return false;
        out=evaluate(world,seconds,level);return true;
    }
    // CPU reference emission/absorption with caller-provided ray interval.
    // Optional bounded single scattering; no acceleration structure or GPU claim.
    bool march(float3 eye,float3 direction,float nearDistance,float farDistance,
               float seconds,uint32_t detail,uint32_t steps,float extinction,
               volume::RayResult& out,const Lighting& light={}) const {
        return marchContinuous(eye,direction,nearDistance,farDistance,seconds,float(detail),steps,extinction,out,light);
    }
    bool marchContinuous(float3 eye,float3 direction,float nearDistance,float farDistance,
               float seconds,float level,uint32_t steps,float extinction,
               volume::RayResult& out,const Lighting& light={},bool filtered=false) const {
        if(!light.valid()||!ready_||!volume::bounded(eye,1e7f)||!volume::bounded(direction,1e6f)||
           !volume::between(nearDistance,0,1e6f)||!volume::between(farDistance,nearDistance,1e6f)||
           !volume::between(seconds,0,kMaxTime)||!volume::between(level,0,3)||steps==0||steps>256||
           !volume::between(extinction,0,100)||render::length(direction)<1e-8f)return false;
        direction=render::normalize(direction);
        volume::RayResult result;
        const float ds=(farDistance-nearDistance)/float(steps);
        if(ds<=0){out=result;return true;}
        float trans=1;
        for(uint32_t i=0;i<steps&&trans>1e-4f;++i){
            const auto p=eye+direction*(nearDistance+(float(i)+.5f)*ds);
            const auto s=filtered?evaluate(p,seconds,level):evaluateContinuous(p,seconds,level);
            const float sigma=s.density*extinction;
            const float opacity=-std::expm1(-sigma*ds);
            const float integral=sigma>1e-6f?opacity/sigma:ds;
            const auto scatter=scatteringSource(light,p,direction,s.scatteringDensity*extinction,extinction,
                [&](float3 q){return (filtered?evaluate(q,seconds,std::min(level,1.f)):evaluateContinuous(q,seconds,std::min(level,1.f))).density;});
            result.radiance=result.radiance+(s.emission+scatter)*(integral*trans);
            trans*=1-opacity;++result.steps;
        }
        result.alpha=1-trans;out=result;return true;
    }
private:
    Sample evaluateContinuous(float3 world,float seconds,float level)const{
        const auto low=uint32_t(level);
        const float blend=level-float(low);
        const auto a=evaluate(world,seconds,low);
        if(blend<=0)return a;
        const auto b=evaluate(world,seconds,low+1);
        Sample result;
        result.density=a.density+(b.density-a.density)*blend;
        result.scatteringDensity=a.scatteringDensity+(b.scatteringDensity-a.scatteringDensity)*blend;
        result.temperature=a.temperature+(b.temperature-a.temperature)*blend;
        result.emission=a.emission+(b.emission-a.emission)*blend;
        result.velocity=a.velocity+(b.velocity-a.velocity)*blend;
        return result;
    }
    Sample evaluate(float3 world,float seconds,float detail)const{
        Sample out;
        const float t=seconds*def_.timeScale+def_.timeOffset;
        const auto maskPos=(world-def_.origin-def_.drift*t)*(1.f/def_.scale);
        const auto p=transportPoint(maskPos,t,def_.transport,detail);
        const float global=def_.strength.at(t/def_.envelopeDuration)*maskWeight(maskPos,t,def_.globalMaskBits);
        if(global<=0)return out;
        const float coupling=def_.transport.coupling;
        const float burn=burnFraction(p,t,def_.transport,detail);
        const float cooling=1-burn;
        float weight=0;
        for(size_t i=0;i<def_.count;++i){
            const Part& f=def_.parts[i];
            float a=0;
            const float activation=f.minDetail==0?1.f:detailFade(detail,float(f.minDetail-1));
            if(activation<=0||!f.age(t,a))continue;
            const float u=a/f.duration,sz=f.size.at(u);
            const float strength=global*f.strength.at(u)*activation;
            if(strength<=0)continue;
            const auto q=p-f.center-f.drift*a-f.acceleration*(.5f*a*a);
            const float3 r=f.radius*sz;
            // Cheap conservative local bounds precede the deformation/noise.
            if(std::abs(q.y)>=r.y)continue;
            const float expand=f.shape==PartShape::BranchSheet?4.f:f.shape==PartShape::Sheet?3.f:(f.shape==PartShape::Plume?1+f.bend+(detail>0?.65f*f.plumeEdge:0.f):1+f.bend+f.warp);
            if(std::abs(q.x)>=r.x*expand||std::abs(q.z)>=r.z*expand)continue;
            float3 n{q.x/r.x,q.y/r.y,q.z/r.z};
            const float h=.5f*(n.y+1);
            const float seed=float(f.seed%4096u)*.173f;
            float support=0;
            if(f.shape==PartShape::IsoFront){
                support=isoFrontSupport(n.x,n.y,n.z,t,seed,f.taper,f.bend,f.warp,f.sheet,detail,f.isoNetwork);
            }else if(f.shape==PartShape::BranchSheet){
                support=branchSupport(n.x,n.y,n.z,t,seed,f.taper,f.sheet,detail,f.warp);
            }else if(f.shape==PartShape::Sheet){
                support=sheetSupport(n.x,n.y,n.z,t,seed,f.taper,f.sheet,detail,f.warp);
            }else if(f.shape==PartShape::Plume){
                support=plumeSupport(n.x,n.y,n.z,t,seed,f.taper,f.bend,f.warp,f.sheet.rise,detail,f.sheet.twist,f.plumeEdge);
            }else if(f.shape==PartShape::TaperedColumn){
                // Anchored curving centreline; travelling phase rather than independent flicker.
                const float phase=seed+h*5.2f-t*4.2f;
                n.x-=f.bend*h*std::sin(phase);
                n.z-=f.bend*h*std::cos(phase*.83f);
                if(f.warp>0&&detail>0){
                    const float3 wp{n.x*1.7f+seed,n.y*3.1f-t*2.7f,n.z*1.7f};
                    const float amp=detailFade(detail,0)*f.warp*h;
                    n.x-=amp*(2*volume::volumeNoise(wp)-1);
                    n.z-=amp*(2*volume::volumeNoise(wp+float3{19,7,3})-1);
                }
                const float width=1-f.taper*h;
                const float radial=(n.x*n.x+n.z*n.z)/(width*width);
                const float axial=std::clamp(4*h,0.f,1.f)*std::clamp(6*(1-h),0.f,1.f);
                support=std::max(0.f,1-radial)*axial;
            }else{
                support=billowSupport(n.x,n.y,n.z,t,seed,f.warp,detail);
            }
            if(support<=0)continue;
            float w=std::pow(support,f.edgePower)*strength;
            if(f.noise>0&&detail>0){
                const auto np=n*f.frequency+float3{seed,seed*.73f-t*2.7f,seed*.31f};
                float v=volume::volumeNoise(np);
                if(detail>1)v=detailMix(v,volume::volumeNoise(np*2.1f),.3f*detailFade(detail,1));
                if(detail>2)v=detailMix(v,volume::volumeNoise(np*4.3f),.15f*detailFade(detail,2));
                // Erode weak regions near the surface, preserve the hot connected core.
                const float erosion=detailFade(detail,0)*f.noise*(1-support)*std::clamp((.55f-v)*2,0.f,1.f);
                w*=std::max(0.f,1-erosion);
            }
            w*=maskWeight(maskPos,t,f.maskBits&~def_.globalMaskBits);
            const bool hot=f.thermalKelvin>0&&f.thermalGain>0;
            const bool dark=!hot&&f.emission.x==0&&f.emission.y==0&&f.emission.z==0;
            const float baseDensity=f.density*(dark?1-coupling*burn:1);
            const float generated=hot?def_.transport.sootYield*coupling*cooling:0;
            const float soot=generated+(dark?baseDensity:0);
            out.density+=w*(baseDensity+generated);
            out.scatteringDensity+=w*(baseDensity+generated-def_.transport.sootAbsorption*soot);
            const float heat=reactionHeat(std::max(0.f,1-f.cooling*h),support,f.reactionContrast);
            out.temperature+=f.temperature*w*heat;
            out.emission=out.emission+f.emission*w;
            if(f.thermalKelvin>0){
                const float kelvin=650+(f.thermalKelvin-650)*heat;
                const float root=1-f.rootFade*(1-sheetSmooth(h*3.5f));
                out.emission=out.emission+thermalTint(kelvin)*(w*f.thermalGain*heat*heat*root*(1-coupling*cooling));
            }
            out.velocity=out.velocity+(def_.drift+(f.drift+f.acceleration*a)*def_.scale)* (w*def_.timeScale);
            weight+=w;
        }
        if(weight>1e-8f)out.velocity=out.velocity*(1.f/weight);
        return out;
    }
    float maskWeight(float3 p,float t,uint32_t bits)const{
        float weight=1;
        for(size_t i=0;bits&&i<def_.maskCount;++i,bits>>=1){
            if(bits&1u)weight*=def_.masks[i].at(p,t);
            if(weight<=0)return 0;
        }
        return weight;
    }
    Definition def_{};
    bool ready_=false;
};
} // namespace nemi::spectra::functional
