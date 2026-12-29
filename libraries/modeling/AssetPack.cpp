// Modeling library: a set of documents as a package of the catalog of assets (docs/modeling-packages.md). What the package says and its
// pictures are made in engine/fledge/model_pack.fdg; tools/pkg/publish_package.py has the last word about it before a pull request.
// GPU-TWIN: exempt: offline, once for a package.
#include "SceneRows.h"
#include <nemilib/modeling/AssetPack.h>
// JPEG files: a static copy of stb_image_write, until Fledge has a package for them that every platform can build.
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
#include <algorithm>

namespace nemi::modeling {
namespace {
constexpr size_t kMostPreviewBytes = 1024 * 1024; // the limit of the catalog
constexpr int kThumb = 256;

std::vector<uint8_t> bytes(const fl_arr_u8& made) { return {made.ptr, made.ptr + made.len}; }

std::vector<uint8_t> tile(const std::vector<uint8_t>& from, int width, int height, int channels, int side) {
    const fledge::detail::ThreadMemory memory;
    fl_arr_u8 out{};
    need(nemi_fdg_modeling_tile(all(from), width, height, channels, side, side, &out));
    return bytes(out);
}

std::vector<uint8_t> sheetOf(size_t models, const std::vector<uint8_t>& tiles) {
    const fledge::detail::ThreadMemory memory;
    fl_arr_u8 out{};
    need(nemi_fdg_modeling_sheet(int32_t(models), all(tiles), &out));
    return bytes(out);
}

std::string jpegUnderLimit(const std::vector<uint8_t>& rgb, int width) {
    for (const int quality : {90, 82, 74, 66, 58, 50}) {
        auto file = encodeJpeg(rgb, width, int(rgb.size() / 3 / size_t(width)), quality);
        if (file.size() <= kMostPreviewBytes) return file;
    }
    require(false, "preview does not fit into 1 MB");
    return {};
}

// [triangles, [[mesh, most pixels], ..]] of each mesh.
Json levelsOf(const Model& model) {
    auto out = Json::array();
    for (const MeshDef& mesh : model.meshes) {
        int64_t triangles = 0;
        for (const Primitive& p : mesh.primitives) triangles += p.indexCount / 3;
        auto one = Json::array(), levels = Json::array();
        for (const ModelLod& l : mesh.lods) {
            auto level = Json::array();
            level.push(Json::number(int64_t(l.mesh))), level.push(same(l.maxPixels));
            levels.push(level);
        }
        one.push(Json::number(triangles)), one.push(levels);
        out.push(one);
    }
    return out;
}
} // namespace

std::string contentHash(const std::string& content) {
    const fledge::detail::ThreadMemory memory;
    return std::string(fledge::detail::text(nemi_fdg_modeling_mark(fledge::detail::items(std::span(reinterpret_cast<const uint8_t*>(content.data()), content.size())))));
}

std::string encodeJpeg(const std::vector<uint8_t>& rgb, int width, int height, int quality) {
    require(width > 0 && height > 0 && rgb.size() == size_t(width) * size_t(height) * 3, "jpeg: pixel buffer size");
    std::string out;
    stbi_write_jpg_to_func([](void* to, void* data, int size) { static_cast<std::string*>(to)->append(static_cast<const char*>(data), size_t(size)); }, &out, width, height, 3, rgb.data(),
                           std::clamp(quality, 1, 100));
    require(!out.empty(), "jpeg encoding failed");
    return out;
}

std::vector<uint8_t> renderThumbnail(const Model& model, int width, int height, float yaw, float pitch) {
    require(width > 0 && height > 0, "thumbnail size must be 1..4096");
    const auto camera = previewCamera(model, yaw, pitch);
    return SceneRows(model).thumbnail(width, height, camera.proj(float(width) / float(height), true) * camera.view(), camera.eye());
}

Json assetPackSpec(const Json& spec) { return done("pack spec", {spec}); }

AssetPack buildAssetPack(const Json& asked, const std::vector<AssetPackInput>& inputs, const std::atomic<bool>* cancel) {
    const Json spec = assetPackSpec(asked);
    const auto& listed = spec["models"].items();
    require(inputs.size() == listed.size(), "one document per listed model is required");
    const bool sources = spec.getBool("includeSources"), thumbs = spec.getBool("thumbnails");
    const float yaw = float(spec["previewYaw"].toDouble()), pitch = float(spec["previewPitch"].toDouble());
    const int side = nemi_fdg_modeling_tile_side(int32_t(inputs.size()));

    AssetPack pack;
    std::vector<uint8_t> tiles;
    auto models = Json::array(), warnings = Json::array();
    int64_t drawn = 0;
    for (size_t i = 0; i < inputs.size(); ++i) {
        if (cancel && cancel->load()) require(false, "pack export cancelled");
        const auto& in = inputs[i];
        require(in.name == listed[i].getStr("name"), "documents must follow the order of models");
        require(in.document.isObject(), "model '" + in.name + "' has no document");
        const auto built = build(done("pack document", {in.document, spec}), cancel);
        require(built.model && !built.model->meshes.empty(), "model '" + in.name + "' is empty");
        const Model& model = *built.model;
        auto glb = exportGlb(model);

        auto facts = Json::object();
        facts.set("clips", Json::number(int64_t(model.clips.size())));
        facts.set("documentHash", Json::string(contentHash(in.document.dump(-1))));
        facts.set("glbSha", Json::string(contentHash(glb)));
        facts.set("bytes", Json::number(int64_t(glb.size())));
        facts.set("sources", Json::fromBool(sources));
        facts.set("thumbnails", Json::fromBool(thumbs));
        const Json told = SceneRows(model).seen("pack", {listed[i], levelsOf(model), facts});
        models.push(told[0]);
        for (const Json& w : told[1].items()) warnings.push(w);
        pack.files.push_back({"files/" + in.name + ".glb", std::move(glb)});
        if (sources) pack.files.push_back({"files/source/" + in.name + ".model.json", in.document.dump(2) + "\n"});

        // the frame of the engine, else a picture of our own
        render::Image frame;
        int width = std::max(kThumb, side), height = width, channels = 3;
        std::vector<uint8_t> picture;
        if (!in.previewImage.empty() && render::decodeImage(in.previewImage, frame) && frame.width > 0 && frame.height > 0 && frame.rgba.size() >= size_t(frame.width) * size_t(frame.height) * 4) {
            ++drawn;
            picture.assign(frame.rgba.begin(), frame.rgba.end());
            width = frame.width, height = frame.height, channels = 4;
        } else picture = renderThumbnail(model, width, height, yaw, pitch);
        if (i < 36) {
            const auto one = tile(picture, width, height, channels, side);
            tiles.insert(tiles.end(), one.begin(), one.end());
        }
        if (thumbs) pack.files.push_back({"files/thumbnails/" + in.name + ".jpg", encodeJpeg(tile(picture, width, height, channels, kThumb), kThumb, kThumb, 88)});
    }
    pack.files.push_back({"preview.jpg", jpegUnderLimit(sheetOf(inputs.size(), tiles), 1280)});

    int64_t size = 0;
    for (const auto& f : pack.files) size += int64_t(f.bytes.size());
    auto made = Json::array();
    for (const int64_t v : {drawn, int64_t(pack.files.size()), size}) made.push(Json::number(v));
    const Json papers = done("pack papers", {spec, models, warnings, made});
    pack.files.push_back({"files/catalog.json", papers.getStr("catalogText")});
    pack.files.push_back({"README.md", papers.getStr("readme")});
    pack.files.push_back({"aiverse.package.json", papers.getStr("manifestText")});
    std::sort(pack.files.begin(), pack.files.end(), [](const auto& a, const auto& b) { return a.path < b.path; });
    pack.manifest = papers["manifest"], pack.catalog = papers["catalog"], pack.report = papers["report"];
    return pack;
}

} // namespace nemi::modeling
