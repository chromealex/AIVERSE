// Which region owns people, cars and loose things after each tick, in Fledge (region_owners.fdg) against the C++ before: matches where things come, go and
// jump over borders, people get into cars with and without a type, handles are used again, and all or only the reported things are looked at.
#include "engine/actor/ActorModule.h"
#include "engine/game/GameCore.h"
#include "engine/mechanics/world/RegionOwnershipDiagnostics.h"
#include <chrono>
#include <cstdio>
#include <random>
#include <string>

using namespace nemi;
namespace {
const char* const kCar =
    R"({"id":1,"kind":"wheeled","wheeled":{"massMilli":1200000,"torque":[[900,170],[4500,260],[7000,200]],"idleRpm":900,"redlineRpm":7000)"
    R"(,"shiftUpRpm":6300,"shiftDownRpm":2000,"gearsMilli":[3200,2100,1500,1150,920],"finalDriveMilli":3700,"automatic":true,"shiftTicks")"
    R"(:12,"frictionMilli":1100,"lateralGrip":[[0,0],[20,1000],[80,850]],"longitudinalGrip":[[1000,1000],[2000,800]],"wheels":[{"offsetMi)"
    R"(lli":[-800,0,1300],"steered":true},{"offsetMilli":[800,0,1300],"steered":true},{"offsetMilli":[-800,0,-1300],"driven":true,"handbr)"
    R"(ake":true},{"offsetMilli":[800,0,-1300],"driven":true,"handbrake":true}]},"zones":[{"id":1,"centerMilli":[0,500,1500],"halfMilli":)"
    R"([900,500,700],"health":1000,"penalties":[{"stat":"steering","atZeroMilli":600},{"stat":"grip","atZeroMilli":800}]},{"id":2,"center)"
    R"(Milli":[0,500,-1500],"halfMilli":[900,500,700],"health":1200,"critical":true,"penalties":[{"stat":"engine","atZeroMilli":500}]}],")"
    R"(seats":[{"id":1,"role":"driver","entryMilli":[-1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[-2000,0,300],[2000,0,300]]},{"id)"
    R"(":2,"role":"passenger","entryMilli":[1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[2000,0,300]]}]})";
struct Digest {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull; }
};
struct Dice {
    std::mt19937_64 g;
    int64_t in(int64_t low, int64_t high) { return low + int64_t(g() % uint64_t(high - low + 1)); }
    bool one(int n) { return in(1, n) == 1; }
};
struct Seen { int64_t moved = 0, groups = 0, lost = 0, only = 0, threw = 0, ids = 0; } seen;

