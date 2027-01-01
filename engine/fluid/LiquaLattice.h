#pragma once
// LIQUA D3Q19 in a closed, body-local box. One lattice interval per tick.
// The component owns post-collision populations. Pull streaming only reads the previous tick.
// The rules are in engine/fledge/liquid_lattice.fdg.
#include "engine/fledge/Liquid.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <utility>
#include <vector>

namespace nemi::fluid {

using LatticeSize = std::array<uint32_t, 3>;
inline constexpr uint32_t kLatticeMaxCells = 131072;
inline constexpr uint32_t latticeCells(LatticeSize size) {
    uint32_t n = 1;
    for (uint32_t axis : size) {
        if (!axis || axis > kLatticeMaxCells / n) return 0;
        n *= axis;
    }
    return n;
}

// Opposite velocity is in column 3. Shared verbatim with the GPU uniform block.
inline constexpr std::array<std::array<int32_t, 4>, 19> kLatticeDirections{{
    {0,0,0,0}, {1,0,0,2}, {-1,0,0,1}, {0,1,0,4}, {0,-1,0,3}, {0,0,1,6}, {0,0,-1,5},
    {1,1,0,8}, {-1,-1,0,7}, {1,-1,0,10}, {-1,1,0,9},
    {1,0,1,12}, {-1,0,-1,11}, {1,0,-1,14}, {-1,0,1,13},
    {0,1,1,16}, {0,-1,-1,15}, {0,1,-1,18}, {0,-1,1,17}
}};
template<class S> using LatticeCell = std::array<S, 19>;

template<class S> struct BasicLiquaLattice {
    LatticeSize size{};
    S omega = S::fromInt(1);              // BGK relaxation rate, (0,1] without over-relaxation
    std::vector<uint32_t> solid;          // 1 = stationary no-slip obstacle
    std::vector<LatticeCell<S>> cells;    // x fastest
    std::vector<S> smoke;                 // optional passive scalar mass per cell
};
using LiquaLattice = BasicLiquaLattice<Real>;

template<class S> inline bool latticeShapeValid(const BasicLiquaLattice<S>& grid) {
    const uint32_t n = latticeCells(grid.size);
    return n && grid.omega > S{} && grid.omega <= S::fromInt(1) &&
           grid.cells.size() == n && grid.solid.size() == n && (grid.smoke.empty() || grid.smoke.size() == n);
}

template<class S> struct LatticeMoments {
    S density{};
    BasicVec3<S> momentum{};
    BasicVec3<S> velocity() const { return density > S{} ? momentum / density : BasicVec3<S>{}; }
};

template<class S> inline BasicVec3<S> latticeDirection(uint32_t q) {
    const auto& c = kLatticeDirections[q];
    return {S::fromInt(c[0]), S::fromInt(c[1]), S::fromInt(c[2])};
}

template<class S> inline LatticeMoments<S> latticeMoments(const LatticeCell<S>& f) {
    LatticeMoments<S> m;
    for (uint32_t q = 0; q < 19; ++q) {
        m.density += f[q];
        m.momentum += latticeDirection<S>(q) * f[q];
    }
    return m;
}

namespace lattice_detail {
// A cell of this density that moves at u, in equilibrium.
template<class S> inline LatticeCell<S> rest(S density, BasicVec3<S> u = {}) {
    LatticeCell<S> cell{};
    fledge::restLattice<S>(density, u, cell);
    return cell;
}
template<class S> inline fledge::LiquidLattice<S> view(const BasicLiquaLattice<S>& g) {
    return {g.size, g.omega, g.solid, {g.cells.data()->data(), g.cells.size() * 19}, g.smoke};
}
} // namespace lattice_detail

// Lattice units. Normalized density near 1 and speed <= 0.1 cell/tick.
template<class S> inline bool latticeSeed(BasicLiquaLattice<S>& g, uint32_t i, S density, BasicVec3<S> u = {}) {
    const S vmax = S::fromRatio(1, 10);
    auto bounded = [vmax](S v) { return v >= -vmax && v <= vmax; };
    if (!latticeShapeValid(g) || i >= g.cells.size() || g.solid[i] ||
        !(density >= S::fromRatio(1, 2) && density <= S::fromRatio(3, 2)) ||
        !bounded(u.x) || !bounded(u.y) || !bounded(u.z) || u.dot(u) > vmax * vmax) return false;
    g.cells[i] = lattice_detail::rest(density, u);
    return true;
}

template<class S> inline bool latticeInit(BasicLiquaLattice<S>& grid, LatticeSize size,
                                        S omega = S::fromInt(1)) {
    const uint32_t n = latticeCells(size);
    if (!n || !(omega > S{} && omega <= S::fromInt(1))) return false;
    const auto rest = lattice_detail::rest(S::fromInt(1));
    grid = {size, omega, std::vector<uint32_t>(n), std::vector<LatticeCell<S>>(n, rest), {}};
    return true;
}

// Passive smoke does not feed back into density or momentum. Flux is computed
// from the pre-step flow. Each source sends at most 3/8 by advection and
// 6/32 by diffusion. Opposite cell updates reuse the same directed flux.
template<class S> inline bool latticeSeedSmoke(BasicLiquaLattice<S>& g, uint32_t i, S mass) {
    if (!latticeShapeValid(g) || i >= g.cells.size() || g.solid[i] ||
        !(mass >= S{} && mass <= S::fromInt(1))) return false;
    if (g.smoke.empty()) g.smoke.resize(g.cells.size());
    g.smoke[i] = mass;
    return true;
}

namespace lattice_detail {
template<class S> inline void latticeSmokeTransport(BasicLiquaLattice<S>& g, std::vector<S>& next) {
    if (g.smoke.empty()) return;
    next.resize(g.cells.size());
    fledge::blowLattice<S>(view(g), next);
    g.smoke.swap(next);
}

} // namespace lattice_detail

template<class S> inline bool latticeStep(BasicLiquaLattice<S>& g, std::vector<LatticeCell<S>>& scratch,
                                          std::vector<S>* smokeScratch = nullptr) {
    if (&scratch == &g.cells || smokeScratch == &g.smoke || !latticeShapeValid(g)) return false;
    std::vector<S> local;
    lattice_detail::latticeSmokeTransport(g,smokeScratch ? *smokeScratch : local);
    scratch.resize(g.cells.size());
    fledge::stepLattice<S>(lattice_detail::view(g), {scratch.data()->data(), scratch.size() * 19});
    g.cells.swap(scratch);
    return true;
}

} // namespace nemi::fluid
