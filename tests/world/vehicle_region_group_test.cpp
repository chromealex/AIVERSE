#include "engine/mechanics/world/VehicleRegionTransfer.h"
#include "tests/AlwaysCheck.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace nemi;
namespace w=nemi::world;
namespace vs=nemi::vehicles;

namespace {
constexpr w::Cell first{0,0,0},next{1,0,0},far{2,0,0};
struct Fixture {
    World world;
    w::RegionEntityLedger ledger;
    Entity car=kNullEntity,driver=kNullEntity,passenger=kNullEntity,otherCar=kNullEntity;
    std::map<int64_t,Entity> slots;
    Fixture() {
        car=world.create();
        driver=world.create();
        passenger=world.create();
        otherCar=world.create();
        for(Entity e:{car,driver,passenger,otherCar}) {
            world.add<Transform>(e,Transform{});
        }
        NEMI_TEST_CHECK(w::RegionEcsBridge::bindNew(world,ledger,car,1,first));
        NEMI_TEST_CHECK(w::RegionEcsBridge::bindNew(world,ledger,driver,2,first));
        NEMI_TEST_CHECK(w::RegionEcsBridge::bindNew(world,ledger,passenger,3,first));
        NEMI_TEST_CHECK(w::RegionEcsBridge::bindNew(world,ledger,otherCar,4,first));
        vs::VehicleDrive drive;
        drive.driver=driver;
        drive.seats.occupants={{10,101},{20,102}};
        world.add<vs::VehicleDrive>(car,drive);
        vs::VehicleOccupant d;
        d.vehicle=car;
        world.add<vs::VehicleOccupant>(driver,d);
        slots[101]=driver;
        slots[102]=passenger;
    }
    w::SeatEntityResolver resolver()const {
        return [this](int64_t slot)->Entity {
            const auto it=slots.find(slot);
            return it==slots.end()?kNullEntity:it->second;
        };
    }
};
void parkingRequiresClosedVehicleGroup() {
    Fixture f;
    const std::array full{f.car,f.driver,f.passenger};
    const std::array partial{f.car,f.driver};
    const std::array passengerOnly{f.passenger};
    auto allows=[&](std::span<const Entity> group){
        return w::VehicleRegionTransfer::mayPark(f.world,group,f.resolver());
    };
    NEMI_TEST_CHECK(allows(full));
    NEMI_TEST_CHECK(!allows(partial));
    NEMI_TEST_CHECK(!allows(passengerOnly));
    auto& drive=f.world.get<vs::VehicleDrive>(f.car);
    drive.requests.emplace_back().actor=102;
    NEMI_TEST_CHECK(!allows(full));
    drive.requests.clear();
    vs::VehicleDrive pending;
    pending.requests.emplace_back().actor=102;
    f.world.add<vs::VehicleDrive>(f.otherCar,pending);
    NEMI_TEST_CHECK(!allows(full));
    f.world.remove<vs::VehicleDrive>(f.otherCar);
    NEMI_TEST_CHECK(allows(full));
    f.slots.erase(102);
    NEMI_TEST_CHECK(!allows(full));
}

void groupingAndTransfer() {
    Fixture f;
    std::string reason;
    w::VehicleRegionGroup group;
    NEMI_TEST_CHECK(w::VehicleRegionTransfer::gather(
        f.world,f.car,f.resolver(),group,&reason));
    NEMI_TEST_CHECK(group.vehicle==f.car);
    NEMI_TEST_CHECK(group.members.size()==3);
    NEMI_TEST_CHECK(std::find(group.members.begin(),group.members.end(),f.car)!=group.members.end());
    NEMI_TEST_CHECK(std::find(group.members.begin(),group.members.end(),f.driver)!=group.members.end());
    NEMI_TEST_CHECK(std::find(group.members.begin(),group.members.end(),f.passenger)!=group.members.end());
    const auto before=f.ledger.lastRevision();
    NEMI_TEST_CHECK(w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),first,next,&reason));
    NEMI_TEST_CHECK(f.ledger.lastRevision()==before+3);
    NEMI_TEST_CHECK(f.ledger.activeIn(next)==std::vector<uint64_t>({1,2,3}));
    NEMI_TEST_CHECK(f.ledger.activeIn(first)==std::vector<uint64_t>({4}));
    NEMI_TEST_CHECK(!w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),first,far,&reason));
    NEMI_TEST_CHECK(f.ledger.activeIn(next)==std::vector<uint64_t>({1,2,3}));
    NEMI_TEST_CHECK(w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),next,far,&reason));
}
void failuresAreAtomic() {
    Fixture f;
    std::string reason;
    const auto baseline=f.ledger.lastRevision();
    auto* drive=f.world.tryGet<vs::VehicleDrive>(f.car);
    NEMI_TEST_CHECK(drive);
    f.slots.erase(102); // unresolved passenger
    NEMI_TEST_CHECK(!w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),first,next,&reason));
    NEMI_TEST_CHECK(f.ledger.lastRevision()==baseline);
    f.slots[102]=f.passenger;
    drive->seats.occupants[30]=101; // duplicate seat identity
    NEMI_TEST_CHECK(!w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),first,next,&reason));
    NEMI_TEST_CHECK(f.ledger.lastRevision()==baseline);
    drive->seats.occupants.erase(30);
    vs::VehicleOccupant other;
    other.vehicle=f.otherCar;
    f.world.add<vs::VehicleOccupant>(f.passenger,other);
    NEMI_TEST_CHECK(!w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),first,next,&reason));
    NEMI_TEST_CHECK(f.ledger.lastRevision()==baseline);
    f.world.remove<vs::VehicleOccupant>(f.passenger);
    // Missing stable region binding (the seat is live but not part of W1)
    f.world.remove<w::RegionStableIdentity>(f.passenger);
    NEMI_TEST_CHECK(!w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),first,next,&reason));
    NEMI_TEST_CHECK(f.ledger.lastRevision()==baseline);
    f.world.add<w::RegionStableIdentity>(f.passenger,w::RegionStableIdentity{3});
    f.world.add<w::RegionDormant>(f.driver,w::RegionDormant{});
    NEMI_TEST_CHECK(!w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),first,next,&reason));
    NEMI_TEST_CHECK(f.ledger.lastRevision()==baseline);
    f.world.remove<w::RegionDormant>(f.driver);
    NEMI_TEST_CHECK(w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),first,next,&reason));
}
void backwardsReferencesNotLost() {
    Fixture f;
    std::string reason;
    // Other seat backlinks may be present even before a host resolves them
    // in the typed seat manifest. They must not be silently left behind.
    auto extra=f.world.create();
    f.world.add<Transform>(extra,Transform{});
    NEMI_TEST_CHECK(w::RegionEcsBridge::bindNew(f.world,f.ledger,extra,5,first));
    vs::VehicleOccupant back;
    back.vehicle=f.car;
    f.world.add<vs::VehicleOccupant>(extra,back);
    w::VehicleRegionGroup group;
    NEMI_TEST_CHECK(w::VehicleRegionTransfer::gather(
        f.world,f.car,f.resolver(),group,&reason));
    NEMI_TEST_CHECK(group.members.size()==4);
    NEMI_TEST_CHECK(w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),first,next,&reason));
    NEMI_TEST_CHECK(f.ledger.find(5)->owner==next);
    // A stale seat mapping must fail instead of dropping the passenger.
    // Destroying an Entity removes its backlinks from ECS automatically,
    // so use a slot that still references a destroyed passenger.
    f.world.destroy(f.passenger);
    NEMI_TEST_CHECK(!w::VehicleRegionTransfer::transfer(
        f.world,f.ledger,f.car,f.resolver(),next,far,&reason));
    NEMI_TEST_CHECK(f.ledger.find(1)->owner==next);
    NEMI_TEST_CHECK(f.ledger.find(5)->owner==next);
}
}
int main() {
    parkingRequiresClosedVehicleGroup();
    groupingAndTransfer();
    failuresAreAtomic();
    backwardsReferencesNotLost();
    std::cout<<"PASS vehicle region atomic occupancy groups, bad links and dormant refusal\n";
}
