// The rules of a match of people as Fledge reads them (match_config.fdg) against the C++ before: a full document in which keys go, come and get
// values of every kind. Texts of errors and what the reader asked for count too.
#include "engine/actor/ActorModule.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <functional>
#include <random>
#include <string>

using namespace nemi;
namespace {
struct Digest {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull; }
    void add(const std::string& s) { add(s.size()); for (const char c : s) add(uint64_t(uint8_t(c))); }
    void add(Real v) { add(uint64_t(q16(v))); }
    void add(Vec3 v) { add(v.x), add(v.y), add(v.z); }
    template <class A, class B, class... T> void add(const A& a, const B& b, const T&... all) { add(a), add(b), (add(all), ...); }
};
struct Dice {
    std::mt19937_64 g;
    int64_t in(int64_t low, int64_t high) { return low + int64_t(g() % uint64_t(high - low + 1)); }
    bool one(int n) { return in(1, n) == 1; }
};
const char* const kFull =
    R"({"actor":{"tickRate":30,"snapshotRate":10,"maxPlayers":64,"rewindTicks":8,"inputTimeout":20,"interestRadius":120.5,"worldLimit":5000,)"
    R"("mode":"battleRoyale","friendlyFire":true,"commanders":true,"roundTicks":9000,"respawnTicks":90,)"
    R"("motor":{"radius":0.4,"height":1.9,"crouchHeight":1.1,"speed":6,"sprintSpeed":9.5,"gravity":18,"jumpSpeed":7,"stepHeight":0.4},)"
    R"("weapons":[{"damage":30,"magazine":20,"reserve":90,"intervalTicks":4,"reloadTicks":70,"switchTicks":9,"damageType":"bullet","range":250,"spread":0.01,)"
    R"("hipSpread":0.02,"moveSpread":0.03,"recoil":0.01,"bulletSpeed":400,"bulletGravity":9,"flight":{"radius":0.2,"modifiers":[{"kind":"speed","factor":0.5}]},)"
    R"("penetration":1,"headMultiplier":3,"limbMultiplier":0.5,"price":900,"pellets":2,"automatic":false,"nameKey":"a.b"},{"damage":90,"flight":{"gravity":3},"bulletSpeed":50},{}],)"
    R"("zone":{"center":[10,0,-20.25],"radius":900,"endRadius":20,"startTick":60,"durationTicks":600,"damagePerSecond":9},)"
    R"("crate":[{"type":2,"count":3},{"type":101},{"type":201,"count":2}],)"
    R"("mechanics":{"enabled":true,"knockdown":true,"startArmor":10,"startMoney":900,"killReward":200,"winReward":2000,"lossReward":1000,"healTicks":50,"reviveTicks":51,)"
    R"("bleedTicks":52,"freezeTicks":53,"buyTicks":54,"plantTicks":55,"defuseTicks":56,"bombTicks":57,"grenadeFuse":58,"smokeTicks":59,"flashTicks":60,"roundsToWin":4,)"
    R"("interactRange":2,"blastRadius":9,"smokeRadius":7,"flashRadius":21},)"
    R"("gear":[{"id":1,"slot":0,"tier":1,"durability":80,"reduction":300,"zones":1}],)"
    R"("bots":{"level":2,"names":["a",null]},"vehicleCollisions":{"restitution":0.4},)"
    R"("melee":{"enabled":true,"damage":40,"windupTicks":5,"activeTicks":3,"recoveryTicks":9,"bufferTicks":7,"parryTicks":6,"staggerTicks":20,"range":1.5,"radius":0.25,)"
    R"("guardTurns":0.2,"lockRange":12}},"lastStanding":{"bounds":{"min":[-200,-200],"max":[200,200]},"zone":{"radius":300,"startTick":600,"phases":[{"wait":20,"shrink":40,"radius":100,"damage":5,"interval":5}]}},"simulationLod":{"enabled":true}})";
const char* const kCar =
    R"({"vehicles":[{"id":1,"kind":"wheeled","wheeled":{"massMilli":1200000,"torque":[[900,170],[4500,260],[7000,200]],"idleRpm":900,"redlineRpm":7000)"
    R"(,"shiftUpRpm":6300,"shiftDownRpm":2000,"gearsMilli":[3200,2100,1500,1150,920],"finalDriveMilli":3700,"automatic":true,"shiftTicks")"
    R"(:12,"frictionMilli":1100,"lateralGrip":[[0,0],[20,1000],[80,850]],"longitudinalGrip":[[1000,1000],[2000,800]],"wheels":[{"offsetMi)"
    R"(lli":[-800,0,1300],"steered":true},{"offsetMilli":[800,0,1300],"steered":true},{"offsetMilli":[-800,0,-1300],"driven":true},{"offsetMilli":[800,0,-1300],"driven":true}]})"
    R"(,"seats":[{"id":1,"role":"driver","entryMilli":[-1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[-2000,0,300],[2000,0,300]]}]}]})";

