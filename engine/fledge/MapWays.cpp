#include "engine/fledge/MapWays.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

namespace {
#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

fl_arr_int numbers(std::span<const int32_t> list) { return items(list); }
fl_arr_u8 bytes(std::span<const uint8_t> list) { return items(list); }

struct Numbers {
    std::array<int32_t, 9> list;
    Numbers(const MapLand& l, const MapBody& b, const MapAim& a)
        : list{l.width, l.height, b.size, b.start, b.goal, a.x, a.y, l.row, l.face} {}
    operator fl_arr_int() const { return numbers(list); }
};

std::vector<int> ints(const fl_arr_int& row) { return {row.ptr, row.ptr + row.len}; }
std::span<const int32_t> rows(const std::vector<int>& list) { return list; }
} // namespace

void mapSteps(const MapGround& g, std::array<int, 4> area, std::span<uint8_t> steps) {
    const ThreadMemory memory;
    const std::array<int32_t, 2> size{g.width, g.height};
    nemi_fdg_map_steps(numbers(size), bytes(g.open), items(g.level), bytes(g.ramp), g.byLevel, numbers(area), items(steps));
}

void mapRoundSteps(const MapGround& g, std::span<const int32_t> changed, std::span<uint8_t> steps) {
    const ThreadMemory memory;
    nemi_fdg_map_round_steps(numbers(g.beside), bytes(g.open), items(g.level), bytes(g.ramp), g.byLevel, numbers(changed), items(steps));
}

void mapRoom(int width, std::span<const int32_t> beside, std::span<const uint8_t> closed, std::span<uint8_t> room, const std::array<int, 4>* area) {
    const ThreadMemory memory;
    nemi_fdg_map_room(width, numbers(beside), bytes(closed), area ? numbers(*area) : fl_arr_int{}, items(room));
}

bool mapSees(const MapLand& l, const MapBody& b, int from, int to) {
    const ThreadMemory memory;
    return CALL(map_sees)(Numbers(l, b, {}), bytes(l.steps), bytes(l.open), bytes(b.room), bytes(b.taken), numbers(l.beside), items(l.edges), items(l.middles), from, to);
}

std::vector<int> mapPull(const MapLand& l, const MapBody& b, const std::vector<int>& cells, size_t window) {
    const ThreadMemory memory;
    return ints(CALL(map_pull)(Numbers(l, b, {}), bytes(l.steps), bytes(l.open), bytes(b.room), bytes(b.taken), numbers(l.beside), items(l.edges), items(l.middles),
                               numbers(rows(cells)), int32_t(std::min<size_t>(window, size_t(INT32_MAX)))));
}

void MapSearch::begin(MapRows& rows, const MapLand& land, const MapBody& body, const MapAim& aim, int start, int goal, int most) {
    const size_t cells = land.steps.size();
    if (rows.cost.size() != cells) { rows.cost.assign(cells, 0); rows.round.assign(cells, 0); rows.before.assign(cells, -1); }
    rows_ = &rows;
    state_ = {int64_t(++rows.now), start, goal, most};
    looked_ = 0;
    step(land, body, aim, 0);
}

bool MapSearch::step(const MapLand& l, const MapBody& b, const MapAim& a, size_t work) {
    const ThreadMemory memory;
    if (state_.size() > 4 && done()) return true;
    const auto row = CALL(map_search)(Numbers(l, b, a), bytes(l.steps), bytes(b.room), bytes(b.taken), numbers(l.beside), items(l.middles), items(std::span(a.through)),
                                      items(std::span(rows_->cost)), items(std::span(rows_->round)), items(std::span(rows_->before)), items(std::span(state_)),
                                      int32_t(std::min<size_t>(work, size_t(INT32_MAX))));
    state_.assign(row.ptr, row.ptr + row.len);
    looked_ += size_t(state_[1]);
    return done();
}

std::vector<int> MapSearch::cells() const { return {state_.begin() + 8, state_.end()}; }

bool mapWay(MapRows& rows, const MapLand& land, const MapBody& body, const MapAim& aim, int start, int goal, int most, std::vector<int>& cells) {
    MapSearch search;
    search.begin(rows, land, body, aim, start, goal, most);
    search.step(land, body, aim, SIZE_MAX);
    const std::vector<int> way = search.cells();
    cells.insert(cells.end(), way.begin(), way.end());
    return search.found();
}

