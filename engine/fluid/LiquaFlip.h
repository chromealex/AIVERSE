#pragma once
// Closed-box FLIP using the LIQUA particle store. Grid values are derived scratch,
// in kernel units. Cell i owns its three high faces. Exterior normal velocity is zero.
#include "Liqua.h"
#include <algorithm>

namespace nemi::fluid {

struct FlipGrid {
    std::array<uint32_t,3> size{}, stride{};
    uint32_t count = 0;
    uint32_t coord(uint32_t i, uint32_t a) const { return i / stride[a] % size[a]; }
};

// The step is Fledge code (engine/fledge/liquid_flip.fdg); this is its memory.
template<class S> struct FlipWork {
    FlipGrid grid;
    std::vector<std::array<S,3>> faces;     // speeds after the transfer, before gravity and pressure
    std::vector<uint32_t> wet;
    std::vector<S> pressure;                // times dt / (density * cell size)
    std::vector<BasicVec3<S>> rollbackX, rollbackV;
    std::vector<typename BasicLiquaSolver<S>::Affine> rollbackAffine;
};

template<class S> inline std::array<S,3> flipAxes(BasicVec3<S> v) { return {v.x,v.y,v.z}; }

template<class S> inline bool flipWater(const BasicLiquaMaterial<S>& m) {
    BasicLiquaParams<S> p;
    p.materials[0] = m;
    return fledge::flipWater(liquaSetup(p), 0);
}

template<class S> inline bool flipGrid(const BasicLiquaSolver<S>& solver, FlipGrid& grid) {
    if (!solver.configured() || solver.params().open || !solver.bodies().empty() ||
        !solver.sdf().values.empty() || solver.size() > 32768 ||
        solver.velocities().size() != solver.size() || solver.materials().size() != solver.size()) return false;
    if (solver.apic() && solver.affine().size() != solver.size()) return false;
    grid.size = fledge::flipCells(liquaSetup(solver.params()), solver.constants().numbers(), std::span(solver.positions()), std::span(solver.materials()));
    grid.stride = {1, grid.size[0], grid.size[0]*grid.size[1]};
    grid.count = grid.stride[2]*grid.size[2];
    return grid.count != 0;
}

template<class S> inline bool flipStep(BasicLiquaSolver<S>& solver, FlipWork<S>& w, uint32_t iterations = 24) {
    if (!iterations || iterations > 64 || !flipGrid(solver,w.grid)) return false;
    w.faces.resize(w.grid.count);
    w.wet.resize(w.grid.count);
    w.pressure.resize(w.grid.count);
    const auto& c = solver.constants();
    std::span<typename BasicLiquaSolver<S>::Affine> twist;
    if (solver.apic() && solver.size()) twist = {&solver.affineAt(0), solver.size()};
    return fledge::stepFlip<S>({w.grid.size, std::span(solver.mutablePositions()), std::span(solver.mutableVelocities()), twist,
                                c.gravityDt, c.lo, c.hi, solver.params().dt, w.faces, w.wet, w.pressure}, iterations);
}

// Host opt-in via install(sim,...). Restore pre-batch positions and velocities on
// refusal. The existing stepVolumes hook then drops appended particles and rewinds emitters.
inline auto flipSubstep(FlipWork<Real>& work) {
    return [&work](auto, LiquaSolver& s, uint32_t n, const auto& before) {
        FlipGrid g;
        if (!flipGrid(s,g)) return false;
        auto& x = work.rollbackX;
        auto& v = work.rollbackV;
        x = s.positions();
        v = s.velocities();
        work.rollbackAffine = s.affine();
        for (uint32_t k=0; k<n; ++k) {
            before(k);
            if (flipStep(s,work)) continue;
            for (size_t j=0; j<work.rollbackAffine.size(); ++j) s.affineAt(j) = work.rollbackAffine[j];
            std::copy(x.begin(),x.end(),s.mutablePositions().begin());
            std::copy(v.begin(),v.end(),s.mutableVelocities().begin());
            return false;
        }
        return true;
    };
}

} // namespace nemi::fluid
