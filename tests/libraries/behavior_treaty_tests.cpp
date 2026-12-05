#include <aiverselib/BehaviorTreaty.h>
#include <array>
#include <cstdlib>
#include <iostream>

using namespace aiverse::lib;
namespace dip=aiverse::lib::mechanics;
static void check(bool ok){if(!ok)std::abort();}
int main(){
    using T=dip::Treaty;
    dip::DiplomacyState s;s.factions={1,2};
    const dip::DiplomacyConfig c;
    std::map<std::int64_t,dip::FactionFacts> facts{{1,{1,100,0,0,true}},{2,{2,100,0,0,true}}};
    check(dip::addModifier(s,1,2,{1,200,0,0}));
    const std::array<AiTreatyOffer,2> offers{{{UINT64_MAX,1,2,T::OpenBorders},{1,1,2,T::TradePact}}};
    const auto allow=[](const AiTreatyOffer&){return true;};
    auto quotes=quoteAiTreaties(s,c,facts,1,2,0,0,offers,4,allow);
    check(quotes&&quotes->offers.size()==2);
    check(chooseNegotiation(quotes->parties,quotes->offers,4).offer==1);
    check(!quoteAiTreaties(s,c,facts,1,2,0,0,offers,3,allow));
    auto duplicate=offers;duplicate[1].id=UINT64_MAX;
    check(!quoteAiTreaties(s,c,facts,1,2,0,0,duplicate,4,allow));
    auto directional=offers;directional[0].treaty=T::Vassal;
    check(!quoteAiTreaties(s,c,facts,1,2,0,0,directional,4,allow));
    facts.at(2).ai=false;
    check(!quoteAiTreaties(s,c,facts,1,2,0,0,offers,4,allow));
    facts.at(2).ai=true;
    const auto denied=[](const AiTreatyOffer&){return false;};
    check(quoteAiTreaties(s,c,facts,1,2,0,0,offers,4,denied)->offers.empty());
    const auto expected=offers[0];
    check(!prepareAiTreatyCommand(s,c,facts,expected,offers[1],1,1,1,0,0,allow));
    check(!prepareAiTreatyCommand(s,c,facts,expected,expected,1,2,1,0,0,allow));
    check(!prepareAiTreatyCommand(s,c,facts,expected,expected,1,1,1,51,0,allow));
    check(!prepareAiTreatyCommand(s,c,facts,expected,expected,1,1,1,0,0,denied));
    auto command=prepareAiTreatyCommand(s,c,facts,expected,expected,1,1,1,0,0,allow);
    check(command&&!command->forceAccept&&command->deal.items.empty()&&command->deal.treaties==std::vector<T>{T::OpenBorders});
    check(s.pairs.at({1,2}).treaties.empty());
    auto events=dip::stepDiplomacy(c,s,1,std::span<const dip::DiploCommand>(&*command,1),facts,{});
    check(events&&s.pairs.at({1,2}).treaties.contains(T::OpenBorders)&&events->back().kind==dip::DiploEventKind::Accepted);
    check(!prepareAiTreatyCommand(s,c,facts,expected,expected,1,1,2,0,0,allow));
    check(!prepareAiTreatyCommand(s,c,facts,offers[1],offers[1],1,1,1,0,0,allow));
    // Changed relation after quoting must refuse before owner command creation.
    check(dip::addModifier(s,1,2,{1,-500,0,0}));
    check(!prepareAiTreatyCommand(s,c,facts,offers[1],offers[1],1,1,2,0,0,allow));
    // A peace proposal is bilateral; no other treaty may bypass an ongoing war.
    dip::DiplomacyState war;war.factions={1,2};
    war.pairs[{1,2}].treaties[T::War]=0;
    check(dip::addModifier(war,1,2,{1,400,0,0}));
    const AiTreatyOffer peace{7,1,2,T::Peace};
    check(quoteAiTreaties(war,c,facts,1,2,0,0,offers,4,allow)->offers.empty());
    auto truce=prepareAiTreatyCommand(war,c,facts,peace,peace,2,2,5,0,0,allow);
    check(truce.has_value());
    events=dip::stepDiplomacy(c,war,5,std::span<const dip::DiploCommand>(&*truce,1),facts,{});
    check(events&&!dip::atWar(war,1,2)&&war.pairs.at({1,2}).truceUntil==15);
    check(!prepareAiTreatyCommand(war,c,facts,peace,peace,2,2,6,0,0,allow));
    facts.at(1).military=INT64_MAX;
    check(!quoteAiTreaties(s,c,facts,1,2,0,0,offers,4,allow));
    std::cout<<"AI treaty owner command policies passed\n";
}
