// Matches of people in Fledge (match_people.fdg) against the C++ before: whole matches with random rules, maps and keys, everything that a tick
// leaves behind (rows, thrown things, loot, cars, events, the checksum of the match) as one number a kind of match.
// With an argument: the time of a tick.
#include "engine/actor/ActorModule.h"
#include "engine/game/GameCore.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <random>
#include <string>
#include <utility>
#include <vector>

using namespace nemi;
namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(int64_t v) { value = (value ^ uint64_t(v)) * 1099511628211ull; }
    void add(Vec3 v) {
        add(q16(v.x));
        add(q16(v.y));
        add(q16(v.z));
    }
};
std::string hundredths(int64_t v) {
    const int64_t a = v < 0 ? -v : v;
    return (v < 0 ? "-" : "") + std::to_string(a / 100) + "." + std::to_string(a / 10 % 10) + std::to_string(a % 10);
}
struct Dice {
    std::mt19937_64 numbers;
    int64_t in(int64_t low, int64_t high) { return low + int64_t(numbers() % uint64_t(high - low + 1)); }
    bool one(int64_t of) { return in(1, of) == 1; }
    std::string part(int64_t low, int64_t high) { return hundredths(in(low, high)); }
};
std::string number(const char* key, int64_t v) { return std::string("\"") + key + "\":" + std::to_string(v); }

enum Kind { Plain, Mechanics, Bomb, Ring, LastStanding, Blades, Houses, Cars, Crowd, Programs, Alone, Hunters, Homes, Placed, Kinds };

const char* const kCar =
    R"({"id":1,"kind":"wheeled","wheeled":{"massMilli":1200000,"torque":[[900,170],[4500,260],[7000,200]],"idleRpm":900,"redlineRpm":7000)"
    R"(,"shiftUpRpm":6300,"shiftDownRpm":2000,"gearsMilli":[3200,2100,1500,1150,920],"finalDriveMilli":3700,"automatic":true,"shiftTicks")"
    R"(:12,"frictionMilli":1100,"lateralGrip":[[0,0],[20,1000],[80,850]],"longitudinalGrip":[[1000,1000],[2000,800]],"wheels":[{"offsetMi)"
    R"(lli":[-800,0,1300],"steered":true},{"offsetMilli":[800,0,1300],"steered":true},{"offsetMilli":[-800,0,-1300],"driven":true,"handbr)"
    R"(ake":true},{"offsetMilli":[800,0,-1300],"driven":true,"handbrake":true}]},"zones":[{"id":1,"centerMilli":[0,500,1500],"halfMilli":)"
    R"([900,500,700],"health":1000,"penalties":[{"stat":"steering","atZeroMilli":600},{"stat":"grip","atZeroMilli":800}]},{"id":2,"center)"
    R"(Milli":[0,500,-1500],"halfMilli":[900,500,700],"health":1200,"critical":true,"penalties":[{"stat":"engine","atZeroMilli":500}]}],")"
    R"(seats":[{"id":1,"role":"driver","entryMilli":[-1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[-2000,0,300],[2000,0,300]]},{"id)"
    R"(":2,"role":"passenger","entryMilli":[1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[2000,0,300]]}]})";

