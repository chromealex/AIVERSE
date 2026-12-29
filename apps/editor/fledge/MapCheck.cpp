#include "MapCheck.h"
#include "Call.h"

#include <charconv>

namespace nemi::fledge {
using namespace detail;

namespace {

std::vector<fl_str> names(const std::vector<std::string_view>& from) {
    std::vector<fl_str> out;
    out.reserve(from.size());
    for (const std::string_view s : from) out.push_back(given(s));
    return out;
}

// "E12 text"
std::vector<MapFinding> findings(const fl_arr_str& from) {
    std::vector<MapFinding> out;
    for (std::string& s : texts(from)) {
        MapFinding f{s[0] == 'E', -1, {}};
        const char* end = std::from_chars(s.data() + 1, s.data() + s.size(), f.object).ptr;
        f.text = s.substr(size_t(end - s.data()) + 1);
        out.push_back(std::move(f));
    }
    return out;
}

} // namespace

std::vector<MapFinding> checkMapObjects(const CheckedObjects& o, const CheckedGround& g, int players) {
    auto ids = names(o.ids), types = names(o.types);
    const EditorMemory memory;
    return findings(nemi_editor_fdg_map_objects(items(std::span(o.x)), items(std::span(o.z)), items(std::span(o.owner)), items(std::span(o.kind)),
                                                items(std::span(ids)), items(std::span(types)),
                                                items(std::span(reinterpret_cast<const uint8_t*>(g.cells.data()), g.cells.size())), g.wide, g.tall, g.planet,
                                                g.roadsOnly, players));
}

std::vector<MapFinding> checkMapPlayers(const CheckedPlayers& p, const CheckedObjects& o) {
    auto called = names(p.names), factions = names(p.factions);
    const EditorMemory memory;
    return findings(nemi_editor_fdg_map_players(items(std::span(called)), items(std::span(factions)), items(std::span(p.flags)), items(std::span(o.owner)),
                                                p.scripted));
}

std::vector<MapFinding> overlappingBuildings(const CheckedObjects& o) {
    auto types = names(o.types);
    const EditorMemory memory;
    return findings(nemi_editor_fdg_map_overlaps(items(std::span(o.x)), items(std::span(o.z)), items(std::span(o.kind)), items(std::span(types)),
                                                 items(std::span(o.wide)), items(std::span(o.tall))));
}

} // namespace nemi::fledge
