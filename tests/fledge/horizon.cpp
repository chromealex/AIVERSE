// Forests and ground far away (engine/fledge/horizon.fdg) through bakeHorizon: pictures, cards and the net of the ground are compared with digests of
// the C++ that was here before, to the bit.
#include "engine/world/TerraWeaveHorizon.h"
#include <cstdio>

using namespace nemi::terraweave;

namespace {
uint64_t sum = 0;
int bad = 0;

template <class... T> void add(T... v) { ((sum = (sum ^ uint64_t(v)) * 1099511628211ull, sum ^= sum >> 29), ...); }
void add(const HorizonBake& b) {
    add(b.originXcm, b.originZcm, b.sideCm, b.atlasWidth, b.clusters.size(), b.terrainVertices.size(), b.nearOwnedQuads.size());
    for (const uint8_t v : b.atlasRgba) add(v);
    for (const auto& c : b.clusters)
        add(c.centerXcm, c.centerZcm, c.tileSizeCm, c.bottomCm, c.topCm, c.atlasX, c.atlasY, c.atlasSideX, c.atlasSideY, c.atlasSize, c.coverage);
    for (const auto& v : b.terrainVertices) add(v.xCm, v.zCm, v.heightCm, v.colorRgba, v.slopeXPermille, v.slopeZPermille);
    for (const uint8_t v : b.nearOwnedQuads) add(v);
}
void done(const char* what, uint64_t expected) {
    if (sum != expected) std::printf("%s: 0x%016llx\n", what, static_cast<unsigned long long>(sum)), ++bad;
    sum = 0;
}

TerrainSettings terrain() {
    TerrainSettings t;
    t.seed = 77;
    t.reliefCm = 9000;
    t.basePeriodCm = 90000;
    return t;
}

void generated(const char* what, HorizonQualityPreset quality, uint64_t expected) {
    const auto settings = horizonSettingsForQuality(quality);
    BiomeSettings air;
    air.climatePeriodCm = 200000;
    for (const int64_t at : {int64_t(6400), int64_t(-1234567), int64_t(-300123456)}) add(bakeHorizon(terrain(), air, settings, at, -at / 3));
    done(what, expected);
}

HorizonSurfaceSources authored(int32_t lift) {
    HorizonSurfaceSources s;
    s.heightAtCm = [lift](int64_t x, int64_t z) { return int32_t((x / 700 + z / 900) % 4000) + (x > 0 && x < 60000 && z > 0 && z < 60000 ? lift : 0); };
    s.biomeAt = [](int64_t x, int64_t z) { return Biome(((x / 40000 + z / 70000) % 7 + 7) % 7); };
    s.allowsCanopyAt = [](int64_t x, int64_t) { return x / 3000 % 5 != 0; };
    s.ownsNearTerrainRect = [](int64_t x0, int64_t z0, int64_t x1, int64_t z1) { return x0 > -200000 && x1 < 200000 && z0 > -200000 && z1 < 300000; };
    s.phenology = {.broadleafCoverPermille = 600, .evergreenCoverPermille = 950, .tintRPermille = 1900, .tintGPermille = 900, .tintBPermille = 700};
    return s;
}

void changed() {
    const auto settings = horizonSettingsForQuality(HorizonQualityPreset::High);
    const auto before = authored(0), after = authored(900);
    const auto first = bakeHorizon(terrain(), {}, settings, 6400, 6400, &before);
    add(first);
    const RectCm edit{0, 0, 60000, 60000};
    const auto part = bakeHorizon(terrain(), {}, settings, 6400, 6400, &after, &first, {&edit, 1});
    add(part);
    const uint64_t both = sum;
    sum = 0, add(first), add(bakeHorizon(terrain(), {}, settings, 6400, 6400, &after));
    if (sum != both) std::puts("a part drawn again differs from all drawn again"), ++bad;
    done("changed", 0xb4387487a91f223dull);
}
} // namespace

int main() {
    generated("minimal", HorizonQualityPreset::Minimal, 0x33f150a8a5574ee8ull);
    generated("mobile", HorizonQualityPreset::Mobile, 0x2bfac55c79fe15fdull);
    generated("balanced", HorizonQualityPreset::Balanced, 0x92ba93f2a23593daull);
    generated("high", HorizonQualityPreset::High, 0xffcb7d894dfa91b6ull);
    changed();
    if (!bad) std::puts("ok");
    return bad != 0;
}
