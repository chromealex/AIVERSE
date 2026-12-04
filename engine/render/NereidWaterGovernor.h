// Presentation-only, host-owned frame budget; no ECS or RHI dependency.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <map>
namespace aiverse::render {
enum class NereidWaterTier:uint8_t {Full,Moderate,Reduced,Minimum};
struct NereidWaterBudget {
    NereidWaterTier tier=NereidWaterTier::Full;
    float lodDistanceScale=1.f,footprintScale=1.f;
    uint32_t distantRippleBudget=16,reflectionDivisor=2;
    float distantRippleCapacity=16.f; // fractional last-ranked event during transition
    float reflectionWeight=1.f; // fallback single-target planar contribution
    unsigned reflectionSecondaryDivisor=0;
    float reflectionSecondaryWeight=0.f;
    uint64_t reflectionPairMaxBytes=0;
};
inline constexpr NereidWaterBudget nereidWaterBudget(NereidWaterTier tier){
    switch(tier){
        case NereidWaterTier::Moderate:return {tier,.85f,1.25f,12,2,12.f};
        case NereidWaterTier::Reduced:return {tier,.70f,1.5f,8,3,8.f};
        case NereidWaterTier::Minimum:return {tier,.55f,2.f,4,4,4.f};
        default:return {};
    }
}
inline constexpr float nereidWaterMarker(NereidWaterTier tier){
    switch(tier){
        case NereidWaterTier::Moderate:return .3125f;
        case NereidWaterTier::Reduced:return .375f;
        case NereidWaterTier::Minimum:return .4375f;
        default:return .25f;
    }
}
// Quantized exact binary marker keeps -1/-2 reflection and -3 cascade ABI.
// Piecewise inverse of the shader mapping; endpoints match the old tier tags.
inline float nereidWaterMarker(const NereidWaterBudget& b){
    const float s=std::isfinite(b.footprintScale)?std::clamp(b.footprintScale,1.f,2.f):1.f;
    const float marker=s<=1.5f?.25f+(s-1.f)*.25f:.375f+(s-1.5f)*.125f;
    return std::round(marker*256.f)/256.f;
}
// Conservative known allocation estimate: each color+depth pair <=16 bytes/pixel.
inline uint64_t nereidReflectionPairBytes(int w,int h,unsigned a,unsigned b){
    if(w<=0||h<=0||w>32768||h>32768||a<2||a>4||b<2||b>4||a==b)return UINT64_MAX;
    auto pixels=[&](unsigned d){return uint64_t(std::max(w/int(d),16))*uint64_t(std::max(h/int(d),16));};
    return (pixels(a)+pixels(b))*16u;
}
inline bool nereidDualReflectionHeadroom(int fps,double cost,bool gpuMeasured){
    return gpuMeasured&&fps>=15&&fps<=240&&std::isfinite(cost)&&cost>0&&cost<=1000.0/fps*.55;
}
// Single fresh RTT transition: lower the planar contribution, resize at
// zero, then restore it. No previous-camera image or secondary target.
class NereidReflectionFade {
    unsigned applied_=2,target_=2,step_=6;
public:
    static constexpr unsigned halfFrames=6;
    void reset(unsigned divisor=2){
        applied_=target_=std::clamp(divisor,2u,4u);step_=halfFrames;
    }
    void advance(unsigned divisor){
        target_=std::clamp(divisor,2u,4u);
        if(applied_!=target_){
            if(step_)--step_;
            if(!step_)applied_=target_;
        }else if(step_<halfFrames)++step_;
    }
    unsigned divisor()const{return applied_;}
    float weight()const{
        const float u=float(step_)/halfFrames;
        return u*u*(3.f-2.f*u);
    }
    bool settled()const{return applied_==target_&&step_==halfFrames;}
};
// Presentation-only transition. One advance per submitted view; deterministic
// frame count, no simulation clock dependency or dual reflection residency.
class NereidWaterTransition {
    NereidWaterBudget current_{},start_{},goal_{};
    unsigned frame_=12;
    NereidReflectionFade reflectionFade_;
public:
    static constexpr unsigned durationFrames=12;
    bool settled()const{return frame_>=durationFrames&&reflectionFade_.settled();}
    const NereidWaterBudget& budget()const{return current_;}
    void reset(){current_=start_=goal_={};frame_=durationFrames;reflectionFade_.reset();}
    const NereidWaterBudget& advance(NereidWaterTier target,bool enabled=true,bool fadeReflection=false,uint64_t dualMaxBytes=0){
        if(!enabled){reset();return current_;}
        if(goal_.tier!=target){
            start_=current_;goal_=nereidWaterBudget(target);frame_=0;
        }
        if(frame_<durationFrames){
        ++frame_;
        const float u=float(frame_)/float(durationFrames);
        const float k=u*u*(3.f-2.f*u);
        current_.tier=target;
        current_.lodDistanceScale=start_.lodDistanceScale+(goal_.lodDistanceScale-start_.lodDistanceScale)*k;
        current_.footprintScale=start_.footprintScale+(goal_.footprintScale-start_.footprintScale)*k;
        current_.distantRippleCapacity=start_.distantRippleCapacity+
            (goal_.distantRippleCapacity-start_.distantRippleCapacity)*u;
        current_.distantRippleBudget=uint32_t(std::ceil(current_.distantRippleCapacity));
        // Legacy opt-in-off behavior: resize after the other ramps.
        current_.reflectionDivisor=start_.reflectionDivisor;
        if(frame_>=durationFrames)current_=goal_;
        }
        if(fadeReflection||dualMaxBytes){
            reflectionFade_.advance(goal_.reflectionDivisor);
            current_.reflectionDivisor=reflectionFade_.divisor();
            current_.reflectionWeight=reflectionFade_.weight();
        }else{
            if(frame_>=durationFrames)current_.reflectionDivisor=goal_.reflectionDivisor;
            reflectionFade_.reset(current_.reflectionDivisor);
            current_.reflectionWeight=1.f;
        }
        current_.reflectionSecondaryDivisor=0;
        current_.reflectionSecondaryWeight=0.f;
        current_.reflectionPairMaxBytes=0;
        if(dualMaxBytes&&frame_<durationFrames&&start_.reflectionDivisor!=goal_.reflectionDivisor){
            const float u=float(frame_)/durationFrames;
            const float mix=u*u*(3.f-2.f*u);
            const bool primaryOld=current_.reflectionDivisor==start_.reflectionDivisor;
            current_.reflectionSecondaryDivisor=primaryOld?goal_.reflectionDivisor:start_.reflectionDivisor;
            current_.reflectionSecondaryWeight=primaryOld?mix:1.f-mix;
            current_.reflectionPairMaxBytes=dualMaxBytes;
        }
        return current_;
    }
};
struct NereidRipplePresentationBudget {
    uint32_t count=16;
    float lastWeight=1.f;
    bool fading()const{return lastWeight<1.f;}
};
inline NereidRipplePresentationBudget nereidRipplePresentationBudget(float capacity){
    if(!std::isfinite(capacity))return {};
    capacity=std::clamp(capacity,1.f,16.f);
    const auto count=uint32_t(std::ceil(capacity));
    const float fraction=capacity-float(count-1);
    // Zero derivative at rank admission/removal; full-strength older ranks.
    return {count,fraction*fraction*(3.f-2.f*fraction)};
}
inline NereidRipplePresentationBudget nereidDistantRipplePresentationBudget(
        const NereidWaterBudget& budget,double x,double z,
        double minX,double maxX,double minZ,double maxZ){
    if(!std::isfinite(x)||!std::isfinite(z)||!std::isfinite(minX)||!std::isfinite(maxX)||
       !std::isfinite(minZ)||!std::isfinite(maxZ)||minX>maxX||minZ>maxZ)return {};
    const double dx=std::max({minX-x,0.0,x-maxX}),dz=std::max({minZ-z,0.0,z-maxZ});
    if(std::hypot(dx,dz)<=24.0)return {};
    // Respect explicit smaller integer caps as well as fractional transitions.
    return nereidRipplePresentationBudget(std::min(budget.distantRippleCapacity,float(budget.distantRippleBudget)));
}
inline uint32_t nereidDistantRippleBudget(NereidWaterBudget budget,double x,double z,
        double minX,double maxX,double minZ,double maxZ){
    return nereidDistantRipplePresentationBudget(budget,x,z,minX,maxX,minZ,maxZ).count;
}
// Frame ownership and evidence provenance are independent. The native
// platform loop owns begin/endFrame, but its draw callback is a legitimate
// submission. Unknown external callers, prewarm, scripted validation and
// offline video must never train the adaptive controller.
enum class NereidWaterFrameOwner:uint8_t {Unknown,Local,Platform};
inline constexpr bool nereidWaterEvidenceEligible(NereidWaterFrameOwner owner,
        bool measuring,bool interactive,bool prewarming,bool scripted,bool offline,
        bool enabled,bool settled){
    return owner!=NereidWaterFrameOwner::Unknown&&(measuring||interactive)&&
        !prewarming&&!scripted&&!offline&&enabled&&settled;
}
struct NereidWaterFrameSample {
    uint64_t serial=0,revision=0;
    double cpuMs=-1,gpuMs=-1;
    bool waterVisible=false;
};
class NereidWaterGovernor {
    int fps_=0;
    NereidWaterTier tier_=NereidWaterTier::Full;
    uint64_t revision_=1,lastSerial_=0;
    unsigned over_=0,under_=0,dwell_=0;
    double filteredMs_=0,transitionSourceMs_=0;
    bool transitionGpuMeasured_=false;
public:
    bool enabled()const{return fps_>=15&&fps_<=240;}
    int targetFps()const{return fps_;}
    uint64_t revision()const{return revision_;}
    double filteredMs()const{return filteredMs_;}
    bool dualReflectionHeadroom()const{return nereidDualReflectionHeadroom(fps_,transitionSourceMs_,transitionGpuMeasured_);}
    NereidWaterBudget budget()const{return nereidWaterBudget(tier_);}
    void setTargetFps(int fps){
        if(fps<15||fps>240)fps=0;
        if(fps==fps_)return;
        fps_=fps;tier_=NereidWaterTier::Full;++revision_;
        over_=under_=dwell_=0;filteredMs_=transitionSourceMs_=0;transitionGpuMeasured_=false;lastSerial_=0;
    }
    static bool validMs(double ms){return std::isfinite(ms)&&ms>0&&ms<=1000;}
    bool observe(NereidWaterFrameSample sample){
        if(!enabled()||!sample.serial||sample.serial<=lastSerial_||sample.revision!=revision_)return false;
        lastSerial_=sample.serial;
        if(!sample.waterVisible||(!validMs(sample.cpuMs)&&!validMs(sample.gpuMs))){
            // A visibility/measurement gap invalidates prior evidence, but not the applied tier.
            over_=under_=dwell_=0;filteredMs_=0;return false;
        }
        // CPU and GPU can overlap. Use max, not their sum or fake utilization.
        const double cost=std::max(validMs(sample.cpuMs)?sample.cpuMs:0.0,
                                   validMs(sample.gpuMs)?sample.gpuMs:0.0);
        filteredMs_=filteredMs_>0?filteredMs_*.85+cost*.15:cost;
        const double target=1000.0/fps_;
        if(filteredMs_>target*1.08){over_=std::min(over_+1,60u);under_=0;}
        else if(filteredMs_<target*.80){under_=std::min(under_+1,60u);over_=0;}
        else over_=under_=0;
        dwell_=std::min(dwell_+1,60u);
        auto next=tier_;
        if(dwell_>=12&&over_>=6&&tier_!=NereidWaterTier::Minimum)
            next=NereidWaterTier(uint8_t(tier_)+1);
        else if(dwell_>=12&&under_>=45&&tier_!=NereidWaterTier::Full)
            next=NereidWaterTier(uint8_t(tier_)-1);
        if(next==tier_)return false;
        transitionSourceMs_=filteredMs_;transitionGpuMeasured_=validMs(sample.gpuMs);
        tier_=next;++revision_;over_=under_=dwell_=0;filteredMs_=0;
        return true;
    }
};
// Host-side ordered delivery for mixed CPU-only and asynchronous GPU frames.
// Never block on a GPU query. Under queue pressure deliver the oldest CPU
// evidence instead; late completion for an evicted sample is ignored.
class NereidWaterSampleQueue {
    struct Entry {int camera;NereidWaterFrameSample sample;bool waiting;};
    std::map<uint64_t,Entry> entries_;
    uint64_t lastSubmitted_=0;
public:
    static constexpr std::size_t capacity=64;
    std::size_t pending()const{return entries_.size();}
    template<class Consume> void drain(Consume&& consume){
        while(!entries_.empty()&&!entries_.begin()->second.waiting){
            auto e=entries_.begin()->second;entries_.erase(entries_.begin());
            consume(e.camera,e.sample);
        }
    }
    template<class Consume> bool submit(int camera,NereidWaterFrameSample sample,bool waiting,Consume&& consume){
        if(!sample.serial||sample.serial<=lastSubmitted_)return false;
        lastSubmitted_=sample.serial;
        if(entries_.size()>=capacity){
            entries_.begin()->second.waiting=false;
            drain(consume);
        }
        entries_.emplace(sample.serial,Entry{camera,sample,waiting});
        drain(consume);
        return true;
    }
    bool resolve(uint64_t serial,double gpuMs){
        auto it=entries_.find(serial);
        if(it==entries_.end()||!it->second.waiting)return false;
        it->second.sample.gpuMs=gpuMs;it->second.waiting=false;return true;
    }
};
}
