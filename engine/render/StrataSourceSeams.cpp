// Calls engine/fledge/strata_seams.fdg.
#include "StrataSourceSeams.h"
#include "engine/fledge/Call.h"

namespace nemi::render::strata {
using namespace fledge::detail;

bool auditModelSourceSeams(const Model& model, const ModelAsset& asset, SourceSeamAudit& report, std::string* error, bool tolerant) {
    if (error) error->clear();
    const auto fail = [error](const char* why) {
        if (error) *error = why;
        return false;
    };
    if (asset.primitives.empty() || model.vertices.empty() || model.indices.empty() || model.vertices.size() > kMost / 3 ||
        model.indices.size() > kMost || (!model.nodes.empty() && model.bindWorld.size() != model.nodes.size()))
        return fail("source seam audit requires original CPU source and finalized node transforms");

    // The places of each mesh in the world, one after the other.
    std::vector<std::vector<mat4>> places(model.meshes.size());
    for (size_t n = 0; n < model.nodes.size(); ++n)
        if (const int mesh = model.nodes[n].mesh; mesh >= 0 && size_t(mesh) < places.size())
            places[size_t(mesh)].push_back(model.bindWorld[n]);
    std::vector<uint32_t> first;
    std::vector<float> matrices;
    for (auto& list : places) {
        if (model.nodes.empty()) list.push_back(mat4::identity());
        first.push_back(uint32_t(matrices.size() / 16));
        for (const mat4& m : list) matrices.insert(matrices.end(), std::begin(m.m), std::end(m.m));
    }

    std::vector<uint32_t> parts;
    for (const auto& staged : asset.primitives) {
        if (staged.mesh >= model.meshes.size() || staged.primitive >= model.meshes[staged.mesh].primitives.size() ||
            !staged.geometry.seamCertified)
            return fail("source seam audit requires certified original primitives");
        const auto& p = model.meshes[staged.mesh].primitives[staged.primitive];
        if (p.firstIndex > model.indices.size() || p.indexCount < 3 || p.indexCount % 3 ||
            p.indexCount > model.indices.size() - p.firstIndex)
            return fail("source seam audit has invalid original index span");
        parts.insert(parts.end(), {p.firstIndex, p.indexCount, first[staged.mesh], uint32_t(places[staged.mesh].size())});
    }
    std::vector<float> points;
    points.reserve(model.vertices.size() * 3);
    for (const auto& v : model.vertices) points.insert(points.end(), {v.pos.x, v.pos.y, v.pos.z});

    const ThreadMemory memory;
    int64_t counts[6]{};
    if (nemi_fdg_strata_seams(view(points), view(model.indices), view(parts), view(matrices), tolerant, {counts, 6}))
        return fail(nemi_fdg_error());
    report = {uint32_t(counts[0]), uint64_t(counts[1]), uint64_t(counts[2]), uint64_t(counts[3]), uint64_t(counts[4]), uint64_t(counts[5])};
    return true;
}

} // namespace nemi::render::strata
