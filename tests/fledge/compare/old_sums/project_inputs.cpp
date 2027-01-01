// Use the nemi_livepatch_object_tests dependencies in place of its main.
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include <chrono>
#include <iostream>

using namespace nemi;

int main() {
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    Json rules = Json::parse(R"({
        "types":{"scout":{"health":{"max":40},"move":{"speed":4},"abilities":[{"id":"dash","target":"point"}]}},
        "commands":{"custom":{"fn":"special","args":[{"name":"n"},{"name":"mode","type":"enum","values":["a","b"]},
        {"name":"go","type":"bool"},{"name":"at","type":"point"},{"name":"who","type":"unit"}]},"plain":{}},
        "scripts":["scripts/probe.lua"]})");
    Json sources = Json::object();
    sources.set("scripts/probe.lua",Json::string(R"(
        function before_damage(b)
            if b.unit and not b.source and b.player==1 and b.amount==fx(3) and not b.damage_type then return 7 end
            return 0
        end
        function before_command(p,c)
            return p==1 and c.type=='move' and #c.units==2 and c.units[1]==c.target and
                c.units[2]==c.target and c.queue and c.param==-4 and c.x==fx(1,2) and c.z==fx(2)
        end
        function can_build(p,t,x,z,u) return p==1 and t=='scout' and x==fx(1,2) and z==fx(2) and u==nil end
        function can_train(p,t,u) return p==1 and t=='scout' and u==game.units()[1] end
        function can_cast(u,a,v,x,z) return u==game.units()[1] and a=='dash' and not v and x==fx(1,2) and z==fx(2) end
        function allow(p,s) return p==1 and s=='a\0b' end
        function special(p,id,a)
            assert(p==1 and id=='custom' and a.n==-8 and a.mode=='b' and a.go and a.at.x==fx(1,2) and a.at.z==fx(2))
            assert(#a.units==1 and a.units[1]==a.who)
            game.log(id)
        end
        function on_command(p,id,a)
            assert(p==1 and id=='plain' and #a.units==1 and a.units[1]==game.units()[1])
            game.log(id)
        end
    )"));
    rules.set("$scriptSources",sources);
    sim->setup(rules,Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"}],"entities":[{"type":"scout","pos":[3,3],"owner":1}]})"));
    auto* vm=game::hostOf(*sim).scripts();
    Entity e=kNullEntity;
    sim->world().eachExistingConst<game::Unit>([&](Entity u,const game::Unit&){ e=u; });
    if (!vm || !e.valid() || !vm->hasFunction("special")) return 1;
    Command c;
    c.player=1;
    c.type=game::kCmdMove;
    c.units={e,e};
    c.target=e;
    c.point.x=Real::fromRatio(1,2);
    c.point.z=Real::fromInt(2);
    c.flags=kCmdQueue;
    c.param=-4;
    if (vm->beforeDamage(*sim,e,kNullEntity,1,Real::fromInt(3),65535)!=Real::fromInt(7)) return 2;
    if (!vm->allowBuild(*sim,1,0,c.point,kNullEntity) || !vm->allowTrain(*sim,1,0,e)) return 3;
    if (!vm->allowCast(*sim,e,0,kNullEntity,c.point) || !vm->allowNamed(*sim,"allow",1,std::string("a\0b",3))) return 4;
    for (int batch=0;batch<5;++batch) {
        const auto start=std::chrono::steady_clock::now();
        for (int i=0;i<1000;++i) if (!vm->allowCommand(*sim,c)) return 5;
        std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count() << '\n';
    }
    c.type=game::kCmdScript;
    c.param=vm->findCommand("custom");
    c.args={-8,1,1,32768,131072,int64_t(e.packed())};
    vm->runCommand(*sim,c);
    c.param=vm->findCommand("plain");
    c.args.clear();
    vm->runCommand(*sim,c);
    for (const auto& entry:vm->log()) {
        std::cout << entry.text << '\n';
        if (entry.error) return 6;
    }
    return vm->log().size()!=2 || vm->log()[0].text!="custom" || vm->log()[1].text!="plain";
}