// Some value that may or may not fit.
Json any(Dice& dice) {
    static const char* const some[] = {"0", "1", "2", "7", "-1", "0.5", "0.05", "3.75", "-2.25", "30", "60", "101", "255", "1000", "100000", "100001", "1e3", "true", "false", "null",
                                       "\"\"", "\"bomb\"", "\"deathmatch\"", "\"elimination\"", "\"lastStanding\"", "\"x\"", "[]", "[1,2,3]", "[1,\"a\",3]", "[1,2,200000]", "{}", "[{}]",
                                       "{\"type\":200}", "[{\"type\":255}]", "[{\"type\":103}]", "99999999999999999999", "9223372036854775807", "{\"restitution\":2}", "{\"arc\":true}",
                                       "{\"enabled\":true}", "[{},{},{},{},{}]", "1.99999999", "[{\"type\":3,\"count\":21}]"};
    return Json::parse(some[size_t(dice.in(0, int64_t(std::size(some)) - 1))]);
}
void change(Json& j, Dice& dice) {
    if (j.isObject() && j.size()) {
        std::vector<std::string> names;
        for (const auto& [name, value] : j.members()) names.push_back(name);
        const auto& name = names[size_t(dice.in(0, int64_t(names.size()) - 1))];
        Json value = j[name];
        const int what = int(dice.in(1, 10));
        if (what <= 6 && value.size()) change(value, dice);
        else if (what <= 8) value = any(dice);
        else { j.erase(name); return; }
        j.set(name, value);
    } else if (j.isArray() && j.size()) {
        const size_t at = size_t(dice.in(0, int64_t(j.size()) - 1));
        Json list = Json::array();
        for (size_t i = 0; i < j.size(); ++i) {
            Json value = j[i];
            if (i == at) { if (value.size()) change(value, dice); else value = any(dice); }
            list.push(value);
        }
        j = list;
    }
}
void add(Digest& d, const actor::WeaponConfig& w) {
    d.add(uint64_t(w.damage), uint64_t(w.magazine), uint64_t(w.reserve), uint64_t(w.interval), uint64_t(w.reloadTicks), uint64_t(w.switchTicks), w.damageType, w.range, w.spread, w.hipSpread,
          w.moveSpread, w.recoil, w.bulletSpeed, w.bulletGravity, w.penetration, w.headMultiplier, w.limbMultiplier, uint64_t(w.price), uint64_t(w.pellets), uint64_t(w.automatic), w.nameKey);
    const auto& f = w.flight;
    d.add(uint64_t(f.enabled), uint64_t(f.homing), uint64_t(f.blockTerrain), f.radius, f.maxDistance, f.lifetime, f.gravity, f.verticalSpeed, uint64_t(f.splitBudget), uint64_t(f.arc), f.arcHeight, f.arcHeightPerDistance);
    for (const auto& m : f.modifiers) d.add(uint64_t(m.kind), m.factor, m.radius, m.angle, m.after, uint64_t(m.count), uint64_t(m.timed));
}
void add(Digest& d, const actor::Config& c) {
    for (const uint64_t v : {uint64_t(c.tickRate), uint64_t(c.snapshotRate), uint64_t(c.maxPlayers), uint64_t(c.rewindTicks), uint64_t(c.inputTimeout), uint64_t(c.friendlyFire), uint64_t(c.commanders), uint64_t(c.roundTicks),
                             uint64_t(c.respawnTicks), uint64_t(c.zoneStart), uint64_t(c.zoneDuration), uint64_t(c.zoneDamage), uint64_t(c.simulationLod.enabled)}) d.add(v);
    d.add(c.interestRadius, c.worldLimit, c.mode, c.zoneCenter, c.zoneRadius, c.zoneEndRadius);
    const auto& m = c.motor;
    d.add(m.radius, m.height, m.crouchHeight, m.speed, m.sprintSpeed, m.jumpSpeed, m.gravity, m.stepHeight);
    add(d, c.weapon);
    for (const auto& w : c.weapons) add(d, w);
    for (const auto& i : c.crate) d.add(uint64_t(i.type), uint64_t(i.count));
    const auto& s = c.systems;
    for (const uint32_t v : {uint32_t(s.enabled), uint32_t(s.knockdown), uint32_t(s.startArmor), uint32_t(s.startMoney), uint32_t(s.killReward), uint32_t(s.winReward), uint32_t(s.lossReward), s.healTicks, s.reviveTicks, s.bleedTicks,
                             s.freezeTicks, s.buyTicks, s.plantTicks, s.defuseTicks, s.bombTicks, s.roundsToWin, s.grenadeFuse, s.smokeTicks, s.flashTicks}) d.add(uint64_t(v));
    d.add(s.interactRange, s.blastRadius, s.smokeRadius, s.flashRadius);
    const auto& e = c.melee;
    for (const uint32_t v : {uint32_t(e.enabled), uint32_t(e.damage), e.windup, e.active, e.recovery, e.bufferTicks, e.parryTicks, e.staggerTicks}) d.add(uint64_t(v));
    d.add(e.range, e.radius, e.guardTurns, e.lockRange);
    d.add(uint64_t(c.locomotion.has_value()), uint64_t(c.lastStanding.has_value()), uint64_t(c.gear.size()), uint64_t(c.vehicleTypes ? c.vehicleTypes->vehicles.size() + 1 : 0));
    d.add(c.vehicleCollisions ? *c.vehicleCollisions + Real::fromInt(1) : Real{}), d.add(c.bots.dump(-1));
}
} // namespace

