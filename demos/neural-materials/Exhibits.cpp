// GPU-TWIN: exempt — a turned shape of a few thousand vertices, made once.
#include "Exhibits.h"
#include "engine/view/AppearanceAuthoringService.h"
#include <cmath>
#include <fstream>
#include <iterator>
#include <numbers>
#include <stdexcept>

namespace aiverse::neuraldemo {
namespace {
std::string read(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("no file " + path);
    return {(std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()};
}
// A turned vase 1.5 m high: radius over height as a smooth curve through points.
void vase(render::Model& m) {
    constexpr float kProfile[][2]{{0, .30f}, {.03f, .34f}, {.09f, .335f}, {.15f, .25f}, {.24f, .22f}, {.42f, .33f}, {.66f, .50f}, {.88f, .55f}, {1.08f, .47f}, {1.22f, .30f}, {1.32f, .235f}, {1.42f, .26f}, {1.48f, .32f}, {1.50f, .325f}, {1.495f, .29f}, {1.40f, .20f}, {1.20f, .16f}};
    constexpr int points = int(std::size(kProfile)), rows = (points - 1) * 8, columns = 96;
    const auto at = [&](float t) {
        const int i = std::min(int(t), points - 2);
        const float q = t - float(i);
        render::float2 r{};
        for (int c = 0; c < 2; ++c) {
            const float a = kProfile[std::max(0, i - 1)][c], b = kProfile[i][c], d = kProfile[i + 1][c], e = kProfile[std::min(points - 1, i + 2)][c];
            (c ? r.y : r.x) = b + .5f * q * (d - a + q * (2 * a - 5 * b + 4 * d - e + q * (3 * (b - d) + e - a)));
        }
        return r;                                      // height, radius
    };
    float along = 0;
    render::float2 before = at(0);
    for (int r = 0; r <= rows; ++r) {
        const float t = float(r) / 8;
        const auto p = at(t), low = at(std::max(0.f, t - .02f)), high = at(std::min(float(points - 1), t + .02f));
        along += std::hypot(p.x - before.x, p.y - before.y); before = p;
        for (int c = 0; c <= columns; ++c) {
            const float a = float(c) / columns * 2 * std::numbers::pi_v<float>;
            render::ModelVertex v;
            v.pos = {std::cos(a) * p.y, p.x, std::sin(a) * p.y};
            v.nrm = render::normalize(render::float3{std::cos(a) * (high.x - low.x), low.y - high.y, std::sin(a) * (high.x - low.x)});
            v.uv = {float(c) / columns * 3, -along};
            m.vertices.push_back(v);
        }
    }
    for (int r = 0; r < rows; ++r) for (int c = 0; c < columns; ++c) {
        const auto a = uint32_t(r * (columns + 1) + c), b = a + uint32_t(columns) + 1;
        for (uint32_t i : {a, b, a + 1, a + 1, b, b + 1}) m.indices.push_back(i);
    }
    render::Primitive p;
    p.indexCount = uint32_t(m.indices.size()); p.vertexCount = uint32_t(m.vertices.size());
    p.boundsMin = {-.6f, 0, -.6f}; p.boundsMax = {.6f, 1.52f, .6f};
    render::generateTangents(m.vertices, m.indices, 0, p.indexCount);
    render::MeshDef mesh; mesh.name = "vase"; mesh.primitives.push_back(p); m.meshes.push_back(std::move(mesh));
    render::Node node; node.mesh = 0; m.nodes.push_back(node);
    m.batching.autoLod = false;
    m.finalize();
}
} // namespace

Exhibits build(const std::string& folder) {
    Exhibits e;
    e.model = std::make_unique<render::Model>();
    auto& m = *e.model;
    vase(m);
    m.materials.clear();                               // finalize() gave it a default one
    const auto load = [&](const std::string& name) {
        render::Image image;
        if (!render::decodeImage(read(folder + name), image)) throw std::runtime_error("not an image: " + name);
        image.name = name;
        m.images.push_back(std::move(image));
        return int(m.images.size()) - 1;
    };
    const char* names[kSurfaces]{"wood", "blocks"};
    for (int s = 0; s < kSurfaces; ++s) for (int v = 0; v < kVariants; ++v) {
        const std::string name = names[s];
        Json look = Json::object();
        if (s == 1) look.set("color", Json::parse("[0.5,0.48,0.45]"));   // concrete is too bright in this sun
        if (v) {
            const Json block = Json::parse(read(folder + name + (v == 1 ? "_detail.json" : "_small.json")));
            e.comparisons[s][v - 1] = block["comparison"];
            look.set("neural", block);
        } else {
            look.set("texture", Json::string(name + "_color.png")); look.set("normalMap", Json::string(name + "_normal.png"));
            look.set("metallicRoughnessMap", Json::string(name + "_orm.png")); look.set("occlusionMap", Json::string(name + "_orm.png"));
            look.set("metallic", Json::number(int64_t(1))); look.set("roughness", Json::number(int64_t(1)));
        }
        render::Material material;
        std::string problem;
        view::AppearanceAuthoringService::applyMaterial(material, Json::object(), look, [&](const std::string& file) {
            for (size_t i = 0; i < m.images.size(); ++i) if (m.images[i].name == file) return int(i);
            return load(file);
        }, [&](const std::string& w) { problem = w; });
        if (!problem.empty()) throw std::runtime_error(problem);
        m.materials.push_back(std::move(material));
    }
    if (m.materials.size() != size_t(kSurfaces * kVariants)) throw std::runtime_error("a surface is missing");
    return e;
}
std::vector<render::Material> dressed(const Exhibits& e, int surface, int variant) {
    auto all = e.model->materials;
    all[0] = e.model->materials[size_t(surface * kVariants + variant)];
    return all;
}
} // namespace aiverse::neuraldemo
