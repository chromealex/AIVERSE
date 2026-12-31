// Build with the flags and libraries of nemi_livepatch_object_tests.
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include <iostream>

using namespace nemi;

struct Passive {
    static void setup(game::GameCore&, Simulation&, game::NativeState&, const Json&) {}
};

int main() {
    std::vector<game::NativeDefinition> defs{{"income", 1, game::NativeModule::bind<Passive>}};
    Simulation sim(SimConfig{7,20,2,true}, std::make_unique<game::GameCore>(std::move(defs)));
    auto rules = Json::parse(R"({
        "types":{"oak":{"hp":40}},
        "nativeModules":[{"id":"income"}],
        "commands":{"passive":{"native":"income","fn":"income","cooldown":1},
                    "scripted":{"fn":"income","cooldown":1},"missing":{"fn":"selection_range"}},
        "scripts":["scripts/probe.lua"]})");
    auto src = Json::object();
    src.set("scripts/probe.lua",Json::string("function income(player,id,args) game.log(id) end"));
    rules.set("$scriptSources",src);
    sim.setup(rules,Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"},{"name":"Bo"}]})"));
    auto* vm = game::hostOf(sim).scripts();
    if (!vm || vm->errorCount()) return 1;
    Command cmd{};
    cmd.player=1;
    for (auto id : {"passive","scripted","missing","missing"}) {
        cmd.param=vm->findCommand(id);
        if (cmd.param<0) return 1;
        vm->runCommand(sim,cmd);
        const bool cooling = vm->commandCooldown(sim,1,cmd.param)>Real{};
        if (cooling != (std::string(id)=="scripted")) return 1;
        std::cout << id << " cooldown=" << cooling << '\n';
    }
    for (const auto& entry : vm->log()) std::cout << entry.text << '\n';
    return vm->errorCount()!=1 || vm->log().size()!=2 || vm->log()[0].text!="scripted" ||
        vm->log()[1].text!="script command 'missing': no function selection_range";
}
