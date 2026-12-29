#include "LiquidHold.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::fledge {
using detail::ThreadMemory;
using detail::items;
using detail::pick;
using detail::value;

namespace {
template <class V> detail::Items flat(std::span<V> list, size_t width = 3) {
    return {const_cast<std::remove_const_t<V>*>(list.data()), list.size() * width, sizeof(V) / width};
}
template <class Out, class List> Out as(const List& list) {
    Out out{};
    if (size_t(list.len) * sizeof(*list.ptr) == sizeof out) std::memcpy(static_cast<void*>(&out), list.ptr, sizeof out);
    return out;
}
template <class S, class List> std::vector<S> many(const List& list, size_t width) {
    std::vector<S> out(size_t(list.len) / width);
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), list.ptr, out.size() * sizeof(S));
    return out;
}
detail::Items row(const LiquidFlood& f) { return {const_cast<int64_t*>(&f.x), sizeof f / 8, 8}; }
#define CALL(name) pick<S>(nemi_fdg_liquid_##name, nemi_fdg_liquid_##name##_float)
#define SETUP(s) items(std::span(s.setup)), items(std::span(s.counts))
#define SOLID(s) items(std::span(s.dims)), items(std::span(s.at)), items(s.values)
#define ROWS(r) flat(r.place), flat(r.speed), items(r.material), items(r.heat), flat(r.twist, 9)
} // namespace

template <class S>
size_t removeLiquid(const LiquidSetup<S>& s, const LiquidSolid<S>& solid, const LiquidRows<S>& rows, LiquidRegion region, std::span<const S> numbers, std::span<const int32_t> shapes) {
    const ThreadMemory memory;
    return size_t(CALL(remove)(SETUP(s), SOLID(solid), ROWS(rows), int32_t(region), items(numbers), items(shapes)));
}
template <class S> void settleLiquid(const LiquidSetup<S>& s, std::span<const S, kLiquidNumbers> numbers, std::span<BasicVec3<S>> places, std::span<BasicVec3<S>> speeds) {
    const ThreadMemory memory;
    CALL(settle)(SETUP(s), items(numbers), flat(places), flat(speeds));
}
template <class S>
LiquidZoneStep<S> stepLiquidZone(const LiquidSetup<S>& s, const LiquidSolid<S>& solid, const LiquidRows<S>& rows, const std::array<S, 10>& numbers, bool on, bool filled, size_t most) {
    const ThreadMemory memory;
    int32_t stay = 0, end = 0;
    const auto added = CALL(zone_step)(SETUP(s), SOLID(solid), ROWS(rows), items(std::span(numbers)), on, filled, int32_t(most), items(std::span(&stay, 1)), items(std::span(&end, 1)));
    return {LiquidZoneEnd(end), size_t(stay), many<BasicVec3<S>>(added, 3)};
}

bool liquidLinkOk(int64_t lip, int64_t intake, int64_t jet, uint64_t kept) {
    const ThreadMemory memory;
    return nemi_fdg_liquid_link_ok(lip, intake, jet, int64_t(kept));
}
template <class S> bool liquidHolds(BasicVec3<S> p, BasicVec3<S> low, BasicVec3<S> high) {
    const ThreadMemory memory;
    return CALL(holds)(value(p), value(low), value(high));
}
template <class S> std::array<BasicVec3<S>, 2> liquidFloodBox(const LiquidFlood& f) {
    const ThreadMemory memory;
    return as<std::array<BasicVec3<S>, 2>>(CALL(flood_box)(value(S{}), row(f)));
}
template <class S> bool liquidFloodReady(const LiquidSetup<S>& s, const LiquidFlood& f) {
    const ThreadMemory memory;
    return CALL(flood_ready)(SETUP(s), row(f));
}
template <class S> std::optional<std::array<BasicVec3<S>, 2>> liquidFloodGives(const LiquidSetup<S>& s, const LiquidFlood& f, LiquidTrade& left) {
    const ThreadMemory memory;
    const auto out = CALL(flood_gives)(SETUP(s), row(f), detail::Items{&left, 2, 8});
    if (out.len != 6) return std::nullopt;
    return as<std::array<BasicVec3<S>, 2>>(out);
}
template <class S> size_t liquidFloodTakes(const LiquidSetup<S>& s, const LiquidFlood& f, const LiquidRows<S>& rows, std::span<const uint32_t> marks, LiquidTrade& left) {
    const ThreadMemory memory;
    return size_t(CALL(flood_takes)(SETUP(s), row(f), ROWS(rows), items(marks), detail::Items{&left, 2, 8}));
}

