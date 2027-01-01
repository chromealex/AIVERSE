// Also compiles against the pre-port header from 0b47585e98^.
#include "engine/mechanics/VehicleControllers.h"
#include <cstdio>
#include <cstdlib>

using namespace nemi;
using namespace nemi::lib::mechanics;

static uint64_t sum = 14695981039346656037ull;
static void word(uint64_t x) { sum = (sum ^ x) * 1099511628211ull; }
static void number(Real x) { word(x.bits()); }
static Real n(int x) { return Real::fromInt(x); }
static Vec3 xyz(int x, int y, int z) { return {n(x), n(y), n(z)}; }

int main() {
    VehicleControllerDef d;
    word(valid(d.wheeled)); word(valid(d.tracked)); word(valid(d.hover)); word(valid(d.flight));
    d.wheeled.gears.resize(17);
    d.tracked.trackWidth = {};
    d.hover.turnRate = n(11);
    d.flight.recoverSpeed = {};
    word(valid(d.wheeled)); word(valid(d.tracked)); word(valid(d.hover)); word(valid(d.flight));
    d = {};
    for (int kind = 0; kind < 4; ++kind) {
        d.kind = VehicleKind(kind);
        auto s = makeVehicleState(d, xyz(1,2,-3), n(0));
        setVehicleBody(s, {n(1), n(2), n(0), n(4), n(0), n(6)});
        for (auto v : {s.sink,s.airspeed,s.pitch,s.trackLeft,s.roll,s.trackRight}) number(v);
        s.initialized = true;
        s.gear = 4;
        s.lastTick = 10;
        s.shiftUntil = 612;
        word(valid(s));
        respawnVehicle(d,s,xyz(0,0,1),n(0));
        word(valid(s)); word(s.lastTick); word(s.gear); number(s.rpm);
        s.velocity = xyz(-3,4,5);
        number(vehicleResolveCollision(s,xyz(0,1,2),xyz(1,0,0),n(3)));
        number(s.velocity.x); number(vehicleForwardSpeed(s));
        VehicleState b;
        b.velocity = xyz(9,0,0);
        number(vehicleResolvePair(s,b,xyz(1,0,0),Real::fromRatio(1,2),n(1),n(3)));
        number(s.velocity.x); number(b.velocity.x);
        respawnVehicle(d,s,xyz(0,0,0),n(0));
        VehicleInput in;
        in.throttle = Real::fromRatio(1,2);
        for (uint32_t t = 11; t <= 34; ++t) {
            const auto step = stepVehicle(d,s,t,Real::fromRatio(1,60),in,{});
            if (!step) std::abort();
            number(s.position.y); number(s.position.z); number(s.rpm);
            number(step->forwardSpeed); word(step->telemetry.wheelCount);
        }
    }
    std::printf("%llu\n", (unsigned long long)sum);
}
