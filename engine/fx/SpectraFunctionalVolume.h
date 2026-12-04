// Time-addressable SpectraFX visual fields. No gameplay authority, atlas or gas grid.
#pragma once
#include "SpectraVolumeGrid.h"
#include <array>
#include <cmath>

namespace aiverse::spectra::functional {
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
enum class MaskShape : uint8_t { Ellipsoid, Box };
struct Mask {
    MaskShape shape=MaskShape::Ellipsoid;
    float3 center{}, radius{1,1,1}, drift{};
    float start=0, duration=120, period=120;
    Curve strength{1,1,1,.5f};
    float feather=.2f; // fraction of normalized radius
    bool invert=false;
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

struct Part {
    float3 center{}, radius{1,1,1}, drift{}, acceleration{};
    float start=0, duration=1, period=0; // 0 = one-shot; otherwise repeat, with optional gap
    Curve strength{0,1,0,.25f}, size{1,1,1,.5f};
    float density=0, temperature=0;
    float3 emission{}; // scene-linear radiance per world unit, not temperature in kelvin
    float noise=0, frequency=3;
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
            volume::between(noise,0,1)&&volume::between(frequency,.01f,100)&&minDetail<=3;
    }
    bool age(float t,float& a) const {
        if(t<start)return false;
        a=t-start;
        if(period>0)a=std::fmod(a,period);
        return a<duration;
    }
};
struct Definition {
    float3 origin{}, drift{};
    float scale=1, timeScale=1, timeOffset=0;
    Curve strength{};
    float envelopeDuration=1;
    std::array<Part,kMaxParts> parts{};
    size_t count=0;
    std::array<Mask,kMaxMasks> masks{};
    size_t maskCount=0;
    uint32_t globalMaskBits=0;
    bool valid() const {
        if(!volume::bounded(origin,1e6f)||!volume::bounded(drift,100)||
           !volume::between(scale,.01f,100)||!volume::between(timeScale,.001f,16)||
           !volume::between(timeOffset,0,kMaxTime)||!strength.valid()||
           !volume::between(envelopeDuration,.001f,kMaxTime)||count>kMaxParts||maskCount>kMaxMasks)return false;
        const uint32_t allowed=(uint32_t(1)<<maskCount)-1u;
        if(globalMaskBits&~allowed)return false;
        for(size_t i=0;i<maskCount;++i)if(!masks[i].valid())return false;
        for(size_t i=0;i<count;++i)if(!parts[i].valid()||(parts[i].maskBits&~allowed))return false;
        return true;
    }
};
struct Sample {
    float density=0,temperature=0;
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
    // CPU reference emission/absorption with caller-provided ray interval.
    // No lighting, acceleration structure, device allocation or GPU claim.
    bool march(float3 eye,float3 direction,float nearDistance,float farDistance,
               float seconds,uint32_t detail,uint32_t steps,float extinction,
               volume::RayResult& out) const {
        if(!ready_||!volume::bounded(eye,1e7f)||!volume::bounded(direction,1e6f)||
           !volume::between(nearDistance,0,1e6f)||!volume::between(farDistance,nearDistance,1e6f)||
           !volume::between(seconds,0,kMaxTime)||detail>3||steps==0||steps>256||
           !volume::between(extinction,0,100)||render::length(direction)<1e-8f)return false;
        direction=render::normalize(direction);
        volume::RayResult result;
        const float ds=(farDistance-nearDistance)/float(steps);
        if(ds<=0){out=result;return true;}
        float trans=1;
        for(uint32_t i=0;i<steps&&trans>1e-4f;++i){
            const auto s=evaluate(eye+direction*(nearDistance+(float(i)+.5f)*ds),seconds,detail);
            const float sigma=s.density*extinction;
            const float opacity=-std::expm1(-sigma*ds);
            const float integral=sigma>1e-6f?opacity/sigma:ds;
            result.radiance=result.radiance+s.emission*(integral*trans);
            trans*=1-opacity;++result.steps;
        }
        result.alpha=1-trans;out=result;return true;
    }
private:
    Sample evaluate(float3 world,float seconds,uint32_t detail)const{
        Sample out;
        const float t=seconds*def_.timeScale+def_.timeOffset;
        const auto p=(world-def_.origin-def_.drift*t)*(1.f/def_.scale);
        const float global=def_.strength.at(t/def_.envelopeDuration)*maskWeight(p,t,def_.globalMaskBits);
        if(global<=0)return out;
        float weight=0;
        for(size_t i=0;i<def_.count;++i){
            const Part& f=def_.parts[i];
            float a=0;
            if(f.minDetail>detail||!f.age(t,a))continue;
            const float u=a/f.duration,sz=f.size.at(u);
            const float strength=global*f.strength.at(u);
            if(strength<=0)continue;
            const auto q=p-f.center-f.drift*a-f.acceleration*(.5f*a*a);
            const float3 r=f.radius*sz;
            // Compact ellipsoid support: cheap rejection before noise.
            if(std::abs(q.x)>=r.x||std::abs(q.y)>=r.y||std::abs(q.z)>=r.z)continue;
            const float3 n{q.x/r.x,q.y/r.y,q.z/r.z};
            const float rr=n.x*n.x+n.y*n.y+n.z*n.z;
            if(rr>=1)continue;
            float w=(1-rr)*(1-rr)*strength;
            if(f.noise>0&&detail>0){
                const float seed=float(f.seed%4096u)*.173f;
                const auto np=n*f.frequency+float3{seed,seed*.73f-a*.7f,seed*.31f};
                float v=volume::volumeNoise(np);
                if(detail>=2)v=.7f*v+.3f*volume::volumeNoise(np*2.1f);
                if(detail>=3)v=.85f*v+.15f*volume::volumeNoise(np*4.3f);
                w*=1-f.noise+f.noise*std::clamp(v*1.6f,0.f,1.f);
            }
            w*=maskWeight(p,t,f.maskBits&~def_.globalMaskBits);
            out.density+=f.density*w;
            out.temperature+=f.temperature*w;
            out.emission=out.emission+f.emission*w;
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
} // namespace aiverse::spectra::functional
