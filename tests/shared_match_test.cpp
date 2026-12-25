// Grid systems (units, economy, orders, triggers) and actor systems (characters, shots, cars) in one GameCore match:
// one map with "size" + rules "types" next to "colliders" + "spawns" + rules "actor". CTest: shared_match.
#include "engine/actor/ActorModule.h"
#include "engine/data/JsonCompose.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"
#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

using namespace aiverse;

#define CHECK(x) do { if (!(x)) throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + ": " #x); } while (false)

namespace {
struct Content { Json rules, map; };

// The grid fixture of tests/checksums (economy, army, every trigger kind) plus two characters in its open west field.
Content content(const char* mode = "deathmatch") {
    const std::string base = std::string(AIVERSE_SOURCE_DIR) + "/tests/checksums/games/triggerlab/";
    Content c{Json::parseFile(base + "rules.json"), Json::parseFile(base + "maps/valley.json")};
    Json actor = Json::parse(R"({"tickRate":20,"snapshotRate":20,"maxPlayers":2,"worldLimit":128,"roundTicks":7200,
        "weapon":{"intervalTicks":3,"reloadTicks":40}})");
    actor.set("mode", Json::string(mode));
    c.rules.set("actor", actor);
    c.map.set("spawns", Json::parse("[[14,0.01,30],[14,0.01,36]]"));
    c.map.set("colliders", Json::parse(R"([{"id":1,"min":[0,-2,0],"max":[64,0,48]}])"));
    return c;
}

std::unique_ptr<Simulation> make(const Content& c, bool cow = false) {
    auto sim = std::make_unique<Simulation>(SimConfig{7, 20, 0, true}, std::make_unique<game::GameCore>());
    sim->setup(c.rules, c.map);
    if (cow) sim->world().enableCowSnapshots(true);
    return sim;
}

game::GameCore& core(Simulation& sim) { return sim.module().as<game::GameCore>(); }

Entity worker(Simulation& sim, uint8_t player) {
    Entity found;
    const auto& types = core(sim).rules().types;
    sim.world().each<game::Unit, Owner>([&](Entity e, game::Unit& u, Owner& o) {
        if (o.player == player && types[u.type].id == "peasant" && (!found.valid() || e.index < found.index)) found = e;
    });
    CHECK(found.valid());
    return found;
}

Command move(const Simulation& sim, uint8_t player, Entity unit, Vec3 to) {
    Command c;
    c.type = game::kCmdMove; c.player = player; c.seq = 100000 + sim.tick(); c.tick = sim.tick();
    c.units = {unit}; c.point = to;
    return c;
}
Command input(const Simulation& sim, uint8_t player, int32_t forward, Real yaw, uint32_t buttons = 0) {
    actor::Input in;
    in.sequence = sim.tick() + 1; in.viewTick = sim.tick(); in.forward = forward; in.yaw = yaw; in.buttons = buttons;
    Command c = actor::command(player, in);
    c.tick = sim.tick();
    return c;
}

// Both kinds of commands from both players in one tick, every tick.
void drive(Simulation& sim, bool reversed) {
    std::vector<Command> all;
    const uint32_t t = sim.tick();
    all.push_back(input(sim, 1, t % 9 < 5 ? 600 : 0, Real{}, t % 6 == 0 ? uint32_t(actor::Fire) : 0u));
    all.push_back(input(sim, 2, t % 7 < 3 ? 400 : 0, Real::fromRatio(1, 2), t % 11 == 0 ? uint32_t(actor::Fire) : 0u));
    if (t % 40 == 5) {
        all.push_back(move(sim, 1, worker(sim, 1), {Real::fromInt(12 + int(t % 3)), {}, 28_fx}));
        all.push_back(move(sim, 2, worker(sim, 2), {50_fx, {}, 22_fx}));
    }
    if (reversed) for (auto it = all.rbegin(); it != all.rend(); ++it) sim.inject(*it);
    else for (auto& c : all) sim.inject(c);
    sim.step();
}

void bothRun() {
    auto sim = make(content());
    CHECK(core(*sim).hasGrid() && core(*sim).systems() && actor::tryHost(*sim));
    size_t actorAt = 0, ordersAt = 0, outcomeAt = 0;
    for (size_t i = 0; i < sim->systemCount(); ++i) {
        CHECK(sim->systemDeclared(i));
        if (sim->systemName(i) == "actor") actorAt = i;
        if (sim->systemName(i) == "orders") ordersAt = i;
        if (sim->systemName(i) == "outcome") outcomeAt = i;
    }
    CHECK(actorAt && ordersAt && actorAt < ordersAt && ordersAt < outcomeAt);
    sim->setAccessAudit(true);

    const Entity peasant = worker(*sim, 1);
    const Vec3 unitFrom = sim->world().get<Transform>(peasant).pos;
    const Vec3 bodyFrom = actor::host(*sim).character(*sim, 1).pos;
    sim->inject(move(*sim, 1, peasant, unitFrom + Vec3{4_fx, {}, 4_fx}));
    for (int i = 0; i < 30; ++i) { sim->inject(input(*sim, 1, 1000, Real{})); sim->step(); }
    CHECK((sim->world().get<Transform>(peasant).pos - unitFrom).length() > 1_fx);
    CHECK((actor::host(*sim).character(*sim, 1).pos - bodyFrom).length() > 1_fx);
    for (const auto& v : sim->accessViolations())
        std::cerr << v.system << " wrote undeclared " << (v.resource ? "resource " : "component ") << v.typeName() << '\n';
    CHECK(sim->accessViolations().empty());
}

