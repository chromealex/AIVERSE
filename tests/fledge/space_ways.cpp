// Ways through spaces (engine/fledge/SpaceWays.h): digests of the old C++ searches (engine/nav, 5.x) for the same spaces, a very large
// space and what is refused. tests/libraries/nav_volume.cpp and the tests of the package `navigation` check the ways themselves.
#include "engine/fledge/SpaceWays.h"
#include <cstdio>
#include <functional>
#include <map>
#include <stdexcept>
#include <tuple>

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
    void add(SpaceCell c) { add(c.x); add(c.y); add(c.z); }
};

// Random cells with walls, every second space with a filled background.
struct Space {
    SpaceCells cells;
    std::vector<uint8_t> blocks;
    bool at(SpaceCell c) const { return blocks[size_t(c.x + cells.width * (c.y + cells.height * c.z))]; }

    Space(Rng& r, bool filled) {
        cells.width = 9 + int32_t(r(24));
        cells.height = 8 + int32_t(r(16));
        cells.depth = 9 + int32_t(r(20));
        cells.filled = filled;
        const uint32_t walls = r(24);
        std::map<std::tuple<int32_t, int32_t, int32_t>, std::array<uint32_t, 16>> bricks;
        for (int32_t z = 0; z < cells.depth; ++z) for (int32_t y = 0; y < cells.height; ++y) for (int32_t x = 0; x < cells.width; ++x) {
            const bool block = r(100) < walls || (x == cells.width / 2 && r(9));
            blocks.push_back(block);
            if (block == filled) continue;
            std::array<uint32_t, 16> usual{};
            if (filled) usual.fill(~0u);
            const uint32_t bit = uint32_t(x % 8 + 8 * (y % 8) + 64 * (z % 8));
            bricks.try_emplace({x / 8, y / 8, z / 8}, usual).first->second[bit / 32] ^= 1u << bit % 32;
        }
        for (const auto& [key, bits] : bricks) {
            cells.bricks.push_back({std::get<0>(key), std::get<1>(key), std::get<2>(key)});
            cells.blocked.push_back(bits);
        }
    }
    SpaceCell any(Rng& r) const { return {int32_t(r(uint32_t(cells.width))), int32_t(r(uint32_t(cells.height))), int32_t(r(uint32_t(cells.depth)))}; }
    SpaceCell open(Rng& r) const {
        for (;;) if (const SpaceCell c = any(r); !at(c)) return c;
    }
};

bool refused(const std::function<void()>& call) {
    try { call(); } catch (const std::invalid_argument&) { return true; }
    return false;
}

} // namespace

