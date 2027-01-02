// VehicleRules.cpp output, including error strings and JsonAccessLog order.
#include "engine/vehicles/Vehicles.h"
#include "engine/core/Hash.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>

using namespace nemi;
namespace v = nemi::vehicles;

static void fields(Hasher& h, const v::DriveRules& r) {
    h.u32(r.enabled);
    h.u32(uint32_t(r.controls));
    for (auto v:{r.metersPerCell,r.enterRange,r.exitSpeed,r.wreckDamage,r.doorSeconds,
                 r.crashMinSpeed,r.crashDamage,r.restitution,r.runOverMinSpeed,r.runOverDamage}) h.fx(v);
    h.u32(r.doorTicks);
    h.u32(r.surfaces.surfaces.size());
    for (const auto& s:r.surfaces.surfaces) {
        h.i64(s.id); h.str(s.name); h.fx(s.grip); h.fx(s.rolling);
    }
    h.u32(r.vehicles.size());
    for (const auto& car:r.vehicles) {
        NEMI_TEST_CHECK(r.type(car.type)==&car);
        h.i64(car.type);
        for (auto f:{car.length,car.width,car.seats.maxEnterSpeed,car.seats.maxExitSpeed}) h.fx(f);
        const auto& w=car.def.wheeled;
        for (auto f:{w.mass,w.cgHeight,w.idleRpm,w.redlineRpm,w.shiftUpRpm,w.shiftDownRpm,
                     w.friction,w.suspension.stiffness,w.suspension.damping,w.suspension.travel}) h.fx(f);
        h.u32(w.automatic); h.u32(w.shiftTicks);
        h.u32(w.gears.size());
        for (auto f:w.gears) h.fx(f);
    }
    NEMI_TEST_CHECK(!r.type(-1) && !r.type(0) && !r.type(INT64_MAX));
}

int main() {
    const v::VehicleType car;
    const v::VehicleDrive drive;
    const v::VehicleHit hit;
    const v::VehicleFrame frame;
    NEMI_TEST_CHECK(car.type==0 && car.length==1_fx && car.width==Real::fromRatio(1,2));
    NEMI_TEST_CHECK(car.seats.maxEnterSpeed==2_fx && car.seats.maxExitSpeed==3_fx);
    NEMI_TEST_CHECK(drive.deck==-1 && !drive.driver.valid() && !drive.locked && !drive.autopilot);
    NEMI_TEST_CHECK(hit.kind==v::VehicleHit::Crash && !hit.victim.valid() && hit.speed==Real{});
    NEMI_TEST_CHECK(frame.contacts.grip==1_fx && frame.contacts.grounded && frame.input.throttle==Real{});
    Hasher results,reads;
    for (const auto text:{
        R"(null)",
        R"([])",
        R"({})",
        R"({"vehicles":{"sedan":{},"bus":{"length":8,"width":8},"sedan":{"length":4}}})",
        R"({"vehicles":{"sedan":{},"sedan":{"length":9}}})",
        R"({"vehicles":{"sedan":{"width":"wide","length":false,"wheeled":false}},"controls":1})",
        R"({"controls":"stick","metersPerCell":2.5,"enterRange":0,"exitSpeed":9,"wreckDamage":17,"doorTime":0.75,"crash":{"damage":6,"restitution":1,"minSpeed":0},"runOver":{"minSpeed":2,"damage":4},"surfaces":{"ice":{"gripMilli":321},"brick":{"rollingMilli":2750}},"vehicles":{"sedan":{"wheeled":{"massMilli":1250000,"gearsMilli":[3200,2100,850],"automatic":false,"shiftTicks":21,"suspension":{"stiffness":35000,"dampingMilli":4500000,"travelMilli":350}}}}})",
        R"({"vehicles":{"bus":{"wheeled":{"gearsMilli":[1,1]}}}})",
        R"({"vehicles":{"bus":{"wheeled":{"fake":[{"key":1}]}}}})",
        R"({"vehicles":{"unknown":{}}})",
        R"({"vehicles":{"sedan":{"width":2}}})",
        R"({"vehicles":{"bus":{"length":0}}})",
        R"({"vehicles":{"sedan":{"width":-1}}})",
        R"({"vehicles":{"sedan":{"wheeled":{"massMilli":0}}}})",
        R"({"vehicles":{"sedan":{"wheeled":{"idleRpm":5000}}}})",
        R"({"vehicles":{"bus":null}})",
        R"({"vehicles":[]})",
        R"({"controls":"hover"})",
        R"({"surfaces":[]})",
        R"({"surfaces":{"ice":{"gripMilli":4001}}})",
        R"({"crash":{"restitution":1.1}})",
        R"({"crash":{"restitution":-1}})",
        R"({"runOver":{"damage":-1}})",
        R"({"metersPerCell":0})",
        R"({"enterRange":-1})",
        R"({"doorTime":-2})",
        R"({"exitSpeed":-1})",
        R"({"wreckDamage":-1})",
        R"({"metersPerCell":1e3})"
    }) {
        const auto d=Json::parse(text);
        JsonAccessLog seen;
        Json::setAccessLog(&seen);
        try {
            auto r=v::parseDriving(d,{"sedan","bus","sedan"});
            fields(results,r);
            std::printf("ok %zu ",r.vehicles.size());
        } catch (const std::exception& e) {
            results.str(e.what());
            std::printf("%s ",e.what());
        }
        Json::setAccessLog(nullptr);
        reads.u32(seen.iterated.size());
        for (const auto& k:seen.keys) reads.str(k.second);
        for (const auto& x:seen.defaults) { reads.str(x.key); reads.str(x.def); }
        std::printf("%lld %lld\n",(long long)results.value(),(long long)reads.value());
    }
}
