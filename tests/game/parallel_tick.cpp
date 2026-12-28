// The parallel parts of the gameplay tick (path searches, avoidance, separation, target search, vision) against the
// same tick without workers: every checksum must be equal for every number of workers, also after a state restore and
// when the number of workers changes in the middle of a match.
// CTest parallel_tick.
#include "engine/core/WorkerPool.h"
#include "engine/data/JsonCompose.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"
#include "engine/sim/Simulation.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

using namespace aiverse;

namespace {
struct Scene {
    const char* name;
    std::string movement;       // rules "movement"
    std::string extra;          // more rules
    int size = 72, units = 320;
    uint32_t ticks = 160;
    uint64_t together = 500;    // at least this many path searches go through the batch
};

std::string rulesOf(const Scene& s) {
    return R"({"victory":{"mode":"survive","seconds":600},"movement":)" + s.movement + s.extra + R"(,"types":{
        "hall":{"structure":true,"footprint":[4,4],"health":{"max":1500}},
        "sword":{"health":{"max":90},"move":{"speed":3,"radius":0.35},"sight":8,
                 "weapons":[{"id":"cut","range":0.6,"damage":9,"cooldown":1}]},
        "bow":{"health":{"max":50},"move":{"speed":2.7,"radius":0.3},"sight":10,
               "weapons":[{"id":"arrow","range":6,"damage":6,"cooldown":1.5}]},
        "wagon":{"health":{"max":200},"move":{"speed":2,"radius":0.9},"sight":7,
                 "weapons":[{"id":"shot","range":8,"damage":15,"cooldown":3}]},
        "bird":{"health":{"max":60},"move":{"speed":4,"layer":"air","radius":0.4},"sight":9,
                "weapons":[{"id":"dive","range":3,"damage":8,"cooldown":2}]}}})";
}

std::string mapOf(const Scene& s) {
    const int n = s.size;
    Random rng(11);
    std::vector<std::string> rows(size_t(n), std::string(size_t(n), '.'));
    for (int k = 0; k < n * n / 60; ++k) rows[size_t(rng.below(uint32_t(n)))][size_t(rng.below(uint32_t(n)))] = '#';
    for (int y = 0; y < n; ++y) if (y % 17 > 3) rows[size_t(y)][size_t(n / 2)] = '#';   // a wall with gaps
    std::string m = R"({"name":"parallel","size":[)" + std::to_string(n) + "," + std::to_string(n) +
                    R"(],"players":[{"name":"A","team":1},{"name":"B","team":2},{"name":"C","team":1}],"terrain":{"rows":[)";
    for (int y = 0; y < n; ++y) m += (y ? ",\"" : "\"") + rows[size_t(y)] + "\"";
    return m + R"(]},"entities":[{"type":"hall","owner":1,"pos":[6,6]},{"type":"hall","owner":2,"pos":[)" +
           std::to_string(n - 6) + "," + std::to_string(n - 6) + "]}]}";
}

std::unique_ptr<Simulation> start(const Scene& s) {
    SimConfig cfg;
    cfg.seed = 5;
    auto sim = std::make_unique<Simulation>(cfg, std::make_unique<game::GameCore>());
    sim->setup(Json::parse(rulesOf(s)), Json::parse(mapOf(s)));
    auto& core = sim->module().as<game::GameCore>();
    const auto& grid = core.state(*sim).grid;
    static const char* const kTypes[] = {"sword", "bow", "sword", "wagon", "bow", "bird", "sword"};
    Random rng(23);
    std::vector<Entity> side[4];
    for (int made = 0; made < s.units;) {
        const uint8_t owner = uint8_t(1 + made % 3);
        const int x = 3 + int(rng.below(uint32_t(s.size / 2 - 5))) + (owner == 2 ? s.size / 2 + 1 : 0), y = 3 + int(rng.below(uint32_t(s.size - 6)));
        if (!grid.passable(x, y, game::kLayerGround)) continue;
        side[owner].push_back(core.spawn(*sim, uint16_t(core.rules().findType(kTypes[size_t(made) % std::size(kTypes)])), owner, grid.cellCenter(x, y)));
        ++made;
    }
    // every kind of order whose searches may wait, one command per unit so each asks for its own path
    for (uint8_t owner = 1; owner <= 3; ++owner)
        for (size_t i = 0; i < side[owner].size(); ++i) {
            Command c;
            c.player = owner;
            c.units = {side[owner][i]};
            const int x = owner == 2 ? 4 + int(rng.below(uint32_t(s.size / 3))) : s.size - 4 - int(rng.below(uint32_t(s.size / 3)));
            c.point = grid.cellCenter(x, 3 + int(rng.below(uint32_t(s.size - 6))));
            c.type = i % 5 == 0 ? game::kCmdMove : i % 5 == 1 ? game::kCmdPatrol : game::kCmdAttack;
            sim->submit(c);
        }
    return sim;
}

