// The "cannot get stuck" check on a real GameCore map (engine/game/SoftlockMap.h, docs/softlock-check.md): triggers,
// structures and terrain become the model, and the verdicts are played out in the running simulation: the reported way
// into the dead end really closes the door, and the reported solution really wins the match.
#include <cmath>
#include <cstdio>
#include <memory>
#include <string>
#include "engine/game/GameCore.h"
#include "engine/game/SoftlockMap.h"
#include "tests/AlwaysCheck.h"
#define CHECK AIVERSE_TEST_CHECK

using namespace aiverse;
using namespace aiverse::game;

namespace {
const char* const kRules = R"({
  "ai": {"controller": "scripted"}, "victory": {"mode": "survive", "seconds": 90000}, "fogOfWar": {"mode": "none"},
  "resources": {"gems": {"name": "Gems"}},
  "types": {
    "hero": {"name": "Hero", "hero": true, "health": {"max": 100}, "move": {"speed": 6}, "sight": 8},
    "soldier": {"name": "Soldier", "health": {"max": 100}, "move": {"speed": 6}, "sight": 8, "weapons": [{"range": 1, "damage": 50, "cooldown": 0.5}]},
    "beast": {"name": "Beast", "health": {"max": 40}, "move": {"speed": 1}, "sight": 1},
    "door": {"name": "Door", "structure": {"footprint": [1, 1]}, "health": {"max": 100, "invulnerable": true}},
    "crate": {"name": "Crate", "structure": {"footprint": [1, 1]}, "health": {"max": 10}}
  }})";

// Hall in the west with the key room, a corridor with a falling grille, an antechamber and the vault behind a door.
//   K key room, G grille, V vault door
const char* const kVault = R"({
  "name": "Vault", "size": [20, 9],
  "players": [{"name": "Explorer", "team": 1}],
  "terrain": {"rows": [
    "####################",
    "#....#######...#####",
    "#....#######...#...#",
    "#..............#...#",
    "#....#######.......#",
    "#....#######...#...#",
    "##.#########...#...#",
    "##...###############",
    "####################"]},
  "areas": {"key": [3, 7, 2, 1], "trap": [9, 3, 1, 1], "vaultDoor": [14, 4, 1, 1], "treasure": [17, 4, 2, 1], "doorway": [15, 4, 1, 1]},
  "entities": [{"type": "hero", "owner": 1, "pos": [2.5, 3.5]}, {"type": "door", "owner": 0, "pos": [15.5, 4.5]}],
  "triggers": [
    {"id": "take key", "once": true, "event": {"type": "enterArea", "area": "key"}, "actions": [{"type": "setVariable", "name": "key", "value": 1}]},
    {"id": "grille falls", "once": true, "event": {"type": "enterArea", "area": "trap"}, "actions": [{"type": "spawn", "unit": "door", "player": "neutral", "at": [7.5, 3.5]}]},
    {"id": "unlock vault", "once": true, "event": {"type": "enterArea", "area": "vaultDoor"}, "conditions": [{"type": "variable", "name": "key", ">=": 1}],
     "actions": [{"type": "remove", "kind": "structure", "player": "neutral", "area": "doorway"}]},
    {"id": "treasure", "event": {"type": "enterArea", "area": "treasure"}, "actions": [{"type": "victory"}]}
  ]})";

std::unique_ptr<Simulation> start(const Json& map, const char* rules = kRules) {
    auto s = std::make_unique<Simulation>(SimConfig{}, std::make_unique<GameCore>());
    s->setup(Json::parse(rules), map);
    return s;
}
Json check(const Json& map, SoftlockMapOptions o = {}, size_t* frames = nullptr) {
    auto s = start(map);
    const auto before = s->checksum();
    auto r = runSoftlockCheck(*s, map, o);
    CHECK(s->checksum() == before);                  // looking changes nothing
    if (frames) *frames = r.frames.size();
    for (auto& f : r.frames) CHECK(f.size() > 8 && f[1] == 'P');
    return r.report;
}
Json with(const char* base, const std::function<void(Json&)>& edit) { Json j = Json::parse(base); edit(j); return j; }
void addTrigger(Json& map, const char* text) { map.find("triggers")->push(Json::parse(text)); }

