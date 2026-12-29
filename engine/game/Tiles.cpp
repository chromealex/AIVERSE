// The C++ side of engine/fledge/tile_maps.fdg.
#include "Tiles.h"
#include "gen/MapGen.h"
#include "engine/fledge/Call.h"
#include "engine/nav/MapGrid.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::game {
using namespace fledge::detail;

namespace {
enum { Wide, High, Columns, Nearest, Sorts, Head };   // tile_maps.fdg
enum { Letter, Cell, Level, Field, Density, Colour, Join = 8, Under, Depleted, Plain, Plains, Joined, Same, Sames, Near, Sort = 24 };

template <class List> Items all(const List& list) { return items(std::span(list.data(), list.size())); }
template <class List> Items letters(const List& s) { return items(std::span(reinterpret_cast<const uint8_t*>(s.data()), s.size())); }
[[noreturn]] void refuse() { throw std::runtime_error(nemi_fdg_error()); }
int cellsOf(int w, int h) { return w > 0 && h > 0 ? w * h : 0; }

// Rows of w letters each.
Json rowsOf(const uint8_t* from, int w, int h) {
    Json rows = Json::array();
    for (int y = 0; y < h; ++y, from += w) rows.push(Json::string(std::string(reinterpret_cast<const char*>(from), size_t(w))));
    return rows;
}
} // namespace

int blob47Index(int mask8) { return nemi_fdg_tiles_blob(mask8); }
uint32_t tileHash(uint32_t seed, int x, int y) { return uint32_t(nemi_fdg_tiles_hash(int32_t(seed), x, y)); }

int Tileset::find(const std::string& id) const {
    for (size_t i = 0; i < terrains.size(); ++i) if (terrains[i].id == id) return int(i);
    return -1;
}
int Tileset::findChar(char c) const {
    for (size_t i = 0; i < terrains.size(); ++i) if (terrains[i].ch == c) return int(i);
    return -1;
}

Tileset loadTileset(const Json& j) {
    JsonRows doc;
    doc.add(j);
    std::vector<int32_t> set(16 + doc.rows.size() * 2 + j["terrains"].size() * (Sort + 48));
    const ThreadMemory memory;
    fl_arr_str texts{};
    if (pick<Real>(nemi_fdg_tiles_read, nemi_fdg_tiles_read_float)(letters(doc.texts), all(doc.rows), all(set), &texts)) refuse();
    Tileset ts;
    ts.table.assign(set.begin() + 1, set.begin() + 1 + set[0]);
    const int32_t* n = ts.table.data();
    const fl_str* next = texts.ptr;
    ts.name = text(*next++);
    ts.atlas = text(*next++);
    ts.tileW = n[Wide], ts.tileH = n[High], ts.columns = n[Columns], ts.nearest = n[Nearest] != 0;
    for (int i = 0; i < n[Sorts]; ++i) {
        const int32_t* row = n + Head + Sort * i;
        TileTerrain t;
        t.id = text(*next++);
        t.name = text(*next++);
        t.fieldResource = text(*next++);
        t.ch = char(row[Letter]), t.cell = char(row[Cell]);
        t.level = row[Level], t.fieldDensity = row[Density];
        for (int k = 0; k < 3; ++k) t.color[k] = uint8_t(row[Colour + k]);
        for (int k = 0; k < row[Plains]; ++k) t.tiles.push_back({n[row[Plain] + 2 * k], n[row[Plain] + 2 * k + 1]});
        t.autoKind = AutoTile(row[Join]);
        if (t.autoKind != AutoTile::None) t.autoTiles.assign(n + row[Joined], n + row[Joined] + (t.autoKind == AutoTile::Blob47 ? 47 : 16));
        t.same.assign(n + row[Same], n + row[Same] + row[Sames]);
        t.under = row[Under], t.depleted = row[Depleted];
        ts.terrains.push_back(std::move(t));
    }
    return ts;
}

TileLayer loadTileLayer(const Json& tiles, const Tileset& ts, int w, int h) {
    TileLayer L;
    L.tileset = tiles.getStr("tileset");
    L.w = w; L.h = h;
    L.terrain.assign(size_t(w * h), 0);
    L.fixed.assign(size_t(w * h), -1);
    L.seed = uint32_t(tiles.getInt("seed", 0));
    JsonRows doc;
    doc.list(2);
    doc.add(tiles["rows"]);
    doc.add(tiles["fixed"]);
    const ThreadMemory memory;
    bool good = false;
    if (nemi_fdg_tiles_layer(all(ts.table), letters(doc.texts), all(doc.rows), w, h, all(L.terrain), all(L.fixed), &good)) refuse();
    return L;
}

Json tileLayerToJson(const TileLayer& L, const Tileset& ts) {
    Json j = Json::object();
    j.set("tileset", Json::string(L.tileset));
    if (L.seed) j.set("seed", Json::number(int64_t(L.seed)));
    {
        const ThreadMemory memory;
        j.set("rows", rowsOf(nemi_fdg_tiles_letters(all(ts.table), all(L.terrain)).ptr, L.w, L.h));
    }
    Json fixed = Json::array();
    for (int i = 0; i < cellsOf(L.w, L.h); ++i)
        if (L.fixed[size_t(i)] >= 0) {
            Json e = Json::array();
            for (int v : {i % L.w, i / L.w, L.fixed[size_t(i)]}) e.push(Json::number(int64_t(v)));
            fixed.push(e);
        }
    if (fixed.size()) j.set("fixed", fixed);
    return j;
}

