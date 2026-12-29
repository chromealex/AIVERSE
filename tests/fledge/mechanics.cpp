// Mechanics from a description: what is read, planned and told of them, with the digest of the C++ before the move.
#include "engine/playtest/MechanicComposer.h"
#include "tests/TestCheck.h"
#include <cstdio>

using namespace nemi;
using namespace nemi::playtest;

static uint64_t mixed(uint64_t state, const std::string& text) {
    for (unsigned char c : text) state = (state ^ c) * 0x100000001b3ull;
    return state;
}

int main() {
    const Json rules = Json::parse(R"({"resources": {"gold": {"start": 100}}, "statuses": {"mage_heal": {}}, "types": {
        "_unit": {"abstract": true, "health": {"max": 100}},
        "archer": {"extends": "_unit", "name": "Лучник", "weapons": [{"id": "bow"}, {"id": "knife", "onHit": [{"type": "stun"}]}]},
        "knight": {"extends": "_unit", "name": "Рыцарь", "nameEn": "Knight", "income": {"gold": 2.5}, "statuses": ["calm"],
                   "weapons": [{"id": "sword", "onHit": {"chance": 0.5, "effects": [{"type": "stun"}, {"type": "burn", "chance": 0.35}]}}]},
        "mage": {"extends": "_unit", "name": "Маг", "abilities": [{"id": "stun"}], "onDeath": {"type": "damage"}},
        "wolf": {"extends": "_unit", "name": "Большой волк"}}})");
    static const char* const told[] = {
        "Лучники замедляют врагов на 30% на 2,5 секунды при попадании, иногда. При смерти взрывается на 80 урона в радиусе 4",
        "Knights poison enemies for 3.5 seconds with a 20% chance; the knight earns gold and steals life",
        "Маг призывает трёх больших волков раз в 25 секунд. Лечит союзников вокруг себя на 5 каждые 2 секунды",
        "The mage has an ability to shield allies, 90 for 6 seconds and then cooks soup",
        "Рыцарь оглушает врагов, когда погибает. Регенерирует! Отталкивает: шанс 1.2.3 процентов",
        "замедляет вдвое"};
    uint64_t state = 0xcbf29ce484222325ull;
    state = mixed(state, mechanicEffects().dump(-1));
    state = mixed(state, mechanicTriggers().dump(-1));
    const auto refused = [&](auto f) {
        try { f(); } catch (const std::exception& e) { state = mixed(state, e.what()); }
    };
    size_t parts = 0;
    for (const char* text : told) for (const char* type : {"", "archer", "mage", "none"}) refused([&] {
        const MechanicReading read = readMechanic(text, rules, type);
        for (auto& p : read.parts) state = mixed(state, mechanicPartJson(p).dump(-1));
        for (auto& s : read.unknown) state = mixed(state, s);
        parts += read.parts.size();
        const MechanicPlan plan = planMechanic(rules, read.parts);
        state = mixed(state, mechanicChangesJson(plan.changes).dump(-1));
        state = mixed(state, plan.rules.dump(-1));
    });
    const Json effects = mechanicEffects();
    for (const Json& e : effects.items()) for (const char* trigger : {"", "hit", "cast", "pulse", "death", "always"}) for (const char* target : {"", "enemies", "allies", "self"}) {
        for (const char* type : {"archer", "knight", "mage"}) refused([&] {
            MechanicPart p;
            p.effect = e.getStr("id"), p.trigger = trigger, p.target = target, p.type = type;
            if (p.effect == "summon" || p.effect == "train") p.other = "wolf";
            p.amount = p.percent = 1.0 / 3 + 1;
            const MechanicSign sign = mechanicSign(p);
            state = mixed(state, sign.measure + (sign.more ? "+" : "-"));
            for (auto& s : mechanicSystems(p)) state = mixed(state, s);
            for (auto& s : mechanicComponents(p)) state = mixed(state, s);
            const MechanicPlan plan = planMechanic(rules, {p});
            state = mixed(state, mechanicPartJson(plan.parts[0]).dump(-1));
            state = mixed(state, plan.rules.dump(-1));
            Json back = plan.rules;
            applyMechanic(back, plan.changes, true);
            NEMI_TEST_CHECK(back == rules);
        });
    }
    std::printf("mechanics: %zu parts, %016llx\n", parts, static_cast<unsigned long long>(state));
    NEMI_TEST_CHECK(state == 0x4c7e77da18e0291aull);
}
