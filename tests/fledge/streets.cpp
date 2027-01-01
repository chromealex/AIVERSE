// Vehicles and streets over the Fledge rules (vehicle.fdg, traffic.fdg) end in the same bits as with the C++ that they took the place of. The
// digests come from that C++, the second of each pair for builds with floating point.
#include "engine/core/HashPrimitives.h"
#include "engine/mechanics/Traffic.h"
#include "engine/mechanics/VehicleControllers.h"
#include <cstdio>
#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {

uint64_t state, sum;
int failures = 0;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
// In thousandths.
Real part(int64_t low, int64_t high) { return Real::fromRatio(pick(low, high), 1000); }

void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(Real v) { add(v.bits()); }
void add(Vec2 v) { add(v.x); add(v.y); }

void expect(const char* what, uint64_t fixed, uint64_t floating) {
    const uint64_t want = NEMI_NUMERIC_FLOAT ? floating : fixed;
    if (sum != want) {
        std::printf("%s: 0x%llx, not 0x%llx\n", what, (unsigned long long)sum, (unsigned long long)want);
        ++failures;
    }
    sum = 0;
}

// compare/vehicle_rides.py checks these against pre-port C++ on each Mac CPU.
// Use the same scalar libm calls as Fledge. An optimized arm64 C++ build
// can also combine sin and cos, which changes low bits (FixedMath.h).
constexpr uint64_t driveFloat(int index, uint64_t original) {
#if defined(__APPLE__) && TARGET_OS_OSX && defined(__arm64__)
    constexpr uint64_t values[] = {0xd3fa46f7c68007cf, 0x569a1f403a571a10, 0x7c665d59ca34b01e,
                                   0x91782343ce1afcb4, 0xdea5cd96897c5c1b, 0xc39b69a4c0d25fd9};
    (void)original;
    return values[index];
#elif defined(__APPLE__) && TARGET_OS_OSX && defined(__x86_64__)
    constexpr uint64_t values[] = {0xba5b9cc140fac474, 0xabd6a250f2a9b11d, 0x18a4a9f6921ee087,
                                   0x4861870fd1978726, 0x9e56356b195e9a54, 0xc0909ac584367f20};
    (void)original;
    return values[index];
#else
    (void)index;
    return original;
#endif
}

void ride(VehicleKind kind, bool springs, bool manual) {
    VehicleControllerDef def;
    def.kind = kind;
    if (springs) def.wheeled.suspension = {Real::fromInt(60000), Real::fromInt(4000), Real::fromRatio(1, 5), Real::fromInt(10), Real::fromInt(8000)};
    def.wheeled.automatic = !manual;
    auto car = makeVehicleState(def, {Real::fromInt(3), Real::fromInt(1), Real::fromInt(-7)}, Real::fromRatio(9, 8));
    VehicleInput in;
    VehicleContacts under;
    for (uint32_t tick = 1; tick <= 3000; ++tick) {
        if (tick % 17 == 1) {
            in = {pick(0, 2) ? part(0, 1000) : Real{}, pick(0, 2) ? Real{} : part(0, 1000), part(-1000, 1000), part(-300, 1000), part(-1000, 1000), part(-1000, 1000)};
            in.handbrake = pick(0, 6) == 0;
        }
        in.shiftUp = pick(0, 30) == 0;
        in.shiftDown = pick(0, 60) == 0;
        if (tick % 90 == 0) {
            under.grounded = pick(0, 3) != 0;
            under.groundHeight = part(-400, 400);
            under.groundNormal = {part(-100, 100), part(950, 1000), part(-100, 100)};
            under.wheels.clear();
            if (kind == VehicleKind::Wheeled && pick(0, 1))
                for (int i = 0; i < 4; ++i) under.wheels.push_back({pick(0, 4) != 0, part(300, 1500), part(0, 3000), part(-100, 100), i});
        }
        const auto done = stepVehicle(def, car, tick, Real::fromRatio(1, 60), in, under);
        if (!done) { ++failures; return; }
        for (const auto& e : done->events) { add(uint64_t(e.kind)); add(uint64_t(e.value)); }
        for (const auto& w : done->telemetry.wheels) { add(w.load); add(w.latForce); add(w.slip); }
        for (const Real v : {car.position.x, car.position.y, car.position.z, car.yaw, car.pitch, car.roll, car.sink, done->forwardSpeed}) add(v);
    }
    if (stepVehicle(def, car, 3000, Real::fromRatio(1, 60), in, under)) ++failures; // not twice in a tick
}

