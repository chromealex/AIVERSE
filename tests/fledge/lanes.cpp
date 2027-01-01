// Lanes between buildings, in Fledge (lanes.fdg), are the same lines as from the C++ before, on flat maps and planets.
// With an argument: times.
#include "by_order.h"
#include "engine/game/GameCore.h"
#include <chrono>
#include <cstdio>
#include <random>

using namespace nemi;
using namespace nemi::game;
namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(int64_t v) { value = (value ^ uint64_t(v)) * 1099511628211ull; }
};
struct Dice {
    std::mt19937_64 numbers;
    int in(int low, int high) { return low + int(numbers() % uint64_t(high - low + 1)); }
};

Json rules(Dice& dice) {
    return Json::parse(R"({"levelHeight": 1.5, "types": {"man": {"hp": 10, "speed": 1, "radius": 0.3},
        "tower": {"hp": 100, "structure": {"footprint": [3, 2]}, "garrison": {"max": 20, "unit": "man"}},
        "rock": {"hp": 100, "structure": {"footprint": [1, 1]}}},
        "lanes": {"left": )" + std::to_string(dice.in(0, 3)) + ", \"right\": " + std::to_string(dice.in(0, 3)) + ", \"spacing\": 0." + std::to_string(dice.in(1, 9)) + "}}");
}
Json map(Dice& dice, bool planet, int size, int towers, int rocks) {
    std::string things;
    const auto put = [&](const char* type) {
        if (!things.empty()) things += ",";
        things += "{\"type\":\"" + std::string(type) + "\",\"owner\":" + std::to_string(dice.in(0, 2));
        if (planet) things += ",\"pos\":{\"body\":\"" + std::string(dice.in(0, 3) ? "a" : "b") + "\",\"face\":" + std::to_string(dice.in(0, 5)) + ",\"x\":" + std::to_string(dice.in(3, size - 4)) + ",\"y\":" + std::to_string(dice.in(3, size - 4)) + "}}";
        else things += ",\"pos\":[" + std::to_string(dice.in(3, size - 4)) + "," + std::to_string(dice.in(3, size - 4)) + "]}";
    };
    for (int i = 0; i < towers; ++i) put("tower");
    for (int i = 0; i < rocks; ++i) put("rock");
    const std::string who = R"("players":[{"team":1},{"team":2}],"entities":[)" + things + "]";
    if (planet) {
        const auto body = [&](const char* name) {
            return "{\"id\":\"" + std::string(name) + "\",\"radius\":" + std::to_string(dice.in(12, 30)) + ",\"faceSize\":" + std::to_string(size) + "}";
        };
        return Json::parse("{" + who + ",\"world\":{\"bodies\":[" + body("a") + "," + body("b") + "],\"start\":\"a\"}}");
    }
    std::string rows;
    for (int y = 0; y < size; ++y) {
        rows += y ? ",\"" : "\"";
        for (int x = 0; x < size; ++x) rows += dice.in(0, 20) ? '.' : '#';
        rows += "\"";
    }
    return Json::parse("{\"size\":[" + std::to_string(size) + "," + std::to_string(size) + "],\"terrain\":{\"rows\":[" + rows + "]}," + who + "}");
}
} // namespace

int main(int argc, char**) {
    Dice dice{std::mt19937_64(3)};
    if (argc > 1) {
        for (const bool planet : {false, true}) {
            double all = 0;
            size_t points = 0;
            for (int round = 0; round < 12; ++round) {
                auto own = std::make_unique<GameCore>();
                Simulation sim(SimConfig{}, std::move(own));
                sim.setup(rules(dice), map(dice, planet, 32, 9, 3));
                const auto start = std::chrono::steady_clock::now();
                for (int k = 0; k < 21 && laneNetwork(sim.world()).lanes.empty(); ++k) sim.step();
                all += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count();
                for (const Lane& l : laneNetwork(sim.world()).lanes) points += l.points.size();
            }
            printf("the step that makes the lanes of 9 towers%s: %.0f us, %zu points\n", planet ? " on a planet" : "", all / 12, points / 12);
        }
        return 0;
    }
    Digest digest;
    size_t lanes = 0;
    for (int round = 0; round < 60; ++round) {
        const bool planet = round % 3 == 0;
        auto own = std::make_unique<GameCore>();
        Simulation sim(SimConfig{}, std::move(own));
        sim.setup(rules(dice), map(dice, planet, planet ? dice.in(10, 20) : dice.in(12, 60), dice.in(2, 7), dice.in(0, 12)));
        for (int k = 0; k < 21 && laneNetwork(sim.world()).lanes.empty(); ++k) sim.step();
        for (const Lane& l : laneNetwork(sim.world()).lanes) {
            ++lanes;
            digest.add(l.offset), digest.add(int64_t(l.a.packed())), digest.add(int64_t(l.b.packed()));
            for (const Vec3& p : l.points) digest.add(q16(p.x)), digest.add(q16(p.y)), digest.add(q16(p.z));
        }
    }
    printf("%zu lanes %016llx\n", lanes, (unsigned long long)digest.value);
    return NEMI_NUMERIC_FLOAT || (digest.value == BY_ORDER(0xe1a3ea591edd2d1b, 0xf07287595ef8406b)) ? 0 : 1;   // of the C++ before
}
