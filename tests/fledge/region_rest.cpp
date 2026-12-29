// Regions that rest, in Fledge (region_rest.fdg) against the C++ before: matches where people jump about while loot and cars sleep and wake, cars with
// seats, drivers and riders that do or do not agree, and lists of lasting ids of a World.
#include "engine/actor/ActorModule.h"
#include "engine/game/GameCore.h"
#include "engine/mechanics/world/PersistentEntityReferences.h"
#include "engine/mechanics/world/VehicleRegionTransfer.h"
#include <chrono>
#include <cstdio>
#include <random>
#include <string>

using namespace nemi;
namespace {
struct Digest {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull; }
    void add(const std::string& s) { for (const char c : s) add(uint64_t(uint8_t(c))); }
};
struct Dice {
    std::mt19937_64 g;
    int64_t in(int64_t low, int64_t high) { return low + int64_t(g() % uint64_t(high - low + 1)); }
    bool one(int n) { return in(1, n) == 1; }
};
struct Seen { int64_t slept = 0, woke = 0, mixed = 0, asked = 0, taken = 0, threw = 0, fits = 0, refused = 0; } seen;

double match(Digest& d, uint64_t seed, int things, int ticks) {
    Dice dice{std::mt19937_64(seed)};
    const int people = int(1 + seed % 4), wide = int(150 + seed % 5 * 100);
    std::string players, spawns, rides, lies;
    for (int i = 0; i < people; ++i) {
        const std::string c = i ? "," : "";
        players += c + "{\"team\":" + std::to_string(1 + i % 2) + (i % 3 == 2 ? ",\"bot\":true}" : "}");
        spawns += c + "[" + std::to_string(i * 7 - 10) + ",2," + std::to_string(i * 3) + "]";
    }
    const auto spot = [&] { return "[" + std::to_string(dice.in(-wide, wide)) + ",1," + std::to_string(dice.in(-wide, wide)) + "]"; };
    for (int i = 0; i < 2 + std::min(things, 100) / 10; ++i) rides += (i ? ",{\"pos\":" : "{\"pos\":") + spot() + ",\"speed\":20}";
    for (int i = 0; i < std::min(things, 100); ++i) lies += (i ? ",{\"type\":2,\"pos\":" : "{\"type\":2,\"pos\":") + spot() + "}";
    const auto rules = Json::parse(R"({"actor":{"tickRate":60,"maxPlayers":8,"mode":"deathmatch","mechanics":{"enabled":true},"weapon":{"range":20},"bots":{}},)"
                                   R"("regionOwnership":{"residency":{"radius":)" + std::to_string(1 + seed % 3) + ",\"maxTransitionsPerTick\":" + std::to_string(1 + seed % 6) + "}}}");
    const auto map = Json::parse("{\"players\":[" + players + "],\"spawns\":[" + spawns + R"(],"colliders":[{"id":1,"min":[-900,-2,-900],"max":[900,0,900]}],"vehicles":[)" + rides +
                                 "],\"loot\":[" + lies + "]}");
    auto sim = std::make_unique<Simulation>(SimConfig{seed, 60, 0, true}, std::make_unique<game::GameCore>());
    sim->setup(rules, map);
    auto& w = sim->world();
    auto& host = actor::host(*sim);
    const auto place = [&] { return Vec3{Real::fromInt(dice.in(-wide, wide)), Real::fromInt(1), Real::fromInt(dice.in(-wide, wide))}; };
    uint32_t next = 5000;
    const auto fall = [&] {
        actor::Loot l{};
        l.id = next++, l.pos = place(), l.type = 1, l.count = 1;
        w.add<actor::Loot>(w.create(), l);
    };
    for (int i = 100; i < things; ++i) fall();
    double spent = 0;
    for (int t = 0; t < ticks; ++t) {
        if (dice.one(12)) w.get<actor::CharacterBody>(host.characterEntity(*sim, uint8_t(dice.in(1, people)))).pos = place();
        if (dice.one(8)) fall(); // often where all else sleeps
        const auto from = std::chrono::steady_clock::now();
        try { sim->step(); } catch (const std::logic_error& e) { ++seen.threw, d.add(e.what()); }
        spent += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count();
        const auto& r = host.residencyDiagnostics();
        for (const uint32_t v : {r.tick, r.observers, r.dormant, r.dormantCells, r.wakes, r.mixedWakes, r.parkRequests, r.cancelled}) d.add(v);
        seen.slept += r.dormant, seen.woke += r.wakes, seen.mixed += r.mixedWakes, seen.asked += r.parkRequests, seen.taken += r.cancelled;
        if (dice.one(50)) { const auto bytes = sim->serialize(); d.add(sim->deserialize(bytes)); }
        d.add(sim->checksum());
    }
    return spent / ticks;
}

