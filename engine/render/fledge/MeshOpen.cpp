// Calls lit_scene.fdg and mesh_open.fdg for MeshOcclusion.h and MeshOcclusionCache.h.
#include "engine/render/MeshOcclusionCache.h"
#include "engine/render/fledge/LitScene.h"

namespace nemi::render {
using namespace lit;
namespace {
static_assert(int(TeamMode::VertexAlpha) == 4 && int(AlphaMode::Opaque) == 0 && int(ShadingModel::Pbr) == 0 && int(TeamMode::None) == 0);

struct Lists {
    std::vector<OpenMesh> meshes;
    std::vector<OpenPart> parts;
    std::vector<OpenMatter> matters;

    explicit Lists(const Model& model) {
        for (const auto& mesh : model.meshes) {
            meshes.push_back({int32_t(mesh.primitives.size()), mesh.deformable});
            for (const auto& p : mesh.primitives) parts.push_back({int32_t(p.firstIndex), int32_t(p.indexCount), p.material, p.morphTargets, int32_t(p.jointPalette.size())});
        }
        for (const auto& m : model.materials)
            matters.push_back({int32_t(m.alpha), int32_t(m.team), int32_t(m.shading), m.transparent, m.doubleSided, m.vertexOcclusion, m.backOcclusion, m.vertexColors});
    }
    void give(Model& model) const {
        for (size_t i = 0; i < matters.size(); ++i) {
            model.materials[i].vertexOcclusion = matters[i].kept;
            model.materials[i].backOcclusion = matters[i].kept_back;
            model.materials[i].vertexColors = matters[i].colored;
        }
    }
};
} // namespace

float localDiffuseVisibility(const StaticShadowGeometry& geometry, float3 position, float3 normal, float radius, int samples) {
    const ThreadMemory memory;
    float open = 0;
    if (nemi_fdg_lit_openness(list(geometry.nodes()), list(geometry.rays()), v3(position), v3(normal), radius, samples, &open)) throw std::runtime_error(nemi_fdg_error());
    return open;
}

size_t bakeMeshOcclusion(Model& model, float radius, int samples) {
    const ThreadMemory memory;
    const Lists lists(model);
    int32_t count = 0;
    if (nemi_fdg_mesh_open(listAs<fl_arr_DraftVertex>(model.vertices), list(model.indices), list(lists.meshes), list(lists.parts), list(lists.matters), radius, samples, &count))
        throw std::runtime_error(nemi_fdg_error());
    lists.give(model);
    return size_t(count);
}

uint64_t meshOcclusionKey(const Model& model, float radius, int samples) {
    const ThreadMemory memory;
    const Lists lists(model);
    return nemi_fdg_mesh_open_key(listAs<fl_arr_DraftVertex>(model.vertices), list(model.indices), list(lists.meshes), list(lists.parts), list(lists.matters), radius, samples);
}

std::string encodeMeshOcclusion(const Model& model, uint64_t key) {
    const ThreadMemory memory;
    const Lists lists(model);
    const auto bytes = nemi_fdg_mesh_open_file(listAs<fl_arr_DraftVertex>(model.vertices), list(lists.matters), key);
    return std::string(reinterpret_cast<const char*>(bytes.ptr), size_t(bytes.len));
}

void decodeMeshOcclusion(Model& model, std::string_view bytes, uint64_t key) {
    const ThreadMemory memory;
    const Lists lists(model);
    bool done = false;
    if (bytes.size() > kMost ||
        nemi_fdg_mesh_open_read(listAs<fl_arr_DraftVertex>(model.vertices), list(lists.matters),
                                {reinterpret_cast<uint8_t*>(const_cast<char*>(bytes.data())), int64_t(bytes.size())}, key, &done))
        throw std::runtime_error(bytes.size() > kMost ? "mesh occlusion cache does not match geometry/settings" : nemi_fdg_error());
    lists.give(model);
}
} // namespace nemi::render