// Draw in the order used to record the C++ matches. The operands of a string
// concatenation can be evaluated in either order, even with the same seed.
std::string flightOf(Dice& d) { // a chain of up to seven changes
    const auto splitBudget = d.in(0, 40);
    const auto lifetime = d.part(5, 400);
    const auto maxDistance = d.part(500, 9000);
    std::string s = "{\"radius\":" + d.part(0, 40) + ",\"maxDistance\":" + maxDistance + ",\"lifetime\":" + lifetime + "," + number("splitBudget", splitBudget);
    if (d.one(3)) {
        const auto verticalSpeed = d.part(-200, 900);
        s += ",\"gravity\":" + d.part(0, 2000) + ",\"verticalSpeed\":" + verticalSpeed;
    }
    if (d.one(2)) s += ",\"homing\":true";
    if (d.one(4)) s += ",\"blockTerrain\":false";
    s += ",\"modifiers\":[";
    for (int64_t i = 0, n = d.in(0, 7); i < n; ++i) {
        if (i) s += ",";
        switch (d.in(0, 6)) {
            case 0: s += R"({"kind":"damage","factor":)" + d.part(50, 250); break;
            case 1: s += R"({"kind":"speed","factor":)" + d.part(20, 200); break;
            case 2: s += R"({"kind":"radius","factor":)" + d.part(50, 300); break;
            case 3: {
                const auto angle = d.part(0, 36000);
                s += R"({"kind":"split","count":)" + std::to_string(d.in(2, 5)) + ",\"angle\":" + angle;
                break;
            }
            case 4: {
                const auto after = d.part(0, 60);
                const auto angle = d.part(500, 9000);
                s += R"({"kind":"split","trigger":"time","count":)" + std::to_string(d.in(2, 5)) + ",\"angle\":" + angle + ",\"after\":" + after;
                break;
            }
            case 5: {
                const auto radius = d.part(200, 3000);
                s += R"({"kind":"ricochet","count":)" + std::to_string(d.in(1, 4)) + ",\"radius\":" + radius;
                break;
            }
            default: {
                const auto falloff = d.part(20, 100);
                s += R"({"kind":"flyThrough","count":)" + std::to_string(d.in(1, 4)) + ",\"falloff\":" + falloff;
            }
        }
        s += "}";
    }
    return s + "]}";
}

// What a kind of match adds to another one: `Alone` and `Hunters` are last standing, `Homes` houses, `Placed` a crowd.
Kind likeness(Kind kind) { return kind == Alone || kind == Hunters ? LastStanding : kind == Homes ? Houses : kind == Placed ? Crowd : kind; }
bool thinks(Kind kind, int k) { return k > 2 && (kind == Alone || kind == Hunters || kind == Homes); } // nobody commands these

