// Soft ground in a match: a unit that walks leaves its steps, a truck two ruts, a flyer nothing; the same after a save.
#include "engine/game/GameCore.h"
#include "engine/world/ground/GroundEcs.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
using namespace aiverse;

static std::unique_ptr<Simulation> match(const std::string& ground) {
    std::string rows;
    for (int y = 0; y < 16; ++y) rows += std::string(y ? "," : "") + "\"" + std::string(24, '.') + "\"";
    auto sim = std::make_unique<Simulation>(SimConfig{}, std::make_unique<game::GameCore>());
    sim->setup(Json::parse(R"({"victory":{"mode":"score","seconds":1000000,"keyLoses":false},"types":{"soldier":{"hp":50,"radius":0.4,"move":{"speed":3}},"truck":{"hp":50,"radius":0.9,"move":{"speed":4}},"bird":{"hp":50,"move":{"speed":4,"layer":"air"}}}})"),
               Json::parse(R"({"size":[24,16],"players":[{"name":"A","team":1}],"terrain":{"rows":[)" + rows + R"(]},"entities":[{"type":"soldier","player":1,"pos":[3,4]},{"type":"truck","player":1,"pos":[3,8]},{"type":"bird","player":1,"pos":[3,12]}],"ground":)" + ground + "}"));
    return sim;
}
static const ground::GroundVolume& field(const Simulation& sim) {
    const ground::GroundVolume* found = nullptr;
    sim.world().eachExistingConst<ground::GroundVolume>([&](Entity, const ground::GroundVolume& v) { found = &v; });
    AIVERSE_TEST_CHECK(found);
    return *found;
}
static void walk(Simulation& sim, int ticks) {                // moved by hand: this test is about prints, not about orders
    for (int i = 0; i < ticks; ++i) {
        sim.world().each<game::Unit, Transform>([&](Entity, game::Unit&, Transform& t) { t.pos.x = t.pos.x + Real::fromRatio(1, 10); });
        sim.step();
    }
}
int main() {
    const std::string snow = R"({"fields":[{"at":[1,0,1],"size":[22,14],"is":"snow","depth":0.4,"cell":0.1,"bodies":[{"is":"clay","at":[18,0.45,10],"size":[0.8,0.6,0.8],"cells":[4,4,4]}]}],"loads":{"truck":{"kind":"wheels","mass":6000}}})";
    auto sim = match(snow);
    walk(*sim, 120);
    const auto deepest = [&](float z0, float z1) {
        const auto& f = field(*sim).field;
        float most = 0;
        for (int z = int(z0 * 10); z < int(z1 * 10); ++z) for (int x = 0; x < f.config().size[0]; ++x) most = std::max(most, .4f - float(f.at(x, z)) / ground::kMetre);
        return most;
    };
    const float soldier = deepest(1.5f, 4.5f), truck = deepest(5, 9), bird = deepest(11, 11.4f);
    std::cout << "deepest: soldier " << soldier << ", truck " << truck << ", bird " << bird << std::endl;
    AIVERSE_TEST_CHECK(soldier > .05f && soldier < .2f && truck > .05f && bird < .001f);
    int prints = 0;
    static_cast<const World&>(sim->world()).eachExistingConst<ground::GroundWalker>([&](Entity, const ground::GroundWalker& w) { prints += int(w.prints); if (w.prints) AIVERSE_TEST_CHECK(w.sink >= 0); });
    AIVERSE_TEST_CHECK(prints > 20);
    float height = 0;
    AIVERSE_TEST_CHECK(ground::groundHeight(sim->world(), 20, 3, height) && std::abs(height - .4f) < .01f && !ground::groundHeight(sim->world(), 23.5f, 3, height));

    SimSnapshot snap;
    sim->saveState(snap);
    walk(*sim, 40);
    const uint64_t later = sim->checksum(), land = field(*sim).field.checksum();
    sim->loadState(snap);
    walk(*sim, 40);
    AIVERSE_TEST_CHECK(sim->checksum() == later && field(*sim).field.checksum() == land);

    const auto refuses = [](const char* json, const char* where) {
        try { match(json); } catch (const std::exception& e) {
            if (std::string(e.what()).find(where) == std::string::npos) std::cerr << e.what() << "\n";
            AIVERSE_TEST_CHECK(std::string(e.what()).find(where) != std::string::npos);
            return;
        }
        AIVERSE_TEST_CHECK(!"accepted");
    };
    refuses(R"({"fields":[{"at":[0,0,0]}]})", "ground.fields[0]: size");
    refuses(R"({"fields":[{"at":[0,0,0],"size":[4,4],"is":"jam"}]})", "ground.fields[0]: is");
    refuses(R"({"fields":[{"at":[0,0,0],"size":[400,400],"cell":0.02}]})", "ground.fields[0]");
    refuses(R"({"fields":[{"at":[0,0,0],"size":[4,4],"bodies":[{"is":"steel","at":[1,1,1],"size":[1,1,1]}]}]})", "ground.fields[0].bodies[0]: is");
    refuses(R"({"fields":[],"loads":{"dragon":{"mass":9}}})", "ground.loads: unknown type 'dragon'");
    refuses(R"({"fields":[],"loads":{"truck":{"kind":"wings"}}})", "ground.loads.truck: kind");
    std::cout << "soft ground in a match: OK\n";
}