MapTiles MapTiles::flat(int width, int height) {
    MapTiles t;
    t.first = {0, ((width + kMapTile - 1) / kMapTile) * ((height + kMapTile - 1) / kMapTile)};
    return t;
}

std::array<int, 4> MapTiles::part(int width, int height, int tile) const {
    if (!of.empty()) return {parts[size_t(tile) * 4], parts[size_t(tile) * 4 + 1], parts[size_t(tile) * 4 + 2], parts[size_t(tile) * 4 + 3]};
    const int across = (width + kMapTile - 1) / kMapTile, x = tile % across * kMapTile, y = tile / across * kMapTile;
    return {x, y, std::min(kMapTile, width - x), std::min(kMapTile, height - y)};
}

std::vector<int> MapDoors::refresh(const MapLand& l, const MapTiles& t, std::span<const uint8_t> active) {
    std::vector<int> looked;
    if (!anyDirty) return looked;
    anyDirty = false;
    std::vector<uint8_t> now = dirty;
    for (size_t i = 0; i < active.size(); ++i)
        if (dirty[i] && !active[i]) { now[i] = 0; anyDirty = true; }
    const ThreadMemory memory;
    const auto row = nemi_fdg_map_doors(Numbers(l, {}, {}), bytes(l.steps), numbers(l.beside), numbers(t.of), numbers(t.parts), items(std::span(now)));
    for (int64_t i = 0; i < row.len;) {
        const int32_t tile = row.ptr[i], count = row.ptr[i + 1];
        const int32_t old = this->count(tile);
        if (at[size_t(tile)]) live_ -= size_t(1 + 5 * old + old * old);
        at[size_t(tile)] = int32_t(data.size());
        data.insert(data.end(), row.ptr + i + 2, row.ptr + i + 2 + count);
        live_ += size_t(count);
        looked.push_back(tile);
        i += 2 + count;
    }
    for (size_t i = 0; i < dirty.size(); ++i) if (now[i]) dirty[i] = 0;
    if (data.size() > 2 * live_ + 4096) {   // more old than new
        std::vector<int32_t> kept{0};
        kept.reserve(live_);
        for (size_t tile = 0; tile < at.size(); ++tile) {
            if (!at[tile]) continue;
            const int32_t n = count(int(tile)), start = at[tile];
            at[tile] = int32_t(kept.size());
            kept.insert(kept.end(), data.begin() + start, data.begin() + start + 1 + 5 * n + n * n);
        }
        data = std::move(kept);
    }
    return looked;
}

uint64_t MapDoors::digest() const {
    uint64_t h = 1469598103934665603ull;
    const auto mix = [&](uint64_t v) { h = (h ^ v) * 1099511628211ull; };
    for (int tile = 0; tile < int(at.size()); ++tile) {
        const int n = count(tile);
        mix(uint64_t(n));
        for (int i = 0; i < n; ++i) {
            mix(uint64_t(cell(tile, i)));
            for (int k = 0; k < 4 && beyond(tile, i, k) >= 0; ++k) mix(uint64_t(beyond(tile, i, k)) + 7);
        }
        for (int i = 0; i < n * n; ++i) mix(uint32_t(between(tile, i / n, i % n)));
    }
    return h;
}

std::vector<int> mapRoute(const MapLand& l, const MapTiles& t, const MapDoors& d, const MapAim& a, int body, int start, int goal) {
    const ThreadMemory memory;
    const std::array<int32_t, 4> ask{t.first[size_t(body)], t.first[size_t(body) + 1], start, goal};
    return ints(CALL(map_route)(Numbers(l, {}, a), bytes(l.steps), numbers(l.beside), numbers(t.of), numbers(t.parts), numbers(d.at), numbers(d.data), items(l.middles),
                                items(std::span(a.through)), numbers(ask)));
}

std::vector<uint32_t> mapCosts(const MapLand& l, const MapTiles& t, int tile, const MapSeeds& seeds, int size, std::span<const uint8_t> room) {
    const ThreadMemory memory;
    const auto row = nemi_fdg_map_costs(Numbers(l, {size, -1, -1, {}, {}}, {}), bytes(l.steps), numbers(l.beside), numbers(t.of), numbers(t.parts), tile, items(std::span(seeds)), bytes(room));
    return {row.ptr, row.ptr + row.len};
}

