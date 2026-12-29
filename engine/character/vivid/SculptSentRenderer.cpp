// The meshes with holes that stand in front, asked of the renderer itself. A file of its own: whoever has no renderer does not link it.
#include "SculptGpuRendererMaskSources.h"
#include <utility>

namespace nemi::vivid {
using render::Renderer3D;

bool collectSculptGpuRendererMaskOccluders(const Renderer3D& renderer, std::span<const SculptGpuMaskSceneCandidate> visibleCandidates, std::uint64_t frame,
                                           gfx::BufferHandle selectedGpuBuffer, std::vector<SculptGpuVertexSource>& output) {
    if (!frame || !selectedGpuBuffer.valid() || visibleCandidates.size() > kSculptGpuMaxMaskOccluders) return false;
    std::vector<SculptGpuVertexSource> made;
    for (std::size_t i = 0; i < visibleCandidates.size(); ++i) {
        const auto& candidate = visibleCandidates[i];
        if (!candidate.model) return false;
        for (std::size_t k = 0; k < i; ++k)
            if (visibleCandidates[k].model == candidate.model) return false;
        SculptGpuVertexSource source;
        if (!prepareSculptGpuRendererMaskOccluder(renderer.modelViewProvenance(*candidate.model), renderer.modelSubmissionProvenance(*candidate.model),
                                                  candidate, frame, selectedGpuBuffer, source)) return false;
        for (const auto& prior : made)
            if (prior.actualVertexOverride == source.actualVertexOverride) return false;
        made.push_back(std::move(source));
    }
    output = std::move(made);
    return true;
}
}  // namespace nemi::vivid
