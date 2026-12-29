// The map of a match of people as Fledge reads it (match_map.fdg), and matches that somebody saved (match_saved.fdg), against the C++ before: maps in
// which keys go and get values of every kind, and matches in which single values of the world are made wrong. Texts of errors count.
#include <map>
#include "engine/actor/ActorModule.h"
#include "engine/game/GameCore.h"
#include "engine/sim/HostSystems.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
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
const char* const kCar =
    R"({"vehicles":[{"id":1,"kind":"wheeled","wheeled":{"massMilli":1200000,"torque":[[900,170],[4500,260],[7000,200]],"idleRpm":900,"redlineRpm":7000)"
    R"(,"shiftUpRpm":6300,"shiftDownRpm":2000,"gearsMilli":[3200,2100,1500,1150,920],"finalDriveMilli":3700,"automatic":true,"shiftTicks")"
    R"(:12,"frictionMilli":1100,"lateralGrip":[[0,0],[20,1000],[80,850]],"longitudinalGrip":[[1000,1000],[2000,800]],"wheels":[{"offsetMi)"
    R"(lli":[-800,0,1300],"steered":true},{"offsetMilli":[800,0,1300],"steered":true},{"offsetMilli":[-800,0,-1300],"driven":true},{"offsetMilli":[800,0,-1300],"driven":true}]})"
    R"(,"seats":[{"id":1,"role":"driver","entryMilli":[-1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[-2000,0,300],[2000,0,300]]}]}]})";

const char* const kMap =
    R"({"players":[{"team":1},{"team":2,"bot":true},{"team":1},{"team":2}],"spawns":[[0,1,0],[4.5,1,0.25],[8,1,-3],[-6,1,2],[0,0,0]],)"
    R"("colliders":[{"id":1,"min":[-300,-2,-300],"max":[300,0,300],"surface":"mud"},{"id":2,"min":[20,0,20],"max":[24,3,26.5],"penetration":0.5},)"
    R"({"id":7,"center":[-20,1,5],"half":[2,1.5,0.25],"yaw":0.12,"surface":"ice"},{"id":9,"center":[30,2,-20],"half":[4,2,1],"yaw":-1.4,"penetration":3}],)"
    R"("ladders":[{"min":[19,0,20],"max":[20,3,21]}],"bombSites":[{"min":[-9,0,-9],"max":[-5,2,-4]},{"min":[1,0,1],"max":[2,2,2]}],)"
    R"("loot":[{"type":1,"pos":[1,0.5,1],"count":3},{"type":101,"pos":[2,0.5,1.75]},{"type":201,"pos":[3,0.5,1]},{"type":9,"pos":[3,0.5,2]}],)"
    R"("vehicles":[{"pos":[40,1,40],"speed":20},{"pos":[50,1,40.5],"type":1,"yaw":0.25},{"pos":[60,1,40],"type":1}],)"
    R"("buildings":[{"pos":[-60,0,-60],"yaw":1,"seed":77,"loot":[1,2,101,201,3]},{"pos":[-100,0,10.5],"building":{"floors":2},"loot":[4]}],"extra":1})";
