// Generated landscapes (engine/fledge/land.fdg, mountains.fdg, globe.fdg) through engine/world/TerraWeave*.h, compared with digests of the C++ that
// was here before, to the bit.
#include "engine/world/TerraWeaveAlpine.h"
#include "engine/world/TerraWeaveHeightmap.h"
#include "engine/world/TerraWeaveSphere.h"
#include <cstdio>

using namespace nemi::terraweave;

namespace {
uint64_t state = 1, sum = 0;
int bad = 0;

uint64_t next() {
    uint64_t z = state += 0x9e3779b97f4a7c15ull;
    z = (z ^ z >> 30) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ z >> 27) * 0x94d049bb133111ebull;
    return z ^ z >> 31;
}
int64_t whole(int64_t low, int64_t high) { return low + int64_t(next() % uint64_t(high - low + 1)); }
int32_t some(int32_t low, int32_t high) { return int32_t(whole(low, high)); }

template <class... T> void add(T... v) { ((sum = (sum ^ uint64_t(v)) * 1099511628211ull, sum ^= sum >> 29), ...); }
void done(const char* what, uint64_t expected) {
    if (sum != expected) std::printf("%s: 0x%016llx\n", what, static_cast<unsigned long long>(sum)), ++bad;
    state = 1, sum = 0;
}

TerrainSettings terrain(int32_t relief) {
    TerrainSettings t;
    t.seed = next();
    t.baseHeightCm = some(-50000, 50000);
    t.reliefCm = some(0, relief);
    t.basePeriodCm = some(1, 90000);
    t.octaves = uint32_t(some(1, 12));
    return t;
}
BiomeSettings biomes() {
    BiomeSettings b;
    b.seed = next();
    b.seaLevelCm = some(-90000, 20000);
    b.baseTemperature = some(0, 1000);
    b.baseHumidity = some(0, 1000);
    b.climatePeriodCm = some(1, 90000);
    b.variation = some(0, 1000);
    b.lapsePer100m = some(0, 300);
    return b;
}
std::vector<FoliageSpecies> species() {
    std::vector<FoliageSpecies> out;
    for (int i = 0; i < 6; ++i) {
        FoliageSpecies s;
        s.id = uint32_t(some(0, 1000000));
        s.biomeMask = uint32_t(some(1, 127));
        s.weight = uint32_t(some(1, 9));
        s.minHeightCm = some(-90000, 0);
        s.maxHeightCm = some(0, 90000);
        s.maxSlopePermille = some(100, 3000);
        s.scaleMinPermille = uint32_t(some(500, 1000));
        s.scaleMaxPermille = uint32_t(some(1000, 1500));
        s.minAgeTicks = uint64_t(some(0, 1000));
        s.maxAgeTicks = uint64_t(some(1000, 100000));
        s.matureTicks = 77;
        s.nutrientsPermille = uint32_t(some(0, 1000));
        out.push_back(s);
    }
    return out;
}
void add(ClimateSample c) { add(c.temperature, c.humidity, c.biome); }

void places() {
    for (int i = 0; i < 20000; ++i) {
        const int64_t far = i % 3 ? 1000000 : kWorldLimitCm - 1000, x = whole(-far, far), z = whole(-far, far);
        const auto t = terrain(400000);
        add(heightAtCm(t, x, z));
        add(slopePermilleAt(t, x, z, 1 + i % 700));
        add(climateAt(t, biomes(), x, z));
    }
    done("places", 0x76dfe44434cc4be3ull);
}

void pieces() {
    for (int i = 0; i < 20; ++i) {
        const auto t = terrain(20000);
        const auto b = biomes();
        const auto piece = generateChunk(t, b, {i - 10, 3 * i}, 32, 100);
        for (const int32_t h : piece.heightsCm) add(h);
        for (const Biome k : piece.biomes) add(k);
        ScatterSettings s;
        s.seed = next();
        s.spacingCm = 200 + i * 20;
        s.densityPermille = uint32_t(i * 50);
        const int64_t x = whole(-90000, 90000), z = whole(-90000, 90000);
        for (const auto& p : scatter(t, b, s, {x, z, x + 20000, z + 15000}, species(), {{x + 1000, z, x + 9000, z + 4000}}))
            add(p.key, p.speciesId, p.xCm, p.zCm, p.heightCm, p.yawMilliDegrees, p.scalePermille, p.ageTicks, p.matureTicks, p.nutrientsPermille);
        auto low = t;
        low.baseHeightCm = 0;
        for (const int16_t c : generateLegacyCorners(low, 40, 30, {i * 1000, -5, 90})) add(c);
    }
    done("pieces", 0x828cfa98798bf63dull);
}

void mountains() {
    std::vector<AlpinePeak> peaks;
    for (int i = 0; i < 12; ++i) {
        AlpinePeak p;
        p.xCm = whole(-90000, 90000);
        p.zCm = whole(-90000, 90000);
        p.radiusXcm = some(1000, 100000);
        p.radiusZcm = some(1000, 100000);
        p.heightCm = some(0, 100000);
        p.shearPermille = some(-1000, 1000);
        p.morphology = AlpineMorphology(i % 3);
        peaks.push_back(p);
    }
    for (int i = 0; i < 20000; ++i) {
        const auto t = terrain(400000);
        const int64_t x = whole(-150000, 150000), z = whole(-150000, 150000);
        add(alpineHeightCm(t, peaks, x, z, i % 2 ? 0 : i % 9000, 100 + i));
    }
    done("mountains", 0x7663346164f3b048ull);
}

void globe() {
    const auto kinds = species();
    for (int i = 0; i < 20000; ++i) {
        SphereSettings s;
        s.radiusCm = whole(1, 1000000);
        s.polarCooling = i % 1000;
        const int64_t dx = whole(-65536, 65536), dy = whole(-65536, 65536), dz = whole(-65536, 65536);
        const auto p = spherePoint(s, dx, dy, dz);
        const auto t = terrain(400000);
        const auto b = biomes();
        add(heightAtSphere(t, p));
        add(climateAtSphere(s, b, p, t.baseHeightCm));
        const auto plant = placeOnSphere(s, b, p, t.baseHeightCm, i % 2500, t.seed, 900, kinds);
        add(plant.species, plant.yawMilliDegrees, plant.scalePermille, plant.offsetU, plant.offsetV, plant.biome);
    }
    done("globe", 0x179bc05b1d02f427ull);
}
} // namespace

int main() {
    places();
    pieces();
    mountains();
    globe();
    if (!bad) std::puts("ok");
    return bad != 0;
}
