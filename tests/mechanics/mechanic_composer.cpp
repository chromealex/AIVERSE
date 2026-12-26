// Mechanics from a description: what is read, what is written into the rules, and that every effect with every trigger
// really does in a match what it promises.
#include "engine/game/Internal.h"
#include "engine/game/MechanicTrial.h"
#include "tests/AlwaysCheck.h"
#include <cstring>
#include <iostream>
#include <set>
using namespace aiverse;
using namespace aiverse::playtest;

static const char* kRules = R"({"resources":{"gold":{"start":100}},"types":{
 "_unit":{"abstract":true,"health":{"max":100},"move":{"speed":3,"radius":0.4},"sight":8},
 "archer":{"extends":"_unit","name":"Лучник","weapons":[{"id":"bow","range":5,"damage":5,"cooldown":1,"projectileSpeed":12}]},
 "knight":{"extends":"_unit","name":"Рыцарь","nameEn":"Knight","weapons":[{"id":"sword","range":1.2,"damage":5,"cooldown":1,"onHit":{"chance":0.5,"effects":[{"type":"stun","duration":0.2}]}}]},
 "mage":{"extends":"_unit","name":"Маг"},
 "wolf":{"extends":"_unit","name":"Волк"},
 "hut":{"name":"Хижина","health":{"max":300},"structure":{"footprint":[2,2]}}}})";

static MechanicPart one(const char* text, const Json& rules) {
    const auto r = readMechanic(text, rules);
    if (r.parts.size() != 1 || !r.unknown.empty()) std::cerr << text << ": " << r.parts.size() << " parts, " << r.unknown.size() << " unknown\n";
    AIVERSE_TEST_CHECK(r.parts.size() == 1 && r.unknown.empty());
    return r.parts[0];
}
template <class F> static void refuses(F f, const char* why) {
    try { f(); } catch (const std::exception& e) {
        if (!std::strstr(e.what(), why)) std::cerr << "expected '" << why << "', got: " << e.what() << "\n";
        AIVERSE_TEST_CHECK(std::strstr(e.what(), why));
        return;
    }
    std::cerr << "accepted: " << why << "\n";
    AIVERSE_TEST_CHECK(false);
}

