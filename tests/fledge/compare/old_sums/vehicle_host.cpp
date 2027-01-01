// Compare ordered dispatch, component bytes and both world hash layouts.
#include "engine/vehicles/VehicleSystems.h"
#include "engine/core/Archive.h"
#include "engine/core/Hash.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>
using namespace nemi;
namespace v = nemi::vehicles;
namespace lm = nemi::lib::mechanics;
using D = v::VehicleDrive;
struct Systems {
    struct Tick { World& world; std::vector<int>& log; };
    static bool active(Tick t, Entity e, const D&) { t.log.push_back(10+e.index); return true; }
    static bool controllable(Tick, Entity, const D&) { return true; }
    static bool botPedals(Tick t, Entity e, const D&, lm::VehicleInput&) { t.log.push_back(20+e.index); return false; }
    static bool driverPedals(Tick t, Entity e, const D&, lm::VehicleInput& input) {
        t.log.push_back(30+e.index); input.throttle=1_fx; return true;
    }
    static lm::VehicleInput parked(Tick, Entity, const D&) { return {}; }
    static lm::VehicleContacts ground(Tick, Entity, const D&) { return {}; }
    static void sweep(Tick, Entity e, D&, const lm::VehicleStepResult&, auto apply) {
        if (e.index==0) apply(v::VehicleSweep{true,7_fx,{{v::VehicleHit::Crash,{2,0},6_fx},{v::VehicleHit::RunOver,{3,0},6_fx}}});
    }
    static void damage(Tick t, Entity e, Real amount, Entity by, uint8_t owner) {
        t.log.push_back(40+e.index);
        t.log.push_back(owner);
        t.log.push_back(amount.toInt());
        if (e.index==2) {
            t.world.remove<D>(e);
            v::driveOf(t.world,by)->player=9;
        }
    }
    static void stepped(Tick t, Entity e, D&, const lm::VehicleStepResult&) { t.log.push_back(50+e.index); }
    static void placed(Tick t, Entity e, D& d) { t.log.push_back(60+e.index); d.deck=2; }
};

// This check also links alone against the native architecture's Fledge
// library, without rebuilding a whole match for the other CPU.
static void sticks() {
    Hasher h;
    v::DriveRules rules;
    const lm::VehicleState state{};
    for (auto mode:{v::DriveControls::Tank,v::DriveControls::Stick}) {
        rules.controls=mode;
        for (int i=-8;i<=8;++i) {
            const auto input=v::stickPedals(rules,{Real::fromRatio(i,16),Real::fromRatio(3,4),true},state);
            h.fx(input.throttle);
            h.fx(input.brake);
            h.fx(input.steer);
            NEMI_TEST_CHECK(input.handbrake);
        }
    }
    std::printf("%lld\n",(long long)h.value());
}

int main() {
#ifndef NEMI_STICK_ONLY
    World w;
    const auto a=w.create(), b=w.create(), c=w.create(), sleeping=w.create(), driver=w.create();
    v::DriveRules rules;
    rules.vehicles.emplace_back();
    for (auto e : {sleeping,c,b,a}) v::addVehicle(w,e,rules.vehicles[0],{},{});
    auto& d=*v::driveOf(w,a);
    v::driveOf(w,sleeping)->controller.initialized=true;
    NEMI_TEST_CHECK(v::setAutopilot(w,a,{1_fx}) && v::setLocked(w,a,true));
    v::seatDriver(w,a,d,driver,4,91);
    v::VehicleFrames frames;
    frames.emplace(Entity{0,1}).input.steer=1_fx;
    frames.emplace(b).input.brake=1_fx;
    std::vector<int> log;
    v::stepVehicles<Systems>({w,log},rules,7,Real::fromRatio(1,20),frames,nullptr);
    for (auto x:log) std::printf("%d ",x);
    std::puts("");
    auto& o=w.get<v::VehicleOccupant>(driver);
    NEMI_TEST_CHECK(o.deck==2 && o.speed==v::speedOf(w,a) && v::vehicleOf(w,driver)==a);
    NEMI_TEST_CHECK(frames.get(0).input.throttle==1_fx && frames.get(1).input.brake==1_fx);
    std::string bytes;
    Archive out(&bytes);
    for (auto e:v::vehicleEntities(w)) {
        auto& current=*v::driveOf(w,e);
        NEMI_TEST_CHECK(v::valid(current));
        v::io(out,current);
    }
    v::io(out,o);
    Hasher h;
    v::hashVehicles(w,h,false);
    std::printf("%lld ",(long long)h.value());
    v::hashVehicles(w,h,true);
    std::printf("%lld ",(long long)h.value());
    for (unsigned char b:bytes) h.u32(b);
    std::printf("%zu %lld\n",bytes.size(),(long long)h.value());
    auto& q=*v::driveOf(w,b);
    q.seats.occupants={{7,21},{1,22}};
    q.seats.team=2;
    q.seats.lastRequest=67;
    q.seats.lastTick=4;
    q.seats.initialized=true;
    q.seats.locked=true;
    q.pilot.pitch=1_fx;
    NEMI_TEST_CHECK(v::valid(q));
    std::string occupied;
    Archive write(&occupied);
    v::io(write,q);
    Archive read(occupied);
    D restored;
    v::io(read,restored);
    NEMI_TEST_CHECK(read.ok() && restored.seats.occupants==q.seats.occupants);
    v::hashVehicles(w,h,true);
    for (unsigned char x:occupied) h.u32(x);
    std::printf("%zu %lld\n",occupied.size(),(long long)h.value());
    restored.seats.occupants[1]=21;
    NEMI_TEST_CHECK(!v::valid(restored));
    q.deck=-2;
    NEMI_TEST_CHECK(!v::valid(q));
#endif
    sticks();
}
