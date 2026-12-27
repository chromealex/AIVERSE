#include "NavField.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

bool updateNavField(std::span<uint32_t> words, const NavGrid& grid, std::span<const NavPlace> places, std::span<const NavFace> faces,
                    std::span<const NavBox> boxes, const NavWindows& windows) {
    static_assert(sizeof(NavPlace) == sizeof(Place) && sizeof(NavFace) == sizeof(Face) && sizeof(NavBox) == sizeof(Zone));
    const ThreadMemory memory;
    return nemi_fdg_nav_field(view(words), std::bit_cast<Grid>(grid),
        {reinterpret_cast<Place*>(const_cast<NavPlace*>(places.data())), int64_t(places.size())},
        {reinterpret_cast<Face*>(const_cast<NavFace*>(faces.data())), int64_t(faces.size())},
        {reinterpret_cast<Zone*>(const_cast<NavBox*>(boxes.data())), int64_t(boxes.size())}, std::bit_cast<Windows>(windows));
}

} // namespace nemi::fledge
