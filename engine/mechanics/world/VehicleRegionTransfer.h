// Generic vehicle/occupant atomic region transfer policy. Uses the ONE
// vehicles::VehicleDrive/VehicleOccupant ECS model; no alternative car store.
#pragma once
#include "engine/vehicles/Vehicles.h"
#include "RegionEcsBridge.h"
#include "RegionRest.h"
#include <algorithm>
#include <cstdint>
#include <functional>
#include <set>
#include <span>
#include <string>
#include <vector>

namespace nemi::world {

// Some hosts store a seat's actor as an integer slot rather than ECS Entity.
// Supply one mapping at the host boundary; never cast a seat number to Entity.
using SeatEntityResolver = std::function<Entity(int64_t)>;

struct VehicleRegionGroup {
    Entity vehicle=kNullEntity;
    std::vector<Entity> members; // includes vehicle and every known occupant, sorted
};

class VehicleRegionTransfer {
    static bool fail(std::string* error,const char* reason){
        if(error)*error=reason;
        return false;
    }
public:
    // Read-only discovery: no ECS mutation and no RNG/renderer access.
    // All occupants must be resolved, live and unambiguously associated with
    // the same vehicle. Refuse missing or stale links rather than dropping an
    // occupant when crossing a streaming border.
    static bool gather(const World& world,Entity vehicle,
                       const SeatEntityResolver& resolveSeat,
                       VehicleRegionGroup& output,std::string* error=nullptr) {
        if(!world.alive(vehicle))
            return fail(error,"vehicle entity is dead");
        const auto* drive=world.tryGetConst<vehicles::VehicleDrive>(vehicle);
        if(!drive)return fail(error,"entity is not a shared VehicleDrive");
        if(!resolveSeat && !drive->seats.occupants.empty())
            return fail(error,"seat mapping is required for occupied vehicle");
        if(drive->driver.valid() && !world.alive(drive->driver))
            return fail(error,"vehicle driver is stale");
        // Handle and one more; 0 if it does not say it sits in a car.
        const auto rides=[&](Entity e)->uint64_t {
            const auto* seat=world.tryGetConst<vehicles::VehicleOccupant>(e);
            return seat?vehicle.packed()+(seat->vehicle==vehicle?1:2):0;
        };
        const bool driven=drive->driver.valid();
        std::vector<RegionSeat> seats;
        for(const auto& [seat,actor]:drive->seats.occupants){
            const Entity e=seat>0&&actor>0?resolveSeat(actor):kNullEntity;
            const bool there=e.valid()&&world.alive(e);
            seats.push_back({seat,actor,there?e.packed()+1:0,there?rides(e):0});
        }
        // Those who say they sit in a car, so that nobody is left out by a
        // stale seat manifest or host lookup.
        std::vector<RegionTie> riders;
        world.eachExistingConst<vehicles::VehicleOccupant>([&](Entity e,const vehicles::VehicleOccupant& o){
            riders.push_back({e.packed(),o.vehicle.packed()});
        });
        std::vector<uint64_t> crew;
        if(const char* why=regionCrew(vehicle.packed(),driven?drive->driver.packed()+1:0,driven?rides(drive->driver):0,seats,riders,crew))
            return fail(error,why);
        std::vector<Entity> members;
        members.reserve(crew.size());
        for(const uint64_t who:crew)members.push_back(Entity::fromPacked(who));
        VehicleRegionGroup result;
        result.vehicle=vehicle;
        result.members=std::move(members);
        output=std::move(result);
        return true;
    }

    // Admission at the parking barrier. Seat actor IDs are owned by the
    // host. Pending requests cannot be parked: the drive codec omits them.
    static bool mayPark(const World& world,std::span<const Entity> members,
                        const SeatEntityResolver& resolveSeat) {
        std::set<uint64_t> group;
        for(Entity e:members)group.insert(e.packed());
        auto inside=[&](Entity e){return group.contains(e.packed());};
        bool closed=true;
        world.eachExistingConst<vehicles::VehicleDrive>([&](Entity car,const vehicles::VehicleDrive& drive){
            if(!closed)return;
            if(inside(car)){
                VehicleRegionGroup occupied;
                closed=drive.requests.empty() && gather(world,car,resolveSeat,occupied) &&
                    std::all_of(occupied.members.begin(),occupied.members.end(),inside);
                return;
            }
            if(inside(drive.driver)){closed=false;return;}
            auto outside=[&](int64_t actor){
                Entity e=resolveSeat ? resolveSeat(actor) : kNullEntity;
                return world.alive(e) && !inside(e);
            };
            for(const auto& [seat,actor]:drive.seats.occupants){
                (void)seat;
                if(!outside(actor)){closed=false;return;}
            }
            for(const auto& request:drive.requests)
                if(!outside(request.actor)){closed=false;return;}
        });
        for(Entity e:members){
            const auto* passenger=world.tryGetConst<vehicles::VehicleOccupant>(e);
            if(passenger && (!inside(passenger->vehicle) ||
                             !world.tryGetConst<vehicles::VehicleDrive>(passenger->vehicle)))return false;
        }
        return closed;
    }

    // Requires each member to have RegionStableIdentity + an authoritative position and to
    // belong to expected region. RegionEcsBridge validates ALL before changing
    // any owner; caller separately gates destination collision/nav readiness.
    static bool transfer(const World& world,RegionEntityLedger& ledger,
                         Entity vehicle,const SeatEntityResolver& resolveSeat,
                         Cell expected,Cell destination,
                         const RegionPositionReader& position,
                         std::string* error=nullptr) {
        VehicleRegionGroup group;
        if(!gather(world,vehicle,resolveSeat,group,error))return false;
        return RegionEcsBridge::transferGroup(
            world,ledger,std::span<const Entity>(group.members),
            expected,destination,position,error);
    }
    // Existing Transform-only owners keep their source and simulation format.
    static bool transfer(const World& world,RegionEntityLedger& ledger,
                         Entity vehicle,const SeatEntityResolver& resolveSeat,
                         Cell expected,Cell destination,
                         std::string* error=nullptr) {
        return transfer(world,ledger,vehicle,resolveSeat,expected,destination,
                        regionTransformPosition,error);
    }
};

} // namespace nemi::world