int main() {
    Rng r{2026};
    std::array<Digest, 5> ways;
    Digest fields, pulls, sights, rooms;
    for (int k = 0; k < 16; ++k) {
        Space space(r, k % 2 != 0);
        std::vector<SpaceCell> used;
        for (uint32_t i = 0, n = r(4); i < n; ++i) {
            const SpaceCell a = space.open(r), b = space.open(r);
            bool twice = a == b;
            for (const SpaceCell& c : used) twice = twice || c == a || c == b;
            if (twice) continue;
            used.insert(used.end(), {a, b});
            space.cells.joins.push_back({a.x, a.y, a.z, b.x, b.y, b.z, 5 + r(120), r(2), r(4) != 0, 0});
        }
        std::vector<SpaceEnds> ends;
        for (int i = 0; i < 8; ++i) ends.push_back({space.open(r), space.open(r)});
        const int32_t most = k % 3 == 2 ? 150 : kSpaceMost;
        std::vector<SpaceWay> cheapest;
        for (int search = 0; search < 5; ++search) {
            const auto made = spaceWays(space.cells, SpaceSearch(search), ends, most);
            for (const SpaceWay& way : made) {
                ways[size_t(search)].add(way.reached);
                if (!way.reached && search > 2) continue;   // how such ways end is not promised
                ways[size_t(search)].add(way.cost);
                for (size_t i = 0; i < way.cells.size(); ++i) { ways[size_t(search)].add(way.cells[i]); ways[size_t(search)].add(way.joins[i]); }
            }
            if (search == 0) cheapest = made;
        }
        for (const SpaceWay& way : cheapest) {
            const SpaceWay pulled = spacePull(space.cells, way);
            for (size_t i = 0; i < pulled.cells.size(); ++i) { pulls.add(pulled.cells[i]); pulls.add(pulled.joins[i]); }
        }
        SpaceArea area;
        if (k % 4 == 1) area.within = 1;
        if (k % 4 == 3) { area.along = {ends[0].start, ends[1].start, ends[0].goal}; area.wide = k % 8 == 3; }
        const std::vector<SpaceCell> goals{ends[0].goal, ends[1].goal};
        std::vector<SpaceCell> cells;
        for (int i = 0; i < 2000; ++i) cells.push_back(space.any(r));
        for (const SpaceStep& step : spaceField(space.cells, goals, area, cells)) { fields.add(step.cost); fields.add(step.next); fields.add(step.join); }
        std::vector<SpaceEnds> lines;
        for (int i = 0; i < 400; ++i) lines.push_back({space.any(r), space.any(r)});
        for (uint8_t sees : spaceSight(space.cells, lines)) sights.add(sees);
        for (const SpaceRoom& room : spaceRooms(space.cells)) {
            rooms.add(room.brick);
            rooms.add(room.free);
            for (uint32_t x : room.doors) rooms.add(x);
            for (uint32_t x : room.first) rooms.add(x);
            for (const auto& out : room.outs) { rooms.add(out.to); rooms.add(out.cost); }
            for (uint32_t x : room.costs) rooms.add(x);
        }
    }
    const std::array<uint64_t, 9> got{ways[0].value, ways[1].value, ways[2].value, ways[3].value, ways[4].value, fields.value, pulls.value, sights.value, rooms.value};
    const std::array<uint64_t, 9> want{0x82e690771d3280d7, 0xe1428656e91ce98a, 0x6851e0cea076e910, 0x071a2bbcc9248e5b, 0x071a2bbcc9248e5b, 0xb2aa19b6cf57d50a, 0x6bb857676d6404ec, 0x8db8b14b1e01dca2, 0x5c49f000a656166d};
    const char* names[] = {"cheapest", "free", "lazy", "regions", "regions exact", "field", "pull", "sight", "rooms"};
    for (size_t i = 0; i < got.size(); ++i) {
        if (got[i] == want[i]) continue;
        ++failures;
        std::printf("FAIL %s: %016llx\n", names[i], (unsigned long long)got[i]);
    }

#ifndef NEMI_OLD_WAYS
    SpaceCells sky;
    sky.width = sky.height = sky.depth = 1 << 20;
    const SpaceWay far = spaceWay(sky, SpaceSearch::Regions, {10, 20, 30}, {1010, 520, 330});
    check(far.reached && far.cost >= 12900 && far.cost < 13200, "a long way through nothing");
    check(spaceWay(sky, SpaceSearch::Free, {0, 0, 0}, {30, 40, 0}).cost == 500, "a straight way");
    const std::vector<SpaceCell> goal{{0, 0, 0}};
    check(spaceField(sky, goal, {-1, {}, 0, 10}, goal).empty(), "a field that needs too many bricks");
    check(spaceWays(sky, SpaceSearch::Cheapest, {}).empty(), "no question");

    SpaceCells wrong = sky;
    wrong.width = 0;
    check(refused([&] { spaceWay(wrong, SpaceSearch::Cheapest, {}, {}); }), "a space without cells");
    wrong = sky;
    wrong.bricks.push_back({});
    check(refused([&] { spaceWay(wrong, SpaceSearch::Cheapest, {}, {}); }), "a brick without cells");
    wrong = sky;
    wrong.joins.push_back({0, 0, 0, -1, 0, 0, 5, 1, 1, 0});
    check(refused([&] { spaceWay(wrong, SpaceSearch::Cheapest, {}, {}); }), "a join that leads outside");
    check(refused([&] { spaceSight(SpaceCells{}, {}); }), "lines in no space");
#endif

    if (!failures) std::printf("space ways PASS\n");
    return failures != 0;
}
