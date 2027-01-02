// What units see on planets (engine/fledge/planet_sight.fdg via game/vision.fdg): hills, undug rock and walls that change while units move, also over
// the edges of the cube. The digests are those of the C++ before. Prints times with an argument.
#include "by_order.h"
#include "engine/core/Hash.h"
#include "engine/core/Random.h"
#include "engine/game/GameCore.h"
#include "engine/game/GameState.h"
#include "engine/game/fledge/MatchSession.h"
#include "engine/sim/Simulation.h"
#include <chrono>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

using namespace nemi;
namespace {
std::string number(uint32_t v) { return std::to_string(v); }
std::string bodyOf(Random& r, const char* id, int side, int radius, bool rock) {
    std::string faces, corners;
    for (int f = 0; f < 6; ++f) {
        faces += f ? ",{\"rows\":[" : "{\"rows\":[";
        for (int y = 0; y < side; ++y) {
            faces += y ? ",\"" : "\"";
            for (int x = 0; x < side; ++x) faces += rock && f != 4 && r.below(9) == 0 ? 'D' : '.';
            faces += "\"";
        }
        faces += "]}";
    }
    for (int i = 0; i < 6 * (side + 1) * (side + 1); ++i) corners += (i ? "," : "") + std::to_string(int(r.below(49)) - 16);
    return "{\"id\":\"" + std::string(id) + "\",\"kind\":\"planet\",\"radius\":" + std::to_string(radius) + ",\"faceSize\":" + std::to_string(side) +
           ",\"terrain\":{\"faces\":[" + faces + "],\"corners\":[" + corners + "]}}";
}
std::unique_ptr<Simulation> start(bool sight, int side, int units, uint64_t seed) {
    Random r(seed);
    const std::string p = bodyOf(r, "p", side, side * 3 / 2, sight), q = bodyOf(r, "q", side / 2 + 1, side, false);
    const char* kinds[]{"scout", "tower", "drone", "flyer", "wall", "seer", "scout"};
    std::string list;
    for (int i = 0; i < units; ++i) {
        const bool other = i % 4 == 3;
        const int n = other ? side / 2 + 1 : side;
        const std::string kind = i == 2 ? "seer" : kinds[r.below(7) % (i % 9 ? 5 : 7)];
        const uint32_t face = r.below(6);
        const uint32_t x = i % 3 ? r.below(uint32_t(n - 3)) + 1 : r.below(2) * uint32_t(n - 1), y = i % 3 ? r.below(uint32_t(n - 4)) + 1 : r.below(2) * uint32_t(n - 1);
        if (kind == "wall" && i % 3 == 0) continue;
        list += std::string(list.empty() ? "" : ",") + "{\"type\":\"" + kind + "\",\"owner\":" + std::to_string(kind == "wall" ? 0 : 1 + i % 3) + ",\"at\":{\"body\":\"" +
                (other ? "q" : "p") + "\",\"face\":" + number(face) + ",\"x\":" + number(x) + (kind == "wall" ? "" : ".5") + ",\"y\":" + number(y) + (kind == "wall" ? "}}" : ".5}}");
    }
    SimConfig cfg;
    cfg.seed = seed;
    auto sim = std::make_unique<Simulation>(cfg, std::make_unique<game::GameCore>());
    sim->setup(Json::parse(std::string("{\"fogOfWar\": {\"lineOfSight\": ") + (sight ? "true" : "false") + R"(, "rockHeight": 1.5}, "victory": {"mode": "survive", "seconds": 900},
      "diggable": {"D": {"hardness": 2}}, "types": {"scout": {"move": {"speed": 3, "radius": 0.3}, "sight": 6},
        "tower": {"move": {"speed": 2, "radius": 0.3}, "sight": 11, "vision": {"eye": 2}}, "drone": {"move": {"speed": 3, "radius": 0.3}, "sight": 5, "vision": {"seesOver": true}},
        "flyer": {"move": {"speed": 3, "layer": "air", "radius": 0.3}, "sight": 5}, "seer": {"move": {"speed": 2, "radius": 0.3}, "sight": 60, "vision": {"eye": 5}},
        "wall": {"structure": {"footprint": [1, 3]}, "health": {"max": 500}, "vision": {"blocks": 2}}}})"),
               Json::parse(R"({"players": [{"name":"A","team":1,"start":{"body":"p","face":4,"x":4,"y":4}},{"name":"B","team":1,"start":{"body":"p","face":0,"x":4,"y":4}},
        {"name":"C","team":2,"start":{"body":"p","face":5,"x":4,"y":4}}],"world":{"start":"p","bodies":[)" + p + "," + q + "]},\"entities\":[" + list + "]}"));
    return sim;
}
void change(Simulation& sim, Random& r, bool ground) {
    auto& g = sim.world().resource<game::GameState>()->grid;
    const game::Surface& s = *g.surf;
    if (ground && !g.dig.empty())
        for (int k = 0; k < 6; ++k) {
            const int c = s.gridCell(0, int(r.below(6)), int(r.below(uint32_t(s.bodies[0].faceSize))), 1);
            g.dig[size_t(c)] = uint8_t(!g.dig[size_t(c)]);
        }
    sim.world().each<game::Unit, Transform>([&](Entity, game::Unit& u, Transform& t) {
        if (r.below(4)) return;
        if (ground && r.below(20) == 0) u.hp = Real{};
        const int b = s.bodyAt(t.pos), n = s.bodies[size_t(b)].faceSize;
        const int face = int(r.below(6)), x = int(r.below(uint32_t(n))), y = int(r.below(uint32_t(n)));
        const Vec3 a = s.cellCenter(s.gridCell(b, face, x, y));
        t.pos = Vec3{a.x + Real::fromRatio(int(r.below(9)) - 4, 16), a.y, a.z + Real::fromRatio(int(r.below(9)) - 4, 16)};
    });
}
uint64_t play(bool sight, uint64_t seed) {
    auto sim = start(sight, 18, 50, seed);
    Random r(seed + 5);
    Hasher all;
    for (int t = 0; t < 40; ++t) {
        if (t % 3 == 0) change(*sim, r, t % 2);
        game::runMatchSystem(*sim, game::MatchSystem::Vision);
        for (size_t p = 1; p < game::sideCount<game::SideVision>(sim->world()); ++p) {
            for (const uint8_t v : game::sideOf<game::SideVision>(sim->world(), p).cells) all.u32(v);
            for (const int32_t c : game::sideOf<game::SideVisibleCells>(sim->world(), p).cells) all.i32(c);
        }
    }
    return all.value();
}
// Measure the whole match handoff and vision pass at tick zero. Only step() advances the clock.
void times() {
    for (int sight = 0; sight < 2; ++sight)
        for (int what = 0; what < 3; ++what) {
            auto sim = start(sight, 64, 300, 3);
            Random r(9);
            double sum = 0;
            for (int t = 0; t < 40; ++t) {
                if (what) change(*sim, r, what == 2);
                const auto from = std::chrono::steady_clock::now();
                game::runMatchSystem(*sim, game::MatchSystem::Vision);
                if (t > 1) sum += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count();
            }
            std::printf("%s, %-12s %8.1f us\n", sight ? "sight" : "hills", what == 0 ? "nothing" : what == 1 ? "units" : "ground too", sum / 38);
        }
}
} // namespace

int main(int argc, char**) {
    if (argc > 1) return times(), 0;
    const uint64_t got[]{play(false, 1), play(false, 2), play(true, 1), play(true, 2)};
    const uint64_t want[]{0x11d8b5a258405183, 0x848847b7e2bdb702, BY_ORDER(0x7781053f26941684, 0xa9ea3bd91b25b0f1), BY_ORDER(0xa2abc73ec147678d, 0xae1fbcdc1a72727e)};
    int bad = 0;
    for (size_t i = 0; i < std::size(got); ++i)
        if (got[i] != want[i]) ++bad, std::printf("%zu: %016llx, not %016llx\n", i, (unsigned long long)got[i], (unsigned long long)want[i]);
    if (!bad) std::puts("planet sight: ok");
    return bad;
}
