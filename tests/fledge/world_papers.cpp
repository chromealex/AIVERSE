// Papers of a world: files, walls and ground of its pieces, forest, horizon and meadows (engine/fledge/world_papers.fdg, meadow_papers.fdg), right ones
// and wrong ones, compared with digests of the C++ that was here before.
#include "engine/mechanics/world/WorldAssets.h"
#include "engine/world/TerraWeaveForestManifest.h"
#include "engine/world/TerraWeaveGrassSpeciesJson.h"
#include "engine/world/TerraWeaveHorizonManifest.h"
#include <chrono>
#include <cstdio>

using namespace nemi;
using namespace nemi::terraweave;

namespace {
constexpr bool kFixed = std::is_same_v<Real, Fixed>;
uint64_t state = 1, sum = 0;
int bad = 0;
int worked = 0, refused = 0;
double spent = 0;

uint64_t next() {
    uint64_t z = state += 0x9e3779b97f4a7c15ull;
    z = (z ^ z >> 30) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ z >> 27) * 0x94d049bb133111ebull;
    return z ^ z >> 31;
}
int64_t whole(int64_t low, int64_t high) { return low + int64_t(next() % uint64_t(high - low + 1)); }
bool rarely(int one_in) { return next() % uint64_t(one_in) == 0; }

template <class... T> void add(T... v) { ((sum = (sum ^ uint64_t(v)) * 1099511628211ull, sum ^= sum >> 29), ...); }
void addText(const std::string& s) {
    add(s.size());
    for (const char c : s) add(c);
}
void addPlace(const Vec3& v) { add(q16(v.x), q16(v.y), q16(v.z)); }
template <class F> auto timed(const F& f) {
    struct Clock {
        std::chrono::steady_clock::time_point from = std::chrono::steady_clock::now();
        ~Clock() { spent += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count(); }
    } clock;
    return f();
}
// What a call does, or its complaint.
template <class F> void attempt(const F& f) {
    try {
        f();
        ++worked;
    } catch (const JsonError& e) {
        add(1), addText(e.what()), ++refused;
    } catch (const std::invalid_argument& e) {
        add(2), addText(e.what()), ++refused;
    }
}
void done(const char* what, uint64_t expected, bool talk) {
    if (sum != expected) std::printf("%s: 0x%016llx\n", what, static_cast<unsigned long long>(sum)), ++bad;
    if (talk) std::printf("%s: %d worked, %d refused, %.1f ms\n", what, worked, refused, spent);
    state = 1, sum = 0, worked = refused = 0, spent = 0;
}

int faulty = 200; // one value in so many is wrong
std::string number(int64_t low, int64_t high) {
    if (!rarely(faulty)) return std::to_string(rarely(8) ? low : rarely(8) ? high : whole(low, high));
    const char* wrong[] = {"1.5", "\"7\"", "null", "1e2", "[]", "true", "123456789012345678901", "-1.25", "{}"};
    const int64_t which = whole(0, 10);
    return which == 9 ? std::to_string(low - 1) : which == 10 ? std::to_string(high + 1) : wrong[which];
}
// Members of an object, each left out now and then.
struct Paper {
    std::string text;
    void put(const std::string& key, const std::string& value) { text += (text.empty() ? "\"" : ",\"") + key + "\":" + value; }
    void maybe(const std::string& key, const std::string& value) {
        if (!rarely(3)) put(key, value);
    }
    void numbers(std::initializer_list<std::tuple<const char*, int64_t, int64_t>> all) {
        for (const auto& [key, low, high] : all) maybe(key, number(low, high));
    }
    std::string done() const { return "{" + text + "}"; }
};
std::string word(std::initializer_list<const char*> known) {
    if (rarely(faulty)) return rarely(2) ? "\"nobody\"" : "5";
    return "\"" + std::string(known.begin()[whole(0, int64_t(known.size()) - 1)]) + "\"";
}
std::string truth(int one_in = 2) { return rarely(faulty) ? "1" : rarely(one_in) ? "true" : "false"; }
template <class F> std::string list(int64_t count, const F& f) {
    std::string out = "[";
    for (int64_t i = 0; i < count; ++i) out += (i ? "," : "") + f(i);
    return out + "]";
}
std::string decimal(int64_t low, int64_t high) {
    if (rarely(faulty * 4)) return number(0, 1);
    const int64_t v = whole(low * 1000, high * 1000);
    char out[32];
    std::snprintf(out, sizeof out, "%s%lld.%03lld", v < 0 ? "-" : "", static_cast<long long>(std::abs(v) / 1000), static_cast<long long>(std::abs(v) % 1000));
    return out;
}