void orders(Simulation& sim, const Scene& s) {   // new goals during the match, also into blocked cells
    if (sim.tick() % 25 != 10) return;
    Random rng(sim.tick());
    std::vector<std::pair<Entity, uint8_t>> units;
    sim.world().eachExistingConst<game::Mobile>([&](Entity e, const game::Mobile&) {
        if (rng.below(4) == 0) units.push_back({e, sim.world().tryGetConst<Owner>(e)->player});
    });
    for (auto [e, owner] : units) {
        Command c;
        c.player = owner;
        c.units = {e};
        c.type = rng.below(3) == 0 ? game::kCmdMove : game::kCmdAttack;
        c.point = Vec3{Real::fromInt(int(rng.below(uint32_t(s.size)))), Real{}, Real::fromInt(int(rng.below(uint32_t(s.size))))};
        sim.submit(c);
    }
}

void runScene(const Scene& s) {
    std::vector<uint64_t> want;
    {
        auto sim = start(s);
        while (sim->tick() < s.ticks) { orders(*sim, s); sim->step(); want.push_back(sim->checksum()); }
        AIVERSE_TEST_CHECK(sim->module().as<game::GameCore>().batchedPaths() == 0);   // no workers: searched at once
    }
    uint64_t batched = 0;
    for (size_t workers : {1u, 3u, 7u}) {
        auto pool = std::make_shared<WorkerPool>(workers);
        auto sim = start(s);
        sim->setWorkers(pool);
        while (sim->tick() < s.ticks) { orders(*sim, s); sim->step(); AIVERSE_TEST_CHECK(sim->checksum() == want[sim->tick() - 1]); }
        batched = sim->module().as<game::GameCore>().batchedPaths();
        AIVERSE_TEST_CHECK(batched >= s.together);
    }
    // a restored state continues equally, with copy-on-write snapshots and with workers coming and going
    for (bool cow : {false, true}) {
        auto pool = std::make_shared<WorkerPool>(3);
        auto sim = start(s);
        if (cow) sim->world().enableCowSnapshots();
        sim->setWorkers(pool);
        SimSnapshot snap;
        while (sim->tick() < s.ticks / 2) { orders(*sim, s); sim->step(); }
        sim->saveState(snap);
        const uint64_t at = sim->checksum();
        for (int round = 0; round < 2; ++round) {
            while (sim->tick() < s.ticks) {
                sim->setWorkers(round && sim->tick() % 3 == 0 ? nullptr : pool);
                orders(*sim, s);
                sim->step();
                AIVERSE_TEST_CHECK(sim->checksum() == want[sim->tick() - 1]);
            }
            sim->loadState(snap);
            AIVERSE_TEST_CHECK(sim->checksum() == at);
        }
    }
    std::printf("  %-22s %u ticks equal with 0, 1, 3 and 7 workers, %llu searches together\n", s.name, s.ticks, static_cast<unsigned long long>(batched));
}

