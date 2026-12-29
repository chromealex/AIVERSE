#include "engine/render/NereidWaterGovernor.h"
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
using namespace nemi::render;
void check(bool v,const char* why){if(!v)throw std::runtime_error(why);}
int main(){
    using Owner=NereidWaterFrameOwner;
    for(auto owner:{Owner::Unknown,Owner::Local,Owner::Platform})
        for(unsigned mask=0;mask<128;++mask){
            const bool measuring=mask&1,interactive=mask&2,prewarm=mask&4,
                scripted=mask&8,offline=mask&16,enabled=mask&32,settled=mask&64;
            const bool expected=(owner==Owner::Local||owner==Owner::Platform)&&
                (measuring||interactive)&&!prewarm&&!scripted&&!offline&&enabled&&settled;
            check(nereidWaterEvidenceEligible(owner,measuring,interactive,prewarm,
                scripted,offline,enabled,settled)==expected,"host submission evidence eligibility");
        }
    NereidWaterGovernor g;
    uint64_t seq=0;
    auto sample=[&](double cpu,double gpu,bool visible=true){
        return g.observe({++seq,g.revision(),cpu,gpu,visible});
    };
    check(!g.enabled()&&g.budget().tier==NereidWaterTier::Full,"default off");
    for(int i=0;i<60;++i)sample(45,50);
    check(g.budget().tier==NereidWaterTier::Full,"disabled unchanged");
    g.setTargetFps(60);
    for(int i=0;i<11;++i)check(!sample(25,35),"initial dwell");
    check(sample(25,35)&&g.budget().tier==NereidWaterTier::Moderate,"degrade one step");
    auto stale=g.revision()-1;
    check(!g.observe({++seq,stale,90,90,true}),"old tier sample refused");
    for(int i=0;i<12;++i)sample(30,40);
    check(g.budget().tier==NereidWaterTier::Reduced,"degrade second step");
    for(int i=0;i<12;++i)sample(30,40);
    check(g.budget().tier==NereidWaterTier::Minimum,"bounded minimum");
    for(int i=0;i<100;++i)sample(50,60);
    check(g.budget().tier==NereidWaterTier::Minimum,"no lower tier");
    for(int i=0;i<30;++i)sample(6,7);
    check(g.budget().tier==NereidWaterTier::Minimum,"slow recovery");
    for(int i=0;i<100;++i)sample(6,7);
    check(g.budget().tier!=NereidWaterTier::Minimum,"recover");
    for(int i=0;i<200;++i)sample(6,7);
    check(g.budget().tier==NereidWaterTier::Full,"recover full");
    for(int i=0;i<60;++i)sample(80,80,false);
    check(g.budget().tier==NereidWaterTier::Full,"no visible water");
    for(int i=0;i<60;++i)sample(-1,std::numeric_limits<double>::quiet_NaN());
    check(g.budget().tier==NereidWaterTier::Full,"invalid samples");
    for(int i=0;i<60;++i)sample(10,10);
    check(g.budget().tier==NereidWaterTier::Full,"overlap not summed");
    for(int i=0;i<36;++i)sample(25,-1);
    check(g.budget().tier==NereidWaterTier::Minimum,"CPU-only fallback");
    auto b=g.budget();
    check(b.reflectionDivisor==4&&b.distantRippleBudget==4,"minimum budget");
    check(nereidDistantRippleBudget(b,0,0,-1,1,-1,1)==16,"near tile protected");
    check(nereidDistantRippleBudget(b,0,0,100,110,100,110)==4,"distant tile budget");
    check(nereidDistantRippleBudget(b,0,0,2,1,1,2)==16,"unknown tile protected");
    g.setTargetFps(0);check(!g.enabled()&&g.budget().tier==NereidWaterTier::Full,"reset off");
    g.setTargetFps(60);
    for(int i=0;i<11;++i)sample(80,80);
    sample(80,80,false);
    check(g.filteredMs()==0,"visibility gap clears prior evidence");
    for(int i=0;i<12;++i)sample(8,8);
    check(g.budget().tier==NereidWaterTier::Full,"no stale degradation after gap");
    NereidWaterSampleQueue q;
    std::vector<uint64_t> delivered;
    std::vector<int> cameras;
    std::vector<double> gpu;
    auto receive=[&](int camera,NereidWaterFrameSample s){
        delivered.push_back(s.serial);cameras.push_back(camera);gpu.push_back(s.gpuMs);
    };
    q.submit(2,{1,1,7,-1,true},true,receive);
    q.submit(2,{2,1,8,-1,true},false,receive);
    q.submit(3,{3,1,9,-1,true},true,receive);
    check(q.resolve(3,30),"out-of-order GPU arrival");
    q.drain(receive);
    check(delivered.empty(),"later evidence cannot overtake");
    check(q.resolve(1,20),"first GPU arrival");
    q.drain(receive);
    check(delivered==std::vector<uint64_t>{1,2,3}&&cameras==std::vector<int>{2,2,3}
        &&gpu==std::vector<double>{20,-1,30},"ordered mixed evidence and camera identity");
    check(!q.resolve(1,99)&&!q.submit(2,{3,1,8,-1,true},false,receive),"duplicate rejected");
    for(uint64_t i=4;i<=68;++i)q.submit(2,{i,1,8,-1,true},true,receive);
    check(q.pending()==NereidWaterSampleQueue::capacity&&delivered.back()==4&&gpu.back()==-1,"bounded CPU fallback");
    check(!q.resolve(4,99),"late completion after fallback ignored");
    for(uint64_t i=5;i<=68;++i)check(q.resolve(i,-1),"remaining pending resolve");
    q.drain(receive);
    check(q.pending()==0&&delivered.size()==68&&delivered.back()==68,"no lost sample");
    NereidWaterTransition transition;
    check(transition.settled(),"initial full settled");
    auto prev=transition.budget();
    for(unsigned i=1;i<=NereidWaterTransition::durationFrames;++i){
        auto next=transition.advance(NereidWaterTier::Minimum);
        check(next.footprintScale>=prev.footprintScale&&next.lodDistanceScale<=prev.lodDistanceScale
            &&next.distantRippleBudget<=prev.distantRippleBudget,"monotonic degradation");
        const auto marker=nereidWaterMarker(next);
        check(marker>=.25f&&marker<=.4375f&&marker*256.f==std::floor(marker*256.f),"exact tag");
        const float decoded=marker<=.375f?1.f+(marker-.25f)*4.f:1.5f+(marker-.375f)*8.f;
        check(std::abs(decoded-next.footprintScale)<=.016f,"shader decode quantization");
        check(next.reflectionDivisor==(i==NereidWaterTransition::durationFrames?4u:2u),"single delayed resize");
        check(nereidDistantRippleBudget(next,0,0,-1,1,-1,1)==16,"near guard during transition");
        prev=next;
    }
    check(transition.settled()&&prev.footprintScale==2.f&&prev.distantRippleBudget==4,"exact target");
    auto recovering=transition.advance(NereidWaterTier::Full);
    check(!transition.settled()&&recovering.footprintScale<2.f&&recovering.reflectionDivisor==4,"smooth reverse");
    auto retarget=transition.advance(NereidWaterTier::Reduced);
    check(std::abs(retarget.footprintScale-recovering.footprintScale)<.1f,"retarget continuous");
    auto off=transition.advance(NereidWaterTier::Minimum,false);
    check(transition.settled()&&off.tier==NereidWaterTier::Full&&off.footprintScale==1.f,"disabled restores exact full");
    for(auto tier:{NereidWaterTier::Full,NereidWaterTier::Moderate,NereidWaterTier::Reduced,NereidWaterTier::Minimum})
        check(nereidWaterMarker(nereidWaterBudget(tier))==nereidWaterMarker(tier),"legacy marker parity");
    NereidWaterTransition fadeTransition;
    float priorCapacity=16.f;
    bool fractional=false;
    for(unsigned i=0;i<NereidWaterTransition::durationFrames;++i){
        const auto next=fadeTransition.advance(NereidWaterTier::Moderate);
        auto fade=nereidDistantRipplePresentationBudget(next,0,0,100,110,100,110);
        check(next.distantRippleCapacity<=priorCapacity&&fade.count==next.distantRippleBudget,"continuous capacity cap");
        check(fade.lastWeight>0.f&&fade.lastWeight<=1.f,"bounded last rank");
        fractional|=fade.fading();
        auto near=nereidDistantRipplePresentationBudget(next,0,0,-1,1,-1,1);
        check(near.count==16&&!near.fading(),"near stays fully weighted");
        priorCapacity=next.distantRippleCapacity;
    }
    check(fractional&&fadeTransition.settled(),"fractional rank frames exist");
    auto half=nereidRipplePresentationBudget(12.5f);
    check(half.count==13&&half.lastWeight==.5f,"half event");
    check(nereidRipplePresentationBudget(12.f).count==12&&!nereidRipplePresentationBudget(12.f).fading(),"integer endpoint GPU eligible");
    check(nereidRipplePresentationBudget(12.001f).lastWeight<.00001f,"admission starts near zero");
    check(nereidRipplePresentationBudget(12.999f).lastWeight>.99999f,"admission ends near full");
    check(nereidRipplePresentationBudget(std::numeric_limits<float>::quiet_NaN()).count==16,"invalid full fallback");
    auto recoveringFade=fadeTransition.advance(NereidWaterTier::Full);
    check(recoveringFade.distantRippleCapacity>12.f&&recoveringFade.distantRippleCapacity<13.f,"gradual recovery");
    NereidReflectionFade reflection;
    float previousWeight=1.f;
    for(unsigned i=1;i<=NereidReflectionFade::halfFrames;++i){
        reflection.advance(4);
        check(reflection.weight()<=previousWeight,"reflection fade down");
        check(reflection.divisor()==(i==NereidReflectionFade::halfFrames?4u:2u),"resize only at zero");
        previousWeight=reflection.weight();
    }
    check(reflection.weight()==0.f&&!reflection.settled(),"zero contribution at resize");
    for(unsigned i=0;i<NereidReflectionFade::halfFrames;++i){
        reflection.advance(4);
        check(reflection.weight()>=previousWeight&&reflection.divisor()==4,"restore fresh target");
        previousWeight=reflection.weight();
    }
    check(reflection.settled()&&reflection.weight()==1.f,"full restored");
    reflection.advance(3);const auto falling=reflection.weight();
    reflection.advance(4);
    check(reflection.divisor()==4&&reflection.weight()>falling,"retarget cancels before resize");
    NereidWaterTransition reflectionTransition;
    for(unsigned i=1;i<=NereidWaterTransition::durationFrames;++i){
        auto next=reflectionTransition.advance(NereidWaterTier::Reduced,true,true);
        check(next.reflectionDivisor==(i<6?2u:3u),"host reflection ramp divisor");
        if(i==6)check(next.reflectionWeight==0.f,"host swap at zero");
        if(i<12)check(!reflectionTransition.settled(),"no timing admission during fade");
    }
    check(reflectionTransition.settled()&&reflectionTransition.budget().reflectionWeight==1.f,"host fully settled");
    reflectionTransition.advance(NereidWaterTier::Minimum,true,true);
    auto reset=reflectionTransition.advance(NereidWaterTier::Full,false,true);
    check(reset.reflectionWeight==1.f&&reset.reflectionDivisor==2&&reflectionTransition.settled(),"disable exact reset");
    check(nereidReflectionPairBytes(1920,1080,2,4)==uint64_t(960*540+480*270)*16,"dual allocation estimate");
    check(nereidReflectionPairBytes(1920,1080,2,2)==UINT64_MAX,"duplicate divisor denied");
    check(nereidDualReflectionHeadroom(60,8,true)&&!nereidDualReflectionHeadroom(60,10,true)&&
          !nereidDualReflectionHeadroom(60,8,false),"measured GPU headroom only");
    NereidWaterTransition dualTransition;
    float newWeight=0.f;
    for(unsigned i=1;i<=NereidWaterTransition::durationFrames;++i){
        auto next=dualTransition.advance(NereidWaterTier::Reduced,true,true,16*1024*1024);
        if(i<12){
            check(next.reflectionSecondaryDivisor==(i<6?3u:2u),"secondary follows opposite target");
            const float weight=i<6?next.reflectionSecondaryWeight:1.f-next.reflectionSecondaryWeight;
            check(weight>=newWeight&&weight<1.f,"continuous dual blend across primary swap");newWeight=weight;
        }else check(!next.reflectionSecondaryDivisor&&next.reflectionWeight==1.f,"secondary released at endpoint");
    }
    check(dualTransition.settled(),"dual transition settled");
    std::cout<<"PASS NEREID water governor: frame budget, hysteresis, ordered samples, transition, ripple fade, reflection fade, dual admission, near guard\n";
}