void streets() {
    const int wide = 90, high = 70;
    std::vector<uint8_t> road(size_t(wide * high)), walk(road.size());
    for (int i = 0; i < 9; ++i) {
        const bool along = i % 2 == 0;
        const int at = int(pick(0, (along ? high : wide) - 5)), size = int(pick(1, 5));
        for (int k = at; k < at + size; ++k)
            for (int n = 0; n < (along ? wide : high); ++n) road[size_t(along ? k * wide + n : n * wide + k)] = 1;
    }
    TrafficNetConfig rules;
    rules.parkingLanes = 1;
    const TrafficNet net = buildTrafficNet(wide, high, road, rules);
    for (const auto& p : net.pieces) for (const int v : {int(p.axis), p.along0, p.along1, p.across0, p.across1, p.lanes, p.junction[0], p.junction[1]}) add(uint64_t(int64_t(v)));
    for (const auto& j : net.junctions) for (const int v : {j.x0, j.z0, j.x1, j.z1, j.piece[0], j.piece[1], j.piece[2], j.piece[3], int(j.signal)}) add(uint64_t(int64_t(v)));
    for (size_t i = 0; i < road.size(); ++i) { add(uint64_t(int64_t(net.pieceAt[i]))); add(uint64_t(int64_t(net.junctionAt[i]))); walk[i] = pick(0, 3) != 0; }
    TrafficWalkSearch search;
    std::vector<int32_t> way, steps, before;
    for (int i = 0; i < 40; ++i) {
        const int from = int(pick(0, wide * high - 1)), to = int(pick(0, wide * high - 1));
        add(uint64_t(trafficWalkRoute(wide, high, walk, from, to, search, way)));
        for (const int32_t c : way) add(uint64_t(c));
        trafficWalkField(wide, high, walk, from, steps, before, 40);
        for (const int32_t s : steps) add(uint64_t(int64_t(s)));
    }
}

void driving() {
    TrafficNet net;
    for (int i = 0; i < 40; ++i) {
        TrafficPiece road;
        Vec2 at{part(-9000, 9000), part(-9000, 9000)};
        for (int k = 0; k < 12; ++k) {
            const Vec2 step{part(-2000, 3000), part(-2000, 3000)};
            road.at.push_back(road.len);
            road.line.push_back(at);
            if (k < 11) { at = at + step; road.len += step.length(); }
        }
        road.median = part(0, 900);
        Vec2 car = road.line[0] + Vec2{part(-900, 900), part(-900, 900)};
        Real yaw = part(-1000, 1000), speed = part(0, 9000);
        std::vector<Vec2> route = trafficLaneCurve(net, road, 1, 0, Real{});
        trafficCurve(car, at, {part(-9000, 9000), part(-9000, 9000)}, 7, route);
        for (const Vec2 p : route) add(p);
        for (int k = 0; k < 30; ++k) {
            const Vec2 to = trafficPursuit(car, route, part(100, 9000));
            const auto in = trafficDriverInput({}, yaw, speed, car, to, part(0, 15000));
            add(to); add(in.steer); add(in.throttle); add(in.brake); add(uint64_t(in.handbrake));
            add(trafficAlongOf(road, car)); add(trafficAcrossOf(road, car));
            car = car + Vec2{part(-500, 900), part(-500, 900)};
            yaw = part(-1000, 1000);
            speed = part(-300, 15000);
        }
    }
}

} // namespace

int main() {
    state = 1; ride(VehicleKind::Wheeled, false, false); expect("car", 0xede0571ec9d70499, driveFloat(0, 0xc855cedd573d9342));
    state = 2; ride(VehicleKind::Wheeled, true, false); expect("car on springs", 0xf387a8939e590874, driveFloat(1, 0xc7ada49956f2bd51));
    state = 3; ride(VehicleKind::Wheeled, true, true); expect("car with gears by hand", 0x871286dc2acee21a, driveFloat(2, 0x55217f188b3d630a));
    state = 4; ride(VehicleKind::Tracked, false, false); expect("tracks", 0x4946f200c073dcec, driveFloat(3, 0x425c60e228675bd6));
    state = 5; ride(VehicleKind::Hover, false, false); expect("hovercraft", 0x3c0533fabf9b2d54, driveFloat(4, 0x2dcee5ba99c43321));
    state = 6; ride(VehicleKind::Flight, false, false); expect("aircraft", 0xd5256ab57cd05ff3, driveFloat(5, 0x3bcb9cad7beb2c6e));
    state = 7; streets(); expect("streets", 0x58985492899ebad3, 0x58985492899ebad3);
    state = 8; driving(); expect("driving", 0xf977cecacff984ca, 0xdfb7235756d61fe3);
    if (!failures) std::puts("vehicles and streets over Fledge: PASS");
    return failures != 0;
}
