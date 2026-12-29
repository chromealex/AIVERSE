#include "ActorModule.h"
namespace nemi::actor {
namespace {
Vec3 position(const Json& j) {
    if(!j.isArray()||j.size()!=3)throw JsonError("actor object: expected position [x,y,z]");
    Vec3 v;Real* coordinates[]={&v.x,&v.y,&v.z};for(size_t i=0;i<3;++i){if(!j[i].isNumber()||fxAbs(j[i].fx())>100000_fx)throw JsonError("actor object: invalid coordinate");*coordinates[i]=j[i].fx();}return v;
}
uint32_t ticks(const Simulation& sim){return sim.tick();}
}
void ActorHost::setupSystems(Simulation& sim,const Json& map) {
    ladders_.clear();sites_.clear();penetrable_.clear();initialLoot_.clear();initialVehicles_.clear();
    if(!config_.systems.enabled)return;
    auto& s=state(sim);
    forEachCharacter(sim,[&](CharacterRef actor){actor.armor=config_.systems.startArmor;actor.money=config_.systems.startMoney;});
    auto boxes=[&](const char* key,std::vector<world::Bounds>& output){
        if(!map.has(key))return;
        if(!map[key].isArray()||map[key].size()>128)throw JsonError(std::string("actor.")+key+": expected at most 128 boxes");
        for(const auto& box:map[key].items()){world::Bounds b{position(box["min"]),position(box["max"])};if(b.min.x>=b.max.x||b.min.y>=b.max.y||b.min.z>=b.max.z)throw JsonError("actor region: invalid bounds");output.push_back(b);}
    };
    boxes("ladders",ladders_);boxes("bombSites",sites_);
    if(config_.mode=="bomb"){
        bool attack=false,defense=false;
        forEachCharacter(sim,[&](CharacterRef actor){if(actor.team>2)throw JsonError("actor bomb: teams must be 1 or 2");attack|=actor.team==1;defense|=actor.team==2;});
        if(!attack||!defense||sites_.empty())throw JsonError("actor bomb: both teams and a bomb site are required");
        for(size_t slot=1;slot<=characterCount(sim);++slot)if(character(sim,uint8_t(slot)).team==1){s.match.carrier=uint8_t(slot);break;}
    }
    for(const auto& box:map["colliders"].items())if(box.has("penetration")) {
        if(!box["penetration"].isNumber()||box["penetration"].fx()<=Real{}||box["penetration"].fx()>10_fx)throw JsonError("actor collider.penetration: expected (0,10]");
        penetrable_[uint32_t(box.getInt("id"))]=box["penetration"].fx();
    }
    auto array=[&](const char* key,size_t limit){if(map.has(key)&&(!map[key].isArray()||map[key].size()>limit))throw JsonError(std::string("actor.")+key+": invalid array size");};
    array("loot",kMaxLoot);array("vehicles",kMaxVehicles);
    for(const auto& j:map["loot"].items()) {
        auto type=j.getInt("type"),count=j.getInt("count",1);
        if(!((type>=1&&type<=9)||(type>=100&&type<100+int64_t(config_.weapons.size()))||(type>=200&&config_.gear.contains(type-200)))||count<1||count>20)throw JsonError("actor loot: invalid type or count");
        Loot l{s.nextObject++,position(j["pos"]),int32_t(type),int32_t(count)};
        if(type>=200){l.count=1;l.ammo=int32_t(config_.gear.at(type-200).durability);}
        else if(type>=100){l.count=1;l.ammo=config_.weapons[size_t(type-100)].magazine;l.reserve=config_.weapons[size_t(type-100)].reserve;}
        spawnLoot(sim,l);
    }
    for(const auto& j:map["vehicles"].items()) {
        auto speed=j.getFx("speed",15_fx);if(speed<1_fx||speed>50_fx)throw JsonError("actor vehicle.speed: expected 1..50");
        Vehicle v;v.id=s.nextObject++;v.pos=position(j["pos"]);v.speed=speed;
        if(collision_.blocked({v.pos-Vec3{1_fx,{},2_fx},v.pos+Vec3{1_fx,2_fx,2_fx}}))throw JsonError("actor vehicle spawn intersects collision");
        spawnVehicle(sim,v);
    }
    s.match.start=ticks(sim);initialLoot_=loot(sim);initialVehicles_=vehicles(sim);
}
}