std::string rulesOf(Dice& d, Kind as) {
    const Kind kind = likeness(as);
    const char* mode = kind == Bomb ? "bomb" : kind == Ring || kind == LastStanding ? "lastStanding" : d.one(3) ? "elimination" : "deathmatch";
    std::string s = std::string(R"({"actor":{"tickRate":20,"mode":")") + mode + "\",\"weapons\":[";
    const int guns = int(d.in(1, 4));
    for (int i = 0; i < guns; ++i) {
        if (i) s += ",";
        const auto range = d.part(1000, 9000);
        const auto price = d.in(0, 900);
        const auto switchTime = d.in(1, 8);
        const auto reload = d.in(1, 20);
        const auto interval = d.in(1, 6);
        const auto reserve = d.in(0, 60);
        const auto magazine = d.in(3, 30);
        s += "{" + number("damage", d.in(5, 45)) + "," + number("magazine", magazine) + "," + number("reserve", reserve) + "," + number("intervalTicks", interval) +
             "," + number("reloadTicks", reload) + "," + number("switchTicks", switchTime) + "," + number("price", price) + ",\"range\":" + range;
        if (d.one(2)) {
            const auto moveSpread = d.part(0, 4);
            const auto hipSpread = d.part(0, 4);
            s += ",\"spread\":" + d.part(0, 5) + ",\"hipSpread\":" + hipSpread + ",\"moveSpread\":" + moveSpread;
        }
        if (d.one(2)) s += ",\"recoil\":" + d.part(0, 2);
        if (d.one(3)) s += "," + number("pellets", d.in(2, 9));
        if (d.one(3)) s += ",\"automatic\":false";
        if (d.one(3)) s += ",\"penetration\":" + d.part(10, 300);
        if (kind == Programs) {
            const auto flight = flightOf(d);
            s += ",\"bulletSpeed\":" + d.part(300, 12000) + ",\"flight\":" + flight;
        } else if (d.one(3)) {
            const auto gravity = d.part(0, 2000);
            s += ",\"bulletSpeed\":" + d.part(3000, 30000) + ",\"bulletGravity\":" + gravity;
            if (d.one(3)) s += R"(,"flight":{"modifiers":[{"kind":"flyThrough","count":2,"falloff":0.5}]})";
        }
        s += "}";
    }
    const auto inputTimeout = d.in(2, 15);
    const auto rewindTicks = d.in(0, 12);
    const auto roundTicks = kind == LastStanding ? 20000 : d.in(200, 900);
    s += "]," + number("respawnTicks", d.in(3, 40)) + "," + number("roundTicks", roundTicks) + "," + number("rewindTicks", rewindTicks) + "," +
         number("inputTimeout", inputTimeout);
    if (d.one(3)) s += ",\"friendlyFire\":true";
    if (kind == Ring) s += R"(,"zone":{"radius":60,"endRadius":2,"startTick":30,"durationTicks":300,"damagePerSecond":9,"center":[4,0,4]})";
    if (kind == Blades || (kind == Mechanics && d.one(3))) {
        const auto lockRange = d.part(500, 2000);
        const auto guardTurns = d.part(5, 25);
        const auto radius = d.part(0, 80);
        const auto range = d.part(100, 400);
        const auto stagger = d.in(0, 12);
        const auto parry = d.in(0, 6);
        const auto recovery = d.in(0, 5);
        const auto active = d.in(1, 4);
        const auto windup = d.in(0, 3);
        s += ",\"melee\":{\"enabled\":true," + number("damage", d.in(10, 70)) + "," + number("windupTicks", windup) + "," + number("activeTicks", active) + "," +
             number("recoveryTicks", recovery) + "," + number("parryTicks", parry) + "," + number("staggerTicks", stagger) + ",\"range\":" + range +
             ",\"radius\":" + radius + ",\"guardTurns\":" + guardTurns + ",\"lockRange\":" + lockRange + "}";
    }
    if (kind != Plain && kind != Ring && !(kind == Blades && d.one(2))) {
        s += R"(,"mechanics":{"enabled":true)";
        for (const char* key : {"healTicks", "reviveTicks", "grenadeFuse", "freezeTicks", "plantTicks", "defuseTicks"}) s += "," + number(key, d.in(1, 6));
        const auto knockdown = d.one(2);
        const auto money = d.in(0, 3000);
        const auto armored = d.in(0, 1);
        const auto armor = d.in(0, 100);
        const auto rounds = d.in(2, 6);
        const auto bomb = d.in(20, 80);
        const auto flash = d.in(5, 60);
        const auto smoke = d.in(5, 60);
        const auto buy = d.in(20, 200);
        s += "," + number("bleedTicks", d.in(10, 80)) + "," + number("buyTicks", buy) + "," + number("smokeTicks", smoke) + "," + number("flashTicks", flash) +
             "," + number("bombTicks", bomb) + "," + number("roundsToWin", rounds) + "," + number("startArmor", armored * armor) + "," +
             number("startMoney", money) + ",\"knockdown\":" + (knockdown ? "true" : "false") + "}";
        if (d.one(2) || kind == Houses) {
            s += R"(,"gear":[{"id":1,"slot":0,"tier":2,"durability":60,"reduction":400,"zones":1},{"id":2,"slot":1,"tier":2,"durability":40,"reduction":500,"zones":2},)"
                 R"({"id":3,"slot":1,"tier":3,"durability":150,"reduction":550,"zones":2},{"id":4,"slot":2,"tier":1,"durability":1,"wear":0,"capacity":4}])";
        }
    }
    if (kind == Houses || as == Hunters) s += R"(,"bots":{"preset":")" + std::string(d.one(2) ? "normal" : "rusher") + "\"}";
    if (kind == Cars) s += std::string(R"(,"vehicleCollisions":true,"vehicleTypes":{"vehicles":[)") + kCar + "]}";
    if (kind == LastStanding) {
        s += R"(,"lastStanding":{"bounds":{"min":[-60,-60],"max":[60,60]},"zone":{"radius":90,"startTick":150,"phases":[{"wait":20,"shrink":60,"radius":30,"damage":5,"interval":5},)"
             R"({"wait":60,"shrink":60,"radius":0,"damage":30,"interval":5}]},"flight":{"speed":4,"altitude":40,"margin":20,"crossRadius":0,"doorOpen":5},)"
             R"("drop":{"autoDeployHeight":20,"minDeployHeight":10},"supplyDrops":{"firstTick":10,"interval":60,"maxDrops":3,"fall":20,"altitude":50}})";
    }
    return s + "}}";
}

