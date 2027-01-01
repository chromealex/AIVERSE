// Brushes for ground and things strewn over it (engine/fledge/ground_brush.fdg behind engine/world/TerrainBrush.h and TerrainScatter.h). The
// digests are those of the C++ before. Prints times with an argument.
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include "engine/world/TerrainBrush.h"
#include "engine/world/TerrainScatter.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <stdexcept>

using namespace nemi;
namespace tb = world::terrain_brush;
namespace ts = world::terrain_scatter;
namespace {
int failed = 0;
template <class T> void add(uint64_t& h, const std::vector<T>& list) { h = fnv1a64(reinterpret_cast<const uint8_t*>(list.data()), list.size() * sizeof(T), h); }
void add(uint64_t& h, const tb::Rect& r) { add(h, std::vector<int>{r.i0, r.j0, r.i1, r.j1}); }
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s %016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected %016llx\n", what, (unsigned long long)wanted), ++failed;
}
float number(Random& r, float low, float high) { return low + (high - low) * float(r.below(100001)) / 100000.0f; }
template <class F> double seconds(const F& f) {
    double best = 1e9;
    for (int i = 0; i < 9; ++i) {
        const auto t = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count());
    }
    return best;
}
} // namespace

int main(int argc, char**) {
    Random r(5);
    uint64_t dabs = kFnv64Offset, paints = kFnv64Offset, stamps = kFnv64Offset, strewn = kFnv64Offset;
    for (const char* n : {"crater", "mesa", "dunes", "rocks", "other"}) add(stamps, tb::builtinStamp(n, 77 + uint32_t(n[0])));
    const auto stamp = tb::builtinStamp("dunes", 5);
    for (int round = 0; round < 400; ++round) {
        const int k = 1 + int(r.below(5)), sw = 1 + int(r.below(90)), sh = 1 + int(r.below(90));
        std::vector<int16_t> grid(size_t(sw) * size_t(sh));
        std::vector<uint8_t> splat(grid.size() * 4);
        const bool wild = r.below(8) == 0;
        for (auto& v : grid) v = int16_t(int(r.below(wild ? 65536 : 400)) - (wild ? 32768 : 200));
        for (auto& v : splat) v = uint8_t(r.below(256));
        const tb::Stamp image{stamp.data(), 64, 64};
        for (int i = 0; i < 12; ++i) {
            tb::Dab d;
            d.op = tb::Op(r.below(8));
            const float w = float(sw) / float(k), h = float(sh) / float(k);
            d.x = number(r, -2, w + 2), d.z = number(r, -2, h + 2), d.radius = number(r, 0, 6), d.strength = number(r, -1, wild ? 3000.0f : 3.0f);
            d.hardness = number(r, 0, 1), d.angle = number(r, -3, 3), d.seed = r.below(1u << 31) * 2;
            const auto touched = tb::applyDab({grid.data(), sw, sh, k}, d, r.below(9) ? &image : nullptr);
            if (!touched.empty()) add(dabs, touched);
            add(dabs, grid);
            add(paints, tb::paintSplat({splat.data(), sw, sh, k}, d.x, d.z, d.radius, int(r.below(6)) - 1, number(r, -0.5f, 1.5f), d.hardness));
            add(paints, splat);
        }
    }
    for (int round = 0; round < 300; ++round) {
        ts::Settings s;
        s.x = number(r, -100, 100), s.z = number(r, -100, 100), s.radius = number(r, -1, 30), s.densityPer100 = number(r, -1, 50), s.minSpacing = number(r, -1, 4);
        s.seed = r.below(1u << 31) * 2 + 1, s.maxSlopeDeg = r.below(2) ? 90.0f : number(r, 0, 60), s.minHeight = number(r, -9, 0), s.maxHeight = number(r, 0, 9);
        s.scaleMin = number(r, 0.5f, 1.5f), s.scaleMax = number(r, 0.5f, 1.5f), s.randomYaw = r.below(3) != 0;
        std::vector<std::pair<float, float>> there;
        for (uint32_t i = r.below(20); i-- > 0;) there.push_back({s.x + number(r, -20, 20), s.z + number(r, -20, 20)});
        add(strewn, ts::scatter(s, [](float x, float z) { return x > 110 ? std::nanf("") : 6 * std::sin(x * 0.2f) * std::cos(z * 0.13f); }, there));
    }
    same("dabs", dabs, 0xf4913a56d87feb0d), same("paints", paints, 0x676538a259499a03), same("stamps", stamps, 0xf0f7d8d83ef256d9), same("strewn", strewn, 0x71eff18fa3ae85d9);
    try {
        (void)ts::scatter({}, [](float, float) -> float { throw std::runtime_error("no ground"); });
        std::printf("FAILED: the error of the ground is lost\n"), ++failed;
    } catch (const std::runtime_error&) {}
    if (argc > 1) {
        const int side = 513;
        std::vector<int16_t> grid(size_t(side) * size_t(side));
        std::vector<uint8_t> splat(grid.size() * 4, 90);
        for (auto& v : grid) v = int16_t(r.below(600));
        const tb::Stamp image{stamp.data(), 64, 64};
        for (int op = 0; op < 8; ++op) {
            tb::Dab d;
            d.op = tb::Op(op), d.x = 64, d.z = 64, d.radius = 20, d.strength = 0.5f, d.hardness = 0.3f, d.angle = 0.4f;
            std::printf("%s %.1f us\n", std::string(tb::opName(d.op)).c_str(), 1e6 * seconds([&] { tb::applyDab({grid.data(), side, side, 4}, d, &image); }));
        }
        std::printf("paint %.1f us\n", 1e6 * seconds([&] { tb::paintSplat({splat.data(), side, side, 4}, 64, 64, 20, 1, 0.5f, 0.3f); }));
        std::printf("a stamp %.1f us\n", 1e6 * seconds([&] { (void)tb::builtinStamp("rocks", 4); }));
        ts::Settings s;
        s.radius = 20, s.densityPer100 = 20, s.minSpacing = 1.5f, s.maxSlopeDeg = 40;
        std::printf("things %.1f us\n", 1e6 * seconds([&] { (void)ts::scatter(s, [](float x, float z) { return x * 0.1f + z * 0.2f; }); }));
        tb::Dab d;
        std::printf("a small dab %.1f ns\n", 1e6 * seconds([&] { for (int i = 0; i < 1000; ++i) tb::applyDab({grid.data(), side, side, 1}, d); }));
    }
    if (failed) return 1;
    std::printf("brushes do what they did\n");
    return 0;
}
