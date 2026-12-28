// Ways through grids (engine/fledge/GridWays.h): digests of the old C++ searches (engine/nav, 5.x) for the same grids, limits and
// what is refused. tests/libraries/nav_search.cpp and nav_links.cpp check the ways themselves.
#include "engine/fledge/GridWays.h"
#include <cstdio>
#include <functional>
#include <stdexcept>

using namespace nemi::fledge;

namespace {

int failures = 0;

void check(bool ok, const char* what) {
    if (!ok) { ++failures; std::printf("FAIL %s\n", what); }
}

struct Rng {
    uint64_t s;
    uint32_t operator()(uint32_t n) { s = s * 6364136223846793005ull + 1442695040888963407ull; return uint32_t(s >> 33) % n; }
};

struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(int64_t x) {
        for (int i = 0; i < 8; ++i) value = (value ^ uint8_t(uint64_t(x) >> (8 * i))) * 1099511628211ull;
    }
    void add(const GridWay& way) {
        add(way.cost);
        for (int32_t c : way.cells) add(c);
        for (int32_t j : way.joins) add(j);
    }
};

struct Map {
    std::vector<uint8_t> cost;
    GridCosts grid;
    Map(Rng& r, uint32_t w, uint32_t h, uint32_t walls, uint32_t highest) : cost(w * h) {
        for (auto& c : cost) c = r(100) < walls ? 0 : uint8_t(1 + r(highest));
        grid = {w, h, cost, {}};
    }
};

bool refused(const std::function<void()>& call) {
    try { call(); } catch (const std::invalid_argument&) { return true; }
    return false;
}

} // namespace

int main() {
    Rng r{2026};
    Digest ways, fields, replans;
    for (int k = 0; k < 24; ++k) {
        const Map map(r, 12 + r(30), 10 + r(24), 22, k % 2 ? 5 : 1);
        GridCosts grid = map.grid;
        const auto cell = [&] { return int32_t(r(grid.width * grid.height)); };
        for (uint32_t i = 0, n = r(5); i < n; ++i) {
            const int64_t from = cell(), to = cell();
            if (from != to) grid.joins.push_back({from, to, 5 + r(60), r(2), 1 + r(3), r(4) != 0});
        }
        std::vector<GridEnds> ends;
        for (int i = 0; i < 12; ++i) ends.push_back({cell(), cell()});
        for (const auto search : {GridSearch::Cheapest, GridSearch::Free}) for (const auto& way : gridWays(grid, search, ends)) ways.add(way);
        const auto cheapest = gridWays(grid, GridSearch::Cheapest, ends), jump = gridWays(grid, GridSearch::Jump, ends);
        for (size_t i = 0; i < ends.size(); ++i) check(k % 2 || cheapest[i].cost == jump[i].cost, "jump costs the same");
        const std::vector<int32_t> goals{ends[0].goal, ends[1].goal};
        const auto field = gridField(grid, goals);
        for (int64_t c : field.cost) fields.add(c);
        for (int32_t c : field.next) fields.add(c);
        std::vector<GridChange> changes;
        for (int i = 0; i < 40; ++i) changes.push_back(i % 8 == 7 ? GridChange{} : GridChange{GridChange::Cost, cell(), int32_t(r(4))});
        for (const bool from_start : {false, true}) for (const auto& way : gridReplan(grid, ends[2], from_start, changes)) replans.add(way.cost);
    }
    std::printf("digests %016llx %016llx %016llx\n", (unsigned long long)ways.value, (unsigned long long)fields.value, (unsigned long long)replans.value);
    check(ways.value == 0x271f4ef9a9e9366bull, "ways as before");
    check(fields.value == 0x32e7618f6927f11aull, "fields as before");
    check(replans.value == 0xe3b6d8dc92fa68a7ull, "replans as before");

    const std::vector<uint8_t> open(9, 1), wrong(8, 1);
    const GridCosts small{3, 3, open, {}};
    check(gridWay(small, GridSearch::Cheapest, 0, 8).cost == 28, "two diagonals");
    check(gridWay(small, GridSearch::Cheapest, 4, 4).cells.size() == 1, "start is goal");
    check(!gridWay(small, GridSearch::Cheapest, 0, 9).found() && !gridWay(small, GridSearch::Free, -1, 2).found(), "ends outside");
    check(gridWays(small, GridSearch::Cheapest, {}).empty(), "no pairs");
    check(gridPull(small, std::vector<int32_t>{0, 1, 2}) == std::vector<int32_t>{0, 2}, "pull");
    check(refused([&] { gridWay({3, 3, wrong, {}}, GridSearch::Cheapest, 0, 1); }), "wrong size");
    check(refused([&] { gridWay({3, 3, open, {{0, 9}}}, GridSearch::Cheapest, 0, 1); }), "join outside");
    check(refused([&] { gridField({0, 0, {}, {}}, {}); }), "empty grid");

    // two agents in a corridor with one bay
    const std::vector<uint8_t> corridor{0, 0, 1, 0, 0, 1, 1, 1, 1, 1};
    const std::vector<GridEnds> swap{{5, 9}, {9, 5}};
    const auto both = gridTogether({5, 2, corridor, {}}, swap, true);
    check(both.answered && both.complete && both.tracks.size() == 2, "both pass");
    std::vector<std::vector<int32_t>> tracks;
    for (const auto& t : both.tracks) tracks.push_back(t.cells);
    check(gridMeeting(tracks).tick < 0, "nobody meets");
    const auto meeting = gridMeeting(std::vector<std::vector<int32_t>>{{5, 6, 7}, {7, 6, 5}});
    check(meeting.tick == 1 && meeting.cell == 6 && meeting.to == -1, "both in one cell");
    const auto change = gridMeeting(std::vector<std::vector<int32_t>>{{5, 6}, {6, 5}});
    check(change.tick == 0 && change.cell == 5 && change.to == 6, "both change places");

    std::printf("grid_ways: %s\n", failures ? "FAILED" : "PASS");
    return failures != 0;
}