template <class S> std::array<S, 5> liquidGroundIn(const LiquidSetup<S>& s, const std::array<S, 4>& at, std::span<S> values) {
    const ThreadMemory memory;
    return as<std::array<S, 5>>(CALL(ground_in)(SETUP(s), items(std::span(at)), items(values)));
}
template <class S> std::array<S, 4> liquidGroundOut(const LiquidSetup<S>& s, const std::array<S, 4>& at, std::span<S> values) {
    const ThreadMemory memory;
    return as<std::array<S, 4>>(CALL(ground_out)(SETUP(s), items(std::span(at)), items(values)));
}
namespace {
// A function of C++ that Fledge asks for the ground: the types of its numbers are those of the generated header.
template <class S, class N> N groundAt(void* height, N x, N z) {
    S at[2], out;
    std::memcpy(static_cast<void*>(&at[0]), &x, sizeof x);
    std::memcpy(static_cast<void*>(&at[1]), &z, sizeof z);
    out = (*static_cast<const std::function<S(S, S)>*>(height))(at[0], at[1]);
    N back;
    std::memcpy(&back, &out, sizeof back);
    return back;
}
template <class S, class List, class Counts, class Fn, class N> List askGround(List (*call)(List, Counts, Fn, Counts, List), N (*)(void*, N, N), const LiquidSetup<S>& s,
                                                                             const std::function<S(S, S)>& height, LiquidHeightGround<S>& out) {
    return call(items(std::span(s.setup)), items(std::span(s.counts)), Fn{groundAt<S, N>, const_cast<void*>(static_cast<const void*>(&height))}, items(std::span(out.size)),
                items(std::span(out.at)));
}
} // namespace
template <class S> LiquidHeightGround<S> liquidHeightGround(const LiquidSetup<S>& s, const std::function<S(S, S)>& height) {
    const ThreadMemory memory;
    LiquidHeightGround<S> out;
    const auto run = [&](auto call, auto fn) { out.values = many<S>(askGround<S>(call, fn, s, height, out), 1); };
    if constexpr (std::is_same_v<S, Fixed>) run(nemi_fdg_liquid_height_ground, decltype(fl_fn_Fix_Fix__Fix::fn){});
    else run(nemi_fdg_liquid_height_ground_float, decltype(fl_fn_Float_Float__Float::fn){});
    return out;
}
template <class S> std::array<BasicVec3<S>, 2> liquidLimits(const LiquidSetup<S>& s, S wide, S deep) {
    const ThreadMemory memory;
    return as<std::array<BasicVec3<S>, 2>>(CALL(limits)(SETUP(s), value(wide), value(deep)));
}

template <class S> void liquidBodiesIn(const LiquidSetup<S>& s, std::span<BasicVec3<S>> places) {
    const ThreadMemory memory;
    CALL(bodies_in)(SETUP(s), flat(places));
}
template <class S> std::array<BasicVec3<S>, 3> liquidAxes(S x, S y, S z, S w) {
    const ThreadMemory memory;
    return as<std::array<BasicVec3<S>, 3>>(CALL(axes)(value(x), value(y), value(z), value(w)));
}
template <class S> std::array<BasicVec3<S>, 5> liquidBodyFromPose(const std::array<double, 10>& pose) {
    const ThreadMemory memory;
    return as<std::array<BasicVec3<S>, 5>>(CALL(from_pose)(value(S{}), items(std::span(pose))));
}
template <class S> S liquidMass(const LiquidSetup<S>& s) {
    const ThreadMemory memory;
    const auto mass = CALL(mass)(SETUP(s));
    S out;
    std::memcpy(static_cast<void*>(&out), &mass, sizeof out);
    return out;
}
template <class S> BasicVec3<S> liquidShove(const LiquidSetup<S>& s, S perSecond, BasicVec3<S> sum, bool moment) {
    const ThreadMemory memory;
    const auto v = CALL(shove)(SETUP(s), value(perSecond), value(sum), moment);
    BasicVec3<S> out;
    std::memcpy(static_cast<void*>(&out), &v, sizeof out);
    return out;
}

