// Use the nemi_livepatch_object_tests dependencies instead of its main.
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include <iostream>

using namespace nemi;

int main() {
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    Json rules = Json::parse(R"({"types":{"scout":{"health":{"max":40}}},"scripts":["scripts/probe.lua"]})");
    Json sources = Json::object();
    sources.set("scripts/probe.lua",Json::string(R"(
        function before_damage(b)
            local function decoy(v) return 99 end
            local f=state.callback
            state.seen=f(3)
            local n=5
            local function answer(k) return n+k end
            game.data(b.unit).reply=answer
            return 1
        end
        function probe()
            local u=game.units()[1]
            local n=10
            local function add(k) n=n+k return n end
            state.callback=add
            game.log('dispatch')
            local f=game.data(u).reply
            state.answer=f(n)
            state.callback=nil
            game.data(u).reply=nil
            game.log(state.seen,n,state.answer)
        end
    )"));
    rules.set("$scriptSources",sources);
    sim->setup(rules,Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"}],"entities":[{"type":"scout","pos":[3,3],"owner":1}]})"));
    auto* vm=game::hostOf(*sim).scripts();
    if (!vm || !vm->hasFunction("before_damage")) return 1;
    // Reenter the original ScriptEngine through its host notification.
    // Avoid the separate generated damage solver while testing VM identity.
    Entity e=kNullEntity;
    sim->world().eachExistingConst<game::Unit>([&](Entity u,const game::Unit&){ e=u; });
    if (!e.valid()) return 4;
    vm->onLog=[&](const game::ScriptLogEntry& entry) {
        if (entry.text=="dispatch") vm->beforeDamage(*sim,e,kNullEntity,1,Real::fromInt(5),0);
    };
    vm->callAction(*sim,"probe",Json::object(),1,kNullEntity,{},"");
    for (const auto& entry:vm->log()) {
        std::cout << entry.text << '\n';
        if (entry.error) return 2;
    }
    return vm->log().size()!=2 || vm->log()[1].text!="13 13 18";
}
