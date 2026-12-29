// Terrain stage of the generator after engine/fledge/map_shape.fdg: ways between bases and what is written to the map. Integer only.
#include "GenInternal.h"
#include "engine/fledge/Call.h"
#include "engine/nav/BestFirstSearch.h"
#include <cstdlib>
#include <queue>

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
    const auto bytes = [](auto& list) { return fledge::detail::items(std::span(reinterpret_cast<uint8_t*>(list.data()), list.size())); };
    const auto made = nemi_fdg_map_make(plan, fledge::detail::items(std::span(given)), fledge::detail::items(std::span(c.hg.v)), bytes(c.cell), bytes(c.lvl), bytes(c.biome), fledge::detail::items(std::span(moist)));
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

void buildGrid(const Ctx& c, game::MapGrid& g, bool withObjects) {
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
    if (withObjects) for (auto& r : c.blockRects) g.block(r[0], r[1], r[2], r[3], 1);
}

std::vector<uint8_t> reachable(const Ctx& c, const game::MapGrid& g, int sx, int sy, bool dig) {
    std::vector<uint8_t> seen(size_t(c.w * c.h), 0);
    if (!c.inside(sx, sy)) return seen;
    auto ok = [&](int x0, int y0, int x1, int y1) {
        if (dig && g.dig[size_t(c.ci(x1, y1))]) return true;
        return g.stepAllowed(x0, y0, x1, y1, game::kLayerGround);
    };
    std::queue<int> q;
    q.push(c.ci(sx, sy)); seen[size_t(c.ci(sx, sy))] = 1;
    while (!q.empty()) {
        int i = q.front(); q.pop();
        int x = i % c.w, y = i / c.w;
        for (auto [dx, dy] : {std::pair{1, 0}, std::pair{-1, 0}, std::pair{0, 1}, std::pair{0, -1}}) {
            int nx = x + dx, ny = y + dy;
            if (!c.inside(nx, ny) || seen[size_t(c.ci(nx, ny))]) continue;
            if (dig && g.dig[size_t(i)] == 0 && !g.passable(x, y, game::kLayerGround) && !(x == sx && y == sy)) continue;
            if (!ok(x, y, nx, ny)) continue;
            seen[size_t(c.ci(nx, ny))] = 1; q.push(c.ci(nx, ny));
        }
    }
    return seen;
}

// cheapest cell path from a to b where every non-walkable step costs extra (GenInternal.h)
std::vector<int> repairPath(const Ctx& c, const game::MapGrid& g, int ax, int ay, int bx, int by, bool dig, const std::vector<uint8_t>* objects) {
    const int N = c.w * c.h;
    std::vector<int32_t> dist(static_cast<size_t>(N), INT32_MAX), par(static_cast<size_t>(N), -1);
    using It = std::pair<int32_t, int32_t>;
    nav::SearchFrontier<It> pq;   // SPATIUM best-first search (BestFirstSearch.h)
    const int s = c.ci(ax, ay), t = c.ci(bx, by);
    dist[size_t(s)] = 0; pq.push({0, s});
    nav::runBestFirstSearch(pq, [&](const It& e) {
        if (e.first != dist[size_t(e.second)]) return nav::SearchStep::Skip;
        return e.second == t ? nav::SearchStep::Stop : nav::SearchStep::Expand;
    }, [&](const It& e, auto&) {
        const int i = e.second;
        const int x = i % c.w, y = i / c.w;
        for (auto [dx, dy] : {std::pair{1, 0}, std::pair{-1, 0}, std::pair{0, 1}, std::pair{0, -1}}) {
            const int nx = x + dx, ny = y + dy;
            if (!c.inside(nx, ny) || (!objects && (nx == 0 || ny == 0 || nx == c.w - 1 || ny == c.h - 1))) continue;   // never carve the rim
            const int j = c.ci(nx, ny);
            int cost = 10;
            const bool walk = (dig && g.dig[size_t(j)]) || g.stepAllowed(x, y, nx, ny, game::kLayerGround);
            if (!walk) cost = objects ? 1000000 : c.cell[size_t(j)] == '~' ? 60 : 90;   // objects mode: terrain is already connected
            else if (objects && (*objects)[size_t(j)]) cost = (*objects)[size_t(j)] == 2 ? 5000 : 25;
            if (dist[size_t(i)] + cost < dist[size_t(j)]) { dist[size_t(j)] = dist[size_t(i)] + cost; par[size_t(j)] = i; pq.push({dist[size_t(j)], j}); }
        }
    });
    std::vector<int> path;
    if (dist[size_t(t)] == INT32_MAX) return path;
    for (int i = t; i >= 0; i = par[size_t(i)]) path.push_back(i);
    std::reverse(path.begin(), path.end());
    return path;
}

