// Build with the flags and libraries of nemi_livepatch_object_tests.
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include <iostream>

using namespace nemi;

int main() {
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    Json rules = Json::parse(R"({"types":{"scout":{"health":{"max":40}}},"scripts":["scripts/orders.lua"],
        "commandBudget":1000,"commands":{"burn":{},"tap":{}}})");
    Json sources = Json::object();
    sources.set("scripts/orders.lua",Json::string(R"(
        function on_command(player,id,args)
            if id=='burn' then
                local n=0
                for i=1,10000 do n=n+i end
            end
            print(player)
            return true
        end
        on('tick',function(t) print('tick',t) end)
    )"));
    rules.set("$scriptSources",sources);
    sim->setup(rules,Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"},{"name":"Bo"}],"entities":[{"type":"scout","pos":[3,3],"owner":1},{"type":"scout","pos":[9,9],"owner":2}]})"));
    auto* vm = game::hostOf(*sim).scripts();
    if (!vm || vm->commands().size()!=2 || vm->errorCount()!=0) return 1;
    auto give = [&](int player,int id) {
        Command c;
        c.player = player;
        c.type = game::kCmdScript;
        c.param = id;
        vm->runCommand(*sim,c);
    };
    give(1,0);
    give(1,1);
    give(2,1);
    sim->step();
    give(1,1);
    for (const auto& entry : vm->log()) std::cout << entry.tick << ' ' << entry.text << '\n';
    return vm->errorCount()!=1 || vm->log().size()!=4;
}
