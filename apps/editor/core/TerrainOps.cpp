#include "TerrainOps.h"
#include "FieldOps.h"
#include "PictureStoneOps.h"
#include "SoundGenOps.h"
#include "apps/editor/fledge/Cells.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include "engine/view/game/GameTerrainDetail.h"
#include "engine/view/game/GameTerrainSurface.h"
#include "engine/world/TerraWeaveErosionZones.h"

// Private copies (static functions) of stb_image (16-bit PNG decode) and stb_image_write (zlib for
// the 16-bit PNG encoder), so this file links next to the other copies.
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"   // stb_image_write uses sprintf (deprecated in Apple's SDK)
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_STATIC
#define STBI_NO_STDIO
#define STBI_ONLY_PNG
#include "third_party/stb/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#define STBI_WRITE_NO_STDIO
#include "third_party/stb_image_write/stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {
float levelHeight(const Workspace& ws) { return float(ws.project.rules.levelHeight.toDouble()); }
constexpr float kUnit = 16.0f;            // corner values are 1/16 world units
int16_t toCorner(float h) { return int16_t(std::clamp(std::lround(h * kUnit), -32768l, 32767l)); }

} // namespace

// The visual surface of the current map data, as the view computes it.
game::MapGrid gridOfMap(const MapData& d) {
    game::MapGrid g;
    g.init(d.w, d.h);
    for (int i = 0; i < d.w * d.h; ++i) {
        g.flags[size_t(i)] = game::cellFlagsFromChar(d.cells[size_t(i)]);
        g.level[size_t(i)] = d.levels[size_t(i)];
        g.height[size_t(i)] = d.heights[size_t(i)];
    }
    if (d.corners.size() == size_t((d.w + 1) * (d.h + 1))) g.corner = d.corners;
    return g;
}

bool parseSculpt(const std::string& s, Sculpt& out) {
    static const std::pair<const char*, Sculpt> k[] = {{"raise", Sculpt::Raise}, {"lower", Sculpt::Lower}, {"smooth", Sculpt::Smooth},
                                                       {"flatten", Sculpt::Flatten}, {"noise", Sculpt::Noise}, {"set", Sculpt::Set},
                                                       {"erode", Sculpt::Erode}, {"stamp", Sculpt::Stamp}};
    for (auto& [n, v] : k) if (s == n) { out = v; return true; }
    return false;
}
const char* sculptName(Sculpt s) {
    switch (s) {
        case Sculpt::Raise: return "raise"; case Sculpt::Lower: return "lower"; case Sculpt::Smooth: return "smooth";
        case Sculpt::Flatten: return "flatten"; case Sculpt::Noise: return "noise"; case Sculpt::Erode: return "erode";
        case Sculpt::Stamp: return "stamp"; default: return "set";
    }
}

fledge::Brush brushOf(Sculpt s) {
    switch (s) {
        case Sculpt::Raise: return fledge::Brush::Raise;
        case Sculpt::Lower: return fledge::Brush::Lower;
        case Sculpt::Smooth: return fledge::Brush::Smooth;
        case Sculpt::Flatten: return fledge::Brush::Flatten;
        case Sculpt::Noise: return fledge::Brush::Noise;
        case Sculpt::Set: return fledge::Brush::Level;
        default: return fledge::Brush::Other;   // erode / stamp: detail resolution only
    }
}

void ensureCorners(MapDoc& doc, float lh) {
    MapData& d = doc.data;
    const size_t n = size_t((d.w + 1) * (d.h + 1));
    if (d.corners.size() == n) return;
    game::MapGrid g = gridOfMap(d);
    d.corners.assign(n, 0);
    for (int Y = 0; Y <= d.h; ++Y)
        for (int X = 0; X <= d.w; ++X) d.corners[size_t(Y * (d.w + 1) + X)] = toCorner(game::terrain::gridCorner(g, lh, X, Y));
}

Json sculpted(const fledge::Touched& cells, bool created, int scale) {
    Json out = Json::object(), area = Json::array();
    for (const int side : {cells.x0, cells.y0, cells.x1 - 1, cells.y1 - 1}) area.push(Json::number(int64_t(side)));
    out.set("cells", std::move(area));
    out.set("created", Json::fromBool(created));
    out.set("scale", Json::number(int64_t(scale)));
    return out;
}