void files(int rounds) {
    faulty = 1500;
    const std::string digits = "0123456789abcdef";
    for (int round = 0; round < rounds; ++round) {
        Paper p, assets;
        if (!rarely(60)) p.put("async", truth(1));
        p.numbers({{"version", 1, 1}, {"cellSize", 16, 4096}, {"maxResidentBytes", 200000, 1 << 30}, {"maxResidentChunks", 1, 32768}, {"retryUpdates", 1, 3600},
                   {"maxStagingBytes", 200000, 1 << 30}, {"maxJobs", 1, 16}});
        const int64_t count = whole(0, 40);
        for (int64_t i = 0; i < count; ++i) {
            const char* odd[] = {"/a", "a/../b", "c:d", "a\\\\b", "", "f0"};
            std::string digest;
            for (int k = 0; k < (rarely(faulty) ? 63 : 64); ++k) digest += digits[size_t(whole(0, 15))];
            if (rarely(faulty)) digest[5] = 'G';
            assets.put(rarely(faulty) ? odd[whole(0, 5)] : "f" + std::to_string(i), "\"" + digest + "\"");
        }
        p.put("assets", rarely(faulty) ? "[]" : assets.done());
        p.put("chunks", rarely(faulty) ? "{}" : list(count, [&](int64_t i) {
            Paper c;
            const std::string x = std::to_string(rarely(faulty) ? 0 : i / 7 - 3), z = std::to_string((i * 5) % 7 - 3);
            c.put("cell", rarely(faulty) ? "[1,2]" : "[" + x + (rarely(faulty) ? ".5" : "") + "," + (rarely(faulty) ? "1" : "0") + "," + z + "]");
            c.put("file", rarely(faulty) ? "\"nothing\"" : "\"f" + std::to_string(i) + "\"");
            if (!rarely(faulty)) c.put("reservedBytes", number(1024, 200000));
            return c.done();
        }));
        const Json json = Json::parse(p.done());
        attempt([&] {
            const auto w = timed([&] { return world::WorldAssets::parse(json); });
            add(w.cellSize, w.limits.residentBytes, w.limits.residentChunks, w.limits.retryUpdates, w.stagingBytes, w.maxJobs, w.hashes.size());
            for (const auto& [file, digest] : w.hashes) addText(file), addText(digest);
            for (const auto& [cell, c] : w.chunks) add(cell.x, cell.y, cell.z, c.cell.x, c.cell.z, c.bytes, c.idBase), addText(c.file);
        });
    }
    for (const std::string s : {"", "/", "a", "a.b", "..", "a..", "a/./b", "x:y", "\\", "a b"}) add(world::safeAssetPath(s));
    add(world::safeAssetPath(std::string("a\0b", 3)));
}

void solids(int rounds) {
    for (int round = 0; round < rounds; ++round) {
        faulty = 4000;
        const int side = int(whole(16, 256));
        const auto place = [&] {
            return "[" + decimal(rarely(faulty) ? -9 : 0, side) + "," + decimal(-50, 50) + "," + decimal(0, rarely(faulty) ? side + 90 : side) + (rarely(faulty) ? ",1]" : "]");
        };
        Paper p;
        p.maybe("boxes", rarely(300) ? "7" : list(whole(0, 12), [&](int64_t) {
            const int64_t x = whole(0, side - 3), y = whole(-20, 20), z = whole(0, side - 3);
            const auto at = [](int64_t v) { return std::to_string(v); };
            return R"({"min":[)" + at(x) + "," + at(y) + "," + at(z) + R"(.25],"max":[)" + at(x + whole(rarely(300) ? 0 : 1, 2)) + "," + at(y + 1) + ".5," + at(z + 2) + "]}";
        }));
        const int64_t corners = whole(1, 30);
        if (rarely(2)) {
            Paper c;
            c.put("vertices", list(corners, [&](int64_t) { return place(); }));
            if (!rarely(100)) c.put("indices", list(3 * whole(0, 20) + (rarely(100) ? 1 : 0), [&](int64_t) { return number(0, corners - 1); }));
            p.put("collision", c.done());
        }
        if (!rarely(4)) {
            const int64_t points = whole(rarely(40) ? 1 : 2, round % 20 ? 12 : 129);
            Paper t;
            if (!rarely(100)) t.put("resolution", std::to_string(points));
            t.put("heights", list(points * points - (rarely(100) ? 1 : 0), [&](int64_t) { return decimal(-40, rarely(faulty) ? 90000 : 90); }));
            p.put("terrain", t.done());
        }
        const Json json = Json::parse(p.done());
        attempt([&] {
            const auto c = timed([&] { return world::readChunkCollision(json, side); });
            add(c.boxes.size(), c.triangles.size(), c.terrain.resolution, c.terrain.heights.size());
            for (const auto& b : c.boxes) addPlace(b.min), addPlace(b.max);
            for (const auto& t : c.triangles) addPlace(t.a), addPlace(t.b), addPlace(t.c);
            for (const Real h : c.terrain.heights) add(q16(h));
        });
    }
}

