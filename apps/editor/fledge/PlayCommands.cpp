#include "PlayCommands.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

template <class T> static auto all(const std::vector<T>& list) { return items(std::span(list)); }

std::vector<int32_t> matchingUnits(std::string_view filter, const PlayUnits& u, const PlayKinds& k) {
    const EditorMemory memory;
    fl_arr_int found{};
    need(nemi_editor_fdg_play_matching(given(filter), all(u.kind), all(u.player), all(u.x), all(u.z), GivenTexts(k.names), all(k.tags),
                                       GivenTexts(k.tagNames), all(k.buildings), &found));
    return {found.ptr, found.ptr + found.len};
}

std::vector<int32_t> unitsOfMap(UnitOrder order, const PlayUnits& o, const PlayUnits& u) {
    const EditorMemory memory;
    const fl_arr_int found = nemi_editor_fdg_play_places(int(order), all(o.kind), all(o.player), all(o.x), all(o.z), all(u.kind), all(u.player),
                                                         all(u.x), all(u.z));
    return {found.ptr, found.ptr + found.len};
}

} // namespace nemi::fledge