// Walks the hero along the steps of a report through ordinary move commands.
struct Walk {
    std::unique_ptr<Simulation> sim;
    Entity hero;
    explicit Walk(const Json& map) : sim(start(map)) {
        sim->world().each<Unit, Owner>([&](Entity e, Unit&, Owner& o) { if (o.player == 1) hero = e; });
    }
    void order(double x, double z) {
        Command c;
        c.type = kCmdMove; c.player = 1; c.units = {hero};
        c.point = {Real::fromRatio(int(x * 100), 100), Real{}, Real::fromRatio(int(z * 100), 100)};
        sim->submit(c);
    }
    // Into the cell of the point. A mover settles a little short of its order, so the last step aims past the point.
    bool to(double x, double z) {
        order(x, z);
        double lastX = -1, lastZ = -1;
        for (int i = 0, idle = 0, nudges = 0; i < 1200 && sim->result() == 0; ++i) {
            sim->step();
            const auto p = sim->world().get<Transform>(hero).pos;
            const double px = p.x.toDouble(), pz = p.z.toDouble(), dx = x - px, dz = z - pz, d = std::hypot(dx, dz);
            if (std::floor(px) == std::floor(x) && std::floor(pz) == std::floor(z)) { for (int k = 0; k < 8; ++k) sim->step(); return true; }
            idle = std::hypot(px - lastX, pz - lastZ) < 0.001 ? idle + 1 : 0;
            lastX = px; lastZ = pz;
            if (idle < 10) continue;
            if (d > 1.5 || ++nudges > 4) return false;
            order(x + dx / d, z + dz / d);
            idle = 0;
        }
        return sim->result() != 0;
    }
    bool follow(const Json& steps) {
        for (auto& s : steps.items()) {
            if (s.getStr("do") != "start" && !to(s["at"][0].toDouble(), s["at"][1].toDouble())) return false;
            if (s.has("to")) return false;           // links are not walked here
        }
        return true;
    }
};

void vault() {
    const Json map = Json::parse(kVault);
    size_t frames = 0;
    const Json r = check(map, {}, &frames);
    std::printf("%s\n", r.getStr("summary").c_str());
    CHECK(r.getStr("status") == "stuck" && !r.getBool("ok") && r["findings"].size() == 1 && frames == 1);
    CHECK(r.getInt("player") == 1 && r.getStr("unit") == "hero" && r["notModelled"].size() == 0);
    const Json& f = r["findings"][0];
    CHECK(f["steps"][f["steps"].size() - 1].getStr("what") == "grille falls" && f["closedGates"].size() == 2);
    CHECK(f["missing"][0].getStr("for") == "unlock vault" && f["missing"][0]["needs"][0].str() == "key >= 1");
    CHECK(r["solution"].size() == 5);

    Walk lost(map);                                  // the mistake, played: neither the key nor the vault can be reached any more
    CHECK(lost.follow(f["steps"]));
    CHECK(!lost.to(4.5, 7.5) && !lost.to(17.5, 4.5) && lost.sim->result() == 0);
    Walk won(map);                                   // the solution, played
    CHECK(won.follow(r["solution"]) && won.sim->result() == 1);

    // repairs: a lever that lifts the grille, the key on the right side, or a grille that waits for the key
    const Json lever = with(kVault, [](Json& m) {
        m.find("areas")->set("lever", Json::parse("[12, 1, 1, 1]"));
        m.find("areas")->set("grille", Json::parse("[7, 3, 1, 1]"));
        addTrigger(m, R"({"id": "lever", "event": {"type": "enterArea", "area": "lever"}, "actions": [{"type": "remove", "kind": "structure", "player": "neutral", "area": "grille"}]})");
    });
    Json ok = check(lever);
    CHECK(ok.getStr("status") == "safe" && ok.getBool("proof") && ok.getBool("ok") && ok["findings"].size() == 0);
    ok = check(with(kVault, [](Json& m) { m.find("areas")->set("key", Json::parse("[13, 1, 1, 1]")); }));
    CHECK(ok.getStr("status") == "safe");
    ok = check(with(kVault, [](Json& m) { (*m.find("triggers")).itemsMut()[1].set("conditions", Json::parse(R"([{"type": "variable", "name": "key", ">=": 1}])")); }));
    CHECK(ok.getStr("status") == "safe");
    // the key gone: no way to win at all
    const Json none = check(with(kVault, [](Json& m) { m.find("triggers")->itemsMut()[0].set("enabled", Json::fromBool(false)); }));
    CHECK(none.getStr("status") == "no-goal" && none["neverUsed"].size() == 2);
}

