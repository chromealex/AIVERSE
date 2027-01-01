// Fields over a map (engine/fledge/map_fields.fdg behind engine/game/GridFields.h): the digests are those of the C++ before, in both numbers of the simulation
// the same rules. Prints times with an argument.
#include "engine/core/Archive.h"
#include "engine/core/Hash.h"
#include "engine/game/GameCore.h"
#include "engine/game/GridFields.h"
#include "engine/sim/Simulation.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

using namespace nemi;
namespace {
const char* kRules = R"J({"victory": {"mode": "survive", "seconds": 900}, "statuses": {"wet": {"mods": [{"stat": "speed", "mul": 0.9}]}},
  "damageTable": {"fire": {"none": 1}}, "resources": {"gold": {"start": 0}},
  "fields": {
    "fuel": {"type": "int", "min": 0, "max": 100, "default": 6},
    "fire": {"type": "int", "min": 0, "max": 100,
      "kernels": [{"type": "spread", "period": 1, "above": 1, "set": 100, "chance": 0.1, "fuelChance": 0.02, "fuel": {"field": "fuel", "min": 1, "terrain": ","}},
                  {"type": "consume", "period": 1, "fuel": "fuel", "amount": 1, "above": 1, "out": 0}],
      "effects": [{"type": "damage", "above": 1, "perSecond": 10, "damageType": "fire", "period": 5}, {"type": "blockMove", "above": 90}, {"type": "blockVision", "above": 50}]},
    "water": {"type": "fixed", "min": 0, "max": 50,
      "kernels": [{"type": "flow", "period": 1, "rate": 0.5, "unitsPerHeight": 1, "minDepth": 0.01}, {"type": "decay", "period": 7, "percent": 0.01}],
      "effects": [{"type": "status", "above": 0.2, "status": "wet"}, {"type": "speed", "above": 0.5, "mul": 0.5}, {"type": "reveal", "above": 1}]},
    "mud": {"type": "int", "min": -50, "max": 5000, "default": 3, "kernels": [{"type": "flow", "period": 1, "rate": 0.7, "neighbours": 8}]},
    "creep": {"type": "int", "min": 0, "max": 100, "perPlayer": true, "resolution": 2,
      "kernels": [{"type": "diffuse", "period": 2, "rate": 0.5}, {"type": "decay", "period": 5, "amount": 1}],
      "effects": [{"type": "yield", "resource": "gold", "above": 20, "perSecond": 0.05, "scaled": true}, {"type": "reveal", "above": 10}, {"type": "blockMove", "above": 70}]},
    "heat": {"type": "int", "min": -1000, "max": 1000000, "default": -7, "kernels": [{"type": "diffuse", "period": 1, "rate": 0.4, "neighbours": 8}, {"type": "decay", "period": 1, "amount": 1}]},
    "moss": {"type": "int", "min": 0, "max": 9, "resolution": 4, "kernels": [{"type": "spread", "period": 3, "neighbours": 8, "above": 2, "below": 1, "set": 5}]}},
  "types": {"hive": {"structure": {"footprint": [2, 2]}, "health": {"max": 500}, "field": {"creep": {"emit": 60, "radius": 4, "mode": "max", "period": 5}}},
    "grunt": {"health": {"max": 200}, "move": {"speed": 2, "radius": 0.4}, "weapons": [{"range": 1, "damage": 1}], "field": {"heat": {"emit": 900, "radius": 3, "period": 3}}}}})J";