template <class S> std::array<S, 10> liquidPreset(uint32_t kind) {
    const ThreadMemory memory;
    return as<std::array<S, 10>>(CALL(preset)(value(S{}), int32_t(kind)));
}
uint32_t liquidTable(size_t count, uint32_t most) {
    const ThreadMemory memory;
    return uint32_t(nemi_fdg_liquid_table(int64_t(count), most));
}
template <class S> uint64_t liquidDigest(const LiquidRows<S>& rows) {
    const ThreadMemory memory;
    return CALL(digest)(ROWS(rows));
}
template <class S> std::array<double, 9> liquidReport(const LiquidSetup<S>& s, const LiquidRows<S>& rows) {
    const ThreadMemory memory;
    return as<std::array<double, 9>>(CALL(report)(SETUP(s), ROWS(rows)));
}

#define BOTH(S) \
    template size_t removeLiquid(const LiquidSetup<S>&, const LiquidSolid<S>&, const LiquidRows<S>&, LiquidRegion, std::span<const S>, std::span<const int32_t>); \
    template void settleLiquid(const LiquidSetup<S>&, std::span<const S, kLiquidNumbers>, std::span<BasicVec3<S>>, std::span<BasicVec3<S>>); \
    template LiquidZoneStep<S> stepLiquidZone(const LiquidSetup<S>&, const LiquidSolid<S>&, const LiquidRows<S>&, const std::array<S, 10>&, bool, bool, size_t); \
    template bool liquidHolds(BasicVec3<S>, BasicVec3<S>, BasicVec3<S>); \
    template std::array<BasicVec3<S>, 2> liquidFloodBox<S>(const LiquidFlood&); \
    template bool liquidFloodReady(const LiquidSetup<S>&, const LiquidFlood&); \
    template std::optional<std::array<BasicVec3<S>, 2>> liquidFloodGives(const LiquidSetup<S>&, const LiquidFlood&, LiquidTrade&); \
    template size_t liquidFloodTakes(const LiquidSetup<S>&, const LiquidFlood&, const LiquidRows<S>&, std::span<const uint32_t>, LiquidTrade&); \
    template std::array<S, 5> liquidGroundIn(const LiquidSetup<S>&, const std::array<S, 4>&, std::span<S>); \
    template std::array<S, 4> liquidGroundOut(const LiquidSetup<S>&, const std::array<S, 4>&, std::span<S>); \
    template LiquidHeightGround<S> liquidHeightGround(const LiquidSetup<S>&, const std::function<S(S, S)>&); \
    template std::array<BasicVec3<S>, 2> liquidLimits(const LiquidSetup<S>&, S, S); \
    template void liquidBodiesIn(const LiquidSetup<S>&, std::span<BasicVec3<S>>); \
    template std::array<BasicVec3<S>, 3> liquidAxes(S, S, S, S); \
    template std::array<BasicVec3<S>, 5> liquidBodyFromPose<S>(const std::array<double, 10>&); \
    template S liquidMass(const LiquidSetup<S>&); \
    template BasicVec3<S> liquidShove(const LiquidSetup<S>&, S, BasicVec3<S>, bool); \
    template std::array<S, 10> liquidPreset<S>(uint32_t); \
    template uint64_t liquidDigest(const LiquidRows<S>&); \
    template std::array<double, 9> liquidReport(const LiquidSetup<S>&, const LiquidRows<S>&);
BOTH(Fixed)
BOTH(FloatReal)

LiquidMeshGrid liquidMeshAround(std::array<float, 3> low, std::array<float, 3> high, float spacing) {
    const ThreadMemory memory;
    const auto grid = nemi_fdg_liquid_mesh_around(low[0], low[1], low[2], high[0], high[1], high[2], spacing);
    LiquidMeshGrid out;
    static_assert(sizeof grid == sizeof out);
    std::memcpy(&out, &grid, sizeof out);
    return out;
}
bool liquidMeshUsed(std::span<const float> vertices, std::span<const uint32_t> cells, std::vector<uint32_t>& used, std::vector<uint32_t>& corners) {
    const ThreadMemory memory;
    corners.resize(cells.size() / 31 * 30);
    int32_t count = -1;
    used = detail::copiedAs<uint32_t>(nemi_fdg_liquid_mesh_used(items(vertices), items(cells), items(std::span(corners)), items(std::span(&count, 1))));
    corners.resize(size_t(std::max(count, 0)));
    return count >= 0;
}

} // namespace nemi::fledge