void rules() {
    // a script the check cannot see through is named and takes the proof away, not the verdict
    Json r = check(with(kVault, [](Json& m) {
        m.find("areas")->set("key", Json::parse("[13, 1, 1, 1]"));
        addTrigger(m, R"({"id": "secret", "event": {"type": "enterArea", "area": "key"}, "conditions": [{"type": "count", "kind": "structure", ">=": 9}], "actions": [{"type": "addVariable", "name": "key", "value": 1}]})");
    }));
    CHECK(r.getStr("status") == "safe" && !r.getBool("proof") && r["notModelled"].size() == 1 && r["notModelled"][0].str().find("secret") != std::string::npos);
    // gems as a price, taken by a toll and given once: paying the wrong toll first
    const auto toll = [](const char* amount, const char* beggar = "[9, 3, 1, 1]") {
        return with(kVault, [&](Json& m) {
            auto& t = m.find("triggers")->itemsMut();
            m.find("areas")->set("trap", Json::parse(beggar));
            t[0].set("actions", Json::parse(std::string(R"([{"type": "give", "resource": "gems", "amount": )") + amount + "}]"));
            t[1] = Json::parse(R"({"id": "beggar", "once": true, "event": {"type": "enterArea", "area": "trap"}, "conditions": [{"type": "resource", "resource": "gems", ">=": 1}], "actions": [{"type": "take", "resource": "gems", "amount": 1}]})");
            t[2].set("conditions", Json::parse(R"([{"type": "resource", "resource": "gems", ">=": 1}])"));
        });
    };
    CHECK(check(toll("1")).getStr("status") == "no-goal");              // the only corridor passes the beggar
    CHECK(check(toll("1", "[13, 1, 1, 1]")).getStr("status") == "stuck");   // a side room: a mistake, not a must
    CHECK(check(toll("2")).getStr("status") == "safe");
    // enemy crates: a wall for an unarmed hero, nothing for a soldier; a beast that holds the key
    const auto crate = [](const char* unit) {
        return with(kVault, [&](Json& m) {
            m.find("players")->push(Json::parse(R"({"name": "Beasts", "team": 2})"));
            m.find("entities")->itemsMut()[0].set("type", Json::string(unit));
            m.find("entities")->push(Json::parse(R"({"type": "crate", "owner": 2, "pos": [2.5, 6.5]})"));
            m.find("entities")->push(Json::parse(R"({"type": "beast", "owner": 2, "pos": [13.5, 1.5]})"));
            addTrigger(m, R"({"id": "beast key", "event": {"type": "unitDied", "unit": "beast"}, "actions": [{"type": "setVariable", "name": "key", "value": 1}]})");
        });
    };
    CHECK(check(crate("hero")).getStr("status") == "no-goal");
    CHECK(check(crate("soldier")).getStr("status") == "safe");
}

void block() {
    // doors and keys that live in scripts, described by the map block "softlock"; puzzles go through the host's solver
    const char* const kBlock = R"({"start": [2.5, 3.5], "goals": ["treasure"],
        "gates": [{"id": "vault", "area": "doorway"}],
        "links": [{"id": "chute", "from": "trap", "to": [13.5, 4.5]}],
        "actions": [{"id": "crystal", "area": "key", "gives": {"crystal": 1}, "puzzle": {"type": "tiles"}},
                    {"id": "altar", "area": "vaultDoor", "takes": {"crystal": 1}, "opens": "vault"}]})";
    const Json map = with(kVault, [&](Json& m) {
        m.set("triggers", Json::array());
        m.find("entities")->itemsMut().pop_back();
        m.set("softlock", Json::parse(kBlock));
    });
    SoftlockMapOptions o;
    int asked = 0, answer = 1;
    o.puzzle = [&](const Json& p, std::string&) { ++asked; CHECK(p.getStr("type") == "tiles"); return answer; };
    Json r = check(map, o);
    CHECK(r.getStr("status") == "safe" && r.getBool("ok") && asked == 1);   // the corridor leads back from the chute's end
    answer = 0;
    r = check(map, o);
    CHECK(r.getStr("status") == "no-goal" && r["unsolvablePuzzles"][0].str() == "crystal");
    answer = -1;
    r = check(map, o);
    CHECK(r.getStr("status") == "safe" && !r.getBool("proof") && r["notModelled"].size() == 1);
    for (const char* wrong : {R"({"goal": []})", R"({"goals": ["nowhere"]})", R"({"actions": [{"opens": "x"}]})", R"({"actions": [{"needs": {"a": -1}}]})", R"({"links": [{"from": [1, 1]}]})"}) {
        bool threw = false;
        try { check(with(kVault, [&](Json& m) { m.set("softlock", Json::parse(wrong)); })); } catch (const std::exception& e) { threw = std::string(e.what()).rfind("softlock", 0) == 0; }
        CHECK(threw);
    }
    // no goal anywhere: the check proves the way back
    r = check(with(kVault, [](Json& m) { m.find("triggers")->itemsMut().resize(1); }));
    CHECK(r.getStr("status") == "safe" && r.getBool("returnOnly") && r.getInt("sealedCells") > 0);
}
} // namespace

int main() {
    try { vault(); rules(); block(); } catch (const std::exception& e) { std::printf("FAILED: %s\n", e.what()); return 1; }
    std::puts("softlock_map_test: OK");
}
