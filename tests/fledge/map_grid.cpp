// The ways of the map grid (engine/nav/MapGrid.h over engine/fledge/MapWays.h) on random maps, flat and on bodies in
// space, while cells change: rooms, ways for one body, fields for many, requests over ticks, long ways over tiles. The
// digests are those of the C++ that was here before; --print shows them.
#include "engine/nav/MapGrid.h"
#include <cstdio>
#include <cstring>
#include <random>

using namespace nemi;
using namespace nemi::game;

namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(uint64_t v) { value = (value ^ v) * 1099511628211ull; }
    void add(const std::vector<Vec3>& points) {
        add(points.size());
        for (const Vec3& p : points) { add(uint64_t(q16(p.x))); add(uint64_t(q16(p.y))); add(uint64_t(q16(p.z))); }
    }
};

struct Scene {
    std::mt19937 random;
    MapGrid grid;
    Digest digest;
    int number;

    Scene(int scene, bool space) : random(uint32_t(scene * 7919 + 1)), number(scene) { space ? bodies() : flat(); }
    int any(int n) { return int(random() % uint32_t(n)); }

    void flat() {
        const bool large = number % 5 == 0;
        const int w = 8 + any(large ? 250 : 80), h = 8 + any(large ? 200 : 80);
        grid.init(w, h);
        if (number % 3 == 0) grid.hpaMinCells = 1;
        const int walls = any(40), hills = any(3) ? w * h / 60 : 0;
        for (auto& f : grid.flags) {
            if (any(100) < walls) { f = any(3) ? 0 : uint8_t(kCellWater); continue; }
            f = kCellGround;
            if (any(12) == 0) f |= kCellRock;
            if (any(9) == 0) f |= kCellWater;
        }
        for (int k = 0; k < hills; ++k) {
            const int x0 = any(w), y0 = any(h), x1 = std::min(w, x0 + 2 + any(9)), y1 = std::min(h, y0 + 2 + any(9)), level = any(4);
            for (int y = y0; y < y1; ++y)
                for (int x = x0; x < x1; ++x) {
                    grid.level[size_t(y * w + x)] = int8_t(level);
                    if (any(8) == 0) grid.flags[size_t(y * w + x)] |= kCellRamp;
                }
        }
        if (number % 7 == 3) {
            grid.corner.resize(size_t((w + 1) * (h + 1)));
            for (auto& c : grid.corner) c = int16_t(any(20));
            grid.enableHeightfield(Real::fromInt(1));
            grid.slopeLimit[0] = uint16_t(100 + any(300));
            for (int k = 1; k < 16; ++k) grid.slopeLimit[k] = uint16_t(40 * k);
        }
        grid.pathMode = number % 11 == 4 ? 1 : number % 11 == 5 ? 2 : 0;
        grid.blockedGoalNearest = number % 2;
        grid.airSolid = number % 4 == 0;
    }

    void bodies() {
        auto surface = std::make_shared<Surface>();
        const int count = 1 + any(2);
        for (int b = 0; b < count; ++b) {
            BodyDef d;
            d.id = "b" + std::to_string(b);
            d.radius = Real::fromInt(10 + any(30));
            d.faceSize = number % 4 == 0 ? 17 + any(50) : 4 + any(30);
            surface->bodies.push_back(d);
        }
        surface->build();
        grid.init(surface->W, surface->H);
        grid.surf = surface;
        grid.sphereHpaMinCells = number % 2 ? 1 : 6 * 20 * 20;
        const int walls = any(35);
        for (size_t i = 0; i < grid.flags.size(); ++i) {
            grid.flags[i] = 0;
            if (!real(int(i)) || any(100) < walls) continue;
            grid.flags[i] = kCellGround;
            if (any(9) == 0) grid.flags[i] |= kCellWater;
            if (number % 3 != 0 || any(20) != 0) continue;
            grid.level[i] = int8_t(any(2));
            if (any(3) == 0) grid.flags[i] |= kCellRamp;
        }
    }

    bool real(int cell) const {
        int body, face, x, y;
        return !grid.surf || grid.surf->cellFace(cell, body, face, x, y);
    }
    int cell() {
        for (;;) { const int c = any(grid.w * grid.h); if (real(c)) return c; }
    }
    Vec3 place() {
        const int c = cell();
        if (grid.surf) return grid.surf->cellCenter(c);
        const int dx = any(90) - 45, dz = any(90) - 45;
        return grid.cellCenter(c % grid.w, c / grid.w) + Vec3{Real::fromRatio(dx, 100), Real{}, Real::fromRatio(dz, 100)};
    }
    uint8_t layer() {
        constexpr uint8_t layers[] = {1, 1, 4, 5, 2, 9, 1 | 32};
        return layers[any(7)];
    }