namespace {

// Dabs of a brush on the corners of cells.
Json sculptCells(Workspace& ws, const Json& with) {
    Sculpt op = Sculpt::Raise;
    if (!parseSculpt(with.getStr("op"), op)) throw std::runtime_error("unknown brush");
    MapData& d = ws.map.data;
    const bool created = d.corners.empty();
    ws.map.beginEdit();
    ensureCorners(ws.map, levelHeight(ws));
    fledge::Touched all{0, 0, -1, -1};
    for (const auto& p : with["points"].items()) {
        const auto r = fledge::sculptCorners(d.corners, d.w, d.h, brushOf(op),
                                             {float(p[0].toDouble()), float(p[1].toDouble()), float(with["radius"].toDouble()), float(with["strength"].toDouble()),
                                              uint32_t(with.getInt("seed"))});
        if (r.x0 > r.x1 || r.y0 > r.y1) continue;
        all = all.x1 < 0 ? r : fledge::Touched{std::min(all.x0, r.x0), std::min(all.y0, r.y0), std::max(all.x1, r.x1), std::max(all.y1, r.y1)};
    }
    ws.map.touched();
    return sculpted(all, created, d.detailScale);
}

// The surface that is drawn at "points", and in the middle of each "step"-th cell.
Json heightsAt(const Workspace& ws, const Json& with) {
    const MapData& d = ws.map.data;
    const game::MapGrid g = gridOfMap(d);
    const float level = levelHeight(ws);
    game::terrain::DetailSurface fine;
    if (d.detailScale > 0 && !d.detail.empty()) game::terrain::detailFromInt16(d.w, d.h, d.detailScale, d.detail, fine);
    const auto at = [&](float x, float z) { return exactNumber(fine.valid() ? fine.sample(x, z) : game::terrain::heightAt(g, level, x, z)); };
    Json out = Json::object(), heights = Json::array(), rows = Json::array();
    for (const auto& p : with["points"].items()) heights.push(at(float(p[0].toDouble()), float(p[1].toDouble())));
    if (const int step = int(with.getInt("step")); step > 0)
        for (int y = 0; y < d.h; y += step) {
            Json row = Json::array();
            for (int x = 0; x < d.w; x += step) row.push(at(float(x) + 0.5f, float(y) + 0.5f));
            rows.push(std::move(row));
        }
    out.set("heights", std::move(heights));
    out.set("rows", std::move(rows));
    return out;
}

} // namespace

namespace {

// 16-bit grayscale PNG of heights in 1/16 metre; "scale" and "offset": how to read them back.
Json writeHeightPng(const std::vector<int16_t>& grid, int W, int H, const std::string& path, const std::string& shown, float scale) {
    if (grid.size() != size_t(W) * size_t(H) || W < 2 || H < 2) throw std::runtime_error("no heights to export");
    auto [mn, mx] = std::minmax_element(grid.begin(), grid.end());
    const float offset = float(*mn) / kUnit;
    if (scale <= 0) scale = std::max(1.0f, float(*mx - *mn) / kUnit);
    // PNG: 16-bit grayscale, rows big-endian, filter 0
    std::vector<uint8_t> raw = fledge::heightRows(grid, W, H, scale, offset);
    int zlen = 0;
    unsigned char* z = stbi_zlib_compress(raw.data(), int(raw.size()), &zlen, 8);
    if (!z) throw std::runtime_error("png: compression failed");
    auto be32 = [](std::string& s, uint32_t v) { for (int i = 3; i >= 0; --i) s.push_back(char((v >> (i * 8)) & 255)); };
    auto chunk = [&](std::string& out, const char* type, const std::string& body) {
        be32(out, uint32_t(body.size()));
        std::string tb = std::string(type, 4) + body;
        out += tb;
        be32(out, stbiw__crc32(reinterpret_cast<unsigned char*>(tb.data()), int(tb.size())));
    };
    std::string png("\x89PNG\r\n\x1a\n", 8), ihdr;
    be32(ihdr, uint32_t(W)); be32(ihdr, uint32_t(H));
    ihdr += std::string("\x10\x00\x00\x00\x00", 5); // depth 16, grayscale, deflate, filter 0, no interlace
    chunk(png, "IHDR", ihdr);
    // tEXt: how to read the values back
    chunk(png, "tEXt", std::string("nemi") + '\0' + "scale=" + std::to_string(scale) + " offset=" + std::to_string(offset));
    chunk(png, "IDAT", std::string(reinterpret_cast<char*>(z), size_t(zlen)));
    STBIW_FREE(z);
    chunk(png, "IEND", "");
    std::ofstream f(path, std::ios::binary);
    if (!f || !f.write(png.data(), std::streamsize(png.size()))) throw std::runtime_error("cannot write " + shown);
    Json out = Json::object();
    out.set("scale", exactNumber(scale));
    out.set("offset", exactNumber(offset));
    return out;
}

} // namespace