// A template with its own bots (planets: cube-sphere grid; skirmish: economy orders between the fighters' ones).
void runTemplate(const std::string& name, const std::string& map, uint32_t ticks) {
    const std::string dir = std::string(AIVERSE_TEMPLATES_DIR) + "/" + name;
    const auto read = [](const std::string& path, std::string& out) {
        std::ifstream f(path, std::ios::binary);
        if (!f) return false;
        out.assign(std::istreambuf_iterator<char>(f), {});
        return true;
    };
    std::vector<uint64_t> want;
    for (size_t workers : {0u, 5u}) {
        SimConfig cfg;
        cfg.seed = 3;
        Simulation sim(cfg, std::make_unique<game::GameCore>());
        sim.setup(readComposedJson(dir + "/rules.json", read), Json::parseFile(dir + "/" + map));
        sim.setWorkers(std::make_shared<WorkerPool>(workers));
        std::vector<game::ComputerPlayer> bots;
        for (auto& p : sim.players()) bots.emplace_back(p.slot, cfg.seed);
        for (uint32_t t = 0; t < ticks; ++t) {
            for (auto& b : bots) b.update(sim);
            sim.step();
            if (t % 20) continue;
            if (!workers) want.push_back(sim.checksum());
            else AIVERSE_TEST_CHECK(sim.checksum() == want[t / 20]);
        }
    }
    std::printf("  %-22s %u ticks equal with 0 and 5 workers\n", name.c_str(), ticks);
}

// solvePaths against findPath on one grid: plain, soft cells, clearance, blocked goals, HPA* sized maps.
void runGrids() {
    WorkerPool pool(6);
    for (int size : {60, 300}) {
        game::MapGrid g;
        g.init(size, size);
        Random rng{uint64_t(size)};
        const auto at = [&] { return int(rng.below(uint32_t(size))); };
        for (int k = 0; k < size * size / 9; ++k) g.flags[size_t(g.index(at(), at()))] = game::kCellWater;
        g.invalidatePathing();
        for (int k = 0; k < size; ++k) g.markSoft(at(), at());
        for (int round = 0; round < 4; ++round) {
            g.blockedGoalNearest = round % 2 == 1;
            g.block(at() / 2, at() / 2, 5, 3, 1);
            std::vector<game::MapPathJob> jobs(200);
            std::vector<std::vector<Vec3>> want(jobs.size());
            std::vector<char> found(jobs.size());
            std::vector<game::MapPathJob*> open;
            std::vector<std::unique_ptr<game::PathSearch>> lanes;
            for (size_t i = 0; i < jobs.size(); ++i) {
                auto& j = jobs[i];
                j.from = g.cellCenter(at(), at()); j.to = g.cellCenter(at(), at()); j.layer = game::kLayerGround;
                j.clear = int(i % 3); j.soft = i % 4 == 1; j.maxNodes = i % 7 ? 40000 : 90;
                found[i] = g.findPath(j.from, j.to, j.layer, want[i], j.maxNodes, j.clear, j.soft);
            }
            const int hpa = g.hpaStats[0] + g.hpaStats[1];
            for (auto& j : jobs) if (!g.openPath(j)) open.push_back(&j);
            g.solvePaths(open, &pool, lanes);
            AIVERSE_TEST_CHECK(open.size() > 50 && lanes.size() == 7);
            AIVERSE_TEST_CHECK((size == 300) == (g.hpaStats[0] + g.hpaStats[1] > hpa));
            for (size_t i = 0; i < jobs.size(); ++i) AIVERSE_TEST_CHECK(jobs[i].out == want[i] && jobs[i].found == bool(found[i]));
        }
    }
    std::printf("  grids                  searches on 7 lanes equal findPath\n");
}
} // namespace

int main() try {
    runGrids();
    const std::string plain = "{}";
    runScene({"crowd", plain, ""});
    runScene({"cliffs and sight", plain, R"(,"heights":{"blockVision":true},"fogOfWar":{"lineOfSight":true})"});
    runScene({"nearest goals", R"({"blockedGoals":"nearest"})", ""});
    runScene({"navigation mesh", R"({"pathfinding":"navmesh"})", "", 72, 320, 160, 0});
    runScene({"big map", plain, "", 270, 200, 80, 100});
    runScene({"queued searches", R"({"pathRequests":"async","pathBudget":24})", "", 72, 320, 160, 0});
    runScene({"pipelined avoidance", R"({"avoidanceTiming":"pipelined"})", ""});
    runScene({"overkill", plain, R"(,"targeting":{"overkill":true})"});
    runTemplate("skirmish", "maps/valley.json", 1200);
    runTemplate("planets", "maps/two_worlds.json", 600);
    std::printf("parallel tick: OK\n");
    return 0;
} catch (const std::exception& e) {
    std::fprintf(stderr, "%s\n", e.what());
    return 1;
}
