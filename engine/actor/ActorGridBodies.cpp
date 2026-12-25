// Shared match (engine/sim/HostSystems.h): how characters meet the grid's units and buildings. Buildings join the
// collision world as boxes, so movement, shots, grenades, vehicles and lines of sight treat them like map colliders.
// Units are bodies: shots and blades hit them, and a character cannot stand inside one. Hits are queued in GridHits and
// the grid applies them with its own damage rules. Without a shared match there is no GridBody and no GridHits.
// GPU-TWIN: exempt — a few characters against nearby bodies, results feed the authoritative tick at once.
// SIMD: exempt — short branchy scans over the bodies of one match.
#include "ActorModule.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <utility>

namespace aiverse::actor {
namespace {
constexpr auto skin=Real::fromRatio(1,1000);
}
void ActorHost::hitGrid(Simulation& sim,uint8_t source,Entity target,int32_t amount,int weapon) {
    const auto* body=std::as_const(sim.world()).tryGetConst<GridBody>(target);
    if(!body||amount<=0||!source||source>characterCount(sim))return;
    auto attacker=character(sim,source);
    if(!body->hostileTo(attacker.team)&&!(config_.friendlyFire&&body->team))return;
    ++attacker.hits;
    sim.world().resource<GridHits>()->queue.push_back({target,source,amount,weapon>=0?gridDamageTypes_.at(size_t(weapon)):kNoDamageType});
}

// Before anything of the tick reads the collision world. It is derived from the bodies alone, so a loaded or rolled
// back match gets the same boxes.
void ActorHost::syncGridColliders(Simulation& sim) {
    std::map<uint32_t,Entity> wanted;
    bool changed=false;
    forEachGridBody(sim,[&](Entity e,const GridBody& body){if(body.structure)wanted.emplace(kGridColliderBase+e.index,e);});
    for(auto it=gridColliders_.begin();it!=gridColliders_.end();) {
        const auto now=wanted.find(it->first);
        if(now!=wanted.end()&&now->second==it->second){++it;continue;}
        collision_.remove(it->first);it=gridColliders_.erase(it);changed=true;
    }
    for(const auto& [id,entity]:wanted) {
        const GridBody& body=*std::as_const(sim.world()).tryGetConst<GridBody>(entity);
        if(const auto it=gridColliders_.find(id);it!=gridColliders_.end()) {
            const auto& box=collision_.colliders().at(id).bounds;
            if(box.min==body.min&&box.max==body.max)continue;
            collision_.remove(id);
        }
        if(!collision_.add({id,{body.min,body.max}}))throw std::logic_error("shared match: building collider rejected");
        gridColliders_[id]=entity;changed=true;
    }
    if(changed&&!streamManifest_.getBool("async"))rebuildBotNavigation();   // a failed rebuild keeps the previous meshes
    if(gridColliders_.empty())return;
    // A building placed over a character moves it to the nearest free side.
    forEachCharacter(sim,[&](CharacterRef a) {
        if(a.health<=0||a.vehicle)return;
        auto bounds=actorBounds(a,config_.motor);bounds.min.y+=skin;
        const auto inside=[&](Vec3 pos){auto b=bodyBounds(pos,stanceHeight(a,config_.motor),config_.motor);b.min.y+=skin;return collision_.blocked(b);};
        std::optional<Vec3> best;Real distance{};
        for(const uint32_t id:collision_.query(bounds)) {
            if(!isGridCollider(id))continue;
            const auto& box=collision_.colliders().at(id).bounds;
            const Real reach=config_.motor.radius+skin*4;
            // Touching a wall is not being inside it.
            if(bounds.max.x<=box.min.x+skin||bounds.min.x>=box.max.x-skin||bounds.max.z<=box.min.z+skin||bounds.min.z>=box.max.z-skin||
               bounds.min.y>=box.max.y-skin)continue;
            for(const Vec3 side:{Vec3{box.min.x-reach,a.pos.y,a.pos.z},Vec3{box.max.x+reach,a.pos.y,a.pos.z},
                                 Vec3{a.pos.x,a.pos.y,box.min.z-reach},Vec3{a.pos.x,a.pos.y,box.max.z+reach}}) {
                const Real d=(side-a.pos).lengthSq();
                if((best&&d>=distance)||inside(side))continue;
                best=side;distance=d;
            }
        }
        if(!best)return;
        a.pos=*best;
        if(!reportRegionMoveIfCrossed(sim,a.entity))throw std::logic_error("regionOwnership: character move dirty report failed");
    });
}

// Units do not stop for a character's motor: whoever ends a step inside a unit is moved out of it, never through a wall.
void ActorHost::separateFromUnits(const Simulation& sim,CharacterRef a) {
    if(a.health<=0||a.vehicle)return;
    const Real height=stanceHeight(a,config_.motor);
    const Vec3 half{config_.motor.radius,height/2,config_.motor.radius};
    bool moved=false;
    forEachGridBody(sim,[&](Entity,const GridBody& body) {
        if(body.structure)return;
        const Real reach=body.radius+config_.motor.radius;
        const Vec2 centre{(body.min.x+body.max.x)/2,(body.min.z+body.max.z)/2};
        Vec2 away{a.pos.x-centre.x,a.pos.z-centre.y};
        if(fxAbs(away.x)>=reach||fxAbs(away.y)>=reach||a.pos.y>=body.max.y||a.pos.y+height<=body.min.y)return;
        const Real distance=away.length();
        if(distance>=reach)return;
        away=distance>Real{}?away/distance:Vec2{1_fx,Real{}};
        const Vec3 delta{away.x*(reach-distance),Real{},away.y*(reach-distance)};
        const Vec3 centreOfBody=a.pos+Vec3{Real{},height/2+skin,Real{}};
        const auto hit=collision_.cast(centreOfBody,delta,half);
        const Real length=delta.length();
        const Real part=hit.hit?fxMax(Real{},hit.fraction-(length>Real{}?skin/length:Real{})):1_fx;
        a.pos+=delta*part;
        moved=true;
    });
    if(!moved)return;
    a.pos.x=fxClamp(a.pos.x,-config_.worldLimit,config_.worldLimit);
    a.pos.z=fxClamp(a.pos.z,-config_.worldLimit,config_.worldLimit);
}

bool ActorHost::validMeleeTargets(const std::vector<int64_t>& targets,size_t characters) {
    if(targets.size()>4096)return false;
    for(size_t i=0;i<targets.size();++i) {
        const int64_t key=targets[i];
        const bool character=key>=1&&key<=int64_t(characters),grid=key>=kGridMeleeBase&&key<kGridMeleeBase*2;
        if((!character&&!grid)||(i&&targets[i-1]>=key))return false;
    }
    return true;
}

// ---------------------------------------------------------------- what the grid asks (SystemRegistration)
std::vector<HostCharacter> ActorHost::gridCharacters(const Simulation& sim) const {
    std::vector<HostCharacter> out;
    forEachCharacter(sim,[&](ConstCharacterRef a){out.push_back({a.slot,std::max(0,a.health),a.pos});});
    return out;
}
void ActorHost::hurtCharacter(Simulation& sim,uint8_t slot,int32_t amount) {
    auto a=character(sim,slot);
    if(a.health<=0)return;
    if(amount<0){a.health=std::min(100,a.health-amount);return;}
    if(a.vehicle)damageVehicle(sim,0,a.vehicle,amount);   // the car takes it, as with a character's shot
    else damage(sim,0,a,amount);
}
bool ActorHost::lineClear(Vec3 from,Vec3 to) const {
    const Vec3 delta=to-from;
    const world::Bounds bounds{{fxMin(from.x,to.x),fxMin(from.y,to.y),fxMin(from.z,to.z)},{fxMax(from.x,to.x),fxMax(from.y,to.y),fxMax(from.z,to.z)}};
    for(const uint32_t id:collision_.query(bounds))
        if(!isGridCollider(id)&&collision_.castCollider(id,from,delta).hit)return false;
    return true;
}
void ActorHost::declareCharacters(SystemAccess& access) {
    access.write<CharacterId,CharacterBody,CharacterHealth,CharacterWeapons,CharacterInventory,CharacterControl,CharacterAction,CharacterMelee>()
        .write<Projectile,Vehicle,Loot,lib::systems::GearLoadout>().read<GridBody>()
        .readResource<CharacterIndex>()
        .writeResource<State,world::RegionDirtyQueue>().changesStructure().hasOrderedEffects();
}
}