std::vector<int16_t> readHeightPng(const std::string& file, int W, int H, float scale, float offset) {
    std::ifstream f(file, std::ios::binary);
    if (!f) throw std::runtime_error("cannot read " + fs::path(file).filename().string());
    std::string bytes((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    int w = 0, h = 0, n = 0;
    const std::unique_ptr<stbi_us, void (*)(void*)> px(
        stbi_load_16_from_memory(reinterpret_cast<const stbi_uc*>(bytes.data()), int(bytes.size()), &w, &h, &n, 1), stbi_image_free);
    if (!px || w < 2 || h < 2) throw std::runtime_error("not a PNG heightmap: " + fs::path(file).filename().string());
    return fledge::heightsOf({px.get(), size_t(w) * size_t(h)}, w, h, W, H, scale, offset);
}

namespace {

Json exportHeights(const Workspace& ws, const Json& with) {
    const MapData& d = ws.map.data;
    const std::string shown = with.getStr("file"), path = ws.project.dir + "/" + shown;
    const bool detail = with.getBool("detail");
    const int k = detail ? d.detailScale : 1;
    return writeHeightPng(detail ? d.detail : d.corners, d.w * k + 1, d.h * k + 1, path, shown, float(with["scale"].toDouble()));
}

// Into the finer ground with "fine" steps to a cell, which the corners follow, or into the corners.
Json importHeights(Workspace& ws, const Json& with) {
    MapData& d = ws.map.data;
    const int fine = int(with.getInt("fine")), k = std::max(1, fine);
    auto heights = readHeightPng(ws.project.dir + "/" + with.getStr("file"), d.w * k + 1, d.h * k + 1, float(with["scale"].toDouble()), float(with["offset"].toDouble()));
    ws.map.beginEdit();
    if (fine > 0) {
        if (d.detailScale != k) d.detailSplat.clear();
        d.detailScale = k;
        d.detail.swap(heights);
        syncCorners(d, {0, 0, d.w, d.h});
    } else d.corners.swap(heights);
    ws.map.touched();
    return Json::fromBool(true);
}

void checkTypes(const Workspace& ws, const Json& types) {
    for (const auto& t : types.items())
        if (ws.project.rules.findType(t.str()) < 0) throw std::runtime_error("unknown type '" + t.str() + "' (see rules_list)");
}

// Things of "types", or of all, under a round brush: the last one first.
Json thingsUnder(const Workspace& ws, const Json& with) {
    const Json& types = with["types"];
    checkTypes(ws, types);
    const float x = float(with["x"].toDouble()), z = float(with["z"].toDouble()), radius = float(with["radius"].toDouble());
    const auto& all = ws.map.data.entities;
    Json out = Json::array();
    for (int i = int(all.size()) - 1; i >= 0; --i) {
        const DocEntity& e = all[size_t(i)];
        if ((e.x - x) * (e.x - x) + (e.z - z) * (e.z - z) > radius * radius) continue;
        const bool chosen = types.size() == 0 || std::any_of(types.items().begin(), types.items().end(), [&](const Json& t) { return t.str() == e.type; });
        if (chosen) out.push(Json::number(int64_t(i)));
    }
    return out;
}

// Places for new things: x, z, turn and size of each.
Json strewn(const Workspace& ws, const Json& with) {
    checkTypes(ws, with["types"]);
    const MapData& d = ws.map.data;
    std::array<float, 10> rules{};
    for (size_t i = 0; i < rules.size(); ++i) rules[i] = float(with["rules"][i].toDouble());
    const float x = rules[0], z = rules[1], reach = (rules[2] + rules[4]) * (rules[2] + rules[4]);
    std::vector<float> there;
    for (const DocEntity& e : d.entities)
        if ((e.x - x) * (e.x - x) + (e.z - z) * (e.z - z) <= reach) there.insert(there.end(), {e.x, e.z});
    fledge::StrewGround ground{d.w, d.h, 0, {}, {}, d.levels, levelHeight(ws)};
    if (d.detailScale > 0 && d.detail.size() == size_t(d.w * d.detailScale + 1) * size_t(d.h * d.detailScale + 1)) {
        ground.fine = d.detailScale;
        ground.detail = d.detail;
    } else if (d.corners.size() == size_t((d.w + 1) * (d.h + 1))) ground.corners = d.corners;
    Json out = Json::array();
    for (const float v : fledge::strewnThings(ground, rules, uint32_t(with.getInt("seed")), with.getBool("turned"), there)) out.push(exactNumber(v));
    return out;
}

Json sharedFields(const Workspace& ws) {
    Json out = Json::array();
    for (const auto& def : mapFieldDefs(ws.project.rules, ws.map))
        if (!def.perPlayer) out.push(Json::string(def.id));
    return out;
}

} // namespace

std::optional<Json> groundAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "ground.sculpt") return with.getBool("detail") ? sculptDetail(ws, with) : sculptCells(ws, with);
    if (what == "ground.heights") return heightsAt(ws, with);
    if (what == "ground.detail") return detailOf(ws, with);
    if (what == "ground.export") return exportHeights(ws, with);
    if (what == "ground.import") return importHeights(ws, with);
    if (what == "ground.paint") return paintDetailMaterial(ws, with);
    if (what == "ground.fields") return sharedFields(ws);
    if (what == "ground.cover") return groundCover(with);
    if (what == "ground.stones") return pictureStones(ws, with);
    if (what == "ground.under") return thingsUnder(ws, with);
    if (what == "ground.strew") return strewn(ws, with);
    if (what == "ground.zones") {
        (void)terraweave::ErosionZoneSet::parse(with); // says what is wrong
        return Json::fromBool(true);
    }
    return std::nullopt;
}

Json mapRelief(const MapData& d) {
    Json out = Json::object();
    out.set("corners", Json::fromBool(!d.corners.empty()));
    out.set("scale", Json::number(int64_t(d.detailScale)));
    out.set("flat", Json::fromBool(!d.planet() && !d.worldSpace));
    return out;
}

} // namespace nemi::editor
