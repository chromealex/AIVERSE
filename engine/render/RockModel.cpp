// engine/render/TerraWeaveRockModel.h in Fledge: rock_model.fdg.
#include "engine/render/TerraWeaveRockModel.h"
#include "engine/fledge/Call.h"
#include <cstddef>

namespace nemi::terraweave {
using namespace fledge::detail;
namespace {
StoneForm form(const RockProfile& p, uint64_t seed) {
    StoneForm f{};
    f.seed = seed, f.shape = StoneShape(p.shape), f.wide = p.widthCm, f.high = p.heightCm, f.deep = p.depthCm;
    f.worn = int32_t(std::min(p.weatheringPermille, 0x7fffffffu)), f.repeat = p.textureRepeatCm;
    return f;
}
::vectors_Vec vec(render::float3 v) { return {v.x, v.y, v.z}; }
} // namespace

std::unique_ptr<render::Model> makeRockModel(const RockProfile& profile, uint64_t seed) {
    static_assert(sizeof(DraftVertex) == sizeof(render::ModelVertex) && offsetof(DraftVertex, colour) == offsetof(render::ModelVertex, color));
    const ThreadMemory memory;
    if (profile.shape > RockShape::Shard || !nemi_fdg_rock_good(form(profile, seed))) throw std::invalid_argument("TerraWeave rock profile");
    auto model = std::make_unique<render::Model>();
    model->path = "terraweave/rocks/" + std::to_string(seed);
    model->batching.autoLod = false;
    model->batching.independentShadowLod = true;
    render::Material material;
    material.name = "TerraWeave Rock";
    material.baseColor = {.65f, .65f, .65f, 1};
    material.metallic = 0;
    material.roughness = .88f;
    model->materials.push_back(material);
    model->vertices = copiedAs<render::ModelVertex>(nemi_fdg_rock_points(form(profile, seed)));
    for (uint32_t i = 0; i < model->vertices.size(); ++i) model->indices.push_back(i);
    for (uint32_t first = 0; first < model->vertices.size();) {
        const int level = int(model->meshes.size());
        render::Primitive prim;
        prim.material = 0;
        prim.firstVertex = prim.firstIndex = first;
        prim.vertexCount = prim.indexCount = uint32_t(nemi_fdg_rock_points_of(level));
        first += prim.vertexCount;
        render::MeshDef mesh;
        mesh.name = "Rock LOD" + std::to_string(level);
        mesh.primitives.push_back(prim);
        model->meshes.push_back(std::move(mesh));
        if (level) model->meshes[0].lods.push_back({level, nemi_fdg_rock_pixels(level)});
    }
    render::Node node;
    node.name = "TerraWeave Rock";
    node.mesh = 0;
    model->nodes.push_back(node);
    render::generateTangents(model->vertices, model->indices, 0, uint32_t(model->indices.size()));
    model->finalize();
    return model;
}

RockPose rockPose(const render::Model& model, const RockInstance& at, int64_t originXcm, int64_t originZcm) {
    const auto outside = [](int64_t v) { return v < -kWorldLimitCm || v > kWorldLimitCm; };
    if (at.radiusCm < 1 || at.radiusCm > 10000 || at.burialPermille > 750 || at.yawMilliDegrees >= 360000 || outside(at.xCm) || outside(at.zCm) ||
        outside(originXcm) || outside(originZcm))
        throw std::invalid_argument("TerraWeave rock pose");
    const SmallMemory memory;
    const float reach = nemi_fdg_rock_reach(vec(model.boundsMin), vec(model.boundsMax));
    if (!std::isfinite(reach) || reach <= 0) throw std::invalid_argument("TerraWeave rock model bounds");
    const auto p = nemi_fdg_rock_place({.x = at.xCm - originXcm, .z = at.zCm - originZcm, .ground = at.groundCm, .radius = at.radiusCm,
                                        .buried = int32_t(at.burialPermille), .yaw = int32_t(at.yawMilliDegrees)},
                                       vec(model.boundsMin), vec(model.boundsMax));
    return {{p.x, p.y, p.z}, p.scale, p.yaw};
}
} // namespace nemi::terraweave
