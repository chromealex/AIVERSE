#pragma once
#include "LiquaLattice.h"
#include "engine/sim/Simulation.h"
#include <functional>

namespace aiverse::fluid {

// Shape bounds are checked before allocating any populations. No scratch storage in saves.
inline void io(Archive& ar, LiquaLattice& grid) {
    ar(grid.size[0], grid.size[1], grid.size[2], grid.omega);
    const uint32_t n = latticeCells(grid.size);
    if (!ar.ok() || !n || !(grid.omega > Real{} && grid.omega <= Real::fromInt(1)) ||
        (ar.writing() ? !latticeShapeValid(grid) : ar.remaining() < size_t(n) * (4 + 19 * 8))) {
        ar.fail();
        return;
    }
    if (!ar.writing()) {
        grid.cells.resize(n);
        grid.solid.resize(n);
    }
    for (uint32_t i = 0; i < n; ++i) {
        ar(grid.solid[i]);
        if (grid.solid[i] > 1) { ar.fail(); return; }
        for (auto& f : grid.cells[i]) {
            ar(f);
            if (!(f >= Real{} && f <= Real::fromInt(kLatticeMaxCells * 2))) { ar.fail(); return; }
        }
    }
}

// The optional twin returns true only after writing every destination cell.
// On refusal the CPU uses the same immutable input; scratch is shared across entities.
using LatticeRunner = std::function<bool(const LiquaLattice&, std::vector<LatticeCell<Real>>&)>;
inline void installLattice(Simulation& sim, LatticeRunner runner = {}) {
    sim.registerPersistentComponent<LiquaLattice>("liqua.lattice", 1);
    sim.addSystem(SystemAccess::named("liqua.lattice").write<LiquaLattice>().stage("simulation.fluid"),
        [runner = std::move(runner), scratch = std::vector<LatticeCell<Real>>{}](Simulation& s) mutable {
            s.world().each<LiquaLattice>([&](Entity, LiquaLattice& g) {
                if (!latticeShapeValid(g)) return;
                if (runner && runner(g, scratch) && scratch.size() == g.cells.size()) g.cells.swap(scratch);
                else latticeStep(g, scratch);
            });
        });
}

} // namespace aiverse::fluid
