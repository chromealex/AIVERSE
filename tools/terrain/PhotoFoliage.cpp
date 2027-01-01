#include "PhotoFoliage.h"
#include "apps/editor/fledge/Plant.h"
#include "tools/atlas/AtlasMesh.h"
#include "tools/branding/BrandImage.h"
#include <nemilib/modeling/ImageMatch.h>

#include <algorithm>
#include <cmath>
#include <fstream>
#include <numbers>
#include <stdexcept>
#include <utility>

namespace nemi::terrain_export {
namespace {
namespace fs = std::filesystem;
constexpr size_t kMaxBytes = 16 * 1024 * 1024;
constexpr int kMaxTexture = 2048;

atlas::Image cutout(const atlas::Image& source, const modeling::Silhouette& mask) {
    if (!mask.pixels || mask.maxX <= mask.minX || mask.maxY <= mask.minY)
        throw std::invalid_argument("No usable plant silhouette. Use a contrasting backdrop or transparent PNG.");
    const fledge::PlantBox box{mask.minX, mask.minY, mask.maxX - mask.minX + 1, mask.maxY - mask.minY + 1};
    return {box.w, box.h, fledge::plantCutout({source.rgba, source.width, source.height}, mask.mask, box)};
}

fledge::Canvas canvas(atlas::Image& image) { return {image.rgba, image.width, image.height}; }

// Fledge code reports what is wrong with a photo as a runtime error.
template <class Call> auto checked(Call call) {
    try {
        return call();
    } catch (const std::runtime_error& e) {
        throw std::invalid_argument(e.what());
    }
}

void append(render::Model& model, const fledge::PlantMesh& made, int material) {
    auto& part = model.meshes.back().primitives.emplace_back();
    part.material = material;
    part.firstVertex = uint32_t(model.vertices.size());
    part.firstIndex = uint32_t(model.indices.size());
    part.vertexCount = uint32_t(made.vertices.size());
    part.indexCount = uint32_t(made.triangles.size());
    for (const auto& from : made.vertices) {
        render::ModelVertex v;
        v.pos = {from.x, from.y, from.z};
        v.nrm = {from.nx, from.ny, from.nz};
        v.uv = {from.u, from.v};
        model.vertices.push_back(v);
    }
    for (const uint32_t i : made.triangles) model.indices.push_back(part.firstVertex + i);
}

// A centre vertex lets the WindRig interpolate a bend between the root and tip on the two near tiers.
void appendTier(render::Model& model, const fledge::PlantStand& stand, const std::vector<float>& outline, int planes, bool fan) {
    auto& mesh = model.meshes.emplace_back();
    mesh.name = "Plant LOD" + std::to_string(model.meshes.size() - 1);
    append(model, fledge::plantCards(stand, outline, planes, fan), 0);
}

std::string windSidecar(float height, float joint, float lean) {
    auto spec = Json::parse(R"({"skeleton":[{"name":"stem","mask":"branch","pivot":[0,0,0],"tip":[0,1,0]}]})");
    auto point = [lean](float y) {
        auto p = Json::array();
        p.push(Json::number(double(y * lean), 6));
        p.push(Json::number(double(y), 6));
        p.push(Json::number(int64_t(0)));
        return p;
    };
    spec.member("skeleton").at(0).set("tip", point(joint));
    if (joint < height) {
        auto bloom = Json::parse(R"({"name":"bloom","parent":"stem","mask":"leaf","flex":0.55})");
        bloom.set("pivot", point(joint));
        bloom.set("tip", point(height));
        spec.member("skeleton").push(bloom);
    }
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
    if (settings.bloomPercent < 0 || settings.bloomPercent > 90 || std::abs(double(settings.leanDegrees)) > 30)
        throw std::invalid_argument("Bloom height must be 0..90% and lean must be within 30 degrees.");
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

std::string previewPhotoFoliage(const std::string& encodedImage, PhotoFoliageSettings settings, int maxSide, bool trimmed) {
    auto [image, mask] = selectPlant(encodedImage, settings);
    if (!mask.pixels || mask.maxX <= mask.minX || mask.maxY <= mask.minY)
        throw std::invalid_argument("No usable plant silhouette. Adjust the mask.");
    // Keep source RGB under the transparent pixels so the artist can restore missed leaves.
    fledge::hidePlantBackdrop(image.rgba, mask.mask);
    if (trimmed) image = cutout(image, mask);
    if (maxSide < 1) throw std::invalid_argument("Invalid preview size.");
    if (std::max(image.width, image.height) > maxSide)
        image = branding::fitContain(image, maxSide, maxSide);
    return modeling::encodeRgbaPng(image.rgba, image.width, image.height);
}

PhotoFoliagePack bakePhotoFoliage(const std::string& encodedImage, PhotoFoliageSettings settings) {
    auto [image, mask] = selectPlant(encodedImage, settings);
    auto color = cutout(image, mask);
    // Centre on the stem at the soil line, even when the crown leans to one side.
    const float rootX = checked([&] { return fledge::plantRoot({color.rgba, color.width, color.height}); });
    const float height = settings.heightCm * .01f;
    const std::vector<float> quad{0, 0, float(color.width), 0, float(color.width), float(color.height),
                                  0, float(color.height)};
    auto outline = atlas::buildMesh(color, 12);
    if (outline.empty()) outline = quad;

    const float lean = std::tan(settings.leanDegrees * std::numbers::pi_v<float> / 180.f);
    const fledge::PlantStand stand{color.width, color.height, rootX, height, lean};
    render::Model model;
    auto& material = model.materials.emplace_back();
    material.name = "Photo foliage";
    material.alpha = render::AlphaMode::Mask;
    material.doubleSided = true;
    material.vertexColors = false;
    material.thinTransmission = .35f;
    material.baseTex = 0;
    material.normalTex = 1;
    const int split = color.height * settings.bloomPercent / 100;
    if (settings.bloomPercent) {
        if (split < 3 || color.height - split < 2)
            throw std::invalid_argument("Select at least three pixels for the flower head and two for the stem.");
        auto petals = material;
        petals.name = "Bloom";
        petals.alpha = render::AlphaMode::Opaque;
        petals.thinTransmission = .55f;
        model.materials.push_back(petals);
        auto lower = quad;
        lower[1] = lower[3] = float(split);
        for (int tier = 0; tier < 3; ++tier) {
            appendTier(model, stand, lower, tier == 0 ? 3 : 2, false);
            append(model, checked([&] {
                return fledge::plantBloom(stand, {color.rgba, color.width, color.height}, split, 12 >> tier, 16 >> tier);
            }), 1);
        }
    } else {
        appendTier(model, stand, outline, 3, true);
        appendTier(model, stand, outline, 2, true);
        appendTier(model, stand, quad, 2, false);
    }
    model.meshes[0].lods = {{1, 128.f}, {2, 32.f}};
    auto& node = model.nodes.emplace_back();
    node.name = "Plant";
    node.mesh = 0;
    render::generateTangents(model.vertices, model.indices, 0, uint32_t(model.indices.size()));
    const int originalHeight = color.height;
    // Keep the pivot, mesh and wind weights independent of texture resolution.
    if (std::max(color.width, color.height) > settings.textureSize)
        color = branding::fitContain(color, settings.textureSize, settings.textureSize);
    render::Image normal;
    normal.name = "Plant normal";
    normal.width = color.width;
    normal.height = color.height;
    normal.repeat = false;
    normal.rgba = fledge::plantNormals(canvas(color));
    if (split) fledge::spreadPlantColor(canvas(color), (color.height * split + originalHeight - 1) / originalHeight);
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
    plant.set("bloomPercent", Json::number(int64_t(settings.bloomPercent)));
    plant.set("leanDegrees", Json::number(int64_t(settings.leanDegrees)));
    for (const auto& mesh : model.meshes) {
        int64_t count = 0;
        for (const auto& part : mesh.primitives) count += part.indexCount / 3;
        triangles.push(Json::number(count));
    }
    for (const auto& note : mask.notes) notes.push(Json::string(note));
    plant.set("triangles", triangles);
    plant.set("notes", notes);
    return {modeling::exportGlb(model), windSidecar(height, height * (1.f - float(split) / color.height), lean), catalog.dump()};
}

static void writePhotoOutput(const fs::path&, const PhotoFoliagePack&, const std::string&, bool);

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
    writePhotoOutput(output, pack, preview, previewOnly);
}

void publishPhotoFoliage(const PhotoFoliagePack& pack, const fs::path& output) {
    writePhotoOutput(output, pack, {}, false);
}

static void writePhotoOutput(const fs::path& output, const PhotoFoliagePack& pack,
                             const std::string& preview, bool previewOnly) {
    std::error_code error;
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

} // namespace nemi::terrain_export