std::string mapOf(Dice& d, Kind as, int people) {
    const Kind kind = likeness(as);
    std::string players, spawns, boxes = R"({"id":1,"min":[-120,-2,-120],"max":[120,0,120]})", loot, cars;
    std::vector<std::pair<int64_t, int64_t>> starts;
    for (int i = 0; i < people; ++i) {
        const bool bot = i >= 2 && (kind == LastStanding || kind == Houses || d.one(4));
        players += std::string(i ? "," : "") + "{" + number("team", kind == Bomb || i < 2 ? 1 + i % 2 : d.in(1, 4)) + (bot ? ",\"bot\":true}" : "}");
        const int64_t x = -1400 + 700 * (i % 5) + d.in(-150, 150), z = -1200 + 800 * (i / 5 % 4) + d.in(-150, 150);
        starts.push_back({x, z});
        spawns += std::string(i ? "," : "") + "[" + hundredths(x) + ",0.01," + hundredths(z) + "]";
    }
    for (int i = 0; i < (kind == Cars ? 5 : 3); ++i) {
        const int64_t x = d.in(-1500, 1500), z = d.in(-1500, 1500);
        starts.push_back({x, z});
        cars += std::string(i ? "," : "") + "{\"pos\":[" + hundredths(x) + ",0.01," + hundredths(z) + "]" + (kind == Cars && i < 4 ? ",\"type\":1,\"yaw\":" + d.part(0, 99) : "") + "}";
    }
    for (int i = 0; i < (kind == Houses ? 0 : 40); ++i) {
        const int64_t x = d.in(-1800, 1800), z = d.in(-1800, 1800);
        const auto at = hundredths;
        bool free = true;
        for (const auto& p : starts) free &= p.first < x - 250 || p.first > x + 550 || p.second < z - 250 || p.second > z + 550;
        if (!free) continue;
        const auto penetration = d.one(2) ? ",\"penetration\":" + d.part(10, 200) : "";
        const auto depth = d.in(20, 300);
        const auto height = d.part(40, 350);
        boxes += R"(,{"id":)" + std::to_string(i + 2) + ",\"min\":[" + at(x) + ",0," + at(z) + "],\"max\":[" + at(x + d.in(20, 300)) + "," + height + "," +
                 at(z + depth) + "]" + penetration + "}";
    }
    for (int i = 0; i < 30; ++i) {
        const int64_t type = d.one(3) ? 100 : d.in(1, 9);
        const auto count = d.in(1, 4);
        const auto z = d.part(-1500, 1500);
        loot += std::string(i ? "," : "") + "{\"pos\":[" + d.part(-1500, 1500) + ",0.01," + z + "]," + number("type", type) + "," + number("count", count) + "}";
    }
    std::string s = "{\"players\":[" + players + "],\"spawns\":[" + spawns + "],\"colliders\":[" + boxes + "]";
    if (kind != Plain && kind != Ring && kind != Blades)
        s += ",\"loot\":[" + loot + "],\"vehicles\":[" + cars + R"(],"ladders":[{"min":[-3,0,-3],"max":[0,5,0]}],"bombSites":[{"min":[-8,0,-8],"max":[8,3,8]}])";
    if (kind == Houses) {
        s += ",\"buildings\":[";
        const char* places[] = {"[19,0,-20]", "[19,0,4]", "[-33,0,-20]", "[-33,0,6]"};
        for (int i = 0; i < 4; ++i) {
            const auto floors = d.in(2, 4);
            const auto seed = d.in(1, 90);
            s += std::string(i ? "," : "") + "{\"pos\":" + places[i] + "," + number("yaw", d.in(0, 3)) + "," + number("seed", seed) + ",\"building\":{" + number("floors", floors) +
                 "},\"loot\":[1,2,9,1,2,9,201,202,203,204,1,2,9]}";
        }
        s += "]";
    }
    return s + "}";
}

