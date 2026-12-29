// Modeling library: fur of model documents (docs/modeling.md, "Fur"). The other mesh operations are changes of
// engine/fledge/mesh_change.fdg.
// GPU-TWIN: exempt — tufts are placed once for a build.
#include "FledgeMesh.h"
#include "FurBuild.h"
#include <nemilib/modeling/Fur.h>

namespace nemi::modeling {
// The tufts are grown by engine/fledge/fur_coat.fdg.
uint32_t appendFurTufts(Mesh& mesh, const Json& spec) {
    const Asked asked(spec);
    fledge::FurTufts tufts{};
    need(nemi_fdg_fur_asked(asked.texts(), asked.rows(), one(tufts)));
    const auto span = fledge::dressFur(tufts, mesh.vertices);
    std::vector<uint32_t> selected(mesh.indices.size() / 3);
    const Asked select(spec["select"]);
    {
        const fledge::detail::ThreadMemory memory;
        need(nemi_fdg_shape_chosen(select.texts(), select.rows(), all(mesh.vertices), all(mesh.indices), fledge::detail::view(selected)));
    }
    const uint32_t count = tufts.count;
    if (!count) return 0;
    const uint32_t vertexBudget = (tufts.split ? 9 : 4) * count;
    const uint32_t forks = tufts.split && tufts.forked && tufts.lockWidth > 0 ? (count - count / 4 + 1) / 2 : 0;
    const uint32_t indexBudget = 9 * count + 12 * forks;
    require(mesh.vertices.size() + vertexBudget <= 500000 && mesh.indices.size() + indexBudget <= 1500000, "fur exceeds the geometry budget");
    require(fledge::growFur(tufts, span, selected, mesh.vertices, mesh.indices, vertexBudget, indexBudget), "fur selection needs a nondegenerate face");
    return count;
}

// The native mesh and both lower levels share one immutable vertex/index prefix.
void addFurLods(Model& model, uint32_t tufts, uint32_t verticesPerTuft, uint32_t surfaceIndices) {
    const auto owner = model.meshes.size() - 1;
    for (uint32_t levelIndex = tufts < 4 ? 1u : 0u; levelIndex < 2; ++levelIndex) {
        const uint32_t keep = levelIndex == 0 ? tufts / 4 : 0;
        MeshDef level;
        level.name = model.meshes[owner].name + (keep ? "_fur_mid" : "_fur_base");
        auto p = model.meshes[owner].primitives.front();
        p.vertexCount -= (tufts - keep) * verticesPerTuft;
        // Only the prefix has a fixed three triangles per tuft.
        p.indexCount = surfaceIndices + keep * 9;
        level.primitives.push_back(p);
        model.meshes[owner].lods.push_back({int(model.meshes.size()), keep ? 320.f : 112.f, {}});
        model.meshes.push_back(std::move(level));
    }
}
} // namespace nemi::modeling
