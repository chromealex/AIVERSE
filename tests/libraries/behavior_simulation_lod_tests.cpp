#include <aiverselib/BehaviorSimulationLod.h>
#include <cstdlib>
#include <iostream>
using namespace aiverse;
using namespace aiverse::lib;
static void check(bool ok){if(!ok)std::abort();}
int main(){
    world::SimulationLodConfig cfg;cfg.enabled=true;
    AiDecisionLod s;
    check(aiDecisionDue(s,0));
    check(sampleAiDecisionLod(s,cfg,100,1,0) && aiDecisionDue(s,0));
    check(noteAiDecisionGrant(s,0) && !aiDecisionDue(s,0));
    check(!noteAiDecisionGrant(s,0));
    for(std::uint32_t tick=1;tick<16;++tick){
        check(sampleAiDecisionLod(s,cfg,100,1,tick));
        check(s.tier==world::SimulationLodTier::Cold && s.period==16 && !aiDecisionDue(s,tick));
    }
    check(sampleAiDecisionLod(s,cfg,100,1,16) && aiDecisionDue(s,16));
    // Missed grant does not wait another modulo window.
    check(sampleAiDecisionLod(s,cfg,100,1,17) && aiDecisionDue(s,17));
    check(noteAiDecisionGrant(s,17));
    check(sampleAiDecisionLod(s,cfg,8,1,18) && s.period==4 && s.promoted && aiDecisionDue(s,18));
    check(sampleAiDecisionLod(s,cfg,100,1,19) && s.promoted && aiDecisionDue(s,19));
    check(noteAiDecisionGrant(s,19) && !s.promoted);
    check(sampleAiDecisionLod(s,cfg,100,1,20,true) && s.period==1 && aiDecisionDue(s,20));
    check(noteAiDecisionGrant(s,20));
    check(sampleAiDecisionLod(s,cfg,100,1,21) && !aiDecisionDue(s,21));
    check(aiDecisionDue(s,22)); // stale sample fails hot
    check(sampleAiDecisionLod(s,cfg,std::nullopt,1,22) && s.period==1 && aiDecisionDue(s,22));
    check(!sampleAiDecisionLod(s,cfg,100,1,22));
    check(!sampleAiDecisionLod(s,cfg,100,1,21));
    cfg.enabled=false;
    check(sampleAiDecisionLod(s,cfg,100,1,23) && s.period==1);
    auto corrupt=s;corrupt.period=0;
    check(!validAiDecisionLod(corrupt) && aiDecisionDue(corrupt,23));
    std::cout<<"behavior simulation LOD policies passed\n";
}