// Inspect the inputs from the first two records of modules/actor_matches.txt
// before attributing a changed digest to the simulation.
bool fixtureOrder() {
    Dice plain{std::mt19937_64(77)}, mechanics{std::mt19937_64(78)};
    const auto rules = Json::parse(rulesOf(plain, Plain));
    const auto& gun = rules["actor"]["weapons"][0];
    const auto extra = Json::parse(rulesOf(mechanics, Mechanics));
    const auto& start = extra["actor"]["mechanics"];
    const auto map = Json::parse(mapOf(mechanics, Mechanics, 4));
    const auto& box = map["colliders"][1]["max"];
    const auto& loot = map["loot"][0];
    return gun.getInt("damage") == 40 && gun.getInt("reserve") == 43 && gun.getInt("price") == 441 &&
           gun.getFx("range") == Real::fromRatio(7317, 100) &&
           start.getInt("startArmor") == 85 && start.getInt("startMoney") == 914 && start.getBool("knockdown") &&
           box[0].fx() == Real::fromRatio(-1257, 100) && box[2].fx() == Real::fromRatio(55, 100) &&
           loot.getInt("count") == 3 && loot["pos"][0].fx() == Real::fromRatio(-874, 100);
}

// 404e3c7734 changed a positive right input to a negative turn.
// Check the per-tick value independently of the long match digests.
bool steering() {
    const auto rules = Json::parse(R"({"actor":{"tickRate":20,"mode":"deathmatch","mechanics":{"enabled":true}}})");
    const auto map = Json::parse(R"({"players":[{"team":1}],"spawns":[[-1.5,0.01,5]],"vehicles":[{"pos":[0,0.01,5]}],
                                      "colliders":[{"id":1,"min":[-200,-2,-200],"max":[200,0,200]}]})");
    auto sim = std::make_unique<Simulation>(SimConfig{77, 20, 0}, std::make_unique<game::GameCore>());
    sim->setup(rules, map);
    auto& host = actor::host(*sim);
    const auto send = [&](actor::Action action, int right) {
        actor::Input i;
        i.sequence = sim->tick() + 1;
        i.viewTick = sim->tick();
        i.action = action;
        i.right = right;
        auto c = actor::command(1, i);
        c.tick = sim->tick();
        sim->inject(c);
        sim->step();
    };
    send(actor::Action::Interact, 0);
    if (!host.character(*sim, 1).vehicle || host.vehicles(*sim).size() != 1) return false;
    send(actor::Action::None, 1000);
    if (host.vehicles(*sim)[0].yaw != Real{} - sim->dt() / 4) return false;
    send(actor::Action::None, -1000);
    return host.vehicles(*sim)[0].yaw == Real{};
}

struct Seen {
    int64_t shots = 0, hits = 0, downed = 0, dead = 0, thrown = 0, driven = 0, climbed = 0, planted = 0, rounds = 0, ended = 0, events = 0, acting = 0, staggered = 0, upstairs = 0, struck = 0, split = 0, jumped = 0;
};

