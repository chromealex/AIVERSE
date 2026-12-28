// The rectangles and portals of a navigation mesh (engine/fledge/NavRooms.h, engine/nav/NavMesh.h). The recorded results are
// those of the C++ that it took the place of.
#include "engine/nav/NavMesh.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
using namespace nemi;

static int failures = 0;
static void check(bool ok, const std::string& what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

// Up to three floors. Heights are eighths; -1 is no place to stand.
struct Board {
    int32_t w = 0, d = 0, floors = 1;
    int32_t climb = 2;
    std::vector<int32_t> height;
    std::vector<uint16_t> area;

    size_t at(int32_t x, int32_t z) const { return size_t(z) * size_t(w) + size_t(x); }
    void spans(int32_t x, int32_t z, std::vector<nav::Span>& out) const {
        for (int32_t k = 0; k < floors; ++k) {
            const int32_t h = height[at(x, z) * size_t(floors) + size_t(k)];
            if (h >= 0) out.push_back({Real::fromRatio(k * 40 + h, 8), k ? uint16_t(0) : area[at(x, z)]});
        }
    }
    int32_t level(int32_t x, int32_t z, uint32_t span) const {
        for (int32_t k = 0; k < floors; ++k) {
            const int32_t h = height[at(x, z) * size_t(floors) + size_t(k)];
            if (h >= 0 && !span--) return k * 40 + h;
        }
        return -1000;
    }
    bool link(int32_t x0, int32_t z0, uint32_t i, int32_t x1, int32_t z1, uint32_t j) const {
        return std::abs(level(x0, z0, i) - level(x1, z1, j)) <= climb;
    }
};

static Board drawn(const std::vector<std::string>& rows) {
    Board board;
    board.w = int32_t(rows[0].size());
    board.d = int32_t(rows.size());
    for (const auto& row : rows)
        for (char c : row) {
            board.height.push_back(c == '#' ? -1 : c == 'x' ? 0 : c - '0');
            board.area.push_back(c == 'x');
        }
    return board;
}

static nav::Mesh built(const Board& board, bool flat = true, int32_t tile = 16) {
    nav::Config config;
    config.width = board.w;
    config.depth = board.d;
    config.tile = tile;
    config.flat = flat;
    nav::Mesh mesh;
    check(mesh.build(board, config), "the mesh is built");
    return mesh;
}

static bool lies(const nav::Rect& r, int32_t x0, int32_t z0, int32_t x1, int32_t z1) {
    return r.x0 == x0 && r.z0 == z0 && r.x1 == x1 && r.z1 == z1;
}

static void aCorner() {
    const nav::Mesh mesh = built(drawn({"0000", "0000", "0###"}));
    check(mesh.rectCount() == 2, "two rooms");
    if (mesh.rectCount() != 2) return;
    check(lies(mesh.rect(0), 0, 0, 3, 1) && lies(mesh.rect(1), 0, 2, 0, 2), "a wide one and one below it");
    const auto &down = mesh.portals(0), &up = mesh.portals(1);
    check(down.size() == 1 && up.size() == 1, "one door, from both sides");
    if (down.size() != 1 || up.size() != 1) return;
    check(down[0].side == 3 && up[0].side == 2 && down[0].fixed == 2_fx && down[0].lo == 0_fx && down[0].hi == 1_fx, "the place of the door");
    check(down[0].solid == 3 && down[0].pushLo == 0 && down[0].pushHi == -1 && up[0].pushHi == 1, "the wall goes on at the near side of the first");
}

static void steps() {
    check(built(drawn({"0123"})).rectCount() == 4, "a flat room has one height");
    check(built(drawn({"0123"}), false).rectCount() == 1, "others hold steps");
    check(built(drawn({"0044"}), false).portals(0).empty(), "no way up a high step");
    check(built(drawn({"00xx"}), false).rectCount() == 2, "each area has its own rooms");
    check(built(drawn({"000000"}), true, 2).rectCount() == 3, "rooms end with the tile");
    check(built(drawn({"##", "##"})).rectCount() == 0, "no rooms in a wall");
}

struct Random {
    uint64_t state;
    uint32_t below(uint32_t n) {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return uint32_t(state >> 11) % n;
    }
};

static void recorded() {
    uint64_t all = 0;
    for (uint32_t seed = 1; seed <= 30; ++seed) {
        Random random{seed * 0x9e3779b97f4a7c15ull};
        Board board;
        board.w = 1 + int32_t(random.below(80));
        board.d = 1 + int32_t(random.below(80));
        board.floors = 1 + int32_t(seed % 3);
        board.climb = seed % 5 ? 2 : 40;
        const uint32_t rough = random.below(30), holes = 2 + random.below(40);
        const auto roll = [&] { return !random.below(holes) ? -1 : random.below(100) < rough ? int32_t(random.below(6)) : 0; };
        for (int32_t i = 0; i < board.w * board.d; ++i) {
            for (int32_t k = 0; k < board.floors; ++k) board.height.push_back(roll());
            board.area.push_back(uint16_t(i / 200 % 3 == 2));
        }
        nav::Config config;
        config.width = board.w;
        config.depth = board.d;
        config.tile = seed % 4 ? 16 : 7;
        config.originX = Real::fromRatio(seed, 3);
        config.cell = Real::fromRatio(1 + seed % 3, 3);
        config.flat = seed % 2;
        if (seed % 6 == 0) config.maxRectRatio = Real::fromRatio(3, 10);
        nav::Mesh mesh;
        check(mesh.build(board, config), "the mesh is built");
        all = all * 1099511628211ull ^ mesh.digest();
        for (int change = 0; change < 5; ++change) {
            const int32_t x = int32_t(random.below(uint32_t(board.w))), z = int32_t(random.below(uint32_t(board.d)));
            board.height[board.at(x, z) * size_t(board.floors)] = roll();
            mesh.markDirty(x, z, x, z);
            check(mesh.refresh(board), "the mesh follows a change");
            all = all * 1099511628211ull ^ mesh.digest();
        }
        nav::Mesh fresh;
        check(fresh.build(board, config) && fresh.digest() == mesh.digest(), "a new mesh is the same as one that followed the changes");
    }
    if (!kDeterministicSimulation) return;
    if (all != 0xcb2beb9eecb1ba9dull) std::fprintf(stderr, "meshes 0x%llx\n", (unsigned long long)all);
    check(all == 0xcb2beb9eecb1ba9dull, "the recorded meshes");
}

int main() {
    aCorner();
    steps();
    recorded();
    if (failures) return 1;
    std::puts("nav rooms tests OK");
}