    void ways() {
        std::vector<Vec3> way;
        for (int k = 0; k < 30; ++k) {
            const Vec3 from = place(), to = place();
            const uint8_t on = layer();
            const int most = any(5) ? 40000 : any(300), clear = any(4);
            const bool soft = any(2) != 0;
            digest.add(grid.findPath(from, to, on, way, most, clear, soft));
            digest.add(way);
        }
    }
    void fields(uint32_t tick) {
        std::vector<Vec3> way;
        for (int k = 0; k < 5; ++k) {
            const Vec3 goal = place();
            const int spread = any(4), clear = any(3);
            const int field = grid.flowAcquire(goal, spread, layer(), clear, tick);
            digest.add(uint64_t(field));
            if (field < 0) continue;
            for (int q = 0; q < 50; ++q) {
                const int c = cell();
                digest.add(grid.flowValue(field, c));
                digest.add(uint64_t(grid.flowDir(field, c)));
            }
            for (int q = 0; q < 10; ++q) {
                bool arrived = false;
                const Vec3 from = place(), to = place();
                digest.add(grid.flowSteer(field, from, to, way, arrived));
                digest.add(arrived);
                digest.add(way);
            }
        }
    }
    void requests(uint64_t tick) {
        for (int k = 0; k < 12; ++k) {
            const Vec3 from = place(), to = place();
            const int important = any(3), most = any(6) ? 40000 : 200, clear = any(3);
            grid.requestPath(from, to, 1, important, tick, most, clear, any(2) != 0);
        }
        for (uint64_t t = 0; t < 8; ++t)
            for (const auto& done : grid.servePathRequests(tick + t)) { digest.add(done.id); digest.add(done.result); }
    }
    void tiles() {
        grid.prepareHpaSphere(1);
        digest.add(grid.hpaSphereDigest(1));
        std::vector<int> cells;
        for (int k = 0; k < 4; ++k) {
            const int from = cell(), to = cell();
            if (grid.surf->bodyOfCell(from) != grid.surf->bodyOfCell(to)) continue;
            for (const bool far : {false, true}) {
                digest.add(grid.sphereCellPath(from, to, 1, far, cells));
                for (int c : cells) digest.add(uint64_t(c));
            }
        }
    }
    void change() {
        for (int k = 0; k < 5; ++k) {
            const int c = cell(), x = c % grid.w, y = c / grid.w;
            if (any(2)) {
                const int width = 1 + any(4), height = 1 + any(4);
                grid.block(x, y, width, height, any(3) ? 1 : 0);
            } else {
                grid.flags[size_t(c)] ^= kCellGround;
                grid.cellChanged(x, y);
            }
        }
        grid.flowResetRefs();
        grid.flowHousekeeping();
    }

    uint64_t play() {
        for (uint32_t round = 0; round < 4; ++round) {
            grid.updateClearance();
            for (uint8_t v : grid.clearance) digest.add(v);
            if (round & 1) for (int k = 0; k < grid.w * grid.h / 20 + 1; ++k) { const int x = any(grid.w), y = any(grid.h); grid.markSoft(x, y); }
            else grid.clearSoft();
            ways();
            fields(round);
            grid.surf ? tiles() : requests(round * 10);
            change();
            if (round == 2 && number % 5 == 1) grid.invalidatePathing();
        }
        return digest.value;
    }
};
} // namespace

int main(int argc, char** argv) {
    const bool print = argc > 1 && std::strcmp(argv[1], "--print") == 0;
    constexpr uint64_t before[2] = {0x7794ba2411f5b3b9ull, 0xb7fe3fd79ca12479ull};
    int failed = 0;
    for (const bool space : {false, true}) {
        Digest all;
        for (int scene = 0; scene < (space ? 14 : 36); ++scene) all.add(Scene(scene, space).play());
        if (print) std::printf("%s 0x%016llxull\n", space ? "space" : "flat", static_cast<unsigned long long>(all.value));
        if (kDeterministicSimulation && all.value != before[space]) { ++failed; std::printf("FAIL %s: 0x%016llx\n", space ? "space" : "flat", static_cast<unsigned long long>(all.value)); }
    }
    std::printf("fledge_map_grid: %d failed\n", failed);
    return failed != 0;
}
