#include "Liquid.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using detail::ThreadMemory;
using detail::items;
using detail::pick;
using detail::value;

#define LATTICE items(std::span(g.size)), value(g.omega), items(g.solid), items(g.cells), items(g.smoke), items(next)
template <class S> void stepLattice(const LiquidLattice<S>& g, std::span<S> next) {
    const ThreadMemory memory;
    pick<S>(nemi_fdg_lattice_step, nemi_fdg_lattice_step_float)(LATTICE);
}
template <class S> void blowLattice(const LiquidLattice<S>& g, std::span<S> next) {
    const ThreadMemory memory;
    pick<S>(nemi_fdg_lattice_blow, nemi_fdg_lattice_blow_float)(LATTICE);
}
template <class S> void restLattice(S density, BasicVec3<S> speed, std::span<S, 19> cell) {
    const ThreadMemory memory;
    pick<S>(nemi_fdg_lattice_rest, nemi_fdg_lattice_rest_float)(value(density), value(speed), items(cell));
}

namespace {
// Places and speeds are three numbers each for Fledge.
template <class V> detail::Items flat(std::span<V> list) { return {const_cast<std::remove_const_t<V>*>(list.data()), list.size() * 3, sizeof(V) / 3}; }
template <class S, class List> std::vector<BasicVec3<S>> places(const List& list) {
    std::vector<BasicVec3<S>> out(size_t(list.len) / 3);
    if (!out.empty()) std::memcpy(out.data(), list.ptr, out.size() * sizeof(out[0]));
    return out;
}
#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define SETUP(s) items(std::span(s.setup)), items(std::span(s.counts))
#define SOLID(s) items(std::span(s.dims)), items(std::span(s.at)), items(s.values)
#define STEP SETUP(s.setup), items(s.numbers), flat(s.place), flat(s.speed), items(s.material), items(s.heat), flat(s.next), items(s.rows), SOLID(s.solid), \
    items(s.shapes), flat(s.bodies), flat(s.push), items(s.pushed), items(s.pressure), items(s.ratio), items(s.pairs), items(s.slopes)
} // namespace
template <class S> bool liquidPossible(const LiquidSetup<S>& s) { const ThreadMemory memory; return CALL(liquid_possible)(SETUP(s)); }
template <class S> std::array<S, kLiquidNumbers> liquidNumbers(const LiquidSetup<S>& s, std::array<uint32_t, 3>& cells) {
    const ThreadMemory memory;
    std::array<S, kLiquidNumbers> out{};
    std::memcpy(out.data(), CALL(liquid_numbers)(SETUP(s), items(std::span(cells))).ptr, sizeof out);
    return out;
}
template <class S> std::array<S, 5> liquidZone(const LiquidSetup<S>& s) {
    const ThreadMemory memory;
    std::array<S, 5> out{};
    std::memcpy(out.data(), CALL(liquid_zone)(SETUP(s)).ptr, sizeof out);
    return out;
}
template <class S> BasicVec3<S> placeInLiquid(const LiquidSetup<S>& s, std::span<const S, kLiquidNumbers> numbers, BasicVec3<S> world) {
    const ThreadMemory memory;
    return std::bit_cast<BasicVec3<S>>(CALL(liquid_placed)(SETUP(s), items(numbers), value(world)));
}
template <class S> void keepInLiquid(std::span<const S, kLiquidNumbers> numbers, std::span<BasicVec3<S>> list) {
    const ThreadMemory memory;
    CALL(liquid_kept)(items(numbers), flat(list));
}
template <class S> std::vector<BasicVec3<S>> fillLiquid(const LiquidSetup<S>& s, BasicVec3<S> low, BasicVec3<S> high, size_t most) {
    const ThreadMemory memory;
    return places<S>(CALL(liquid_fill)(SETUP(s), value(low), value(high), int32_t(most)));
}
template <class S> std::vector<BasicVec3<S>> emitLiquid(const LiquidSetup<S>& s, BasicVec3<S> at, BasicVec3<S> speed, S radius, S& travel) {
    const ThreadMemory memory;
    return places<S>(CALL(liquid_emit)(SETUP(s), value(at), value(speed), value(radius), items(std::span(&travel, 1))));
}
template <class S> bool liquidGround(const LiquidSolid<S>& solid, BasicVec3<S> k, S& distance, BasicVec3<S>& normal) {
    const ThreadMemory memory;
    std::array<S, 4> out{};
    if (!CALL(liquid_ground)(SOLID(solid), value(k), items(std::span(out)))) return false;
    distance = out[0]; normal = {out[1], out[2], out[3]};
    return true;
}
template <class S> void predictLiquid(const LiquidStep<S>& s, std::span<std::array<int32_t, 4>> points) {
    const ThreadMemory memory;
    CALL(liquid_predict)(STEP, detail::Items{points.data(), points.size() * 4, sizeof(int32_t)});
}
template <class S> void solveLiquid(const LiquidStep<S>& s, std::span<BasicVec3<S>> bodyPush) {
    const ThreadMemory memory;
    CALL(liquid_solve)(STEP, flat(bodyPush));
}

#define BOTH(S) \
    template bool liquidPossible(const LiquidSetup<S>&); \
    template std::array<S, kLiquidNumbers> liquidNumbers(const LiquidSetup<S>&, std::array<uint32_t, 3>&); \
    template std::array<S, 5> liquidZone(const LiquidSetup<S>&); \
    template BasicVec3<S> placeInLiquid(const LiquidSetup<S>&, std::span<const S, kLiquidNumbers>, BasicVec3<S>); \
    template void keepInLiquid(std::span<const S, kLiquidNumbers>, std::span<BasicVec3<S>>); \
    template std::vector<BasicVec3<S>> fillLiquid(const LiquidSetup<S>&, BasicVec3<S>, BasicVec3<S>, size_t); \
    template std::vector<BasicVec3<S>> emitLiquid(const LiquidSetup<S>&, BasicVec3<S>, BasicVec3<S>, S, S&); \
    template bool liquidGround(const LiquidSolid<S>&, BasicVec3<S>, S&, BasicVec3<S>&); \
    template void predictLiquid(const LiquidStep<S>&, std::span<std::array<int32_t, 4>>); \
    template void solveLiquid(const LiquidStep<S>&, std::span<BasicVec3<S>>); \
    template void stepLattice(const LiquidLattice<S>&, std::span<S>); \
    template void blowLattice(const LiquidLattice<S>&, std::span<S>); \
    template void restLattice(S, BasicVec3<S>, std::span<S, 19>);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
