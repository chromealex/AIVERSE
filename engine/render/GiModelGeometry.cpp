// Calls engine/fledge/moved_vertices.fdg: what stays here reads the model.
#include "GiModelGeometry.h"
#include "ModelCpuPosePrimitive.h"
#include "engine/fledge/Call.h"
#include <stdexcept>

namespace nemi::render {
using namespace fledge::detail;
namespace {
vec3 middle(const Model& model, const Material& material, int Material::*slot, bool light) {
    const auto* image = resolveMaterialImage(model, material, slot);
    const ThreadMemory memory;
    return image ? nemi_fdg_moved_middle_colour(items(std::span(image->rgba)), image->width, image->height, light) : vec3{1, 1, 1};
}
} // namespace

StaticShadowGeometry giModelGeometry(const Model& model, const mat4& transform, const Pose* pose) {
    StaticShadowGeometry out;
    if (pose && pose->size() != model.nodes.size()) throw std::invalid_argument("GI pose size mismatch");
    std::vector<mat4> posedWorld;
    if (pose) worldMatrices(model, *pose, posedWorld);
    const auto& world = pose ? posedWorld : model.bindWorld;
    if (world.size() != model.nodes.size()) throw std::invalid_argument("GI model hierarchy not finalized");
    for (const auto& m : model.materials) {
        const vec3 c = nemi_fdg_moved_thrown_back({m.baseColor.x, m.baseColor.y, m.baseColor.z}, middle(model, m, &Material::baseTex, true), m.metallic,
                                                  middle(model, m, &Material::mrTex, false));
        out.albedos.push_back({c.x, c.y, c.z});
    }
    std::vector<float3> places;
    for (size_t i = 0; i < model.nodes.size(); ++i) {
        const auto& node = model.nodes[i];
        if (node.mesh < 0) continue;
        for (const auto& part : model.meshes.at(size_t(node.mesh)).primitives) {
            const auto& material = model.materials.at(size_t(part.material));
            if (!material.castShadow || material.alpha != AlphaMode::Opaque || material.transparent) continue;
            ModelCpuPosePrimitive deformation;
            if (!deformation.prepare(model, i, part, world, pose ? std::span<const NodePose>(*pose) : std::span<const NodePose>{}, transform, false))
                throw std::invalid_argument("GI invalid or missing retained CPU deformation source");
            const size_t count = part.indexCount / 3 * 3;
            if (part.firstIndex > model.indices.size() || count > model.indices.size() - part.firstIndex) throw std::out_of_range("GI model indices");
            places.resize(count);
            if (!deformation.places(model.vertices, std::span(model.indices).subspan(part.firstIndex, count), places)) throw std::invalid_argument("GI invalid deformed vertex");
            for (size_t k = 0; k < count; k += 3) out.triangles.push_back({places[k], places[k + 1], places[k + 2], uint32_t(part.material)});
        }
    }
    return out;
}
}
