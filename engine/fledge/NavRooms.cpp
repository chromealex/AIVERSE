#include "NavRooms.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

template <class T, class Array> static std::vector<T> taken(const Array& list) {
    static_assert(sizeof(T) == sizeof(*list.ptr));
    std::vector<T> out(size_t(list.len));
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), list.ptr, out.size() * sizeof(T));
    return out;
}

template <class S> std::vector<NavRect> findNavRooms(const NavColumns<S>& c, std::span<const uint32_t> areas, bool flat) {
    const ThreadMemory memory;
    return taken<NavRect>(pick<S>(nemi_fdg_nav_rooms, nemi_fdg_nav_rooms_float)(
        c.w, c.d, items(c.first), items(c.y), items(areas), flat, items(c.owner), {c.link.ask, c.link.context}));
}

template <class S> std::vector<NavWay<S>> findNavWays(const NavColumns<S>& c, std::span<const NavRect> rooms, uint32_t own) {
    const ThreadMemory memory;
    return taken<NavWay<S>>(pick<S>(nemi_fdg_nav_ways, nemi_fdg_nav_ways_float)(
        c.w, c.d, items(c.first), items(c.y), items(c.owner), {c.link.ask, c.link.context}, items(rooms), int32_t(own)));
}

template std::vector<NavRect> findNavRooms(const NavColumns<Fixed>&, std::span<const uint32_t>, bool);
template std::vector<NavRect> findNavRooms(const NavColumns<FloatReal>&, std::span<const uint32_t>, bool);
template std::vector<NavWay<Fixed>> findNavWays(const NavColumns<Fixed>&, std::span<const NavRect>, uint32_t);
template std::vector<NavWay<FloatReal>> findNavWays(const NavColumns<FloatReal>&, std::span<const NavRect>, uint32_t);

} // namespace nemi::fledge