int most_branches = 256; // trees of a forest are built, so theirs are few
std::string tree(int64_t id) {
    Paper p;
    if (!rarely(faulty)) p.put("id", rarely(faulty) ? number(1, 1 << 30) : std::to_string(id));
    if (rarely(3)) p.put("preset", word({"spruce", "pine", "oak", "birch", "maple", "willow", "larch"}));
    p.numbers({{"minHeightCm", 100, 500}, {"maxHeightCm", 500, 900}, {"trunkRadiusCm", 1, 60}, {"branches", 0, most_branches}, {"leafRadiusCm", 0, 100}, {"prototypeSeed", 0, 1 << 30}});
    p.maybe("shape", word({"broadleaf", "conifer", "conifer", "conifer", "columnar"}));
    if (rarely(9)) p.put("whorlSize", number(0, 8));
    if (rarely(9)) p.put("roundedConiferCrown", truth());
    p.numbers({{"weight", 1, 100000}, {"biomeMask", 0, 127}, {"maxSlopePermille", 0, 100000}});
    return p.done();
}
void addTree(const TreeProfile& p) {
    add(p.speciesId, p.minHeightCm, p.maxHeightCm, p.trunkRadiusCm, p.crownStartPermille, p.primaryBranches, p.branchLengthPermille, p.leafRadiusCm, p.shape, p.whorlSize,
        p.roundedConiferCrown, p.tertiaryBranches, p.branchDroopPermille);
}

void trees(int rounds) {
    faulty = 40;
    for (int round = 0; round < rounds; ++round) {
        const Json json = Json::parse(rarely(200) ? "[1]" : tree(whole(1, 1 << 30)));
        attempt([&] {
            const auto t = timed([&] { return world::parseForestSpeciesProfile(json); });
            addTree(t.profile), add(t.seed, t.preset ? t.preset->name.size() : 0);
        });
    }
}

