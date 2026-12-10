// Completed GPU scope timing feedback. Independent of RHI and effect shape.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace aiverse::spectra::functional {
struct TimingQualityPolicy {
    bool enabled=false;
    double targetMs=2.0;
    uint32_t maxAge=16,overSamples=2,underSamples=6;
    bool valid()const{
        return std::isfinite(targetMs)&&targetMs>=.05&&targetMs<=100&&maxAge>=2&&maxAge<=120&&
            overSamples>=1&&overSamples<=32&&underSamples>=1&&underSamples<=64;
    }
    bool operator==(const TimingQualityPolicy& r)const{
        return enabled==r.enabled&&targetMs==r.targetMs&&maxAge==r.maxAge&&overSamples==r.overSamples&&underSamples==r.underSamples;
    }
};
struct TimingQualityLimits {uint32_t steps=0,shadows=0;float detail=0;};
struct TimingQualityStats {
    uint32_t rung=4,accepted=0,rejected=0,changes=0;
    double filteredMs=0,lastMs=0;
    uint64_t lastFence=0;
};
class TimingQualityGovernor {
public:
    const TimingQualityStats& stats()const{return stats_;}
    void reset(){*this=TimingQualityGovernor{};}
    void clearEvidence(){over_=under_=0;stats_.filteredMs=0;}
    bool observe(const TimingQualityPolicy& p,uint64_t submitted,uint64_t completed,uint64_t now,double ms,bool valid){
        if(!p.enabled||!p.valid()||!valid||!std::isfinite(ms)||ms<=0||ms>10000||
           !submitted||submitted<=stats_.lastFence||submitted>completed||submitted>now||now-submitted>p.maxAge){++stats_.rejected;return false;}
        if(stats_.lastFence&&submitted-stats_.lastFence>p.maxAge)clearEvidence();
        stats_.lastFence=submitted;stats_.lastMs=ms;++stats_.accepted;
        stats_.filteredMs=stats_.filteredMs>0?.75*stats_.filteredMs+.25*ms:ms;
        if(stats_.filteredMs>p.targetMs*1.12){++over_;under_=0;}
        else if(stats_.filteredMs<p.targetMs*.78){++under_;over_=0;}
        else{over_=under_=0;}
        const auto old=stats_.rung;
        if(over_>=p.overSamples&&stats_.rung>0)--stats_.rung;
        else if(under_>=p.underSamples&&stats_.rung<4)++stats_.rung;
        if(old!=stats_.rung){++stats_.changes;clearEvidence();}
        else if(over_>=p.overSamples||under_>=p.underSamples){over_=under_=0;}
        return true;
    }
    TimingQualityLimits limits(uint32_t steps,uint32_t shadows,float detail)const{
        constexpr unsigned numer[]={2,3,4,6,8};
        constexpr unsigned shadowCaps[]={0,1,2,4,8};
        constexpr float detailCaps[]={0,1,2,3,3};
        const unsigned r=stats_.rung;
        return {steps?std::max(1u,steps*numer[r]/8):0u,std::min(shadows,shadowCaps[r]),std::min(detail,detailCaps[r])};
    }
private:
    TimingQualityStats stats_{};uint32_t over_=0,under_=0;
};
} // namespace aiverse::spectra::functional
