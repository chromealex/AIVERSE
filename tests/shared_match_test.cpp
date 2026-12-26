// Grid systems (units, economy, orders, triggers) and actor systems (characters, shots, cars) in one GameCore match:
// one map with "size" + rules "types" next to "colliders" + "spawns" + rules "actor". CTest: shared_match.
#include "engine/actor/ActorModule.h"
#include "engine/core/WorkerPool.h"
#include "engine/data/JsonCompose.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"
#include "engine/game/SharedMatch.h"
#include "engine/net/authority/Session.h"
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

using namespace nemi;

#define CHECK(x) do { if (!(x)) throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + ": " #x); } while (false)

namespace {
struct Content { Json rules, map; };

// The grid fixture of tests/checksums (economy, army, every trigger kind) plus two characters in its open west field.
Content content(const char* mode = "deathmatch") {
    const std::string base = std::string(NEMI_SOURCE_DIR) + "/tests/checksums/games/triggerlab/";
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
    const Json types = Json::parseFile(std::string(NEMI_SOURCE_DIR) + "/examples/libraries/mechanics/vehicles-sports/vehicles.json");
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
    const std::string base = std::string(NEMI_TEMPLATES_DIR) + "/road_race/";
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

// A character's own events never look like grid events. Its death is one grid event: that its unit died.
void eventsStayApart() {
    auto sim = make(content());
    const auto dead = [&] {
        const auto& vars = game::triggerState(std::as_const(sim->world())).vars;
        const auto it = vars.find("dead");
        return it == vars.end() ? Real{} : it->second;
    };
    const Real before = dead();
    bool shot = false, died = false;
    int units = 0;
    for (int i = 0; i < 200 && !died; ++i) {
        sim->inject(input(*sim, 1, 0, Real{}, actor::Fire));
        sim->step();
        for (const auto& e : sim->events()) {
            shot |= e.type == kHostEventBase + 1;
            died |= e.type == kHostEventBase + 2;
            units += e.type == game::kEvDied;
        }
    }
    CHECK(shot && died && units == 1 && dead() == before + 1_fx);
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

// ---- characters against units and buildings, on an empty field: exact numbers

Content arena(const char* actorExtra = "{}", const char* walls = "[]") {
    Content c;
    c.rules = Json::parse(R"({"victory":{"mode":"survive","seconds":3000},"resources":{"gold":{"kind":"stock"}},
        "armorTypes":["flesh","stone"],"damageTable":{"bullet":{"stone":0.5},"arrow":{"flesh":1}},
        "types":{
          "guard":{"health":{"max":100,"armorType":"flesh"},"move":{"speed":2,"radius":0.4},"sight":8,
                   "weapons":[{"id":"bow","range":6,"damage":10,"cooldown":1,"damageType":"arrow"}]},
          "porter":{"health":{"max":100,"armorType":"flesh"},"move":{"speed":2,"radius":0.4},"sight":8},
          "keep":{"health":{"max":200,"armorType":"stone"},"structure":{"footprint":[4,2]}}}})");
    Json actor = Json::parse(R"({"tickRate":20,"mode":"deathmatch","worldLimit":128,"roundTicks":1000000,"respawnTicks":40,
        "weapon":{"damage":25,"intervalTicks":4,"damageType":"bullet"}})");
    const Json extra = Json::parse(actorExtra), more = Json::parse(walls);
    for (const auto& [key, value] : extra.members()) actor.set(key, value);
    c.rules.set("actor", actor);
    c.map = Json::parse(R"({"size":[32,32],"players":[{"team":1},{"team":2}],"spawns":[[8.5,0.01,4.5],[28.5,0.01,28.5]]})");
    Json colliders = Json::parse(R"([{"id":1,"min":[-64,-2,-64],"max":[96,0,96]}])");
    for (const auto& w : more.items()) colliders.push(w);
    c.map.set("colliders", colliders);
    return c;
}
Entity place(Simulation& sim, const char* type, uint8_t owner, Vec3 at) {
    return core(sim).spawn(sim, uint16_t(core(sim).rules().findType(type)), owner, at);
}
Real hp(Simulation& sim, Entity e) { return sim.world().alive(e) ? sim.world().get<game::Unit>(e).hp : Real{}; }
Entity bodyUnit(Simulation& sim, uint8_t slot) {
    Entity found;
    sim.world().eachExistingConst<game::CharacterUnit>([&](Entity e, const game::CharacterUnit& c) { if (c.slot == slot) found = e; });
    return found;
}
void audited(Simulation& sim) {
    for (const auto& v : sim.accessViolations())
        std::cerr << v.system << " wrote undeclared " << (v.resource ? "resource " : "component ") << v.typeName() << '\n';
    CHECK(sim.accessViolations().empty());
}

void shotsHurtTheGrid() {
    auto sim = make(arena());
    sim->setAccessAudit(true);
    const Entity enemy = place(*sim, "porter", 2, {Real::fromRatio(17, 2), {}, 10_fx});
    const Entity behind = place(*sim, "porter", 2, {Real::fromRatio(17, 2), {}, 13_fx});
    sim->inject(input(*sim, 1, 0, Real{}, actor::Fire));
    sim->step();
    CHECK(hp(*sim, enemy) == 75_fx && hp(*sim, behind) == 100_fx);   // "bullet" against flesh, and only the nearest body
    CHECK(sim->world().get<game::Unit>(enemy).lastAttacker == 1);
    CHECK(sim->world().get<game::Unit>(enemy).lastHitBy == bodyUnit(*sim, 1));
    bool died = false;
    for (int i = 0; i < 20; ++i) {
        sim->inject(input(*sim, 1, 0, Real{}, actor::Fire));
        sim->step();
        for (const auto& e : sim->events()) died |= e.type == game::kEvDied && e.a == enemy;
    }
    CHECK(died && !sim->world().alive(enemy) && hp(*sim, behind) < 100_fx);
    audited(*sim);

    // a building takes its share by the damage table and shields what stands behind it
    auto wall = make(arena());
    const Entity keep = place(*wall, "keep", 2, {8_fx, {}, 9_fx});
    const Entity hidden = place(*wall, "porter", 2, {Real::fromRatio(17, 2), {}, 13_fx});
    wall->inject(input(*wall, 1, 0, Real{}, actor::Fire));
    wall->step();
    CHECK(hp(*wall, keep) == 200_fx - Real::fromRatio(25, 2) && hp(*wall, hidden) == 100_fx);

    // own side: the bullet stops, nobody is hurt, unless friendly fire is on
    for (const bool friendly : {false, true}) {
        auto own = make(arena(friendly ? R"({"friendlyFire":true})" : "{}"));
        const Entity ally = place(*own, "porter", 1, {Real::fromRatio(17, 2), {}, 10_fx});
        const Entity foe = place(*own, "porter", 2, {Real::fromRatio(17, 2), {}, 13_fx});
        own->inject(input(*own, 1, 0, Real{}, actor::Fire));
        own->step();
        CHECK(hp(*own, ally) == (friendly ? 75_fx : 100_fx) && hp(*own, foe) == 100_fx);
    }
}

void flyingShotsBladesAndGrenades() {
    // bullets with travel time, plain and programmed
    for (const char* weapon : {R"({"mechanics":{"enabled":true},"weapon":{"damage":25,"bulletSpeed":60,"bulletGravity":0}})",
                               R"({"weapon":{"damage":25,"bulletSpeed":60,"flight":{"gravity":0}}})"}) {
        auto sim = make(arena(weapon));
        sim->setAccessAudit(true);
        const Entity enemy = place(*sim, "porter", 2, {Real::fromRatio(17, 2), {}, 12_fx});
        const Entity keep = place(*sim, "keep", 2, {4_fx, {}, 12_fx});
        const auto shoot = [&](Real yaw) { for (int i = 0; i < 10; ++i) { sim->inject(input(*sim, 1, 0, yaw, i ? 0u : uint32_t(actor::Fire))); sim->step(); } };
        shoot(Real{});
        CHECK(hp(*sim, enemy) == 75_fx);
        shoot(Real::fromRatio(92, 100));   // towards the building
        CHECK(hp(*sim, keep) == 175_fx);
        audited(*sim);
    }
    auto blade = make(arena(R"({"melee":{"enabled":true,"damage":30}})"));
    blade->setAccessAudit(true);
    const Entity near = place(*blade, "porter", 2, {Real::fromRatio(17, 2), {}, 6_fx});
    for (int i = 0; i < 12; ++i) {
        blade->inject(input(*blade, 1, 0, Real{}, i == 0 ? uint32_t(actor::Melee) : 0u));
        blade->step();
        std::string err;   // a swing that has already hit a unit is a valid save
        auto copy = make(arena(R"({"melee":{"enabled":true,"damage":30}})"));
        const std::string bytes = blade->serialize();
        CHECK(!bytes.empty() && copy->deserialize(bytes, &err) && copy->checksum() == blade->checksum());
    }
    CHECK(hp(*blade, near) == 70_fx);   // once per swing
    audited(*blade);

    auto boom = make(arena(R"({"mechanics":{"enabled":true}})"));
    boom->setAccessAudit(true);
    std::vector<Entity> crowd;
    for (int i = 0; i < 6; ++i) crowd.push_back(place(*boom, "porter", 2, {Real::fromRatio(17, 2), {}, Real::fromInt(12 + 4 * i)}));
    actor::Input frag;
    frag.sequence = 1; frag.action = actor::Action::Frag;
    Command cmd = actor::command(1, frag);
    boom->inject(cmd);
    for (int i = 0; i < 80; ++i) boom->step();
    Real lost{};
    for (const Entity e : crowd) lost += 100_fx - hp(*boom, e);
    CHECK(lost > Real{});
    audited(*boom);
}

void unitsHurtCharacters() {
    const Content c = arena();
    auto sim = make(c);
    sim->setAccessAudit(true);
    const Entity archer = place(*sim, "guard", 2, {Real::fromRatio(17, 2), {}, 9_fx});
    const auto health = [&] { return actor::host(*sim).character(*sim, 1).health; };
    for (int i = 0; i < 15; ++i) sim->step();
    CHECK(health() == 90 && sim->world().get<game::Combat>(archer).target == bodyUnit(*sim, 1));
    CHECK(hp(*sim, bodyUnit(*sim, 1)) == 90_fx);
    uint32_t life = actor::host(*sim).character(*sim, 1).life;
    bool died = false;
    for (int i = 0; i < 300 && !died; ++i) {
        sim->step();
        for (const auto& e : sim->events()) died |= e.type == game::kEvDied && e.player == 1;
    }
    CHECK(died && health() == 0 && !bodyUnit(*sim, 1).valid());
    for (int i = 0; i < 45; ++i) sim->step();
    CHECK(health() > 0 && actor::host(*sim).character(*sim, 1).life == life + 1 && bodyUnit(*sim, 1).valid());   // respawned, again a target
    audited(*sim);

    // allies leave it alone, and a wall of the character map covers it
    auto ally = make(c);
    place(*ally, "guard", 1, {Real::fromRatio(17, 2), {}, 9_fx});
    for (int i = 0; i < 60; ++i) ally->step();
    CHECK(actor::host(*ally).character(*ally, 1).health == 100);
    for (const bool wall : {false, true}) {
        auto covered = make(arena("{}", wall ? R"([{"id":2,"min":[2,0,6],"max":[15,4,6.5]}])" : "[]"));
        Command hold;
        hold.type = game::kCmdHold; hold.player = 2; hold.seq = 1;
        hold.units = {place(*covered, "guard", 2, {Real::fromRatio(17, 2), {}, 9_fx})};
        covered->inject(hold);
        for (int i = 0; i < 60; ++i) covered->step();
        CHECK((actor::host(*covered).character(*covered, 1).health == 100) == wall);
    }

    // damage smaller than a health point adds up; healing comes back; the character's own damage reaches the unit
    auto slow = make(c);
    slow->step();
    const auto grid = [&](Real change) { slow->world().get<game::Unit>(bodyUnit(*slow, 1)).hp += change; slow->step(); return actor::host(*slow).character(*slow, 1).health; };
    const Real part = Real::fromRatio(-3, 10);
    CHECK(grid(part) == 100 && grid(part) == 100 && grid(part) == 100 && grid(part) == 99);
    CHECK(grid(-20_fx) == 79 && grid(10_fx) == 89);
    actor::host(*slow).character(*slow, 1).health = 40;
    // between ticks both sides may have changed; the system order decides that the unit's value is read first
    slow->world().get<game::Unit>(bodyUnit(*slow, 1)).hp = 40_fx;
    slow->step();
    CHECK(hp(*slow, bodyUnit(*slow, 1)) == 40_fx && actor::host(*slow).character(*slow, 1).health == 40);
}

void bodiesBlock() {
    auto sim = make(arena());
    sim->setAccessAudit(true);
    const Entity keep = place(*sim, "keep", 2, {8_fx, {}, 9_fx});   // cells z 8..10
    const auto self = [&] { return actor::host(*sim).character(*sim, 1); };
    for (int i = 0; i < 40; ++i) { sim->inject(input(*sim, 1, 1000, Real{})); sim->step(); }
    CHECK(self().pos.z > 7_fx && self().pos.z < 8_fx);
    sim->world().get<game::Unit>(keep).hp = Real{};   // gone: the way is free
    for (int i = 0; i < 40; ++i) { sim->inject(input(*sim, 1, 1000, Real{})); sim->step(); }
    CHECK(self().pos.z > 10_fx);
    // built over a character: moved out to the nearest side
    const Vec3 here = self().pos;
    place(*sim, "keep", 2, here);
    sim->step(); sim->step();
    bool inside = false;
    sim->world().eachExistingConst<GridBody>([&](Entity, const GridBody& b) {
        inside |= b.structure && self().pos.x > b.min.x && self().pos.x < b.max.x && self().pos.z > b.min.z && self().pos.z < b.max.z;
    });
    CHECK(!inside && (self().pos - here).length() < 4_fx);
    audited(*sim);

    // a unit in the way stops a character, and a character stops a unit
    auto two = make(arena());
    const Entity porter = place(*two, "porter", 2, {Real::fromRatio(17, 2), {}, 8_fx});
    const auto gap = [&] { return (two->world().get<Transform>(porter).pos - actor::host(*two).character(*two, 1).pos).xz().length(); };
    for (int i = 0; i < 40; ++i) { two->inject(input(*two, 1, 1000, Real{})); two->step(); CHECK(gap() > Real::fromRatio(69, 100)); }
    for (int i = 0; i < 80; ++i) {
        if (i == 0) two->inject(move(*two, 2, porter, {Real::fromRatio(17, 2), {}, 2_fx}));
        two->step();
        CHECK(gap() > Real::fromRatio(60, 100));
    }
    CHECK(two->world().get<Transform>(porter).pos.z < 4_fx);   // walked round
}

// Everything above at once, both kinds of players shooting: save, rollback and replay stay exact.
uint64_t fightReplays(bool cow) {
    const Content c = arena(R"({"mechanics":{"enabled":true},"melee":{"enabled":true}})");
    const auto populate = [&](Simulation& s) {
        for (int i = 0; i < 4; ++i) {
            place(s, "guard", 1, {Real::fromInt(6 + 2 * i), {}, 8_fx});
            place(s, "guard", 2, {Real::fromInt(6 + 2 * i), {}, 16_fx});
        }
        place(s, "keep", 1, {20_fx, {}, 6_fx});
        place(s, "keep", 2, {12_fx, {}, 24_fx});
    };
    const auto play = [&](Simulation& s) {
        const uint32_t t = s.tick();
        s.inject(input(s, 1, t % 50 < 30 ? 700 : -400, Real::fromRatio((int(t % 21) + 190) % 200, 200), t % 3 ? uint32_t(actor::Fire) : uint32_t(actor::Melee)));
        s.inject(input(s, 2, 500, Real::fromRatio(5, 8) + Real::fromRatio(int(t % 13) - 6, 200), t % 4 ? uint32_t(actor::Fire) : 0u));
        s.step();
    };
    auto a = make(c, cow);
    populate(*a);
    for (int i = 0; i < 100; ++i) play(*a);
    const std::string bytes = a->serialize();
    const uint64_t at = a->checksum();
    SimSnapshot snapshot;
    a->saveState(snapshot);
    auto b = make(c, cow);
    std::string err;
    if (!b->deserialize(bytes, &err)) throw std::runtime_error("load: " + err);
    CHECK(b->checksum() == at && b->serialize() == bytes);
    for (int i = 0; i < 300; ++i) { play(*a); play(*b); CHECK(a->checksum() == b->checksum()); }
    const uint64_t end = a->checksum();
    a->loadState(snapshot);
    CHECK(a->checksum() == at);
    for (int i = 0; i < 300; ++i) play(*a);
    CHECK(a->checksum() == end);
    return end;
}

// Path searches, avoidance, target search and vision of a crowd on worker threads, with characters in the middle of it:
// every checksum equals the match without threads, also after a restore and when the threads come and go.
void crowdOnWorkers() {
    Content c = arena(R"({"respawnTicks":10})", R"([{"id":2,"min":[28,0,24],"max":[36,4,25]}])");
    c.map.set("size", Json::parse("[64,64]"));
    std::string rows;   // rocks to walk round, so that orders need a search
    for (int y = 0; y < 64; ++y) {
        rows += y ? ",\"" : "\"";
        for (int x = 0; x < 64; ++x) rows += x > 17 && x < 46 && y % 4 == 1 && (x + y) % 9 < 6 && (y < 28 || y > 36) ? '#' : '.';
        rows += '"';
    }
    c.map.set("terrain", Json::parse("{\"rows\":[" + rows + "]}"));
    c.map.set("spawns", Json::parse("[[24.5,0.01,32.5],[40.5,0.01,32.5]]"));
    const auto crowd = [&](size_t threads, bool changing) {
        auto sim = make(c);
        const std::shared_ptr<WorkerPool> pool = threads ? std::make_shared<WorkerPool>(threads) : nullptr;
        sim->setWorkers(pool);
        std::vector<Command> orders;
        for (int i = 0; i < 240; ++i) {
            const uint8_t owner = uint8_t(1 + i % 2);
            const int column = i / 2 % 8, row = i / 16;
            const Entity unit = place(*sim, "guard", owner, {Real::fromInt(owner == 1 ? 6 + column : 57 - column), {}, Real::fromInt(12 + row * 2)});
            Command go = move(*sim, owner, unit, {Real::fromInt(owner == 1 ? 52 : 12), {}, Real::fromInt(12 + (row * 7) % 40)});
            go.type = game::kCmdAttack;
            go.seq = uint32_t(1 + i);
            orders.push_back(go);
        }
        for (const Command& go : orders) sim->inject(go);
        std::vector<uint64_t> sums;
        SimSnapshot saved;
        int died = 0;
        uint32_t fell = 0;
        for (int t = 0; t < 240; ++t) {
            if (changing) sim->setWorkers(t / 30 % 2 ? nullptr : pool);
            if (t == 120) {
                sim->saveState(saved);
                for (int i = 0; i < 10; ++i) sim->step();
                sim->loadState(saved);
            }
            const uint32_t fire = t % 8 == 0 ? uint32_t(actor::Fire) : 0u;
            sim->inject(input(*sim, 1, t % 20 < 12 ? 700 : 0, Real::fromRatio(1, 4), fire));
            sim->inject(input(*sim, 2, t % 24 < 12 ? 700 : 0, Real::fromRatio(3, 4), fire));
            sim->step();
            sums.push_back(sim->checksum());
            for (const auto& e : sim->events()) died += e.type == game::kEvDied;
            fell = std::max(fell, actor::host(*sim).character(*sim, 1).life);
        }
        CHECK(died >= 10 && fell > 1);   // the sides met, and a character fell and came back
        CHECK(!threads || core(*sim).batchedPaths() > 100);
        return sums;
    };
    const auto serial = crowd(0, false);
    for (const size_t threads : {size_t(1), size_t(3), size_t(7)}) CHECK(crowd(threads, false) == serial);
    CHECK(crowd(3, true) == serial);
}

void characterTypes() {
    Content c = arena(R"({"unitType":"porter"})");
    bool refused = false;
    try { make(c); } catch (const std::exception& e) { refused = std::string(e.what()).find("unitType") != std::string::npos; }
    CHECK(refused);   // it would walk by itself
    // an authored type keeps its own scale of health
    c = arena();
    c.rules.member("types").set("character", Json::parse(R"({"health":{"max":350,"armorType":"flesh"},"move":{"speed":0,"radius":0.3}})"));
    auto sim = make(c);
    place(*sim, "guard", 2, {Real::fromRatio(17, 2), {}, 9_fx});
    for (int i = 0; i < 15; ++i) sim->step();
    CHECK(hp(*sim, bodyUnit(*sim, 1)) == 340_fx && actor::host(*sim).character(*sim, 1).health == 98);
}

// Without grid content the same map runs on the actor systems alone, without characters on the grid systems alone.
// What a player's screen is given of the grid: own things always, others only in sight, nearest first when there are many.
void screenObjects() {
    Content c = arena();
    c.rules.set("fogOfWar", Json::parse(R"({"enabled":true})"));
    auto sim = make(c);
    const Entity own = place(*sim, "porter", 1, {30_fx, {}, 30_fx});
    const Entity close = place(*sim, "keep", 2, {8_fx, {}, 9_fx});
    const Entity far = place(*sim, "keep", 2, {28_fx, {}, 28_fx});
    for (int i = 0; i < 3; ++i) sim->step();
    const Vec3 eye = actor::host(*sim).character(*sim, 1).pos;
    const auto find = [](const std::vector<game::GridObject>& all, Entity e) -> const game::GridObject* {
        for (const auto& o : all) if (o.entity == e) return &o;
        return nullptr;
    };
    const uint64_t before = sim->checksum();
    const auto all = game::gridObjects(*sim, 1, eye, 200_fx, 2048);
    CHECK(sim->checksum() == before);
    CHECK(find(all, own) && find(all, own)->is(game::GridObject::kSolid) && !find(all, own)->body.structure);
    CHECK(find(all, close) && find(all, close)->body.structure && find(all, close)->owner == 2 && find(all, close)->hp == 255);
    CHECK(find(all, far));   // beside the own porter
    CHECK(!find(all, bodyUnit(*sim, 1)) && !find(all, bodyUnit(*sim, 2)));   // characters travel as characters
    sim->world().get<game::Unit>(own).hp = Real{};
    for (int i = 0; i < 40; ++i) sim->step();
    CHECK(!find(game::gridObjects(*sim, 1, eye, 200_fx, 2048), far));   // nobody sees it any more
    CHECK(find(game::gridObjects(*sim, 2, eye, 200_fx, 2048), far));
    CHECK(!find(game::gridObjects(*sim, 1, eye + Vec3{100_fx, {}, {}}, 10_fx, 2048), close));
    const auto one = game::gridObjects(*sim, 1, eye, 200_fx, 1);
    CHECK(one.size() == 1 && one[0].entity == close);
    CHECK(game::gridObjects(*sim, 0, eye, 200_fx, 2048).empty());
}

// A character's player on a server: units and buildings arrive in the snapshots, and the client predicts its steps against them.
void overTheNetwork() {
    const Content c = arena();
    net::authority::Server server(c.rules, c.map, 7);
    auto pair = net::makeLoopbackPair();
    net::authority::Client client(c.rules, c.map, std::move(pair.second));
    CHECK(server.attach(1, std::move(pair.first)));
    Simulation& sim = server.simulation();
    const Entity keep = place(sim, "keep", 2, {8_fx, {}, 11_fx});   // cells z 10..12
    const Entity porter = place(sim, "porter", 2, {Real::fromRatio(35, 4), {}, 7_fx});
    const auto known = [&](Entity e) {
        for (const auto& o : client.snapshot().grid) if (o.entity == e) return true;
        return false;
    };
    uint64_t now = 0;
    size_t compared = 0;
    const auto turn = [&](int32_t forward, bool compare) {
        now += 50;
        client.poll(now);
        actor::Input in;
        in.forward = forward;
        const bool sent = client.ready() && client.submit(in);
        const Vec3 predicted = client.predicted().pos;
        server.poll(now);
        server.step();
        if (!sent || !compare) return;
        if (server.module().character(sim, 1).pos != predicted) throw std::runtime_error("prediction differs from the server");
        ++compared;
    };
    for (int i = 0; i < 20; ++i) turn(0, false);
    CHECK(client.ready() && known(keep) && known(porter));
    for (int i = 0; i < 60; ++i) turn(1000, true);   // round the porter, then stopped by the wall
    CHECK(compared == 60);
    const Vec3 at = client.predicted().pos;
    CHECK(at.z > 8_fx && at.z < 10_fx);
    sim.world().get<game::Unit>(keep).hp = Real{};
    for (int i = 0; i < 10; ++i) turn(0, false);
    CHECK(!known(keep) && known(porter));
    for (int i = 0; i < 40; ++i) turn(1000, true);
    CHECK(client.predicted().pos.z > 12_fx);   // the wall is gone for the client too

    // an army around the character still fits one message of the transport
    for (int i = 0; i < 900; ++i) place(sim, "porter", 1, {Real::fromInt(2 + i % 28), {}, Real::fromInt(14 + (i / 28) % 16)});
    server.step();
    turn(0, false); turn(0, false); turn(0, false);
    CHECK(client.snapshot().grid.size() > 400 && client.snapshot().grid.size() <= net::authority::kMaxGridObjects);
    size_t recordBytes = 0;
    for (const auto& [id, bytes] : net::authority::snapshotRecords(client.snapshot())) recordBytes += bytes.size() + 5;
    CHECK(recordBytes < net::authority::kMaxSnapshotBytes);

    // damaged objects are refused
    const net::authority::Snapshot s = client.snapshot();
    net::authority::Snapshot records;
    CHECK(net::authority::recordsSnapshot(net::authority::snapshotRecords(s), records) && records.grid == s.grid);
    const auto refused = [&](auto damage) {
        net::authority::Snapshot bad = s, out;
        damage(bad.grid[0]);
        return !net::authority::recordsSnapshot(net::authority::snapshotRecords(bad), out);
    };
    CHECK(refused([](game::GridObject& o) { o.flags = 0x80; }));
    CHECK(refused([](game::GridObject& o) { o.entity.index = 0x7fffffff; }));
    CHECK(refused([](game::GridObject& o) { o.pos.x = Real::fromInt(2000000); }));
}

// One seat plays its character, the other gives orders to its units from above, both on one server.
void commandersOnAServer() {
    const auto connect = [](net::authority::Server& server, uint8_t slot) {
        auto pair = net::makeLoopbackPair();
        CHECK(server.attach(slot, std::move(pair.first)));
        return std::move(pair.second);
    };
    {   // a project that does not allow it, and other content
        const Content closed = arena(), other = arena(R"({"commanders":true,"respawnTicks":41})"), open = arena(R"({"commanders":true})");
        net::authority::Server no(closed.rules, closed.map), yes(open.rules, open.map);
        CHECK(!no.commanders() && yes.commanders());
        net::authority::Commander a(closed.rules, closed.map, connect(no, 2)), b(other.rules, other.map, connect(yes, 2));
        for (uint64_t now = 1; now < 500; now += 50) { a.poll(now); b.poll(now); no.poll(now); yes.poll(now); no.step(); yes.step(); }
        CHECK(!a.ready() && !a.connected() && !b.ready() && !b.connected() && !no.occupied(2) && !yes.occupied(2));
    }
    const Content c = arena(R"({"commanders":true,"snapshotRate":10})");
    net::authority::Server server(c.rules, c.map, 7);
    Simulation& sim = server.simulation();
    const Entity mine = place(sim, "guard", 2, {20_fx, {}, 20_fx}), theirs = place(sim, "porter", 1, {4_fx, {}, 28_fx});
    place(sim, "keep", 2, {8_fx, {}, 11_fx});
    net::authority::Client walker(c.rules, c.map, connect(server, 1));
    std::unique_ptr<Simulation> view;
    std::unique_ptr<net::authority::Commander> commander;
    uint64_t now = 0;
    const auto turn = [&](int32_t forward = 0) {
        now += 50;
        walker.poll(now);
        actor::Input in;
        in.forward = forward; in.yaw = Real::fromRatio(int(now / 50 % 20), 100);
        if (now % 300 == 0) in.buttons = actor::Fire;
        if (walker.ready()) walker.submit(in);
        if (commander) {
            commander->poll(now);
            if (view) commander->update(0.05);
        }
        server.poll(now);
        server.step();
    };
    // Steps until the commander shows the server's newest tick; the server waits.
    const auto same = [&] {
        for (int i = 0; i < 400 && view->tick() < sim.tick(); ++i) {
            if (!commander->waiting()) server.broadcast();
            commander->poll(++now);
            commander->update(0.05);
        }
        return view->tick() == sim.tick() && view->checksum() == sim.checksum();
    };
    for (int i = 0; i < 60; ++i) turn(700);   // the match is under way
    commander = std::make_unique<net::authority::Commander>(c.rules, c.map, connect(server, 2));
    for (int i = 0; i < 10 && !commander->ready(); ++i) turn();
    CHECK(commander->ready() && commander->header().slot == 2 && commander->header().tickRate == 20);
    view = std::make_unique<Simulation>(SimConfig{commander->header().seed, commander->header().tickRate, 0}, std::make_unique<game::GameCore>());
    view->setup(c.rules, c.map);
    std::string err;
    if (!commander->attach(*view, &err)) throw std::runtime_error("attach: " + err);
    for (int i = 0; i < 30; ++i) turn(500);
    CHECK(same());

    const Vec3 from = sim.world().get<Transform>(mine).pos, other = sim.world().get<Transform>(theirs).pos;
    CHECK(view->submit(move(*view, 1, mine, {26_fx, {}, 20_fx})) != 0);        // the seat is the connection's, not the command's
    CHECK(view->submit(move(*view, 1, theirs, {10_fx, {}, 28_fx})) != 0);     // sent, and refused by the rules: not its unit
    CHECK(view->submit(input(*view, 1, 1000, Real{})) == 0);                  // no characters by order
    CHECK(view->submit(seatControllerCommand(1, SeatController::Computer)) == 0);
    for (int i = 0; i < 100; ++i) turn(300);
    CHECK((sim.world().get<Transform>(mine).pos - from).length() > 4_fx);
    CHECK(sim.world().get<Transform>(theirs).pos == other);
    CHECK(same() && commander->restarts() == 0);
    CHECK(view->world().get<Transform>(mine).pos == sim.world().get<Transform>(mine).pos);

    // orders lead to a fight with the character
    const Vec3 walkerAt = actor::host(sim).character(sim, 1).pos;
    Command attack = move(*view, 2, mine, walkerAt);
    attack.type = game::kCmdAttack;
    CHECK(view->submit(attack) != 0);
    bool hurt = false;
    for (int i = 0; i < 400 && !hurt; ++i) { turn(); hurt = actor::host(sim).character(sim, 1).health < 100; }
    CHECK(hurt && same());

    // a picture that went wrong is replaced within a second or two
    view->world().get<Transform>(mine).pos.x += 1_fx;
    for (int i = 0; i < 80; ++i) turn(400);
    CHECK(commander->restarts() == 1 && commander->connected() && same());

    // the walker leaves: its release is a command of the tick like any other
    walker = net::authority::Client(c.rules, c.map, net::makeLoopbackPair().second);
    for (int i = 0; i < 60; ++i) turn();
    CHECK(!server.occupied(1) && same() && commander->restarts() == 1);

    // silence frees the seat
    for (uint32_t i = 0; i < net::authority::kCommanderSilenceSeconds * 20 + 40; ++i) { server.poll(++now); server.step(); }
    server.poll(++now);
    CHECK(!server.occupied(2));
}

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
        shotsHurtTheGrid();
        flyingShotsBladesAndGrenades();
        unitsHurtCharacters();
        bodiesBlock();
        CHECK(fightReplays(false) == fightReplays(true));
        crowdOnWorkers();
        characterTypes();
        result();
        screenObjects();
        overTheNetwork();
        commandersOnAServer();
        eachAlone();
        std::cout << "PASS grid and actor systems in one match\n";
    } catch (const std::exception& e) {
        std::cerr << "FAIL " << e.what() << '\n';
        return 1;
    }
}
