// Stage 7BA: renderer-derived bounded set of independent GPU Mask blockers.
#pragma once
#include "SculptGpuSubmittedView.h"
#include "SculptGpuVertexSource.h"
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::vivid {

struct SculptGpuMaskSceneCandidate {
    const render::Model* model=nullptr;
    std::size_t mesh=0;
    std::span<const render::mat4> nodeWorld{};
};

// The host supplies a model and MotionWeave pose. The actual visible
// geometry/LOD, 60B GPU stream and accepted main-colour draw identity MUST
// come from Renderer3D's current-frame staged/submitted snapshots.
bool prepareSculptGpuRendererMaskOccluder(
        const render::Renderer3D::ModelViewProvenance& staged,
        const render::Renderer3D::ModelSubmissionProvenance& submitted,
        const SculptGpuMaskSceneCandidate& candidate,
        std::uint64_t frame,gfx::BufferHandle selectedGpuBuffer,
        SculptGpuVertexSource& output);

// Called after normal Renderer3D::render(). Candidates must be opted into
// trackModelSubmissionsMany BEFORE staging drawModel. A malformed, stale,
// duplicated or untracked candidate invalidates the whole transaction;
// skipping it would risk claiming a GPU ID for an actually hidden vertex.
bool collectSculptGpuRendererMaskOccluders(
        const render::Renderer3D& renderer,
        std::span<const SculptGpuMaskSceneCandidate> visibleCandidates,
        std::uint64_t frame,gfx::BufferHandle selectedGpuBuffer,
        std::vector<SculptGpuVertexSource>& output);

} // namespace nemi::vivid
