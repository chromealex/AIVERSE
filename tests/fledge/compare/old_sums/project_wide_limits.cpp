// Build with the flags and libraries of nemi_livepatch_object_tests.
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include <iostream>

using namespace nemi;

static bool check(const std::string& limit, const std::string& period, int errors) {
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    Json rules = Json::parse(R"({"types":{"scout":{"health":{"max":40}}},"scripts":["scripts/wide.lua"],"commands":{"tap":{}}})");
    for (auto key : {"commandBudget", "scriptBudget"}) rules.set(key, Json::parse(limit));
    Json sources = Json::object();
    sources.set("scripts/wide.lua", Json::string(R"(
function on_command()
    local n=0 for i=1,20000 do n=n+i end print('command')
end
on('start',function()
    local n=0 for i=1,20000 do n=n+i end print('start')
end)
on('chat',function(e) error('bad chat') end)
)"));
    sources.set("scripts/std/triggers.lua", Json::string("function std.triggers(t) print('std') end std.period.triggers="+period));
    rules.set("$scriptSources", sources);
    sim->setup(rules,Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"},{"name":"Bo"}],"entities":[{"type":"scout","pos":[3,3],"owner":1},{"type":"scout","pos":[9,9],"owner":2}]})"));
    auto* vm = game::hostOf(*sim).scripts();
    if (!vm || vm->commands().size()!=1 || vm->errorCount()!=0) return false;
    Command c;
    c.player = 1;
    c.type = game::kCmdScript;
    c.param = 0;
    vm->runCommand(*sim,c);
    vm->callStd(*sim,game::StdFn::Triggers);
    SimEvent event;
    event.type = game::kEvChat;
    event.player = 1;
    sim->emit(event);
    vm->tick(*sim);
    for (const auto& entry : vm->log()) std::cout << entry.text << '\n';
    return vm->errorCount()==errors;
}

int main() {
    return !check("4294967297","4294967297",1) || !check("-4293967296","-1",2);
}
