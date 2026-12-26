#include "PictureStoneOps.h"
#include "ReplayProject.h"
#include "engine/render/MacroNormal.h"
#include "engine/render/Model.h"
#include "engine/render/PictureStones.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace aiverse::editor {
namespace {
namespace fs = std::filesystem;

[[noreturn]] void fail(const std::string& why) { throw std::runtime_error("terrain_picture_stones: " + why); }

render::Image picture(Workspace& ws, const std::string& path) {
    std::ifstream in(inProject(ws, path), std::ios::binary);
    if (!in) fail("'" + path + "' is not in the project");
    const std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    render::Image image;
    if (!render::decodeImage(bytes, image) || image.rgba.empty()) fail("'" + path + "' is not an image the engine reads");
    if (image.width < 16 || image.height < 16) fail("'" + path + "' is too small to show stones");
    return image;
}

// Box average to w x h, never larger than the source in either direction.
std::vector<uint8_t> resized(const render::Image& from, int w, int h) {
    std::vector<uint8_t> out(size_t(w) * size_t(h) * 4);
    for (int y = 0; y < h; ++y) {
        const int y0 = int(int64_t(y) * from.height / h), y1 = std::max(y0 + 1, int(int64_t(y + 1) * from.height / h));
        for (int x = 0; x < w; ++x) {
            const int x0 = int(int64_t(x) * from.width / w), x1 = std::max(x0 + 1, int(int64_t(x + 1) * from.width / w));
            uint32_t sum[4]{};
            for (int j = y0; j < y1; ++j)
                for (int i = x0; i < x1; ++i)
                    for (size_t c = 0; c < 4; ++c) sum[c] += from.rgba[(size_t(j) * size_t(from.width) + size_t(i)) * 4 + c];
            const uint32_t n = uint32_t((y1 - y0) * (x1 - x0));
            for (size_t c = 0; c < 4; ++c) out[(size_t(y) * size_t(w) + size_t(x)) * 4 + c] = uint8_t((sum[c] + n / 2) / n);
        }
    }
    return out;
}

// Normal maps come with green up or green down. Only one of the two is the slope of a surface: its curl is smaller.
void greenAlongRows(std::vector<uint8_t>& normal, int w, int h) {
    const auto slope = [&](int x, int y, size_t c) {
        const size_t i = (size_t((y + h) % h) * size_t(w) + size_t((x + w) % w)) * 4;
        return (double(normal[i + c]) - 127.5) / std::max(double(normal[i + 2]) - 127.5, 6.);
    };
    double same = 0, flipped = 0;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const double a = (slope(x, y + 1, 0) - slope(x, y - 1, 0)) * h, b = (slope(x + 1, y, 1) - slope(x - 1, y, 1)) * w;
            same += (a - b) * (a - b);
            flipped += (a + b) * (a + b);
        }
    if (flipped < same) for (size_t i = 1; i < normal.size(); i += 4) normal[i] = uint8_t(255 - normal[i]);
}

} // namespace

