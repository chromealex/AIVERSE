// Compiles against Prompts.cpp and the simulation core. No Lua VM required.
#include "engine/game/Prompts.h"
#include "engine/game/GameState.h"
#include "engine/sim/Simulation.h"
#include "tests/AlwaysCheck.h"
#include <iostream>

namespace {
using namespace nemi;
using namespace nemi::game;

struct PromptFixture final {
    std::string name() const { return "prompt"; }
    void setup(Simulation& s, const Json& rules, const Json&) {
        s.world().setResource<SideRoster>(SideRoster{{kNullEntity, s.playerEntity(1), s.playerEntity(2)}});
        setupPrompts(s, rules);
        s.setCommandAccess(promptCommandAccess());
    }
    void applyCommand(Simulation& s, const Command& cmd) {
        // Decisions run in tests/fledge/modules/prompt_ecs_test.fdg. Exercise
        // the surviving native seat and resource writes under the ECS audit.
        NEMI_TEST_CHECK(showPrompt(s, cmd.player, {"next", "", {}, {"ok"}}));
    }
    void hashState(Simulation& s, Hasher& h) { hashPrompts(s, h); }
    bool serializeState(Simulation& s, Archive& a) { ioPrompts(s, a); return a.ok(); }
    int result(Simulation&) { return 0; }
};

void exercise(bool cow) {
    Simulation s({7,20,0,true}, std::make_unique<PromptFixture>());
    s.setup(Json::parse(R"({"prompts":true})"), Json::parse(R"({"players":[{},{}]})"));
    s.world().enableCowSnapshots(cow);
    s.setAccessAudit(true);
    s.setAccessDiscovery(true);
    auto send = [&] {
        Command c;
        c.player = 1;
        c.type = kCmdPrompt;
        c.param = 1;
        s.submit(c);
        s.step();
        NEMI_TEST_CHECK(s.accessViolations().empty());
    };
    NEMI_TEST_CHECK(showPrompt(s, 1, {"first", "", {}, {"a", "b"}}));
    SimSnapshot snap;
    s.saveState(snap);
    const auto bytes = s.serialize();
    NEMI_TEST_CHECK(!bytes.empty());
    send();
    const auto expected = s.checksum();
    NEMI_TEST_CHECK(promptOf(s, 1)->id == "next");
    s.loadState(snap);
    NEMI_TEST_CHECK(promptOf(s, 1)->id == "first");
    send();
    NEMI_TEST_CHECK(s.checksum() == expected);
    NEMI_TEST_CHECK(s.deserialize(bytes));
    send();
    NEMI_TEST_CHECK(s.checksum() == expected);
    const auto& d = s.discoveredAccess().at("commands");
    NEMI_TEST_CHECK(d.declared && !d.structural && d.writes.size()==1 && d.resourceWrites.size()==1);
    NEMI_TEST_CHECK(d.writes.front()==accessId<SidePrompt>() && d.resourceWrites.front()==accessId<PromptStore>());
    NEMI_TEST_CHECK(d.resourceReads.size()==2);
    for (auto id : d.resourceReads) NEMI_TEST_CHECK(SystemAccess::contains(s.commandAccess()->resourceReads, id));
}
}
int main() {
    exercise(false);
    exercise(true);
    std::cout << "PASS prompt access audit, deep/COW rewind and save restore\n";
}
