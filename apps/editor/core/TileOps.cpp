#include "TileOps.h"
#include <algorithm>
#include <filesystem>
#include <map>
#include <memory>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {
struct Cached { fs::file_time_type mtime; std::unique_ptr<game::Tileset> ts; std::string error; };
std::map<std::string, Cached>& cache() { static std::map<std::string, Cached> c; return c; }

Json num(int64_t v) { return Json::number(v); }
Json str(const std::string& s) { return Json::string(s); }

template <class Fn> void forCells(const MapData& d, bool rect, int a, int b, int c, int e, Fn&& fn) {
    if (rect) {
        for (int y = std::max(0, std::min(b, e)); y <= std::min(d.h - 1, std::max(b, e)); ++y)
            for (int x = std::max(0, std::min(a, c)); x <= std::min(d.w - 1, std::max(a, c)); ++x) fn(x, y);
        return;
    }
    for (int y = b - c; y <= b + c; ++y)
        for (int x = a - c; x <= a + c; ++x)
            if (d.inside(x, y) && (x - a) * (x - a) + (y - b) * (y - b) <= c * c + c) fn(x, y);
}

void paintImpl(Workspace& ws, bool rect, int a, int b, int c, int e, int terrain, int fixedTile) {
    const game::Tileset* ts = mapTileset(ws);
    if (!ts) throw std::runtime_error("the map has no tiles layer: call tiles_init first");
    if (terrain < 0 || terrain >= int(ts->terrains.size())) throw std::runtime_error("unknown terrain");
    MapData& d = ws.map.data;
    game::TileLayer L = game::loadTileLayer(d.extra["tiles"], *ts, d.w, d.h);
    const game::TileTerrain& t = ts->terrains[size_t(terrain)];
    int fieldIdx = -1;
    if (!t.fieldResource.empty()) {
        auto it = std::find(d.fieldResources.begin(), d.fieldResources.end(), t.fieldResource);
        fieldIdx = int(it - d.fieldResources.begin());
        if (it == d.fieldResources.end()) d.fieldResources.push_back(t.fieldResource);
    }
    forCells(d, rect, a, b, c, e, [&](int x, int y) {
        size_t i = d.idx(x, y);
        const game::TileTerrain& old = ts->terrains[std::min<size_t>(L.terrain[i], ts->terrains.size() - 1)];
        L.terrain[i] = uint8_t(terrain);
        L.fixed[i] = fixedTile;
        // gameplay bake: what the simulation will load
        d.cells[i] = t.cell;
        if (t.level >= 0) d.levels[i] = int8_t(t.level);
        if (fieldIdx >= 0) { d.fieldRes[i] = int8_t(fieldIdx); d.fieldAmt[i] = uint8_t(t.fieldDensity); }
        else if (!old.fieldResource.empty()) { d.fieldRes[i] = -1; d.fieldAmt[i] = 0; }
    });
    d.extra.set("tiles", game::tileLayerToJson(L, *ts));
    ws.map.touched();
}

} // namespace

std::vector<std::string> listTilesets(const Workspace& ws) {
    std::vector<std::string> out;
    std::error_code ec;
    for (auto& e : fs::directory_iterator(fs::path(ws.project.dir) / "tilesets", ec))
        if (e.path().extension() == ".json") out.push_back("tilesets/" + e.path().filename().string());
    std::sort(out.begin(), out.end());
    return out;
}

const game::Tileset* tileset(const Workspace& ws, const std::string& path, std::string* err) {
    std::string full = ws.project.dir + "/" + path;
    std::error_code ec;
    auto mt = fs::last_write_time(full, ec);
    if (ec) { if (err) *err = "tileset not found: " + path; return nullptr; }
    Cached& c = cache()[full];
    if ((!c.ts && c.error.empty()) || c.mtime != mt) {
        c.mtime = mt; c.ts.reset(); c.error.clear();
        try { c.ts = std::make_unique<game::Tileset>(game::loadTileset(Json::parseFile(full))); }
        catch (const std::exception& e) { c.error = e.what(); }
    }
    if (!c.ts && err) *err = c.error;
    return c.ts.get();
}

const game::Tileset* mapTileset(const Workspace& ws, std::string* err) {
    const Json& t = ws.map.data.extra["tiles"];
    if (!t.isObject()) { if (err) *err = "the map has no tiles layer"; return nullptr; }
    return tileset(ws, t.getStr("tileset"), err);
}

