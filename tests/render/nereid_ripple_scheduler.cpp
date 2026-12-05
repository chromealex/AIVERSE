#include "engine/render/NereidRippleScheduler.h"
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace aiverse::render;
using M=RippleSchedulerMode;using R=RippleSchedulerReason;
void check(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
int main(){
    check(parseRippleSchedulerMode("")==M::Auto&&parseRippleSchedulerMode("adaptive")==M::Adaptive&&
        parseRippleSchedulerMode("1")==M::ForceGpu&&parseRippleSchedulerMode("0")==M::Off&&
        parseRippleSchedulerMode("bad")==M::Invalid,"mode parser");
    check(!rippleSchedulerAccepted("Adreno (TM) 610")&&!rippleSchedulerRequestsProgram(M::Auto,false),"unapproved auto");
    RippleSchedulerInput w{M::Adaptive,false,true,true,256,64,64,64,{}};
    auto reason=[&](R r,bool gpu){auto d=chooseRippleScheduler(w);check(d.reason==r&&d.gpu==gpu,rippleSchedulerReasonName(r));};
    reason(R::AdaptiveGpu,true);
    check(chooseRippleScheduler(w).uploadBytes==22528&&chooseRippleScheduler(w).candidatePairs==16384,"work accounting");
    w.mode=M::Auto;reason(R::AwaitingAcceptance,false);w.accepted=true;reason(R::AdaptiveGpu,true);
    w.mode=M::Off;reason(R::Off,false);w.mode=M::Invalid;reason(R::Invalid,false);
    w.mode=M::Adaptive;w.available=false;reason(R::Unavailable,false);w.available=true;
    w.slotAvailable=false;reason(R::NoSlot,false);w.slotAvailable=true;
    w.events=0;reason(R::NoWork,false);w.events=257;reason(R::Limit,false);
    w.events=256;w.uniqueQueries=8;w.eligibleRows=64;reason(R::SmallWorkload,false);
    w.load.cpu=.85f;reason(R::TransferCost,false); // 22 KiB > 16 KiB
    w.uniqueQueries=16;reason(R::AdaptiveGpu,true);
    w.load.gpu=.82f;reason(R::SmallWorkload,false);
    w.uniqueQueries=64;reason(R::AdaptiveGpu,true);
    w.load.gpu=.95f;reason(R::GpuPressure,false);
    w.mode=M::ForceGpu;reason(R::ForcedGpu,true);
    w.slotAvailable=false;reason(R::NoSlot,false);w.slotAvailable=true;
    w.mode=M::Adaptive;w.load={};w.dispatchRows=1024;reason(R::TransferCost,false);
    w.dispatchRows=64;w.load={std::numeric_limits<float>::quiet_NaN(),2.f};reason(R::AdaptiveGpu,true);
    unsigned count=0;
    for(auto mode:{M::Off,M::Auto,M::Adaptive,M::ForceGpu,M::Invalid})
    for(bool accepted:{false,true})for(bool available:{false,true})for(bool slot:{false,true})
    for(uint32_t events:{0u,16u,64u,256u,257u})for(uint32_t rows:{0u,8u,64u,4096u,4097u}){
        RippleSchedulerInput i{mode,accepted,available,slot,events,rows,rows,rows,{}};
        const auto d=chooseRippleScheduler(i);
        if(d.gpu)check(available&&slot&&events>0&&events<=256&&rows>0&&rows<=4096&&
            (mode==M::Adaptive||mode==M::ForceGpu||(mode==M::Auto&&accepted)),"fail closed");
        ++count;
    }
    std::cout<<"PASS ripple scheduler "<<count<<" policy combinations\n";
}