std::string mapOf(int w, int h) {
    std::string rows;
    for (int y = 0; y < h; ++y) {
        rows += y ? ",\"" : "\"";
        for (int x = 0; x < w; ++x) rows += (x * 7 + y * 13) % 11 < 4 ? ',' : '.';
        rows += "\"";
    }
    return "{\"size\":[" + std::to_string(w) + "," + std::to_string(h) + R"(],"players":[{"name":"A","team":1},{"name":"B","team":2}],"terrain":{"rows":[)" + rows +
           R"(]},"entities":[{"type":"hive","owner":1,"pos":[6,6]},{"type":"hive","owner":2,"pos":[42,26]},{"type":"grunt","owner":1,"pos":[20.5,10.5]},{"type":"grunt","owner":2,"pos":[30.5,20.5]}],
      "gridFields":{"fire":{"fill":[{"rect":[18,8,2,2],"value":100}]},"water":{"fill":[{"circle":[30,20,2.5],"value":20},{"circle":[29.3,18.1,3],"value":7.25,"mode":"add"}]},
        "mud":{"fill":[{"rect":[1,1,9,14],"value":4000},{"rect":[-3,3,6,2],"value":4500,"mode":"max"}]},"creep":{"fill":[{"rect":[0,9,4,4],"value":90,"layer":2}]},
        "moss":{"fill":[{"rect":[3,3,1,1],"value":3}]}}})";
}
uint64_t values(const std::vector<int32_t>& v) {
    Hasher h;
    for (const int32_t x : v) h.i32(x);
    return h.value();
}
struct Run {
    std::unique_ptr<Simulation> sim;
    game::GameCore& core() { return sim->module().as<game::GameCore>(); }
    int field(const char* id) { return game::gridFieldFind(*game::gridFieldsData(sim->world()), id); }
    Run(int w, int h, uint64_t seed) {
        SimConfig cfg;
        cfg.seed = seed;
        sim = std::make_unique<Simulation>(cfg, std::make_unique<game::GameCore>());
        sim->setup(Json::parse(kRules), Json::parse(mapOf(w, h)));
    }
};
uint64_t play(int w, int h, uint64_t seed, bool tell) {
    Run r(w, h, seed);
    Simulation& sim = *r.sim;
    Hasher all;
    game::gridFieldAddHook(sim.world(), r.field("fire"), 50, false);
    game::gridFieldAddHook(sim.world(), r.field("fuel"), 3, true);
    game::gridFieldAddHook(sim.world(), r.field("creep"), 30, false);
    game::gridFieldSetSpreadScale(sim.world(), r.field("moss"), Real::fromRatio(2, 3));
    Random chance(seed);
    auto& store = *game::gridFieldStore(sim);
    for (int t = 0; t < 60; ++t) {
        for (int k = 0; k < 6; ++k) {
            const int field = int(chance.below(7)), mode = int(chance.below(3)), layer = int(chance.below(3));
            const int x = int(chance.below(uint32_t(w))) - 2, z = int(chance.below(uint32_t(h))) - 2, v = int(chance.below(200000)) - 1000;
            const Real radius = Real::fromRatio(int64_t(chance.below(500)), 100);
            all.u32(uint32_t(game::gridFieldWrite(sim, r.core(), field, x, z, layer, v, mode)));
            if (k == 1) all.u32(uint32_t(game::gridFieldFillRect(sim, r.core(), field, x, z, x - 5, z + 4, layer, v, mode)));
            if (k == 2) all.u32(uint32_t(game::gridFieldFillCircle(sim, r.core(), field, Real::fromInt(x) + radius, Real::fromInt(z), radius, layer, v, mode)));
        }
        game::tickGridFields(sim, r.core());
        game::hashGridFields(sim, all);
        for (auto& f : store.fields) {
            all.u32(f.version);
            for (auto n : f.live) all.u32(n);
            for (auto n : f.blockOn) all.u32(n);
        }
        all.u64(sim.rng().state());
        game::gridFieldVisionBlockers(sim, [&](int x, int y, int64_t high) { all.u32(uint32_t(x)); all.u32(uint32_t(y)); all.u64(uint64_t(high)); });
        game::gridFieldReveal(sim, [&](uint8_t p, size_t i) { all.u32(p); all.u64(i); });
        const auto& g = r.core().state(sim).grid;
        for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) all.u32(g.passable(x, y, game::kLayerGround));
        for (auto& c : store.crossings) { all.u32(c.hook); all.u32(c.layer); all.i32(c.cell); all.i32(c.value); }
        store.crossings.clear();
        if (t % 10 == 9) sim.step();
    }
    all.u64(game::gridFieldCellsVisited(sim.world()));
    for (auto& f : store.fields) {
        const std::string text = game::encodeFieldRle(f.v);
        std::vector<int32_t> back;
        if (!game::decodeFieldRle(text, f.v.size(), back) || back != f.v || game::decodeFieldRle(text, f.v.size() + 1, back)) return 0;
        all.bytes(text.data(), text.size());
    }
    std::string bytes, again;
    Archive out(&bytes);
    game::ioGridFields(sim, out);
    all.bytes(bytes.data(), bytes.size());
    const auto before = store;
    for (auto& f : store.fields) { std::fill(f.live.begin(), f.live.end(), uint16_t(9)); std::fill(f.v.begin(), f.v.end(), 77); }
    Archive in(static_cast<const std::string&>(bytes));
    game::ioGridFields(sim, in);
    for (size_t i = 0; i < store.fields.size(); ++i) if (store.fields[i].v != before.fields[i].v || store.fields[i].live != before.fields[i].live || store.fields[i].blockOn != before.fields[i].blockOn) return 1;
    if (tell) for (auto& f : store.fields) std::printf("  %016llx %d\n", (unsigned long long)values(f.v), int(f.version));
    all.u64(sim.checksum());
    return all.value();
}

