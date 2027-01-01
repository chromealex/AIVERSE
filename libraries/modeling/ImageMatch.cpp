// Modeling library: model from a picture. The work is in engine/fledge/view_draw.fdg (the picture of a model), view_match.fdg and
// silhouettes.fdg (the silhouettes); here the model is walked through, pictures are read and PNG files are made.
//
// GPU-TWIN: exempt — shading, connected-component cleanup, boundary chaining and Douglas-Peucker simplification are sequential or
// per-request control work run once per MCP call (catalog modeling.image_contour). Rasterization (modeling.view_raster) and silhouette
// classification / comparison (modeling.silhouette_match) are twinned in GpuImageMatch.h.
#include <nemilib/modeling/ImageMatch.h>
#include "engine/fledge/Call.h"
// PNG output: static stb_image_write copy (Export.cpp has its own static copy for GLB textures).
#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
#include "stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace nemi::modeling {
using namespace fledge::detail;
namespace {

static_assert(sizeof(ScreenTriangle) == sizeof(ScreenTri) && sizeof(ClassifyParams) == sizeof(Telling) && sizeof(render::ModelVertex) == sizeof(DraftVertex));

void need(int32_t failed) { if (failed) require(false, nemi_fdg_error()); }
Json document(const fl_str& written) { return Json::parse(text(written)); }

Bounds box(const Silhouette& p) { return {.left = p.minX, .top = p.minY, .right = p.maxX, .bottom = p.maxY, .count = p.pixels}; }

PaintFrame place(const render::mat4& m) {
    const auto column = [&](int c) { return vec3{m.at(0, c), m.at(1, c), m.at(2, c)}; };
    return {.x = column(0), .y = column(1), .z = column(2), .at = column(3)};
}

template <class T> auto all(const std::vector<T>& list) { return items(std::span(list)); }
template <class T> auto one(T& of) { return items(std::span(&of, 1)); }

} // namespace

ViewSpec viewSpec(const Json& p) {
    const ThreadMemory memory;
    ViewWish w{};
    fl_str view{};
    need(nemi_fdg_view_wish(given(p.dump(-1)), one(w), &view));
    return {.view = text(view), .yaw = w.yaw, .pitch = w.pitch, .ortho = w.flat, .fov = w.angle, .width = w.wide, .height = w.high, .margin = w.margin,
            .outline = w.edges};
}

ViewRaster rasterizeView(const std::vector<ScreenTriangle>& triangles, int width, int height) {
    const size_t pixels = size_t(width) * size_t(height);
    ViewRaster r{.width = width, .height = height, .depth = std::vector<float>(pixels), .triangle = std::vector<int32_t>(pixels)};
    const ThreadMemory memory;
    nemi_fdg_view_raster(all(triangles), width, height, all(r.depth), all(r.triangle));
    return r;
}

ViewRender renderView(const Model& model, const ViewSpec& spec) {
    ViewRender out;
    std::vector<ViewTri> world;
    const ThreadMemory memory;
    for (size_t i = 0; i < model.nodes.size(); ++i) {
        const auto& node = model.nodes[i];
        out.nodeNames.push_back(node.name);
        if (node.mesh < 0) continue;
        for (const auto& primitive : model.meshes[size_t(node.mesh)].primitives) {
            vec3 color{.8f, .8f, .8f};
            if (primitive.material >= 0 && size_t(primitive.material) < model.materials.size()) {
                const auto c = model.materials[size_t(primitive.material)].baseColor;
                color = {c.x, c.y, c.z};
            }
            const size_t from = world.size(), count = primitive.indexCount / 3;
            require(from + count <= 2000000, "model has more than 2 million triangles");
            world.resize(from + count);
            nemi_fdg_view_faces(place(model.bindWorld[i]), all(model.vertices), view(std::span(model.indices).subspan(primitive.firstIndex, count * 3)), color,
                                int32_t(i), items(std::span(world).subspan(from)));
        }
    }
    const size_t pixels = size_t(spec.width) * size_t(spec.height);
    out.raster = {.width = spec.width, .height = spec.height, .depth = std::vector<float>(pixels), .triangle = std::vector<int32_t>(pixels)};
    out.rgba.resize(pixels * 4);
    out.triangles.resize(world.size());
    out.triangleNode.resize(world.size());
    const ViewWish wish{.yaw = spec.yaw, .pitch = spec.pitch, .angle = spec.fov, .margin = spec.margin, .wide = spec.width, .high = spec.height,
                        .flat = spec.ortho, .edges = spec.outline};
    ViewSeen seen{};
    fl_str camera{};
    need(nemi_fdg_view_draw(all(world), given(spec.view), wish, all(out.triangles), all(out.triangleNode), all(out.raster.depth), all(out.raster.triangle),
                            all(out.rgba), one(seen), &camera));
    out.triangles.resize(size_t(seen.count));
    out.triangleNode.resize(size_t(seen.count));
    out.metresPerPixel = seen.metres;
    out.right = value(seen.right), out.up = value(seen.up), out.forward = value(seen.forward);
    out.low = value(seen.low), out.high = value(seen.high);
    out.camera = document(camera);
    return out;
}

