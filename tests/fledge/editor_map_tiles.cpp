// Squares of a map layer in a shared document (apps/editor/fledge/MapTiles.h). tests/collab has whole maps.
#include "apps/editor/fledge/MapTiles.h"
#include <cstdio>
using namespace nemi::fledge;

static int failed = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failed;
}

int main() {
    const GridShape shape{70, 40, 2};
    std::vector<uint8_t> cells(70 * 40 * 2, 0xff);
    check(mapTiles(shape, cells, {}, 0xff).empty(), "only usual cells");
    cells[(33 * 70 + 69) * 2] = 5;
    cells[0] = 1;
    const auto all = mapTiles(shape, cells, {}, 0xff);
    check(all.size() == 2 && all[0].name == "0_0" && all[1].name == "2_1", "changed squares");
    check(all.size() == 2 && all[1].text.size() == (6 * 2 * 8 + 2) / 3 * 4, "a square at the edge is smaller");
    std::vector<uint8_t> back(cells.size(), 0xff);
    check(putMapTiles(shape, back, all).empty() && back == cells, "there and back");

    auto next = cells;
    next[2] = 7;
    const auto some = mapTiles(shape, next, cells, 0xff);
    check(some.size() == 2 && !some[0].text.empty() && some[0].text != all[0].text && some[1].text.empty(), "since the last time");
    next.assign(next.size(), 0xff);
    check(mapTiles(shape, next, cells, 0xff).empty(), "cleared");

    check(mapGridFits(70, 40, 2, 255) && !mapGridFits(0, 40, 2, 0) && !mapGridFits(70, 40, 2, 256) && !mapGridFits(1ll << 40, 1ll << 40, 1, 0), "shapes");
    for (const auto& [name, text] : std::vector<std::pair<std::string, std::string>>{
             {"0", all[0].text}, {"3_0", all[0].text}, {"0_-1", all[0].text}, {"0_0", "AAAA"}, {"0_0", "*"}, {"2_1", all[0].text}}) {
        const std::vector<MapTile> wrong{{name, text}};
        check(!putMapTiles(shape, back, wrong).empty(), name.c_str());
    }
    if (!failed) std::puts("ok");
    return failed != 0;
}
