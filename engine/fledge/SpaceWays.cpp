#include "SpaceWays.h"
#include "Call.h"
#include <stdexcept>
#include <utility>

namespace nemi::fledge {
using namespace detail;
namespace {

static_assert(sizeof(SpaceJoin) == 10 * sizeof(int64_t) && sizeof(SpaceCell) == 3 * sizeof(int32_t) && sizeof(SpaceEnds) == 6 * sizeof(int32_t));

template <class T> std::span<const int32_t> ints(std::span<const T> list) {
    return {reinterpret_cast<const int32_t*>(list.data()), list.size() * sizeof(T) / sizeof(int32_t)};
}

struct Rows {
    std::array<int32_t, 4> size;
    std::span<const int32_t> bricks;
    std::span<const uint32_t> blocked;
    std::span<const int64_t> joins;

    explicit Rows(const SpaceCells& s)
        : size{s.width, s.height, s.depth, s.filled}, bricks(ints(std::span(s.bricks))),
          blocked(reinterpret_cast<const uint32_t*>(s.blocked.data()), s.blocked.size() * 16),
          joins(reinterpret_cast<const int64_t*>(s.joins.data()), s.joins.size() * 10) {
        if (s.width < 1 || s.height < 1 || s.depth < 1 || s.bricks.size() != s.blocked.size()) throw std::invalid_argument("space: wrong size");
    }
};

[[noreturn]] void refuse() { throw std::invalid_argument("space: the space or a join is not valid"); }

struct Reader {
    std::span<const int64_t> row;
    size_t at = 0;

    explicit Reader(const fl_arr_long& from) : row(reinterpret_cast<const int64_t*>(from.ptr), size_t(from.len)) {}
    bool more() const { return at < row.size(); }
    int64_t next() { return row[at++]; }
    SpaceCell cell() {
        at += 3;
        return {int32_t(row[at - 3]), int32_t(row[at - 2]), int32_t(row[at - 1])};
    }
    std::vector<uint32_t> list(size_t n) {
        const auto from = row.subspan(at, n);
        at += n;
        return {from.begin(), from.end()};
    }
};

} // namespace

std::vector<SpaceWay> spaceWays(const SpaceCells& space, SpaceSearch search, std::span<const SpaceEnds> ends, int32_t most) {
    const Rows rows(space);
    const ThreadMemory memory;
    Reader r(nemi_fdg_space_ways(int32_t(search), items(std::span(rows.size)), items(rows.bricks), items(rows.blocked), items(rows.joins),
                                 items(ints(ends)), most));
    std::vector<SpaceWay> out;
    while (r.more()) {
        SpaceWay& way = out.emplace_back();
        way.cost = r.next();
        way.reached = r.next() != 0;
        way.looked = r.next();
        for (int64_t n = r.next(); n > 0; --n) {
            way.cells.push_back(r.cell());
            way.joins.push_back(int32_t(r.next()));
        }
    }
    if (out.size() != ends.size()) refuse();
    return out;
}

SpaceWay spaceWay(const SpaceCells& space, SpaceSearch search, SpaceCell start, SpaceCell goal, int32_t most) {
    const SpaceEnds ends{start, goal};
    return std::move(spaceWays(space, search, {&ends, 1}, most)[0]);
}

std::vector<SpaceStep> spaceField(const SpaceCells& space, std::span<const SpaceCell> goals, const SpaceArea& area, std::span<const SpaceCell> cells) {
    const Rows rows(space);
    const std::array<int32_t, 3> limits{area.within, area.wide, area.most};
    const ThreadMemory memory;
    Reader r(nemi_fdg_space_field(items(std::span(rows.size)), items(rows.bricks), items(rows.blocked), items(rows.joins), items(ints(goals)),
                                  items(std::span(limits)), items(ints(std::span(area.along))), items(ints(cells))));
    std::vector<SpaceStep> out;
    out.reserve(r.row.size() / 5);
    while (r.more()) {
        SpaceStep& step = out.emplace_back();
        step.cost = r.next();
        step.next = r.cell();
        step.join = int32_t(r.next());
    }
    return out;
}

SpaceWay spacePull(const SpaceCells& space, const SpaceWay& way, int32_t most) {
    if (way.cells.size() != way.joins.size()) throw std::invalid_argument("space: a way needs a join or -1 for each cell");
    const Rows rows(space);
    std::vector<int32_t> cells;
    for (size_t i = 0; i < way.cells.size(); ++i) cells.insert(cells.end(), {way.cells[i].x, way.cells[i].y, way.cells[i].z, way.joins[i]});
    const ThreadMemory memory;
    const auto row = copiedAs<int32_t>(nemi_fdg_space_pull(items(std::span(rows.size)), items(rows.bricks), items(rows.blocked), items(rows.joins),
                                                           items(std::span(std::as_const(cells))), most));
    if (row.empty() && !cells.empty()) refuse();
    SpaceWay out{way.cost, way.reached, way.looked, {}, {}};
    for (size_t i = 0; i < row.size(); i += 4) {
        out.cells.push_back({row[i], row[i + 1], row[i + 2]});
        out.joins.push_back(row[i + 3]);
    }
    return out;
}

std::vector<uint8_t> spaceSight(const SpaceCells& space, std::span<const SpaceEnds> lines) {
    const Rows rows(space);
    const ThreadMemory memory;
    const auto made = nemi_fdg_space_sight(items(std::span(rows.size)), items(rows.bricks), items(rows.blocked), items(ints(lines)));
    if (size_t(made.len) != lines.size()) refuse();
    return {made.ptr, made.ptr + made.len};
}

std::vector<SpaceRoom> spaceRooms(const SpaceCells& space) {
    const Rows rows(space);
    const ThreadMemory memory;
    Reader r(nemi_fdg_space_rooms(items(std::span(rows.size)), items(rows.bricks), items(rows.blocked), items(rows.joins)));
    std::vector<SpaceRoom> out;
    while (r.more()) {
        SpaceRoom& room = out.emplace_back();
        room.brick = r.cell();
        room.free = r.next() != 0;
        const size_t doors = size_t(r.next()), outs = size_t(r.next());
        room.doors = r.list(doors);
        room.first = r.list(doors + 1);
        for (size_t i = 0; i < outs; ++i) {
            const SpaceCell to = r.cell();
            room.outs.push_back({to, uint32_t(r.next())});
        }
        room.costs = r.list(doors * doors);
    }
    return out;
}

} // namespace nemi::fledge
