// Lifts, ways through rooms, surfaces and signs of buildings: random orders and pictures give the digests that the C++ had before the move.
#include "engine/toolkit/BuildingCirculationRuntime.h"
#include "engine/toolkit/BuildingSurfacePattern.h"

#include <chrono>
#include <cmath>
#include <cstdio>

using namespace nemi::lib::systems;

namespace {

struct Digest {
    uint64_t h = 1469598103934665603ull;
    void bytes(const void* p, size_t n) {
        for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 1099511628211ull;
    }
    template <class T> void add(T v) { bytes(&v, sizeof(v)); }
    void add(const std::string& s) { bytes(s.data(), s.size()); add(uint64_t(s.size())); }
};

struct Rng {
    uint64_t x;
    uint32_t next() {
        x = x * 6364136223846793005ull + 1442695040888963407ull;
        return uint32_t(x >> 33);
    }
    int below(int n) { return int(next() % uint32_t(n)); }
};

void add(Digest& d, const BuildingLiftController& lift) {
    const auto& s = lift.snapshot();
    d.add(s.featureIndex); d.add(uint8_t(s.phase)); d.add(s.currentFloor); d.add(s.targetFloor); d.add(s.platformYmm);
    d.add(s.phaseElapsedMs); d.add(s.revision); d.add(s.passengerCount);
    const auto& p = lift.platformPose();
    d.add(p.yMm); d.add(p.revision); d.add(p.x0); d.add(p.thickness);
    d.add(buildingLiftOpenFraction(s));
}

BuildingStructureGraph building(Rng& r) {
    BuildingStructureGraph g;
    const int floors = 1 + r.below(8);
    const int rooms = 1 + r.below(4);
    for (int f = 0; f <= floors; ++f)
        for (int i = 0; i < rooms; ++i) {
            BuildingGraphRoom room;
            room.id = "room/" + std::to_string(f) + "/" + std::to_string(r.below(90) == 0 ? 0 : i);
            room.floor = uint32_t(f);
            room.y0 = float(f) * 3.1f + (r.below(60) == 0 ? .5f : 0.f);
            g.rooms.push_back(room);
        }
    const auto join = [&](std::string id, int a, int b, BuildingConnectionKind kind) {
        BuildingGraphConnection c;
        c.id = std::move(id);
        c.from = g.rooms[size_t(a)].id;
        c.to = r.below(25) ? g.rooms[size_t(b)].id : "nowhere";
        c.kind = kind;
        g.connections.push_back(c);
    };
    const int all = int(g.rooms.size());
    for (int i = 0; i < all; ++i) {
        const int name = r.below(40), other = i - i % rooms + r.below(rooms);
        if (r.below(5)) join("door/" + std::to_string(name), i, other, BuildingConnectionKind::Passage);
    }
    static const char* names[] = {"vertical/1/", "vertical/2/", "vertical/7/", "vertical/x/", "vertical//", "vertical/1234567890/", "other/1/", "vertical/2"};
    for (int f = 0; f < floors; ++f)
        for (int k = 0; k < 2; ++k) {
            const std::string id = names[r.below(3) ? r.below(3) : r.below(8)] + std::to_string(f);
            const int a = f * rooms + r.below(rooms);
            const int b = (f + 1) * rooms + r.below(rooms);
            join(id, a, b, BuildingConnectionKind(1 + r.below(8) % 3));
        }
    for (int f = 0; f < floors; ++f) {
        BuildingGraphSocket s;
        s.kind = BuildingFeatureKind::Elevator;
        s.featureIndex = 1;
        s.repeatIndex = uint32_t(r.below(50) ? f : r.below(9));
        s.y = float(f) * 3.1f + (r.below(50) == 0 ? -4.f : 0.f);
        if (r.below(40)) g.sockets.insert(g.sockets.begin() + r.below(int(g.sockets.size()) + 1), s);
    }
    for (int i = r.below(12) ? 1 : r.below(3); i > 0; --i) {
        BuildingGraphSolid s;
        s.part = BuildingGraphPart::ElevatorPlatform;
        s.featureIndex = 1;
        s.x0 = 1; s.z0 = 2; s.x1 = 3; s.z1 = 4.5f; s.y0 = .1f; s.y1 = .28f;
        g.solids.push_back(s);
    }
    return g;
}

uint64_t lifts(int runs, int& good) {
    Digest d;
    Rng r{7};
    for (int run = 0; run < runs; ++run) {
        BuildingLiftController lift, twin;
        std::string error;
        if (run % 2) {
            std::vector<int64_t> heights;
            int64_t y = r.below(3000) - 1000;
            for (int i = 2 + r.below(8); i > 0; --i) {
                heights.push_back(y);
                if (r.below(60)) y += 1 + r.below(4000);
            }
            BuildingLiftPlatformPose pose{uint32_t(r.below(9)), 5, 0, 0, 2, 2, .2f, 9};
            if (r.below(20) == 0) pose.x1 = -1.f;
            if (r.below(20) == 0) pose.thickness = r.below(2) ? 0.f : INFINITY;
            d.add(lift.initializeAuthored(heights, pose, &error));
            d.add(twin.initializeAuthored(heights, pose));
        } else {
            const BuildingStructureGraph g = building(r);
            d.add(lift.initialize(g, 1, &error));
            d.add(twin.initialize(g, 1));
            for (uint32_t f = 0; f < lift.floorCount(); ++f) d.add(*lift.floorHeightMm(f));
        }
        d.add(error);
        if (!lift.floorCount()) continue;
        ++good;
        std::vector<BuildingLiftEvent> events;
        for (int step = 0; step < 300; ++step) {
            const uint32_t floor = uint32_t(r.below(int(lift.floorCount()) + 1));
            const uint32_t here = r.below(2) ? floor : lift.snapshot().currentFloor;
            const uint32_t people = uint32_t(r.below(4));
            switch (r.below(16)) {
                case 0: d.add(lift.call(floor)); break;
                case 1: d.add(lift.board(here, people)); break;
                case 2: d.add(lift.disembark(here, people)); break;
                case 3: d.add(lift.requestDestination(floor)); break;
                case 4: d.add(r.below(4) ? false : lift.interruptClosing()); break;
                case 5: d.add(r.below(4) ? false : lift.reverseClosing()); break;
                case 6: if (r.below(6) == 0) lift.setOffline(r.below(2) != 0); break;
                case 7: {
                    const auto m = lift.takePlatformMotion();
                    d.add(bool(m));
                    if (m) { d.add(m->oldYmm); d.add(m->newYmm); d.add(m->revision); d.add(m->x1); d.add(m->featureIndex); }
                    break;
                }
                case 8: {
                    BuildingLiftSnapshot s = lift.snapshot();
                    if (r.below(9) == 0) s.phase = BuildingLiftPhase(r.below(6));
                    if (r.below(9) == 0) s.platformYmm += r.below(5) - 2;
                    if (r.below(9) == 0) s.currentFloor = r.next();
                    if (r.below(9) == 0) s.phaseElapsedMs = uint32_t(r.below(700));
                    if (r.below(9) == 0) s.passengerCount = uint32_t(r.below(10));
                    d.add(twin.canApplyReplicatedSnapshot(s));
                    d.add(twin.applyReplicatedSnapshot(s));
                    add(d, twin);
                    const auto m = r.below(3) ? std::nullopt : twin.takePlatformMotion();
                    if (m) { d.add(m->oldYmm); d.add(m->newYmm); d.add(m->revision); }
                    break;
                }
                case 9: {
                    BuildingLiftCheckpoint c;
                    d.add(lift.captureCheckpoint(c));
                    if (r.below(6) == 0) c.travelRemainder = r.below(1100) - 20;
                    if (r.below(9) == 0) c.state.revision = r.below(2) ? 0 : UINT64_MAX;
                    if (r.below(9) == 0) c.state.phaseElapsedMs = uint32_t(r.below(700));
                    if (r.below(9) == 0) c.state.targetFloor = floor;
                    d.add(r.below(3) ? twin.restoreCheckpoint(c) : lift.restoreCheckpoint(c));
                    add(d, twin);
                    break;
                }
                default: {
                    const uint32_t ms = uint32_t(r.below(9) ? 1 + r.below(120) : r.below(1100));
                    d.add(lift.advance(ms, r.below(5) ? &events : nullptr));
                }
            }
            add(d, lift);
        }
        for (const auto& e : events) { d.add(uint8_t(e.kind)); d.add(e.featureIndex); d.add(e.floor); d.add(e.revision); }
    }
    return d.h;
}

uint64_t routes(int runs, int& good) {
    Digest d;
    Rng r{11};
    for (int run = 0; run < runs; ++run) {
        const BuildingStructureGraph g = building(r);
        std::map<uint32_t, BuildingLiftController> working;
        for (uint32_t f : {1u, 2u, 7u})
            if (r.below(4)) {
                working[f].initializeAuthored({0, 1000}, {f, 0, 0, 0, 1, 1, .2f, 1});
                if (r.below(4) == 0) working[f].setOffline(true);
            }
        for (int k = 0; k < 6; ++k) {
            const auto name = [&] {
                const int at = r.below(int(g.rooms.size()));
                return r.below(30) ? g.rooms[size_t(at)].id : std::string(r.below(2) ? "" : "attic");
            };
            const std::string a = name();
            const std::string b = name();
            BuildingRoutePolicy policy;
            policy.allowStairs = r.below(4) != 0;
            policy.allowElevators = r.below(4) != 0;
            policy.requireAvailableLift = r.below(3) != 0;
            const auto way = planBuildingRoomRoute(g, a, b, policy, r.below(8) ? &working : nullptr);
            good += way.reachable;
            d.add(way.reachable);
            d.add(way.error);
            for (const auto& s : way.steps) { d.add(s.edgeId); d.add(s.fromRoom); d.add(s.toRoom); d.add(uint8_t(s.action)); }
        }
    }
    return d.h;
}

uint64_t pictures(int rounds, int& good) {
    Digest d;
    Rng r{13};
    for (int round = 0; round < rounds; ++round)
        for (const auto pattern : kBuildingSurfacePatterns)
            for (const auto channel : kBuildingSurfaceChannels) {
                const std::string wall = "wall" + std::to_string(r.below(9));
                const uint32_t seed = r.next();
                const auto p = generateBuildingSurface(pattern, wall, seed, channel, r.below(9) ? 128 : 256);
                d.add(p.width);
                d.bytes(p.rgba.data(), p.rgba.size());
                good += !p.rgba.empty();
            }
    static const char* letters[] = {"A", "z", "0", "9", "Ё", "ё", "я", "Б", " ", "-", "/", ".", ":", "!", "+", "€", "\xC3", "\xE2\x82", "\xff", "Q", "ж"};
    for (int i = 0; i < 24 * rounds; ++i) {
        std::string text;
        for (int n = r.below(i % 6 ? 14 : 120); n > 0; --n) text += letters[r.below(21)];
        const uint32_t seed = r.next();
        const auto p = generateBuildingSignSurface(text, seed, kBuildingSurfaceChannels[size_t(i % 4)], i % 3 ? 512 : 300, i % 3 ? 128 : 97);
        d.bytes(p.rgba.data(), p.rgba.size());
        good += !p.rgba.empty();
    }
    return d.h;
}

} // namespace

int main(int argc, char** argv) {
    const bool time = argc > 1;
    int bad = 0;
    const auto check = [&](const char* name, uint64_t (*of)(int, int&), int runs, uint64_t expected) {
        const auto start = std::chrono::steady_clock::now();
        int good = 0;
        const uint64_t got = of(runs, good);
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        if (time) std::printf("%-9s 0x%016llx good %d %.2f ms\n", name, (unsigned long long)got, good, ms);
        if (got != expected) {
            ++bad;
            std::printf("%s: 0x%016llx is not the digest\n", name, (unsigned long long)got);
        }
    };
    check("lifts", lifts, 600, 0xf593a0dd65b99e8f);
    check("routes", routes, 600, 0x3d141a597b4f7880);
    check("pictures", pictures, 1, 0x99f3df2877033e9a);
    if (!bad) std::puts("building lifts ok");
    return bad != 0;
}
