// Terrain stage of the generator after engine/fledge/map_shape.fdg: ways between bases and what is written to the map. Integer only.
#include "GenInternal.h"
#include "GenFledge.h"
#include <cstdlib>

namespace nemi::gen {

const char* biomeName(int b) {
    static const char* n[] = {"ocean", "coast", "grass", "forest", "desert", "steppe", "rock", "snow", "swamp"};
    return b >= 0 && b < BCount ? n[b] : "?";
}

namespace {
constexpr int32_t part(int a, int b) { return int32_t(int64_t(a) * kOne / b); }

enum Shape : int32_t { Classic, Continents, Islands, Island, Canyons, Highlands, Caves, Lanes, Other };
Shape shapeOf(const std::string& shape) {
    static constexpr const char* names[] = {"classic", "continents", "islands", "island", "canyons", "highlands", "caves", "lanes"};
    for (int k = 0; k < Other; ++k)
        if (shape == names[k]) return Shape(k);
    return Other;
}
} // namespace

// Heights, cells and starts of a flat map.
void makeMap(Ctx& c) {
    const fledge::detail::ThreadMemory memory;
    constexpr int32_t one = kOne;
    const Shape kind = shapeOf(c.shape);
    const bool smooth = c.model == game::TerrainModel::Heightfield;
    const auto share = [&](const char* name, int32_t other, int32_t low, int32_t high) { return std::clamp(c.pq(name, other), low, high); };
    const ::MapPlan plan{
        .seed = c.seed64, .scale = std::max(c.pq("scale", part(kind == Islands ? 14 : 24, 1)), part(2, 1)), .kind = kind, .wide = c.w, .high = c.h,
        .players = c.np, .symmetry = int32_t(c.sym.kind), .noise = int32_t(c.seed), .base = c.baseRadius,
        .spread = share("startSpread", part(85, 100), part(2, 10), one), .jitter = c.pq("startJitter", part(3, 1)),
        .octaves = std::clamp(c.pint("octaves", 5), 1, 8), .gain = share("roughness", part(1, 2), part(1, 10), part(9, 10)),
        .ridged = share("ridged", kind == Highlands ? part(7, 10) : kind == Canyons ? one : 0, 0, one), .warp = share("warp", part(1, 2), 0, 4 * one),
        .islands = std::clamp(c.pint("islands", 3), 0, 12), .island_size = std::max(c.pq("islandSize", part(std::min(c.w, c.h), 6)), part(4, 1)),
        .relief = share("relief", part(smooth ? 6 : 8, 1), part(1, 2), part(60, 1)) >> 4,
        .water = share("water", part(kind == Islands ? 62 : kind == Continents ? 38 : 10, 100), 0, part(9, 10)),
        .thermal = std::clamp(c.pint("thermal", 6), 0, 50), .talus = c.pq("talus", part(1, 2)) >> 4, .erosion = std::clamp(c.pint("erosion", 3), 0, 20),
        .erosion_rate = c.pq("erosionRate", part(1, 2)), .rivers = c.pq("rivers", kind == Classic || kind == Continents ? part(1, 2) : 0),
        .lakes = c.pq("lakes", part(1, 2)) >> 4, .temperature = c.pq("temperature", part(1, 2)), .moisture = c.pq("moisture", part(1, 2)),
        .latitude = c.pq("latitude", 0), .peaks = c.pq("peaks", part(kind == Highlands ? 88 : 96, 100)), .shallows = c.pq("shallows", 0) >> 4,
        .levels = c.levels, .plateau = share("plateau", part(45, 100), part(5, 100), part(95, 100)), .plain = c.digPlain, .gold = c.digGold,
        .gem = c.digGem, .gold_share = c.pq("gold", part(14, 100)), .gem_share = c.pq("gems", part(2, 100)), .bedrock = c.pq("bedrock", part(10, 100)),
        .caverns = c.pq("caverns", part(8, 100)), .lanes = std::clamp(c.pint("lanes", 3), 1, 5), .lane_width = std::clamp(c.pint("laneWidth", 3), 1, 9),
        .bend = c.pq("bend", part(32, 100)), .obstacles = c.pq("obstacles", part(14, 100)), .smooth = smooth, .exact = std::is_same_v<Real, Fixed>,
        .border = c.pbool("border", false), .rock_bases = c.rockBases, .open = c.pbool("open", false), .centre = c.pbool("centre", true)};
    std::vector<int64_t> given;
    if (const Json& starts = c.P["starts"]; starts.isArray() && int(starts.size()) >= c.np)
        for (int k = 0; k < c.np; ++k)
            for (size_t axis = 0; axis < 2; ++axis) given.push_back(q16(starts[size_t(k)][axis].fx()));

    const size_t n = size_t(c.w) * size_t(c.h);
    c.hg.init(c.w, c.h);
    c.cell.resize(n);
    c.lvl.resize(n);
    c.biome.resize(n);
    std::vector<int32_t> moist(n);
    const auto made = nemi_fdg_map_make(plan, listOf(given), listOf(c.hg.v), listOf(c.cell), listOf(c.lvl), listOf(c.biome), listOf(moist));
    if (made.len < 3) throw std::runtime_error("generate: the map could not be made");
    const std::span out(made.ptr, size_t(made.len));
    c.starts.clear();
    for (size_t i = 0; i + 4 < out.size(); i += 2) c.starts.push_back({out[i], out[i + 1]});
    c.sea = int32_t(out[out.size() - 3]);
    c.levelStep = int32_t(out[out.size() - 2]);
    if (out.back()) c.warn("map too small for the base radius");
}

// --------------------------------------------------------------- grid + connectivity

std::vector<int16_t> cornersOut(const Ctx& c) {
    std::vector<int16_t> out(c.hg.v.size());
    for (size_t i = 0; i < out.size(); ++i) out[i] = int16_t(std::clamp<int32_t>(c.hg.v[i] / (kHU / 16), -32000, 32000));
    return out;
}

void buildGrid(const Ctx& c, game::MapGrid& g) {
    g.init(c.w, c.h);
    for (int i = 0; i < c.w * c.h; ++i) {
        const int dk = c.R.findDiggable(c.cell[size_t(i)]);
        if (dk >= 0) { g.flags[size_t(i)] = 0; g.dig[size_t(i)] = uint8_t(dk + 1); }
        else g.flags[size_t(i)] = game::cellFlagsFromChar(c.cell[size_t(i)]);
        g.level[size_t(i)] = c.model == game::TerrainModel::Levels ? c.lvl[size_t(i)] : 0;
    }
    if (c.model == game::TerrainModel::Heightfield) {
        g.corner = cornersOut(c);
        const game::TerrainRules& tr = c.R.terrain;
        g.slopeLimit[0] = game::MapGrid::slopeUnits(tr.maxSlopeGround);
        g.sandLimit = game::MapGrid::slopeUnits(tr.maxSlopeSand < Real{} ? tr.maxSlopeGround : tr.maxSlopeSand);
        g.buildLimit = game::MapGrid::slopeUnits(tr.buildSlope);
        for (size_t k = 0; k < tr.slopeClasses.size() && k < 15; ++k) g.slopeLimit[k + 1] = game::MapGrid::slopeUnits(tr.slopeClasses[k]);
        g.enableHeightfield(c.R.levelHeight);
    }
    for (auto& r : c.blockRects) g.block(r[0], r[1], r[2], r[3], 1);
}

::MapFold foldOf(const Ctx& c) {
    return {.kind = int32_t(c.sym.kind), .n = c.sym.n, .wide = c.w, .high = c.h, .exact = std::is_same_v<Real, Fixed>};
}

::MapFooting footingOf(const Ctx& c) {
    return {.steepest = game::MapGrid::slopeUnits(c.R.terrain.maxSlopeGround), .smooth = c.model == game::TerrainModel::Heightfield, .digs = c.digPlain != 0};
}

std::vector<uint8_t> diggableLetters(const Ctx& c) {
    std::vector<uint8_t> out;
    for (const auto& d : c.R.diggables) out.push_back(uint8_t(d.ch));
    return out;
}

void ensureConnectivity(Ctx& c) {
    if (c.connect == "none" || c.starts.size() < 2) return;
    const fledge::detail::ThreadMemory memory;
    const bool smooth = c.model == game::TerrainModel::Heightfield;
    const int32_t steepest = smooth ? int32_t((int64_t(q16(c.R.terrain.maxSlopeGround)) * kHU >> 16) * 7 / 10) : 0;   // margin under the limit
    const ::MapRepair repair{.climb = std::max(1, steepest * 10 / 28), .sea = c.sea, .fords = c.connect == "shallows" || c.shape == "islands", .rock_bases = c.rockBases};
    const std::vector<uint8_t> letters = diggableLetters(c);
    std::vector<int32_t> starts;
    for (const P2& s : c.starts) starts.push_back(c.ci(int(s.x >> 16), int(s.y >> 16)));
    const auto made = nemi_fdg_map_join(foldOf(c), footingOf(c), listOf(letters), listOf(c.cell), listOf(c.lvl), listOf(c.hg.v), listOf(starts), repair);
    if (made.len < 1) throw std::runtime_error("generate: the bases of the map could not be joined");
    if (made.ptr[0] < 0) c.warn("start areas could not be fully connected (check terrain params)");
    else c.info.set("repairs", Json::number(int64_t(made.ptr[0])));
    c.corridors.assign(made.ptr + 1, made.ptr + made.len);
}

Json materialRows(const Ctx& c) {
    if (c.layerIds.empty()) return Json();
    // preferred layer ids per biome, first match wins
    static const std::vector<std::vector<const char*>> pref = {
        {"lakebed", "earth", "sand", "dirt"},               // ocean (bed)
        {"sand", "beach", "path", "earth"},                 // coast
        {"grass", "snow", "earth"},                         // grass
        {"forest", "moss", "grass", "earth", "snow"},       // forest
        {"sand", "desert", "dune", "path", "earth"},        // desert
        {"dirt", "earth", "steppe", "path", "grass"},       // steppe
        {"rock", "stone", "cliff"},                          // rock
        {"snow", "ice", "rock"},                             // snow
        {"mud", "swamp", "earth", "dirt"},                   // swamp
    };
    std::vector<int> layerOf(BCount, -1);
    for (int b = 0; b < BCount; ++b)
        for (const char* id : pref[size_t(b)]) {
            auto it = std::find(c.layerIds.begin(), c.layerIds.end(), id);
            if (it != c.layerIds.end()) { layerOf[size_t(b)] = int(it - c.layerIds.begin()); break; }
        }
    Json rows = Json::array();
    bool any = false;
    for (int y = 0; y < c.h; ++y) {
        std::string r(size_t(c.w), '.');
        for (int x = 0; x < c.w; ++x) {
            const int l = layerOf[c.biome[size_t(c.ci(x, y))]];
            if (l >= 0 && l < 4) { r[size_t(x)] = char('0' + l); any = true; }
        }
        rows.push(Json::string(r));
    }
    return any ? rows : Json();
}

Json heightsOut(const Ctx& c) {
    if (c.model != game::TerrainModel::Levels || c.pbool("fineHeights", false) == false) return Json();
    Json a = Json::array();
    bool any = false;
    for (int y = 0; y < c.h; ++y)
        for (int x = 0; x < c.w; ++x) {
            // gentle undulation inside a level (visual only): +-0.25 units of the noise height
            const int32_t v = c.hg.cell(x, y);
            int32_t d = int32_t(((int64_t(v) - c.sea) % (c.levelStep > 0 ? c.levelStep : kHU)) * 4 / std::max(1, c.levelStep > 0 ? c.levelStep : kHU));
            if (c.cell[size_t(c.ci(x, y))] == '~') d = 0;
            const int16_t h16 = int16_t(std::clamp(d, -4, 4));
            any = any || h16 != 0;
            a.push(Json::number(int64_t(h16)));
        }
    return any ? a : Json();
}

} // namespace nemi::gen