void computerPlayerPlaysTheGrid() {
    auto sim = make(content());
    std::vector<game::ComputerPlayer> bots{{1, 7}, {2, 7}};
    auto units = [&] { size_t n = 0; sim->world().each<game::Unit, Owner>([&](Entity, game::Unit&, Owner& o) { n += o.player == 2; }); return n; };
    const size_t before = units();
    for (int i = 0; i < 20 * 60; ++i) { for (auto& b : bots) b.update(*sim); sim->step(); }
    CHECK(units() > before);
}

uint64_t saveRollbackReplay(const Content& c, bool cow) {
    auto a = make(c, cow), b = make(c, cow);
    for (int i = 0; i < 120; ++i) { drive(*a, false); drive(*b, true); CHECK(a->checksum() == b->checksum()); }
    const std::string bytes = a->serialize();
    CHECK(!bytes.empty());
    SimSnapshot snapshot;
    a->saveState(snapshot);
    const uint64_t at = a->checksum();

    auto loaded = make(c, cow);
    std::string err;
    if (!loaded->deserialize(bytes, &err)) throw std::runtime_error("load: " + err);
    CHECK(loaded->checksum() == at && loaded->serialize() == bytes);
    for (int i = 0; i < 120; ++i) { drive(*a, false); drive(*loaded, false); CHECK(a->checksum() == loaded->checksum()); }
    const uint64_t end = a->checksum();

    // a load replaces everything a running match had, and a damaged save changes nothing
    CHECK(a->deserialize(bytes, &err) && a->checksum() == at);
    const std::string cut = bytes.substr(0, bytes.size() - 40);
    CHECK(!loaded->deserialize(cut, &err) && loaded->checksum() == end);

    loaded->loadState(snapshot);
    CHECK(loaded->checksum() == at);
    for (int i = 0; i < 120; ++i) drive(*loaded, false);
    CHECK(loaded->checksum() == end);

    // the recorded commands alone rebuild the match
    auto replay = make(c, cow);
    for (const Command& cmd : loaded->executedCommands()) replay->inject(cmd);
    while (replay->tick() < loaded->tick()) replay->step();
    CHECK(replay->checksum() == end);
    return end;
}

void checksumCoversBoth() {
    const Content c = content();
    auto a = make(c), b = make(c);
    CHECK(a->checksum() == b->checksum());
    actor::host(*a).character(*a, 1).health -= 1;
    CHECK(a->checksum() != b->checksum());
    auto d = make(c);
    d->world().get<game::Unit>(worker(*d, 1)).hp -= 1_fx;
    CHECK(d->checksum() != b->checksum());
}

// rules actor.vehicleTypes with the first car of the vehicle example.
Json oneCar() {
    const Json types = Json::parseFile(std::string(AIVERSE_SOURCE_DIR) + "/examples/libraries/mechanics/vehicles-sports/vehicles.json");
    Json list = Json::array(), only = Json::object();
    list.push(types["vehicles"][0]);
    only.set("vehicles", list);
    return only;
}

// Characters' typed cars use the shared VehicleDrive pool the grid saves too: one owner, nothing lost or doubled.
void typedCar() {
    Content c = content();
    c.rules.member("actor").set("vehicleTypes", oneCar());
    c.rules.member("actor").set("mechanics", Json::parse(R"({"enabled":true})"));
    c.map.set("vehicles", Json::parse(R"([{"pos":[16,0.01,30],"type":1}])"));
    auto sim = make(c);
    auto act = [&](Simulation& s, actor::Input in) {
        in.sequence = s.tick() + 1; in.viewTick = s.tick();
        Command cmd = actor::command(1, in);
        cmd.tick = s.tick();
        s.inject(cmd);
        s.step();
    };
    actor::Input enter, gas;
    enter.action = actor::Action::Interact;
    gas.forward = 1000;
    act(*sim, enter);
    CHECK(actor::host(*sim).character(*sim, 1).vehicle);
    const Vec3 from = actor::host(*sim).character(*sim, 1).pos;
    for (int i = 0; i < 30; ++i) act(*sim, gas);
    CHECK((actor::host(*sim).character(*sim, 1).pos - from).length() > 1_fx);
    const std::string bytes = sim->serialize();
    auto loaded = make(c);
    CHECK(!bytes.empty() && loaded->deserialize(bytes) && loaded->checksum() == sim->checksum());
    CHECK(loaded->world().countExisting<vehicles::VehicleDrive>() == 1);
    for (int i = 0; i < 30; ++i) { act(*sim, gas); act(*loaded, gas); CHECK(sim->checksum() == loaded->checksum()); }
}

