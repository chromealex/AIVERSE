#include <aiverselib/BehaviorPerception.h>
#include <aiverselib/BehaviorSmartObjects.h>
#include <array>
#include <cstdlib>
#include <iostream>

using namespace aiverse::lib;
static void check(bool ok){if(!ok)std::abort();}
int main(){
    systems::PerceptionMemory memory;
    const systems::MemoryConfig config{8,5};
    check(systems::observe(memory,config,{1,0,0,0,10,9}));
    check(systems::observe(memory,config,{2,0,0,0,20,10}));
    check(systems::observe(memory,config,{3,0,0,0,30,10}));
    check(systems::observe(memory,config,{4,0,0,0,40,5}));
    std::vector<std::int64_t> authorized,measured;
    const auto authorize=[&](const systems::Observation& o){
        authorized.push_back(o.entity);return o.entity==2;
    };
    const auto measure=[&](const systems::Observation& o)->std::optional<AiQueryCandidate>{
        measured.push_back(o.entity);
        return AiQueryCandidate{static_cast<std::uint64_t>(o.entity),1,0,0,static_cast<std::int32_t>(o.threat),true};
    };
    auto live=sampleCurrentAiPerception(memory,config,10,4,authorize,measure);
    check(live.status==AiQueryStatus::Complete && live.candidates.size()==1 && live.candidates[0].id==2);
    check(authorized==std::vector<std::int64_t>{2,3} && measured==std::vector<std::int64_t>{2});
    const auto remembered=sampleAiPerception(memory,config,10,4,measure);
    check(remembered.status==AiQueryStatus::Complete && remembered.candidates.size()==3);
    check(rankEnvironment(remembered.candidates,{},4,1).ranked[0].id==3);
    authorized.clear();measured.clear();
    check(sampleCurrentAiPerception(memory,config,10,3,authorize,measure).status==AiQueryStatus::BudgetExceeded);
    check(authorized.empty() && measured.empty());
    memory.known.at(4).seenAt=11;
    check(sampleCurrentAiPerception(memory,config,10,4,authorize,measure).status==AiQueryStatus::Invalid);
    check(authorized.empty() && measured.empty());
    memory.known.at(4).seenAt=5;
    check(sampleCurrentAiPerception(memory,config,10,4,authorize,
        [](const systems::Observation&)->std::optional<AiQueryCandidate>{return {};}).status==AiQueryStatus::Invalid);

    using R=systems::ReserveResult;
    systems::ReservationBook book;
    const systems::Quantities capacity{{1,1},{2,2}};
    const std::array<AiSmartSlot,3> slots{{
        {1,100,7,{1,1,1,0,20,true}},
        {2,200,7,{2,1,2,0,10,true}},
        {3,300,7,{3,1,0,0,100,true}}
    }};
    const auto admit=[](auto,auto,auto){return true;};
    check(systems::canReserve(book,capacity,{{1,1}}));
    check(claimSmartObject(book,capacity,slots[0],1,10,admit)==R::Ok);
    auto before=book.tickets;
    auto ranked=queryAvailableSmartObjects(slots,book,capacity,{},3,3,3);
    check(ranked.status==AiQueryStatus::Complete && ranked.ranked.size()==1 && ranked.ranked[0].id==2);
    check(book.tickets==before);
    check(queryAvailableSmartObjects(slots,book,capacity,{},3,3,2).status==AiQueryStatus::BudgetExceeded);
    check(claimSmartObject(book,capacity,slots[1],2,20,admit)==R::Ok);
    check(claimSmartObject(book,capacity,slots[1],3,30,admit)==R::Ok);
    check(claimSmartObject(book,capacity,slots[1],4,40,admit)==R::Insufficient);
    check(queryAvailableSmartObjects(slots,book,capacity,{},3,3,9).ranked.empty());
    check(systems::release(book,1,10)==R::Ok);
    ranked=queryAvailableSmartObjects(slots,book,capacity,{},3,1,6);
    check(ranked.status==AiQueryStatus::Complete && ranked.ranked.size()==1 && ranked.ranked[0].id==1);
    auto duplicate=slots;duplicate[2]=duplicate[1];
    check(queryAvailableSmartObjects(duplicate,book,capacity,{},3,3,6).status==AiQueryStatus::Invalid);
    // Availability is exactly the new-ticket admission predicate, including
    // overbooked/malformed owner data and multi-resource requests.
    for(std::int64_t total=0;total<=5;++total)for(std::int64_t held=0;held<=6;++held)
        for(std::int64_t request=1;request<=6;++request){
            systems::ReservationBook fixture;
            if(held)fixture.tickets.emplace(1,systems::Reservation{9,{{1,held}}});
            const systems::Quantities stock{{1,total},{2,2}},demand{{1,request},{2,1}};
            const auto prior=fixture.tickets;
            const bool available=systems::canReserve(fixture,stock,demand);
            check(fixture.tickets==prior);
            check((systems::reserve(fixture,stock,2,10,demand)==R::Ok)==available);
            check(available==(held+request<=total));
        }
    check(!systems::canReserve(book,capacity,{{1,0}}));
    check(!systems::canReserve(book,capacity,{{1,-1}}));
    std::cout<<"Owner-backed perception and smart reservation policies passed\n";
}
