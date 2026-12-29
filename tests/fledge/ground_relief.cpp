// The materials of the ground (engine/world/TerrainControlMap.h): words of cells while they are painted, their pictures near the camera and far
// away, the places of textures, and the relief that the textures give the ground. The digests are those of the C++ that was here before;
// --print shows them.
#include "engine/fledge/generated/nemi_fdg.h"
#include "engine/render/TerrainControlFarPages.h"
#include "engine/render/TerrainControlMaterial.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <random>

using namespace nemi::terrain;
using namespace nemi::render;

namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void bytes(const void* data, size_t size) {
        for (size_t i = 0; i < size; ++i) value = (value ^ static_cast<const uint8_t*>(data)[i]) * 1099511628211ull;
    }
    template <class T> void add(const T& v) { bytes(&v, sizeof v); }
};
std::mt19937_64 random_(11);
int64_t any(int64_t a, int64_t b) { return a + int64_t(random_() % uint64_t(b - a + 1)); }

constexpr uint8_t kSlots[] = {0, 5, 17, 31};
TerrainMaterialPalette palette() {
    TerrainMaterialPalette p;
    p[0] = TerrainMaterialSlot{"terrain-pbr/soil", 800};
    p[5] = TerrainMaterialSlot{"terrain-pbr/sand", 333};
    p[17] = TerrainMaterialSlot{"terrain-pbr/rock", 1600};
    p[31] = TerrainMaterialSlot{"terrain-pbr/grass", 80};
    return p;
}
uint32_t word() {
    TerrainControlFields f{};
    f.base = kSlots[any(0, 3)];
    f.overlay = kSlots[any(0, 3)];
    f.blend = uint8_t(any(0, 255));
    f.rotation = uint8_t(any(0, 15));
    f.scale = uint8_t(any(0, 7));
    f.noDetile = any(0, 1) == 1;
    return packTerrainControl(f);
}

uint64_t words() {
    Digest digest;
    for (int round = 0; round < 12; ++round) {
        const uint32_t spacing[] = {10, 100, 400};
        TerrainControlMap map(spacing[round % 3], palette(), packTerrainControl({0, 0, 0, 0, 3, false}));
        int64_t x = any(-2000000, 2000000);
        int64_t z = any(-2000000, 2000000);
        std::optional<TerrainControlWindow> near;
        std::optional<TerrainControlFarWindow> far;
        for (int step = 0; step < 12; ++step) {
            const auto middle = map.cellAt(x, z);
            std::vector<TerrainControlEdit> edits;
            for (int64_t i = any(0, 60); i > 0; --i) {
                TerrainControlCell cell{};
                cell.x = int32_t(middle.x + any(-70, 70));
                cell.z = int32_t(middle.z + any(-70, 70));
                if (std::any_of(edits.begin(), edits.end(), [&](const auto& e) { return e.cell == cell; })) continue;
                const uint32_t after = any(0, 3) ? word() : map.defaultWord();
                edits.push_back({cell, map.wordAt(cell), after});
            }
            const auto change = map.apply(edits, map.stamp());
            for (const auto& e : change.edits) { digest.add(e.cell.x); digest.add(e.cell.z); digest.add(e.after); }
            x += any(-3000, 3000);
            z += any(-3000, 3000);
            const auto window = planTerrainControlWindow(map, x, z, 64);
            const auto batch = prepareTerrainControlBatch(map, window, near);
            if (batch) {
                for (const auto& r : batch->regions) { digest.add(r.x); digest.add(r.z); digest.add(r.width); digest.add(r.height); }
                digest.bytes(batch->bytes.data(), batch->bytes.size());
            }
            near = window;
            const auto distant = planTerrainControlFarWindow(map, x, z, 5);
            const auto pages = prepareTerrainControlFarBatch(map, distant, far);
            if (pages) {
                for (const auto& p : pages->pages) { digest.add(p.level); digest.add(p.page.x); digest.add(p.page.z); }
                digest.bytes(pages->bytes.data(), pages->bytes.size());
            }
            far = distant;
        }
        const auto saved = map.snapshot();
        for (const auto& [cell, value] : saved.overrides) { digest.add(cell.x); digest.add(cell.z); digest.add(value); }
    }
    return digest.value;
}

uint64_t places() {
    Digest digest;
    for (int i = 0; i < 5000; ++i) {
        const auto repeat = uint32_t(any(1, 5000));
        const auto turn = uint8_t(any(0, 15));
        const auto size = uint8_t(any(0, 7));
        const int64_t x = any(-1000000000, 1000000000);
        const int64_t z = any(-100000, 100000);
        const auto t = terrainControlUvTransform(repeat, turn, size, x, z);
        digest.add(t.rowX);
        digest.add(t.rowZ);
        digest.add(t.detilePatch);
        digest.add(t.detilePhase);
        digest.add(terrainControlDetileHash(int32_t(x), int32_t(z), turn));
    }
    return digest.value;
}

// A ground whose only material is a bright picture rises by its amplitude, and not at the edges of its ring.
bool relief() {
    std::string picture(4, char(255));
    std::string half(1, char(255));
    fl_str pictures[] = {{picture.data(), 4}, {half.data(), 1}};
    float most[32] = {0.25f};
    int32_t first[33] = {}, sizes[] = {2, 2, 1, 1}, repeats[32] = {800};
    std::fill(first + 1, first + 33, 2);
    if (!nemi_fdg_relief_good({most, 32}, {first, 33}, {sizes, 4}, {pictures, 2}, 1, true)) return false;
    if (nemi_fdg_relief_good({most, 32}, {first, 33}, {sizes, 4}, {pictures, 2}, 2, true)) return false;
    float heights[] = {0.25f, 0.25f, 0.25f, 0.25f};
    if (!nemi_fdg_relief_same(pictures[0], {heights, 4}, 0.25f)) return false;
    heights[2] = 0.2f;
    return !nemi_fdg_relief_same(pictures[0], {heights, 4}, 0.25f);
}
} // namespace

int main(int argc, char** argv) {
    const uint64_t got[] = {words(), places()};
    const uint64_t want[] = {0x59b767b5b3274758ull, 0xb92e756267c8b182ull};
    if (argc > 1 && !std::strcmp(argv[1], "--print")) {
        for (const uint64_t v : got) std::printf("0x%016llxull, ", (unsigned long long)v);
        std::puts("");
        return 0;
    }
    bool ok = relief();
    if (!ok) std::puts("FAIL: relief");
    const char* names[] = {"words", "places"};
    for (int i = 0; i < 2; ++i)
        if (got[i] != want[i]) { std::printf("FAIL: %s 0x%016llx\n", names[i], (unsigned long long)got[i]); ok = false; }
    if (ok) std::puts("PASS ground_relief");
    return ok ? 0 : 1;
}
