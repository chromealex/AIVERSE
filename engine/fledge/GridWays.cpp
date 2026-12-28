#include "GridWays.h"
#include "Call.h"
#include <stdexcept>

namespace nemi::fledge {
using namespace detail;
namespace {

static_assert(sizeof(GridJoin) == 6 * sizeof(int64_t) && sizeof(GridEnds) == 2 * sizeof(int32_t) && sizeof(GridChange) == 3 * sizeof(int32_t));

std::span<const int64_t> row(const std::vector<GridJoin>& joins) {
    return {reinterpret_cast<const int64_t*>(joins.data()), joins.size() * 6};
}

template <class T> std::span<const int32_t> ints(std::span<const T> list) {
    return {reinterpret_cast<const int32_t*>(list.data()), list.size() * sizeof(T) / sizeof(int32_t)};
}

void check(const GridCosts& grid) {
    if (!grid.width || !grid.height || uint64_t(grid.width) * grid.height != grid.cost.size()) throw std::invalid_argument("grid: wrong size");
}

struct Reader {
    std::span<const int64_t> row;
    size_t at = 0;

    explicit Reader(const fl_arr_long& from) : row(reinterpret_cast<const int64_t*>(from.ptr), size_t(from.len)) {}
    bool more() const { return at < row.size(); }
    std::vector<int32_t> cells(size_t n) {
        const auto from = row.subspan(at, n);
        at += n;
        return {from.begin(), from.end()};
    }
    GridWay way(bool joins) {
        GridWay out;
        out.cost = row[at++];
        const size_t n = size_t(row[at++]);
        out.cells = cells(n);
        if (joins) out.joins = cells(n);
        return out;
    }
};

std::vector<GridWay> all(const fl_arr_long& from, size_t count) {
    Reader r(from);
    std::vector<GridWay> out;
    while (r.more()) out.push_back(r.way(true));
    if (out.size() != count) throw std::invalid_argument("grid: the grid or a join is not valid");
    return out;
}

} // namespace

std::vector<GridWay> gridWays(const GridCosts& grid, GridSearch search, std::span<const GridEnds> ends) {
    check(grid);
    const ThreadMemory memory;
    return all(nemi_fdg_grid_ways(int32_t(search), int32_t(grid.width), int32_t(grid.height), items(grid.cost), items(row(grid.joins)),
                                  items(ints(ends))), ends.size());
}

GridWay gridWay(const GridCosts& grid, GridSearch search, int32_t start, int32_t goal) {
    const GridEnds ends{start, goal};
    return std::move(gridWays(grid, search, {&ends, 1})[0]);
}

GridField gridField(const GridCosts& grid, std::span<const int32_t> goals) {
    check(grid);
    const ThreadMemory memory;
    Reader r(nemi_fdg_grid_field(int32_t(grid.width), int32_t(grid.height), items(grid.cost), items(row(grid.joins)), items(goals)));
    if (r.row.size() != grid.cost.size() * 2) throw std::invalid_argument("grid: the grid or a join is not valid");
    GridField out;
    out.cost.assign(r.row.begin(), r.row.begin() + std::ptrdiff_t(grid.cost.size()));
    r.at = grid.cost.size();
    out.next = r.cells(grid.cost.size());
    return out;
}

std::vector<int32_t> gridPull(const GridCosts& grid, std::span<const int32_t> cells, int32_t most) {
    check(grid);
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_grid_pull(int32_t(grid.width), int32_t(grid.height), items(grid.cost), items(cells), most));
}

std::vector<GridWay> gridReplan(const GridCosts& grid, GridEnds ends, bool fromStart, std::span<const GridChange> changes) {
    check(grid);
    size_t asked = 0;
    for (const GridChange& c : changes) asked += c.kind == GridChange::Ask;
    const ThreadMemory memory;
    return all(nemi_fdg_grid_replan(int32_t(grid.width), int32_t(grid.height), items(grid.cost), items(row(grid.joins)), ends.start,
                                    ends.goal, fromStart, items(ints(changes))), asked);
}

GridTogether gridTogether(const GridCosts& grid, std::span<const GridEnds> agents, bool best, const GridLimits& limits) {
    check(grid);
    const ThreadMemory memory;
    Reader r(nemi_fdg_grid_together(int32_t(grid.width), int32_t(grid.height), items(grid.cost), items(row(grid.joins)),
                                    items(ints(agents)), best, limits.wait, limits.ticks, limits.looked, limits.tries));
    GridTogether out;
    out.answered = r.more();
    if (!out.answered) return out;
    out.complete = r.row[r.at++] != 0;
    while (r.more()) out.tracks.push_back(r.way(false));
    return out;
}

GridMeeting gridMeeting(std::span<const std::vector<int32_t>> tracks) {
    std::vector<int32_t> counts, cells;
    for (const auto& track : tracks) {
        counts.push_back(int32_t(track.size()));
        cells.insert(cells.end(), track.begin(), track.end());
    }
    const ThreadMemory memory;
    const auto made = nemi_fdg_grid_meeting(items(std::span(counts)), items(std::span(cells)));
    if (made.len != 5) return {};
    return {made.ptr[0], made.ptr[1], made.ptr[2], made.ptr[3], made.ptr[4]};
}

} // namespace nemi::fledge