double play(Digest& d, uint64_t seed, int kind, int people, int things, int ticks) {
    Dice dice{std::mt19937_64(seed)};
    const bool cars = kind < 2;
    std::string players, spawns, rides;
    for (int i = 0; i < people; ++i) {
        const std::string c = i ? "," : "";
        players += c + "{\"team\":" + std::to_string(1 + i % 2) + "}";
        spawns += c + "[" + std::to_string(i * 7 - 40) + ",2," + std::to_string(i * 3) + "]";
        if (cars && i < 4) rides += c + "{\"pos\":[" + std::to_string(i * 20 - 30) + ",2,20],\"speed\":15" + (kind == 1 ? ",\"type\":1}" : "}");
    }
    const auto rules = Json::parse(R"({"actor":{"tickRate":20,"maxPlayers":64,"mode":"deathmatch","mechanics":{"enabled":true})" +
                                   (kind == 1 ? R"(,"vehicleTypes":{"vehicles":[)" + std::string(kCar) + "]}" : "") + R"(},"regionOwnership":{}})");
    const char* flags[] = {"{}", "{}", R"({"regionDirtyOnlySolo":true})", R"({"regionDirtyOnlyLoot":true})", R"({"strictRegionJournalAudit":true})"};
    const auto map = Json::parse("{\"players\":[" + players + "],\"spawns\":[" + spawns + R"(],"colliders":[{"id":1,"min":[-500,-2,-500],"max":[500,0,500]}],"vehicles":[)" + rides + "],\"world\":" +
                                 flags[kind] + "}");
    auto sim = std::make_unique<Simulation>(SimConfig{seed, 20, 0, true}, std::make_unique<game::GameCore>());
    sim->setup(rules, map);
    auto& w = sim->world();
    auto& host = actor::host(*sim);
    const auto place = [&] { return Vec3{Real::fromInt(dice.in(-90, 90)), Real::fromInt(dice.in(0, 40)), Real::fromInt(dice.in(-90, 90))}; };
    std::vector<Entity> loose;
    uint32_t next = 5000;
    const auto put = [&] {
        const Entity e = w.create();
        actor::Loot l{};
        l.id = next++, l.pos = place(), l.type = 1, l.count = 1;
        w.add<actor::Loot>(e, l);
        loose.push_back(e);
    };
    for (int i = 0; i < things; ++i) put();
    double spent = 0;
    for (int t = 0; t < ticks; ++t) {
        for (int k = 1; k <= people; ++k)
            if (dice.one(6)) {
                auto& body = w.get<actor::CharacterBody>(host.characterEntity(*sim, uint8_t(k)));
                if (!body.vehicle) body.pos = place();
            }
        if (cars) {
            const auto rides = host.vehicleEntities(*sim);
            for (const Entity e : rides) {
                auto& car = w.get<actor::Vehicle>(e);
                if (dice.one(4)) car.pos = place();
                if (kind == 0 && dice.one(5)) { // somebody gets in or out
                    const int k = int(dice.in(1, people));
                    auto& body = w.get<actor::CharacterBody>(host.characterEntity(*sim, uint8_t(k)));
                    if (body.vehicle == car.id) {
                        if (car.driver == k) car.driver = 0;
                        body.vehicle = 0;
                    } else if (!body.vehicle) {
                        body.vehicle = car.id;
                        if (!car.driver) car.driver = uint8_t(k);
                    }
                } else if (kind == 1 && dice.one(5)) {
                    const int k = int(dice.in(1, people));
                    const Entity who = host.characterEntity(*sim, uint8_t(k));
                    const auto* sits = w.tryGet<vehicles::VehicleOccupant>(who);
                    if (sits && sits->vehicle == e) {
                        w.remove<vehicles::VehicleOccupant>(who);
                        std::erase_if(w.get<vehicles::VehicleDrive>(e).seats.occupants, [&](const auto& s) { return s.second == k; });
                    } else if (!sits) {
                        w.get<vehicles::VehicleDrive>(e).seats.occupants[k] = k;
                        w.add<vehicles::VehicleOccupant>(who, vehicles::VehicleOccupant{e});
                    }
                }
            }
        }
        for (int64_t k = dice.in(0, 1 + things / 8); k > 0; --k) {
            if (loose.empty() || dice.one(4)) { put(); continue; }
            const size_t i = size_t(dice.in(0, int64_t(loose.size()) - 1));
            if (dice.one(4)) w.destroy(loose[i]), loose[i] = loose.back(), loose.pop_back();
            else if (kind == 0 && dice.one(3)) w.writeColumn<actor::Loot>()->tryGet(loose[i].index)->pos = place(); // nobody says so
            else w.get<actor::Loot>(loose[i]).pos = place();
        }
        if (dice.one(200)) w.add<world::RegionStableIdentity>(w.create(), world::RegionStableIdentity{uint64_t(dice.in(1, 90))}); // of nobody: no harm
        if (dice.one(400) && loose.size() > 1) w.get<actor::Loot>(loose[0]).id = w.get<actor::Loot>(loose[1]).id;
        if (dice.one(500) && !loose.empty() && w.has<world::RegionStableIdentity>(loose[0])) w.get<world::RegionStableIdentity>(loose[0]).id = uint64_t(dice.in(1, 90));
        const auto from = std::chrono::steady_clock::now();
        try { sim->step(); } catch (const std::logic_error&) { ++seen.threw, d.add(77); }
        spent += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count();
        const auto& ledger = *w.resourceConst<world::RegionEntityLedger>();
        d.add(ledger.lastRevision());
        for (const auto& [id, r] : ledger.records()) for (const uint64_t v : {id, uint64_t(int64_t(r.owner.x)), uint64_t(int64_t(r.owner.y)), uint64_t(int64_t(r.owner.z)), r.revision, uint64_t(r.live)}) d.add(v);
        for (const auto e : loose) if (const auto* tag = w.tryGetConst<world::RegionStableIdentity>(e)) d.add(tag->id), ++seen.ids;
        if (const auto* o = w.resourceConst<world::RegionOwnershipDiagnostics>()) {
            for (const size_t v : {o->trackedEntities, o->scannedCars, o->candidateCars, o->pendingGroups, o->uncoveredSolo, o->uncoveredGroups, o->uncoveredLifecycle, size_t(o->journalOverflow), size_t(o->soloCandidateMode)}) d.add(v);
            seen.groups += int64_t(o->pendingGroups), seen.lost += int64_t(o->uncoveredSolo + o->uncoveredLifecycle), seen.only += o->soloCandidateMode;
        }
        seen.moved += int64_t(ledger.lastRevision());
        if (dice.one(60)) { const auto bytes = sim->serialize(); d.add(sim->deserialize(bytes)); }
        d.add(sim->checksum());
    }
    return spent / ticks;
}
} // namespace

int main(int argc, char**) {
    const char* names[] = {"cars", "seats", "reported", "reported loot", "strict"};
    if (argc > 1) {
        Digest none;
        for (int kind = 0; kind < 5; ++kind) {
            double best = 1e30;
            for (int i = 0; i < 5; ++i) best = std::min(best, play(none, 5, kind, 20, 500, 60));
            std::printf("%s: %.0f us a tick with 500 things\n", names[kind], best);
        }
        return 0;
    }
    const uint64_t before[5] = {0x0a8a948f28a43c85, 0x7ea34696f9f054b1, 0x33f275270272934a, 0xdd00fc76817615f2, 0xa55dd87182907221}; // of the C++
    int wrong = 0;
    for (int kind = 0; kind < 5; ++kind) {
        seen = {};
        Digest d;
        for (uint64_t seed = 1; seed <= 25; ++seed) play(d, seed * 10 + uint64_t(kind), kind, int(3 + seed % 9), int(seed % 5) * 8, 120);
        wrong += d.h != before[kind];
        std::printf("%s %s: %016llx (changes %lld groups %lld unreported %lld only %lld threw %lld ids %lld)\n", d.h == before[kind] ? "ok" : "DIFFERS", names[kind], (unsigned long long)d.h,
                    (long long)seen.moved, (long long)seen.groups, (long long)seen.lost, (long long)seen.only, (long long)seen.threw, (long long)seen.ids);
    }
    return wrong;
}