void forests(int rounds) {
    faulty = 600, most_branches = 1;
    for (int round = 0; round < rounds; ++round) {
        Paper j, top;
        const bool ends = rarely(2);
        const auto want = [&] { return ends && !rarely(30) ? std::string("true") : truth(); };
        j.put("retainLumaCasterGeometry", want()), j.put("explicitRigidLod", want()), j.put("lumaImpostorCasters", ends ? want() : "false"), j.put("hierarchicalWind", want());
        j.numbers({{"terrainSeed", 0, 1 << 30}, {"baseHeightCm", -9999, 9999}, {"reliefCm", 0, 9999}, {"basePeriodCm", 1, 9999}, {"octaves", 1, 12}, {"biomeSeed", 0, 1 << 30},
                   {"seaLevelCm", -9999, 9999}, {"scatterSeed", 0, 1 << 30}, {"spacingCm", 100, 1000}, {"densityPermille", 0, 1000}, {"maxResidentChunks", 200, 289},
                   {"maxPendingJobs", 1, 8}, {"requestsPerUpdate", 1, 8}, {"publicationsPerUpdate", 1, 8}, {"highRangeCm", 0, 3000}, {"mediumRangeCm", 3000, 9000},
                   {"lowRangeCm", 9000, 12000}, {"cullRangeCm", 12000, 90000}, {"farDensityPermille", 0, 1000}, {"impostorBlendWidthCm", 0, 3000}});
        if (rarely(4)) j.put("asynchronous", truth());
        if (rarely(3)) j.put("treeGeometry", ends ? word({"auto", "merged"}) : word({"auto", "merged", "perBranch"}));
        if (rarely(5)) j.put("chunkSizeCm", number(100, 100000)), j.put("radiusChunks", number(0, 6));
        if (ends) {
            Paper f;
            if (!rarely(60)) f.put("maxLocalWindPermille", number(0, 1000));
            f.put("cells", list(rarely(60) ? 0 : whole(1, 9), [&](int64_t i) { return "[" + number(i, i) + (rarely(faulty) ? "" : "," + number(-3, 3)) + "]"; }));
            j.put("sunVsmFinite", f.done());
        }
        const int64_t kinds = rarely(60) ? 0 : whole(1, 3);
        j.put("species", list(kinds, [&](int64_t i) { return tree(rarely(60) ? 1 : i + 1); }));
        if (rarely(2))
            j.put("exclusions", rarely(faulty) ? "3" : list(whole(0, 6), [&](int64_t i) {
                return "[" + number(i, i) + "," + number(i, i) + "," + number(i + 1, i + 90) + (rarely(faulty) ? "" : "," + number(i + 1, i + 90)) + "]";
            }));
        const bool pictures = rarely(6), reads = !rarely(5);
        if (pictures) j.put("botanicalTextures", "\"trees\"");
        top.put("terraweaveForest", rarely(faulty) ? "[]" : j.done());
        const Json json = Json::parse(top.done());
        attempt([&] {
            uint64_t asked = 0; // pictures of which trees
            world::AssetReader reader;
            if (reads) reader = [&](const std::string& path, std::string&) { return asked = asked * 31 + path.size(), false; };
            const auto scene = timed([&] { return world::forestSceneFromManifest(json, reader); });
            const auto& s = scene->settings();
            add(s.terrain.seed, s.terrain.baseHeightCm, s.terrain.reliefCm, s.terrain.basePeriodCm, s.terrain.octaves, s.biomes.seed, s.biomes.seaLevelCm, s.scatter.seed,
                s.scatter.spacingCm, s.scatter.densityPermille, s.chunkSizeCm, s.radiusChunks, s.maxResidentChunks, s.asynchronous, s.maxPendingJobs, s.requestsPerUpdate,
                s.publicationsPerUpdate, s.view.highRangeCm, s.view.mediumRangeCm, s.view.lowRangeCm, s.view.cullRangeCm, s.view.farDensityPermille,
                s.view.impostorBlendWidthCm, s.treeGeometry, s.hierarchicalWind, s.retainLumaCasterGeometry, s.explicitRigidLod, s.lumaImpostorCasters,
                s.sunVsmMaxLocalWind ? int64_t(*s.sunVsmMaxLocalWind * 1000 + 0.5f) : -1, scene->hasSunVsmFiniteDomain(), scene->adapter().prototypeCount(), asked);
        });
    }
}

