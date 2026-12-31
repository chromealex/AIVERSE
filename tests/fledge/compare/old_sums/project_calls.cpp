// Link in place of the nemi_livepatch_object_tests main. Exercise the
// actual Lua callbacks and game.after queue in ScriptEngine.cpp.
#include "engine/game/GameCore.h"
#include "engine/game/GameState.h"
#include "engine/game/Script.h"
#include <chrono>
#include <iostream>

using namespace nemi;

int main() {
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    Json rules = Json::parse(R"({"types":{"scout":{"health":{"max":40}}},"scripts":["scripts/probe.lua"]})");
    Json sources = Json::object();
    sources.set("scripts/probe.lua",Json::string(R"(
        function gate(c)
            return c.trigger==nil and c.player==1 and c.unit==nil and c.args==false and
                c.tick==3 and c.x==fx(0) and c.z==fx(0)
        end
        function probe(c)
            if c.trigger~='' or c.args[1]~=fx(1,2) then error('action') end
            game.log('action',game.tick())
            local arg={value=7}
            game.after(0,'first\0tail',arg)
            arg.value=8
            game.after(-1,'second')
            game.after(fx(1,10),'third',false)
        end
        function impact(c)
            if c.trigger or c.tick or c.player or c.caster or c.target or c.unit or
               c.owner~=1 or c.scale~=fx(1) or c.source_type~='scout' or #c.targets~=0 or c.args~='tag' then
                error('effect')
            end
            game.log('effect',game.tick())
        end
        function first(v) game.log('first',game.tick(),v.value) end
        function second(v) game.log('second',game.tick(),v) end
        function third(v) game.log('third',game.tick(),v) end
    )"));
    rules.set("$scriptSources",sources);
    sim->setup(rules,Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"}],"entities":[{"type":"scout","pos":[3,3],"owner":1}]})"));
    auto* vm = game::hostOf(*sim).scripts();
    if (!vm || !vm->hasFunction("probe")) return 1;
    for (int i=0; i<3; ++i) sim->step();
    const auto flag=Json::parse("false");
    for (int batch=0;batch<5;++batch) {
        const auto start=std::chrono::steady_clock::now();
        for (int i=0;i<1000;++i)
            if (!vm->callCondition(*sim,"gate",flag,1,kNullEntity,{})) return 2;
        std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count() << '\n';
    }
    vm->callAction(*sim,"probe",Json::parse("[0.5]"),1,kNullEntity,{},"");
    game::EffectCtx ctx;
    ctx.owner=1;
    ctx.sourceType=0;
    const auto tag=Json::string("tag");
    vm->queueEffect("impact",&tag,ctx,{kNullEntity});
    for (int i=0; i<3; ++i) sim->step();
    for (const auto& entry:vm->log()) {
        std::cout << entry.text << '\n';
        if (entry.error) return 3;
    }
    return vm->log().size()!=5;
}
