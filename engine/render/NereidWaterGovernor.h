// Presentation-only, host-owned frame budget; no ECS or RHI dependency. The rules are engine/fledge/water_budget.fdg (fledge/WaterRules.cpp).
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
namespace nemi::render {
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
NereidWaterBudget nereidWaterBudget(NereidWaterTier tier);
float nereidWaterMarker(NereidWaterTier tier);
// Quantized exact binary marker keeps -1/-2 reflection and -3 cascade ABI.
// Piecewise inverse of the shader mapping; endpoints match the old tier tags.
float nereidWaterMarker(const NereidWaterBudget& b);
// Conservative known allocation estimate: each color+depth pair <=16 bytes/pixel.
uint64_t nereidReflectionPairBytes(int w,int h,unsigned a,unsigned b);
bool nereidDualReflectionHeadroom(int fps,double cost,bool gpuMeasured);
// Single fresh RTT transition: lower the planar contribution, resize at
// zero, then restore it. No previous-camera image or secondary target.
class NereidReflectionFade {
    std::array<int32_t,3> fade_{2,2,6}; // applied divisor, target, step
public:
    static constexpr unsigned halfFrames=6;
    void reset(unsigned divisor=2);
    void advance(unsigned divisor);
    unsigned divisor()const{return unsigned(fade_[0]);}
    float weight()const;
    bool settled()const;
};
// Presentation-only transition. One advance per submitted view; deterministic
// frame count, no simulation clock dependency or dual reflection residency.
class NereidWaterTransition {
    std::array<NereidWaterBudget,3> way_{}; // now, from, to
    std::array<int32_t,3> fade_{2,2,6};
    int32_t frame_=12;
public:
    static constexpr unsigned durationFrames=12;
    bool settled()const;
    const NereidWaterBudget& budget()const{return way_[0];}
    void reset();
    const NereidWaterBudget& advance(NereidWaterTier target,bool enabled=true,bool fadeReflection=false,uint64_t dualMaxBytes=0);
};
struct NereidRipplePresentationBudget {
    uint32_t count=16;
    float lastWeight=1.f;
    bool fading()const{return lastWeight<1.f;}
};
NereidRipplePresentationBudget nereidRipplePresentationBudget(float capacity);
NereidRipplePresentationBudget nereidDistantRipplePresentationBudget(
        const NereidWaterBudget& budget,double x,double z,
        double minX,double maxX,double minZ,double maxZ);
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
    struct State {
        uint64_t revision=1,lastSerial=0;
        double filteredMs=0,transitionSourceMs=0;
        int32_t fps=0,over=0,under=0,dwell=0;
        NereidWaterTier tier=NereidWaterTier::Full;
        bool transitionGpuMeasured=false;
    } state_;
public:
    bool enabled()const{return state_.fps!=0;}
    int targetFps()const{return state_.fps;}
    uint64_t revision()const{return state_.revision;}
    double filteredMs()const{return state_.filteredMs;}
    bool dualReflectionHeadroom()const{return nereidDualReflectionHeadroom(state_.fps,state_.transitionSourceMs,state_.transitionGpuMeasured);}
    NereidWaterBudget budget()const{return nereidWaterBudget(state_.tier);}
    void setTargetFps(int fps);
    // CPU and GPU can overlap: the longer of the two counts.
    bool observe(NereidWaterFrameSample sample);
};
// Host-side ordered delivery for mixed CPU-only and asynchronous GPU frames.
// Never block on a GPU query. Under queue pressure deliver the oldest CPU
// evidence instead; late completion for an evicted sample is ignored.
class NereidWaterSampleQueue {
public:
    static constexpr std::size_t capacity=64;
    std::size_t pending()const{return std::size_t(count_);}
    template<class Consume> void drain(Consume&& consume){
        std::array<Entry,capacity+1> out;
        const int n=take(out);
        for(int i=0;i<n;++i){const auto& e=out[std::size_t(i)];consume(e.camera,NereidWaterFrameSample{e.serial,e.revision,e.cpuMs,e.gpuMs,e.waterVisible});}
    }
    template<class Consume> bool submit(int camera,NereidWaterFrameSample sample,bool waiting,Consume&& consume){
        if(!put(camera,sample,waiting))return false;
        drain(consume);
        return true;
    }
    bool resolve(uint64_t serial,double gpuMs);
private:
    struct Entry {
        uint64_t serial=0,revision=0;
        double cpuMs=0,gpuMs=0;
        int32_t camera=0;
        bool waterVisible=false,waiting=false;
    };
    bool put(int camera,const NereidWaterFrameSample& sample,bool waiting);
    int take(std::array<Entry,capacity+1>& out); // those at the front that wait no more
    std::array<Entry,capacity+1> entries_{};
    int count_=0;
    uint64_t lastSubmitted_=0;
};
}
