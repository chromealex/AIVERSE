// Bots that fight, in Fledge (bot_mind.fdg, bot_ways.fdg), press the same keys as the C++ before, and find the same ways and floors.
// With an argument: times.
#include "by_order.h"
#include "engine/bots/Persistence.h"
#include "engine/game/GameCore.h"
#include <chrono>
#include <cstdio>
#include <random>

using namespace nemi;
using namespace nemi::lib::bots;
namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(int64_t v) { value = (value ^ uint64_t(v)) * 1099511628211ull; }
    void add(Vec3 v) {
        add(q16(v.x));
        add(q16(v.y));
        add(q16(v.z));
    }
    void add(const std::optional<Vec3>& v) {
        add(int64_t(v.has_value()));
        if (v) add(*v);
    }
};
struct Dice {
    std::mt19937_64 numbers;
    int64_t in(int64_t low, int64_t high) { return low + int64_t(numbers() % uint64_t(high - low + 1)); }
    Real real(int64_t low, int64_t high) { return fromQ16(in(low * kQ16One, high * kQ16One)); }
};
template <class F> double nanos(int64_t count, F&& f) {
    double best = 1e18;
    for (int again = 0; again < 5; ++again) {
        const auto start = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / double(count));
    }
    return best;
}

std::string boxes(Dice& dice, int count) {
    std::string out = R"([{"id":1,"min":[-60,-2,-60],"max":[60,0,60]})";
    for (int i = 0; i < count; ++i) {
        const auto x = dice.in(-25, 25), z = dice.in(-25, 25), y = dice.in(0, 5) ? 0 : dice.in(1, 3);
        out += ",{\"id\":" + std::to_string(i + 2) + ",\"min\":[" + std::to_string(x) + "," + std::to_string(y) + "," + std::to_string(z) + "],\"max\":[" + std::to_string(x + dice.in(1, 6)) + "," +
               (dice.in(0, 2) ? std::to_string(y + dice.in(1, 4)) : std::to_string(y) + ".25") + "," + std::to_string(z + dice.in(1, 6)) + "]}";
    }
    return out + "]";
}

std::unique_ptr<Simulation> match(Dice& dice, int people, int walls, int mode) {
    std::string players, spawns;
    for (int i = 0; i < people; ++i) {
        players += std::string(i ? "," : "") + "{\"name\":\"P\",\"team\":" + std::to_string(i % 2 + 1) + "}";
        spawns += std::string(i ? "," : "") + "[" + std::to_string(dice.in(-28, 28)) + ",0.01," + std::to_string((i % 2 ? 1 : -1) * dice.in(34, 40)) + "]";
    }
    const std::string rules = std::string(R"({"actor":{"mode":")") + (mode == 1 ? "lastStanding" : "deathmatch") + R"(","roundTicks":100000,)" +
                              (mode == 1 ? R"("zone":{"center":[4,0,3],"radius":30,"endRadius":3,"startTick":60,"durationTicks":400},)" : "") +
                              R"("weapons":[{"magazine":5,"reserve":60,"reloadTicks":15,"range":60},{"range":12,"automatic":false,"intervalTicks":7,"magazine":3,"reserve":9,"reloadTicks":9}]}})";
    auto sim = std::make_unique<Simulation>(SimConfig{1, 60, 0}, std::make_unique<game::GameCore>());
    sim->setup(Json::parse(rules), Json::parse("{\"players\":[" + players + "],\"spawns\":[" + spawns + "],\"colliders\":" + boxes(dice, walls) + "}"));
    return sim;
}

Waypoints someNodes(Dice& dice, int count, int links) {
    Waypoints out(static_cast<size_t>(count));
    for (auto& n : out) {
        n.point = {dice.real(-28, 28), Real::fromRatio(1, 100), dice.real(-28, 28)};
        n.cover = dice.in(0, 2) == 0;
        for (int64_t i = dice.in(0, links); i > 0; --i) n.links.push_back(size_t(dice.in(0, count - 1)));
    }
    return out;
}

NavBuildConfig meshConfig(Dice& dice) {
    NavBuildConfig c;
    c.bounds = {{-30_fx, -1_fx, -30_fx}, {30_fx, 8_fx, 30_fx}};
    c.cellSize = Real::fromRatio(dice.in(2, 6), 4);
    c.stepHeight = Real::fromRatio(dice.in(0, 5), 10);
    return c;
}

void seen(Digest& d, const ActorState& s) {
    for (const int64_t v : {int64_t(s.slot), int64_t(s.target), int64_t(s.life), int64_t(s.targetLife), int64_t(s.lastTick), int64_t(s.lastSensor), int64_t(s.acquired), int64_t(s.lastSeen),
                            int64_t(s.sequence), int64_t(s.initialized), int64_t(s.patrol), int64_t(s.decision)})
        d.add(v);
    d.add(s.lastKnown);
}
} // namespace

