// engine/world/TerraWeaveErosionZones.h in Fledge: zones.fdg.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveErosionZones.h"

namespace nemi::terraweave {
using namespace fledge::detail;

const char* erosionSoilName(lib::nereid::ShoreSoil soil) {
    static const auto names = [] {
        std::array<std::string, 7> out;
        const ThreadMemory memory;
        for (int32_t k = 0; k < 7; ++k) out[size_t(k)] = text(nemi_fdg_zones_soil(k));
        return out;
    }();
    return names[std::min<size_t>(size_t(soil), 6)].c_str();
}
std::optional<lib::nereid::ShoreSoil> erosionSoilFromName(const std::string& name) {
    const int32_t k = nemi_fdg_zones_soil_named(given(name));
    return k < 0 ? std::nullopt : std::optional(lib::nereid::ShoreSoil(k));
}
ErosionZoneSet ErosionZoneSet::parse(const Json& zones) {
    ErosionZoneSet out;
    if (zones.isNull()) return out;
    const std::string text = zones.dump(-1);
    const ThreadMemory memory;
    fl_arr_long row{};
    if (nemi_fdg_zones_read(given(text), &row) != 0) throw JsonError(nemi_fdg_error());
    const int64_t *at = row.ptr + 1, *corners = at + 7 * row.ptr[0];
    for (; at != corners; at += 7) {
        out.shapes_.insert(out.shapes_.end(), at, at + 6);
        out.rates_.push_back(int32_t(at[6]));
    }
    out.corners_.assign(corners, static_cast<const int64_t*>(row.ptr + row.len));
    return out;
}
void ErosionZoneSet::mark(std::span<const int64_t> places, std::span<int32_t> out) const {
    nemi_fdg_zones_mark(items(std::span(shapes_)), items(std::span(corners_)), items(std::span(rates_)), items(places), items(out));
}
ErosionZoneHit ErosionZoneSet::at(int64_t x, int64_t z) const {
    const int64_t place[] = {x, z};
    int32_t mark[2];
    this->mark(place, mark);
    ErosionZoneHit hit;
    if (mark[0] >= 0) hit.soil = lib::nereid::ShoreSoil(mark[0]);
    if ((hit.inside = mark[1] >= 0)) hit.ratePermille = uint32_t(mark[1]);
    return hit;
}
} // namespace nemi::terraweave
