#pragma once
#include <cmath>
#include <cstdint>

namespace aiverse::render::strata {

// Exact workload epoch is supplied by the isolated render owner. It must
// change with camera, roster/transforms, scene state or rendering policy.
// This is a cost comparison, never a correctness or deployment certificate.
struct MetalFrameCostKey {
    uint64_t workloadEpoch=0,geometryRevision=0,materialRevision=0;
    uint32_t width=0,height=0,originals=0,probes=0;
    bool operator==(const MetalFrameCostKey&)const=default;
    bool valid()const{
        return workloadEpoch&&geometryRevision&&materialRevision&&width&&height&&
            width<=32768&&height<=32768&&originals&&originals<=16&&probes&&probes<=originals;
    }
};
enum class MetalFrameRoute : uint8_t { Legacy, SpatialIcb };
struct MetalFrameCostSample {
    MetalFrameCostKey key{};
    MetalFrameRoute route=MetalFrameRoute::Legacy;
    uint64_t frame=0;
    double cpuMs=0,gpuMs=0;
    uint32_t submitted=0,hostFallbacks=0;
    bool physical=false,complete=false;
    bool valid()const{
        return key.valid()&&frame&&physical&&complete&&!hostFallbacks&&
            std::isfinite(cpuMs)&&cpuMs>0&&cpuMs<=60000&&
            std::isfinite(gpuMs)&&gpuMs>0&&gpuMs<=60000&&
            ((route==MetalFrameRoute::Legacy&&submitted==0)||
             (route==MetalFrameRoute::SpatialIcb&&submitted==key.probes));
    }
};

// Paired normalized costs, not the sum of overlapping CPU and GPU clocks.
// Keep one exact workload. Delayed, mixed or incomplete pairs cannot train.
class MetalFrameCostPolicy {
public:
    static constexpr uint32_t kMinimumPairs=5;
    static constexpr uint64_t kMaxPairGap=8,kMaxAge=240;
    void reset(){*this={};}
    bool record(const MetalFrameCostSample& legacy,const MetalFrameCostSample& spatial){
        if(!legacy.valid()||!spatial.valid()||legacy.route!=MetalFrameRoute::Legacy||
           spatial.route!=MetalFrameRoute::SpatialIcb||legacy.key!=spatial.key||
           legacy.frame==spatial.frame)return false;
        const auto first=legacy.frame<spatial.frame?legacy.frame:spatial.frame;
        const auto last=legacy.frame>spatial.frame?legacy.frame:spatial.frame;
        if(last-first>kMaxPairGap||first<=lastFrame_)return false;
        const double cpu=spatial.cpuMs/legacy.cpuMs,gpu=spatial.gpuMs/legacy.gpuMs;
        if(!std::isfinite(cpu)||!std::isfinite(gpu)||cpu<=0||gpu<=0)return false;
        if(key_!=legacy.key||!pairs_||first-lastFrame_>kMaxAge){
            key_=legacy.key;pairs_=1;cpuRatio_=cpu;gpuRatio_=gpu;
        }else{
            cpuRatio_+=(cpu-cpuRatio_)*.25;gpuRatio_+=(gpu-gpuRatio_)*.25;
            if(pairs_<UINT32_MAX)++pairs_;
        }
        lastFrame_=last;return true;
    }
    bool prefer(const MetalFrameCostKey& key,uint64_t now,bool independentAcceptance)const{
        return independentAcceptance&&key.valid()&&key==key_&&pairs_>=kMinimumPairs&&
            now>=lastFrame_&&now-lastFrame_<=kMaxAge&&
            cpuRatio_<=1.02&&gpuRatio_<=1.02&&(cpuRatio_<.85||gpuRatio_<.85);
    }
    uint32_t pairs()const{return pairs_;}
    double cpuRatio()const{return cpuRatio_;}
    double gpuRatio()const{return gpuRatio_;}
private:
    MetalFrameCostKey key_{};
    uint64_t lastFrame_=0;
    uint32_t pairs_=0;
    double cpuRatio_=0,gpuRatio_=0;
};

} // namespace aiverse::render::strata