Json any(Dice& dice) {
    static const char* const some[] = {"0", "1", "2", "7", "-1", "0.5", "3.75", "-2.25", "30", "101", "202", "255", "1610612736", "1342177280", "1073741824", "4294967295", "4294967296", "100001", "2049", "1e3", "true", "false",
                                       "null", "\"\"", "\"mud\"", "\"x\"", "[]", "[1,2,3]", "[1,\"a\",3]", "[1,2,200000]", "[4,1,0]", "{}", "[{}]", "[[1,1,1]]", "[1e2,1,1]", "[{\"type\":3,\"count\":21}]",
                                       "99999999999999999999", "9223372036854775807", "[{\"yaw\":0.5}]", "1.99999999", "{\"floors\":3}", "[200]"};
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
Json rulesOf(int kind) {
    Json actor = Json::parse(R"({"tickRate":30,"maxPlayers":8,"worldLimit":400,"mechanics":{"enabled":true,"startArmor":5},"weapons":[{},{"damage":60,"magazine":7,"reserve":33,"bulletSpeed":300}],)"
                             R"("gear":[{"id":1,"slot":0,"tier":1,"durability":80,"reduction":300,"zones":1}],"melee":{"enabled":true}})");
    actor.set("mode", Json::parse(kind == 1 ? "\"bomb\"" : "\"deathmatch\""));
    if (kind != 2) {
        Json cars = Json::parse(kCar);
        cars.set("surfaces", Json::parse(R"({"mud":{"gripMilli":500},"ice":{"gripMilli":200}})"));
        actor.set("vehicleTypes", cars);
    }
    if (kind == 3) actor.set("mechanics", Json::parse("{}")), actor.erase("vehicleTypes"), actor.erase("gear");
    if (kind == 4) actor.set("lastStanding", Json::parse(R"({"bounds":{"min":[-200,-200],"max":[200,200]},"zone":{"radius":300,"startTick":600,"phases":[{"wait":20,"shrink":40,"radius":100,"damage":5,"interval":5}]}})")), actor.set("mode", Json::parse("\"lastStanding\""));
    Json rules = Json::object();
    rules.set("actor", actor);
    return rules;
}
Json mapOf(int kind) {
    std::string s = kMap;
    if (kind == 2 || kind == 3) // no cars with a type, and no gear
        for (const auto& [from, to] : {std::pair<std::string, std::string>{"\"surface\"", "\"note\""}, {"\"type\":1,\"yaw\"", "\"yaw\""}, {",\"type\":1}]", "}]"}, {"201", "2"}})
            for (size_t at; (at = s.find(from)) != std::string::npos;) s.replace(at, from.size(), to);
    return Json::parse(s);
}
std::unique_ptr<Simulation> begun(const Json& rules, const Json& map) {
    auto sim = std::make_unique<Simulation>(SimConfig{5, 30, 0, true}, std::make_unique<game::GameCore>());
    sim->setup(rules, map);
    return sim;
}
void add(Digest& d, const actor::ActorHost& h, Simulation& sim) {
    std::map<uint32_t, world::Bounds> boxes;
    for (const auto& [id, c] : h.collision().colliders()) boxes[id] = c.bounds;
    for (const auto& [id, c] : boxes) d.add(uint64_t(id), c.min, c.max);
    for (const auto& a : h.snapshots(sim)) d.add(a.pos, uint64_t(a.team), uint64_t(a.armor), uint64_t(a.money));
    for (const auto& l : h.loot(sim)) d.add(uint64_t(l.id), l.pos, uint64_t(l.type), uint64_t(l.count), uint64_t(l.ammo), uint64_t(l.reserve));
    for (const auto& v : h.vehicles(sim)) d.add(uint64_t(v.id), v.pos, v.yaw, v.speed);
    d.add(uint64_t(h.state(sim).match.carrier), uint64_t(h.state(sim).nextObject));
}
struct Seen { int good = 0, wrong = 0; std::vector<std::string> reasons; };

uint64_t maps(int rounds, Seen& seen) {
    Digest d;
    for (int kind = 0; kind < 5; ++kind)
        for (const bool shared : {false, true}) {
            const Json map = mapOf(kind);
            const Json rules = rulesOf(kind);
            const auto sim = begun(rules, map);
            if (shared) sim->world().setResource<SharedMatch>(SharedMatch{});
            for (int i = 0; i < rounds / 10; ++i) {
                Dice dice{std::mt19937_64(uint64_t(i * 10 + kind * 2 + shared + 1))};
                Json now = map;
                for (int k = i ? int(dice.in(1, 2)) : 0; k > 0; --k) change(now, dice);
                const World world = sim->world(); // as it was, for the next one
                try {
                    actor::ActorHost h;
                    World& w = sim->world();
                    auto& old = actor::host(*sim);
                    for (const Entity e : old.vehicleEntities(*sim)) w.destroy(e);
                    for (const Entity e : old.lootEntities(*sim)) w.destroy(e);
                    h.setup(*sim, rules, now);
                    add(d, h, *sim), ++seen.good;
                } catch (const std::exception& e) {
                    const std::string what = e.what();
                    d.add(what), d.add(uint64_t(dynamic_cast<const JsonError*>(&e) != nullptr)), ++seen.wrong;
                    if (std::find(seen.reasons.begin(), seen.reasons.end(), what) == seen.reasons.end()) seen.reasons.push_back(what);
                }
                sim->world() = world;
            }
        }
    return d.h;
}

uint64_t saves(int rounds, Seen& seen) {
    Digest d;
    for (int kind = 0; kind < 5; ++kind) {
        const Json map = mapOf(kind);
        const auto sim = begun(rulesOf(kind), map);
        auto& h = actor::host(*sim);
        World& w = sim->world();
        for (int t = 0; t < 12; ++t) sim->step();
        for (int i = 0; i < 3; ++i) {
            actor::Projectile p{};
            p.id = h.state(*sim).nextObject++, p.owner = uint8_t(1 + i), p.kind = uint8_t(i), p.pos = Vec3{Real::fromInt(i), Real::fromInt(2), {}};
            w.add<actor::Projectile>(w.create(), p);
        }
        for (int i = 0; i < rounds / 5; ++i) {
            Dice dice{std::mt19937_64(uint64_t(i * 5 + kind + 1))};
            const World before = w;
            const auto some = [&]() -> int64_t { static const int64_t v[] = {0, 1, 2, 3, 4, 5, 9, 10, 11, 15, 16, 20, 21, 24, 25, 100, 101, -1, 500, 501, 16000, 16001, 65535, 400, -401}; return v[size_t(dice.in(0, 24))]; };
            const auto people = [&](auto& a) {
                const int64_t v = some();
                switch (dice.in(1, 22)) {
                case 1: a.slot = uint8_t(v); break;
                case 2: a.team = uint8_t(v); break;
                case 3: a.pos.x = Real::fromInt(v); break;
                case 4: a.pos.y = Real::fromInt(v); break;
                case 5: a.life = uint32_t(v); break;
                case 6: a.weaponIndex = uint8_t(v); break;
                case 7: a.actionTarget = uint32_t(v); break;
                case 8: a.activeAction = actor::Action(uint8_t(v)); break;
                case 9: a.owned = uint8_t(v); break;
                case 10: a.armor = int32_t(v); break;
                case 11: a.health = int32_t(v); break;
                case 12: a.money = int32_t(v); break;
                case 13: a.bag.push_back({int32_t(some()), int32_t(v)}); break;
                case 14: for (int k = int(dice.in(1, 26)); k > 0; --k) a.bag.push_back({1, 1}); break;
                case 15: a.lockTarget = uint8_t(v); break;
                case 16: a.melee.attack = v; break;
                case 17: a.melee.queued = v; break;
                case 18: a.melee.started = uint32_t(v); a.melee.lastTick = uint32_t(some()); break;
                case 19: a.melee.queuedAt = uint32_t(v); a.melee.lastTick = uint32_t(some()); break;
                case 20: for (int k = int(dice.in(1, 3)); k > 0; --k) a.melee.hitTargets.push_back(dice.one(2) ? some() : (int64_t(1) << 32) + some()); break;
                case 21: a.lastInputTick = uint32_t(v); break;
                default: a.melee.hitTargets = {1, 2, 4, (int64_t(1) << 32) + 5}; break;
                }
            };
            auto& s = h.state(*sim);
            for (int64_t k = dice.in(0, 2); k > 0; --k) {
                const int64_t v = some();
                switch (dice.in(1, kind == 4 ? 9 : 7)) {
                case 1: case 2: { auto a = h.character(*sim, uint8_t(dice.in(1, 4))); people(a); break; }
                case 3: if (!s.history.empty()) people(s.history[size_t(dice.in(0, int64_t(s.history.size()) - 1))].characters[size_t(dice.in(0, 3))]); break;
                case 4: {
                    auto& p = w.get<actor::Projectile>(h.projectileEntities(*sim)[size_t(dice.in(0, 2))]);
                    switch (dice.in(1, 7)) { case 1: p.id = uint32_t(v); break; case 2: p.owner = uint8_t(v); break; case 3: p.kind = uint8_t(v); break; case 4: p.weapon = uint8_t(v); break; case 5: p.piercedCount = uint8_t(v); break; case 6: p.pos.z = Real::fromInt(v); break; default: p.program.enabled = true; }
                    break;
                }
                case 5: {
                    const auto all = h.vehicleEntities(*sim);
                    if (all.empty()) break;
                    const Entity e = all[size_t(dice.in(0, int64_t(all.size()) - 1))];
                    auto& c = w.get<actor::Vehicle>(e);
                    auto* r = w.tryGet<vehicles::VehicleDrive>(e);
                    switch (dice.in(1, r ? 9 : 4)) { case 1: c.id = uint32_t(v); break; case 2: c.driver = uint8_t(v); break; case 3: c.health = int32_t(v); break; case 4: c.pos.x = Real::fromInt(v); break; case 5: r->type = v; break; case 6: r->player = uint8_t(v); break; case 7: r->player = uint8_t(v), r->driver = h.characterEntity(*sim, uint8_t(dice.in(1, 4))); break; default: r->seats.occupants[dice.in(1, 2)] = v; }
                    break;
                }
                case 6: {
                    const auto all = h.lootEntities(*sim);
                    if (all.empty()) break;
                    auto& l = w.get<actor::Loot>(all[size_t(dice.in(0, int64_t(all.size()) - 1))]);
                    if (dice.one(2)) l.id = uint32_t(v); else l.pos.y = Real::fromInt(v);
                    break;
                }
                case 7:
                    switch (dice.in(1, 5)) { case 1: s.round = uint32_t(v); break; case 2: s.nextObject = uint32_t(v); break; case 3: s.history.back().tick = uint32_t(v); break; case 4: s.history.back().characters.pop_back(); break; default: s.lastStanding.enabled = !s.lastStanding.enabled; }
                    break;
                case 8: s.lastStanding.lastAttacker[size_t(dice.in(0, 3))] = uint8_t(v); break;
                default:
                    switch (dice.in(1, 4)) { case 1: s.lastStanding.lastAttacker.pop_back(); break; case 2: s.lastStanding.lastWeapon.push_back(1); break; case 3: s.lastStanding.divers.emplace_back(); break; default: s.lastStanding.standings.players.erase(2); }
                }
            }
            std::string bytes;
            Archive a(&bytes);
            const bool carried = h.validatePortableWorld(w, sim->tick()), kept = h.serializeState(*sim, a);
            d.add(uint64_t(carried) | uint64_t(kept) << 1), d.add(bytes);
            (carried ? seen.good : seen.wrong)++;
            if (kept && !carried) seen.reasons.push_back("only kept");
            w = before;
        }
    }
    return d.h;
}
} // namespace

