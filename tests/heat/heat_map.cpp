// Heat in a match: a wall of ice closes a road until a fire melts it, a pond that freezes carries, a save goes on the same.
#include "engine/game/GameCore.h"
#include "engine/world/heat/HeatEcs.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
using namespace aiverse;

static std::unique_ptr<Simulation> match(const char* heat) {
    std::string rows;
    for (int y = 0; y < 12; ++y) rows += std::string(y ? "," : "") + "\"" + std::string(24, '.') + "\"";
    auto sim = std::make_unique<Simulation>(SimConfig{}, std::make_unique<game::GameCore>());
    sim->setup(Json::parse(R"({"victory":{"mode":"score","seconds":1000000,"keyLoses":false},"types":{"unit":{}}})"),
               Json::parse(R"({"size":[24,12],"players":[{"name":"A","team":1}],"terrain":{"rows":[)" + rows + R"(]},"heat":)" + heat + "}"));
    return sim;
}
static bool walks(Simulation& sim) {
    std::vector<Vec3> way;
    auto& g = sim.module().getIf<game::GameCore>()->state(sim).grid;
    return g.passable(10, 5, game::kLayerGround) && g.findPath(g.cellCenter(2, 5), g.cellCenter(20, 5), game::kLayerGround, way) && !way.empty();
}
static const heat::HeatVolume& volume(Simulation& sim) {
    const heat::HeatVolume* found = nullptr;
    static_cast<const World&>(sim.world()).eachExistingConst<heat::HeatVolume>([&](Entity, const heat::HeatVolume& v) { found = &v; });
    AIVERSE_TEST_CHECK(found);
    return *found;
}
int main() {
    const char* wall = R"({"volumes":[{"at":[10,0,0],"size":[1,2,12],"cell":0.25,"ambient":-5,"speed":600,"walls":true,"drains":true,"matter":[{"is":"ice","at":[0,0,0],"size":[1,2,12],"temperature":-8}]}],
        "sources":[{"at":[10.5,0.8,5.5],"radius":3,"temperature":1200,"wind":10}]})";
    auto sim = match(wall);
    AIVERSE_TEST_CHECK(!walks(*sim));
    int ticks = 0;
    std::string save;
    uint64_t middle = 0;
    for (; ticks < 3000 && !walks(*sim); ++ticks) sim->step();
    std::cout << "the wall opened after " << ticks << " ticks, " << volume(*sim).melted << " cells melted" << std::endl;
    AIVERSE_TEST_CHECK(ticks > 20 && ticks < 3000 && volume(*sim).melted > 0);
    const auto& grid = sim->module().getIf<game::GameCore>()->state(*sim).grid;
    AIVERSE_TEST_CHECK(!grid.passable(10, 0, game::kLayerGround));                  // far from the fire it stands
    // state goes into snapshots, two runs are the same
    SimSnapshot snap;
    sim->saveState(snap);
    for (int i = 0; i < 60; ++i) sim->step();
    middle = sim->checksum();
    const uint64_t field = volume(*sim).field.checksum();
    sim->loadState(snap);
    for (int i = 0; i < 60; ++i) sim->step();
    AIVERSE_TEST_CHECK(sim->checksum() == middle && volume(*sim).field.checksum() == field);

    auto pond = match(R"({"volumes":[{"at":[8,-1,0],"size":[5,1,12],"cell":0.25,"ambient":-40,"speed":3000,"walls":true,"matter":[{"is":"water","at":[0,0,0],"size":[5,1,12],"temperature":4}]}]})");
    AIVERSE_TEST_CHECK(!walks(*pond));
    for (ticks = 0; ticks < 3000 && !walks(*pond); ++ticks) pond->step();
    std::cout << "the pond carries after " << ticks << " ticks, " << volume(*pond).frozen << " cells froze" << std::endl;
    AIVERSE_TEST_CHECK(ticks > 5 && ticks < 3000);

    const auto refuses = [&](const char* json, const char* where) {
        try { match(json); } catch (const std::exception& e) {
            if (std::string(e.what()).find(where) == std::string::npos) std::cerr << e.what() << "\n";
            AIVERSE_TEST_CHECK(std::string(e.what()).find(where) != std::string::npos);
            return;
        }
        AIVERSE_TEST_CHECK(!"accepted");
    };
    refuses(R"({"volumes":[{"at":[0,0,0]}]})", "heat.volumes[0]: size");
    refuses(R"({"volumes":[{"at":[0,0,0],"size":[4,2,4],"matter":[{"is":"cheese","at":[0,0,0],"size":[1,1,1]}]}]})", "heat.volumes[0].matter[0]: is");
    refuses(R"({"volumes":[{"at":[0,0,0],"size":[4,2,4],"mater":[]}]})", "unknown key 'mater'");
    refuses(R"({"sources":[{"at":[0,0,0],"temperature":"hot"}]})", "heat.sources[0]: temperature");
    refuses(R"({"volumes":[{"at":[0,0,0],"size":[400,400,400],"cell":0.02}]})", "heat.volumes[0]");
    std::cout << "heat in a match: OK\n";
}
