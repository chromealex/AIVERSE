// The examples of the page demos/mechanic-composer: each becomes a plan that works, and both matches show the difference.
#include "demos/mechanic-composer/Arena.h"
#include "tests/AlwaysCheck.h"
#include <cmath>
#include <iostream>
#include <string_view>
using namespace aiverse;

int main() {
    composerdemo::Arena arena;
    const char* texts[][3]{
        {"Лучник замедляет врагов на 50% на 3 секунды при попадании и поджигает их", "The archer slows enemies by 50% for 3 seconds on a hit and burns them", "slow:hit poison:hit"},
        {"Маг призывает трёх волков раз в 8 секунд", "The mage summons three wolves every 8 seconds", "summon:pulse"},
        {"Когда рыцарь погибает, он взрывается на 900 урона в радиусе 3", "When the knight dies, he explodes for 900 damage, radius 3", "damage:death"},
        {"Маг прикрывает союзников щитом 200 на 6 секунд, перезарядка 7 секунд", "The mage has a spell to shield allies, 200 for 6 seconds, every 7 seconds", "shield:cast"},
        {"Башня отталкивает врагов вокруг себя на 2 клетки каждые 3 секунды", "The tower pushes enemies around it by 2 cells every 3 seconds", "push:pulse"}};
    for (auto& t : texts) for (int lang = 0; lang < 2; ++lang) {
        if (!arena.compose(t[lang])) std::cerr << t[lang] << ": " << arena.status().getStr("error") << "\n";
        std::string got;
        for (auto& p : arena.status()["parts"].items()) got += (got.empty() ? "" : " ") + p["part"].getStr("effect") + ":" + p["part"].getStr("trigger");
        if (got != t[2] || !arena.status().getBool("passed")) std::cerr << t[lang] << ": " << arena.status().dump() << "\n";
        AIVERSE_TEST_CHECK(got == t[2] && arena.status().getBool("passed") && arena.status()["unknown"].size() == 0);
        bool effects = false, moved = false;
        double most = 0;
        for (int i = 0; i < 60 * 9; ++i) {
            arena.update(1. / 60);
            const auto& m = arena.matches();
            most = std::max(most, std::abs(m[1].value - m[0].value));
            for (auto& b : m[1].bodies) { effects |= !b.effects.empty(); moved |= b.stride > 0; AIVERSE_TEST_CHECK(std::isfinite(b.at.x) && std::isfinite(b.yaw)); }
            for (auto& b : m[0].bodies) AIVERSE_TEST_CHECK(b.effects.empty() || arena.status()["parts"].size() > 1);
            AIVERSE_TEST_CHECK(!m[1].bodies.empty());
        }
        if (!(most > .5 && (effects || moved || std::string_view(t[2]).substr(0, 6) == "summon" || t[2][0] != 's'))) std::cerr << t[lang] << ": " << most << effects << moved << "\n";
        AIVERSE_TEST_CHECK(most > .5 && (effects || moved || std::string_view(t[2]).substr(0, 6) == "summon" || t[2][0] != 's'));
    }
    AIVERSE_TEST_CHECK(!arena.compose("замедляет врагов") && arena.status().has("error") && arena.matches()[1].bodies.size() > 0);
    arena.update(.02);
    std::cout << "mechanics from words, the page: OK\n";
}