void leave(Digest& all, Simulation& sim, Seen& seen) {
    auto& host = actor::host(sim);
    for (const auto& a : host.snapshots(sim)) {
        all.add(a.pos);
        all.add(a.velocity);
        for (const int64_t v : {int64_t(a.slot), int64_t(a.team), int64_t(a.life), int64_t(a.health), int64_t(a.armor), int64_t(a.ammo), int64_t(a.reserve), int64_t(a.money),
                                int64_t(a.weaponIndex), int64_t(a.owned), int64_t(a.downed), int64_t(a.shots), int64_t(a.hits), int64_t(a.kills), int64_t(a.nextFire),
                                int64_t(a.reloadUntil), int64_t(a.switchUntil), int64_t(a.respawnAt), int64_t(a.bleedUntil), int64_t(a.blindUntil), int64_t(a.lastDamage),
                                int64_t(a.vehicle), int64_t(a.climbing), int64_t(a.frozen), int64_t(a.crouched), int64_t(a.prone), int64_t(a.aiming), int64_t(a.fireHeld),
                                int64_t(a.activeAction), int64_t(a.actionUntil), int64_t(a.actionTarget), int64_t(a.parryUntil), int64_t(a.staggerUntil), int64_t(a.lockTarget),
                                int64_t(a.blockHeld), int64_t(a.meleeHasTip), int64_t(a.melee.attack), int64_t(a.melee.started), q16(a.recoil), q16(a.yaw), q16(a.pitch)})
            all.add(v);
        for (int i = 0; i < 4; ++i) all.add(int64_t(a.storedAmmo[i]) << 32 | int64_t(a.storedReserve[i]) << 8 | int64_t(a.attachments[i]));
        all.add(a.meleeTip);
        all.add(a.actionOrigin);
        for (const auto& i : a.bag) all.add(int64_t(i.type) << 32 | i.count);
        seen.downed += a.downed;
        seen.dead += a.health <= 0;
        seen.upstairs += a.pos.y > 2_fx && a.grounded;
        seen.climbed += a.climbing;
        seen.driven += a.vehicle != 0;
        seen.acting += a.activeAction != actor::Action::None;
        seen.staggered += a.staggerUntil > sim.tick();
    }
    for (const auto& p : host.projectiles(sim)) {
        all.add(p.pos);
        all.add(p.velocity);
        all.add(int64_t(p.id) << 32 | p.expires);
        all.add(int64_t(p.kind) << 32 | p.damage);
        all.add(q16(p.remaining));
        all.add(q16(p.penetration));
        for (size_t i = 0; i < p.piercedCount; ++i) all.add(p.pierced[i]);
        seen.thrown += p.kind != 0;
        seen.split += p.program.origin == projectile::FlightOrigin::Split;
        seen.jumped += p.program.origin == projectile::FlightOrigin::Ricochet;
    }
    for (const auto& l : host.loot(sim)) {
        all.add(l.pos);
        all.add(int64_t(l.id) << 40 | int64_t(l.type) << 20 | l.count);
        all.add(int64_t(l.ammo) << 32 | l.reserve);
        all.add(l.attachments);
    }
    for (const auto& v : host.vehicles(sim)) {
        all.add(v.pos);
        all.add(int64_t(v.driver) << 32 | v.health);
    }
    if (auto* hits = sim.world().resource<GridHits>()) {
        for (const auto& h : hits->queue) all.add(int64_t(h.target.index) << 40 | int64_t(h.slot) << 32 | uint32_t(h.amount)), ++seen.struck;
        hits->queue.clear();
    }
    const auto& s = host.state(sim);
    for (const int64_t v : {int64_t(s.round), int64_t(s.winner), int64_t(s.nextObject), int64_t(s.match.start), int64_t(s.match.end), int64_t(s.match.bombExplodes),
                            int64_t(s.match.scoreA), int64_t(s.match.scoreB), int64_t(s.match.winner), int64_t(s.match.planted), int64_t(s.match.carrier), int64_t(s.history.size())})
        all.add(v);
    for (const auto v : s.lastStanding.lastAttacker) all.add(v);
    for (const auto v : s.lastStanding.lastWeapon) all.add(v);
    for (const auto& e : sim.events()) {
        all.add(int64_t(e.type) << 32 | e.player);
        all.add(e.value);
        all.add(e.pos);
        ++seen.events;
    }
    all.add(int64_t(sim.checksum()));
    seen.planted += s.match.planted;
}

Real towards(Dice& d, Vec3 way) { // the turn that looks along `way`, a little off
    Real best = {}, most = -1000000_fx;
    for (int i = 0; i < 64; ++i) {
        const Real yaw = Real::fromRatio(i, 64);
        const Vec3 look = actor::direction(yaw, {});
        const Real same = look.x * way.x + look.z * way.z;
        if (most < same) most = same, best = yaw;
    }
    return best + fromQ16(d.in(-600, 600));
}

