// Use nemi_livepatch_object_tests compile and link options with this
// file in place of its test main. Run the real ScriptEngine callbacks.
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include <chrono>
#include <iostream>

using namespace nemi;

int main() {
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    Json rules = Json::parse(R"({"types":{"scout":{"health":{"max":40}}},"scripts":["scripts/probe.lua"]})");
    Json sources = Json::object();
    sources.set("scripts/probe.lua",Json::string(R"(
        function probe()
            print('a\0b',true,false,nil,fx(-1,3),{},print)
            game.log('a\0b',true,false,nil,fx(-1,3),{},print)
            print()
            game.log()
            print('[lua:demo] line\n')
            game.log('last',game.tick())
        end
    )"));
    rules.set("$scriptSources",sources);
    sim->setup(rules,Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"}],"entities":[{"type":"scout","pos":[3,3],"owner":1}]})"));
    auto* vm = game::hostOf(*sim).scripts();
    if (!vm || !vm->hasFunction("probe")) return 1;
    for (int i=0; i<3; ++i) sim->step();
    const auto sum = sim->checksum();
    size_t count = 0;
    uint64_t hash = 14695981039346656037ull;
    vm->onLog = [&](const game::ScriptLogEntry& e) {
        if (e.error || e.tick!=3) std::abort();
        for (unsigned char c : e.text) hash = (hash^c)*1099511628211ull;
        hash = (hash^255)*1099511628211ull;
        ++count;
    };
    auto write = [&] { vm->allowNamed(*sim,"probe",1,""); };
    write();
    std::cout << vm->log().size() << ' ' << hash << '\n';
    for (int batch=0; batch<5; ++batch) {
        const auto start = std::chrono::steady_clock::now();
        for (int i=0; i<100; ++i) write();
        std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count() << '\n';
    }
    std::cout << count << ' ' << vm->log().size() << ' ' << hash << '\n';
    return sum!=sim->checksum() || count!=3006 || vm->log().size()!=501;
}
