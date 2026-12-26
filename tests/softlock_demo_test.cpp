// The vault behind the softlock web demo (demos/softlock/Vault.h): every button changes the verdict it promises, and the
// hero ends where the verdict says.
#include "demos/softlock/Vault.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>
#define CHECK AIVERSE_TEST_CHECK
using namespace aiverse::softlockdemo;

static void play(Vault& v) {
    v.walk();
    CHECK(v.walking());
    for (int i = 0; i < 4000 && v.walking(); ++i) v.update(.05);
    CHECK(!v.walking());
}
int main() {
    Vault v;
    CHECK(v.status() == "stuck" && v.steps() == std::vector<std::string>{"grille"} && v.trapped().size() == 22);
    CHECK(!v.door(kGrille) && v.door(kVaultDoor));
    play(v);
    CHECK(!v.finished() && !v.hasKey() && v.door(kGrille) && v.hero().x > 8);     // locked in, for real
    for (int f = 0; f < kFixes; ++f) {
        v.reset();
        v.fix(Fix(f), true);
        CHECK(v.status() == "safe" && v.report().getBool("proof") && v.steps().back() == "treasure" && v.trapped().empty());
        play(v);
        CHECK(v.finished() && v.hasKey() && !v.door(kVaultDoor));
    }
    v.reset();
    CHECK(v.status() == "stuck");
    CHECK(!v.edit(kTrap) && !v.edit({0, 4}) && !v.edit({19, 4}));
    // a wall across the corridor: nobody gets in, nobody wins; the hero stays
    CHECK(v.edit({10, 3}) && v.status() == "no-goal" && v.steps().empty());
    v.walk();
    CHECK(!v.walking());
    CHECK(v.edit({10, 3}) && v.status() == "stuck");
    // a way around the grille
    for (int x = 5; x <= 11; ++x) CHECK(v.edit({x, 5}));
    CHECK(v.status() == "safe");
    play(v);
    CHECK(v.finished());
    std::puts("softlock_demo_test: OK");
}
