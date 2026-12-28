#include "NavPath.h"
#include "Call.h"
#include <algorithm>
#include <bit>
#include <type_traits>

namespace nemi::fledge {
using namespace detail;

namespace {

// Memory of the caller as the array type that a function takes. The generated header numbers the types of the Fix and of
// the Float functions, so they are not named here.
struct Items {
    void* data;
    size_t count, size;
    template <class Array> operator Array() const {
        using Item = std::remove_pointer_t<decltype(Array::ptr)>;
        if (sizeof(Item) != size) return {};
        return {static_cast<Item*>(data), int64_t(count)};
    }
};

template <class T, size_t N> Items items(std::span<T, N> list) {
    return {const_cast<std::remove_const_t<T>*>(list.data()), list.size(), sizeof(T)};
}

struct Value {
    const void* data;
    size_t size;
    template <class T> operator T() const {
        T out{};
        if (sizeof(T) == size) std::memcpy(&out, data, size);
        return out;
    }
};

template <class T> Value value(const T& from) {
    return {&from, sizeof(T)};
}

// Runs the function of the two that is for S.
template <class S, class A, class B> auto pick(A fixed, B floating) {
    if constexpr (std::is_same_v<S, Fixed>) return fixed;
    else return floating;
}

constexpr int32_t kLastTurn = 1 << 30;

} // namespace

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
