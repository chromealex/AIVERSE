#include <aiverselib/BehaviorPersonality.h>
#include <cstdlib>
#include <iostream>
using namespace aiverse::lib;
static void check(bool ok){if(!ok)std::abort();}
int main(){
    AiPersonality p;
    p.traits[0]=1000;
    AiMotivationGoal safe;safe.id=1;safe.eligible=true;safe.traitWeights[0]=100;
    AiMotivationGoal explore;explore.id=2;explore.eligible=true;explore.baseUtility=150;
    std::array goals{safe,explore};
    check(chooseAiMotivation(p,nullptr,goals,0,2).goal==2);
    AiAffectEvent shock{1,{1000,0,0,0},500};
    check(applyAiAffect(p,0,shock,10));
    check(!applyAiAffect(p,1,shock,11));
    check(!applyAiAffect(p,0,{2,{1,0,0,0},1000},11));
    check(aiAffectAt(p,20)->at(0)==490 && p.affect[0]==500);
    check(aiAffectAt(p,UINT64_MAX)->at(0)==0);
    goals[0].affectWeights[0]=1000;
    check(chooseAiMotivation(p,nullptr,goals,20,2).goal==1);
    check(chooseAiMotivation(p,nullptr,goals,1010,2).goal==2);
    AiMemory m;m.config.decayPerInterval=0;
    check(rememberAiEpisode(m,0,{1,42,0,11,11,3,1000,1000,AiEpisodeOrigin::Experienced},11)==AiRememberResult::Retained);
    goals[1].memoryTopic=3;goals[1].memorySubject=42;goals[1].memoryWeight=-1000;
    check(chooseAiMotivation(p,&m,goals,1010,4).goal==1);
    check(!chooseAiMotivation(p,&m,goals,1010,3).valid);
    goals[1].memorySubject=43;
    check(chooseAiMotivation(p,&m,goals,1010,4).goal==2);
    goals[1].baseUtility=100;
    check(chooseAiMotivation(p,&m,goals,1010,4).goal==1);
    goals[0].eligible=false;
    check(chooseAiMotivation(p,&m,goals,1010,4).goal==2);
    goals[1].eligible=false;
    check(chooseAiMotivation(p,&m,goals,1010,4).goal==0);
    goals[1].id=1;
    check(!chooseAiMotivation(p,&m,goals,1010,4).valid);
    check(!applyAiAffect(p,1,{2,{1001,0,0,0},1000},11));
    check(!applyAiAffect(p,1,{2,{0,0,0,0},1000},9));
    check(p.revision==1);
    std::cout<<"behavior personality policies passed\n";
}