template <class F> void time(const char* name, int n, F&& f) {
    double best = 1e9;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%-22s %10.3f us\n", name, best);
}
void times() {
    for (const char* id : {"fuel", "fire", "water", "mud", "creep", "heat", "moss"}) {
        // One field with its kernels alone, all of a map of 256 by 256 cells in use.
        Run r(256, 256, 1);
        auto& D = *r.sim->world().resourceConst<game::GridFieldsConfig>()->data;
        const int f = r.field(id);
        for (int i = 0; i < int(D.defs.size()); ++i) if (i != f) D.defs[size_t(i)].kernels.clear();
        for (auto& d : D.defs) d.effects.clear();
        for (auto& e : D.emitters) e.clear();
        for (auto& b : D.blockEffect) b = -1;
        for (auto& k : D.defs[size_t(f)].kernels) k.period = 1, k.phase = 0;
        auto& store = *game::gridFieldStore(*r.sim);
        const auto start = store;
        for (int x = 0; x < 256 / D.defs[size_t(f)].resolution; ++x)
            for (int z = 0; z < 256 / D.defs[size_t(f)].resolution; ++z)
                game::gridFieldWrite(*r.sim, r.core(), f, x, z, D.defs[size_t(f)].perPlayer ? 1 : 0, (x * 7919 + z * 104729) % 97 + (std::string(id) == "water" ? 65536 * (x % 9) : 0), 0);
        const auto full = store;
        time(id, 5, [&](int i) { if (!i) store = full; game::tickGridFields(*r.sim, r.core()); });
        if (std::string(id) != "heat") continue;
        store = start;
        time("write", 10000, [&](int i) { game::gridFieldWrite(*r.sim, r.core(), f, i % 256, i % 199, 0, i, 0); });
        time("circle 3", 1000, [&](int i) { game::gridFieldFillCircle(*r.sim, r.core(), f, Real::fromInt(i % 200), Real::fromInt(50), Real::fromInt(3), 0, i, 1); });
        time("circle 20", 100, [&](int i) { game::gridFieldFillCircle(*r.sim, r.core(), f, Real::fromInt(i % 200), Real::fromInt(50), Real::fromInt(20), 0, i, 1); });
        store = start;
        time("idle", 1000, [&](int) { game::tickGridFields(*r.sim, r.core()); });
        store = full;
        std::string text;
        time("text", 5, [&](int) { text = game::encodeFieldRle(store.fields[size_t(f)].v); });
        std::vector<int32_t> back;
        time("text back", 5, [&](int) { game::decodeFieldRle(text, 65536, back); });
        time("save", 5, [&](int) { std::string bytes; Archive a(&bytes); game::ioGridFields(*r.sim, a); });
    }
}
} // namespace

int main(int argc, char**) {
    if (argc > 1) return times(), 0;
    const uint64_t got[]{play(48, 32, 7, false), play(61, 45, 11, false), play(130, 70, 5, false)};
    const uint64_t want[]{0x9f444b1df5539fd0, 0x98130c4cc0195f5b, 0xd2cfdf4585ae4165};
    int bad = 0;
    for (size_t i = 0; i < std::size(got); ++i)
        if (got[i] != want[i]) ++bad, std::printf("%zu: %016llx, not %016llx\n", i, (unsigned long long)got[i], (unsigned long long)want[i]);
    if (!bad) std::puts("map fields: ok");
    return bad;
}