void crews(Digest& d, uint64_t seed) {
    Dice dice{std::mt19937_64(seed)};
    World w;
    std::vector<Entity> cars, people;
    for (int i = 0; i < 3; ++i) cars.push_back(w.create());
    for (int i = 0; i < 9; ++i) people.push_back(w.create());
    const auto somebody = [&] { return people[size_t(dice.in(0, 8))]; };
    const auto car = [&] { return cars[size_t(dice.in(0, 2))]; };
    const bool tidy = !dice.one(3);
    for (size_t c = 0; c < cars.size(); ++c) {
        vehicles::VehicleDrive drive;
        if (tidy) {
            for (size_t k = 3 * c; k < 3 * c + 3; ++k) {
                if (dice.one(4)) continue;
                if (dice.one(2)) drive.seats.occupants[int(k + 1)] = int64_t(k + 1);
                if (!drive.driver.valid() && dice.one(2)) drive.driver = people[k];
                if (dice.one(2)) w.add<vehicles::VehicleOccupant>(people[k], vehicles::VehicleOccupant{cars[c]});
            }
        } else {
            for (int64_t k = dice.in(0, 3); k > 0; --k) drive.seats.occupants[int(dice.one(20) ? 0 : dice.in(1, 9))] = dice.one(20) ? 0 : dice.in(1, 12);
            if (dice.one(2)) drive.driver = somebody();
        }
        w.add<vehicles::VehicleDrive>(cars[c], drive);
    }
    if (!tidy) for (const Entity e : people) if (dice.one(4)) w.add<vehicles::VehicleOccupant>(e, vehicles::VehicleOccupant{dice.one(10) ? kNullEntity : car()});
    if (dice.one(6)) w.destroy(somebody());
    if (dice.one(12)) w.destroy(car());
    const auto seat = [&](int64_t k) { return k == 12 ? cars[0] : k >= 1 && k <= 9 ? people[size_t(k - 1)] : kNullEntity; };
    for (const Entity e : {cars[0], cars[1], cars[2], people[0]}) {
        world::VehicleRegionGroup group;
        std::string why;
        const bool fits = world::VehicleRegionTransfer::gather(w, e, seat, group, &why);
        d.add(fits), d.add(why), ++(fits ? seen.fits : seen.refused);
        for (const Entity m : group.members) d.add(m.packed());
        std::vector<Entity> some{e, somebody()};
        d.add(world::VehicleRegionTransfer::mayPark(w, some, seat));
        d.add(world::VehicleRegionTransfer::mayPark(w, group.members, seat));
    }
}