void horizons(int rounds) {
    faulty = 1500;
    for (int round = 0; round < rounds; ++round) {
        Paper j, top;
        j.numbers({{"terrainSeed", 0, 1 << 30}, {"baseHeightCm", -9999, 9999}, {"reliefCm", 0, 9999}, {"basePeriodCm", 1, 9999}, {"octaves", 1, 12}, {"biomeSeed", 0, 1 << 30},
                   {"seaLevelCm", -9999, 9999}, {"terrainSkirtDepthCm", 0, 5000}, {"terrainGridSnapSteps", 1, 16}, {"innerTerrainLipCm", 0, 200}, {"maxNearClipTriangles", 0, 8192},
                   {"maxNearWeldSlopePermille", 0, 8000}, {"nearSeamNormalBlendPercent", 0, 100}, {"terrainResolution", 8, 96}, {"canopyHeightCm", 100, 10000},
                   {"crownDetail", 1, 3}, {"orientationViews", 1, 2}, {"maxCachedRegions", 0, 4}, {"maxCachedGpuRegions", 0, 3}, {"gpuCacheBudgetMiB", 8, 96},
                   {"regionTransitionMs", 0, 1000}, {"regionHysteresisCm", 0, 3000}, {"nearBlendCm", 0, 9000}, {"tierBlendCm", 0, 9000}});
        if (rarely(9)) j.numbers({{"middleTileCm", 1000, 200000}, {"middleTilesPerSide", 4, 32}, {"distantTileCm", 1000, 400000}, {"distantTilesPerSide", 4, 32}, {"closeForestEndCm", 0, 30000},
                                  {"middleForestEndCm", 90000, 110000}, {"terrainBeginCm", 0, 200000}, {"atlasTilePixels", 16, 64}});
        j.maybe("quality", word({"minimal", "mobile", "balanced", "high"}));
        j.maybe("distantTerrain", truth()), j.maybe("lumaForestCasters", truth());
        j.maybe("presentationQuality", word({"", "battery-saver", "mobile", "balanced", "desktop"}));
        if (rarely(2)) {
            Paper a;
            a.put("enabled", truth());
            a.numbers({{"targetFrameUs", 4000, 100000}, {"downgradePercent", 101, 200}, {"upgradePercent", 25, 99}, {"downgradeFrames", 2, 600}, {"upgradeFrames", 2, 3600}, {"cooldownFrames", 0, 36000}});
            if (rarely(2)) a.put("minimum", word({"battery-saver", "mobile"})), a.maybe("maximum", word({"desktop", "balanced"})), a.maybe("initial", word({"mobile", "balanced"}));
            j.put("adaptiveQuality", rarely(faulty) ? "1" : a.done());
        }
        if (rarely(3)) j.put("archivePrefix", rarely(9) ? "\"/x\"" : "\"far\""), j.maybe("archiveContentHash", number(0, 1 << 30));
        top.put("terraweaveHorizon", rarely(faulty) ? "[]" : j.done());
        const Json json = Json::parse(top.done());
        ForestSceneSettings near;
        near.terrain.seed = 77, near.biomes.seaLevelCm = -123, near.view.cullRangeCm = 25600;
        const TerraWeaveForestScene forest(near);
        const bool with = rarely(2), reads = !rarely(9);
        attempt([&] {
            const auto scene = timed([&] {
                return world::horizonSceneFromManifest(json, with ? &forest : nullptr, reads ? world::AssetReader([](const std::string&, std::string&) { return false; }) : nullptr);
            });
            const auto& t = scene->terrainSettings();
            const auto& b = scene->biomeSettings();
            const auto& s = scene->settings();
            add(t.seed, t.baseHeightCm, t.reliefCm, t.basePeriodCm, t.octaves, b.seed, b.seaLevelCm, s.middleTileCm, s.middleTilesPerSide, s.distantTileCm, s.distantTilesPerSide,
                s.closeForestEndCm, s.middleForestEndCm, s.terrainBeginCm, s.terrainResolution, s.atlasTilePixels, s.canopyHeightCm, s.crownDetail, s.orientationViews,
                s.maxCachedRegions, s.maxCachedGpuRegions, s.gpuCacheBudgetMiB, s.regionTransitionMs, s.regionHysteresisCm, s.nearBlendCm, s.tierBlendCm, s.distantTerrain,
                s.terrainSkirtDepthCm, s.terrainGridSnapSteps, s.innerTerrainLipCm, s.maxNearClipTriangles, s.maxNearWeldSlopePermille, s.nearSeamNormalBlendPercent);
            const auto look = scene->presentationPolicy();
            const auto a = scene->adaptiveQualityConfig();
            add(look.spatialWindVariation, look.exactSpatialWindField, scene->lumaForestCastersEnabled(), a.enabled, a.minimum, a.maximum, a.initial, a.targetFrameUs,
                a.downgradePercent, a.upgradePercent, a.downgradeFrames, a.upgradeFrames, a.cooldownFrames);
        });
    }
}

