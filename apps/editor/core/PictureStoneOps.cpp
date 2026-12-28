#include "PictureStoneOps.h"
#include "ReplayProject.h"
#include "apps/editor/fledge/Pictures.h"
#include "engine/render/MacroNormal.h"
#include "engine/render/Model.h"
#include "engine/render/PictureStones.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace nemi::editor {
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

fledge::Pixels pixelsOf(const render::Image& image) { return {image.rgba, image.width, image.height}; }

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
        const auto px = fledge::averagedPicture(pixelsOf(map), w, h, true);
        heights.resize(size_t(w) * size_t(h));
        for (size_t i = 0; i < heights.size(); ++i) heights[i] = float(px[i * 4]) / 255;
        search.depth = size("depth", search.depth, .0005f, 1.f);
    } else if (!normal.empty()) {
        const render::Image map = picture(ws, normal);
        w = std::min(map.width, int(render::macro::maxNormalTileSide)); h = std::min(map.height, int(render::macro::maxNormalTileSide));
        auto px = fledge::averagedPicture(pixelsOf(map), w, h, true);
        fledge::turnGreenDown({px, w, h});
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

    // a colour map smaller than the heights: nearest
    const auto small = fledge::averagedPicture(pixelsOf(color), w, h, color.width >= w && color.height >= h);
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

} // namespace nemi::editor