// ---------------------------------------------------------------- pictures
bool decodeReferenceImage(const std::string& bytes, std::vector<uint8_t>& rgba, int& width, int& height, std::string& error) {
    render::Image image;
    if (bytes.empty() || !render::decodeTextureGraphRaster(bytes, size_t(4096) * 4096, image) || image.rgba.empty()) {
        error = "picture must be a PNG or JPEG of at most 4096 x 4096 pixels";
        return false;
    }
    width = image.width;
    height = image.height;
    rgba = std::move(image.rgba);
    return rgba.size() == size_t(width) * size_t(height) * 4;
}

uint32_t classifySilhouettePixel(uint32_t rgba, const ClassifyParams& p) { return nemi_fdg_likeness_inside(rgba, value(p)); }

Silhouette extractSilhouette(const std::vector<uint8_t>& rgba, int width, int height, const Json& o) {
    require(width > 0 && height > 0 && rgba.size() == size_t(width) * size_t(height) * 4, "picture size mismatch");
    Silhouette s;
    s.width = width, s.height = height;
    s.mask.resize(size_t(width) * size_t(height));
    const ThreadMemory memory;
    Bounds b{};
    fl_arr_str notes{};
    need(nemi_fdg_likeness_find(all(rgba), width, height, given(o.dump(-1)), all(s.mask), one(s.classify), one(b), &notes));
    s.minX = b.left, s.minY = b.top, s.maxX = b.right, s.maxY = b.bottom, s.pixels = b.count;
    s.notes = texts(notes);
    return s;
}

// ---------------------------------------------------------------- comparison
MaskCompare compareMasks(const std::vector<uint32_t>& modelMask, int width, int height, const std::vector<uint32_t>& pictureMask, int pictureWidth,
                         const std::vector<uint32_t>& mapX, const std::vector<uint32_t>& mapY) {
    MaskCompare c;
    c.classes.resize(size_t(width) * size_t(height));
    c.rows.resize(size_t(height) * 4);
    c.cols.resize(size_t(width) * 4);
    const ThreadMemory memory;
    nemi_fdg_likeness_compare(all(modelMask), width, height, all(pictureMask), pictureWidth, all(mapX), all(mapY), all(c.classes), all(c.rows), all(c.cols),
                              items(std::span(c.counts)));
    return c;
}

bool silhouetteMapping(const std::vector<uint32_t>& modelMask, int width, int height, const Silhouette& p, const std::string& fit,
                       std::vector<uint32_t>& mapX, std::vector<uint32_t>& mapY) {
    mapX.resize(size_t(width));
    mapY.resize(size_t(height));
    const ThreadMemory memory;
    bool met = false;
    need(nemi_fdg_likeness_mapping(all(modelMask), width, height, box(p), p.width, p.height, given(fit), all(mapX), all(mapY), &met));
    return met;
}

Json matchSilhouettes(const ViewRender& render, const Silhouette& picture, const Json& o, std::vector<uint8_t>* overlay) {
    const MatchView v{.wide = render.raster.width, .high = render.raster.height, .picture_wide = picture.width, .picture_high = picture.height,
                      .metres = render.metresPerPixel, .bands = std::clamp(int(o.getInt("bands", 10)), 2, 50)};
    const std::string fit = o.getStr("fit", "height"), right = render.camera.getStr("screenRight"), up = render.camera.getStr("screenUp");
    std::vector<uint8_t> painted;
    if (overlay) painted = render.rgba;
    const ThreadMemory memory;
    fl_str report{};
    need(nemi_fdg_likeness_report(all(render.raster.triangle), v, all(picture.mask), box(picture), given(right), given(up), given(fit), all(painted), &report));
    Json made = document(report);
    if (overlay && !made.has("error")) *overlay = std::move(painted);
    return made;
}

// ---------------------------------------------------------------- contours
Json silhouetteContours(const Silhouette& p, float height, float tolerance) {
    const ThreadMemory memory;
    fl_str made{};
    need(nemi_fdg_likeness_outlines(all(p.mask), p.width, p.height, box(p), height, tolerance, &made));
    return document(made);
}

Json latheProfile(const Silhouette& p, float height, int samples) {
    const ThreadMemory memory;
    fl_str made{};
    need(nemi_fdg_likeness_turned(all(p.mask), p.width, p.height, box(p), height, samples, &made));
    return document(made);
}

Json silhouetteSummary(const Silhouette& p, int bands) {
    const ThreadMemory memory;
    return document(nemi_fdg_likeness_summary(all(p.mask), p.width, p.height, box(p), GivenTexts(p.notes), bands));
}

std::string encodeRgbaPng(const std::vector<uint8_t>& rgba, int width, int height) {
    std::string out;
    require(rgba.size() == size_t(width) * size_t(height) * 4, "image size mismatch");
    stbi_write_png_to_func([](void* ctx, void* data, int size) { static_cast<std::string*>(ctx)->append(static_cast<const char*>(data), size_t(size)); },
                           &out, width, height, 4, rgba.data(), width * 4);
    return out;
}

std::vector<uint8_t> maskImage(const Silhouette& p) {
    std::vector<uint8_t> img(p.mask.size() * 4);
    const ThreadMemory memory;
    nemi_fdg_likeness_paint(all(p.mask), all(img));
    return img;
}

} // namespace nemi::modeling
