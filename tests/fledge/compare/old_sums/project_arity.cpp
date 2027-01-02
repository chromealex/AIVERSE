// Build with the flags and libraries of nemi_livepatch_object_tests.
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include <iostream>

using namespace nemi;

int main() {
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    Json rules = Json::parse(R"({"types":{"scout":{"health":{"max":40}}},"scripts":["scripts/arity.lua"]})");
    Json sources = Json::object();
    sources.set("scripts/arity.lua",Json::string(R"(
        on('start',function(x,y) print('start',x,y) end)
        on('tick',function(t,unused) print('tick',t,unused) end)
        on('tick',function(t,t) print('last',t) end)
        every(fx(1,20),function(t,x,y) print('every',t,x,y) end)
    )"));
    sources.set("scripts/std/triggers.lua",Json::string(R"(
        function std.triggers(t,x) print('std',t,x) error('bad') end
        std.period.triggers=1
    )"));
    rules.set("$scriptSources",sources);
    sim->setup(rules,Json::parse(R"({"triggers":[{"id":"once","event":{"type":"time","seconds":3},"actions":[{"type":"addVariable","name":"n","value":1}]}],"size":[12,12],"players":[{"name":"Ann"},{"name":"Bo"}],"entities":[{"type":"scout","pos":[3,3],"owner":1},{"type":"scout","pos":[9,9],"owner":2}]})"));
    auto* vm = game::hostOf(*sim).scripts();
    if (!vm || vm->errorCount()) return 1;
    for (int i=0; i<3; ++i) sim->step();
    for (const auto& entry : vm->log()) std::cout << entry.tick << ' ' << entry.text << '\n';
    return vm->errorCount()!=1 || vm->log().size()!=13;
}
