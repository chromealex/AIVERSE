// The picture of a flat map (engine/fledge/MapPicture.h). The recorded number is that of the C++ that the Fledge code took the place of.
#include "engine/fledge/MapPicture.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <vector>

using namespace nemi::fledge;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
static float part(float from, float to) { return from + (to - from) * float(next() % 1025) / 1024; }

int main() {
    uint32_t hash = 2166136261u;
    for (int i = 0; i < 60; ++i) {
        const int columns = int(1 + next() % 90), rows = int(1 + next() % 90);
        const float left = part(0, float(columns) / 2), top = part(0, float(rows) / 2);
        const MapPart map{{left, top, float(columns), float(rows)}, {int(1 + next() % 192), int(1 + next() % 192), columns, rows}};
        std::vector<uint8_t> cells(size_t(columns * rows)), seen(cells.size()), painted;
        for (auto& c : cells) c = uint8_t(next() >> 9u);
        for (auto& s : seen) s = uint8_t((next() >> 9u) % 3);
        const int width = int(next() % 40), height = width ? 25 : 0;
        painted.resize(size_t(width * height * 4));
        for (auto& p : painted) p = uint8_t(next() >> 9u);
        std::vector<uint32_t> pixels(size_t(map.size[0]) * size_t(map.size[1]));
        mapGround(map, cells, painted, width, height, pixels);
        mapFog(map, seen, pixels);
        std::vector<MapDisc> discs;
        std::vector<uint32_t> colours;
        std::vector<uint8_t> rings;
        for (int k = 0; k < 9; ++k) {
            discs.push_back({part(-3, float(columns + 3)), part(-3, float(rows + 3)), part(.1f, 9)});
            colours.push_back(uint32_t(next() >> 9u));
            rings.push_back(uint8_t(k % 2));
        }
        mapDots(map, discs, colours, pixels);
        mapMarks(map, discs, colours, rings, pixels);
        std::array<float, 8> view;
        for (auto& v : view) v = part(-20, 110);
        mapFrame(map, view, i % 2 == 0, pixels);
        for (uint32_t p : pixels) hash = (hash ^ p) * 16777619u;
    }
    std::printf("%08x\n", hash);
    NEMI_TEST_CHECK(hash == 0xd03468ccu);
}