std::string grass() {
    Paper p;
    if (rarely(2)) p.put("preset", word({"meadowFine", "broadBlade", "tallDry", "timothy", "lawn", "clover", "wildflower", "sedge"}));
    if (rarely(3)) p.put("name", word({"reed", "a name with more than eight letters", ""}));
    p.numbers({{"weightPermille", 0, 1000}, {"heightCm", 3, 150}, {"halfWidthMm", 1, 120}, {"segments", 1, 4}, {"stemHeightPermille", 500, 2500}, {"flexPermille", 100, 2000}, {"droopPermille", 0, 1000}});
    for (const char* key : {"rootColor", "tipColor", "headColor"})
        p.maybe(key, "[" + number(0, 255) + "," + number(0, 255) + (rarely(faulty) ? "" : "," + number(0, 255)) + "]");
    p.maybe("head", word({"none", "panicle", "spike", "flower"}));
    if (rarely(faulty)) p.put("colour", "1");
    return rarely(faulty) ? "[]" : p.done();
}
void meadows(int rounds) {
    faulty = 300;
    const auto known = [] { return word({"legacy", "meadow", "lushMeadow", "dryMeadow", "pasture", "lawn", "steppe", "wetland"}); };
    for (int round = 0; round < rounds; ++round) {
        Paper p;
        if (rarely(2)) p.put("preset", known());
        if (rarely(2)) p.put("seed", rarely(2) ? "9007199254740993" : number(-5, 1 << 30));
        if (rarely(2)) p.put("species", rarely(faulty) ? "{}" : list(rarely(40) ? 9 : whole(0, 8), [](int64_t) { return grass(); }));
        if (rarely(2)) {
            Paper c;
            c.numbers({{"spacingCm", 10, 600}, {"radiusCm", 2, 200}, {"radiusVariationPermille", 0, 900}, {"clumpedPermille", 0, 1000}, {"gapPermille", 0, 950}, {"mixPermille", 0, 1000},
                       {"centreDensityPermille", 0, 1000}, {"fillHeightPermille", 200, 1000}, {rarely(90) ? "more" : "spacingCm", 10, 600}});
            p.put("clumps", c.done());
        }
        if (rarely(2)) {
            Paper f;
            f.numbers({{"periodCm", 200, 50000}, {"densityContrastPermille", 0, 1000}, {"heightContrastPermille", 0, 800}, {"dryPatchPermille", 0, 1000}});
            p.put("field", rarely(faulty) ? "1" : f.done());
        }
        if (rarely(faulty)) p.put("wind", "1");
        const Json json = Json::parse(rarely(12) ? known() : rarely(90) ? "null" : p.done());
        const auto addKind = [](const GrassSpecies& s) {
            addText(s.name);
            add(s.weightPermille, s.heightCm, s.halfWidthMm, s.droopPermille, s.segments, s.basalLeaves, s.head, s.headPermille, s.stemHeightPermille, s.flexPermille, s.dryPermille);
            for (const auto c : {s.rootColor, s.midColor, s.tipColor, s.dryColor, s.headColor}) add(c.r, c.g, c.b);
        };
        attempt([&] {
            const auto m = timed([&] { return parseGrassMeadow(json); });
            add(m.worldSeed, m.species.size(), m.clumps.spacingCm, m.clumps.radiusCm, m.clumps.radiusVariationPermille, m.clumps.clumpedPermille, m.clumps.gapPermille,
                m.clumps.mixPermille, m.clumps.centreDensityPermille, m.clumps.fillHeightPermille, m.field.periodCm, m.field.densityContrastPermille,
                m.field.heightContrastPermille, m.field.dryPatchPermille);
            for (const auto& s : m.species) addKind(s);
        });
        const Json one = Json::parse(grass());
        attempt([&] { addKind(timed([&] { return parseGrassSpecies(one, "here"); })); });
    }
}
} // namespace

int main(int argc, char**) {
    const bool talk = argc > 1;
    files(600);
    done("files", kFixed ? 0xca7943593df99825 : 0xaa95e8943f62802c, talk);
    solids(400);
    done("solids", 0x98e8a7a2163cad2f, talk);
    trees(4000);
    done("trees", kFixed ? 0x2dc92912d9b1d0e7 : 0xf3b31897cbfa0aba, talk);
    forests(argc > 2 ? 2000 : 8); // pictures of far trees are drawn for each one, which is slow; 2000 is for a program with no such drawing
    done("forests", argc > 2 ? 0xd684f57c96a77535 : 0x62ebba0f76299d3a, talk);
    horizons(1500);
    done("horizons", kFixed ? 0xed760e3a5b9fbaa4 : 0x4c045d99af3d3318, talk);
    meadows(2000);
    done("meadows", 0x916e9c03f7aeda3f, talk);
    return bad;
}
