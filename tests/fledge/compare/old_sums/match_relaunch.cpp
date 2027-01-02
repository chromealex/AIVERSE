// Use the compile and link options of nemi_livepatch_relaunch_tests,
// replacing the test main and both Pulse fixtures with this file.
#include "engine/game/GameCore.h"
#include "engine/livepatch/Relaunch.h"
#include <chrono>
#include <iostream>

using namespace nemi;
using namespace nemi::livepatch;
int main() {
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    sim->setup(Json::parse(R"({"types":{"hall":{"structure":true,"health":{"max":500},"footprint":[2,2]},"scout":{"health":{"max":40},"move":{"speed":3,"radius":0.4}}}})"),
               Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"}],"entities":[{"type":"scout","pos":[3,3],"owner":1}]})"));
    for (int i=0; i<5; ++i) sim->step();
    const auto original = sim->checksum();
    const std::vector<ParityProbe> probes{
        {"clock",[](Simulation& s) { return std::optional<int64_t>(s.tick()); }},
        {"gone",[](Simulation&) { return std::optional<int64_t>{}; }}
    };
    const auto preview = previewReload("rules",R"({"set":[{"type":"scout","field":"move.speed","value":5}]})");
    const auto t = recordParityTrace(*sim,12,probes,preview);
    if (!t || sim->checksum()!=original || sim->tick()!=5 || !sim->executedCommands().empty()) return 1;
    const RelaunchBundle b{std::string(32,'c'),std::string(40,'a'),std::string(64,'b'),5,original,sim->stateChecksum(),sim->serialize(),t};
    const auto bytes = encodeRelaunch(b);
    if (!bytes) return 2;
    uint64_t hash = 14695981039346656037ull;
    for (unsigned char c : *bytes) hash = (hash^c)*1099511628211ull;
    std::cout << original << ' ' << t->state.front() << ' ' << t->state.back() << ' ' << bytes->size() << ' ' << hash << '\n';
    std::cout << relaunchParity(*sim,b,probes).dump(0) << '\n';
    for (int batch=0; batch<5; ++batch) {
        const auto start = std::chrono::steady_clock::now();
        for (int n=0; n<10; ++n) {
            if (!recordParityTrace(*sim,12,probes,preview)) return 3;
        }
        std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count() << '\n';
    }
    return sim->checksum()!=original;
}