double play(Digest& all, Seen& seen, uint64_t seed, Kind as, int people, int ticks, bool look) {
    const Kind kind = likeness(as);
    Dice d{std::mt19937_64(seed)};
    const auto rules = Json::parse(rulesOf(d, as)), map = Json::parse(mapOf(d, as, people));
    auto sim = std::make_unique<Simulation>(SimConfig{seed, actor::readConfig(rules).tickRate, 0}, std::make_unique<game::GameCore>());
    if (as == Placed) sim->world().setResource<GridHits>(GridHits{}); // now the buildings are walls too
    sim->setup(rules, map);
    auto& host = actor::host(*sim);
    std::vector<Entity> units;
    if (kind == Crowd || kind == Programs) {
        sim->world().setResource<GridHits>(GridHits{});
        for (int i = 0; i < 30; ++i) {
            units.push_back(sim->world().create());
            sim->world().add<GridBody>(units.back(), GridBody{});
        }
    }
    const auto set = [&](int i) { // a unit that stands around, or a building, now and then right on somebody
        GridBody b;
        b.team = uint8_t(d.in(0, 3));
        b.structure = i % 5 == 0;
        const Vec3 at = b.structure && d.one(3) ? host.character(*sim, uint8_t(d.in(1, people))).pos : Vec3{fromQ16(d.in(-14 * 65536, 14 * 65536)), {}, fromQ16(d.in(-14 * 65536, 14 * 65536))};
        const Real wide = fromQ16(b.structure ? d.in(65536, 3 * 65536) : d.in(20000, 90000));
        b.radius = b.structure ? Real{} : wide;
        b.min = at - Vec3{wide, {}, wide};
        b.max = at + Vec3{wide, fromQ16(d.in(65536, 3 * 65536)), wide};
        *sim->world().tryGet<GridBody>(units[size_t(i)]) = b;
    };
    for (size_t i = 0; i < units.size(); ++i) set(int(i));
    double spent = 0;
    std::vector<uint32_t> sequence(size_t(people), 0);
    std::vector<int64_t> still(size_t(people), 0);
    std::vector<uint8_t> aim(size_t(people), 1);
    for (int t = 0; t < ticks && !sim->result(); ++t) {
        for (int k = 1; k <= people; ++k) {
            if (thinks(as, k)) continue;
            if (d.one(6)) aim[size_t(k - 1)] = uint8_t(d.in(1, people));
            if (kind != Cars && d.one(40)) still[size_t(k - 1)] = d.in(5, 25); // stands for a while: heals, plants, helps, climbs
            if (d.one(4)) continue;                          // nothing new from this one
            const auto me = host.character(*sim, uint8_t(k)), other = host.character(*sim, aim[size_t(k - 1)]);
            const Vec3 way = other.pos - me.pos;
            actor::Input i;
            i.sequence = ++sequence[size_t(k - 1)];
            i.viewTick = sim->tick() - uint32_t(d.in(0, std::min<int64_t>(6, sim->tick())));
            i.yaw = towards(d, way);
            i.pitch = d.one(5) ? fromQ16(d.in(-8000, 8000)) : fromQ16(d.in(-700, 300));
            i.forward = d.one(3) ? 0 : int32_t(d.in(-300, 1000));
            i.right = d.one(2) ? 0 : int32_t(d.in(-1000, 1000));
            i.buttons = 0;
            for (uint32_t bit = 0; bit < 13; ++bit)
                if (d.one(bit == 0 ? 2 : 9)) i.buttons |= 1u << bit;
            if (d.one(2)) i.buttons |= actor::Fire;
            if (d.one(5)) i.action = actor::Action(d.in(1, 10));
            if (still[size_t(k - 1)] > 0) {
                --still[size_t(k - 1)];
                if (me.climbing && d.one(2)) i.forward = int32_t(d.in(-1000, 1000)), i.right = 0;
                else i.forward = i.right = 0;
                i.buttons &= actor::Crouch | actor::Prone | actor::Aim;
                i.action = me.activeAction != actor::Action::None ? actor::Action::None : d.one(3) ? actor::Action::Plant : d.one(2) ? actor::Action::Heal : actor::Action::Interact;
                if (kind != Plain && !me.vehicle && !me.climbing && me.activeAction == actor::Action::None && d.one(8)) {
                    auto moved = host.character(*sim, uint8_t(k));
                    if (d.one(2)) moved.pos = {fromQ16(d.in(-2 * 65536, -65536)), Real::fromRatio(1, 100), fromQ16(d.in(-2 * 65536, -65536))}; // the ladder within the site
                    else moved.pos = other.pos + Vec3{1_fx, {}, {}};
                }
            }
            i.argument = uint32_t(d.one(3) ? d.in(5, 8) : d.in(0, 4));
            auto c = actor::command(uint8_t(k), i);
            c.tick = sim->tick();
            sim->inject(c);
        }
        if (!units.empty() && d.one(2)) set(int(d.in(0, 29)));
        if (kind == Cars && t < 200)
            for (int k = 1; k <= people; ++k) { // into the cars, and off
                auto me = host.character(*sim, uint8_t(k));
                if (me.vehicle || me.health <= 0 || !d.one(4)) continue;
                const auto cars = host.vehicles(*sim);
                me.pos = cars[size_t(d.in(0, int64_t(cars.size()) - 1))].pos + Vec3{Real::fromRatio(-15, 10), Real::fromRatio(1, 100), {}};
                actor::Input i;
                i.sequence = ++sequence[size_t(k - 1)];
                i.viewTick = sim->tick();
                i.action = actor::Action::Interact;
                auto c = actor::command(uint8_t(k), i);
                c.tick = sim->tick();
                sim->inject(c);
            }
        if (d.one(25)) host.character(*sim, uint8_t(d.in(1, people))).health = int32_t(d.in(1, 20));
        const auto from = std::chrono::steady_clock::now();
        sim->step();
        spent += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count();
        if (look) leave(all, *sim, seen);
    }
    for (const auto& a : host.snapshots(*sim)) seen.shots += a.shots, seen.hits += a.hits;
    seen.rounds += host.state(*sim).round;
    seen.ended += sim->result() != 0;
    return spent;
}
} // namespace

