#include <aiverselib/BehaviorAdaptive.h>
#include <aiverselib/BehaviorSocial.h>
#include <array>
#include <cstdlib>
#include <iostream>
using namespace aiverse::lib;
static void check(bool ok){if(!ok)std::abort();}
int main(){
    AiDirectorConfig c;
    AiDirectorState s;
    auto d=stepAiDirector(c,s,{900,900},0);
    check(d && d->difficulty==525 && d->cue==AiDirectorCue::Rest);
    check(!stepAiDirector(c,s,{900,0},0));
    d=stepAiDirector(c,s,{900,0},1);
    check(d && d->difficulty==525 && d->cue==AiDirectorCue::None);
    d=stepAiDirector(c,s,{100,0},10);
    check(d && d->difficulty==500 && d->cue==AiDirectorCue::None);
    d=stepAiDirector(c,s,{520,0},60);
    check(d && d->difficulty==500 && d->cue==AiDirectorCue::Challenge);
    check(!stepAiDirector(c,s,{-1,0},70) && s.lastTick==60);
    c.maximum=500;
    d=stepAiDirector(c,s,{1000,500},70);
    check(d && d->difficulty==500);

    AiFrozenPolicy model{1,{{1,{}},{2,{}}}};
    AiFeatures left{-1000,0,0,0,0,0,0,0},right{1000,0,0,0,0,0,0,0};
    const auto any=[](auto){return true;};
    std::array<AiTrainingSample,2> samples{{{2,right,2},{1,left,1}}};
    check(chooseLearnedAction(model,right,any)==1);
    const auto trained=trainAiImitation(model,samples,4,1);
    check(trained && chooseLearnedAction(*trained,left,any)==1 && chooseLearnedAction(*trained,right,any)==2);
    check(chooseLearnedAction(*trained,right,[](auto id){return id==1;})==1);
    check(!chooseLearnedAction(*trained,right,[](auto){return false;}));
    std::reverse(samples.begin(),samples.end());
    const auto again=trainAiImitation(model,samples,4,1);
    check(again && again->actions[0].weights==trained->actions[0].weights && again->actions[1].weights==trained->actions[1].weights);
    samples[1].id=samples[0].id;
    check(!trainAiImitation(model,samples,4,1));
    check(!trainAiImitation(model,samples,17,1));
    model.actions[1].id=1;
    check(!chooseLearnedAction(model,left,any));

    std::array<AiSocialOption,4> options{{{4,1,100,200,100,true},{3,2,900,0,100,true},{2,1,900,0,10,true},{1,1,900,0,10,true}}};
    auto social=chooseSocialAction(1,options,4);
    check(social.valid && social.action==1);
    check(chooseSocialAction(0,options,4).valid && !chooseSocialAction(0,options,4).action);
    check(!chooseSocialAction(1,options,3).valid);
    options[0].id=options[1].id;
    check(!chooseSocialAction(1,options,4).valid);

    const std::array<AiNegotiatingParty,3> parties{{{3,5},{1,0},{2,0}}};
    std::array<AiNegotiationOffer,4> offers{{{4,{{1,100},{2,-1},{3,100}}},{3,{{3,10},{2,5},{1,5}}},{2,{{1,6},{2,6},{3,11}}},{1,{{1,6},{2,6},{3,11}}}}};
    const auto deal=chooseNegotiation(parties,offers,12);
    check(deal.valid && deal.offer==1 && deal.minimumSurplus==6 && deal.totalSurplus==18);
    std::reverse(offers.begin(),offers.end());
    check(chooseNegotiation(parties,offers,12).offer==1);
    check(!chooseNegotiation(parties,offers,11).valid);
    offers[0].utilities[0].party=2;
    check(!chooseNegotiation(parties,offers,12).valid);
    std::cout<<"behavior adaptive and social policies passed\n";
}
