#include <aiverselib/BehaviorAdmission.h>
#include <cstdlib>
#include <iostream>
using namespace aiverse::lib;
static void check(bool value){if(!value)std::abort();}
int main(){
    const AiSharedBudgetConfig config;
    check(aiVisitCredits(config)==9121);
    AiChannelGrant g{0,aiLegacyChannels,0};
    std::uint32_t spent=0;
    for (std::size_t i=0;i<aiLegacyChannelCount;++i) {
        const auto channel=static_cast<AiChannel>(i);
        check(consumeAiGrant(g,config,channel,config.caps[i]));
        spent+=config.caps[i];
        check(!consumeAiGrant(g,config,channel,1));
    }
    check(g.used==aiLegacyChannels && spent==*aiVisitCredits(config));
    auto extended=config;extended.tickCredits=9221;
    extended.caps[static_cast<std::size_t>(AiChannel::Motivation)]=40;
    extended.caps[static_cast<std::size_t>(AiChannel::Group)]=60;
    check(aiVisitCredits(extended)==9221);
    AiChannelGrant advisory{2,aiChannelBit(AiChannel::Motivation)|aiChannelBit(AiChannel::Group),0};
    check(!consumeAiGrant(advisory,config,AiChannel::Motivation,1));
    check(!consumeAiGrant(advisory,extended,AiChannel::Motivation,41));
    check(consumeAiGrant(advisory,extended,AiChannel::Motivation,40));
    check(!consumeAiGrant(advisory,extended,AiChannel::Motivation,1));
    check(consumeAiGrant(advisory,extended,AiChannel::Group,60));
    AiChannelGrant restricted{10,aiChannelBit(AiChannel::Learned),0};
    check(!consumeAiGrant(restricted,config,AiChannel::Planning,1));
    check(!consumeAiGrant(restricted,config,AiChannel::Learned,33));
    check(!consumeAiGrant(restricted,config,AiChannel::Learned,0));
    check(!consumeAiGrant(restricted,config,AiChannel::Count,1));
    auto invalid=config;invalid.tickCredits=1;
    check(!aiVisitCredits(invalid));
    check(!consumeAiGrant(restricted,invalid,AiChannel::Learned,1));
    check(restricted.used==0 && consumeAiGrant(restricted,config,AiChannel::Learned,32));
    invalid=config;invalid.caps[0]=UINT32_MAX;
    check(!aiVisitCredits(invalid));
    invalid=config;invalid.desiredPeriod=0;
    check(!aiVisitCredits(invalid));
    AiChannelGrant malformed{0,1,2};
    check(!validAiGrant(malformed));
    check(!consumeAiGrant(malformed,config,AiChannel::Planning,1));

    AiDispatchStamp stamp;
    unsigned calls=0;
    const auto commit=[&](AiChannel c,std::uint64_t id){
        ++calls;return c==AiChannel::Negotiation && id==UINT64_MAX;
    };
    using R=AiChannelAdmission;
    check(admitAiChannelProposal(stamp,{AiChannel::Environment,1,{4,7}},{4,7},commit)==R::Stale);
    check(admitAiChannelProposal(stamp,{AiChannel::Influence,1,{4,7}},{4,7},commit)==R::Stale);
    check(admitAiChannelProposal(stamp,{AiChannel::Negotiation,UINT64_MAX,{4,6}},{4,7},commit)==R::Stale);
    check(admitAiChannelProposal(stamp,{AiChannel::Negotiation,UINT64_MAX,{3,7}},{4,7},commit)==R::Stale);
    check(admitAiChannelProposal(stamp,{AiChannel::Negotiation,UINT64_MAX,{4,7}},{4,7},commit)==R::Accepted);
    check(admitAiChannelProposal(stamp,{AiChannel::Learned,1,{4,8}},{4,8},commit)==R::Duplicate);
    check(admitAiChannelProposal(stamp,{AiChannel::Planning,1,{5,7}},{5,7},commit)==R::Duplicate);
    check(admitAiChannelProposal(stamp,{AiChannel::Social,1,{5,8}},{5,8},commit)==R::Refused);
    check(admitAiChannelProposal(stamp,{AiChannel::Negotiation,UINT64_MAX,{6,8}},{6,8},commit)==R::Duplicate);
    check(admitAiChannelProposal(stamp,{AiChannel::Negotiation,UINT64_MAX,{6,9}},{6,9},commit)==R::Accepted);
    check(admitAiChannelProposal(stamp,{AiChannel::Motivation,1,{7,10}},{7,10},commit)==R::Stale);
    check(admitAiChannelProposal(stamp,{AiChannel::Group,1,{7,10}},{7,10},commit)==R::Stale);
    check(calls==3);
    std::cout<<"AI shared admission policies passed\n";
}
