#include "PictureStoneOps.h"
#include "ReplayProject.h"
#include "SoundGenOps.h"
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

Json pictureStones(Workspace& ws, const Json& with) {
    const render::Image color = picture(ws, with.getStr("texture"));
    render::PictureStoneSearch search;
    search.minSize = float(with["minSize"].toDouble());
    search.maxSize = float(with["maxSize"].toDouble());
    search.depth = float(with["depth"].toDouble());

    std::vector<float> heights;
    int w = 0, h = 0;
    const std::string high = with.getStr("height"), normal = with.getStr("normal");
    if (!high.empty()) {
        const render::Image map = picture(ws, high);
        w = std::min(map.width, 1024); h = std::min(map.height, 1024);
        const auto px = fledge::averagedPicture(pixelsOf(map), w, h, true);
        heights.resize(size_t(w) * size_t(h));
        for (size_t i = 0; i < heights.size(); ++i) heights[i] = float(px[i * 4]) / 255;
    } else {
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
    }
    // Fewer than five pixels across is no shape.
    search.minSize = std::max(search.minSize, 5.f / float(std::min(w, h)));

    // a colour map smaller than the heights: nearest
    const auto small = fledge::averagedPicture(pixelsOf(color), w, h, color.width >= w && color.height >= h);
    const auto stones = render::findPictureStones(uint32_t(w), uint32_t(h), heights, small, search);

    if (const std::string file = with.getStr("file"); !file.empty() && !stones.empty()) {
        std::ofstream out(inProject(ws, file), std::ios::binary | std::ios::trunc);
        out << render::pictureStonesToJson(stones).dump() << "\n";
        if (!out) fail("cannot write '" + file + "'");
    }
    Json out = Json::object();
    out.set("stones", Json::number(int64_t(stones.size())));
    if (!stones.empty()) {
        out.set("largest", exactNumber(stones.front().size));
        out.set("smallest", exactNumber(stones.back().size));
    }
    return out;
}

} // namespace nemi::editor
