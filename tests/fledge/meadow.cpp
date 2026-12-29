// Meadows (engine/fledge/meadow.fdg behind engine/world/TerraWeaveGrassSpecies.h). The digests are those of the C++ before. Prints times with
// an argument.
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include "engine/world/TerraWeaveGrassSpeciesJson.h"
#include <chrono>
#include <cstdio>

using namespace nemi;
using namespace nemi::terraweave;
namespace {
int failed = 0;
struct Digest {
    uint64_t h = kFnv64Offset;
    void add(int64_t x) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&x), sizeof x, h); }
    void add(float x) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&x), sizeof x, h); }
    void add(const GrassClump& c) { add(int64_t(c.exists)), add(c.xCm), add(c.zCm), add(int64_t(c.radiusCm)), add(int64_t(c.species)), add(int64_t(c.vigorPermille)), add(int64_t(c.hash)); }
    void add(const std::optional<GrassBladeSite>& s) {
        add(int64_t(s.has_value()));
        if (!s) return;
        add(s->xCm), add(s->zCm), add(int64_t(s->species)), add(int64_t(s->clumped)), add(int64_t(s->radialPermille));
        add(s->outwardX), add(s->outwardZ), add(int64_t(s->heightPermille)), add(int64_t(s->dryPermille)), add(int64_t(s->clumpHash));
    }
    void add(GrassRgb c) { add(int64_t(c.r)), add(int64_t(c.g)), add(int64_t(c.b)); }
    void add(const GrassSpecies& s) {
        for (uint32_t v : {s.weightPermille, s.heightCm, s.heightVariationPermille, s.halfWidthMm, s.widthVariationPermille, s.curvaturePermille, s.droopPermille,
                           s.leanPermille, s.twistPermille, s.taperPermille, s.shoulderPermille, s.segments, s.basalLeaves, s.colorJitterPermille, s.dryPermille,
                           uint32_t(s.head), s.headPermille, s.stemHeightPermille, s.headLengthMm, s.headHalfWidthMm, s.fieldAffinityPermille,
                           s.fieldTolerancePermille, s.flexPermille})
            add(int64_t(v));
        add(s.rootColor), add(s.midColor), add(s.tipColor), add(s.dryColor), add(s.headColor);
        for (char c : s.name) add(int64_t(c));
    }
    void add(const GrassMeadow& m) {
        for (const auto& s : m.species) add(s);
        const auto& c = m.clumps;
        for (uint32_t v : {c.spacingCm, c.radiusCm, c.radiusVariationPermille, c.clumpedPermille, c.gapPermille, c.mixPermille, c.centreDensityPermille,
                           c.fillHeightPermille, m.field.periodCm, m.field.densityContrastPermille, m.field.heightContrastPermille, m.field.dryPatchPermille})
            add(int64_t(v));
        add(int64_t(m.worldSeed));
    }
};
void same(const char* what, const Digest& d, uint64_t wanted) {
    std::printf("%s %016llx\n", what, (unsigned long long)d.h);
    if (d.h != wanted) std::printf("FAILED %s, expected %016llx\n", what, (unsigned long long)wanted), ++failed;
}
GrassMeadow any(Random& r) {
    static const char* const names[] = {"meadow", "lushMeadow", "dryMeadow", "pasture", "lawn", "steppe", "wetland"};
    GrassMeadow m = *grassMeadowPreset(names[r.below(7)]);
    m.worldSeed = uint64_t(r.below(1u << 30)) << 32 | r.below(1u << 30);
    m.clumps.spacingCm = 10 + r.below(591), m.clumps.radiusCm = 2 + r.below(199), m.clumps.radiusVariationPermille = r.below(901);
    m.clumps.clumpedPermille = r.below(1001), m.clumps.gapPermille = r.below(951), m.clumps.mixPermille = r.below(1001);
    m.clumps.centreDensityPermille = r.below(1001), m.clumps.fillHeightPermille = 200 + r.below(801);
    m.field = {200 + r.below(r.below(2) ? 2000 : 49801), r.below(1001), r.below(801), r.below(1001)};
    return m;
}
std::string wrong(const char* text) {
    try {
        (void)parseGrassMeadow(Json::parse(text));
    } catch (const std::exception& e) {
        return e.what();
    }
    return "none";
}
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
    Digest names, tufts, sites, errors;
    for (const auto& n : grassSpeciesPresetNames()) names.add(*grassSpeciesPreset(n));
    for (const auto& n : grassMeadowPresetNames()) names.add(*grassMeadowPreset(n));
    names.add(parseGrassMeadow(Json::parse(R"({"preset":"meadow","seed":7,"species":[{"preset":"meadowFine","weightPermille":600,"heightCm":45},
        {"name":"reed","heightCm":90,"halfWidthMm":7,"tipColor":[190,180,120],"head":"spike","headPermille":300}],"clumps":{"spacingCm":55},"field":{"dryPatchPermille":300}})")));
    same("names", names, 0x18f95cc5da21b788);
    Random r(77);
    for (int round = 0; round < 200; ++round) {
        const GrassMeadow m = any(r);
        for (int i = 0; i < 40; ++i) {
            const int64_t x = int64_t(r.below(2000001)) - 1000000, z = int64_t(r.below(2001)) - 1000;
            tufts.add(grassClumpAt(m, x / 100, z)), tufts.add(grassClumpCentre(m, z, x));
            const auto f = sampleGrassField(m, x * 100, z);
            for (uint32_t v : {f.speciesField, f.density, f.height, f.dry}) tufts.add(int64_t(v));
            tufts.add(int64_t(pickGrassSpecies(m, r.below(1001), uint64_t(r.below(1u << 30)) << 20)));
        }
        const RectCm area{-int64_t(r.below(100000)), int64_t(r.below(100000)), int64_t(r.below(3000)), 100000 + int64_t(r.below(3000))};
        for (int i = 0; i < 300; ++i) sites.add(placeMeadowBlade(m, area, terraweave::detail::mix64(uint64_t(round * 1000 + i))));
    }
    sites.add(placeMeadowBlade(any(r), {5, 5, 5, 9}, 3));
    same("tufts", tufts, 0x3ecce8489b01fb4b), same("sites", sites, 0x805d922f5536e8c5);
    for (const char* t : {R"("jungle")", R"({"species":[{"preset":"bamboo"}]})", R"({"species":[{"heightCm":900}]})", R"({"species":[{"head":"tulip"}]})",
                          R"({"species":[{"tipColor":[1,2]}]})", R"({"species":[{"weightPermille":0}]})", R"({"clumps":{"spacingCm":1}})",
                          R"({"species":[{"leaf":1}]})", R"({"preset":"meadow","field":{"periodCm":1}})", R"({"preset":"meadow","clumps":{"spacingCm":1}})"})
        for (char c : wrong(t)) errors.add(int64_t(c));
    same("errors", errors, 0x526585ae235de716);
    if (argc > 1) {
        const GrassMeadow m = *grassMeadowPreset("meadow"), s = *grassMeadowPreset("steppe");
        std::vector<uint64_t> hashes(4608);
        for (size_t i = 0; i < hashes.size(); ++i) hashes[i] = terraweave::detail::mix64(i);
        for (const auto* of : {&m, &s})
            std::printf("a patch of 4608 blades %.1f us\n", 1e6 * seconds([&] {
                std::vector<GrassBladeSite> out(hashes.size());
                placeMeadowBlades(*of, {-400, -400, 400, 400}, hashes, out);
            }));
        std::printf("one blade %.1f ns\n", 1e9 / 4608 * seconds([&] { for (uint64_t h : hashes) (void)placeMeadowBlade(m, {-400, -400, 400, 400}, h); }));
        std::printf("a tuft %.1f ns\n", 1e9 / 4608 * seconds([&] { for (uint64_t h : hashes) tufts.add(grassClumpAt(m, int64_t(h % 999), 5)); }));
        std::printf("(%llx)\n", (unsigned long long)tufts.h);
    }
    if (failed) return 1;
    std::printf("meadows are what they were\n");
    return 0;
}
