#include "ClientFiles.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge::files {
using namespace nemi::fledge::detail;

bool isMatchName(std::string_view name) {
    const SmallMemory memory;
    return nemi_fdg_match_file_name(given(name));
}

int matchKind(std::string_view stem, std::string_view ending, bool record) {
    const SmallMemory memory;
    return nemi_fdg_match_file_kind(given(stem), given(ending), record);
}

std::vector<uint8_t> matchHead(std::string_view map, std::string_view setup, uint64_t seed, uint64_t content, bool record, size_t body) {
    const ThreadMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_match_file_head(given(map), given(setup), seed, content, record, int32_t(body)));
}

MatchPlaces matchPlaces(std::span<const uint8_t> file, bool record, std::array<PlayerPlace, 255>& players) {
    const ThreadMemory memory;
    return std::bit_cast<MatchPlaces>(nemi_fdg_match_file_places(items(file), record, Items{players.data(), players.size() * 3, sizeof(int32_t)}));
}

Route readRoute(std::string_view file) {
    const ThreadMemory memory;
    Route out;
    out.frames.resize(kRouteMost);
    out.views.resize(kRouteMost);
    out.sizes.resize(kRouteMost);
    out.region = text(nemi_fdg_pulse_route(given(file), items(std::span(out.frames)), Items{out.views.data(), kRouteMost * 13, sizeof(float)},
                                           Items{out.sizes.data(), kRouteMost * 3, sizeof(int32_t)}));
    size_t count = 0;
    while (!out.region.empty() && count < kRouteMost && out.frames[count] != 0) ++count;
    out.frames.resize(count);
    out.views.resize(count);
    out.sizes.resize(count);
    return out;
}

} // namespace nemi::fledge::files
