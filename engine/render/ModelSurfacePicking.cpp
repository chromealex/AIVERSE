// Calls engine/fledge/picked_model.fdg: what stays here finds the parts of the model.
#include "ModelSurfacePicking.h"
#include "engine/fledge/Call.h"

namespace nemi::render {
using namespace fledge::detail;
namespace {

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
const std::vector<uint8_t>* pixelsOf(const Image& image) { return !image.rgba.empty() ? &image.rgba : image.sharedRgba.get(); }

PickSkin skinOf(const Model& model, const Material& m, const std::vector<uint8_t>*& pixels) {
    PickSkin s{};
    s.place = {m.uvOffset.x, m.uvOffset.y}, s.scale = {m.uvScale.x, m.uvScale.y}, s.turn = m.uvRotation;
    s.alpha = m.baseColor.w, s.least = m.alpha == AlphaMode::Mask ? m.alphaCutoff : 1.f / 255.f;
    s.thin = m.alpha != AlphaMode::Opaque, s.both = m.doubleSided, s.tinted = m.vertexColors;
    s.picture = m.baseTex >= 0;
    // A stale or unpinned procedural slot is not reliable CPU alpha evidence. Keep the conservative no-hit policy for missing pixels.
    if (const Image* image = s.picture ? resolveMaterialImage(model, m, &Material::baseTex) : nullptr) {
        pixels = pixelsOf(*image);
        s.width = image->width, s.height = image->height, s.repeat = image->repeat, s.nearest = image->nearest;
    }
    return s;
}

const std::vector<uint8_t> kNothing;

} // namespace

bool rayModelBounds(float3 origin, float3 direction, float3 lo, float3 hi, const mat4& transform, float limit) {
    return nemi_fdg_pick_box({flat(origin), flat(direction)}, flat(lo), flat(hi), value(transform), limit);
}

float modelPickAlpha(const Model& model, const Material& material, float2 uv) {
    if (material.baseTex < 0) return 1;
    const std::vector<uint8_t>* pixels = nullptr;
    const PickSkin skin = skinOf(model, material, pixels);
    return pixels ? nemi_fdg_pick_cover(skin, items(std::span(*pixels)), {uv.x, uv.y}) : 0;
}

float rayModelTriangle(float3 origin, float3 direction, float3 a, float3 b, float3 c) {
    return nemi_fdg_pick_triangle({flat(origin), flat(direction)}, flat(a), flat(b), flat(c));
}

ModelSurfaceHit pickModelSurface(const Model& model, const mat4& world, float3 origin, float3 direction, std::size_t maxTriangles, const std::vector<mat4>* posedNodes,
                                 const std::vector<Material>* resolvedMaterials, const std::vector<int>* nodeMaterials) {
    static_assert(sizeof(ModelVertex) == 60 && offsetof(ModelVertex, uv) == 24 && offsetof(ModelVertex, color) == 48);
    ModelSurfaceHit hit;
    const PickRay ray{flat(origin), flat(direction)};
    const auto& worlds = posedNodes ? *posedNodes : model.bindWorld;
    if (!nemi_fdg_pick_good(ray) || model.vertices.empty() || model.indices.empty() || model.bindWorld.size() != model.nodes.size() || maxTriangles == 0 ||
        worlds.size() != model.nodes.size())
        return hit;
    const auto& materials = resolvedMaterials ? *resolvedMaterials : model.materials;
    const std::span corners(reinterpret_cast<const float*>(model.vertices.data()), model.vertices.size() * 15);
    const std::span bytes(reinterpret_cast<const uint8_t*>(model.vertices.data()), model.vertices.size() * sizeof(ModelVertex));
    std::size_t tested = 0;
    const ThreadMemory memory;
    for (std::size_t n = 0; n < model.nodes.size(); ++n) {
        const auto& node = model.nodes[n];
        if (node.mesh < 0 || std::size_t(node.mesh) >= model.meshes.size()) continue;
        const auto& mesh = model.meshes[std::size_t(node.mesh)];
        // CPU bind-world is valid for rigid geometry only. Deformed meshes need the same current skin/morph pose as the rendered surface.
        if (node.skin >= 0 || mesh.deformable) continue;
        const mat4 transform = world * worlds[n];
        for (std::size_t p = 0; p < mesh.primitives.size(); ++p) {
            const auto& part = mesh.primitives[p];
            if (part.morphTargets > 0 || !part.jointPalette.empty() || part.firstIndex > model.indices.size() || part.indexCount > model.indices.size() - part.firstIndex) continue;
            // Broad phase is only an acceleration; it never selects a box.
            if (part.vertexCount > 0 && !rayModelBounds(origin, direction, part.boundsMin, part.boundsMax, transform, hit.distance)) continue;
            tested += part.indexCount / 3;
            if (tested > maxTriangles) return {};
            const int named = nodeMaterials && n < nodeMaterials->size() && (*nodeMaterials)[n] >= 0 ? (*nodeMaterials)[n] : part.material;
            const std::vector<uint8_t>* pixels = nullptr;
            PickSkin skin{};
            skin.both = true;
            if (named >= 0 && size_t(named) < materials.size()) skin = skinOf(model, materials[size_t(named)], pixels);
            const auto found = nemi_fdg_pick_nearest(ray, value(transform), items(corners), items(bytes),
                                                     items(std::span(reinterpret_cast<const int32_t*>(model.indices.data()) + part.firstIndex, part.indexCount)), skin,
                                                     items(std::span(pixels ? *pixels : kNothing)), hit.distance);
            if (found.triangle < 0) continue;
            hit = {found.far, int(n), node.mesh, int(p), std::size_t(found.triangle)};
        }
    }
    return hit;
}
}
