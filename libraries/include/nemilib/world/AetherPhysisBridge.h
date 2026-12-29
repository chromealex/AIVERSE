// Optional PHYSIS fire -> AETHER oxygen/smoke integration.
// PHYSIS owns climate, wind, flames and fuel. AETHER only owns gas species.
#pragma once
#include "AetherEcs.h"
#include "engine/world/ProcessReactions.h" // the rules, in Fledge
#include <string>
#include <utility>

namespace nemi::aether {
inline void io(Archive& a,FireCoupling& c){
    a(c.oxygenConsumedAtFullFire,c.smokeProducedAtFullFire,
      c.processedClimateTick,c.enabled);
    if(!a.writing() && (c.oxygenConsumedAtFullFire<0||
       c.smokeProducedAtFullFire<0||
       c.oxygenConsumedAtFullFire>kMaxDuctRate||
       c.smokeProducedAtFullFire>kMaxDuctRate))a.fail();
}
inline void registerPhysisFirePersistence(Simulation& sim){
    sim.registerPersistentComponent<FireCoupling>("aether.fire_coupling",1);
}
inline void addPhysisFireSystem(Simulation& sim,
                                std::string name="aether.physis_fire"){
    // Opt-in: caller registers persistence during setup exactly once.
    registerPhysisFirePersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<physis::HazardCell>()
        .write<GasCell, FireCoupling>()
        .readResource<physis::State>().stage("aether.fire"), [](Simulation& s){
        (void)applyPhysisFire(s.world());
    });
}
} // namespace nemi::aether
