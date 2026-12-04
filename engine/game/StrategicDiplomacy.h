#pragma once
#include "engine/mechanics/AiTreatyPolicy.h"
#include "engine/data/Json.h"
#include "engine/game/StrategicTreatyEconomy.h"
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
    enum class RequestKind:uint8_t { Offer, Break, War, Deal, EndDeal };
    struct Request {
        int64_t from{},to{};
        RequestKind kind{};
        Treaty treaty{};
        uint32_t created{};
        bool accepted{};
        std::vector<TreatyPayment> items{};
        uint32_t duration{};
    };
    dip::DiplomacyState state;
    std::set<int64_t> autonomous;
    std::map<std::string,int64_t> tradeIncome;
    std::map<Pair,Request> pending;
    std::vector<dip::DiploEvent> lastEvents;
    std::map<Pair,TreatyContract> contracts;
    std::map<int64_t,int64_t> overlords; // directional metadata for canonical Vassal treaty
    std::vector<TreatyPaymentReceipt> paymentReceipts;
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
    static constexpr std::array<std::pair<const char*,Treaty>,7> treatyFields{{
        {"war",Treaty::War},{"peace",Treaty::Peace},{"nonAggression",Treaty::NonAggression},
        {"openBorders",Treaty::OpenBorders},{"tradePact",Treaty::TradePact},{"alliance",Treaty::Alliance},{"vassal",Treaty::Vassal}}};
    static const char* treatyName(Treaty t){
        for(const auto& [name,type]:treatyFields)if(type==t)return name;
        throw std::invalid_argument("Unsupported campaign treaty");
    }
    static Treaty treatyFrom(const Json& j){
        if(j.isString())for(const auto& [name,type]:treatyFields)if(j.str()==name)return type;
        throw std::invalid_argument("Unsupported campaign treaty");
    }
    static const char* requestName(RequestKind k){
        switch(k){case RequestKind::Offer:return "offer";case RequestKind::Break:return "break";case RequestKind::War:return "war";case RequestKind::Deal:return "deal";case RequestKind::EndDeal:return "endDeal";}
        throw std::invalid_argument("Invalid diplomacy request");
    }
    static RequestKind requestFrom(const Json& j){
        if(j.str()=="offer")return RequestKind::Offer;
        if(j.str()=="break")return RequestKind::Break;
        if(j.str()=="war")return RequestKind::War;
        if(j.str()=="deal")return RequestKind::Deal;
        if(j.str()=="endDeal")return RequestKind::EndDeal;
        throw std::invalid_argument("Invalid diplomacy request");
    }
    static std::vector<TreatyPayment> readItems(const Json& j,int64_t a,int64_t b){
        if(!j.isArray()||j.size()>32)throw std::invalid_argument("Invalid treaty payments");
        std::vector<TreatyPayment> result;
        for(const auto& row:j.items()){
            keys(row,{"giver","resource","amount","perRound"});
            TreatyPayment item{integer(row["giver"],1,maxPlayers),row.getStr("resource"),
                row.has("amount")?integer(row["amount"],0,1000000):0,
                row.has("perRound")?integer(row["perRound"],0,1000000):0};
            result.push_back(std::move(item));
        }
        if(!treatyPaymentsValid(result,a,b))throw std::invalid_argument("Invalid or duplicate treaty payment");
        std::sort(result.begin(),result.end(),[](const auto& x,const auto& y){
            return std::pair{x.giver,x.resource}<std::pair{y.giver,y.resource};
        });
        return result;
    }
    static Json itemsJson(const std::vector<TreatyPayment>& items){
        auto rows=Json::array();
        for(const auto& item:items){
            auto row=Json::object();row.set("giver",Json::number(item.giver));
            row.set("resource",Json::string(item.resource));row.set("amount",Json::number(item.amount));
            row.set("perRound",Json::number(item.perRound));rows.push(std::move(row));
        }
        return rows;
    }
    static bool isOffer(const Request& r){return r.kind==RequestKind::Offer||r.kind==RequestKind::Deal;}
    static bool termsValid(const Request& r){
        if(r.kind==RequestKind::Offer&&r.treaty==Treaty::Vassal)
            return r.duration==0&&treatyPaymentsValid(r.items,r.from,r.to)&&
                std::all_of(r.items.begin(),r.items.end(),[&](const auto& item){
                    return item.giver==r.to&&item.amount==0&&item.perRound>0;
                });
        if(r.kind==RequestKind::Deal){
            if(!treatyPaymentsValid(r.items,r.from,r.to))return false;
            const bool recurring=std::any_of(r.items.begin(),r.items.end(),[](const auto& item){return item.perRound>0;});
            return recurring?(r.duration>=1&&r.duration<=100):r.duration==0;
        }
        return r.items.empty()&&r.duration==0;
    }
    bool vassalAllowed(int64_t lord,int64_t subject)const{
        if(lord==subject||overlords.contains(lord)||overlords.contains(subject))return false;
        // Flat hierarchy by design: no chains, cycles or competing overlords.
        for(const auto& [v,o]:overlords){(void)v;if(o==subject)return false;}
        return true;
    }
    bool offerAllowed(const Request& r,const std::set<Pair>& routes)const{
        if(!termsValid(r))return false;
        const auto key=dip::pairKey(r.from,r.to);
        if(r.kind==RequestKind::Deal)
            return !has(r.from,r.to,Treaty::War)&&!contracts.contains(key);
        if(r.treaty==Treaty::Vassal)
            return !has(r.from,r.to,Treaty::War)&&!has(r.from,r.to,Treaty::Vassal)&&
                !contracts.contains(key)&&vassalAllowed(r.from,r.to);
        return canOffer(r.from,r.to,r.treaty,routes);
    }
    bool validResources(const std::vector<std::string>& resources)const{
        for(const auto& [key,r]:pending){(void)key;if(!treatyResourcesValid(r.items,resources))return false;}
        for(const auto& [key,c]:contracts){(void)key;if(!treatyResourcesValid(c.items,resources))return false;}
        return true;
    }
    static bool active(const Facts& facts,int64_t p){
        auto it=facts.find(p);
        return it!=facts.end()&&(it->second.territory>0||it->second.military>0);
    }
    static CampaignDiplomacy read(const Json& j,int players,int round){
        keys(j,{"schema","aiPlayers","lastRound","pairs","tradeIncome","pending","lastEvents","contracts","overlords","paymentReceipts"});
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
            keys(row,{"a","b","relation","modifiers","war","peace","nonAggression","openBorders","tradePact","alliance","vassal","truceUntil"});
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
                keys(row,{"from","to","kind","treaty","created","accepted","items","duration"});
                if(row["accepted"].type()!=Json::Type::Bool)throw std::invalid_argument("Invalid consent flag");
                Request r{integer(row["from"],1,players),integer(row["to"],1,players),
                    requestFrom(row["kind"]),treatyFrom(row["treaty"]),
                    uint32_t(integer(row["created"],1,round)),row.getBool("accepted")};
                if(row.has("items"))r.items=readItems(row["items"],r.from,r.to);
                if(row.has("duration"))r.duration=uint32_t(integer(row["duration"],0,100));
                const bool noTreaty=r.kind==RequestKind::War||r.kind==RequestKind::Deal||r.kind==RequestKind::EndDeal;
                if(r.from==r.to||noTreaty!=(r.treaty==Treaty::War)||!termsValid(r)||
                   (!isOffer(r)&&r.accepted)||uint32_t(round)-r.created>requestLifetime||
                   !out.pending.emplace(dip::pairKey(r.from,r.to),r).second)
                    throw std::invalid_argument("Invalid saved diplomacy request");
            }
        }
        if(j.has("overlords")){
            if(!j["overlords"].isArray()||j["overlords"].size()>size_t(players))throw std::invalid_argument("Invalid overlords");
            for(const auto& row:j["overlords"].items()){
                keys(row,{"subject","lord"});
                const auto subject=integer(row["subject"],1,players),lord=integer(row["lord"],1,players);
                if(!out.vassalAllowed(lord,subject)||!out.has(lord,subject,Treaty::Vassal))
                    throw std::invalid_argument("Invalid vassal direction");
                out.overlords.emplace(subject,lord);
            }
        }
        if(j.has("contracts")){
            if(!j["contracts"].isArray()||j["contracts"].size()>size_t(players*(players-1)/2))
                throw std::invalid_argument("Invalid treaty contract count");
            for(const auto& row:j["contracts"].items()){
                keys(row,{"from","to","remaining","tribute","items"});
                if(row["tribute"].type()!=Json::Type::Bool)throw std::invalid_argument("Invalid tribute flag");
                TreatyContract c;
                c.from=integer(row["from"],1,players);c.to=integer(row["to"],1,players);
                c.remaining=uint32_t(integer(row["remaining"],0,99));c.tribute=row.getBool("tribute");
                c.items=readItems(row["items"],c.from,c.to);
                if(c.from==c.to||out.has(c.from,c.to,Treaty::War)||
                    !std::all_of(c.items.begin(),c.items.end(),[&](const auto& x){
                        return !x.amount&&x.perRound>0&&(!c.tribute||x.giver==c.to);
                    })||
                    (c.tribute?(c.remaining!=0||!out.overlords.contains(c.to)||out.overlords.at(c.to)!=c.from):
                        (!c.remaining||out.has(c.from,c.to,Treaty::Vassal)))||
                    !out.contracts.emplace(dip::pairKey(c.from,c.to),c).second)
                    throw std::invalid_argument("Invalid saved treaty contract");
            }
        }
        for(const auto& [key,p]:out.state.pairs)if(p.treaties.contains(Treaty::Vassal)){
            const auto c=out.contracts.find(key);
            if(c==out.contracts.end()||!c->second.tribute)throw std::invalid_argument("Vassal treaty lacks directional tribute");
        }
        if(j.has("paymentReceipts")){
            if(!j["paymentReceipts"].isArray()||j["paymentReceipts"].size()>121)throw std::invalid_argument("Invalid payment receipts");
            for(const auto& row:j["paymentReceipts"].items()){
                keys(row,{"from","to","tribute","paid","remaining"});
                if(row["tribute"].type()!=Json::Type::Bool||row["paid"].type()!=Json::Type::Bool)
                    throw std::invalid_argument("Invalid payment receipt");
                TreatyPaymentReceipt r{integer(row["from"],1,players),integer(row["to"],1,players),
                    row.getBool("tribute"),row.getBool("paid"),uint32_t(integer(row["remaining"],0,99))};
                if(r.from==r.to||(r.tribute&&r.remaining))throw std::invalid_argument("Invalid payment parties");
                out.paymentReceipts.push_back(r);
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
            if(!r.items.empty())row.set("items",itemsJson(r.items));
            if(r.duration)row.set("duration",Json::number(int64_t(r.duration)));
            requests.push(std::move(row));
        }
        j.set("pending",std::move(requests));
        auto obligations=Json::array();
        for(const auto& [key,c]:contracts){
            (void)key;auto row=Json::object();row.set("from",Json::number(c.from));row.set("to",Json::number(c.to));
            row.set("remaining",Json::number(int64_t(c.remaining)));row.set("tribute",Json::fromBool(c.tribute));
            row.set("items",itemsJson(c.items));obligations.push(std::move(row));
        }
        j.set("contracts",std::move(obligations));
        auto hierarchy=Json::array();
        for(const auto& [subject,lord]:overlords){
            auto row=Json::object();row.set("subject",Json::number(subject));row.set("lord",Json::number(lord));
            hierarchy.push(std::move(row));
        }
        j.set("overlords",std::move(hierarchy));
        auto receipts=Json::array();
        for(const auto& r:paymentReceipts){
            auto row=Json::object();row.set("from",Json::number(r.from));row.set("to",Json::number(r.to));
            row.set("tribute",Json::fromBool(r.tribute));row.set("paid",Json::fromBool(r.paid));
            row.set("remaining",Json::number(int64_t(r.remaining)));receipts.push(std::move(row));
        }
        j.set("paymentReceipts",std::move(receipts));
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
            has(a,b,Treaty::TradePact)||has(a,b,Treaty::Alliance)||has(a,b,Treaty::Vassal)||
            (has(a,b,Treaty::Peace)&&uint32_t(round)<it->second.truceUntil);
    }
    bool passage(int a,int b)const{
        return a==b||(a>0&&b>0&&!has(a,b,Treaty::War)&&
            (has(a,b,Treaty::OpenBorders)||has(a,b,Treaty::Alliance)||has(a,b,Treaty::Vassal)));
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
    bool request(int player,const Json& j,uint32_t round,const Facts& facts,const std::set<Pair>& routes,const std::vector<std::string>& resources,const TreatyWallet& money){
        keys(j,{"action","other","treaty","items","duration"});
        const auto other=integer(j["other"],1,maxPlayers);
        if(player==other||!state.factions.contains(other)||!active(facts,player)||!active(facts,other))return false;
        const auto action=j.getStr("action");
        const auto key=dip::pairKey(player,other);
        auto it=pending.find(key);
        if(action=="accept"||action=="reject"||action=="cancel"){
            if(j.has("treaty")||j.has("items")||j.has("duration")||it==pending.end())return false;
            auto& r=it->second;
            if(action=="cancel"){
                if(r.from!=player||r.accepted)return false;
                pending.erase(it);return true;
            }
            if(!isOffer(r)||r.to!=player||r.accepted)return false;
            if(action=="reject"){pending.erase(it);return true;}
            if(!offerAllowed(r,routes))return false;
            r.accepted=true;return true;
        }
        if(it!=pending.end())return false;
        Request r{player,other,requestFrom(j["action"]),Treaty::War,round,false};
        if(r.kind==RequestKind::War||r.kind==RequestKind::EndDeal||r.kind==RequestKind::Deal){
            if(j.has("treaty"))return false;
        }else r.treaty=treatyFrom(j["treaty"]);
        if(j.has("items"))r.items=readItems(j["items"],r.from,r.to);
        if(j.has("duration"))r.duration=uint32_t(integer(j["duration"],0,100));
        if(!termsValid(r)||!treatyResourcesValid(r.items,resources))return false;
        if(r.kind==RequestKind::War){if(!canWar(player,other,round))return false;}
        else if(r.kind==RequestKind::EndDeal){
            if(!contracts.contains(key)||contracts.at(key).tribute)return false;
        }else if(r.kind==RequestKind::Break){if(!canBreak(player,other,r.treaty,round))return false;}
        else if(!offerAllowed(r,routes))return false;
        if(!r.items.empty()){
            // A proposal cannot pledge unfunded assets of either side; live
            // balances will also be checked at the actual signing boundary.
            auto preview=money;
            if(!settleTreatyPayments(preview,resources,r.from,r.to,r.items,true))return false;
        }
        pending.emplace(key,std::move(r));return true;
    }
    // Exactly one shared policy step per round, including no-op rounds.
    // Ready manual requests precede AI negotiation; unaccepted human offers
    // do not block other pairs. Oldest request, then stable faction IDs.
    bool advance(uint32_t round,const Facts& facts,const std::set<Pair>& routes,const std::vector<std::string>& resources,TreatyWallet& money){
        using namespace aiverse::lib;
        const dip::DiplomacyConfig config;
        if(round>UINT32_MAX-50||!ai_treaty_detail::validSnapshot(state,config,facts)||round<=state.turn)return false;
        auto work=pending;
        auto balances=money;
        auto obligations=contracts;
        auto hierarchy=overlords;
        std::vector<TreatyPaymentReceipt> receipts;
        // Existing installments are due at the opening of the round, before
        // new negotiations. Default cancels ordinary deals; tribute remains
        // owed in future rounds until the canonical treaty is dissolved.
        for(auto it=obligations.begin();it!=obligations.end();){
            auto& c=it->second;
            if(!active(facts,c.from)||!active(facts,c.to)||has(c.from,c.to,Treaty::War)){
                if(c.tribute){++it;continue;} // reconcile canonical treaty below
                it=obligations.erase(it);continue;
            }
            const bool paid=settleTreatyPayments(balances,resources,c.from,c.to,c.items,false);
            if(!c.tribute&&paid)--c.remaining;
            if(!c.tribute&&!paid)c.remaining=0;
            receipts.push_back({c.from,c.to,c.tribute,paid,c.remaining});
            if(!c.tribute&&!c.remaining)it=obligations.erase(it);else ++it;
        }
        std::optional<Request> economicSigning;
        std::optional<TreatyWallet> signedBalances;
        std::erase_if(work,[&](const auto& entry){
            const auto& r=entry.second;
            return round-r.created>requestLifetime||!active(facts,r.from)||!active(facts,r.to);
        });
        auto chosen=work.end();
        for(auto it=work.begin();it!=work.end();++it){
            const auto& r=it->second;
            if(isOffer(r)&&!r.accepted&&!facts.at(r.to).ai)continue;
            if(chosen==work.end()||std::pair{r.created,it->first}<std::pair{chosen->second.created,chosen->first})chosen=it;
        }
        std::optional<dip::DiploCommand> command;
        std::vector<dip::DiploEvent> preEvents;
        if(chosen!=work.end()){
            const auto r=chosen->second;
            dip::DiploCommand cmd;cmd.a=r.from;cmd.b=r.to;cmd.treaty=r.treaty;
            bool allowed=false;
            if(isOffer(r)){
                cmd.kind=dip::DiploCommand::Propose;cmd.deal.from=r.from;cmd.deal.to=r.to;
                if(r.kind==RequestKind::Offer)cmd.deal.treaties={r.treaty};
                cmd.forceAccept=r.accepted; // only an explicit recipient's recorded consent
                allowed=offerAllowed(r,routes)&&
                    (r.kind==RequestKind::Deal||dip::relation(state,config,r.from,r.to)>=config.rules.at(r.treaty).minRelation);
                if(allowed&&!r.items.empty()){
                    auto preview=balances;
                    allowed=treatyResourcesValid(r.items,resources)&&
                        settleTreatyPayments(preview,resources,r.from,r.to,r.items,true);
                    if(allowed){
                        for(const auto& item:r.items){
                            const auto index=std::find(resources.begin(),resources.end(),item.resource)-resources.begin();
                            cmd.deal.items.push_back({item.giver,int64_t(index)+1,item.amount,item.perRound});
                        }
                        // A vassal contract is indefinite; the policy's existing
                        // ten-round utility horizon values its recurring terms.
                        // For fixed-term deals use the exact finite horizon.
                        if(r.kind==RequestKind::Deal){
                            const auto utility=dip::dealUtility(state,config,cmd.deal,facts,{},r.duration);
                            if(!r.accepted&&utility<0)allowed=false;
                            // The shared policy's default horizon is ten. Pass
                            // a one-shot equivalent valuation, never settlement.
                            for(auto& item:cmd.deal.items){item.amount+=item.perTurn*r.duration;item.perTurn=0;}
                        }
                        if(allowed){economicSigning=r;signedBalances=std::move(preview);}
                    }
                }
            }else if(r.kind==RequestKind::EndDeal){
                // Cancellation takes effect after opening installments. No
                // fictitious treaty event; report actual contract termination.
                const auto key=dip::pairKey(r.from,r.to);
                const auto existing=obligations.find(key);
                if(existing!=obligations.end()&&!existing->second.tribute)obligations.erase(existing);
                // Contract list is the authoritative cancellation result.
            }else if(r.kind==RequestKind::Break){
                cmd.kind=dip::DiploCommand::Break;allowed=canBreak(r.from,r.to,r.treaty,round);
            }else{
                cmd.kind=dip::DiploCommand::DeclareWar;allowed=canWar(r.from,r.to,round);
            }
            if(allowed)command=std::move(cmd);
            else if(r.kind!=RequestKind::EndDeal)preEvents.push_back({dip::DiploEventKind::Rejected,r.from,r.to,r.treaty,0});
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
        if(economicSigning){
            const auto& r=*economicSigning;
            const bool accepted=std::any_of(events->begin(),events->end(),[&](const auto& e){
                return e.kind==dip::DiploEventKind::Accepted&&e.a==r.from&&e.b==r.to;
            });
            if(accepted){
                balances=std::move(*signedBalances);
                const bool tribute=r.kind==RequestKind::Offer&&r.treaty==Treaty::Vassal;
                const auto key=dip::pairKey(r.from,r.to);
                TreatyContract c{r.from,r.to,tribute?0u:(r.duration?r.duration-1:0),tribute,{}};
                for(auto item:r.items)if(item.perRound){item.amount=0;c.items.push_back(std::move(item));}
                if(tribute){
                    if(!next.pairs.at(key).treaties.contains(Treaty::Vassal)||!hierarchy.emplace(r.to,r.from).second)return false;
                }
                if(tribute||c.remaining)if(!obligations.emplace(key,c).second)return false;
                receipts.push_back({r.from,r.to,tribute,true,c.remaining});
            }else receipts.push_back({r.from,r.to,r.treaty==Treaty::Vassal,false,0});
        }
        // Canonical war/break removes contractual obligations and directional
        // metadata. No extra relationship mutation or second diplomacy tick.
        std::erase_if(hierarchy,[&](const auto& entry){
            auto it=next.pairs.find(dip::pairKey(entry.first,entry.second));
            return it==next.pairs.end()||!it->second.treaties.contains(Treaty::Vassal);
        });
        std::erase_if(obligations,[&](const auto& entry){
            const auto& c=entry.second;const auto pair=next.pairs.find(entry.first);
            return dip::atWar(next,c.from,c.to)||(c.tribute&&
                (pair==next.pairs.end()||!pair->second.treaties.contains(Treaty::Vassal)));
        });
        preEvents.insert(preEvents.end(),events->begin(),events->end());
        // Shared policy may use a negative sentinel for an inadmissible deal.
        // Serialize a bounded receipt; no sentinel enters JSON numbers.
        for(auto& e:preEvents)e.value=std::clamp<int64_t>(e.value,-1000000000,1000000000);
        state=std::move(next);pending=std::move(work);lastEvents=std::move(preEvents);
        contracts=std::move(obligations);overlords=std::move(hierarchy);paymentReceipts=std::move(receipts);
        money=std::move(balances);return true;
    }
};
} // namespace aiverse::strategic
