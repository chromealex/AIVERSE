#pragma once
#include "engine/mechanics/Namespace.h"
// vehicle-controllers: seats. Driver / passenger / gunner roles, validated enter/exit/switch requests and an exit
// point search through an owner callback clear(worldPoint, actor) -> bool (the owner's collision query).
// Only the driver's input drives the vehicle (vehicleDriver); gunners aim mounted weapons through their owners.
#include "engine/mechanics/VehicleDamage.h"
#include <cstddef>
#include <map>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kVehicleMaxSeats=32,kVehicleMaxExits=16,kVehicleMaxSeatRequests=256;
enum class VehicleSeatRole:uint8_t{Driver,Passenger,Gunner};
enum class VehicleSeatAction:uint8_t{Enter,Exit,Switch,Eject,Lock,Unlock};
// Refusal codes in VehicleEvent::value.
enum VehicleSeatReason:int64_t{
    kVehicleSeatTooFast=1,kVehicleSeatTooFar=2,kVehicleSeatOccupied=3,kVehicleSeatNoSeat=4,kVehicleSeatAlreadySeated=5,
    kVehicleSeatNotSeated=6,kVehicleSeatLocked=7,kVehicleSeatExitBlocked=8,kVehicleSeatWrongTeam=9,kVehicleSeatDisabled=10
};
// entry/exits are vehicle-local points (x right, y up, z forward); exits are tried in authored order.
struct VehicleSeatDef{int64_t id=0;VehicleSeatRole role=VehicleSeatRole::Passenger;Vec3 entry{};Real enterRadius=Real::fromRatio(3,2);std::vector<Vec3> exits;};
struct VehicleSeatsDef{std::vector<VehicleSeatDef> seats;Real maxEnterSpeed=Real::fromInt(2),maxExitSpeed=Real::fromInt(3);};   // ascending seat ids
struct VehicleSeatState{std::map<int64_t,int64_t> occupants;int64_t team=0;int64_t lastRequest=0;uint32_t lastTick=0;bool locked=false,initialized=false;};
// seat 0 = first free seat of `preferred` role, then any free seat (ascending id). team: the actor's team (0 = none).
struct VehicleSeatRequest{int64_t id=0,actor=0;VehicleSeatAction action=VehicleSeatAction::Enter;int64_t seat=0;VehicleSeatRole preferred=VehicleSeatRole::Driver;Vec3 actorPosition{};int64_t team=0;};
struct VehicleExitPlacement{int64_t actor=0,seat=0;Vec3 position{};bool operator==(const VehicleExitPlacement&)const=default;};
struct VehicleSeatReport{std::vector<VehicleEvent> events;std::vector<VehicleExitPlacement> exits;};

// Fledge reads these in place.
static_assert(sizeof(VehicleSeatDef)%8==0&&offsetof(VehicleSeatDef,role)==8&&offsetof(VehicleSeatDef,entry)==16&&offsetof(VehicleSeatDef,enterRadius)==40);
static_assert(sizeof(VehicleSeatRequest)==72&&offsetof(VehicleSeatRequest,action)==16&&offsetof(VehicleSeatRequest,preferred)==32&&offsetof(VehicleSeatRequest,team)==64);
namespace vehicleDetail {
struct Seats {
    const VehicleSeatsDef& d;fledge::Room<int32_t,kVehicleMaxSeats> many;std::vector<int64_t>& outs;bool fits;
    Seats(fledge::PerkRoom& room,const VehicleSeatsDef& def):d(def),outs(room.row()),fits(d.seats.size()<=kVehicleMaxSeats){
        if(!fits)return;
        std::size_t all=0;for(std::size_t i=0;i<d.seats.size();++i){many[i]=int32_t(std::min<std::size_t>(d.seats[i].exits.size(),kVehicleMaxExits+1));all+=std::size_t(many[i]);}
        outs.resize(3*all);auto* to=reinterpret_cast<Vec3*>(outs.data());
        for(std::size_t i=0;i<d.seats.size();++i)to=std::copy_n(d.seats[i].exits.data(),many[i],to);
    }
    operator fledge::SeatRows<Real>()const{return {fledge::listOf(d.seats),many.first(d.seats.size()),{reinterpret_cast<const Real*>(outs.data()),outs.size()}};}
};
static_assert(sizeof(Vec3)==24);
}
inline bool valid(const VehicleSeatsDef& d){fledge::PerkRoom room;const vehicleDetail::Seats seats(room,d);return seats.fits&&fledge::soundSeats<Real>(seats,d.maxEnterSpeed,d.maxExitSpeed);}
inline bool valid(const VehicleSeatState& s){
    if(s.occupants.size()>kVehicleMaxSeats||s.team<0||s.lastRequest<0)return false;
    std::vector<int64_t> actors;for(auto [seat,actor]:s.occupants){if(seat<=0||actor<=0)return false;actors.push_back(actor);}
    std::sort(actors.begin(),actors.end());return std::adjacent_find(actors.begin(),actors.end())==actors.end();
}
inline int64_t vehicleSeatOf(const VehicleSeatState& s,int64_t actor){for(auto [seat,a]:s.occupants)if(a==actor)return seat;return 0;}
// Driver occupant (first Driver seat by id), 0 when nobody drives.
inline int64_t vehicleDriver(const VehicleSeatsDef& d,const VehicleSeatState& s){
    for(const auto& seat:d.seats)if(seat.role==VehicleSeatRole::Driver){auto it=s.occupants.find(seat.id);if(it!=s.occupants.end())return it->second;}return 0;
}
inline std::vector<int64_t> vehicleOccupants(const VehicleSeatState& s,const VehicleSeatsDef& d,VehicleSeatRole role){
    std::vector<int64_t> out;for(const auto& seat:d.seats)if(seat.role==role){auto it=s.occupants.find(seat.id);if(it!=s.occupants.end())out.push_back(it->second);}return out;
}

