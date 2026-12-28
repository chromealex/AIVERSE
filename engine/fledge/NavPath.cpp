#include "NavPath.h"
#include "Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

static constexpr int32_t kLastTurn = 1 << 30;

template <class S>
NavAnswer<S> findNavPath(const NavNet<S>& net, const BasicVec3<S>& from, const BasicVec3<S>& to, uint32_t start, uint32_t end,
                         std::span<const NavHop<S>> hops, size_t mostVisits, bool byDoors, NavSearch<S>& search) {
    search.stops.clear();
    NavAnswer<S> answer{};
    const size_t places = byDoors ? net.doors.size() * 3 + 1 : net.rooms.size();
    if (net.rooms.empty() || std::max(places, hops.size()) > kMost) return answer;
    if (search.marks.size() < places) {
        search.marks.assign(places, {});
        search.state.assign(places, 0);
        search.turn = 0;
    }
    if (++search.turn == kLastTurn) {
        std::fill(search.state.begin(), search.state.end(), 0);
        search.turn = 1;
    }
    const size_t row = (byDoors ? net.doors.size() : net.rooms.size()) + 1;
    if (search.row.size() < row) {
        search.row.resize(row);
        search.ways.resize(row);
    }
    const S spot[] = {net.x, net.z, net.cell, net.margin};
    const NavStop<S> first{from, 0}, last{to, 0};
    const ThreadMemory memory;
    const auto stops = pick<S>(nemi_fdg_nav_find, nemi_fdg_nav_find_float)(
        items(net.rooms), items(net.doors), items(std::span(spot)), items(net.prices), net.areas, value(first), value(last),
        int32_t(start), int32_t(end), items(hops), int64_t(std::min<size_t>(mostVisits, kMost / 4)), byDoors,
        items(std::span(search.marks)), items(std::span(search.state)), search.turn, items(std::span(search.row)),
        items(std::span(search.ways)), items(std::span(&answer, 1)));
    static_assert(sizeof(*stops.ptr) == sizeof(NavStop<S>));
    search.stops.resize(size_t(stops.len));
    if (stops.len) std::memcpy(static_cast<void*>(search.stops.data()), stops.ptr, size_t(stops.len) * sizeof(NavStop<S>));
    return answer;
}

template <class S>
std::vector<BasicVec3<S>> pullNavString(const NavNet<S>& net, const BasicVec3<S>& from, const BasicVec3<S>& to,
                                        std::span<const uint32_t> doors, std::span<const uint32_t> row) {
    const S spot[] = {net.x, net.z, net.cell, net.margin};
    const NavStop<S> first{from, 0}, last{to, 0};
    const ThreadMemory memory;
    const auto stops = pick<S>(nemi_fdg_nav_pull, nemi_fdg_nav_pull_float)(
        items(net.rooms), items(net.doors), items(std::span(spot)), value(first), value(last), items(doors), items(row));
    std::vector<BasicVec3<S>> out(size_t(stops.len));
    for (size_t i = 0; i < out.size(); ++i) std::memcpy(static_cast<void*>(&out[i]), &stops.ptr[i], sizeof out[i]);
    return out;
}

template <class S> std::vector<uint32_t> navStringBends(std::span<const NavGate<S>> gates) {
    const ThreadMemory memory;
    return copied(pick<S>(nemi_fdg_nav_bends, nemi_fdg_nav_bends_float)(items(gates)));
}

#define NEMI_NAV_PATH(S) \
    template NavAnswer<S> findNavPath(const NavNet<S>&, const BasicVec3<S>&, const BasicVec3<S>&, uint32_t, uint32_t, \
                                      std::span<const NavHop<S>>, size_t, bool, NavSearch<S>&); \
    template std::vector<BasicVec3<S>> pullNavString(const NavNet<S>&, const BasicVec3<S>&, const BasicVec3<S>&, \
                                                     std::span<const uint32_t>, std::span<const uint32_t>); \
    template std::vector<uint32_t> navStringBends(std::span<const NavGate<S>>);
NEMI_NAV_PATH(Fixed)
NEMI_NAV_PATH(FloatReal)
#undef NEMI_NAV_PATH

} // namespace nemi::fledge
