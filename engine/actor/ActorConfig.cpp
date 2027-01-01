// The rules of a match: engine/fledge/match_config.fdg reads them; parts that other areas own are read by their readers.
#include "ActorModule.h"
#include "engine/data/ProjectKeys.h"
#include "engine/fledge/RulesDoc.h"
#include "engine/mechanics/LocomotionMap.h"
#include "engine/sim/fledge/FlightFields.h"
#include <exception>

namespace nemi::actor {
// In the order of match_config.fdg.
template<class F> void fields(WeaponConfig& v,F&& f) {
    f(v.damage,v.magazine,v.reserve,v.interval,v.reloadTicks,v.switchTicks,v.damageType,v.range,v.spread,v.hipSpread,v.moveSpread,v.recoil,
      v.bulletSpeed,v.bulletGravity,v.flight,v.penetration,v.headMultiplier,v.limbMultiplier,v.price,v.pellets,v.automatic,v.nameKey);
}
template<class F> void fields(MotorConfig& v,F&& f) {
    f(v.radius,v.height,v.crouchHeight,v.speed,v.sprintSpeed,v.gravity,v.jumpSpeed,v.stepHeight);
}
template<class F> void fields(Item& v,F&& f) {f(v.type,v.count);}
template<class F> void fields(SystemsConfig& v,F&& f) {
    f(v.enabled,v.knockdown,v.startArmor,v.startMoney,v.killReward,v.winReward,v.lossReward,v.healTicks,v.reviveTicks,v.bleedTicks,v.freezeTicks,v.buyTicks,
      v.plantTicks,v.defuseTicks,v.bombTicks,v.grenadeFuse,v.smokeTicks,v.flashTicks,v.roundsToWin,v.interactRange,v.blastRadius,v.smokeRadius,v.flashRadius);
}
template<class F> void fields(MeleeConfig& v,F&& f) {
    f(v.enabled,v.damage,v.windup,v.active,v.recovery,v.bufferTicks,v.parryTicks,v.staggerTicks,v.range,v.radius,v.guardTurns,v.lockRange);
}
namespace {
// Same keys, ranges and relations as the generated gameplay settings section `locomotion`.
lib::mechanics::LocomotionModeConfig locomotionRules(const Json& j) {
    Json settings=Json::object();settings.set("schemaVersion",Json::number(int64_t(1)));settings.set("locomotion",j);
    auto parsed=lib::gameplay::readGameplaySettings(settings);
    if(!parsed.value)throw JsonError("rules."+parsed.errors.at(0));
    auto modes=lib::mechanics::locomotionModeConfig(*parsed.value);
    if(auto error=lib::mechanics::locomotionModeError(modes);!error.empty())throw JsonError("rules."+error);
    return modes;
}
}
Config readConfig(const Json& root) {
    if(!root["actor"].isObject())throw JsonError("rules.actor: expected object");
    // Capability blocks that are not specific to this host may sit at the top level of the rules (shared names,
    // docs/no-genre-split-audit.md G6); the legacy place rules.actor.<key> still loads. One place per block.
    Json j=root["actor"];
    Json top=root;
    project_keys::upgradeStanding(top);
    project_keys::upgradeStanding(j);
    for(const char* key:{"lastStanding","gear","crate","vehicleTypes","bots","weapons","weapon","locomotion"}){
        if(!top.has(key))continue;
        if(j.has(key))throw JsonError(std::string("rules.")+key+" and rules.actor."+key+": keep one of them");
        j.set(key,top[key]);
    }
    Config c;
    c.simulationLod=world::readSimulationLod(root["simulationLod"]);
    const fledge::RulesDoc doc(j);
    std::exception_ptr wrong;
    enum Part {Locomotion,Standing,Gear,Vehicles,HasGear};
    auto other=[&](int32_t part,int32_t row)->bool {
        try {
            switch(part){
            case Locomotion: c.locomotion=locomotionRules(doc.at(row));break;
            case Standing: c.lastStanding=lib::mechanics::readLastStanding(doc.at(row),"actor.lastStanding");break;
            case Gear:
                c.gear=lib::systems::readGearCatalog(doc.at(row),"actor.gear");
                for(const auto& [id,g]:c.gear)if(id>55)throw JsonError("actor.gear: ids must be 1..55 (loot type 200 + id)");
                break;
            case Vehicles:
                c.vehicleTypes=lib::mechanics::readVehicleDefinitions(doc.at(row));
                for(const auto& [id,d]:c.vehicleTypes->vehicles)if(d.seats.seats.empty())throw JsonError("actor.vehicleTypes: vehicle "+std::to_string(id)+" needs seats");
                break;
            case HasGear: return c.gear.contains(row);
            }
            return true;
        }catch(...){wrong=std::current_exception();return false;}
    };
    const fledge::detail::ThreadMemory memory;
    fl_arr_long out{};
    const auto read=fledge::detail::pick<Real>(nemi_fdg_match_config,nemi_fdg_match_config_float);
    if(read(doc.texts(),doc.spots(),doc.hears(),doc.tell(),
            {[](void* f,int32_t part,int32_t row){return (*static_cast<decltype(other)*>(f))(part,row);},&other},&out)) {
        if(wrong)std::rethrow_exception(wrong);
        const std::string what=nemi_fdg_error();
        // What the reader of flights finds is not the document's fault for its callers.
        if(what.starts_with("actor.weapon.flight:")||what.starts_with("actor.weapon.flight modifiers["))throw std::runtime_error(what);
        throw JsonError(what);
    }
    Real bounce;
    fledge::Unpacked(out,[&](int64_t row)->const Json& {return doc.at(row);})(c.tickRate,c.snapshotRate,c.maxPlayers,c.rewindTicks,c.inputTimeout,
        c.interestRadius,c.worldLimit,c.mode,c.friendlyFire,c.commanders,c.roundTicks,c.respawnTicks,c.motor,c.weapons,c.zoneCenter,c.zoneRadius,
        c.zoneEndRadius,c.zoneStart,c.zoneDuration,c.zoneDamage,c.crate,c.systems,c.bots,bounce,c.melee);
    c.weapon=c.weapons.front(); // Legacy single-weapon rules remain supported.
    if(bounce>=Real{})c.vehicleCollisions=bounce;
    return c;
}
} // namespace nemi::actor