int main(int argc, char**) {
    Dice dice{std::mt19937_64(4711)};
    Digest minds, ways, floors;
    int64_t decided[8] = {}, shots = 0;
    const char* presets[] = {"easy", "normal", "hard", "guard", "rusher", "survivor"};
    for (int round = 0; round < 18; ++round) {
        const int people = 6;
        auto sim = match(dice, people, 24, round % 3 == 2 ? 1 : 0);
        auto& host = actor::host(*sim);
        std::optional<NavMesh> mesh;
        if (round % 3 == 0) mesh = buildNavMesh(host.collision(), meshConfig(dice)).mesh;
        const auto nodes = round % 3 == 0 ? Waypoints{} : someNodes(dice, 14, 4);
        ActorState states[6];
        ActorConfig configs[6];
        for (int i = 0; i < people; ++i) {
            configs[i] = combatantConfig(Json::parse(std::string("{\"preset\":\"") + presets[dice.in(0, 5)] + "\",\"navigationBudget\":" + (dice.in(0, 1) ? "2048" : "24") + "}"));
        }
        for (int tick = 0; tick < 500 && sim->result() == 0; ++tick) {
            for (uint8_t slot = 1; slot <= people; ++slot) {
                std::optional<Vec3> goal;
                if (dice.in(0, 30) == 0) goal = Vec3{dice.real(-28, 28), Real::fromRatio(1, 100), dice.real(-28, 28)};
                if (dice.in(0, 200) == 0) host.character(*sim, slot).blindUntil = sim->tick() + 20;
                if (dice.in(0, 400) == 0) host.character(*sim, slot).weaponIndex = uint8_t(dice.in(0, 1));
                auto& state = states[slot - 1];
                const auto command = combatantCommand(*sim, host, slot, configs[slot - 1], nodes, state, goal, mesh ? &*mesh : nullptr);
                minds.add(int64_t(command.has_value()));
                seen(minds, state);
                ++decided[size_t(state.decision)];
                if (!command) continue;
                for (const auto v : command->args) minds.add(v);
                shots += command->args[4] & actor::Fire;
                sim->submit(*command);
            }
            sim->step();
        }
        for (int i = 1; i <= people; ++i) minds.add(host.character(*sim, uint8_t(i)).pos);
    }
    for (int round = 0; round < 60; ++round) {
        auto sim = match(dice, 2, int(dice.in(5, 60)), 0);
        const auto& world = actor::host(*sim).collision();
        const auto nodes = someNodes(dice, int(dice.in(1, 60)), 6);
        for (int i = 0; i < 40; ++i) {
            const Vec3 from{dice.real(-28, 28), Real::fromRatio(1, 100), dice.real(-28, 28)}, to{dice.real(-28, 28), Real::fromRatio(1, 100), dice.real(-28, 28)};
            ways.add(waypointStep(world, nodes, from, to, Real::fromRatio(3, 10), Real::fromRatio(18, 10), dice.in(0, 1) ? 2048 : size_t(dice.in(0, 300))));
        }
        auto config = meshConfig(dice);
        if (dice.in(0, 9) == 0) config.maxCandidatesPerCell = 3;
        if (dice.in(0, 9) == 0) config.maxPolygons = 100;
        const auto built = buildNavMesh(world, config);
        for (const char c : built.error) floors.add(c);
        if (!built.mesh) continue;
        for (const auto& p : built.mesh->polygons) {
            floors.add(p.center);
            floors.add(p.vertices[0]);
            floors.add(p.vertices[2]);
            floors.add(p.component);
            for (const auto n : p.neighbors) floors.add(int64_t(n));
        }
    }
    std::printf("minds %016llx, ways %016llx, floors %016llx; decisions", (unsigned long long)minds.value, (unsigned long long)ways.value, (unsigned long long)floors.value);
    for (const auto n : decided) std::printf(" %lld", (long long)n);
    std::printf(", shots %lld\n", (long long)shots);
    if (argc > 1) {
        auto sim = match(dice, 12, 24, 0);
        const auto& host = actor::host(*sim);
        auto config = meshConfig(dice);
        config.cellSize = Real::fromRatio(1, 2);
        const auto mesh = buildNavMesh(host.collision(), config).mesh;
        std::printf("floors and rooms: %.0f us\n", nanos(1, [&] { buildNavMesh(host.collision(), config); }) / 1000);
        for (int kind = 0; kind < 3; ++kind) {
            const auto nodes = kind == 1 ? someNodes(dice, 14, 4) : Waypoints{};
            std::printf("%s: %.0f ns\n", kind == 0 ? "bot without ways" : kind == 1 ? "over points" : "over a mesh", nanos(12 * 200, [&] {
                for (uint8_t slot = 1; slot <= 12; ++slot) {
                    for (int i = 0; i < 200; ++i) {
                        ActorState state;
                        combatantCommand(*sim, host, slot, {}, nodes, state, {}, kind == 2 && mesh ? &*mesh : nullptr);
                    }
                }
            }));
        }
        const auto nodes = someNodes(dice, 60, 6);
        std::vector<Vec3> places;
        for (int i = 0; i < 101; ++i) places.push_back({dice.real(-28, 28), Real::fromRatio(1, 100), dice.real(-28, 28)});
        std::printf("way over 60 points: %.0f ns\n", nanos(100, [&] {
            for (size_t i = 0; i < 100; ++i) waypointStep(host.collision(), nodes, places[i], places[i + 1], Real::fromRatio(3, 10), Real::fromRatio(18, 10));
        }));
        return 0;
    }
#if !NEMI_NUMERIC_FLOAT
    if (minds.value != BY_ORDER(0x36badb5c3cd82628, 0xc6af2385cda55348) || ways.value != BY_ORDER(0x5e0974a32d494613, 0x0407f5e6908a99e0) || floors.value != BY_ORDER(0xde2eb3e49f39e704, 0x86de5643c8f9945e)) return 1;
#endif
    return 0;
}
