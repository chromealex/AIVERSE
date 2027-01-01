#include "ActorModule.h"
#include "ActorMap.h"
namespace nemi::actor {
// Something of this type that lies there: weapons are loaded, gear is whole.
Loot ActorHost::lootOf(int64_t type,int32_t count,Vec3 at) const {
    Loot l{0,at,int32_t(type),count};
    if(type>=200){l.count=1;l.ammo=int32_t(config_.gear.at(type-200).durability);}
    else if(type>=100){const auto& w=config_.weapons[size_t(type-100)];l.count=1;l.ammo=w.magazine;l.reserve=w.reserve;}
    return l;
}
void ActorHost::setupSystems(Simulation& sim,const Json& map) {
    ladders_.clear();sites_.clear();penetrable_.clear();initialLoot_.clear();initialVehicles_.clear();
    if(!config_.systems.enabled)return;
    auto& s=state(sim);
    forEachCharacter(sim,[&](CharacterRef actor){actor.armor=config_.systems.startArmor;actor.money=config_.systems.startMoney;});
    enum There : int32_t {Ladders=1,Sites=2,Things=4,Cars=8};
    const int32_t there=map.has("ladders")*Ladders|map.has("bombSites")*Sites|map.has("loot")*Things|map.has("vehicles")*Cars;
    std::vector<int32_t> teams;forEachCharacter(sim,[&](CharacterRef a){teams.push_back(a.team);});
    MapNumbers numbers;
    readMap(fledge::detail::pick<Real>(nemi_fdg_match_things,nemi_fdg_match_things_float),fledge::RulesDoc({&map["ladders"],&map["bombSites"],&map["colliders"],&map["loot"],&map["vehicles"]}),numbers,
        [&](MapAsk what,int64_t a,int64_t b)->bool {
        switch(what) {
        case MapAsk::Region: (a?sites_:ladders_).push_back({numbers.at(0),numbers.at(3)});break;
        case MapAsk::Carrier: s.match.carrier=uint8_t(a);break;
        case MapAsk::Hard: penetrable_[uint32_t(a)]=numbers.n[0];break;
        case MapAsk::Gear: return config_.gear.contains(a);
        case MapAsk::Blocked: return collision_.blocked({numbers.at(0),numbers.at(3)});
        case MapAsk::Thing: {Loot l=lootOf(a,int32_t(b),numbers.at(0));l.id=s.nextObject++;spawnLoot(sim,l);break;}
        case MapAsk::Car: {Vehicle v;v.id=s.nextObject++;v.pos=numbers.at(0);v.speed=numbers.n[3];spawnVehicle(sim,v);break;}
        default: break;
        }
        return true;
    },there,fledge::detail::items(std::span<const int32_t>(teams)),config_.mode=="bomb",int32_t(config_.weapons.size()),int32_t(kMaxLoot),int32_t(kMaxVehicles));
    s.match.start=sim.tick();initialLoot_=loot(sim);initialVehicles_=vehicles(sim);
}
}
