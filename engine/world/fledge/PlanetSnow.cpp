// The C++ side of planet_snow.fdg: snow on the cells of planets.
#include "engine/fledge/Call.h"
#include "engine/spatial/CubeSphere.h"
#include "engine/world/PhysisPlanetSnowBridge.h"

namespace nemi::physis::planet_snow_detail {

using namespace fledge::detail;

#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

uint64_t cellArea(const std::array<Vec3, 4>& corners) {
    static_assert(sizeof(Vec3) == 3 * sizeof(Real));
    const SmallMemory memory;
    return uint64_t(CALL(planet_snow_area)(items(std::span(&corners[0].x, 12))));
}

bool step(const game::Surface& surface, std::vector<Work>& cells, const std::vector<PlanetSnowWeather>& weather, const SnowpackConfig& config, PlanetSnowReceipt& receipt) {
    constexpr std::size_t kColumn = 10;
    std::vector<std::int64_t> columns;
    std::vector<Real> air, ways;
    std::vector<std::int32_t> places, bodies, next;
    columns.reserve(cells.size() * kColumn);
    air.reserve(cells.size() * 5);
    ways.reserve(cells.size() * 15);
    next.reserve(cells.size() * 4);
    const auto put = [](std::vector<Real>& to, Vec3 v) { to.insert(to.end(), {v.x, v.y, v.z}); };
    for (std::size_t i = 0; i < cells.size(); ++i) {
        auto& w = cells[i];
        const auto column = snowVolume(w.cell.column);
        columns.insert(columns.end(), column.begin(), column.end());
        air.insert(air.end(), {weather[i].snowfall, weather[i].temperature - weather[i].freezingPoint});
        put(air, weather[i].wind);
        const Vec3 up = surface.cellDir(w.global);
        put(ways, up);
        for (int k = 0; k < 4; ++k) {
            const int to = surface.neighbor(w.global, k);
            const bool open = to >= 0 && std::int64_t(to) < std::int64_t(surface.W) * surface.H && surface.bodyOfCell(to) == w.body;
            next.push_back(open ? to : -1);
            put(ways, open ? spatial::sphereTangentToward(up, surface.cellDir(to)) : Vec3{});
        }
        places.push_back(w.global);
        bodies.push_back(w.body);
    }
    std::array<std::int64_t, 7> totals{};
    const auto rules = snowRules(config);
    const ThreadMemory memory;
    const auto moves = CALL(planet_snow_tick)(items(std::span(columns)), items(std::span(air)), items(std::span(ways)), items(std::span(places)), items(std::span(bodies)),
                                              items(std::span(next)), items(std::span(rules)), items(std::span(totals)));
    if (!totals[6]) return false;
    for (std::size_t i = 0; i < cells.size(); ++i) std::copy_n(&columns[i * kColumn], kColumn, snowVolume(cells[i].cell.column).begin());
    receipt.before = uint64_t(totals[0]);
    receipt.accepted = uint64_t(totals[1]);
    receipt.rejected = uint64_t(totals[2]);
    receipt.melted = uint64_t(totals[3]);
    receipt.moved = uint64_t(totals[4]);
    receipt.after = uint64_t(totals[5]);
    for (std::int64_t i = 0; i < moves.len; i += 3) receipt.transfers.push_back({cells[std::size_t(moves.ptr[i])].entity, cells[std::size_t(moves.ptr[i + 1])].entity, uint64_t(moves.ptr[i + 2])});
    return true;
}

} // namespace nemi::physis::planet_snow_detail