// Requests in ascending id (ids must exceed earlier accepted ones; stale ones are refused silently as duplicates).
// Enter: speed <= maxEnterSpeed, unlocked or same team, actor within enterRadius of the seat entry, seat free.
// Exit: speed <= maxExitSpeed (Eject ignores speed), first clear exit point: the seat's exits, then every other
// seat's exits by seat id; none clear -> ExitRefused(ExitBlocked). Switch: target seat free. Lock/Unlock: occupants only.
// Disabled vehicles still allow exits. The first occupant entering an unowned vehicle sets its team.
template<class Clear>
std::optional<VehicleSeatReport> stepVehicleSeats(const VehicleSeatsDef& d,VehicleSeatState& s,uint32_t tick,const VehicleState& vehicle,
    std::span<const VehicleSeatRequest> requests,Clear&& clear){
    std::optional<VehicleSeatReport> report;
    fledge::PerkRoom room;const vehicleDetail::Seats seats(room,d);
    if(!seats.fits||s.occupants.size()>d.seats.size()||!valid(vehicle)||requests.size()>kVehicleMaxSeatRequests||!vehicleDetail::tickOk(s.initialized,s.lastTick,tick))return report;
    std::array<int64_t,kVehicleMaxSeats> who{};auto at=s.occupants.begin();
    for(std::size_t i=0;i<d.seats.size()&&at!=s.occupants.end();++i)if(at->first==d.seats[i].id){if(at->second<=0)return report;who[i]=at->second;++at;}
    if(at!=s.occupants.end())return report; // a seat that is not there
    const std::array<Real,7> given{vehicle.position.x,vehicle.position.y,vehicle.position.z,vehicle.yaw,requests.empty()?Real{}:vehicle.velocity.length(),d.maxEnterSpeed,d.maxExitSpeed};
    std::array<int64_t,3> words{s.team,s.lastRequest,s.locked};auto& told=room.row();fledge::Room<Vec3,kVehicleMaxSeatRequests> places;
    struct Asked {Vec3 point;std::remove_reference_t<Clear>& clear;} asked{{},clear};
    fledge::stepSeats<Real>(seats,given,std::span(who).first(d.seats.size()),words,fledge::memoryOf(requests),fledge::inPlace<Real,3>(asked.point.x),&asked,
        [](void* p,int64_t actor){auto& a=*static_cast<Asked*>(p);return bool(a.clear(Vec3(a.point),actor));},{reinterpret_cast<Real*>(places.data()),3*requests.size()},told);
    if(told.empty())return report;
    auto& out=report.emplace();s.team=words[0];s.lastRequest=words[1];s.locked=words[2]!=0;s.lastTick=tick;s.initialized=true;
    const int64_t* v=told.data()+1;out.events.reserve(std::size_t(told[0]));
    for(auto n=told[0];n>0;--n,v+=4)out.events.push_back({VehicleEventKind(v[0]),v[1],v[2],v[3]});
    const auto left=std::size_t(told.data()+told.size()-v)/2;for(std::size_t i=0;i<left;++i,v+=2)out.exits.push_back({v[0],v[1],places[i]});
    if(!out.events.empty())for(std::size_t i=0;i<d.seats.size();++i){const auto id=d.seats[i].id;if(who[i])s.occupants[id]=who[i];else s.occupants.erase(id);}
    return report;
}
}
