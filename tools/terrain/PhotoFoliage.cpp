#include "PhotoFoliage.h"
#include "tools/atlas/AtlasMesh.h"
#include "tools/branding/BrandImage.h"
#include <aiverselib/modeling/ImageMatch.h>

#include <algorithm>
#include <cmath>
#include <fstream>
#include <numbers>
#include <stdexcept>
#include <utility>

namespace aiverse::terrain_export {
namespace {
namespace fs = std::filesystem;
constexpr size_t kMaxBytes = 16 * 1024 * 1024;
constexpr int kMaxTexture = 2048;

atlas::Image cutout(const atlas::Image& source, const modeling::Silhouette& mask) {
    if (!mask.pixels || mask.maxX <= mask.minX || mask.maxY <= mask.minY)
        throw std::invalid_argument("No usable plant silhouette. Use a contrasting backdrop or transparent PNG.");
    atlas::Image crop{mask.maxX - mask.minX + 1, mask.maxY - mask.minY + 1, {}};
    crop.rgba.resize(size_t(crop.width) * crop.height * 4);
    for (int y = 0; y < crop.height; ++y) {
        for (int x = 0; x < crop.width; ++x) {
            const int sx = mask.minX + x, sy = mask.minY + y;
            if (mask.mask[size_t(sy) * source.width + sx])
                std::copy_n(source.px(sx, sy), 4, crop.px(x, y));
        }
    }
    return crop;
}

// Extend pigment one texel beyond the cutout to keep bilinear samples off the backdrop.
// Approximate fine relief from pigment gradients, ignoring the discontinuity at the edge.
render::Image detailNormals(atlas::Image& color) {
    render::Image normal;
    normal.name = "Plant normal";
    normal.width = color.width;
    normal.height = color.height;
    normal.repeat = false;
    normal.rgba.resize(color.rgba.size());
    const auto luma = [](const uint8_t* p) { return (p[0] + 2 * p[1] + p[2]) / 1020.f; };
    for (int y = 0; y < color.height; ++y) {
        for (int x = 0; x < color.width; ++x) {
            auto* p = color.px(x, y);
            auto sample = [&](int dx, int dy) {
                const auto* q = color.px(std::clamp(x + dx, 0, color.width - 1),
                                         std::clamp(y + dy, 0, color.height - 1));
                if (!p[3] && q[3]) std::copy_n(q, 3, p);
                return q[3] ? luma(q) : luma(p);
            };
            const float left = sample(-1, 0), right = sample(1, 0);
            const float up = sample(0, -1), down = sample(0, 1);
            const auto n = render::normalize(render::float3{p[3] ? left - right : 0.f,
                                                          p[3] ? up - down : 0.f, 1.f});
            auto* dst = normal.rgba.data() + (size_t(y) * color.width + x) * 4;
            int c = 0;
            for (float v : {n.x, n.y, n.z}) dst[c++] = uint8_t(std::lround((v + 1.f) * 127.5f));
            dst[3] = 255;
        }
    }
    return normal;
}

// Pixel edges map to UV edges. Reverse the image-space fan winding because Y points up in a model.
// A centre vertex lets the WindRig interpolate a bend between the root and tip on the two near tiers.
void appendTier(render::Model& model, const atlas::Image& image, const std::vector<float>& outline,
                float rootX, float height, int planes, bool fan) {
    render::Primitive part;
    part.firstVertex = uint32_t(model.vertices.size());
    part.firstIndex = uint32_t(model.indices.size());
    const uint32_t count = uint32_t(outline.size() / 2);
    float cx = 0, cy = 0;
    for (uint32_t i = 0; i < count; ++i) {
        cx += outline[2 * i] / count;
        cy += outline[2 * i + 1] / count;
    }
    for (int plane = 0; plane < planes; ++plane) {
        const float angle = std::numbers::pi_v<float> * plane / planes;
        const float c = std::cos(angle), s = std::sin(angle);
        const uint32_t base = uint32_t(model.vertices.size());
        auto vertex = [&](float x, float y) {
            render::ModelVertex v;
            const float horizontal = (x - rootX) * height / image.height;
            v.pos = {horizontal * c, (image.height - y) * height / image.height, horizontal * s};
            v.nrm = {-s, 0, c};
            v.uv = {x / image.width, y / image.height};
            model.vertices.push_back(v);
        };
        for (uint32_t i = 0; i < count; ++i) vertex(outline[2 * i], outline[2 * i + 1]);
        if (fan) vertex(cx, cy);
        for (uint32_t i = fan ? 0 : 1; i < (fan ? count : count - 1); ++i) {
            model.indices.push_back(fan ? base + count : base);
            model.indices.push_back(base + (i + 1) % count);
            model.indices.push_back(base + i);
        }
    }
    part.vertexCount = uint32_t(model.vertices.size()) - part.firstVertex;
    part.indexCount = uint32_t(model.indices.size()) - part.firstIndex;
    auto& mesh = model.meshes.emplace_back();
    mesh.name = "Plant LOD" + std::to_string(model.meshes.size() - 1);
    mesh.primitives.push_back(part);
}

std::string windSidecar(float height) {
    auto spec = Json::parse(R"({"skeleton":[{"name":"stem","mask":"branch","pivot":[0,0,0],"tip":[0,1,0]}]})");
    spec.member("skeleton").at(0).member("tip").at(1) = Json::number(double(height), 4);
    return spec.dump();
}
struct Selection {
    atlas::Image image;
    modeling::Silhouette mask;
};

// GPU-TWIN: exempt — bounded one-off authoring bake, no per-frame work.
// Foreground classification reuses modeling.silhouette_match and its existing GPU twin.
Selection selectPlant(const std::string& encodedImage, PhotoFoliageSettings settings) {
    if (settings.heightCm < 1 || settings.heightCm > 1000)
        throw std::invalid_argument("Plant height must be 1..1000 cm.");
    if (settings.threshold < 1 || settings.threshold > 255)
        throw std::invalid_argument("Background threshold must be 1..255.");
    if (settings.textureSize != 256 && settings.textureSize != 512 &&
        settings.textureSize != 1024 && settings.textureSize != kMaxTexture)
        throw std::invalid_argument("Texture size must be 256, 512, 1024 or 2048.");
    if (settings.maskMode != "auto" && settings.maskMode != "color" && settings.maskMode != "alpha")
        throw std::invalid_argument("Mask must be auto, color or alpha.");
    render::Image decoded;
    if (!render::decodeTextureGraphRaster(encodedImage, 4096u * 4096u, decoded))
        throw std::invalid_argument("Expected a PNG or JPEG up to 4096 pixels per side and 16 MiB.");
    atlas::Image image{decoded.width, decoded.height, std::move(decoded.rgba)};
    const int extent = std::max(image.width, image.height);
    if (extent > kMaxTexture) {
        image = branding::resize(image, std::max(1, image.width * kMaxTexture / extent),
                                 std::max(1, image.height * kMaxTexture / extent));
    }
    auto options = Json::object();
    options.set("threshold", Json::number(int64_t(settings.threshold)));
    options.set("mode", Json::string(settings.maskMode));
    auto mask = modeling::extractSilhouette(image.rgba, image.width, image.height, options);
    return {std::move(image), std::move(mask)};
}
} // namespace

std::string previewPhotoFoliage(const std::string& encodedImage, PhotoFoliageSettings settings) {
    auto [image, mask] = selectPlant(encodedImage, settings);
    // Keep source RGB under the transparent pixels so the artist can restore missed leaves.
    for (size_t i = 0; i < mask.mask.size(); ++i)
        if (!mask.mask[i]) image.rgba[4 * i + 3] = 0;
    return modeling::encodeRgbaPng(image.rgba, image.width, image.height);
}

PhotoFoliagePack bakePhotoFoliage(const std::string& encodedImage, PhotoFoliageSettings settings) {
    auto [image, mask] = selectPlant(encodedImage, settings);
    auto color = cutout(image, mask);
    // Centre on the stem at the soil line, even when the crown leans to one side.
    float rootX = 0;
    int roots = 0;
    for (int x = 0; x < color.width; ++x) {
        if (color.px(x, color.height - 1)[3]) {
            rootX += x + .5f;
            ++roots;
        }
    }
    if (!roots) throw std::invalid_argument("Plant silhouette has no visible base.");
    rootX /= roots;
    const float height = settings.heightCm * .01f;
    const std::vector<float> quad{0, 0, float(color.width), 0, float(color.width), float(color.height),
                                  0, float(color.height)};
    auto outline = atlas::buildMesh(color, 12);
    if (outline.empty()) outline = quad;

    render::Model model;
    auto& material = model.materials.emplace_back();
    material.name = "Photo foliage";
    material.alpha = render::AlphaMode::Mask;
    material.doubleSided = true;
    material.vertexColors = false;
    material.thinTransmission = .35f;
    material.baseTex = 0;
    material.normalTex = 1;
    appendTier(model, color, outline, rootX, height, 3, true);
    appendTier(model, color, outline, rootX, height, 2, true);
    appendTier(model, color, quad, rootX, height, 2, false);
    model.meshes[0].lods = {{1, 128.f}, {2, 32.f}};
    auto& node = model.nodes.emplace_back();
    node.name = "Plant";
    node.mesh = 0;
    render::generateTangents(model.vertices, model.indices, 0, uint32_t(model.indices.size()));
    // Keep the pivot, mesh and wind weights independent of texture resolution.
    if (std::max(color.width, color.height) > settings.textureSize)
        color = branding::fitContain(color, settings.textureSize, settings.textureSize);
    auto normal = detailNormals(color);
    auto& albedo = model.images.emplace_back();
    albedo.name = "Plant cutout";
    albedo.repeat = false;
    albedo.width = color.width;
    albedo.height = color.height;
    albedo.rgba = std::move(color.rgba);
    model.images.push_back(std::move(normal));
    model.finalize();

    auto catalog = Json::parse(R"({"version":1,"plants":[{"file":"plant.glb","kind":"photo","wind":"plant.glb.wind.json"}]})");
    auto& plant = catalog.member("plants").at(0);
    plant.set("heightCm", Json::number(int64_t(settings.heightCm)));
    plant.set("mask", Json::string(mask.classify.alphaMode ? "alpha" : "color"));
    plant.set("threshold", Json::number(int64_t(settings.threshold)));
    plant.set("textureWidth", Json::number(int64_t(color.width)));
    plant.set("textureHeight", Json::number(int64_t(color.height)));
    auto triangles = Json::array(), notes = Json::array();
    for (const auto& mesh : model.meshes)
        triangles.push(Json::number(int64_t(mesh.primitives.front().indexCount / 3)));
    for (const auto& note : mask.notes) notes.push(Json::string(note));
    plant.set("triangles", triangles);
    plant.set("notes", notes);
    return {modeling::exportGlb(model), windSidecar(height), catalog.dump()};
}

void exportPhotoFoliage(const fs::path& source, const fs::path& output, PhotoFoliageSettings settings, bool previewOnly) {
    std::error_code error;
    if (output.empty() || fs::exists(output, error) || error)
        throw std::invalid_argument("Expected a new, accessible output directory.");
    std::ifstream input(source, std::ios::binary | std::ios::ate);
    const auto size = input.tellg();
    if (size <= 0 || size > std::streamoff(kMaxBytes)) throw std::invalid_argument("Cannot read photo or exceeds 16 MiB.");
    std::string bytes(size_t(size), '\0');
    input.seekg(0);
    if (!input.read(bytes.data(), std::streamsize(bytes.size()))) throw std::runtime_error("Cannot read photo.");
    PhotoFoliagePack pack;
    std::string preview;
    if (previewOnly) preview = previewPhotoFoliage(bytes, settings);
    else pack = bakePhotoFoliage(bytes, settings);
    if (!fs::create_directories(output, error) || error) throw std::runtime_error("Expected a new output directory.");
    auto write = [&](const char* name, const std::string& data) {
        std::ofstream file(output / name, std::ios::binary);
        file.write(data.data(), std::streamsize(data.size()));
        file.close();
        if (!file) throw std::runtime_error("Cannot write plant pack.");
    };
    try {
        if (previewOnly) {
            write("preview.png", preview);
            return;
        }
        write("plant.glb", pack.glb);
        write("plant.glb.wind.json", pack.wind);
        write("catalog.json", pack.catalog);
    } catch (...) {
        std::error_code ignored;
        for (auto name : {"plant.glb", "plant.glb.wind.json", "catalog.json", "preview.png"}) fs::remove(output / name, ignored);
        fs::remove(output, ignored);
        throw;
    }
}

} // namespace aiverse::terrain_export