Json pictureStones(Workspace& ws, const Json& terrain, const Json& p) {
    const Json layers = terrain["layers"];
    const Json* layer = nullptr;
    if (layers.isArray())
        for (size_t i = 0; i < layers.size(); ++i)
            if (p["layer"].isNumber() ? int64_t(i) == p.getInt("layer", -1) : layers[i].getStr("id") == p.getStr("layer")) layer = &layers[i];
    if (!layer) fail("layer must be an id or index of terrain.layers");
    const std::string id = layer->getStr("id"), texture = layer->getStr("texture");
    const float scale = float((*layer)["scale"].toDouble(4));
    if (id.empty() || texture.empty() || !(scale > 0)) fail("the layer needs an id, a texture and a scale");
    const render::Image color = picture(ws, texture);

    render::PictureStoneSearch search;
    const auto size = [&](const char* key, float def, float lo, float hi) {
        if (p[key].isNull()) return def;
        const double v = p[key].toDouble(NAN);
        if (!std::isfinite(v) || v <= 0) fail(std::string(key) + " must be a positive number of world units");
        return std::clamp(float(v) / scale, lo, hi);
    };
    search.minSize = size("minSize", search.minSize, .002f, .25f);
    search.maxSize = size("maxSize", search.maxSize, .01f, .5f);
    if (!(search.maxSize > search.minSize)) fail("maxSize must be over minSize");

    std::vector<float> heights;
    int w = 0, h = 0;
    const std::string high = p.getStr("height"), normal = layer->getStr("normal");
    if (!high.empty()) {
        const render::Image map = picture(ws, high);
        w = std::min(map.width, 1024); h = std::min(map.height, 1024);
        const auto px = resized(map, w, h);
        heights.resize(size_t(w) * size_t(h));
        for (size_t i = 0; i < heights.size(); ++i) heights[i] = float(px[i * 4]) / 255;
        search.depth = size("depth", search.depth, .0005f, 1.f);
    } else if (!normal.empty()) {
        const render::Image map = picture(ws, normal);
        w = std::min(map.width, int(render::macro::maxNormalTileSide)); h = std::min(map.height, int(render::macro::maxNormalTileSide));
        auto px = resized(map, w, h);
        greenAlongRows(px, w, h);
        render::macro::NormalTileInput in;
        in.width = uint32_t(w); in.height = uint32_t(h);
        in.normalRgba = px;
        in.maxDisplacementMetres = 1;           // a tile counts as one metre here
        in.maxIterations = 2048;
        in.relativeTolerance = 1e-3;
        render::macro::NormalHeightTile tile;
        std::string error;
        if (!render::macro::buildNormalHeightTile(in, tile, &error)) fail("'" + normal + "': " + error);
        heights = std::move(tile.heights);
        search.depth = 1;
    } else fail("give height: layer '" + id + "' has no normal map to read the heights from");
    // Fewer than five pixels across is no shape.
    search.minSize = std::max(search.minSize, 5.f / float(std::min(w, h)));

    std::vector<uint8_t> small;
    if (color.width >= w && color.height >= h) small = resized(color, w, h);
    else {                                      // a colour map smaller than the heights: nearest
        small.resize(size_t(w) * size_t(h) * 4);
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
                std::copy_n(&color.rgba[(size_t(y * color.height / h) * size_t(color.width) + size_t(x * color.width / w)) * 4], 4, &small[(size_t(y) * size_t(w) + size_t(x)) * 4]);
    }
    const auto stones = render::findPictureStones(uint32_t(w), uint32_t(h), heights, small, search);

    Json r = Json::object();
    r.set("ok", Json::fromBool(true));
    r.set("layer", Json::string(id));
    r.set("stones", Json::number(int64_t(stones.size())));
    if (!stones.empty()) {
        r.set("largest", Json::number(double(stones.front().size * scale), 4));
        r.set("smallest", Json::number(double(stones.back().size * scale), 4));
    }
    r.set("applied", Json::fromBool(false));
    if (stones.empty() || !p.getBool("apply", true)) return r;

    const std::string file = fs::path(texture).replace_extension(".stones.json").generic_string();
    {
        std::ofstream out(inProject(ws, file), std::ios::binary | std::ios::trunc);
        out << render::pictureStonesToJson(stones).dump() << "\n";
        if (!out) fail("cannot write '" + file + "'");
    }
    Json cover = terrain["groundCover"].isObject() ? terrain["groundCover"] : Json::object(), kinds = Json::array(), kind = Json::object();
    bool known = false;
    kind.set("id", Json::string(id + "-stones"));
    if (cover["kinds"].isArray())
        for (const auto& k : cover["kinds"].items()) {
            const bool own = k["stones"].isString() && k.getStr("layer") == id;
            if (!own) { kinds.push(k); continue; }
            if (known) continue;
            known = true;
            kind = k;                           // keeps radius, bury, models the author chose
            kind.set("stones", Json::string(file));
            if (p.has("castShadow")) kind.set("castShadow", p["castShadow"]);
            kinds.push(kind);
        }
    if (!known) {
        kind.set("stones", Json::string(file));
        kind.set("layer", Json::string(id));
        if (p.has("castShadow")) kind.set("castShadow", p["castShadow"]);
        kinds.push(kind);
    }
    cover.set("kinds", kinds);
    Json q = Json::object();
    q.set("cover", cover);
    const Json applied = ws.call("terrain_ground_cover", q);
    if (!applied.getBool("ok", false)) return applied;
    r.set("applied", Json::fromBool(true));
    r.set("file", Json::string(file));
    r.set("cover", applied["cover"]);
    return r;
}

} // namespace aiverse::editor
