// engine/render/TerraWeaveTerrainLod.h in Fledge: ground_levels.fdg.
#include "engine/render/TerraWeaveTerrainLod.h"
#include "engine/fledge/Call.h"

namespace nemi::terraweave {
using namespace fledge::detail;

std::vector<TerrainPatchLodLevel> appendTerrainPatchLods(render::Model& model, const TerrainPatch& patch, float targetErrorPixels) {
    static_assert(sizeof(DraftVertex) == sizeof(render::ModelVertex));
    static_assert(sizeof(LevelLook) == sizeof(TerrainPatchLodLevel) && offsetof(LevelLook, error) == offsetof(TerrainPatchLodLevel, errorMetres));
    const uint32_t cells = patch.resolution ? patch.resolution - 1 : 0, n = cells + 1;
    if (cells < 8 || cells > 128 || (cells & (cells - 1)) || patch.cellSizeMetres < 16 || patch.cellSizeMetres > 4096 ||
        patch.heightsCm.size() != size_t(n) * n || !std::isfinite(targetErrorPixels) || targetErrorPixels < .25f || targetErrorPixels > 4 ||
        model.vb.valid() || model.ib.valid() || model.meshes.size() != 1 || model.meshes[0].primitives.size() != 1 || !model.meshes[0].lods.empty() ||
        model.skinned() || !model.clips.empty() || model.meshes[0].deformable)
        throw std::invalid_argument("Terra immutable terrain LOD source");
    const auto source = model.meshes[0].primitives[0];
    if (source.indexCount != cells * cells * 6 || source.firstIndex > model.indices.size() || source.indexCount > model.indices.size() - source.firstIndex ||
        model.vertices.empty() || model.vertices.size() > size_t(cells) * cells * 6 || source.morphTargets || source.lightmapUv || !source.jointPalette.empty())
        throw std::invalid_argument("Terra terrain LOD topology");
    const ThreadMemory memory;
    std::vector<TerrainPatchLodLevel> report(3);
    int32_t starts[8];
    std::vector<uint32_t> corners(source.indexCount * 2);
    fl_arr_int made{};
    if (nemi_fdg_square_levels(int32_t(cells), int32_t(patch.cellSizeMetres), items(std::span(model.vertices)),
                               view(std::span<const uint32_t>(model.indices).subspan(source.firstIndex, source.indexCount)), items(std::span(patch.heightsCm)),
                               targetErrorPixels, items(std::span(report)), {starts, 8}, view(std::span<const uint32_t>(corners)), &made))
        throw std::invalid_argument(nemi_fdg_error());
    const auto points = uint32_t(model.vertices.size()), indices = uint32_t(model.indices.size());
    model.vertices.reserve(points + size_t(made.len));
    for (int64_t i = 0; i < made.len; ++i) model.vertices.push_back(model.vertices[size_t(made.ptr[i])]);
    for (int32_t i = 0; i < starts[7]; ++i) model.indices.push_back(points + corners[size_t(i)]);
    model.meshes.reserve(4);
    for (int k = 0; k < 3; ++k) {
        render::MeshDef mesh;
        mesh.name = "Terra Terrain LOD " + std::to_string(report[size_t(k)].stride);
        auto primitive = source;
        primitive.firstVertex = points + uint32_t(starts[2 * k]), primitive.vertexCount = uint32_t(starts[2 * k + 2] - starts[2 * k]);
        primitive.firstIndex = indices + uint32_t(starts[2 * k + 1]), primitive.indexCount = uint32_t(starts[2 * k + 3] - starts[2 * k + 1]);
        mesh.primitives.push_back(std::move(primitive));
        model.meshes[0].lods.push_back({int(model.meshes.size()), report[size_t(k)].maxPixels});
        model.meshes.push_back(std::move(mesh));
    }
    model.batching.independentShadowLod = true;
    model.batching.autoLod = false;
    model.markGeometryChanged();
    model.finalize();
    return report;
}
} // namespace nemi::terraweave
