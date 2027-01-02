// What units see on flat maps (engine/fledge/fog_sight.fdg via game/vision.fdg): cliffs, hills, undug rock, walls and smoke that change while units
// move. The digests are those of the C++ before. Prints times with an argument.
#include "engine/core/Hash.h"
#include "engine/core/Random.h"
#include "engine/game/GameCore.h"
#include "engine/game/GameState.h"
#include "engine/game/VisionLos.h"
#include "engine/game/fledge/MatchSession.h"
#include "engine/sim/Simulation.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

using namespace nemi;
namespace {
std::string rulesOf(int kind, int ellipse) {
    const std::string fog = "\"fogOfWar\": {\"lineOfSight\": " + std::string(kind == 1 ? "true" : "false") + ", \"rockHeight\": 2, \"ellipse\": " + std::to_string(ellipse) + "},";
    return "{" + fog + (kind == 2 ? "\"terrain\": {\"model\": \"heightfield\"}," : "") + R"("victory": {"mode": "survive", "seconds": 900}, "diggable": {"D": {"hardness": 2}},
      "types": {"scout": {"move": {"speed": 3}, "sight": 9}, "tower": {"move": {"speed": 2}, "sight": 14, "vision": {"eye": 4}},
        "drone": {"move": {"speed": 3}, "sight": 8, "vision": {"seesOver": true}}, "flyer": {"move": {"speed": 4, "layer": "air"}, "sight": 7},
        "wall": {"structure": {"footprint": [1, 4]}, "health": {"max": 500}, "vision": {"blocks": 3}}, "eagle": {"move": {"speed": 2}, "sight": 100, "vision": {"eye": 9}},
        "post": {"structure": {"footprint": [2, 2]}, "health": {"max": 500}, "sight": 6}}})";
}
std::unique_ptr<Simulation> start(int kind, int w, int h, int units, uint64_t seed) {
    Random r(seed);
    std::string rows, corners, list;
    for (int i = 0; i < (w + 1) * (h + 1); ++i) corners += (i ? "," : "") + std::to_string(r.below(33));
    for (int y = 0; y < h; ++y) {
        rows += y ? ",\"" : "\"";
        for (int x = 0; x < w; ++x) rows += kind == 1 && r.below(9) == 0 ? 'D' : '.';
        rows += "\"";
    }
    const char* kinds[]{"scout", "tower", "drone", "flyer", "wall", "post", "scout"};
    for (int i = 0; i < units; ++i) {
        const int x = int(r.below(uint32_t(w - 12))) + 6, y = int(r.below(uint32_t(h - 12))) + 6;
        list += std::string(i ? "," : "") + "{\"type\":\"" + (i == 3 ? "eagle" : kinds[r.below(7)]) + "\",\"owner\":" + std::to_string(1 + i % 3) + ",\"pos\":[" + std::to_string(x) + ".5," +
                std::to_string(y) + ".5]}";
    }
    SimConfig cfg;
    cfg.seed = seed;
    auto sim = std::make_unique<Simulation>(cfg, std::make_unique<game::GameCore>());
    sim->setup(Json::parse(rulesOf(kind, 1 + int(seed % 2))),
               Json::parse("{\"size\":[" + std::to_string(w) + "," + std::to_string(h) + R"(],"players":[{"name":"A","team":1},{"name":"B","team":1},{"name":"C","team":2}],"terrain":{"rows":[)" + rows + "]" +
                           (kind == 2 ? ",\"corners\":[" + corners + "]" : "") + "},\"entities\":[" + list + "]}"));
    return sim;
}
// Units jump, ground, rock and walls change.
void change(Simulation& sim, Random& r, int cells) {
    auto& g = sim.world().resource<game::GameState>()->grid;
    for (int k = 0; k < cells; ++k) {
        const int x0 = int(r.below(uint32_t(g.w - 6))), y0 = int(r.below(uint32_t(g.h - 6))), v = int(r.below(97));
        for (int y = y0; y < y0 + 4; ++y)
            for (int x = x0; x < x0 + 3; ++x) {
                if (g.hf) g.corner[size_t(g.cornerIndex(x, y))] = int16_t(g.corner[size_t(g.cornerIndex(x, y))] + v - 48);
                else g.level[size_t(g.index(x, y))] = int8_t(v % 3);
            }
        if (!g.dig.empty()) g.dig[size_t(y0 * g.w + x0)] = uint8_t(v % 2);
    }
    sim.world().each<game::Unit, Transform>([&](Entity, game::Unit& u, Transform& t) {
        if (r.below(4)) return;
        if (r.below(20) == 0) u.hp = Real{};
        const int64_t x = int64_t(r.below(uint32_t(g.w * 8))), z = int64_t(r.below(uint32_t(g.h * 8)));
        t.pos.x = Real::fromRatio(x, 8), t.pos.z = Real::fromRatio(z, 8);
    });
}
uint64_t play(int kind, uint64_t seed) {
    auto sim = start(kind, 71, 50, 60, seed);
    auto& gs = *sim->world().resource<game::GameState>();
    Random r(seed + 5);
    Hasher all;
    for (int t = 0; t < 40; ++t) {
        if (t % 3 != 1) change(*sim, r, t % 5 ? 2 : 0);
        game::runMatchSystem(*sim, game::MatchSystem::Vision);
        for (size_t p = 1; p < game::sideCount<game::SideVision>(sim->world()); ++p) {
            for (const uint8_t v : game::sideOf<game::SideVision>(sim->world(), p).cells) all.u32(v);
            for (const int32_t c : game::sideOf<game::SideVisibleCells>(sim->world(), p).cells) all.i32(c);
        }
        for (const int64_t v : gs.visionBase) all.i64(v);
        for (const int64_t v : gs.visionOcc) all.i64(v);
    }
    std::vector<uint8_t> box;
    if (!gs.visionOcc.empty())
        for (int i = 0; i < 60; ++i) {
            const game::VisionFlatViewer v{int32_t(r.below(71)), int32_t(r.below(50)), i % 25 - 1, 0, uint32_t(i % 3 == 0)};
            auto eye = v;
            eye.eye = v.mode ? i % 3 : gs.visionBase[size_t(v.cy * 71 + v.cx)] + 100;
            game::visionFlatViewerCells(gs.visionOcc.data(), gs.visionBase.data(), gs.grid.level.data(), 71, 50, 1 + i % 2, 60, eye, box);
            all.bytes(box.data(), box.size());
        }
    return all.value();
}
// Measure the whole match handoff and vision pass at tick zero. Only step() advances the clock.
void times() {
    for (int kind = 0; kind < 3; ++kind)
        for (int what = 0; what < 3; ++what) {
            auto sim = start(kind, 256, 256, 400, 3);
            Random r(9);
            double sum = 0;
            for (int t = 0; t < 40; ++t) {
                if (what) change(*sim, r, what == 2 ? 3 : 0);
                const auto from = std::chrono::steady_clock::now();
                game::runMatchSystem(*sim, game::MatchSystem::Vision);
                if (t) sum += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count();
            }
            std::printf("%s, %-12s %8.1f us\n", kind == 0 ? "cliffs" : kind == 1 ? "sight " : "hills ", what == 0 ? "nothing" : what == 1 ? "units" : "ground too", sum / 39);
        }
}
} // namespace

int main(int argc, char**) {
    if (argc > 1) return times(), 0;
    const uint64_t got[]{play(0, 1), play(0, 2), play(1, 1), play(1, 2), play(2, 1), play(2, 2)};
    const uint64_t want[]{0x4c41e514ee6de7f2, 0x359822f251243f69, 0x2eecf84a5752efa4, 0x0c4f11bf705699d9, 0xeaf25b2f4ac601a0, 0xe52382bc02613e75};
    int bad = 0;
    for (size_t i = 0; i < std::size(got); ++i)
        if (got[i] != want[i]) ++bad, std::printf("%zu: %016llx, not %016llx\n", i, (unsigned long long)got[i], (unsigned long long)want[i]);
    if (!bad) std::puts("fog sight: ok");
    return bad;
}