void MapField::start(const MapLand& l, const MapTiles& t, const MapDoors& d, std::vector<int32_t> cells) {
    const ThreadMemory memory;
    goals = std::move(cells);
    base = ints(nemi_fdg_map_numbers(numbers(d.at), numbers(d.data)));
    cost.assign(size_t(base.back()), kMapNever);
    done.assign(cost.size(), 0);
    const auto row = nemi_fdg_map_flow_start(Numbers(l, {}, {}), bytes(l.steps), numbers(l.beside), numbers(t.of), numbers(t.parts), numbers(d.at), numbers(d.data), numbers(base),
                                             numbers(goals), items(std::span(cost)), items(std::span(done)));
    open.assign(row.ptr, row.ptr + row.len);
}

MapSeeds MapField::seeds(const MapLand& l, const MapTiles& t, const MapDoors& d, int tile) {
    const ThreadMemory memory;
    const auto row = nemi_fdg_map_flow_seeds(Numbers(l, {}, {}), bytes(l.steps), numbers(l.beside), numbers(t.of), numbers(t.parts), numbers(d.at), numbers(d.data), numbers(base),
                                             numbers(goals), items(std::span(cost)), items(std::span(done)), items(std::span(open)), tile);
    const std::span<const int64_t> both(row.ptr + 1, size_t(row.len - 1));
    const auto wait = both.first(size_t(row.ptr[0])), found = both.subspan(wait.size());
    open.assign(wait.begin(), wait.end());
    return {found.begin(), found.end()};
}

int mapDown(const MapLand& l, int cell, uint32_t cost, const std::array<uint32_t, 8>& around, int size, std::span<const uint8_t> room) {
    const ThreadMemory memory;
    return nemi_fdg_map_down(Numbers(l, {size, -1, -1, {}, {}}, {}), bytes(l.steps), numbers(l.beside), cell, int64_t(cost), items(std::span(around)), bytes(room));
}

namespace {
MapTable tableOf(const fl_arr_int& row) {
    MapTable t;
    const size_t nodes = size_t(row.ptr[0]);
    t.first.assign(row.ptr + 1, row.ptr + 2 + nodes);
    for (int64_t i = int64_t(nodes) + 2; i < row.len; i += 2) t.steps.push_back({uint32_t(row.ptr[i]), uint32_t(row.ptr[i + 1])});
    return t;
}

MapTable table(int kind, const MapLand& l, const MapBody& b, const MapTiles& t, const MapDoors& d, int tile) {
    const ThreadMemory memory;
    return tableOf(nemi_fdg_map_table(kind, Numbers(l, b, {}), bytes(l.steps), bytes(b.room), bytes(b.taken), numbers(l.beside), numbers(t.of), numbers(t.parts), numbers(d.at),
                                      numbers(d.data), tile));
}
} // namespace

MapTable mapCellTable(const MapLand& l, const MapBody& b) { return table(0, l, b, {}, MapDoors(), 0); }
MapTable mapTileTable(const MapLand& l, const MapTiles& t, int tile) { return table(1, l, {}, t, MapDoors(), tile); }
MapTable mapBackTable(const MapLand& l, const MapTiles& t, int tile, int size, std::span<const uint8_t> room) { return table(2, l, {size, -1, -1, room, {}}, t, MapDoors(), tile); }
MapTable mapDoorTable(const MapLand& l, const MapTiles& t, const MapDoors& d) { return table(3, l, {}, t, d, 0); }

MapRouteTable mapRouteTable(const MapLand& l, const MapTiles& t, const MapDoors& d, const MapAim& a, int body, int start, int goal) {
    const ThreadMemory memory;
    const std::array<int32_t, 4> ask{t.first[size_t(body)], t.first[size_t(body) + 1], start, goal};
    const auto call = [&](int kind) {
        return CALL(map_route_table)(kind, Numbers(l, {}, a), bytes(l.steps), numbers(l.beside), numbers(t.of), numbers(t.parts), numbers(d.at), numbers(d.data), items(l.middles),
                                     items(std::span(a.through)), numbers(ask));
    };
    MapRouteTable out;
    out.table = tableOf(call(4));
    const fl_arr_int cells = call(5);
    for (int64_t i = 0; i < cells.len; i += 2) { out.cells.push_back(cells.ptr[i]); out.guess.push_back(uint32_t(cells.ptr[i + 1])); }
    return out;
}

} // namespace nemi::fledge
