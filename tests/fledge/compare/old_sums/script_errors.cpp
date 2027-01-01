// Build with the flags and libraries of nemi_livepatch_object_tests.
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include "engine/game/Native.h"
#include <iostream>

using namespace nemi;

struct Refusal {
    static void setup(game::GameCore&, Simulation&, game::NativeState&, const Json&) {}
};
const game::NativeRegistrar registrar({{"none", 1u, &game::NativeModule::bind<Refusal>}});

int main() {
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    Json rules = Json::parse(R"({"types":{"scout":{"health":{"max":40}}},"scripts":["scripts/errors.lua"],
        "nativeModules":[{"id":"none"}],"commands":{"fail":{},"miss":{"fn":"absent"},"other":{"fn":"gone"},"typed":{"native":"none"}}})");
    Json sources = Json::object();
    sources.set("scripts/errors.lua",Json::string(R"(
        function on_command() error('retry') end
        function broken() error('disabled') end
        function fill() print('line') end
    )"));
    rules.set("$scriptSources",sources);
    sim->setup(rules,Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"}],"entities":[{"type":"scout","pos":[3,3],"owner":1}]})"));
    auto* vm = game::hostOf(*sim).scripts();
    if (!vm || vm->errorCount()!=0 || vm->commands().size()!=4) return 1;
    auto snap = std::make_unique<SimSnapshot>();
    sim->saveState(*snap);
    const auto sum = sim->checksum();
    int heard = 0;
    vm->onLog = [&](const game::ScriptLogEntry& e) {
        if (e.error && ++heard!=vm->errorCount()) std::abort();
    };
    auto give = [&](int id) {
        Command c;
        c.player = 1;
        c.type = game::kCmdScript;
        c.param = id;
        vm->runCommand(*sim,c);
    };
    give(3);
    give(0);
    give(0);
    if (heard!=2 || vm->log()[0].text!=vm->log()[1].text) return 2;
    give(1);
    give(2);
    vm->allowNamed(*sim,"broken",1,"");
    vm->allowNamed(*sim,"broken",1,"");
    if (heard!=4) return 3;
    for (int i=0; i<501; ++i) vm->allowNamed(*sim,"fill",1,"");
    if (vm->log().size()!=501 || vm->log().front().error) return 4;
    sim->loadState(*snap);
    if (sim->checksum()!=sum || vm->errorCount()!=4) return 5;
    give(2);
    vm->allowNamed(*sim,"broken",1,"");
    std::cout << heard << ' ' << vm->errorCount() << ' ' << vm->log().size() << '\n';
    return heard!=5 || vm->errorCount()!=5;
}
