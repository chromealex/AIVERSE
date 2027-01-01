// `fps.bots`: map players with "bot": true run the bots-combatant controller (libraries/.../bots/Combatant.h) inside the
// authoritative tick instead of the reference fallback bot. Navigation: a navmesh per generated building
// (doors, stairs, floors) plus straight steering in the open; outside a building a goal inside it is
// replaced by its door. Goals besides fighting: the last-standing zone (inside the controller), wanted
// loot nearby (weapons not owned, better gear, medkits / ammo), healing when hurt and out of combat.
// Bot state is the BotMemory component (ActorState bytes, saved and hashed); meshes are derived from collision at setup.
#include "ActorModule.h"
#include "engine/fledge/Call.h"
#include "engine/bots/Combatant.h"
#include "engine/bots/Persistence.h"
#include <algorithm>
namespace nemi::actor {
using fledge::detail::items;
struct BotHost { lib::bots::ActorConfig config;std::vector<lib::bots::NavMesh> meshes; };
// Rebuild only derived navigation geometry; never reset BotMemory, controller
// state or gameplay RNG. Failed construction leaves previous meshes intact.
bool ActorHost::rebuildBotNavigation(std::string* error) {
    if(!botHost_)return true;
    std::vector<lib::bots::NavMesh> meshes;
    meshes.reserve(buildingRegions_.size());
    for(const auto& region:buildingRegions_){
        lib::bots::NavBuildConfig c;c.bounds=region.bounds;c.cellSize=Real::fromRatio(1,2);
        c.radius=config_.motor.radius;c.height=config_.motor.height;c.stepHeight=config_.motor.stepHeight;
        auto built=lib::bots::buildNavMesh(collision_,c);
        if(!built.mesh) {
            if(error)*error="actor.bots: "+built.error;
            return false;
        }
        meshes.push_back(std::move(*built.mesh));
    }
    botHost_->meshes=std::move(meshes);
    ++navigationRebuilds_;
    return true;
}
void ActorHost::setupBots(Simulation& sim,const Json&) {
    botHost_.reset();
    navigationCollisionRevision_=UINT64_MAX;
    navigationRebuilds_=0;
    if(config_.bots.isNull())return;
    auto host=std::make_shared<BotHost>();host->config=lib::bots::combatantConfig(config_.bots);
    botHost_=host;
    // Streamed collision is not yet available at setup. Defer derived mesh
    // construction until readyToStep has published all required chunks.
    if(!streamManifest_.getBool("async")) {
        std::string error;
        if(!rebuildBotNavigation(&error))throw JsonError(error);
    }
    for(const Entity e:sim.world().resourceConst<CharacterIndex>()->bySlot)
        sim.world().add<BotMemory>(e,BotMemory{lib::bots::saveFps({})});
}
namespace {
fledge::detail::Items list(const std::vector<Real>& v){return items(std::span<const Real>(v));}
bool insideXZ(const world::Bounds& b,Vec3 p){return p.x>=b.min.x&&p.x<=b.max.x&&p.z>=b.min.z&&p.z<=b.max.z&&p.y>=b.min.y&&p.y<=b.max.y;}
}
bool ActorHost::thinkBot(Simulation& sim,CharacterRef a) {
    if(!botHost_)return false;
    auto& s=state(sim);World& w=sim.world();auto now=sim.tick();const auto& host=*botHost_;
    lib::bots::ActorState bot;if(const auto* memory=w.tryGet<BotMemory>(a.entity);!memory||!lib::bots::loadFps(memory->bytes,bot))bot={};
    // Only safe, noninteractive decision work can be decimated. The ordinary
    // tick still runs every motor, collision, health and weapon system. Do
    // not reuse held actions, and do not sleep an actor with a remembered
    // target, active interaction, vehicle, projectile or nearby character.
    const auto& lod=config_.simulationLod;
    auto* diagnostics=lod.enabled?w.resource<world::SimulationLodDiagnostics>():nullptr;
    world::SimulationLodTier tier=world::SimulationLodTier::Hot;
    if(lod.enabled&&bot.initialized&&bot.life==a.life&&bot.slot==a.slot&&bot.lastTick<now&&
       (bot.decision==lib::bots::ActorDecision::Idle||bot.decision==lib::bots::ActorDecision::Patrol)&&
       !bot.target&&!a.vehicle&&!a.downed&&!a.frozen&&!a.fireHeld&&!a.blockHeld&&!a.lockTarget&&
       a.health==100&&a.blindUntil<=now&&a.reloadUntil<=now&&a.switchUntil<=now&&a.staggerUntil<=now&&
       a.activeAction==Action::None&&a.input.action==Action::None&&!a.input.argument&&!a.input.buttons&&
       !s.lastStanding.enabled&&!s.match.planted&&w.countExisting<Projectile>()==0){
        const World& view=w;
        const world::SpatialWorld cells(32);
        const auto here=cells.cell(a.pos);
        world::SimulationLodObservers observers;
        Real range=fxMax(host.config.sightRange,config_.systems.interactRange);
        range=fxMax(range,config_.melee.lockRange);
        for(const auto& weapon:config_.weapons)range=fxMax(range,weapon.range);
        // Conservative guard: a full interaction range plus two cells.
        const uint64_t guard=uint64_t(q16(range)/(32*kQ16One))+2;
        bool critical=false;
        const Simulation& read=sim;
        forEachCharacter(read,[&](ConstCharacterRef other){
            if(other.slot==a.slot||other.health<=0)return;
            const auto cell=cells.cell(other.pos);
            const auto distance=world::cellDistance(cell,here);
            if(!bots_[other.slot-1]||other.lastSequence)observers.observe(distance);
            if(distance<=guard)critical=true;
        });
        // Interior/stair traversal and nearby loot are not decimated.
        for(const auto& region:buildingRegions_)if(insideXZ(region.bounds,a.pos)){critical=true;break;}
        view.eachExistingConst<Loot>([&](Entity,const Loot& item){
            if(world::cellDistance(cells.cell(item.pos),here)<=2)critical=true;
        });
        view.eachExistingConst<Vehicle>([&](Entity,const Vehicle& car){
            if(world::cellDistance(cells.cell(car.pos),here)<=2)critical=true;
        });
        uint64_t id=a.slot; // stable host-level slot, never an ECS index
        if(view.resourceConst<world::RegionEntityLedger>()){
            const auto* identity=view.tryGetConst<world::RegionStableIdentity>(a.entity);
            id=identity?identity->id:0;
        }
        const auto decision=observers.decision(lod,id,now,critical);
        tier=decision.tier;
        if(!decision.due&&now-bot.lastTick<decision.period){
            if(diagnostics){
                if(tier==world::SimulationLodTier::Warm)++diagnostics->warm;
                else ++diagnostics->cold;
                ++diagnostics->deferred;
            }
            // Retain only continuous steering already present in canonical
            // CharacterControl. No stale fire/reload/jump/interaction edge.
            a.input.viewTick=now;a.lastInputTick=now;
            return true;
        }
    }
    if(diagnostics){
        switch(tier){
            case world::SimulationLodTier::Hot:++diagnostics->hot;break;
            case world::SimulationLodTier::Warm:++diagnostics->warm;break;
            case world::SimulationLodTier::Cold:++diagnostics->cold;break;
        }
        ++diagnostics->executed;
    }
    // Objective: wanted loot within 25 m (closest), else a point inside the next circle (spread by slot).
    std::optional<Vec3> objective;std::optional<Loot> want;
    const auto* loadout=gear(sim,a.slot);
    const auto lying=loot(sim);
    std::vector<Real> places;std::vector<int32_t> kinds;places.reserve(3*lying.size());kinds.reserve(lying.size());
    for(const auto& l:lying){places.insert(places.end(),{l.pos.x,l.pos.y,l.pos.z});kinds.push_back(l.type);}
    auto better=[&](int32_t i){   // worn things: only what is better than what is worn now
        if(!loadout)return false;
        const auto& l=lying[size_t(i)];const lib::systems::GearPiece piece{l.type-200,l.ammo};const auto it=config_.gear.find(piece.def);
        if(it==config_.gear.end())return false;
        const auto cur=loadout->slots.find(it->second.slot);return lib::systems::betterGear(config_.gear,piece,cur==loadout->slots.end()?nullptr:&cur->second);
    };
    const fledge::detail::ThreadMemory memory;
    if(!lying.empty())if(const int32_t found=fledge::detail::pick<Real>(nemi_fdg_people_wanted_thing,nemi_fdg_people_wanted_thing_float)(list(places),items(std::span<const int32_t>(kinds)),
            fledge::detail::value(a.pos.x),fledge::detail::value(a.pos.y),fledge::detail::value(a.pos.z),a.owned,a.armor,{[](void* f,int32_t i){return (*static_cast<decltype(better)*>(f))(i);},&better});found>=0)want=lying[size_t(found)];
    if(want)objective=want->pos;
    else if(s.lastStanding.enabled){auto t=lib::mechanics::safeZoneTarget(config_.lastStanding->zone,s.lastStanding.zone);Real spot[2]{};
        fledge::detail::pick<Real>(nemi_fdg_people_ring_place,nemi_fdg_people_ring_place_float)(items(std::span(spot)),fledge::detail::value(t.center.x),fledge::detail::value(t.center.y),fledge::detail::value(t.radius),a.slot);
        objective=Vec3{spot[0],a.pos.y,spot[1]};}
    // Navigation: the building mesh the bot stands in; a goal inside another building goes through its door.
    // The navmesh covers each floor; flights of stairs are crossed by walking straight from one end to the other.
    const lib::bots::NavMesh* mesh=nullptr;const BuildingRegion* region=nullptr;
    for(size_t i=0;i<buildingRegions_.size();++i)if(insideXZ(buildingRegions_[i].bounds,a.pos)){mesh=&host.meshes[i];region=&buildingRegions_[i];}
    if(objective&&!mesh)for(const auto& r:buildingRegions_)if(insideXZ(r.bounds,*objective)){objective=r.door;break;}
    if(region) {
        const Vec3 goal=objective.value_or(Vec3{});
        Real n[13]={a.pos.x,a.pos.y,a.pos.z,goal.x,goal.y,goal.z,region->bounds.min.x,region->bounds.min.y,region->bounds.min.z,region->bounds.max.x,region->bounds.max.y,region->bounds.max.z,{}};
        std::vector<Real> stairs;stairs.reserve(12*region->stairs.size());
        for(size_t k=0;k<region->stairs.size();++k)
            for(const Vec3& p:{region->stairs[k].first,region->stairs[k].second,region->halls[k].first,region->halls[k].second})stairs.insert(stairs.end(),{p.x,p.y,p.z});
        const int32_t way=fledge::detail::pick<Real>(nemi_fdg_people_stairs_way,nemi_fdg_people_stairs_way_float)(items(std::span(n)),list(stairs),objective.has_value());
        if(way==1){Input step;step.yaw=n[12];step.forward=1000;step.viewTick=now;a.input=step;a.lastInputTick=now;return true;}
        if(way==2)objective=Vec3{n[3],n[4],n[5]};
    }
    auto command=lib::bots::combatantCommand(sim,*this,a.slot,host.config,{},bot,objective,mesh);
    if(!command)return true;   // keep the previous input this tick
    Input input;if(!decodeInput(*command,input))return true;
    // Pick up when the wanted item is in reach; heal when hurt and nobody is in sight.
    if(want&&(want->pos-a.pos).length()<=config_.systems.interactRange-Real::fromRatio(1,2)&&!(input.buttons&Fire))input.action=Action::Interact;
    else if(config_.systems.enabled&&a.health<60&&bot.decision!=lib::bots::ActorDecision::Engage&&a.activeAction==Action::None)
        for(auto item:a.bag)if(item.type==1){input.action=Action::Heal;input.forward=input.right=0;break;}
    input.sequence=0;a.input=input;a.lastInputTick=now;
    if(auto* memory=w.tryGet<BotMemory>(a.entity))memory->bytes=lib::bots::saveFps(bot);
    return true;
}
}
