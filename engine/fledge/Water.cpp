#include "Water.h"
#include "Call.h"
#include <algorithm>
#include <bit>
#include <exception>

namespace nemi::fledge {
using detail::Items;
using detail::SmallMemory;
using detail::items;
using detail::pick;
using detail::value;

#define PICK(name) pick<S>(nemi_fdg_water_##name, nemi_fdg_water_##name##_float)
#define CALL(name) const SmallMemory memory; return PICK(name)
#define CALL_S(name, ...) const SmallMemory memory; return std::bit_cast<S>(PICK(name)(__VA_ARGS__))
#define RULE(type) template <class S> type WaterRules<S>

namespace {
template <class S> Items three(const BasicVec3<S>& v) { return {const_cast<S*>(&v.x), 3, sizeof(S)}; }
} // namespace

RULE(bool)::goodShape(Numbers nodes, bool river) { CALL(good_shape)(items(nodes), river); }
RULE(bool)::goodCurrent(Numbers nodes, Numbers currents, S fade) { CALL(good_current)(items(nodes), items(currents), value(fade)); }
RULE(bool)::goodEddies(Numbers eddies) { CALL(good_eddies)(items(eddies)); }
RULE(bool)::goodSlope(std::span<const S, 6> grade) { CALL(good_slope)(items(grade)); }
RULE(bool)::covers(Numbers nodes, bool river, S x, S z) { CALL(covers)(items(nodes), river, value(x), value(z)); }
RULE(bool)::bank(Numbers nodes, bool river, S x, S z, S& out) { CALL(bank)(items(nodes), river, value(x), value(z), Items{&out, 1, sizeof(S)}); }
RULE(S)::boxBank(S x, S z, S halfX, S halfZ) { CALL_S(box_bank, value(x), value(z), value(halfX), value(halfZ)); }
RULE(void)::current(Vector& flow, Numbers nodes, Numbers currents, S fade, S x, S z) {
    CALL(current)(three(flow), items(nodes), items(currents), value(fade), value(x), value(z));
}
RULE(void)::swirl(Vector& flow, Numbers eddies, S x, S z) { CALL(swirl)(three(flow), items(eddies), value(x), value(z)); }
RULE(void)::flowAt(Vector& flow, Numbers nodes, Numbers currents, S fade, Numbers eddies, S x, S z) {
    CALL(flow)(three(flow), items(nodes), items(currents), value(fade), items(eddies), value(x), value(z));
}
RULE(void)::slope(std::span<const S, 6> grade, Numbers nodes, bool river, bool flows, S x, S z, std::span<S, 2> level, Vector& flow) {
    CALL(slope)(items(grade), items(nodes), river, flows, value(x), value(z), items(level), three(flow));
}
RULE(void)::deflect(Vector& flow, std::span<const S, 3> at, uint32_t passes, uint32_t turns, uint64_t name, S x, S z) {
    CALL(deflect)(three(flow), items(at), int32_t(passes), int32_t(turns), name, value(x), value(z));
}
RULE(S)::mouth(S dx, S dz, S radius, S blend) { CALL_S(mouth, value(dx), value(dz), value(radius), value(blend)); }
RULE(void)::mix(Vector& flow, std::span<S> mouths, std::span<uint64_t> names) { CALL(mix)(three(flow), items(mouths), items(names)); }
RULE(bool)::goodFall(Numbers points, S axisX, S axisZ, S foam, S speed) {
    CALL(good_fall)(items(points), value(axisX), value(axisZ), value(foam), value(speed));
}
RULE(BasicVec2<S>)::heading(Numbers points, S axisX, S axisZ, bool foot) {
    BasicVec2<S> out{};
    [&] { CALL(heading)(items(points), value(axisX), value(axisZ), foot, Items{&out.x, 2, sizeof(S)}); }();
    return out;
}
RULE(void)::push(S depth, S high, S lift, S drag, const Vector& up, const Vector& speed, const Vector& flow, std::span<S, 4> out) {
    CALL(push)(value(depth), value(high), value(lift), value(drag), three(up), three(speed), three(flow), items(out));
}
RULE(int32_t)::sea(std::span<const S, 9> s, Numbers waves, const Vector& at, S seconds, std::span<S, 11> out) {
    CALL(sea)(items(s), items(waves), three(at), value(seconds), items(out));
}

template struct WaterRules<Fixed>;
template struct WaterRules<FloatReal>;

int32_t checkFlood(const FloodGrid& g, std::span<const int32_t> cells) {
    const SmallMemory memory;
    return nemi_fdg_flood_check(g.side, g.x, g.z, items(cells), items(g.ports), g.store);
}

namespace {
// What the function of the caller throws waits here until the Fledge call is over.
struct Resistance {
    const FloodResistance& of;
    std::exception_ptr thrown;
};
int32_t resistance(void* user, int32_t index, int32_t generation, int64_t x, int64_t z, int32_t surface) {
    auto& r = *static_cast<Resistance*>(user);
    if (!r.of) return 1000;
    try {
        return int32_t(std::min(r.of(index, generation, x, z, surface), 1001u));
    } catch (...) {
        r.thrown = std::current_exception();
        return -1;
    }
}
} // namespace

std::vector<FloodEdgeNumbers> stepFlood(const FloodGrid& g, std::span<int32_t> cells, uint32_t most, uint32_t share, uint32_t least, uint32_t ms, const FloodResistance& resists, FloodReport& report) {
    static_assert(sizeof(FloodReport) == 9 * sizeof(int64_t));
    const detail::ThreadMemory memory;
    Resistance r{resists, {}};
    const auto edges = nemi_fdg_flood_step(g.side, g.x, g.z, items(cells), items(g.ports), {.most = int32_t(most), .share = int32_t(share), .least = int32_t(least), .ms = int32_t(ms)},
        g.store, Items{&report, 9, sizeof(int64_t)}, {resistance, &r});
    if (r.thrown) std::rethrow_exception(r.thrown);
    static_assert(sizeof(FloodEdgeNumbers) == sizeof(FloodEdge));
    return detail::copiedAs<FloodEdgeNumbers>(edges);
}

static ShoreForce force(const ShoreNumbers& f) {
    return {.waves = f.waves, .wet = f.wet, .slope = f.slope, .shield = f.shield, .most_cut = f.mostCut, .most_laid = f.mostLaid, .rate = f.rate, .ms = f.ms};
}
uint32_t shoreSpeed(int64_t x, int64_t z) {
    const SmallMemory memory;
    return uint32_t(nemi_fdg_shore_speed(x, z));
}
bool goodShore(std::span<const int32_t, 7> place, const ShoreNumbers& f) {
    const SmallMemory memory;
    return nemi_fdg_shore_good(items(place), force(f));
}
int32_t erodeShore(std::span<int32_t, 7> place, const ShoreNumbers& f, int64_t flowX, int64_t flowZ) {
    const SmallMemory memory;
    return nemi_fdg_shore_erode(items(place), force(f), flowX, flowZ);
}
uint64_t leavingSediment(uint64_t amount, int64_t speed, uint32_t side, uint32_t ms, uint32_t& rest) {
    const SmallMemory memory;
    int64_t left[] = {rest};
    const auto out = nemi_fdg_shore_leaves(int64_t(amount), speed, int32_t(side), int32_t(ms), items(std::span(left)));
    rest = uint32_t(left[0]);
    return uint64_t(out);
}
bool orderSediment(std::span<int64_t> cells, std::span<uint64_t> names, std::span<int32_t> from) {
    const detail::ThreadMemory memory;
    return nemi_fdg_shore_order(items(cells), items(names), items(from));
}
std::vector<int32_t> carrySediment(std::span<int64_t> cells, std::span<const uint64_t> names, std::span<const uint64_t> links, int32_t side, uint32_t ms, uint32_t most) {
    const detail::ThreadMemory memory;
    return detail::copiedAs<int32_t>(nemi_fdg_shore_carry(items(cells), items(names), items(links), side, int32_t(ms), int32_t(most)));
}
} // namespace nemi::fledge