void ensureConnectivity(Ctx& c) {
    if (c.connect == "none" || c.starts.size() < 2) return;
    const bool dig = c.digPlain != 0;
    const int32_t maxStep = c.model == game::TerrainModel::Heightfield
        ? int32_t((int64_t(q16(c.R.terrain.maxSlopeGround)) * kHU >> 16) * 7 / 10) : 0;   // margin under the limit
    for (int round = 0; round < 12; ++round) {
        game::MapGrid g;
        buildGrid(c, g, false);
        const int sx = int(c.starts[0].x >> 16), sy = int(c.starts[0].y >> 16);
        std::vector<uint8_t> seen = reachable(c, g, sx, sy, dig);
        int bad = -1;
        for (size_t k = 1; k < c.starts.size(); ++k)
            if (!seen[size_t(c.ci(int(c.starts[k].x >> 16), int(c.starts[k].y >> 16)))]) { bad = int(k); break; }
        if (bad < 0) {
            c.info.set("repairs", Json::number(int64_t(round)));
            // reserve the walkable route between consecutive starts so objects never wall it off
            for (size_t k = 1; k < c.starts.size(); ++k) {
                std::vector<int> p = repairPath(c, g, int(c.starts[k - 1].x >> 16), int(c.starts[k - 1].y >> 16), int(c.starts[k].x >> 16), int(c.starts[k].y >> 16), dig);
                if (!p.empty()) c.corridors.push_back(std::move(p));
            }
            return;
        }
        std::vector<int> path = repairPath(c, g, sx, sy, int(c.starts[size_t(bad)].x >> 16), int(c.starts[size_t(bad)].y >> 16), dig);
        if (path.empty()) break;
        c.corridors.push_back(path);
        if (c.model == game::TerrainModel::Heightfield) {
            // a road along the path: smoothed heights, climb per cell limited to a quarter of the slope limit,
            // written to the corners of the path cells and their neighbours (all symmetric images)
            std::vector<int32_t> t(path.size());
            for (size_t k = 0; k < path.size(); ++k) {
                int64_t sum = 0; int cnt = 0;
                for (int d = -4; d <= 4; ++d) {
                    const int64_t j = int64_t(k) + d;
                    if (j < 0 || j >= int64_t(path.size())) continue;
                    sum += std::max(c.hg.cell(path[size_t(j)] % c.w, path[size_t(j)] / c.w), c.sea + kHU / 4); ++cnt;
                }
                t[k] = int32_t(sum / cnt);
            }
            const int32_t step = std::max<int32_t>(1, maxStep * 10 / 28);
            for (size_t k = 1; k < t.size(); ++k) t[k] = std::clamp(t[k], t[k - 1] - step, t[k - 1] + step);
            for (size_t k = t.size() - 1; k-- > 0;) t[k] = std::clamp(t[k], t[k + 1] - step, t[k + 1] + step);
            for (size_t k = 0; k < path.size(); ++k) {
                const int x = path[k] % c.w, y = path[k] / c.w;
                for (int cy = y - 1; cy <= y + 2; ++cy)
                    for (int cx = x - 1; cx <= x + 2; ++cx) {
                        if (cx < 0 || cy < 0 || cx > c.w || cy > c.h) continue;
                        c.forCornerImages(cx, cy, [&](int ix, int iy) { c.hg.at(ix, iy) = t[k]; });
                    }
                c.forImages(x, y, [&](int ix, int iy, int) { char& ch = c.cell[size_t(c.ci(ix, iy))]; if (ch == '~' || ch == '#' || ch == '=') ch = '.'; });
            }
            continue;
        }
        // fix every blocking step on the path, on all symmetric images
        int8_t curLv = c.lvl[size_t(path[0])];
        for (size_t k = 1; k < path.size(); ++k) {
            const int i = path[k], pi = path[k - 1];
            const int x = i % c.w, y = i / c.w, px = pi % c.w, py = pi / c.w;
            const bool walk = (dig && g.dig[size_t(i)]) || g.stepAllowed(px, py, x, y, game::kLayerGround);
            if (walk) { curLv = c.lvl[size_t(i)]; continue; }
            c.forImages(x, y, [&](int ix, int iy, int) {
                char& ch = c.cell[size_t(c.ci(ix, iy))];
                if (ch == '~') ch = c.connect == "shallows" || c.shape == "islands" ? '=' : '.';
                else if (ch == '#') ch = c.rockBases ? 'R' : '.';
                else if (dig && c.R.findDiggable(ch) < 0 && !(game::cellFlagsFromChar(ch) & game::kCellGround)) ch = '.';
            });
            if (c.model == game::TerrainModel::Levels) {
                const int8_t l = c.lvl[size_t(i)];
                if (l != curLv) {   // ramp: step the level by one toward the target and mark both cells
                    const int8_t nl = int8_t(curLv + (l > curLv ? 1 : -1));
                    c.forImages(x, y, [&](int ix, int iy, int) { c.lvl[size_t(c.ci(ix, iy))] = nl; c.cell[size_t(c.ci(ix, iy))] = '/'; });
                    c.forImages(px, py, [&](int ix, int iy, int) { if (c.cell[size_t(c.ci(ix, iy))] != '~') c.cell[size_t(c.ci(ix, iy))] = '/'; });
                    curLv = nl;
                } else curLv = l;
            }
        }
    }
    c.warn("start areas could not be fully connected (check terrain params)");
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