int main(int argc, char**) {
    const char* names[] = {"plain", "mechanics", "bomb", "ring", "last standing", "blades", "houses", "cars", "crowd", "programs", "alone", "hunters", "homes", "placed"};
    if (argc > 1) {
        for (int kind = 0; kind < Kinds; ++kind) {
            Digest none;
            Seen seen;
            double best = 1e30;
            for (int again = 0; again < 5; ++again) {
                double all = 0;
                for (uint64_t seed = 1; seed <= 4; ++seed) all += play(none, seen, seed, Kind(kind), 40, 200, false);
                best = std::min(best, all / 800);
            }
            std::printf("%s: %.1f us a tick of 40 people\n", names[kind], best);
        }
        return 0;
    }
    if (!fixtureOrder()) {
        std::fprintf(stderr, "Actor inputs differ from actor_matches.txt at seeds 77/78\n");
        return 1;
    }
    if (!steering()) {
        std::fprintf(stderr, "Actor vehicle yaw differs from the native steering convention\n");
        return 1;
    }
    // C++ actors at 2b2a783bbe, including the steering fix in 404e3c7734.
    const uint64_t before[Kinds] = {
        0xfc992195edb11428, // Plain
        0x6487d53d32b20b90, // Mechanics
        0xb458629c9476413e, // Bomb
        0xc648c668aedb582c, // Ring
        0xf8f200cf97db0ba1, // LastStanding
        0xab5a8f8ea9a3911c, // Blades
        0x4f04954a5b91fc3c, // Houses
        0x519ea90053b15a07, // Cars
        0xb4165b5f04bbf971, // Crowd
        0x06b8f807e5ed9ab7, // Programs
        0x2eda45bbed48b496, // Alone
        0x5c9a620dffe342d4, // Hunters
        0x200899e833b5acae, // Homes
        0x15bd97a47d46fa39, // Placed
    };
    int wrong = 0;
    for (int kind = 0; kind < Kinds; ++kind) {
        Digest all;
        Seen seen;
        for (uint64_t seed = 1; seed <= (std::getenv("FEW") ? 1u : 24u); ++seed) play(all, seen, seed * 77 + uint64_t(kind), Kind(kind), 3 + int(seed % 8), 300, true);
        const bool same = all.value == before[kind];
        wrong += !same;
        std::printf("%s %s: %016llx (shots %lld hits %lld downed %lld dead %lld thrown %lld driven %lld climbed %lld planted %lld rounds %lld ended %lld acting %lld staggered %lld events %lld upstairs %lld struck %lld split %lld jumped %lld)\n",
                    same ? "ok" : "DIFFERS", names[kind], (unsigned long long)all.value, (long long)seen.shots, (long long)seen.hits, (long long)seen.downed, (long long)seen.dead,
                    (long long)seen.thrown, (long long)seen.driven, (long long)seen.climbed, (long long)seen.planted, (long long)seen.rounds, (long long)seen.ended,
                    (long long)seen.acting, (long long)seen.staggered, (long long)seen.events, (long long)seen.upstairs,
                    (long long)seen.struck, (long long)seen.split, (long long)seen.jumped);
    }
    return wrong ? 1 : 0;
}