std::vector<CellTiles> resolveCells(const Tileset& ts, const TileLayer& L, int x, int y, int w, int h) {
    static_assert(sizeof(CellTiles) == 2 * sizeof(int32_t));
    std::vector<CellTiles> out(size_t(cellsOf(w, h)));
    if (out.empty() || ts.table.empty() || !L.inside(x, y) || !L.inside(x + w - 1, y + h - 1)) return out;
    const SmallMemory memory;
    nemi_fdg_tiles_show(all(ts.table), all(L.terrain), all(L.fixed), L.w, L.h, int32_t(L.seed), x, y, w, h,
                        items(std::span(reinterpret_cast<int32_t*>(out.data()), out.size() * 2)));
    return out;
}

CellTiles resolveCell(const Tileset& ts, const TileLayer& L, int x, int y) {
    CellTiles out;
    if (!L.inside(x, y) || ts.table.empty()) return out;
    const SmallMemory memory;
    nemi_fdg_tiles_show(all(ts.table), all(L.terrain), all(L.fixed), L.w, L.h, int32_t(L.seed), x, y, 1, 1, items(std::span(reinterpret_cast<int32_t*>(&out), 2)));
    return out;
}

void applyTilesToMap(Json& map, const Tileset& ts) {
    const Json& tiles = map["tiles"];
    if (!tiles.isObject()) return;
    const int w = int(map["size"][0].integer(64)), h = int(map["size"][1].integer(64));
    if (w <= 0 || h <= 0 || w > 1024 || h > 1024) return;
    const TileLayer L = loadTileLayer(tiles, ts, w, h);
    Json& terrain = map.member("terrain");
    std::vector<std::string> resources;   // of the sorts, in the order of tile_maps.fdg
    bool levels = false;
    for (size_t i = 0; i < ts.terrains.size(); ++i) {
        levels = levels || ts.terrains[i].level >= 0;
        if (ts.table[Head + Sort * i + Field] == int(resources.size())) resources.push_back(ts.terrains[i].fieldResource);
    }
    // the tiles own the field on their cells: earlier tile-made entries go, and the digits that other row fields have there, so
    // loading the same map twice gives the same amounts
    Json fields = Json::array();
    JsonRows doc;
    if (!resources.empty()) {
        for (auto& f : map["fields"].items()) if (!f.getBool("fromTiles", false)) fields.push(f);
        size_t others = 0;
        for (auto& f : fields.items()) others += f.has("rows");
        doc.list(1 + others);
        doc.add(terrain["levels"]);
        for (auto& f : fields.items()) if (f.has("rows")) doc.add(f["rows"]);
    } else {
        doc.list(1);
        doc.add(terrain["levels"]);
    }
    const ThreadMemory memory;
    const uint8_t* at = nemi_fdg_tiles_bake(all(ts.table), letters(doc.texts), all(doc.rows), all(L.terrain), w, h).ptr;
    const auto next = [&] { Json rows = rowsOf(at, w, h); at += size_t(w) * size_t(h); return rows; };
    terrain.set("rows", next());
    if (levels) terrain.set("levels", next());
    if (resources.empty()) return;
    std::vector<Json> made;
    for (size_t r = 0; r < resources.size(); ++r) made.push_back(next());
    for (auto& f : fields.itemsMut()) {
        if (!f.has("rows")) continue;
        Json rows = Json::array();
        for (size_t y = 0; y < f["rows"].size(); ++y) {
            const size_t size = f["rows"][y].str().size();
            rows.push(Json::string(std::string(reinterpret_cast<const char*>(at), size)));
            at += size;
        }
        f.set("rows", rows);
    }
    for (size_t r = 0; r < resources.size(); ++r) {
        Json f = Json::object();
        f.set("resource", Json::string(resources[r]));
        f.set("fromTiles", Json::fromBool(true));
        f.set("rows", made[r]);
        fields.push(f);
    }
    map.set("fields", fields);
}

bool applyTilesToMap(Json& map, const std::function<bool(const std::string&, std::string&)>& read, std::string* errOut) {
    if (!applyCornersFile(map, read, errOut)) return false; // big heightfield maps: terrain.cornersFile (MapGrid.h)
    if (!gen::prepareGenerate(map, read, errOut)) return false; // generated maps: players array, template, layers
    if (!map["tiles"].isObject()) return true;
    std::string path = map["tiles"].getStr("tileset"), text;
    try {
        if (path.empty()) throw std::runtime_error("map tiles: missing \"tileset\"");
        if (!read(path, text)) throw std::runtime_error("map tiles: tileset not found: " + path);
        applyTilesToMap(map, loadTileset(Json::parse(text)));
    } catch (const std::exception& e) {
        if (errOut) *errOut = e.what();
        return false;
    }
    return true;
}

} // namespace nemi::game
