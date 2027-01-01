#include "Lab.h"
#include "engine/mechanics/EcsDamageSystems.h"
#include <cmath>

namespace lab {
namespace shared_hit {
namespace m=nemi::lib::mechanics;
struct Duel {
    Entity target{},partner{};
    uint64_t shot=0;
    int flash=0;
};
struct Impact { int amount=0; };

void setup(Simulation& s) {
    s.setCommandAccess(m::nexusRouteAccess().write<m::NexusDamageLink,m::HitPointsComponent,Impact>()
        .writeResource<Duel>().stage("input"));
    auto& w=s.world();
    auto& d=w.setResource<Duel>();
    d.target=w.create(); d.partner=w.create();
    for(Entity e:{d.target,d.partner}) {
        w.add<m::HitPointsComponent>(e);
        w.add<Impact>(e);
    }
    w.add<m::NexusDamageLink>(d.target,m::NexusDamageLink{d.partner,5000});
    w.setResource<m::DamageQueue>();
    w.setResource<m::NexusDamageCursor>();
    s.addSystem(SystemAccess::named("lab.nexus.fade").writeResource<Duel>().stage("presentation"),
        [](Simulation& current) {
            auto& t=current.world().resource<Duel>()->flash;
            if(t>0)--t;
        });
    m::addDamageResolutionSystem(s,"lab.nexus.resolve",[](Simulation& current,const m::DamageApplied& hit){
        current.world().get<Impact>(hit.target).amount=hit.applied;
    },m::DirectHitDamagePolicy{},SystemAccess{}.write<Impact>());
}

// The lab has already authenticated this action. The barrier owns all HP loss.
void act(Simulation& s,int action) {
    auto& w=s.world();
    auto& d=*w.resource<Duel>();
    auto& link=w.get<m::NexusDamageLink>(d.target);
    if(action==1) {
        link.shareBps=link.shareBps?0:5000;
        d.flash=0;
    } else if(action==0) {
        // Start another trial on the next shot if a full hit would overkill.
        if(w.get<m::HitPointsComponent>(d.target).current<(link.shareBps?10:20)) {
            for(Entity e:{d.target,d.partner})w.get<m::HitPointsComponent>(e)={};
        }
        w.get<Impact>(d.target)={}; w.get<Impact>(d.partner)={};
        const uint64_t id=++d.shot;
        if(m::routeNexusDamage(w,{d.target,kNullEntity,uint32_t(id),20},id,1)==m::NexusDelivery::Queued)
            d.flash=58;
    }
}

std::string status(const World& w,bool ru) {
    const auto& d=*w.resourceConst<Duel>();
    bool linked=w.tryGetConst<m::NexusDamageLink>(d.target)->shareBps!=0;
    auto hp=[&](Entity e){return std::to_string(w.tryGetConst<m::HitPointsComponent>(e)->current);};
    return std::string(linked?(ru?"Связь 50%":"50% link"):(ru?"Связь разорвана":"Disconnected"))+
           "   /   "+hp(d.target)+" + "+hp(d.partner)+(ru?" ОЗ":" HP");
}

void draw(const World& w,Set& s) {
    const auto& d=*w.resourceConst<Duel>();
    const auto health=[&](Entity e) {return int(w.tryGetConst<m::HitPointsComponent>(e)->current);};
    const auto loss=[&](Entity e) {return int(w.tryGetConst<Impact>(e)->amount);};
    s.add(nemi_demos_lab_nexus(float(s.seconds),w.tryGetConst<m::NexusDamageLink>(d.target)->shareBps!=0,
        health(d.target),loss(d.target),health(d.partner),loss(d.partner),int(d.flash)));
}
} // namespace shared_hit
const Exhibit nexus{"nexus",{"Общий урон","Shared damage"},
    {"Ударьте по цели. Разорвите связь и сравните потери.","Hit the target. Break the link and compare the damage."},
    {"Ударить","Strike"},{"Переключить связь","Toggle link"},
    shared_hit::setup,shared_hit::act,shared_hit::status,shared_hit::draw};
} // namespace lab
