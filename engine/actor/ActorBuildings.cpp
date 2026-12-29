// Map `buildings` (building-gen package): enterable boxes with floors, doors, windows and switchback stairs
// generated at setup into static collision (ids from kBuildingColliderBase) plus loot on the generated spots.
// {"buildings":[{"pos":[x,y,z],"yaw":0,"seed":1,"building":{...BuildingDef JSON...},"loot":[1,2,101]}]}
#include "ActorModule.h"
#include "ActorMap.h"
namespace nemi::actor {
std::vector<Loot> ActorHost::buildMapBuildings(const Json& map) {
    std::vector<Loot> loot;const auto& list=map["buildings"];
    if(list.isNull())return loot;
    uint32_t next=kBuildingColliderBase;buildingRegions_.clear();
    const fledge::RulesDoc doc(list);
    MapNumbers m;
    std::vector<Vec3> spots;
    enum Built : int64_t {Fine,Unfit,Outside,Broken};
    const auto build=[&](int64_t i,int64_t row)->int64_t {
        auto def=row<0?lib::systems::BuildingDef{}:lib::systems::readBuildingDef(doc.at(row),"actor.buildings["+std::to_string(i)+"].building");
        const auto& motor=config_.motor;const Vec3 origin=m.at(0);
        def.agentRadius=motor.radius;def.agentHeight=motor.height;def.maxStepRise=fxMin(def.maxStepRise,motor.stepHeight);
        // Sink the ground slab into the ground: a flush threshold (the navmesh links ground and floor without a step).
        auto layout=lib::systems::generateBuilding(def,uint64_t(m.w[1]),origin-Vec3{{},def.slab,{}},uint32_t(m.w[0]));
        if(!layout)return Unfit;
        const Real wide=fxMax(def.width,def.depth)+4_fx;
        buildingRegions_.push_back({{origin-Vec3{4_fx,1_fx,4_fx},origin+Vec3{wide,def.floorHeight*Real::fromInt(def.floors)+2_fx,wide}},
            {layout->doorOutside.x,origin.y,layout->doorOutside.z},layout->stairs,layout->stairHalls});
        for(const auto& box:layout->boxes) {
            for(auto c:{box.min.x,box.min.z,box.max.x,box.max.z})if(fxAbs(c)>config_.worldLimit)return Outside;
            if(!collision_.add({next++,{box.min,box.max}}))return Broken;
        }
        spots=std::move(layout->lootSpots);m.w[2]=int64_t(spots.size());
        return Fine;
    };
    readMap(fledge::detail::pick<Real>(nemi_fdg_match_houses,nemi_fdg_match_houses_float),doc,m,[&](MapAsk what,int64_t a,int64_t b)->int64_t {
        switch(what) {
        case MapAsk::House: return build(a,b);
        case MapAsk::Gear: return config_.gear.contains(a);
        case MapAsk::Spot: m.put(spots[size_t(a)]);break;
        case MapAsk::Thing: loot.push_back(lootOf(a,int32_t(b),m.at(0)));break;
        default: break;
        }
        return 0;
    },int32_t(config_.weapons.size()));
    return loot;
}
}
