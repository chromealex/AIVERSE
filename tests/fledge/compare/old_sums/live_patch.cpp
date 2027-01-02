// Build against the original GameCore and generated adapters, using the
// include directories and libraries of nemi_headless. No editor or network.
#include "engine/game/GameCore.h"
#include "engine/livepatch/LogicPatch.h"
#include "engine/livepatch/ObjectPatch.h"
#include <chrono>
#include <iostream>

using namespace nemi;
using namespace nemi::livepatch;
int main() {
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    sim->setup(Json::parse(R"({"types":{"hall":{"structure":true,"health":{"max":500},"footprint":[2,2]},"scout":{"health":{"max":40},"move":{"speed":3,"radius":0.4}}}})"),
               Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"}],"entities":[{"type":"scout","pos":[3,3],"owner":1}]})"));
    Entity e = kNullEntity;
    sim->world().each<game::Unit>([&](Entity found,game::Unit&) { e = found; });
    if (!e.valid()) return 1;
    ObjectPatchAdapter object({sim.get(),[] { return true; }});
    LogicPatchAdapter logic({sim.get(),[] { return true; },{}});
    const auto initial = sim->checksum();
    std::cout << entityAddress(e) << ' ' << initial << '\n';
    auto measure = [&](auto& owner, Kind k, std::string target, std::string payload) {
        Envelope o;
        o.kind = k;
        o.target = target;
        const std::span bytes(reinterpret_cast<const uint8_t*>(payload.data()),payload.size());
        for (int batch = 0; batch <= 5; ++batch) {
            const auto t = std::chrono::steady_clock::now();
            for (int i = 0; i < (batch ? 20 : 1); ++i) {
                auto p = owner.prepare(o,bytes);
                if (!p || p->publish()!=Mutation::Done) return false;
                if (!batch) std::cout << target << ' ' << sim->checksum() << ' ' << sim->executedCommands().size() << '\n';
                if (p->rollback()!=Mutation::Done) return false;
            }
            const auto dt = std::chrono::steady_clock::now()-t;
            if (sim->checksum()!=initial || !sim->executedCommands().empty()) return false;
            if (batch) std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(dt).count() << '\n';
        }
        return true;
    };
    if (!measure(object,Kind::Object,entityAddress(e),R"({"ops":[{"op":"set","component":"Unit","field":"hp","value":12.5}]})")) return 2;
    if (!measure(logic,Kind::Logic,"rules",R"({"set":[{"type":"scout","field":"move.speed","value":5}]})")) return 3;
}
