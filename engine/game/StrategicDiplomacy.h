#pragma once
#include "engine/mechanics/AiTreatyPolicy.h"
#include "engine/data/Json.h"
#include <stdexcept>
#include <cmath>
#include <array>
#include <initializer_list>
#include <string_view>

namespace aiverse::strategic {
namespace dip = aiverse::lib::mechanics;

// Canonical campaign-owned diplomacy. Requests are intent records, not another
// relationship store. At most one ready diplomatic command per round; older
// explicit requests take priority over autonomous negotiation.
struct CampaignDiplomacy {
    using Pair=std::pair<int64_t,int64_t>;
    using Facts=std::map<int64_t,dip::FactionFacts>;
    using Treaty=dip::Treaty;
    enum class RequestKind:uint8_t { Offer, Break, War };
    struct Request {
        int64_t from{},to{};
        RequestKind kind{};
        Treaty treaty{};
        uint32_t created{};
        bool accepted{};
    };
    dip::DiplomacyState state;
    std::set<int64_t> autonomous;
    std::map<std::string,int64_t> tradeIncome;
    std::map<Pair,Request> pending;
    std::vector<dip::DiploEvent> lastEvents;
    static constexpr int maxPlayers=16;
    static constexpr uint32_t requestLifetime=10;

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
    static constexpr std::array<std::pair<const char*,Treaty>,6> treatyFields{{
        {"war",Treaty::War},{"peace",Treaty::Peace},{"nonAggression",Treaty::NonAggression},
        {"openBorders",Treaty::OpenBorders},{"tradePact",Treaty::TradePact},{"alliance",Treaty::Alliance}}};
    static const char* treatyName(Treaty t){
        for(const auto& [name,type]:treatyFields)if(type==t)return name;
        throw std::invalid_argument("Unsupported campaign treaty");
    }
    static Treaty treatyFrom(const Json& j){
        if(j.isString())for(const auto& [name,type]:treatyFields)if(j.str()==name)return type;
        throw std::invalid_argument("Unsupported campaign treaty");
    }
    static const char* requestName(RequestKind k){
        switch(k){case RequestKind::Offer:return "offer";case RequestKind::Break:return "break";case RequestKind::War:return "war";}
        throw std::invalid_argument("Invalid diplomacy request");
    }
    static RequestKind requestFrom(const Json& j){
        if(j.str()=="offer")return RequestKind::Offer;
        if(j.str()=="break")return RequestKind::Break;
        if(j.str()=="war")return RequestKind::War;
        throw std::invalid_argument("Invalid diplomacy request");
    }
    static bool active(const Facts& facts,int64_t p){
        auto it=facts.find(p);
        return it!=facts.end()&&(it->second.territory>0||it->second.military>0);
    }
    static CampaignDiplomacy read(const Json& j,int players,int round){
        keys(j,{"schema","aiPlayers","lastRound","pairs","tradeIncome","pending","lastEvents"});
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
        if(j.has("tradeIncome")){
            if(!j["tradeIncome"].isObject()||j["tradeIncome"].size()>16)
                throw std::invalid_argument("Invalid trade income definition");
            for(const auto& [id,amount]:j["tradeIncome"].members())
                if(id.empty()||id.size()>64||!out.tradeIncome.emplace(id,integer(amount,1,1000000)).second)
                    throw std::invalid_argument("Invalid trade income resource");
        }
        for(const auto& row:j["pairs"].items()){
            keys(row,{"a","b","relation","modifiers","war","peace","nonAggression","openBorders","tradePact","alliance","truceUntil"});
            const auto a=integer(row["a"],1,players),b=integer(row["b"],1,players);
            if(a>=b)throw std::invalid_argument("Diplomacy pairs must be ordered");
            dip::PairState p;
            if(row.has("relation")&&row.has("modifiers"))
                throw std::invalid_argument("Use initial relation or exact saved modifiers, not both");
            if(row.has("relation")){
                const auto relation=integer(row["relation"],-1000,1000);
                if(relation)p.modifiers.push_back({1,relation,0,0});
            }else if(row.has("modifiers")){
                if(!row["modifiers"].isArray()||row["modifiers"].size()>112)
                    throw std::invalid_argument("Invalid diplomacy modifier count");
                std::set<int64_t> modifierKeys;
                for(const auto& m:row["modifiers"].items()){
                    keys(m,{"key","value","expires","decay"});
                    dip::Modifier value{integer(m["key"],1,1000000),integer(m["value"],-1000000,1000000),
                        uint32_t(integer(m["expires"],0,UINT32_MAX)),integer(m["decay"],0,1000000)};
                    if(!modifierKeys.insert(value.key).second||(last&&value.expires&&value.expires<=last))
                        throw std::invalid_argument("Invalid or expired saved diplomacy modifier");
                    p.modifiers.push_back(value);
                }
            }
            for(const auto& [name,t]:treatyFields)
                if(row.has(name))p.treaties.emplace(t,uint32_t(integer(row[name],0,last?last:round)));
            p.truceUntil=uint32_t(row.has("truceUntil")?integer(row["truceUntil"],0,int64_t(round)+10):0);
            if((p.treaties.contains(Treaty::War)&&(p.treaties.size()!=1||p.truceUntil))||
               (p.truceUntil&&!p.treaties.contains(Treaty::Peace))||
               (p.treaties.contains(Treaty::TradePact)&&out.tradeIncome.empty())||
               !out.state.pairs.emplace(Pair{a,b},std::move(p)).second)
                throw std::invalid_argument("Invalid or duplicate diplomacy pair");
        }
        if(j.has("pending")){
            if(!j["pending"].isArray()||j["pending"].size()>size_t(players*(players-1)/2))
                throw std::invalid_argument("Invalid diplomacy request count");
            for(const auto& row:j["pending"].items()){
                keys(row,{"from","to","kind","treaty","created","accepted"});
                if(row["accepted"].type()!=Json::Type::Bool)throw std::invalid_argument("Invalid consent flag");
                Request r{integer(row["from"],1,players),integer(row["to"],1,players),
                    requestFrom(row["kind"]),treatyFrom(row["treaty"]),
                    uint32_t(integer(row["created"],1,round)),row.getBool("accepted")};
                if(r.from==r.to||(r.kind==RequestKind::War)!=(r.treaty==Treaty::War)||
                   (r.kind!=RequestKind::Offer&&r.accepted)||uint32_t(round)-r.created>requestLifetime||
                   !out.pending.emplace(dip::pairKey(r.from,r.to),r).second)
                    throw std::invalid_argument("Invalid saved diplomacy request");
            }
        }
        if(j.has("lastEvents")){
            if(!j["lastEvents"].isArray()||j["lastEvents"].size()>256)
                throw std::invalid_argument("Invalid diplomacy event count");
            for(const auto& row:j["lastEvents"].items()){
                keys(row,{"kind","a","b","treaty","value"});
                dip::DiploEvent e{static_cast<dip::DiploEventKind>(integer(row["kind"],0,5)),
                    integer(row["a"],1,players),integer(row["b"],1,players),treatyFrom(row["treaty"]),
                    integer(row["value"],-1000000000,1000000000)};
                if(e.a==e.b)throw std::invalid_argument("Invalid diplomacy event parties");
                out.lastEvents.push_back(e);
            }
        }
        return out;
    }
    Json json()const{
        auto j=Json::object(),ai=Json::array(),pairs=Json::array();
        j.set("schema",Json::number(int64_t(1)));j.set("lastRound",Json::number(int64_t(state.turn)));
        for(auto p:autonomous)ai.push(Json::number(p));
        j.set("aiPlayers",std::move(ai));
        auto trade=Json::object();for(const auto& [res,amount]:tradeIncome)trade.set(res,Json::number(amount));
        j.set("tradeIncome",std::move(trade));
        for(const auto& [key,p]:state.pairs){
            auto row=Json::object();row.set("a",Json::number(key.first));row.set("b",Json::number(key.second));
            auto modifiers=Json::array();
            for(const auto& m:p.modifiers){
                auto v=Json::object();v.set("key",Json::number(m.key));v.set("value",Json::number(m.value));
                v.set("expires",Json::number(int64_t(m.expires)));v.set("decay",Json::number(m.decayPerTurn));
                modifiers.push(std::move(v));
            }
            row.set("modifiers",std::move(modifiers));
            for(const auto& [t,signedRound]:p.treaties)row.set(treatyName(t),Json::number(int64_t(signedRound)));
            if(p.truceUntil)row.set("truceUntil",Json::number(int64_t(p.truceUntil)));
            pairs.push(std::move(row));
        }
        j.set("pairs",std::move(pairs));
        auto requests=Json::array();
        for(const auto& [key,r]:pending){
            (void)key;auto row=Json::object();row.set("from",Json::number(r.from));row.set("to",Json::number(r.to));
            row.set("kind",Json::string(requestName(r.kind)));row.set("treaty",Json::string(treatyName(r.treaty)));
            row.set("created",Json::number(int64_t(r.created)));row.set("accepted",Json::fromBool(r.accepted));
            requests.push(std::move(row));
        }
        j.set("pending",std::move(requests));
        auto events=Json::array();
        for(const auto& e:lastEvents){
            auto row=Json::object();row.set("kind",Json::number(int64_t(e.kind)));row.set("a",Json::number(e.a));
            row.set("b",Json::number(e.b));row.set("treaty",Json::string(treatyName(e.treaty)));
            row.set("value",Json::number(e.value));events.push(std::move(row));
        }
        j.set("lastEvents",std::move(events));return j;
    }
    bool has(int64_t a,int64_t b,Treaty t)const{
        auto it=state.pairs.find(dip::pairKey(a,b));
        return it!=state.pairs.end()&&it->second.treaties.contains(t);
    }
    bool protects(int a,int b,int round)const{
        if(a<=0||b<=0||a==b||has(a,b,Treaty::War))return false;
        const auto it=state.pairs.find(dip::pairKey(a,b));
        if(it==state.pairs.end())return false;
        return has(a,b,Treaty::NonAggression)||has(a,b,Treaty::OpenBorders)||
            has(a,b,Treaty::TradePact)||has(a,b,Treaty::Alliance)||
            (has(a,b,Treaty::Peace)&&uint32_t(round)<it->second.truceUntil);
    }
    bool passage(int a,int b)const{
        return a==b||(a>0&&b>0&&!has(a,b,Treaty::War)&&
            (has(a,b,Treaty::OpenBorders)||has(a,b,Treaty::Alliance)));
    }
    bool canOffer(int64_t a,int64_t b,Treaty t,const std::set<Pair>& routes)const{
        return lib::ai_treaty_detail::symmetricTreaty(t)&&!has(a,b,t)&&
            (t==Treaty::Peace)==has(a,b,Treaty::War)&&
            (t!=Treaty::TradePact||(!tradeIncome.empty()&&routes.contains(dip::pairKey(a,b))));
    }
    bool canBreak(int64_t a,int64_t b,Treaty t,uint32_t round)const{
        const dip::DiplomacyConfig config;
        const auto it=state.pairs.find(dip::pairKey(a,b));
        if(t==Treaty::War||it==state.pairs.end()||!it->second.treaties.contains(t))return false;
        if(t==Treaty::Peace&&round<it->second.truceUntil)return false;
        return uint64_t(round)>=uint64_t(it->second.treaties.at(t))+config.rules.at(t).minTurns;
    }
    bool canWar(int64_t a,int64_t b,uint32_t round)const{
        if(has(a,b,Treaty::War))return false;
        const auto it=state.pairs.find(dip::pairKey(a,b));
        if(it==state.pairs.end())return true;
        if(round<it->second.truceUntil)return false;
        for(const auto& [t,signedRound]:it->second.treaties){
            (void)signedRound;if(!canBreak(a,b,t,round))return false;
        }
        return true;
    }
    // Called only for the current authorized campaign seat. An offer is not
    // consent from its recipient. Accept/reject are explicit recipient acts.
    bool request(int player,const Json& j,uint32_t round,const Facts& facts,const std::set<Pair>& routes){
        keys(j,{"action","other","treaty"});
        const auto other=integer(j["other"],1,maxPlayers);
        if(player==other||!state.factions.contains(other)||!active(facts,player)||!active(facts,other))return false;
        const auto action=j.getStr("action");
        const auto key=dip::pairKey(player,other);
        auto it=pending.find(key);
        if(action=="accept"||action=="reject"||action=="cancel"){
            if(j.has("treaty")||it==pending.end())return false;
            auto& r=it->second;
            if(action=="cancel"){
                if(r.from!=player||r.accepted)return false;
                pending.erase(it);return true;
            }
            if(r.kind!=RequestKind::Offer||r.to!=player||r.accepted)return false;
            if(action=="reject"){pending.erase(it);return true;}
            if(!canOffer(r.from,r.to,r.treaty,routes))return false;
            r.accepted=true;return true;
        }
        if(it!=pending.end())return false;
        Request r{player,other,requestFrom(j["action"]),Treaty::War,round,false};
        if(r.kind==RequestKind::War){
            if(j.has("treaty")||!canWar(player,other,round))return false;
        }else{
            r.treaty=treatyFrom(j["treaty"]);
            if(r.kind==RequestKind::Offer?!canOffer(player,other,r.treaty,routes):
                !canBreak(player,other,r.treaty,round))return false;
        }
        pending.emplace(key,r);return true;
    }
    // Exactly one shared policy step per round, including no-op rounds.
    // Ready manual requests precede AI negotiation; unaccepted human offers
    // do not block other pairs. Oldest request, then stable faction IDs.
    bool advance(uint32_t round,const Facts& facts,const std::set<Pair>& routes){
        using namespace aiverse::lib;
        const dip::DiplomacyConfig config;
        if(round>UINT32_MAX-50||!ai_treaty_detail::validSnapshot(state,config,facts)||round<=state.turn)return false;
        auto work=pending;
        std::erase_if(work,[&](const auto& entry){
            const auto& r=entry.second;
            return round-r.created>requestLifetime||!active(facts,r.from)||!active(facts,r.to);
        });
        auto chosen=work.end();
        for(auto it=work.begin();it!=work.end();++it){
            const auto& r=it->second;
            if(r.kind==RequestKind::Offer&&!r.accepted&&!facts.at(r.to).ai)continue;
            if(chosen==work.end()||std::pair{r.created,it->first}<std::pair{chosen->second.created,chosen->first})chosen=it;
        }
        std::optional<dip::DiploCommand> command;
        std::vector<dip::DiploEvent> preEvents;
        if(chosen!=work.end()){
            const auto r=chosen->second;
            dip::DiploCommand cmd;cmd.a=r.from;cmd.b=r.to;cmd.treaty=r.treaty;
            bool allowed=false;
            if(r.kind==RequestKind::Offer){
                cmd.kind=dip::DiploCommand::Propose;cmd.deal={r.from,r.to,{}, {r.treaty},false};
                cmd.forceAccept=r.accepted; // only an explicit recipient's recorded consent
                allowed=canOffer(r.from,r.to,r.treaty,routes)&&
                    dip::relation(state,config,r.from,r.to)>=config.rules.at(r.treaty).minRelation;
            }else if(r.kind==RequestKind::Break){
                cmd.kind=dip::DiploCommand::Break;allowed=canBreak(r.from,r.to,r.treaty,round);
            }else{
                cmd.kind=dip::DiploCommand::DeclareWar;allowed=canWar(r.from,r.to,round);
            }
            if(allowed)command=std::move(cmd);
            else preEvents.push_back({dip::DiploEventKind::Rejected,r.from,r.to,r.treaty,0});
            work.erase(chosen);
        }else{
            const auto allowed=[&](const AiTreatyOffer& o){
                return autonomous.contains(o.from)&&autonomous.contains(o.to)&&
                    canOffer(o.from,o.to,o.treaty,routes)&&!work.contains(dip::pairKey(o.from,o.to));
            };
            std::optional<AiTreatyOffer> best;AiNegotiationChoice score{};
            for(auto a:autonomous)for(auto b:autonomous){
                if(a>=b||!facts.contains(a)||!facts.contains(b)||!facts.at(a).ai||!facts.at(b).ai)continue;
                std::vector<AiTreatyOffer> offers;
                for(const auto& [name,type]:treatyFields){
                    (void)name;
                    if(type!=Treaty::War&&canOffer(a,b,type,routes))
                        offers.push_back({(uint64_t(a)*32+uint64_t(b))*8+uint64_t(type),a,b,type});
                }
                auto quotes=quoteAiTreaties(state,config,facts,a,b,1,1,offers,12,allowed);
                if(!quotes)continue;
                const auto choice=chooseNegotiation(quotes->parties,quotes->offers,12);
                if(choice.valid&&choice.offer&&(!best||choice.minimumSurplus>score.minimumSurplus||
                    (choice.minimumSurplus==score.minimumSurplus&&choice.totalSurplus>score.totalSurplus))){
                    const auto found=std::find_if(offers.begin(),offers.end(),[&](const auto& o){return o.id==choice.offer;});
                    if(found==offers.end())return false;
                    best=*found;score=choice;
                }
            }
            if(best)command=prepareAiTreatyCommand(state,config,facts,*best,*best,state.turn,state.turn,round,1,1,allowed);
            if(best&&!command)return false;
        }
        auto next=state;
        const auto events=dip::stepDiplomacy(config,next,round,command?
            std::span<const dip::DiploCommand>(&*command,1):std::span<const dip::DiploCommand>{},facts,{});
        if(!events||!ai_treaty_detail::validSnapshot(next,config,facts))return false;
        for(const auto& [key,p]:next.pairs){
            (void)key;
            if(p.modifiers.size()>112||(p.treaties.contains(Treaty::War)&&(p.treaties.size()!=1||p.truceUntil)))return false;
        }
        preEvents.insert(preEvents.end(),events->begin(),events->end());
        // Shared policy may use a negative sentinel for an inadmissible deal.
        // Serialize a bounded receipt; no sentinel enters JSON numbers.
        for(auto& e:preEvents)e.value=std::clamp<int64_t>(e.value,-1000000000,1000000000);
        state=std::move(next);pending=std::move(work);lastEvents=std::move(preEvents);return true;
    }
};
} // namespace aiverse::strategic