double ties(Digest& d, uint64_t seed, int n) {
    Dice dice{std::mt19937_64(seed)};
    World w;
    world::RegionEntityLedger ledger;
    std::vector<Entity> all;
    std::vector<uint64_t> ids;
    for (int i = 0; i < n; ++i) all.push_back(w.create()), ids.push_back(uint64_t(i + 1));
    for (int i = n - 1; i > 0; --i) std::swap(ids[size_t(i)], ids[size_t(dice.in(0, i))]);
    for (int i = 0; i < n; ++i) ledger.spawn(uint64_t(i + 1), {i % 7, 0, i % 3});
    for (int i = 0; i < n; ++i) if (!dice.one(9)) w.add<world::RegionStableIdentity>(all[size_t(i)], world::RegionStableIdentity{ids[size_t(i)]}), w.add<Transform>(all[size_t(i)], Transform{});
    if (dice.one(4)) w.add<world::RegionStableIdentity>(w.create(), world::RegionStableIdentity{uint64_t(dice.in(0, n + 1))});
    if (dice.one(6)) { const auto id = uint64_t(dice.in(1, n)); ledger.despawn(id, ledger.find(id)->owner); }
    world::PersistentEntityReferences refs, tagged;
    const auto from = std::chrono::steady_clock::now();
    const bool good = refs.rebuild(w, ledger);
    const double spent = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count();
    d.add(good), d.add(tagged.rebuildTagged(w));
    std::map<world::RegionEntityId, Entity> out;
    d.add(world::RegionEcsBridge::rebuild(w, ledger, out));
    for (const auto& [id, e] : out) d.add(id), d.add(e.packed());
    if (n > 200) return spent;
    ++(good ? seen.fits : seen.refused);
    for (int k = 0; k < 40; ++k) {
        const Entity e = dice.one(20) ? kNullEntity : all[size_t(dice.in(0, n - 1))];
        const auto id = uint64_t(dice.in(0, n + 2));
        if (dice.one(12) && w.alive(e)) w.destroy(e);
        if (dice.one(6)) d.add(tagged.unbind(id));
        if (dice.one(4)) d.add(tagged.bind(w, id, e));
        Entity got = kNullEntity;
        world::RegionEntityId mine = 0;
        d.add(tagged.resolve(w, id, got)), d.add(got.packed());
        d.add(tagged.encode(w, e, mine)), d.add(mine);
        d.add(uint64_t(refs.classify(w, ledger, id, got))), d.add(got.packed()), d.add(tagged.size());
    }
    return spent;
}
} // namespace

int main(int argc, char**) {
    Digest d[3];
    if (argc > 1) {
        for (const int things : {100, 1000}) {
            double best = 1e30;
            for (int i = 0; i < 5; ++i) best = std::min(best, match(d[0], 4, things, 60));
            std::printf("match: %.0f us a tick with %d things\n", best, things);
        }
        double best = 1e30;
        for (int i = 0; i < 20; ++i) best = std::min(best, ties(d[2], 7, 10000));
        std::printf("ties of 10000 things: %.0f us\n", best);
        return 0;
    }
    const uint64_t before[3] = {0x80da63ff71e679b0, 0x3a627a9eb301181a, 0x11eabe6c3e6dbf82}; // of the C++
    for (uint64_t seed = 1; seed <= 24; ++seed) match(d[0], seed, int(seed % 6) * 12, 300);
    for (uint64_t seed = 1; seed <= 4000; ++seed) crews(d[1], seed);
    for (uint64_t seed = 1; seed <= 600; ++seed) ties(d[2], seed, int(1 + seed % 40));
    const char* names[] = {"matches", "crews", "ties"};
    int wrong = 0;
    for (int i = 0; i < 3; ++i) {
        wrong += d[i].h != before[i];
        std::printf("%s %s: 0x%016llx\n", d[i].h == before[i] ? "ok" : "DIFFERS", names[i], (unsigned long long)d[i].h);
    }
    std::printf("slept %lld woke %lld mixed %lld asked %lld taken back %lld threw %lld fits %lld refused %lld\n", (long long)seen.slept, (long long)seen.woke, (long long)seen.mixed, (long long)seen.asked,
                (long long)seen.taken, (long long)seen.threw, (long long)seen.fits, (long long)seen.refused);
    return wrong;
}