int main(int argc, char**) {
    if (argc > 1) {
        const Json rules = rulesOf(0), map = mapOf(0);
        double set = 1e30, save = 1e30;
        const auto sim = begun(rules, map);
        for (int i = 0; i < 100; ++i) sim->step();
        const auto now = [] { return std::chrono::steady_clock::now(); };
        for (int i = 0; i < 40; ++i) {
            auto from = now();
            const auto other = begun(rules, map);
            set = std::min(set, std::chrono::duration<double, std::micro>(now() - from).count());
            std::string bytes;
            Archive a(&bytes);
            from = now();
            actor::host(*sim).serializeState(*sim, a);
            save = std::min(save, std::chrono::duration<double, std::micro>(now() - from).count());
        }
        std::printf("a match from its map: %.0f us, a match saved: %.1f us\n", set, save);
        return 0;
    }
    Seen m, s;
    const uint64_t of_maps = maps(20000, m), of_saves = saves(30000, s);
    const bool ok = of_maps == 0x0e6acaabb14bc987 && of_saves == 0xcbcd48df9f69a5bf; // of the C++
    std::printf("%s: maps 0x%016llx (%d good, %d wrong for %zu reasons), saves 0x%016llx (%d good, %d wrong, %zu only in the way of old)\n", ok ? "ok" : "DIFFERS", (unsigned long long)of_maps, m.good, m.wrong, m.reasons.size(),
                (unsigned long long)of_saves, s.good, s.wrong, s.reasons.size());
    return !ok;
}