int main(int argc, char**) {
    Json full = Json::parse(kFull);
    full.set("vehicleTypes", Json::parse(kCar));
    if (argc > 1) {
        double best = 1e30;
        for (int i = 0; i < 200; ++i) {
            const auto from = std::chrono::steady_clock::now();
            const auto c = actor::readConfig(full);
            best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() + double(c.weapons.empty()));
        }
        std::printf("rules of a match: %.0f us\n", best);
        return 0;
    }
#if defined(__APPLE__) && defined(__x86_64__) && defined(__clang__) && !NEMI_NUMERIC_FLOAT
    // Original ActorModule.cpp (197aaa39a2^), fixed-point Apple Clang.
    // Compared the trace of all 60000 inputs, including errors and key reads.
    const uint64_t before = 0x9ef27e9f13541ace;
    constexpr struct { uint64_t seed, sum; } checkpoints[] = {
        {1, 0x9f8bba5bc49f51b7}, {7, 0xf4ddadf47469ffba}, {1000, 0x2e9d5529c43e2b9d},
        {10000, 0xe078a659c45a0a60}, {30000, 0x47fe233ae17c5407},
    };
#else
    const uint64_t before = 0xd9e56cfe4124102b; // of the C++
#endif
    Digest d;
    int good = 0, wrong = 0;
    std::vector<std::string> reasons;
    add(d, actor::readConfig(full));
    for (uint64_t seed = 1; seed <= 60000; ++seed) {
        Dice dice{std::mt19937_64(seed)};
        Json rules = seed % 3 ? full : Json::parse(R"({"actor":{"mechanics":{},"motor":{},"zone":{},"melee":{},"weapon":{}}})");
        if (!(seed % 3)) for (int k = int(dice.in(1, 6)); k > 0; --k) { // a small one gets keys of the full one
            Json actor = rules["actor"];
            const auto& from = full["actor"].members();
            const auto& [name, value] = from[size_t(dice.in(0, int64_t(from.size()) - 1))];
            actor.set(name, value), rules.set("actor", actor);
        }
        for (int k = int(dice.in(0, 3)); k > 0; --k) change(rules, dice);
        JsonAccessLog log;
        if (seed % 7 == 0) Json::setAccessLog(&log);
        try {
            const auto c = actor::readConfig(rules);
            Json::setAccessLog(nullptr);
            add(d, c), ++good;
        } catch (const std::exception& e) {
            Json::setAccessLog(nullptr);
            d.add(std::string(e.what())), d.add(uint64_t(dynamic_cast<const JsonError*>(&e) != nullptr)), ++wrong;
            if (std::find(reasons.begin(), reasons.end(), e.what()) == reasons.end()) reasons.push_back(e.what());
        }
        std::vector<std::string> asked;
        for (const auto& [object, key] : log.keys) asked.push_back(key);
        for (const auto& u : log.defaults) asked.push_back(u.key + "=" + u.def);
        std::sort(asked.begin(), asked.end()), asked.erase(std::unique(asked.begin(), asked.end()), asked.end());
        for (const auto& key : asked) d.add(key);
#if defined(__APPLE__) && defined(__x86_64__) && defined(__clang__) && !NEMI_NUMERIC_FLOAT
        for (const auto& point : checkpoints) {
            if (seed == point.seed && d.h != point.sum) {
                std::fprintf(stderr, "actor config differs at seed %llu\n", (unsigned long long)seed);
                return 1;
            }
        }
#endif
        if (std::getenv("TR")) std::printf("%llu %016llx\n", (unsigned long long)seed, (unsigned long long)d.h);
    }
    std::printf("%s: 0x%016llx (%d good, %d wrong for %zu reasons)\n", d.h == before ? "ok" : "DIFFERS", (unsigned long long)d.h, good, wrong, reasons.size());
    return d.h != before;
}
