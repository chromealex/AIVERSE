// What watches a playtest: stuck, idle and frozen matches and the pictures of them, with the digest of the C++ before the move.
#include "engine/playtest/Playtest.h"
#include "engine/sim/CommonComponents.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <random>

using namespace nemi;

static uint64_t mixed(uint64_t state, const std::string& text) {
    for (unsigned char c : text) state = (state ^ c) * 0x100000001b3ull;
    return state;
}

// Objects that walk to a goal, stand for a while or for ever, and now and then are gone.
struct Crowd {
    std::shared_ptr<std::mt19937> dice;
    std::vector<Entity> all;
    std::vector<std::pair<int, int>> goals;
    int wide = 60, tall = 40, quiet = 0;

    int roll(int n) { return int((*dice)() % unsigned(n)); }
    std::string name() const { return "crowd"; }
    void setup(Simulation& sim, const Json&, const Json&) {
        wide = 20 + roll(80), tall = 20 + roll(80), quiet = 200 + roll(1200);
        const bool plain = roll(4) == 0;
        for (int i = 3 + roll(40); i--;) {
            const Entity e = sim.world().create();
            const Vec3 p{Real::fromRatio(roll(wide * 16), 16), Real{}, Real::fromRatio(roll(tall * 16), 16)};
            sim.world().add<Transform>(e, Transform{p, p, Real{}});
            if (roll(5)) sim.world().add<Owner>(e, Owner{uint8_t(roll(12))});
            all.push_back(e);
            goals.push_back({roll(wide), roll(tall)});
        }
        sim.addSystem("crowd.walk", [this](Simulation& s) {
            for (size_t i = 0; i < all.size(); ++i) {
                auto& t = s.world().get<Transform>(all[i]);
                t.prevPos = t.pos;
                if (i % 3 == 0 || int(s.tick()) > quiet) continue;
                t.pos.x = t.pos.x + Real::fromRatio(roll(5) - 2, 8);
                if (roll(400) == 0) t.pos.z = Real::fromInt(roll(tall));
            }
        });
        Simulation* match = &sim;
        if (roll(6)) sim.registerDiagnosticSource(playtest::kIntentSource, [this, match, plain]() -> Simulation::DiagnosticReader {
            return [this, match, plain](uint64_t) {
                Json out = Json::object(), movers = Json::array();
                if (!plain) {
                    Json bounds = Json::array(), ground = Json::object(), rows = Json::array();
                    for (int v : {0, 0, wide, tall}) bounds.push(Json::number(int64_t(v)));
                    for (int y = 0; y < 5; ++y) rows.push(Json::string(std::string("#..#.##").substr(size_t(y % 4))));
                    ground.set("w", Json::number(int64_t(6))), ground.set("h", Json::number(int64_t(5))), ground.set("rows", rows);
                    out.set("bounds", bounds), out.set("terrain", ground);
                }
                for (size_t n = 0; n < all.size(); ++n) {
                    const size_t i = wide % 2 ? n : all.size() - 1 - n;
                    if ((match->tick() / 160 + i) % 7 == 0) continue;
                    const Vec3 at = static_cast<const Simulation*>(match)->world().tryGetConst<Transform>(all[i])->pos;
                    Json row = Json::array();
                    row.push(Json::number(int64_t(all[i].packed())));
                    for (double v : {at.x.toDouble(), at.z.toDouble(), double(goals[i].first), double(goals[i].second)}) row.push(Json::number(v, 2));
                    movers.push(row);
                    if (i == 5 && tall % 2) movers.push(row);
                }
                out.set("movers", movers);
                return out;
            };
        });
    }
    void applyCommand(Simulation&, const Command&) {}
    void hashState(Simulation&, Hasher&) {}
    int result(Simulation&) { return 0; }
};

static uint64_t watched(unsigned seed) {
    const auto dice = std::make_shared<std::mt19937>(seed);
    const auto roll = [&](int n) { return int((*dice)() % unsigned(n)); };
    SimConfig config;
    config.seed = seed;
    auto crowd = std::make_unique<Crowd>();
    crowd->dice = dice;
    Simulation sim(config, std::move(crowd));
    Json players = Json::array(), map = Json::object();
    for (int i = 1 + roll(10); i--;) {
        Json p = Json::object();
        p.set("name", Json::string("Игрок " + std::to_string(i)));
        players.push(p);
    }
    map.set("players", players);
    sim.setup(Json::object(), map);
    playtest::Config c;
    c.stuckSeconds = 3 + roll(80) / 7.0, c.deadEndSeconds = 5 + roll(30), c.idleSeconds = 5 + roll(300) / 7.0, c.frozenSeconds = 3 + roll(20);
    c.stuckDistance = roll(20) / 8.0, c.stuckClusterCell = roll(30), c.stuckArriveRadius = roll(5);
    c.passiveSlots = {uint8_t(roll(4))}, c.timelineSeconds = roll(3) * 11, c.frameSize = 50 + roll(500), c.maxFrames = size_t(roll(30)), c.maxIncidents = size_t(5 + roll(60));
    playtest::Observer watcher(c);
    watcher.begin(sim);
    for (int i = 0; i < 1500; ++i) {
        if (i % 97 == 0 && roll(3)) {
            Command command;
            command.player = uint8_t(1 + roll(3));
            sim.submit(command);
        }
        sim.step();
        watcher.afterStep(sim);
    }
    if (roll(5) == 0) watcher.noteCrash(sim, "it broke");
    if (roll(5) == 0) watcher.noteScriptError(sim, "line 3");
    watcher.finish(sim, roll(4) != 0);
    uint64_t state = mixed(0xcbf29ce484222325ull, watcher.toJson(sim, "f/").dump(-1));
    if (std::getenv("NEMI_SHOW")) std::puts(watcher.toJson(sim, "f/").dump(2).c_str());
    for (auto& f : watcher.frames()) state = mixed(state, std::string(f.png.begin(), f.png.end()));
    return state;
}

int main(int count, char** given) {
    if (count > 2) {   // from, to: a line for each match, to compare two versions
        for (int i = std::atoi(given[1]); i < std::atoi(given[2]); ++i) std::printf("%d %016llx\n", i, static_cast<unsigned long long>(watched(unsigned(i))));
        return 0;
    }
    uint64_t state = 0;
    for (unsigned i = 0; i < 12; ++i) state = state * 31 + watched(i);
    std::printf("playtest watch: %016llx\n", static_cast<unsigned long long>(state));
    std::fflush(stdout);
    NEMI_TEST_CHECK(state == 0xbc33e71723f45db7ull);
}
