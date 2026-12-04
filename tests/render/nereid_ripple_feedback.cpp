#include "engine/render/NereidRippleFeedback.h"
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace aiverse::render;
using R=RippleSchedulerReason;
void check(bool b,const char* why){if(!b)throw std::runtime_error(why);}
int main(){
    RippleFeedbackHistory h;
    RippleFeedbackKey a{256,64,64,64,1024},b{128,64,64,64,1024};
    RippleSchedulerDecision base{true,R::AdaptiveGpu,16384,22528};
    auto next=[&](){h.advance();return h.choose(a,base,true);};
    for(int i=0;i<8;++i)check(next().decision.gpu,"no GPU timer, no CPU probing");
    check(!h.record(b,true,2,h.epoch()),"unknown workload rejected");
    check(!h.record(a,true,std::numeric_limits<double>::quiet_NaN(),h.epoch()),"invalid timer rejected");
    check(!h.record(a,true,0,h.epoch()),"zero rejected");
    check(h.record(a,true,2,h.epoch()),"first GPU sample");
    check(!h.record(a,true,2,h.epoch()),"duplicate sample rejected");
    unsigned cpuProbes=0,gpuSamples=1;
    for(int i=0;i<24;++i){
        auto c=next();
        if(c.decision.reason==R::FeedbackCpuProbe){++cpuProbes;check(h.record(a,false,.5,h.epoch()),"CPU probe");}
        else if(c.decision.gpu){++gpuSamples;check(h.record(a,true,2,h.epoch()),"GPU sample");}
    }
    check(cpuProbes>=3&&gpuSamples>=3,"both routes observed");
    auto c=next();check(!c.decision.gpu||c.decision.reason==R::FeedbackGpuProbe,"CPU preference");
    auto other=h.choose(b,base,true);check(other.cpuSamples==0&&other.gpuSamples==0&&other.decision.gpu,"workload isolation");
    RippleSchedulerDecision blocked{false,R::GpuPressure,16384,22528};
    check(h.choose(a,blocked,true).decision.reason==R::GpuPressure,"hard gate preserved");
    RippleSchedulerDecision forced{true,R::ForcedGpu,16384,22528};
    check(h.choose(a,forced,true).decision.reason==R::ForcedGpu,"force unchanged");
    auto oldEpoch=h.epoch();
    for(int i=0;i<241;++i)h.advance();
    check(!h.record(a,true,1,oldEpoch),"stale async sample rejected");
    c=h.choose(a,base,true);check(c.cpuSamples==0&&c.gpuSamples==0&&c.decision.gpu,"history expired");
    // Bounded history evicts old workload keys.
    for(unsigned i=0;i<40;++i){h.advance();auto k=a;k.events=i+1;h.choose(k,base,true);}
    check(!h.record(a,true,1,h.epoch()),"old key evicted");
    const auto abandoned=h.epoch();h.advance();h.choose(a,base,true);
    check(!h.record(a,true,1,abandoned),"late sample from prior key generation rejected");
    h.clear();check(h.epoch()==0,"reset");
    std::cout<<"PASS ripple feedback: isolation, invalid samples, probes, preference, safety and expiry\n";
}
