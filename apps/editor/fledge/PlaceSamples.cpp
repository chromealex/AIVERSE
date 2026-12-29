#include "PlaceSamples.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::string placeStatus(std::string_view network, std::string_view first, std::string_view second, std::span<const std::string_view> profiles) {
    std::vector<fl_str> names;
    for (const std::string_view p : profiles) names.push_back(given(p));
    const EditorMemory memory;
    return text(nemi_editor_fdg_place_status(given(network), given(first), given(second), items(std::span(names))));
}

} // namespace nemi::fledge