// The grid's cars (rules "driving") race on their own map while characters share the match: one vehicle owner.
void gridCars() {
    const std::string base = std::string(AIVERSE_TEMPLATES_DIR) + "/road_race/";
    const Json game = Json::parseFile(base + "game.json");
    Content c{readComposedJson(base + "rules.json", fileReader()), Json::parseFile(base + game["maps"][0]["file"].str())};
    const size_t n = c.map["players"].size();
    c.rules.set("actor", Json::parse(R"({"tickRate":20,"mode":"deathmatch","worldLimit":512})"));
    Json spawns = Json::array();
    for (size_t i = 0; i < n; ++i) spawns.push(Json::parse("[" + std::to_string(4 + 3 * i) + ",0.01,4]"));
    c.map.set("spawns", spawns);
    c.map.set("colliders", Json::parse(R"([{"id":1,"min":[-8,-2,-8],"max":[500,0,500]}])"));
    auto sim = make(c);
    std::vector<game::ComputerPlayer> bots;
    for (auto& p : sim->players()) bots.emplace_back(p.slot, 7);
    const auto step = [&](Simulation& s) { for (auto& b : bots) b.update(s); s.inject(input(s, 1, 500, Real{})); s.step(); };
    for (int i = 0; i < 200; ++i) step(*sim);
    const size_t cars = sim->world().countExisting<vehicles::VehicleDrive>();
    CHECK(cars >= 1 && vehicles::VehicleRace::state(sim->world()) && !actor::host(*sim).racing());
    const std::string bytes = sim->serialize();
    auto loaded = make(c);
    CHECK(!bytes.empty() && loaded->deserialize(bytes) && loaded->checksum() == sim->checksum());
    CHECK(loaded->world().countExisting<vehicles::VehicleDrive>() == cars);

    c.rules.member("actor").set("vehicleTypes", oneCar());
    c.rules.member("actor").set("mechanics", Json::parse(R"({"enabled":true})"));
    bool refused = false;
    try { make(c); } catch (const std::exception& e) { refused = std::string(e.what()).find("driving") != std::string::npos; }
    CHECK(refused);
}

// A character's shots and death never look like grid events: trigger "lost" counts dead units only.
void eventsStayApart() {
    auto sim = make(content());
    const auto dead = [&] {
        const auto& vars = game::triggerState(std::as_const(sim->world())).vars;
        const auto it = vars.find("dead");
        return it == vars.end() ? Real{} : it->second;
    };
    const Real before = dead();
    bool shot = false, died = false;
    for (int i = 0; i < 200 && !died; ++i) {
        sim->inject(input(*sim, 1, 0, Real{}, actor::Fire));
        sim->step();
        for (const auto& e : sim->events()) {
            shot |= e.type == kHostEventBase + 1;
            died |= e.type == kHostEventBase + 2;
            CHECK(e.type != game::kEvDied);
        }
    }
    CHECK(shot && died && dead() == before);
}

void result() {
    auto sim = make(content("elimination"));
    CHECK(sim->result() == 0);
    for (int i = 0; i < 200 && !sim->result(); ++i) { sim->inject(input(*sim, 1, 0, Real{}, actor::Fire)); sim->step(); }
    CHECK(sim->result() == 1);   // the characters decided it
    const auto* o = core(*sim).outcome(*sim);
    CHECK(o && o->result == 1 && !o->blob.empty());

    auto other = make(content());
    Command quit;
    quit.type = game::kCmdSurrender; quit.player = 1; quit.seq = 1;
    other->inject(quit);
    other->step();
    CHECK(other->result() == 2);   // the grid decided it
    CHECK(core(*other).outcome(*other)->result == 2);
}

// Without grid content the same map runs on the actor systems alone, without characters on the grid systems alone.
void eachAlone() {
    Content c = content();
    c.map.set("size", Json());
    auto characters = make(c);
    CHECK(!core(*characters).hasGrid() && actor::tryHost(*characters));
    CHECK(!characters->world().resourceConst<SharedMatch>());
    c = content();
    c.map.set("spawns", Json());
    auto grid = make(c);
    CHECK(core(*grid).hasGrid() && !core(*grid).systems() && !actor::tryHost(*grid));
}
} // namespace

int main() {
    try {
        bothRun();
        computerPlayerPlaysTheGrid();
        checksumCoversBoth();
        CHECK(saveRollbackReplay(content(), false) == saveRollbackReplay(content(), true));
        typedCar();
        gridCars();
        eventsStayApart();
        result();
        eachAlone();
        std::cout << "PASS grid and actor systems in one match\n";
    } catch (const std::exception& e) {
        std::cerr << "FAIL " << e.what() << '\n';
        return 1;
    }
}
