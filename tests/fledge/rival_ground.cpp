// What a computer player sees of the ground, in Fledge (rival_ground.fdg), is as the C++ before had it: on cliffs, hills and planets.
// With an argument: times.
#include "by_order.h"
#include "engine/game/ComputerPlayerTerrain.h"
#include <chrono>
#include <cstdio>
#include <random>

using namespace nemi;
using namespace nemi::game;
namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(int64_t v) { value = (value ^ uint64_t(v)) * 1099511628211ull; }
    template <class T> void add(const std::vector<T>& list) { for (const T& v : list) add(int64_t(v)); add(int64_t(list.size())); }
};
struct Dice {
    std::mt19937_64 numbers;
    int in(int low, int high) { return low + int(numbers() % uint64_t(high - low + 1)); }
};
template <class F> double micros(F&& f) {
    double best = 1e18;
    for (int again = 0; again < 7; ++again) {
        const auto start = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count());
    }
    return best;
}

struct Match {
    std::unique_ptr<GameCore> own = std::make_unique<GameCore>();
    GameCore* game = own.get();
    Simulation sim{SimConfig{}, std::move(own)};
    Match() {
        sim.setup(Json::parse(R"({"levelHeight": 1.5, "types": {"man": {"hp": 10, "speed": 1, "radius": 0.3}, "house": {"hp": 100, "structure": true, "footprint": [3, 2]}}})"),
                    Json::parse(R"({"size": [8, 8], "players": [{"team": 1}, {"team": 2}], "entities": [{"type": "man", "owner": 1, "pos": [2, 2]}, {"type": "house", "owner": 2, "pos": [5, 5]}, {"type": "house", "owner": 0, "pos": [2, 6]}]})"));
    }
    MapGrid& grid() { return game->state(sim).grid; }
};
enum Kind { Cliffs, Hills, Planet };
void ground(MapGrid& g, Dice& dice, Kind kind, int wide, int high) {
    g.surf.reset();
    if (kind == Planet) {
        auto surface = std::make_shared<Surface>();
        for (int i = dice.in(1, 2); i > 0; --i) {
            BodyDef b;
            b.id = std::to_string(i), b.radius = Real::fromInt(20), b.faceSize = dice.in(3, 14);
            surface->bodies.push_back(b);
        }
        surface->build();
        for (auto& c : surface->corners) c = int16_t(dice.in(-40, 40));
        wide = surface->W, high = surface->H;
        g.surf = surface;
    }
    const size_t n = size_t(wide) * size_t(high);
    g.w = wide, g.h = high, g.hf = kind != Cliffs;
    g.flags.assign(n, 0), g.level.assign(n, 0), g.height.assign(n, 0), g.blocked.assign(n, 0);
    g.slope.assign(kind == Cliffs || dice.in(0, 5) == 0 ? 0 : n, 0);
    g.corner.assign(kind == Hills ? size_t(wide + 1) * size_t(high + 1) : 0, 0);
    int height = 0;
    for (auto& c : g.corner) c = int16_t(height = std::clamp(height + dice.in(-6, 6), -300, 300));
    const int walls = dice.in(3, 30), cliffs = dice.in(0, 3);
    int level = 0;
    for (size_t i = 0; i < n; ++i) {
        if (dice.in(0, 12) == 0) level = dice.in(0, cliffs);
        g.level[i] = int8_t(i >= size_t(wide) && dice.in(0, 9) ? g.level[i - size_t(wide)] : level);
        g.flags[i] = uint8_t((dice.in(0, walls) ? 1 : 0) | (dice.in(0, 5) ? 0 : 8) | dice.in(0, 1) * 2);
        g.blocked[i] = dice.in(0, walls) ? 0 : 1;
        if (!g.slope.empty()) g.slope[i] = uint16_t(dice.in(0, 60) ? dice.in(0, g.slopeLimitFor(kLayerGround)) : 60000);
    }
    if (kind == Planet)
        for (size_t i = 0; i < n; ++i) { // no cells beside the small faces
            int b, f, x, y;
            if (!g.surf->cellFace(int(i), b, f, x, y)) g.flags[i] = 0;
        }
}
} // namespace

int main(int argc, char**) {
    Dice dice{std::mt19937_64(11)};
    Match m;
    MapGrid& g = m.grid();
    if (argc > 1) {
        for (const auto& [kind, name] : {std::pair{Cliffs, "cliffs"}, {Hills, "hills"}, {Planet, "planet"}}) {
            ground(g, dice, kind, 256, 256);
            AITerrain t;
            printf("%s, %d x %d: the ground %.0f us", name, g.w, g.h, micros([&] { t.build(m.sim, *m.game); }));
            std::vector<int> way;
            size_t cells = 0;
            const int from = kind == Planet ? 5 : 3 * 256 + 3, to = kind == Planet ? g.w * g.h / 2 + 3 : 250 * 256 + 250;
            printf(", a way %.0f us", micros([&] { t.route(g, from, to, 40, 20, nullptr, way); cells = way.size(); }));
            std::vector<int32_t> far;
            printf(" of %zu cells, distances %.0f us\n", cells, micros([&] { t.distances(g, {from}, 1 << 29, far); }));
        }
        return 0;
    }
    Digest charts, ways, steps;
    size_t longest = 0;
    for (int round = 0; round < 900; ++round) {
        ground(g, dice, Kind(round % 3), dice.in(1, 60), dice.in(1, 60));
        AITerrain t;
        t.build(m.sim, *m.game);
        if (round % 7 == 0) {
            const auto kept = t.pass;
            t = {};
            t.build(m.sim, *m.game, &kept);
        }
        charts.add(t.pass), charts.add(t.elev), charts.add(t.clear), charts.add(t.over), charts.add(t.crest), charts.add(int64_t(t.relief));
        std::vector<uint16_t> avoid(size_t(t.cells));
        for (auto& a : avoid) a = uint16_t(dice.in(0, 3) ? 0 : dice.in(0, 60));
        for (int i = 0; i < 12; ++i) {
            std::vector<int> way;
            ways.add(int64_t(t.route(g, dice.in(-1, t.cells - 1), dice.in(0, t.cells - 1), dice.in(0, 60), dice.in(0, 60), i % 2 ? &avoid : nullptr, way, i % 5 == 4 ? dice.in(1, 300) : 1 << 22)));
            ways.add(way);
            longest = std::max(longest, way.size());
        }
        std::vector<int32_t> far;
        t.distances(g, {dice.in(0, t.cells - 1), dice.in(-1, t.cells - 1), dice.in(0, t.cells - 1)}, dice.in(0, 2) ? 1 << 29 : dice.in(0, 200), far);
        steps.add(far);
    }
    printf("charts %016llx, ways %016llx (up to %zu cells), distances %016llx\n", (unsigned long long)charts.value, (unsigned long long)ways.value, longest,
           (unsigned long long)steps.value);
    return NEMI_NUMERIC_FLOAT || (charts.value == BY_ORDER(0x0d405ba8c8d66793, 0x0676cf99c8ee986b) && ways.value == BY_ORDER(0xfa6d542438fd9457, 0x9c90426b55513169) && steps.value == BY_ORDER(0x86fa377b81193d98, 0x6ad954dbb8a2ca61)) ? 0 : 1;   // of the C++ before
}