int main(int argc, char** argv) {
    const Json rules = Json::parse(kRules);
    if (argc > 1) {                                   // aiverse_mechanic_composer_tests "text": what the reader makes of it
        const auto r = readMechanic(argv[1], rules);
        for (auto& p : r.parts) std::cout << mechanicPartJson(p).dump(-1) << "\n";
        for (auto& u : r.unknown) std::cout << "unknown: " << u << "\n";
        return 0;
    }
    // ---- reading
    auto p = one("Лучник замедляет врагов на 30% на 4 секунды при попадании", rules);
    AIVERSE_TEST_CHECK(p.effect == "slow" && p.type == "archer" && p.trigger == "hit" && p.percent == 30 && p.seconds == 4);
    p = one("Knights poison enemies for 3.5 seconds with a 20% chance", rules);
    AIVERSE_TEST_CHECK(p.effect == "poison" && p.type == "knight" && p.seconds == 3.5 && p.chance == 20 && p.percent == 0);
    p = one("Когда рыцарь погибает, он взрывается на 80 урона в радиусе 4", rules);
    AIVERSE_TEST_CHECK(p.effect == "damage" && p.trigger == "death" && p.type == "knight" && p.amount == 80 && p.radius == 4);
    p = one("Маг призывает трёх волков раз в 25 секунд", rules);
    AIVERSE_TEST_CHECK(p.effect == "summon" && p.type == "mage" && p.other == "wolf" && p.count == 3 && p.every == 25);
    p = one("Маг лечит союзников вокруг себя на 5 каждые 2 секунды", rules);
    AIVERSE_TEST_CHECK(p.effect == "heal" && p.trigger == "pulse" && p.target == "allies" && p.amount == 5 && p.every == 2);
    p = one("The mage has an ability to shield allies, 90 for 6 seconds", rules);
    AIVERSE_TEST_CHECK(p.effect == "shield" && p.trigger == "cast" && p.amount == 90 && p.seconds == 6);
    p = one("Хижина сама выпускает волков каждые 5 секунд", rules);
    AIVERSE_TEST_CHECK(p.effect == "train" && p.type == "hut" && p.other == "wolf" && p.every == 5);
    auto r = readMechanic("Лучник поджигает врагов и отталкивает их на 1,5 клетки. Рыцарь регенерирует. Лучник варит суп", rules);
    AIVERSE_TEST_CHECK(r.parts.size() == 3 && r.parts[1].effect == "push" && r.parts[1].amount == 1.5 && r.parts[1].type == "archer" && r.parts[2].type == "knight");
    AIVERSE_TEST_CHECK(r.unknown.size() == 1 && r.unknown[0] == "Лучник варит суп");
    refuses([&] { readMechanic("замедляет врагов", rules); }, "whose mechanic");
    refuses([&] { readMechanic("slows", rules, "dragon"); }, "unknown type 'dragon'");


    // ---- writing
    auto plan = planMechanic(rules, readMechanic("Рыцарь замедляет врагов при ударе", rules).parts);
    const Json& hit = plan.rules["types"]["knight"]["weapons"][size_t(0)]["onHit"];
    AIVERSE_TEST_CHECK(hit.size() == 2 && hit[size_t(0)]["chance"].toDouble() == .5 && hit[size_t(1)].getStr("status") == "knight_slow");   // the old effect keeps its chance
    AIVERSE_TEST_CHECK(plan.rules["types"]["knight"].getStr("extends") == "_unit" && plan.rules["types"]["archer"] == rules["types"]["archer"]);
    Json edited = rules;
    const auto changes = mechanicChangesFrom(Json::parse(mechanicChangesJson(plan.changes).dump()));
    applyMechanic(edited, changes);
    AIVERSE_TEST_CHECK(edited == plan.rules);
    refuses([&] { applyMechanic(edited, changes); }, "has changed since");
    applyMechanic(edited, changes, true);
    AIVERSE_TEST_CHECK(edited == rules);
    MechanicPart bad; bad.type = "mage"; bad.effect = "slow"; bad.percent = 100;
    refuses([&] { planMechanic(rules, {bad}); }, "percent must be 1..95");
    bad.percent = 0; bad.effect = "fly";
    refuses([&] { planMechanic(rules, {bad}); }, "unknown effect 'fly'");
    bad.effect = "summon";
    refuses([&] { planMechanic(rules, {bad}); }, "needs a unit type");
    refuses([&] { mechanicPartFrom(Json::parse(R"({"effect":"slow","speed":1})")); }, "no 'speed'");
    bad.effect = "slow"; bad.trigger = "hit";
    plan = planMechanic(rules, {bad});
    AIVERSE_TEST_CHECK(plan.parts[0].trigger == "cast" && plan.parts[0].notes.size() == 1);

    // ---- every effect with every trigger, in a match
    int trials = 0, failed = 0;
    const Json blocks = mechanicEffects();
    for (auto& e : blocks.items()) for (auto& t : e["triggers"].items()) {
        MechanicPart m; m.effect = e.getStr("id"); m.trigger = t.str(); m.type = m.effect == "train" ? "hut" : m.trigger == "hit" || m.trigger == "always" ? "archer" : "mage";
        if (m.effect == "summon" || m.effect == "train") m.other = "wolf";
        const auto one = planMechanic(rules, {m});
        AIVERSE_TEST_CHECK(one.parts[0].trigger == m.trigger);
        const Json shown = game::mechanicTrial(rules, one);
        ++trials;
        if (!shown.getBool("passed")) { ++failed; std::cerr << "FAIL " << m.trigger << " " << shown["parts"][size_t(0)].getStr("text") << "\n"; }
        else std::cout << m.trigger << " " << shown["parts"][size_t(0)].getStr("text") << "\n";
        // the systems and components named are the ones the engine declares
        std::set<std::string> touched;
        for (auto& s : mechanicSystems(one.parts[0])) {
            const auto a = game::coreSystemAccess(s);
            for (auto* ids : {&a.reads, &a.writes}) for (auto id : *ids) touched.insert(AccessTypeNames::name(id));
        }
        for (auto& c : mechanicComponents(one.parts[0])) {
            const bool known = std::any_of(touched.begin(), touched.end(), [&](const std::string& n) { return n.size() >= c.size() && n.find(c) != std::string::npos; });
            if (!known) std::cerr << m.effect << "/" << m.trigger << ": no system named touches " << c << "\n";
            AIVERSE_TEST_CHECK(known);
        }
    }
    AIVERSE_TEST_CHECK(failed == 0);

    // two parts at once: each is judged against the rules with the other one
    plan = planMechanic(rules, readMechanic("Лучник замедляет врагов при попадании и поджигает их", rules).parts);
    const Json both = game::mechanicTrial(rules, plan);
    AIVERSE_TEST_CHECK(plan.parts.size() == 2 && both.getBool("passed") && both.dump() == game::mechanicTrial(rules, plan).dump());
    std::cout << trials << " mechanics played with and without: OK\n";
}
