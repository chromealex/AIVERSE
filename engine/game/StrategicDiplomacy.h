#pragma once
#include "engine/mechanics/AiTreatyPolicy.h"
#include "engine/data/Json.h"
#include <stdexcept>
#include <cmath>

namespace aiverse::strategic {
namespace dip = aiverse::lib::mechanics;

// Optional campaign-owned policy state; no independent clock or army owner.
struct CampaignDiplomacy {
    dip::DiplomacyState state;
    std::set<int64_t> autonomous;
    static constexpr int maxPlayers=16;

    static int64_t integer(const Json& value,int64_t lo,int64_t hi){
        if(!value.isNumber()||!(value.toDouble()>=double(lo)&&value.toDouble()<=double(hi))||
           std::floor(value.toDouble())!=value.toDouble())
            throw std::invalid_argument("Invalid strategic diplomacy integer");
        return value.integer();
    }
    static void keys(const Json& j,std::initializer_list<std::string_view> allowed){
        if(!j.isObject())throw std::invalid_argument("Invalid strategic diplomacy object");
        std::set<std::string> seen;
        for(const auto& [key,v]:j.members()){
            (void)v;
            if(std::find(allowed.begin(),allowed.end(),key)==allowed.end()||!seen.insert(key).second)
                throw std::invalid_argument("Unknown or duplicate strategic diplomacy field: "+key);
        }
    }
    static CampaignDiplomacy read(const Json& j,int players,int round){
        keys(j,{"schema","aiPlayers","lastRound","pairs"});
        if(players<2||players>maxPlayers||round<1||integer(j["schema"],1,1)!=1||
           !j["aiPlayers"].isArray()||j["aiPlayers"].size()>size_t(players)||
           !j["pairs"].isArray()||j["pairs"].size()>size_t(players*(players-1)/2))
            throw std::invalid_argument("Invalid strategic diplomacy scope");
        CampaignDiplomacy out;
        for(int p=1;p<=players;++p)out.state.factions.insert(p);
        for(const auto& p:j["aiPlayers"].items())
            if(!out.autonomous.insert(integer(p,1,players)).second)
                throw std::invalid_argument("Duplicate autonomous faction");
        const auto last=j.has("lastRound")?integer(j["lastRound"],0,round):0;
        if(last&&last!=round)throw std::invalid_argument("Diplomacy round differs from campaign");
        out.state.turn=uint32_t(last);out.state.initialized=last!=0;
        for(const auto& row:j["pairs"].items()){
            keys(row,{"a","b","relation","war","peace","nonAggression","truceUntil"});
            const auto a=integer(row["a"],1,players),b=integer(row["b"],1,players);
            if(a>=b)throw std::invalid_argument("Diplomacy pairs must be ordered");
            dip::PairState p;
            const auto relation=integer(row["relation"],-1000,1000);
            if(relation)p.modifiers.push_back({1,relation,0,0});
            for(const auto& [name,t]:std::initializer_list<std::pair<const char*,dip::Treaty>>{
                    {"war",dip::Treaty::War},{"peace",dip::Treaty::Peace},{"nonAggression",dip::Treaty::NonAggression}}){
                if(row.has(name))p.treaties.emplace(t,uint32_t(integer(row[name],0,last?last:round)));
            }
            p.truceUntil=uint32_t(row.has("truceUntil")?integer(row["truceUntil"],0,int64_t(round)+10):0);
            if((p.treaties.contains(dip::Treaty::War)&&(p.treaties.size()!=1||p.truceUntil))||
               (p.truceUntil&&!p.treaties.contains(dip::Treaty::Peace))||
               !out.state.pairs.emplace(std::pair{a,b},std::move(p)).second)
                throw std::invalid_argument("Invalid or duplicate diplomacy pair");
        }
        return out;
    }
    Json json()const{
        auto j=Json::object(),ai=Json::array(),pairs=Json::array();
        j.set("schema",Json::number(int64_t(1)));j.set("lastRound",Json::number(int64_t(state.turn)));
        for(auto p:autonomous)ai.push(Json::number(p));
        j.set("aiPlayers",std::move(ai));
        for(const auto& [key,p]:state.pairs){
            auto row=Json::object();row.set("a",Json::number(key.first));row.set("b",Json::number(key.second));
            int64_t relation=0;for(const auto& m:p.modifiers)relation+=m.value;
            row.set("relation",Json::number(relation));
            for(const auto& [t,signedRound]:p.treaties){
                const char* name=t==dip::Treaty::War?"war":t==dip::Treaty::Peace?"peace":"nonAggression";
                row.set(name,Json::number(int64_t(signedRound)));
            }
            if(p.truceUntil)row.set("truceUntil",Json::number(int64_t(p.truceUntil)));
            pairs.push(std::move(row));
        }
        j.set("pairs",std::move(pairs));return j;
    }
    bool protects(int a,int b,int round)const{
        if(a<=0||b<=0||a==b)return false;
        const auto it=state.pairs.find(dip::pairKey(a,b));
        if(it==state.pairs.end())return false;
        return it->second.treaties.contains(dip::Treaty::NonAggression)||
            (it->second.treaties.contains(dip::Treaty::Peace)&&uint32_t(round)<it->second.truceUntil);
    }
    // One ordinary policy step per campaign round, at most one treaty.
    bool advance(uint32_t round,const std::map<int64_t,dip::FactionFacts>& facts){
        using namespace aiverse::lib;
        const dip::DiplomacyConfig config;
        if(!ai_treaty_detail::validSnapshot(state,config,facts)||round<=state.turn)return false;
        const auto allowed=[&](const AiTreatyOffer& o){
            return autonomous.contains(o.from)&&autonomous.contains(o.to)&&
                (o.treaty==dip::Treaty::Peace||o.treaty==dip::Treaty::NonAggression);
        };
        std::optional<AiTreatyOffer> best;AiNegotiationChoice score{};
        for(auto a:autonomous)for(auto b:autonomous){
            if(a>=b||!facts.contains(a)||!facts.contains(b)||!facts.at(a).ai||!facts.at(b).ai)continue;
            const auto type=dip::atWar(state,a,b)?dip::Treaty::Peace:dip::Treaty::NonAggression;
            AiTreatyOffer offer{uint64_t(a)*32+uint64_t(b),a,b,type};
            auto quotes=quoteAiTreaties(state,config,facts,a,b,1,1,
                std::span<const AiTreatyOffer>(&offer,1),2,allowed);
            if(!quotes)continue;
            const auto choice=chooseNegotiation(quotes->parties,quotes->offers,2);
            if(choice.valid&&choice.offer&&(!best||choice.minimumSurplus>score.minimumSurplus||
                (choice.minimumSurplus==score.minimumSurplus&&choice.totalSurplus>score.totalSurplus))){
                best=offer;score=choice;
            }
        }
        std::optional<dip::DiploCommand> command;
        if(best)command=prepareAiTreatyCommand(state,config,facts,*best,*best,state.turn,state.turn,round,1,1,allowed);
        if(best&&!command)return false;
        auto next=state;
        const auto events=dip::stepDiplomacy(config,next,round,command?
            std::span<const dip::DiploCommand>(&*command,1):std::span<const dip::DiploCommand>{},facts,{});
        if(!events)return false;
        if(best){
            bool accepted=false,signedTreaty=false;
            for(const auto& event:*events)if(event.a==best->from&&event.b==best->to){
                accepted|=event.kind==dip::DiploEventKind::Accepted;
                signedTreaty|=event.kind==dip::DiploEventKind::Signed&&event.treaty==best->treaty;
            }
            if(!accepted||!signedTreaty)return false;
        }
        state=std::move(next);return true;
    }
};
} // namespace aiverse::strategic
