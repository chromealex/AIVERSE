#pragma once
#include "engine/mechanics/Namespace.h"
// vehicle-controllers: damage zones. Each zone is a local box with integer health; its health fraction scales
// performance stats (engine, grip, steering, brakes, lift) linearly down to the authored value at zero health.
// Damage comes from the owner (collision impulses, weapons) as id-ordered VehicleDamageInput; critical zones
// disable the vehicle at zero. vehiclePerformance(def, state) feeds stepVehicle.
#include "engine/mechanics/VehicleControllers.h"
#include "engine/fledge/Perks.h"
#include "engine/fledge/VehicleCare.h"
#include <cstddef>
#include <map>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kVehicleMaxZones=32,kVehicleMaxPenalties=8,kVehicleMaxDamageInputs=1024;
inline constexpr int64_t kVehicleMaxHealth=1000000000;
enum class VehicleStat:uint8_t{Engine,Grip,Steering,Brakes,Lift};
struct VehiclePenalty{VehicleStat stat=VehicleStat::Engine;Real atZero;};   // stat multiplier at zero health (0..1)
struct VehicleZoneDef{int64_t id=0;Vec3 center{},half{1_fx,1_fx,1_fx};int64_t health=1000;Real armor=1_fx;bool critical=false;std::vector<VehiclePenalty> penalties;};
struct VehicleDamageDef{std::vector<VehicleZoneDef> zones;};   // ascending zone ids
struct VehicleZoneState{int64_t health=0;bool destroyed=false;};
struct VehicleDamageState{std::map<int64_t,VehicleZoneState> zones;int64_t lastInput=0;uint32_t lastTick=0;bool disabled=false,initialized=false;};
// amount > 0 damages (scaled by the zone armor), amount < 0 repairs. zone 0: locate by localPoint (vehicleZoneAt).
struct VehicleDamageInput{int64_t id=0,zone=0;Vec3 localPoint{};int64_t amount=0;};

// Fledge reads these in place.
static_assert(sizeof(VehicleZoneDef)%8==0&&offsetof(VehicleZoneDef,center)==8&&offsetof(VehicleZoneDef,health)==56&&offsetof(VehicleZoneDef,armor)==64&&offsetof(VehicleZoneDef,critical)==72);
static_assert(sizeof(VehicleDamageInput)==48&&offsetof(VehicleDamageInput,amount)==40);
namespace vehicleDetail {
struct Zones {
    const VehicleDamageDef& d;std::vector<int64_t>& loses;fledge::Room<Real,kVehicleMaxZones*(kVehicleMaxPenalties+1)> left;bool fits=true;
    Zones(fledge::PerkRoom& room,const VehicleDamageDef& def):d(def),loses(room.row()){
        for(std::size_t i=0;i<d.zones.size();++i)for(const auto& p:d.zones[i].penalties){
            if(loses.size()/2==kVehicleMaxZones*(kVehicleMaxPenalties+1)){fits=false;return;}
            left[loses.size()/2]=p.atZero;fledge::put(loses,i,p.stat);
        }
    }
    operator fledge::HarmZones<Real>()const{return {fledge::listOf(d.zones),loses,left.first(loses.size()/2)};}
};
inline std::array<Real,4> placeOf(const VehicleState& s){return {s.position.x,s.position.y,s.position.z,s.yaw};}
}
inline bool valid(const VehicleDamageDef& d){
    if(d.zones.size()>kVehicleMaxZones)return false;
    fledge::PerkRoom room;const vehicleDetail::Zones zones(room,d);return zones.fits&&fledge::soundHarm<Real>(zones);
}
inline bool valid(const VehicleDamageState& s){
    if(s.zones.size()>kVehicleMaxZones||s.lastInput<0)return false;
    for(const auto& [id,z]:s.zones)if(id<=0||z.health<0||z.health>kVehicleMaxHealth||z.destroyed!=(z.health==0))return false;return true;
}
inline VehicleDamageState makeVehicleDamage(const VehicleDamageDef& d){VehicleDamageState s;for(const auto& z:d.zones)s.zones[z.id]={z.health,false};return s;}
inline bool vehicleDamageMatches(const VehicleDamageDef& d,const VehicleDamageState& s){
    if(s.zones.size()!=d.zones.size())return false;for(const auto& z:d.zones){auto it=s.zones.find(z.id);if(it==s.zones.end()||it->second.health>z.health)return false;}return true;
}
// World point -> vehicle-local point (yaw only; pitch/roll are presentation for ground vehicles).
inline Vec3 vehicleLocalPoint(const VehicleState& s,Vec3 world){
    Vec3 out;fledge::toVehicle<Real>(vehicleDetail::placeOf(s),fledge::inPlace<const Real,3>(world.x),fledge::inPlace<Real,3>(out.x));return out;
}
inline Vec3 vehicleWorldPoint(const VehicleState& s,Vec3 local){
    Vec3 out;fledge::fromVehicle<Real>(vehicleDetail::placeOf(s),fledge::inPlace<const Real,3>(local.x),fledge::inPlace<Real,3>(out.x));return out;
}
// Zone containing the point (smallest id), else the zone whose box is nearest (distance, id); 0 without zones.
inline int64_t vehicleZoneAt(const VehicleDamageDef& d,Vec3 local){
    const auto i=fledge::harmZone<Real>(fledge::listOf(d.zones),fledge::inPlace<const Real,3>(local.x));return i<0?0:d.zones[std::size_t(i)].id;
}
inline VehiclePerformance vehiclePerformance(const VehicleDamageDef& d,const VehicleDamageState& s){
    fledge::PerkRoom room;const vehicleDetail::Zones zones(room,d);auto& health=room.row();
    for(const auto& z:d.zones){auto it=s.zones.find(z.id);health.push_back(it==s.zones.end()?-1:it->second.health);}
    VehiclePerformance p;fledge::harmLeft<Real>(zones,health,s.disabled,fledge::inPlace<Real,5>(p.engine));return p;
}
// Applies inputs in ascending id order (ids must exceed every earlier accepted id: DamageIgnored otherwise).
// Events: ZoneDamaged/ZoneRepaired (value = new health), ZoneDestroyed, Disabled (critical zone at 0), Repaired.
inline std::optional<std::vector<VehicleEvent>> stepVehicleDamage(const VehicleDamageDef& d,VehicleDamageState& s,uint32_t tick,std::span<const VehicleDamageInput> inputs){
    std::optional<std::vector<VehicleEvent>> events;
    if(!valid(s)||s.zones.size()!=d.zones.size()||!vehicleDetail::tickOk(s.initialized,s.lastTick,tick))return events;
    fledge::PerkRoom room;const vehicleDetail::Zones zones(room,d);auto &health=room.row(),&told=room.row();
    auto z=s.zones.begin();for(const auto& def:d.zones){if(z->first!=def.id)return events;health.push_back(z->second.health);++z;} // both rise by id
    std::array<int64_t,2> words{s.lastInput,s.disabled};
    if(zones.fits)fledge::stepHarm<Real>(zones,health,words,fledge::memoryOf(inputs),told);
    if(told.empty())return events;
    std::size_t i=0;for(auto& [id,x]:s.zones){(void)id;x={health[i],health[i]==0};++i;}
    s.lastInput=words[0];s.disabled=words[1]!=0;s.lastTick=tick;s.initialized=true;
    auto& out=events.emplace();out.reserve(told.size()/3);for(i=1;i<told.size();i+=3)out.push_back({VehicleEventKind(told[i]),told[i+1],0,told[i+2]});
    return events;
}
}