void initTiles(Workspace& ws, const std::string& path, const std::string& fill, bool fromTerrain) {
    std::string err;
    const game::Tileset* ts = tileset(ws, path, &err);
    if (!ts) throw std::runtime_error(err);
    MapData& d = ws.map.data;
    int fi = fill.empty() ? 0 : ts->find(fill);
    if (fi < 0) throw std::runtime_error("tileset '" + ts->name + "': unknown terrain '" + fill + "'");
    game::TileLayer L;
    L.tileset = path; L.w = d.w; L.h = d.h;
    L.terrain.assign(size_t(d.w * d.h), uint8_t(fi));
    L.fixed.assign(size_t(d.w * d.h), -1);
    for (int i = 0; i < d.w * d.h; ++i) {
        if (!fromTerrain) {
            const auto& t = ts->terrains[size_t(fi)];
            d.cells[size_t(i)] = t.cell;
            if (t.level >= 0) d.levels[size_t(i)] = int8_t(t.level);
            continue;
        }
        // keep the gameplay terrain: pick the first terrain with the same cell kind (and level)
        int best = -1;
        for (size_t k = 0; k < ts->terrains.size() && best < 0; ++k) {
            const auto& t = ts->terrains[k];
            if (t.cell == d.cells[size_t(i)] && (t.level < 0 || t.level == d.levels[size_t(i)]) && t.fieldResource.empty()) best = int(k);
        }
        if (best >= 0) L.terrain[size_t(i)] = uint8_t(best);
    }
    d.extra.set("tiles", game::tileLayerToJson(L, *ts));
    ws.map.touched();
}

void paintTiles(Workspace& ws, int cx, int cy, int r, int terrain, int fixedTile) { paintImpl(ws, false, cx, cy, r, 0, terrain, fixedTile); }
void paintTilesRect(Workspace& ws, int x0, int y0, int x1, int y1, int terrain, int fixedTile) { paintImpl(ws, true, x0, y0, x1, y1, terrain, fixedTile); }

namespace {

const char* kindOf(const game::TileTerrain& t) {
    constexpr const char* kinds[] = {"none", "mask16", "corner16", "blob47"};
    return kinds[int(t.autoKind)];
}

Json sets(const Workspace& ws) {
    Json list = Json::array();
    for (const auto& path : listTilesets(ws)) {
        Json e = Json::object();
        e.set("path", str(path));
        std::string err;
        const game::Tileset* ts = tileset(ws, path, &err);
        if (ts) {
            e.set("name", str(ts->name));
            e.set("atlas", str(ts->atlas));
            Json terrains = Json::array();
            for (const auto& t : ts->terrains) {
                Json one = Json::object();
                one.set("id", str(t.id));
                one.set("name", str(t.name));
                one.set("char", str(std::string(1, t.ch)));
                one.set("cell", str(std::string(1, t.cell)));
                if (t.level >= 0) one.set("level", num(t.level));
                if (!t.fieldResource.empty()) one.set("field", str(t.fieldResource));
                one.set("autotile", str(kindOf(t)));
                terrains.push(std::move(one));
            }
            e.set("terrains", std::move(terrains));
        } else e.set("error", str(err));
        list.push(std::move(e));
    }
    return list;
}

void paint(Workspace& ws, const Json& p) {
    std::string err;
    const game::Tileset* ts = mapTileset(ws, &err);
    if (!ts) throw std::runtime_error(err + " (call tiles_init first)");
    const std::string id = p.getStr("terrain");
    const int t = ts->find(id), tile = int(p.getInt("tile", -1));
    if (t < 0) throw std::runtime_error("tileset '" + ts->name + "': unknown terrain '" + id + "' (see tileset_list)");
    const auto at = [&p](size_t i) { return int(p["rect"][i].toDouble()); };
    ws.map.beginEdit();
    if (p.has("rect")) return paintTilesRect(ws, at(0), at(1), at(2), at(3), t, tile);
    if (!p.has("x") || !p.has("y")) throw std::runtime_error("expected x, y (and radius) or rect");
    paintTiles(ws, int(p.getInt("x")), int(p.getInt("y")), int(p.getInt("radius", 0)), t, tile);
}

Json info(const Workspace& ws, const Json& p) {
    std::string err;
    const game::Tileset* ts = mapTileset(ws, &err);
    if (!ts) throw std::runtime_error(err);
    const MapData& d = ws.map.data;
    const int x = int(p.getInt("x")), y = int(p.getInt("y"));
    if (!d.inside(x, y)) throw std::runtime_error("cell outside the map");
    const game::TileLayer layer = game::loadTileLayer(d.extra["tiles"], *ts, d.w, d.h);
    const game::CellTiles shown = game::resolveCell(*ts, layer, x, y);
    Json r = Json::object();
    r.set("terrain", str(ts->terrains[layer.at(x, y)].id));
    r.set("under", num(shown.under));
    r.set("top", num(shown.top));
    r.set("cell", str(std::string(1, d.cells[d.idx(x, y)])));
    r.set("level", num(d.levels[d.idx(x, y)]));
    return r;
}

} // namespace

std::optional<Json> tileAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "tiles.sets") return sets(ws);
    if (what == "tiles.info") return info(ws, with);
    if (what == "tiles.start") {
        ws.map.beginEdit();
        initTiles(ws, with.getStr("tileset"), with.getStr("fill"), with.getBool("fromTerrain", false));
        return Json::object();
    }
    if (what != "tiles.paint") return std::nullopt;
    paint(ws, with);
    return Json::object();
}

} // namespace nemi::editor
