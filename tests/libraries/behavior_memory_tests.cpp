#include <aiverselib/BehaviorMemory.h>
#include <cstdlib>
#include <iostream>
using namespace aiverse::lib;
static void check(bool value) {if (!value) std::abort();}
int main() {
    AiMemory m; m.config={2,10,100};
    const auto event=[](std::uint64_t id,std::uint64_t tick,std::uint16_t importance,std::uint16_t confidence) {
        return AiEpisode{id,7,0,tick,tick,1,importance,confidence,AiEpisodeOrigin::Experienced};
    };
    using R=AiRememberResult;
    check(rememberAiEpisode(m,0,event(1,1,1000,1000),1)==R::Retained);
    check(rememberAiEpisode(m,0,event(2,2,100,1000),2)==R::Invalid);
    check(rememberAiEpisode(m,1,event(2,2,100,1000),2)==R::Retained);
    check(rememberAiEpisode(m,2,event(3,3,1,1),3)==R::Forgotten);
    check(m.lastEvent==3 && m.revision==3 && m.episodes.size()==2);
    check(rememberAiEpisode(m,3,event(3,4,1000,1000),4)==R::Invalid);
    check(rememberAiEpisode(m,3,event(4,4,200,1000),4)==R::Retained);
    check(m.episodes[0].id==1 && m.episodes[1].id==4);
    auto recalled=recallAiEpisodes(m,11,7,1,2);
    check(recalled && recalled->size()==2 && (*recalled)[0].episode.id==1 &&
          (*recalled)[0].effectiveConfidence==900);
    check(recallAiEpisodes(m,11,8,1,2)->empty());
    check(!recallAiEpisodes(m,3,0,0,2));
    check(recallAiEpisodes(m,UINT64_MAX,0,0,2)->empty());
    auto report=event(5,5,1000,900);report.origin=AiEpisodeOrigin::Reported;
    check(rememberAiEpisode(m,4,report,5)==R::Invalid);
    report.source=99;report.occurredAt=0;
    check(rememberAiEpisode(m,4,report,5)==R::Retained);
    check(recallAiEpisodes(m,5,7,1,2)->at(1).episode.source==99);
    check(rememberAiEpisode(m,5,event(6,105,1,1000),105)==R::Retained && m.episodes.size()==1);
    auto corrupt=m;corrupt.episodes[0].id=0;
    check(!validAiMemory(corrupt) && !recallAiEpisodes(corrupt,105,0,0,1));
    m.revision=UINT64_MAX;
    check(rememberAiEpisode(m,m.revision,event(7,106,1,1),106)==R::Invalid);
    std::cout<<"behavior episodic memory policies passed\n";
}
