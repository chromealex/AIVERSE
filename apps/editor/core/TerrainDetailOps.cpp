// Detail-resolution terrain editing (brush kernels: engine/world/TerrainBrush.h, shared with LivePatch terrain) (docs/terrain.md "Detail surface"): the map's visual detail
// heightmap terrain.detail ((w*k+1) x (h*k+1) samples, k per cell) and its splat weights. Sculpt brushes
// work at sample resolution with soft falloff (raise / lower / smooth / flatten / noise / set / erode /
// stamp), material painting writes splat weights per sample, 16-bit PNG import / export at detail
// resolution. On heightfield maps the simulation corners follow the detail (sampled at the corners),
// so units stand on what is drawn; on cliff-level maps the simulation is untouched (map_validate
// reports where the visual surface leaves the simulated one).
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include "TerrainOps.h"
#include "engine/view/game/GameGroundCoverConfig.h"
#include "FieldOps.h"
#include "SoundGenOps.h"
#include "engine/view/game/GameTerrainDetail.h"
#include "engine/view/game/GameTerrainSurface.h"
#include "engine/world/TerrainBrush.h"

namespace nemi::editor {

namespace {
// visual terrain block of the project (rules then game.json, game.json wins per key)
Json visualTerrain(const Workspace& ws) {
    Json t = ws.project.rulesJson["terrain"].isObject() ? ws.project.rulesJson["terrain"] : Json::object();
    if (ws.project.manifest["terrain"].isObject()) for (auto& [k, v] : ws.project.manifest["terrain"].members()) t.set(k, v);
    return t;
}
} // namespace

// Creates the detail layer from the surface the player sees now (classic or smooth style).
bool ensureDetail(Workspace& ws, int scale) {
    MapData& d = ws.map.data;
    const size_t n = size_t(d.w * scale + 1) * size_t(d.h * scale + 1);
    if (d.detailScale > 0 && d.detail.size() == size_t(d.w * d.detailScale + 1) * size_t(d.h * d.detailScale + 1)) return false;
    const Json vt = visualTerrain(ws);
    const bool smooth = vt.getStr("style") == "smooth";
    game::MapGrid g = gridOfMap(d);
    const float lh = float(ws.project.rules.levelHeight.toDouble());
    game::terrain::DetailSurface ds;
    ds.init(d.w, d.h, scale);
    game::terrain::DetailParams p;
    p.scale = scale;
    if (const Json& dl = vt["detailLook"]; dl.isObject()) {
        p.bevel = float(dl["bevel"].toDouble(p.bevel)); p.wobble = float(dl["wobble"].toDouble(p.wobble)); p.noise = float(dl["roughness"].toDouble(p.noise));
    }
    if (!smooth) { p.bevel = 0.12f; p.wobble = 0; p.noise = 0; }   // classic look: keep the cliffs, only sample them
    if (g.hasCorners()) game::terrain::synthCorners(g, p, ds); else game::terrain::synthLevels(g, lh, false, p, ds);
    d.detailScale = scale;
    d.detail = game::terrain::detailToInt16(ds);
    d.detail.resize(n);
    return true;
}

// Heightfield maps: the simulation corners take the detail height at each corner.
void syncCorners(MapData& d, const fledge::Touched& area) {
    if (d.corners.size() == size_t((d.w + 1) * (d.h + 1)) && d.detailScale > 0)
        fledge::followDetail(d.corners, d.w, d.h, d.detailScale, d.detail, area);
}

namespace tb = world::terrain_brush;
static tb::HeightGrid heightGrid(MapData& d) { return {d.detail.data(), d.w * d.detailScale + 1, d.h * d.detailScale + 1, d.detailScale}; }

static Json exact(int16_t height) { return exactNumber(double(height) / 16.0); }

// What terrain_detail says about the finer ground, after "create" or "remove".
Json detailOf(Workspace& ws, const Json& with) {
    MapData& d = ws.map.data;
    const std::string action = with.getStr("action");
    if (action == "create" || action == "remove") {
        ws.map.beginEdit();
        d.detail.clear();
        d.detailSplat.clear();
        d.detailScale = 0;
        if (action == "remove") d.detailFile.clear();
        else ensureDetail(ws, int(with.getInt("scale")));
        ws.map.touched();
    }
    Json out = Json::object();
    out.set("scale", Json::number(int64_t(d.detailScale)));
    if (d.detailScale <= 0 || d.detail.empty()) return out;
    const auto [low, high] = std::minmax_element(d.detail.begin(), d.detail.end());
    const DetailDeviation away = detailDeviation(ws, 0.5f);
    out.set("samples", Json::number(int64_t(d.detail.size())));
    out.set("min", exact(*low));
    out.set("max", exact(*high));
    out.set("splat", Json::fromBool(!d.detailSplat.empty()));
    out.set("maxDeviation", exactNumber(away.maxDev));
    out.set("cellsOver", Json::number(int64_t(away.cellsOver)));
    return out;
}

Json groundCover(const Json& cover) {
    std::vector<std::string> warnings;
    const game::GroundCoverConfig c = game::parseGroundCover(cover, &warnings);
    Json out = Json::object(), kinds = Json::array(), tread = Json::object(), warn = Json::array();
    for (const auto& k : c.kinds) {
        Json e = Json::object(), per = Json::object();
        e.set("id", Json::string(k.id));
        e.set("models", Json::number(int64_t(k.models.size())));
        if (k.pictured()) {
            e.set("stones", Json::string(k.stones));
            e.set("layer", Json::string(k.layer));
        }
        for (size_t i = 0; i < k.layerIds.size(); ++i) per.set(k.layerIds[i], Json::number(double(k.perCell[i]), 3));
        e.set("perCell", per);
        if (!k.pictured()) e.set("bend", Json::number(double(k.bend), 3));
        kinds.push(e);
    }
    for (auto& m : warnings) warn.push(Json::string(m));
    tread.set("enabled", Json::fromBool(c.tread));
    tread.set("recover", Json::number(double(c.recover), 3));
    out.set("kinds", kinds);
    out.set("tread", tread);
    out.set("warnings", warn);
    return out;
}

// Material "layer" into the weights with a soft brush at "points"; "kinds": the materials that cells have before.
Json paintDetailMaterial(Workspace& ws, const Json& with) {
    ws.map.beginEdit();
    ensureDetail(ws, 4);
    MapData& d = ws.map.data;
    const int k = d.detailScale, columns = d.w * k + 1, rows = d.h * k + 1;
    if (d.detailSplat.size() != size_t(columns) * size_t(rows) * 4) {
        std::array<int32_t, 7> layers{};
        for (size_t i = 0; i < layers.size(); ++i) layers[i] = int32_t(with["kinds"][i].integer());
        std::string painted;
        if (const Json& rowsOf = d.extra["terrainMaterial"]; rowsOf.isArray())
            for (int y = 0; y < d.h; ++y) {
                std::string row = size_t(y) < rowsOf.size() ? rowsOf[size_t(y)].str() : std::string();
                row.resize(size_t(d.w), '.');
                painted += row;
            }
        d.detailSplat = fledge::firstWeights(d.cells, painted, d.w, d.h, k, layers);
    }
    for (const auto& p : with["points"].items())
        tb::paintSplat({d.detailSplat.data(), columns, rows, k}, float(p[0].toDouble()), float(p[1].toDouble()), float(with["radius"].toDouble()),
                       int(with.getInt("layer")), float(with["strength"].toDouble()), float(with["hardness"].toDouble()));
    ws.map.touched();
    return Json::fromBool(true);
}

// Dabs of a brush on the finer ground; the picture of a stamp is one of the engine or a grayscale PNG in the folder of the game.
Json sculptDetail(Workspace& ws, const Json& with) {
    tb::Dab dab;
    if (!tb::parseOp(with.getStr("op"), dab.op)) throw std::runtime_error("unknown brush");
    dab.radius = float(with["radius"].toDouble());
    dab.strength = float(with["strength"].toDouble());
    dab.hardness = float(with["hardness"].toDouble());
    dab.seed = uint32_t(with.getInt("seed"));
    dab.angle = float(with["angle"].toDouble()) * 0.0174533f;
    std::vector<float> picture;
    if (dab.op == tb::Op::Stamp) {
        const std::string name = with.getStr("stamp");
        if (name.empty() || tb::builtinStampName(name)) picture = tb::builtinStamp(name.empty() ? "rocks" : name, dab.seed);
        else
            for (const int16_t v : readHeightPng(ws.project.dir + "/" + name, tb::kBuiltinStampSize, tb::kBuiltinStampSize, 65535.0f / 16.0f, 0))
                picture.push_back(float(uint16_t(v)) / 65535.0f);
    }
    const int side = picture.empty() ? 0 : tb::kBuiltinStampSize;
    const tb::Stamp stamp{picture.data(), side, side};
    ws.map.beginEdit();
    MapData& d = ws.map.data;
    const bool created = ensureDetail(ws, 4);
    const int k = d.detailScale;
    tb::Rect all;
    for (const auto& p : with["points"].items()) {
        dab.x = float(p[0].toDouble());
        dab.z = float(p[1].toDouble());
        const tb::Rect r = tb::applyDab(heightGrid(d), dab, &stamp);
        if (r.empty()) continue;
        all = all.empty() ? r : tb::Rect{std::min(all.i0, r.i0), std::min(all.j0, r.j0), std::max(all.i1, r.i1), std::max(all.j1, r.j1)};
    }
    fledge::Touched cells{0, 0, -1, -1};
    if (!all.empty()) {
        cells = {all.i0 / k, all.j0 / k, (all.i1 + k - 1) / k, (all.j1 + k - 1) / k};
        syncCorners(d, cells);
    }
    ws.map.touched();
    return sculpted(cells, created, k);
}

// ------------------------------------------------------------------ used by map_validate

DetailDeviation detailDeviation(const Workspace& ws, float threshold) { return detailDeviation(ws.map.data, ws.project.rules, threshold); }

DetailDeviation detailDeviation(const MapData& d, const game::Rules& rules, float threshold) {
    DetailDeviation out;
    if (d.detailScale <= 0 || d.detail.empty()) return out;
    game::MapGrid g = gridOfMap(d);
    const float lh = float(rules.levelHeight.toDouble());
    game::terrain::DetailSurface ds;
    game::terrain::detailFromInt16(d.w, d.h, d.detailScale, d.detail, ds);
    const bool hf = rules.terrain.heightfield() && g.hasCorners();
    for (int y = 0; y < d.h; ++y)
        for (int x = 0; x < d.w; ++x) {
            const uint8_t f = g.flags[d.idx(x, y)];
            if (!(f & game::kCellGround)) continue;    // units never stand on water / blocked cells
            // simulation ground at the cell centre: bilinear corners (heightfield) or the cliff level
            const float cx = float(x) + 0.5f, cz = float(y) + 0.5f;
            const float sim = hf ? float(g.surfaceHeight(Real::fromRatio(2 * x + 1, 2), Real::fromRatio(2 * y + 1, 2)).toDouble())
                                 : game::terrain::levelsSurface(g, lh, cx, cz);
            const float dev = std::fabs(ds.sample(cx, cz) - sim);
            out.maxDev = std::max(out.maxDev, dev);
            if (dev > threshold) { if (out.cellsOver++ == 0) { out.x = x; out.y = y; } }
        }
    return out;
}

} // namespace nemi::editor
